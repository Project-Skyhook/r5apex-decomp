#!/usr/bin/env python3
"""
Rank unclaimed game functions by "matchability" (highest byte yield per minute):
- High % of direct callees already matched in src/
- Low branch / basic-block density (clean straight-line or simple loop CFGs)
- Low SIMD/AVX complexity
- Clear string literals (instant Source-engine context)

Usage:
    python tools/find_easy_unmatched.py --min-size 400 --max-size 2500 --limit 40
    python tools/find_easy_unmatched.py --subsys weapons_and_combat --min-size 400 --max-size 2000 --limit 30
    python tools/find_easy_unmatched.py --min-size 400 --max-size 2500 --json easy.json
    python tools/find_easy_unmatched.py --repetition --skip-claimed --include-wip --max-size 12000
    python tools/find_easy_unmatched.py --callers --include-wip --min-size 1 --max-size 255
"""

from __future__ import annotations

import argparse
import json
import re
import sys
import time
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

from top_unmatched import _load_text_section, _make_disassembler, collect_claimed_vas
from scaffold_func import collect_live_src_symbols, try_read_cstring, va_to_raw


def repeated_windows(tokens):
    """Fraction of four-instruction windows seen earlier in the same function."""
    if len(tokens) < 5:
        return 0.0
    windows = zip(tokens, tokens[1:], tokens[2:], tokens[3:])
    return 1 - len(set(windows)) / (len(tokens) - 3)


def count_callers(functions, matched, text_start, text, md):
    """Estimate direct callers from live source addresses, counting each caller once."""
    counts = Counter()
    for fn in functions:
        va, size = int(fn["va"], 16), int(fn["size"])
        off = va - text_start
        if va not in matched or off < 0 or off + size > len(text):
            continue
        destinations = set()
        for _, _, mnemonic, operand in md.disasm_lite(text[off:off + size], va):
            if mnemonic in ("call", "jmp") and re.fullmatch(r"0x[0-9a-fA-F]+", operand):
                target = int(operand, 16)
                if not va <= target < va + size:
                    destinations.add(target)
        counts.update(destinations)
    return counts


