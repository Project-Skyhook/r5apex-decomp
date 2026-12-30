"""Report game match sizes and catalog changes across verified checkpoints."""
from __future__ import annotations

import argparse
from datetime import datetime
import json
import re
import subprocess

import verify_match as vm
from phase2_metrics import matched_prefixes


DASHBOARD = "dashboard/data/progress.json"
OPERAND_SITES = "config/operand_sites.tsv"
CHECKPOINT_SUBJECT = r"^Match [0-9].* more game functions covering "
GAME_MATCH = {1, 2}
STATUS = ("unmatched", "matched", "cleaned", "library", "sdk")
BUCKETS = ("1 KiB+", "256–1023", "Under 256")


def git(*args, allow_empty=False):
    result = subprocess.run(["git", *args], cwd=vm.ROOT, stdout=subprocess.PIPE, check=False)
    if not (allow_empty and result.returncode == 1):
        result.check_returncode()
    return result.stdout


def size_buckets(sizes):
    totals = {key: {"count": 0, "bytes": 0} for key in BUCKETS}
    for size in sizes:
        key = BUCKETS[0 if size >= 1024 else 1 if size >= 256 else 2]
        totals[key]["count"] += 1
        totals[key]["bytes"] += size
    return totals


def dashboard_delta(before, after, operand_sites=(), known_source_vas=()):
    """Attribute changes relative to the previous committed dashboard."""
    prefixes = matched_prefixes(before, after, operand_sites)
    base = int(after["meta"]["image_base"], 16)
    old = {row[0]: row for row in before["functions"]}
    new = {row[0]: row for row in after["functions"]}
    known = set(known_source_vas)
    prior_matched = {rva for rva, row in old.items() if row[3] in GAME_MATCH}
    now_matched = {rva for rva, row in new.items() if row[3] in GAME_MATCH}
    new_matches = now_matched - prior_matched - prefixes.keys()
    additions = {}
    reclassified_matches = {}
    recovered_matches = {}
    for rva in sorted(new_matches):
        va = base + rva
        if rva in old and old[rva][3] >= 3:
            destination = reclassified_matches
        elif va in known:
            destination = recovered_matches
        else:
            destination = additions
        destination[hex(va)] = new[rva][1]

    classifications = []
    for rva in sorted(old.keys() & new.keys()):
        previous, current = old[rva], new[rva]
        if current[3] != previous[3] and max(current[3], previous[3]) >= 3:
            classifications.append({
                "va": hex(base + rva), "before": STATUS[previous[3]], "after": STATUS[current[3]],
                "before_bytes": previous[1], "after_bytes": current[1],
            })
    prefix_growth = {hex(base + start): mid - start for start, mid in sorted(prefixes.items())}
    old_sdk = before.get("verified_sdk", {})
    new_sdk = after.get("verified_sdk", {})
    sdk_changes = {va: {"before": old_sdk.get(va), "after": new_sdk.get(va)}
                   for va in sorted(old_sdk.keys() | new_sdk.keys()) if old_sdk.get(va) != new_sdk.get(va)}
    old_summary, new_summary = before["summary"], after["summary"]
    summary_delta = {key: new_summary[key] - old_summary[key]
                     for key in ("game_bytes", "game_funcs", "matched_bytes", "matched_funcs")}
    attributable = sum(sum(group.values()) for group in
                       (additions, reclassified_matches, recovered_matches, prefix_growth))
    return {
        "game_additions": additions,
        "game_by_size": size_buckets(additions.values()),
        "game_reclassified_matches": reclassified_matches,
        "game_recovered_matches": recovered_matches,
        "prefix_growth": prefix_growth,
        "sdk_changes": sdk_changes,
        "classifications": classifications,
        "dashboard_delta": summary_delta,
        "other_matched_bytes": summary_delta["matched_bytes"] - attributable,
    }


def annotations(ref):
    data = git("grep", "-h", "-E", r"^[[:space:]]*// @decomp ", ref, "--", "src/*.cpp", allow_empty=True)
    return {int(va, 16) for va in re.findall(rb"\bva=(0x[0-9a-fA-F]+)", data)}


def snapshot(ref):
    return json.loads(git("show", f"{ref}:{DASHBOARD}"))


def checkpoint_history(head, limit):
    lines = git("log", "--first-parent", "--format=%H%x09%cI", f"--grep={CHECKPOINT_SUBJECT}",
                "-n", str(limit), head, "--", DASHBOARD).decode().splitlines()
    return [(ref, datetime.fromisoformat(stamp)) for ref, stamp in (line.split("\t") for line in lines)]


