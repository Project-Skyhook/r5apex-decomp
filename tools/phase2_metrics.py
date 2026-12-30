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


def matched_prefixes(old, new, evidence):
    """Account only for new prefix bytes when a verified suffix moves to its true entry."""
    before = {r[0]: r for r in old["functions"]}
    after = {r[0]: r for r in new["functions"]}
    base = int(new["meta"]["image_base"], 16)
    if base != int(old["meta"]["image_base"], 16):
        raise ValueError("Inconsistent image bases")
    result = {}
    for line in evidence:
        fields = line.split()
        if not fields or fields[0].startswith("#") or fields[5:] not in (["command"], ["context_action"]):
            continue
        start, mid, end = (int(value, 16) - base for value in fields[2:5])
        if mid not in before or before[mid][3] not in (1, 2) or mid in after:
            continue
        prefix = before.get(start)
        prior = before[mid]
        whole = after.get(start)
        if (not start < mid < end or not prefix or prefix[3] != 0 or not whole
                or prefix[1] != mid - start or prior[1] != end - mid or whole[1] != end - start
                or prefix[2] != prior[2] or whole[2:4] != prior[2:4]
                or len(prior) < 6 or len(whole) < 6 or not prior[5] or whole[5] != prior[5]
                or start in result):
            raise ValueError(f"Invalid matched suffix at {base + mid:#x}")
        result[start] = mid
    return result


def verified_extensions(old, new):
    """Map full entry VAs to the previously verified suffixes in the same files."""
    evidence = (vm.ROOT / "config/operand_sites.tsv").read_text(encoding="ascii").splitlines()
    base = int(new["meta"]["image_base"], 16)
    return {base + start: base + mid for start, mid in matched_prefixes(old, new, evidence).items()}


def source_delta(baseline, old, new):
    """Separate new implementations from old source newly covered by the catalog."""
    base = int(new["meta"]["image_base"], 16)
    previous = {r[0]: r[1] for r in old["functions"] if r[3] in (1, 2)}
    current = {r[0]: r[1] for r in new["functions"] if r[3] in (1, 2)}
    prefixes = {a - base: b - base for a, b in verified_extensions(old, new).items()}
    retained = current.copy()
    for start, mid in prefixes.items():
        retained[mid] = current[start] - (mid - start)
    if not previous.items() <= retained.items():
        raise ValueError("Previously matched game functions changed size or disappeared")
    annotations = subprocess.check_output(
        ["git", "grep", "-h", "-E", r"^[[:space:]]*// @decomp ", baseline, "--", "src/*.cpp"])
    known = {int(v, 16) - base for v in re.findall(rb"\bva=(0x[0-9a-fA-F]+)", annotations)}
    if previous.keys() - known:
        raise ValueError("Baseline dashboard and source annotations disagree")
    if prefixes.keys() & known:
        raise ValueError("Previously annotated prefix cannot be credited twice")
    added = current.keys() - known - prefixes.keys()
    recovered = (current.keys() - previous.keys()) & known
    gain = sum(current[x] for x in added) + sum(mid - start for start, mid in prefixes.items())
    return ({hex(base + x) for x in added}, gain, len(recovered),
            {hex(base + start) for start in prefixes})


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
            data = vm.parse_ltcg_dll(obj.with_suffix(".ltcg.dll"), obj.with_suffix(".ltcg.map"), directives)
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
    added, gain, recovered, expanded = source_delta(baseline, old, new)
    results = json.loads(Path("build/match_results.json").read_text())["functions"]
    touched = added | expanded
    files = {v["source_file"] for k, v in results.items() if k.lower() in touched}
    symbols = {v["symbol"] for v in results.values()}
    with sqlite3.connect(INDEX) as db:
        deferred = {v for v, in db.execute("SELECT DISTINCT va FROM events WHERE won=0")}
        reported = collections.Counter()
        wins = set()
        for va, won, payload in db.execute("SELECT va,won,payload FROM events"):
            if va in touched:
                reported[va] += json.loads(payload).get("attempts") or 0
                if won:
                    wins.add(va)
    solved = deferred & added
    record = dict(head=head, baseline=baseline, elapsed=args.elapsed, tokens=args.tokens,
                  expanded_functions=sorted(expanded),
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