def main() -> None:
    import pefile
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_REG_RIP

    ap = argparse.ArgumentParser(description="Rank unclaimed game functions by matchability.")
    ap.add_argument("--subsys", help="Filter to a single subsystem")
    ap.add_argument("--skip-claimed", action="store_true", help="Exclude active and deferred worker claims")
    ap.add_argument("--repetition", action="store_true", help="Prioritize repeated instruction sequences")
    ap.add_argument("--callers", action="store_true", help="Rank by distinct live direct callers, then score")
    ap.add_argument("--min-size", type=int, default=400, help="Min size in bytes (default 400)")
    ap.add_argument("--max-size", type=int, default=2500, help="Max size in bytes (default 2500)")
    ap.add_argument("--include-wip", action="store_true", help="Include functions with existing build/wip/")
    ap.add_argument("--limit", type=int, default=40, help="Max results to display (default 40)")
    ap.add_argument("--json", dest="json_out", help="Optional JSON output path")
    args = ap.parse_args()

    t0 = time.time()
    db = json.loads((ROOT / "config" / "functions.json").read_text(encoding="utf-8"))
    src_syms = collect_live_src_symbols(ROOT / "src")
    claimed_src = collect_claimed_vas(ROOT / "src")
    claimed_wip = set() if args.include_wip else collect_claimed_vas(ROOT / "build" / "wip")
    claimed = claimed_src | claimed_wip
    if args.skip_claimed:
        for path in (ROOT / "build/phase2/claims").glob("*"):
            if re.fullmatch(r"[0-9a-fA-F]+", path.name):
                claimed.add(int(path.name, 16))

    cfg = json.loads((ROOT / "decomp.json").read_text(encoding="utf-8"))
    exe_path = (ROOT / cfg["binary_path"]).resolve()
    pe = pefile.PE(str(exe_path), fast_load=True)
    img_base = pe.OPTIONAL_HEADER.ImageBase
    raw = exe_path.read_bytes()
    _, text_rva, text_bytes = _load_text_section()
    md = _make_disassembler()

    scored = []
    for fn in db["functions"]:
        if fn.get("status") in ("library", "sdk"):
            continue
        va = int(fn["va"], 16)
        if va in claimed:
            continue
        sz = int(fn["size"])
        if not (args.min_size <= sz <= args.max_size):
            continue
        sub = fn.get("subsystem", "unknown")
        if args.subsys and sub != args.subsys:
            continue

        off = (va - img_base) - text_rva
        if off < 0 or off + sz > len(text_bytes):
            continue

        n_insns = 0
        n_branches = 0
        n_simd = 0
        n_avx = 0
        callees = set()
        matched_callees = set()
        n_strings = 0
        tokens = []

        for ins in md.disasm(text_bytes[off : off + sz], va):
            n_insns += 1
            mn = ins.mnemonic
            if args.repetition and mn not in ("nop", "int3"):
                tokens.append((mn, re.sub(r"0x[0-9a-f]+", "#", ins.op_str)))
            if mn.startswith("j") and mn != "jmp":
                n_branches += 1
            if mn.startswith("v"):
                n_avx += 1
            elif any(mn.endswith(suf) for suf in ("ps", "pd", "ss", "sd")) or mn.startswith(("movap", "movup", "shufp", "unpck")):
                n_simd += 1
            if mn in ("call", "jmp") and ins.operands and ins.operands[0].type == X86_OP_IMM:
                tgt = ins.operands[0].imm
                if not (va <= tgt < va + sz):
                    callees.add(tgt)
                    if tgt in src_syms:
                        matched_callees.add(tgt)
            for op in ins.operands:
                if op.type == X86_OP_MEM and op.mem.base == X86_REG_RIP:
                    tgt = ins.address + ins.size + op.mem.disp
                    roff, sec = va_to_raw(pe, img_base, tgt)
                    if sec in (".rdata", ".data") and roff is not None:
                        if try_read_cstring(raw, roff) is not None:
                            n_strings += 1

        if n_insns == 0:
            continue

        branch_density = n_branches / max(1, n_insns)
        simd_density = n_simd / max(1, n_insns)
        callee_cov = (len(matched_callees) / len(callees)) if callees else 0.7

        # Higher score = bigger byte payoff + cleaner CFG + known callees + strings - SIMD/AVX penalty
        ease = (
            1.0
            + 0.8 * callee_cov
            + min(0.5, n_strings * 0.08)
            - 3.5 * branch_density
            - 2.0 * simd_density
            - (1.5 if n_avx > 0 else 0.0)
        )
        score = sz * max(0.05, ease)
        if args.repetition:
            # Repeated field pushes and table entries often share one inline
            # helper. Penalize branches and avoid rewarding alignment padding.
            if len(tokens) < n_insns / 2:
                continue
            score = 100 * (repeated_windows(tokens) - 2 * n_branches / len(tokens))
        scored.append(
            {
                "va": fn["va"],
                "size": sz,
                "subsystem": sub,
                "name": fn.get("name", ""),
                "score": round(score, 1),
                "insns": n_insns,
                "branches": n_branches,
                "simd": n_simd,
                "callees": len(callees),
                "matched_callees": len(matched_callees),
                "strings": n_strings,
            }
        )

    if args.callers:
        counts = count_callers(db["functions"], claimed_src, img_base + text_rva, text_bytes, md)
        for row in scored:
            row["callers"] = counts[int(row["va"], 16)]
    scored.sort(key=lambda r: (-r.get("callers", 0), -r["score"]))
    dt = time.time() - t0
    print(
        f"[find_easy_unmatched] Scored {len(scored)} unclaimed funcs ({args.min_size}..{args.max_size}B) in {dt:.2f}s"
    )
    print(
        ("  CALLERS" if args.callers else "") +
        f"  {'SCORE':>7s}  {'SIZE':>6s}  {'VA':13s}  {'BR':>3s}  {'SIMD':>4s}  {'CALLS':>7s}  {'STR':>3s}  {'SUBSYS':18s}  NAME"
    )
    print("  " + "-" * 105)
    for r in scored[: args.limit]:
        cstr = f"{r['matched_callees']}/{r['callees']}"
        print(
            (f"  {r['callers']:7d}" if args.callers else "") +
            f"  {r['score']:7.1f}  {r['size']:5d}B  {r['va']:13s}  {r['branches']:3d}  {r['simd']:4d}  "
            f"{cstr:>7s}  {r['strings']:3d}  {r['subsystem'][:18]:18s}  {r['name'][:36]}"
        )

    if args.json_out:
        Path(args.json_out).write_text(json.dumps(scored, indent=2), encoding="utf-8")
        print(f"[find_easy_unmatched] Wrote {len(scored)} ranked funcs to {args.json_out}")


if __name__ == "__main__":
    main()
