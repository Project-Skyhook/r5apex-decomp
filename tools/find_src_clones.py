#!/usr/bin/env python3
"""
Find unclaimed game functions that are high-similarity clones of functions
ALREADY MATCHED in src/**/*.cpp!

When an unmatched function is 85-100% identical to an already-matched function
in src/, an agent can copy the matched .cpp, swap the differing constants/calls,
and reach 100.00% [EXACT MATCH] in a fraction of the time.

Usage:
    python tools/find_src_clones.py --min-size 400 --max-size 4000 --min-sim 0.85 --size-tol 16 --limit 50
    python tools/find_src_clones.py --subsys server_and_world --min-size 400 --limit 40
    python tools/find_src_clones.py --include-wip --min-sim 0.90 --json clones.json
"""

from __future__ import annotations

import argparse
import collections
import difflib
import json
import os
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

from top_unmatched import (
    VA_RE,
    _load_text_section,
    _make_disassembler,
    collect_claimed_vas,
    instruction_similarity,
    normalize_function_insns,
)

DECOMP_LINE_RE = re.compile(
    r"@decomp\b[^\n]*?\bva=(0x[0-9a-fA-F]{9,16})\b[^\n]*?(?:\bsymbol=([^\s]+))?"
)


def collect_src_va_info(src_dir: Path) -> dict[int, tuple[str, str]]:
    """Map matched VA -> (rel_path, symbol)."""
    info: dict[int, tuple[str, str]] = {}
    for dp, _dirs, fns in os.walk(src_dir):
        for fn in fns:
            if not fn.endswith(".cpp"):
                continue
            p = Path(dp, fn)
            try:
                txt = p.read_text(encoding="utf-8", errors="ignore")
            except OSError:
                continue
            rel = str(p.relative_to(ROOT)).replace("\\", "/")
            for m in DECOMP_LINE_RE.finditer(txt):
                va = int(m.group(1), 16)
                sym = m.group(2) or ""
                if va not in info:
                    info[va] = (rel, sym)
    return info


def main() -> None:
    ap = argparse.ArgumentParser(
        description="Find unclaimed functions that closely match already-matched src/ functions."
    )
    ap.add_argument("--subsys", help="Filter unmatched targets to a single subsystem")
    ap.add_argument("--min-size", type=int, default=400, help="Min unmatched function size (default 400)")
    ap.add_argument("--max-size", type=int, default=8192, help="Max unmatched function size (default 8192)")
    ap.add_argument("--min-sim", type=float, default=0.85, help="Minimum normalized similarity 0..1 (default 0.85)")
    ap.add_argument("--size-tol", type=int, default=16, help="Allowed byte size delta vs src twin (default 16)")
    ap.add_argument("--include-wip", action="store_true", help="Include functions currently in build/wip/")
    ap.add_argument("--limit", type=int, default=50, help="Max matches to display (default 50)")
    ap.add_argument("--json", dest="json_out", help="Optional path to write full JSON output")
    args = ap.parse_args()

    t0 = time.time()
    funcs_data = json.loads((ROOT / "config" / "functions.json").read_text(encoding="utf-8"))
    funcs = funcs_data["functions"] if isinstance(funcs_data, dict) else funcs_data

    src_info = collect_src_va_info(ROOT / "src")
    wip_vas = set() if args.include_wip else collect_claimed_vas(ROOT / "build" / "wip")

    # Index matched src functions by size
    matched_by_size: dict[int, list[dict]] = collections.defaultdict(list)
    unmatched: list[dict] = []

    for f in funcs:
        if f.get("status") in ("library", "sdk"):
            continue
        va = int(f["va"], 16)
        sz = int(f["size"])
        if va in src_info:
            if args.min_size - args.size_tol <= sz <= args.max_size + args.size_tol:
                matched_by_size[sz].append(f)
        else:
            if va in wip_vas:
                continue
            if not (args.min_size <= sz <= args.max_size):
                continue
            if args.subsys and f.get("subsystem") != args.subsys:
                continue
            unmatched.append(f)

    img_base, text_rva, text_bytes = _load_text_section()
    md = _make_disassembler()

    seq_cache: dict[int, list[str]] = {}

    def get_seq(f: dict) -> list[str]:
        va = int(f["va"], 16)
        s = seq_cache.get(va)
        if s is None:
            off = (va - img_base) - text_rva
            sz = int(f["size"])
            if 0 <= off and off + sz <= len(text_bytes):
                s = normalize_function_insns(md, text_bytes[off : off + sz], va)
            else:
                s = []
            seq_cache[va] = s
        return s

    hits = []
    for uf in unmatched:
        usz = int(uf["size"])
        cands = []
        for s in range(usz - args.size_tol, usz + args.size_tol + 1):
            if s in matched_by_size:
                cands.extend(matched_by_size[s])
        if not cands:
            continue

        useq = get_seq(uf)
        if not useq:
            continue

        best_sim = 0.0
        best_mf = None
        for mf in cands:
            mseq = get_seq(mf)
            if not mseq:
                continue
            sm = difflib.SequenceMatcher(None, useq, mseq, autojunk=False)
            if sm.real_quick_ratio() < args.min_sim:
                continue
            if sm.quick_ratio() < args.min_sim:
                continue
            sim = sm.ratio()
            if sim > best_sim:
                best_sim = sim
                best_mf = mf
                if sim >= 0.9999:
                    break

        if best_mf is not None and best_sim >= args.min_sim:
            mva = int(best_mf["va"], 16)
            mrel, msym = src_info[mva]
            hits.append(
                {
                    "unmatched_va": uf["va"],
                    "unmatched_size": usz,
                    "unmatched_subsys": uf.get("subsystem", ""),
                    "unmatched_name": uf.get("name", ""),
                    "sim": round(best_sim, 4),
                    "matched_va": best_mf["va"],
                    "matched_size": int(best_mf["size"]),
                    "matched_file": mrel,
                    "matched_symbol": msym,
                }
            )

    hits.sort(key=lambda h: (-h["sim"], -h["unmatched_size"]))
    dt = time.time() - t0
    total_bytes = sum(h["unmatched_size"] for h in hits)

    print(
        f"[find_src_clones] Scanned {len(unmatched)} unmatched vs {sum(len(v) for v in matched_by_size.values())} "
        f"src/ funcs in {dt:.2f}s | Hits (sim>={args.min_sim:.0%}, tol=+-{args.size_tol}B): "
        f"{len(hits)} funcs ({total_bytes:,} B recoverable)"
    )
    print(
        f"  {'SIM':>6s}  {'SIZE':>6s}  {'UNMATCHED VA':13s}  {'SUBSYS':18s}  {'MATCHED SRC FILE (TWIN VA)'}"
    )
    print("  " + "-" * 105)
    for h in hits[: args.limit]:
        print(
            f"  {h['sim']*100:5.1f}%  {h['unmatched_size']:5d}B  {h['unmatched_va']:13s}  "
            f"{h['unmatched_subsys'][:18]:18s}  {h['matched_file']} ({h['matched_va']}, {h['matched_size']}B)"
        )

    if args.json_out:
        Path(args.json_out).write_text(json.dumps(hits, indent=2), encoding="utf-8")
        print(f"[find_src_clones] Wrote {len(hits)} hits to {args.json_out}")


if __name__ == "__main__":
    main()
