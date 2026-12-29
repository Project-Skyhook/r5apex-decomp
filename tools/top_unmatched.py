#!/usr/bin/env python3
"""
Rank the highest-byte-yield unclaimed game functions and identical-size clone
clusters across all subsystems, filtered against LIVE src/**/*.cpp and
(optionally) build/wip/**/*.cpp.

Usage:
    python tools/top_unmatched.py                         # all subsystems summary
    python tools/top_unmatched.py --subsys client_entities --min-size 400 --limit 40
    python tools/top_unmatched.py --clusters --min-size 300 --limit 30
"""

from __future__ import annotations

import argparse
import collections
import json
import os
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VA_RE = re.compile(r"@decomp\b[^\n]*?\bva=(0x[0-9a-fA-F]+)")


def collect_claimed_vas(directory: Path) -> set[int]:
    claimed: set[int] = set()
    if not directory.is_dir():
        return claimed
    for dp, _dirs, fns in os.walk(directory):
        for fn in fns:
            if fn.endswith((".cpp", ".h", ".hpp")):
                try:
                    txt = Path(dp, fn).read_text(encoding="utf-8", errors="ignore")
                except OSError:
                    continue
                for m in VA_RE.finditer(txt):
                    claimed.add(int(m.group(1), 16))
    return claimed


def main() -> None:
    parser = argparse.ArgumentParser(description="Find highest-yield unclaimed r5apex.exe functions.")
    parser.add_argument("--subsys", default=None, help="Filter to a single subsystem ID")
    parser.add_argument("--min-va", default=None, help="Minimum VA hex (e.g. 0x140600000)")
    parser.add_argument("--max-va", default=None, help="Maximum VA hex (e.g. 0x140780000)")
    parser.add_argument("--min-size", type=int, default=400, help="Minimum function size in bytes (default: 400)")
    parser.add_argument("--max-size", type=int, default=65536, help="Maximum function size in bytes (default: 65536)")
    parser.add_argument("--limit", type=int, default=30, help="Number of results to show (default: 30)")
    parser.add_argument("--include-wip", action="store_true", help="Include functions currently in build/wip/")
    parser.add_argument("--clusters", action="store_true", help="Rank identical-size function clusters")
    args = parser.parse_args()

    db = json.loads((ROOT / "config" / "functions.json").read_text(encoding="utf-8"))
    claimed_src = collect_claimed_vas(ROOT / "src")
    claimed_wip = set() if args.include_wip else collect_claimed_vas(ROOT / "build" / "wip")
    claimed = claimed_src | claimed_wip

    min_va = int(args.min_va, 16) if args.min_va else None
    max_va = int(args.max_va, 16) if args.max_va else None

    unmatched: list[dict] = []
    by_subsys: dict[str, list[dict]] = collections.defaultdict(list)
    for fn in db["functions"]:
        if fn.get("status") in ("library", "sdk"):
            continue
        va = int(fn["va"], 16)
        if va in claimed:
            continue
        sz = int(fn["size"])
        sub = fn.get("subsystem", "unknown")
        if args.subsys and sub != args.subsys:
            continue
        if min_va is not None and va < min_va:
            continue
        if max_va is not None and va >= max_va:
            continue
        if not (args.min_size <= sz <= args.max_size):
            continue
        unmatched.append(fn)
        by_subsys[sub].append(fn)

    print(
        f"[top_unmatched] Claimed: {len(claimed_src)} in src/, {len(claimed_wip)} in build/wip/ | "
        f"Matching filter ({args.min_size}..{args.max_size}B): {len(unmatched)} funcs "
        f"({sum(f['size'] for f in unmatched):,} B)"
    )

    if not args.subsys and not args.clusters:
        print("\nRemaining unclaimed game functions in size range by subsystem:")
        rows = sorted(by_subsys.items(), key=lambda kv: sum(f["size"] for f in kv[1]), reverse=True)
        for sub, fns in rows:
            tot = sum(f["size"] for f in fns)
            print(f"  {sub:22s}  {len(fns):5d} funcs  {tot:9,d} B  (max={max(f['size'] for f in fns):,d} B)")

    if args.clusters:
        buckets: dict[tuple[str, int], list[dict]] = collections.defaultdict(list)
        for fn in unmatched:
            buckets[(fn.get("subsystem", "unknown"), int(fn["size"]))].append(fn)
        clusters = [
            (len(fns) * sz, sub, sz, fns)
            for (sub, sz), fns in buckets.items()
            if len(fns) >= 2
        ]
        clusters.sort(reverse=True)
        print(f"\nTop {args.limit} identical-size clusters:")
        for tot, sub, sz, fns in clusters[: args.limit]:
            sample = ", ".join(f["va"] for f in fns[:5])
            more = f" (+{len(fns) - 5} more)" if len(fns) > 5 else ""
            print(f"  {tot:7,d} B  ({len(fns):2d} x {sz:5d} B)  [{sub:18s}]  {sample}{more}")
    else:
        unmatched.sort(key=lambda f: int(f["size"]), reverse=True)
        print(f"\nTop {args.limit} largest unclaimed functions:")
        for fn in unmatched[: args.limit]:
            print(
                f"  {fn['va']}  {int(fn['size']):6,d} B  [{fn.get('subsystem', 'unknown'):18s}]  {fn.get('name', '')}"
            )


if __name__ == "__main__":
    main()