def build_report(head, limit, working_tree=False):
    head = git("rev-parse", "--verify", head + "^{commit}").decode().strip()
    history = checkpoint_history(head, limit + 1)
    entries = []
    for i, (ref, timestamp) in enumerate(history[:limit]):
        parent = git("rev-parse", f"{ref}^").decode().strip()
        previous = history[i+1][1] if i + 1 < len(history) else datetime.fromisoformat(
            git("show", "-s", "--format=%cI", parent).decode().strip())
        operand_sites = git("show", f"{ref}:{OPERAND_SITES}").decode("ascii").splitlines()
        delta = dashboard_delta(snapshot(parent), snapshot(ref), operand_sites, annotations(parent))
        entries.append(dict(commit=ref, timestamp=timestamp.isoformat(),
                            elapsed_seconds=(timestamp - previous).total_seconds(), **delta))
    elapsed = sum(item["elapsed_seconds"] for item in entries)
    game = sum(sum(item["game_additions"].values()) for item in entries)
    prefixes = sum(sum(item["prefix_growth"].values()) for item in entries)
    reclassified = sum(sum(item["game_reclassified_matches"].values()) for item in entries)
    result = {
        "checkpoints": entries,
        "totals": {
            "game_by_size": size_buckets(size for item in entries for size in item["game_additions"].values()),
            "prefix_bytes": prefixes,
            "reclassified_match_bytes": reclassified,
            "elapsed_seconds": elapsed,
            "game_bytes_per_hour": (game + prefixes) * 3600 / elapsed if elapsed > 0 else None,
            "game_bytes_per_hour_with_reclassification":
                (game + prefixes + reclassified) * 3600 / elapsed if elapsed > 0 else None,
        },
    }
    if working_tree:
        current = json.loads((vm.ROOT / DASHBOARD).read_text(encoding="utf-8"))
        sites = (vm.ROOT / OPERAND_SITES).read_text(encoding="ascii").splitlines()
        result["working_tree"] = dict(base_commit=head,
                                      **dashboard_delta(snapshot(head), current, sites, annotations(head)))
    return result


def print_report(report):
    print("Checkpoint   1 KiB+ (n/B)   256–1023 (n/B)   <256 (n/B)    Reclass B   Prefix B   SDK Δn/ΔB")
    entries = report["checkpoints"]
    if "working_tree" in report:
        entries = [*entries, dict(commit="working", **report["working_tree"])]
    for row in entries:
        buckets = [f"{item['count']}/{item['bytes']:,}" for item in row["game_by_size"].values()]
        sdk_added = sum(change["before"] is None for change in row["sdk_changes"].values())
        sdk_removed = sum(change["after"] is None for change in row["sdk_changes"].values())
        sdk_bytes = sum((change["after"] or 0) - (change["before"] or 0)
                        for change in row["sdk_changes"].values())
        print(f"{row['commit'][:8]:10} {buckets[0]:>14} {buckets[1]:>16} {buckets[2]:>13}  "
              f"{sum(row['game_reclassified_matches'].values()):>10,} "
              f"{sum(row['prefix_growth'].values()):>10,}   {sdk_added-sdk_removed:+}/{sdk_bytes:+,}")
        if row["game_recovered_matches"] or row["other_matched_bytes"]:
            recovered = sum(row["game_recovered_matches"].values())
            print(f"  Existing source newly catalogued {recovered:,} B, "
                  f"other matched byte change {row['other_matched_bytes']:+,} B")
    rate = report["totals"]["game_bytes_per_hour"]
    if rate is not None:
        inclusive = report["totals"]["game_bytes_per_hour_with_reclassification"]
        print(f"Verified game throughput {rate:,.0f} B/hour, {inclusive:,.0f} B/hour including reclassification.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--head", default="HEAD")
    parser.add_argument("--limit", type=int, default=10, help="Maximum number of verified checkpoints")
    parser.add_argument("--working-tree", action="store_true", help="Also compare the on-disk dashboard to --head")
    parser.add_argument("--json", action="store_true", help="Emit JSON on stdout")
    args = parser.parse_args()
    if args.limit < 1:
        parser.error("--limit must be positive")
    try:
        report = build_report(args.head, args.limit, args.working_tree)
    except (OSError, subprocess.CalledProcessError, ValueError) as exc:
        parser.error(str(exc))
    if args.json:
        print(json.dumps(report, indent=2))
    else:
        print_report(report)


if __name__ == "__main__":
    main()
