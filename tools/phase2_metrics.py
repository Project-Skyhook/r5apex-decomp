"""Record verified progress and measured work in build/phase2/metrics.jsonl."""
import argparse
import collections
import json
import re
import sqlite3
import subprocess
from pathlib import Path

import verify_match as vm
from deferred_work import INDEX, WORK


def revision(ref):
    return subprocess.check_output(["git", "rev-parse", "--verify", ref + "^{commit}"]).decode().strip()


def progress(ref):
    return json.loads(subprocess.check_output(["git", "show", ref + ":dashboard/data/progress.json"]))


def source_delta(baseline, old, new):
    """Separate new implementations from old source newly covered by the catalog."""
    base = int(new["meta"]["image_base"], 16)
    previous = {r[0]: r[1] for r in old["functions"] if r[3] in (1, 2)}
    current = {r[0]: r[1] for r in new["functions"] if r[3] in (1, 2)}
    if not previous.items() <= current.items():
        raise ValueError("Previously matched game functions changed size or disappeared")
    annotations = subprocess.check_output(
        ["git", "grep", "-h", "-E", r"^[[:space:]]*// @decomp ", baseline, "--", "src/*.cpp"])
    known = {int(v, 16) - base for v in re.findall(rb"\bva=(0x[0-9a-fA-F]+)", annotations)}
    if previous.keys() - known:
        raise ValueError("Baseline dashboard and source annotations disagree")
    added = current.keys() - known
    recovered = (current.keys() - previous.keys()) & known
    return {hex(base + x) for x in added}, sum(current[x] for x in added), len(recovered)


def measure_sources(ref, files, syms):
    unresolved = collections.Counter()
    includes = collections.Counter()
    scanned = 0
    missing = []
    for file in sorted(files):
        path = Path(file)
        committed = subprocess.check_output(["git", "show", ref + ":" + path.as_posix()])
        if not path.exists() or path.read_bytes().replace(b"\r\n", b"\n") != committed.replace(b"\r\n", b"\n"):
            missing.append(file)
            continue
        for name in set(re.findall(rb'#include\s+"([^"]+)"', committed)):
            includes[name.decode()] += 1
        obj = Path("build/obj") / path.relative_to("src").with_suffix(".obj")
        _, _, ltcg, directives = vm.parse_directives(path)
        if not obj.exists() or obj.stat().st_mtime < path.stat().st_mtime:
            missing.append(file)
            continue
        if ltcg:
            data = vm.parse_ltcg_dll(obj.with_suffix(".ltcg.dll"), obj.with_suffix(".ltcg.map"))
        else:
            data = vm.parse_coff_obj(obj)
        for d in directives:
            if d["symbol"] not in data:
                missing.append(file)
                continue
            scanned += 1
            for rel in data[d["symbol"]]["relocs"]:
                name = rel["target"].removesuffix("+0x0")
                if rel["const_bytes"] is None and name not in syms and name not in data:
                    unresolved[name] += 1
    return dict(units=len(files), inspected_functions=scanned, missing_files=missing,
                shared_includes={k: n for k, n in includes.items() if n > 1},
                external_names_without_annotated_definition=dict(unresolved.most_common()))


def hint_usage(path, baseline, added):
    """Count queried addresses once. Overlap with this wave is not causal attribution."""
    queries = []
    if path.exists():
        for line in path.read_text(encoding="utf8").splitlines():
            item = json.loads(line)
            if item["head"] == baseline:
                queries.append(item)
    addresses = {item["va"] for item in queries}
    viewed = {item["va"] for item in queries if not item["summary"]}
    return dict(queries=len(queries), unique=len(addresses), viewed=len(viewed),
                newly_matched=len(added & addresses), viewed_and_matched=len(added & viewed),
                seconds=round(sum(item["seconds"] for item in queries), 3))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--baseline", required=True)
    ap.add_argument("--elapsed", required=True, type=float, help="Elapsed goal seconds")
    ap.add_argument("--tokens", type=int, help="Measured goal token usage")
    args = ap.parse_args()
    if args.elapsed <= 0:
        ap.error("Elapsed time must be positive")
    baseline, head = revision(args.baseline), revision("HEAD")
    old, new = progress(baseline), progress(head)
    catalog_delta = new["summary"]["game_bytes"] - old["summary"]["game_bytes"]
    added, gain, recovered = source_delta(baseline, old, new)
    results = json.loads(Path("build/match_results.json").read_text())["functions"]
    files = {v["source_file"] for k, v in results.items() if k.lower() in added}
    symbols = {v["symbol"] for v in results.values()}
    with sqlite3.connect(INDEX) as db:
        deferred = {v for v, in db.execute("SELECT DISTINCT va FROM events WHERE won=0")}
        reported = collections.Counter()
        wins = set()
        for va, won, payload in db.execute("SELECT va,won,payload FROM events"):
            if va in added:
                reported[va] += json.loads(payload).get("attempts") or 0
                if won:
                    wins.add(va)
    solved = deferred & added
    record = dict(head=head, baseline=baseline, elapsed=args.elapsed, tokens=args.tokens,
                  verified_bytes=gain, verified_functions=len(added), newly_catalogued_matches=recovered, catalog_bytes_delta=catalog_delta,
                  bytes_per_hour=round(gain * 3600 / args.elapsed, 1),
                  functions_per_hour=round(len(added) * 3600 / args.elapsed, 1),
                  bytes_per_million_tokens=round(gain * 1e6 / args.tokens, 1) if args.tokens else None,
                  deferred=len(deferred), solved=len(solved),
                  solved_pct=round(100 * len(solved) / len(deferred), 2) if deferred else None,
                  reported_wins=len(wins),
                  reported_attempts_per_win=round(sum(reported[v] for v in wins) / len(wins), 1) if wins else None)
    record["hints"] = {name: hint_usage(WORK / "hints" / f"{name}_queries.jsonl", baseline, added)
                       for name in ("ida", "zword")}
    print(json.dumps(record))
    record.update(measure_sources(head, files, symbols))
    print(f"{len(files)} affected units, {len(record['shared_includes'])} reused headers, "
          f"{len(record['external_names_without_annotated_definition'])} external names to resolve")
    with (WORK / "metrics.jsonl").open("a", encoding="utf8") as stream:
        print(json.dumps(record), file=stream)


if __name__ == "__main__":
    main()
