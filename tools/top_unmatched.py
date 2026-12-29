#!/usr/bin/env python3
"""
Rank the highest-byte-yield unclaimed game functions and clone clusters across
all subsystems, filtered against LIVE src/**/*.cpp and (optionally)
build/wip/**/*.cpp.

Usage:
    python tools/top_unmatched.py                         # all subsystems summary
    python tools/top_unmatched.py --subsys client_entities --min-size 400 --limit 40
    python tools/top_unmatched.py --clusters --min-size 300 --limit 30
    python tools/top_unmatched.py --clusters --similarity --min-sim 0.85 --min-size 400
    python tools/top_unmatched.py --pair 0x1406a1230 0x1406a2340
"""

from __future__ import annotations

import argparse
import collections
import difflib
import json
import os
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# Require a complete x64 hex VA (9-16 hex digits) so doc examples like 0x140xxxxxx are ignored.
VA_RE = re.compile(r"@decomp\b[^\n]*?\bva=(0x[0-9a-fA-F]{9,16})\b")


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


def _load_text_section() -> tuple[int, int, bytes]:
    """Load r5apex.exe .text section bytes and base addresses for Capstone disassembly."""
    import pefile

    cfg = json.loads((ROOT / "decomp.json").read_text(encoding="utf-8"))
    exe_path = (ROOT / cfg["binary_path"]).resolve()
    pe = pefile.PE(str(exe_path), fast_load=True)
    img_base = pe.OPTIONAL_HEADER.ImageBase
    s_text = next(s for s in pe.sections if s.Name.rstrip(b"\x00") == b".text")
    raw = exe_path.read_bytes()
    text_bytes = raw[s_text.PointerToRawData : s_text.PointerToRawData + s_text.SizeOfRawData]
    return img_base, s_text.VirtualAddress, text_bytes


def _make_disassembler():
    from capstone import Cs, CS_ARCH_X86, CS_MODE_64

    md = Cs(CS_ARCH_X86, CS_MODE_64)
    md.detail = True
    return md


def normalize_function_insns(md, fn_bytes: bytes, va: int) -> list[str]:
    """Return a normalized sequence of (mnemonic, operand-shape) tokens for similarity matching."""
    from capstone.x86 import (
        X86_OP_IMM,
        X86_OP_MEM,
        X86_OP_REG,
        X86_REG_EBP,
        X86_REG_ESP,
        X86_REG_RBP,
        X86_REG_RIP,
        X86_REG_RSP,
    )

    sp_regs = {X86_REG_RSP, X86_REG_RBP, X86_REG_ESP, X86_REG_EBP}
    seq: list[str] = []
    for ins in md.disasm(fn_bytes, va):
        mn = ins.mnemonic
        if mn in ("nop", "int3"):
            continue
        shapes: list[str] = []
        for op in ins.operands:
            if op.type == X86_OP_REG:
                r = op.reg
                if r in sp_regs:
                    shapes.append("sp")
                else:
                    rname = ins.reg_name(r) or ""
                    if rname.startswith(("xmm", "ymm", "zmm")):
                        shapes.append(rname[:3])
                    else:
                        shapes.append(f"r{op.size}")
            elif op.type == X86_OP_MEM:
                base = op.mem.base
                idx = op.mem.index
                if base == X86_REG_RIP:
                    shapes.append(f"rip{op.size}")
                elif base in sp_regs:
                    shapes.append(f"spmem{op.size}")
                else:
                    idx_tag = f"i{op.mem.scale}" if idx else ""
                    disp_tag = "d" if op.mem.disp else ""
                    shapes.append(f"m{op.size}{idx_tag}{disp_tag}")
            elif op.type == X86_OP_IMM:
                if mn.startswith(("j", "call", "loop")):
                    shapes.append("rel")
                elif op.imm in (0, 1, -1):
                    shapes.append(f"c{op.imm}")
                else:
                    shapes.append("imm")
            else:
                shapes.append("o")
        seq.append(f"{mn}({','.join(shapes)})")
    return seq


def instruction_similarity(seq_a: list[str], seq_b: list[str]) -> float:
    """Normalized instruction + operand-shape similarity in [0.0, 1.0]."""
    if not seq_a and not seq_b:
        return 1.0
    if not seq_a or not seq_b:
        return 0.0
    sm = difflib.SequenceMatcher(None, seq_a, seq_b, autojunk=False)
    if sm.real_quick_ratio() < 0.25:
        return sm.real_quick_ratio()
    return sm.ratio()


def cluster_by_similarity(
    fns: list[dict],
    seqs: dict[int, list[str]],
    min_sim: float,
) -> list[tuple[float, float, list[dict]]]:
    """
    Partition candidate functions into verified high-similarity clusters using
    connected components over pairs with normalized similarity >= min_sim.
    Returns list of (avg_sim, min_sim_in_cluster, cluster_fns).
    """
    n = len(fns)
    if n < 2:
        return []
    vas = [int(f["va"], 16) for f in fns]
    adj: dict[int, list[tuple[int, float]]] = collections.defaultdict(list)
    pair_sims: dict[tuple[int, int], float] = {}

    for i in range(n):
        sa = seqs[vas[i]]
        for j in range(i + 1, n):
            sb = seqs[vas[j]]
            sm = difflib.SequenceMatcher(None, sa, sb, autojunk=False)
            if sm.real_quick_ratio() < min_sim:
                continue
            if sm.quick_ratio() < min_sim:
                continue
            sim = sm.ratio()
            if sim >= min_sim:
                adj[i].append((j, sim))
                adj[j].append((i, sim))
                pair_sims[(i, j)] = sim

    visited: set[int] = set()
    clusters: list[tuple[float, float, list[dict]]] = []
    for i in range(n):
        if i in visited or i not in adj:
            continue
        comp: list[int] = []
        q = collections.deque([i])
        visited.add(i)
        while q:
            u = q.popleft()
            comp.append(u)
            for v, _s in adj[u]:
                if v not in visited:
                    visited.add(v)
                    q.append(v)
        if len(comp) >= 2:
            edge_vals = [
                pair_sims[(min(a, b), max(a, b))]
                for idx_a, a in enumerate(comp)
                for b in comp[idx_a + 1 :]
                if (min(a, b), max(a, b)) in pair_sims
            ]
            avg_s = sum(edge_vals) / len(edge_vals) if edge_vals else min_sim
            min_s = min(edge_vals) if edge_vals else min_sim
            clusters.append((avg_s, min_s, [fns[idx] for idx in sorted(comp)]))
    return clusters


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
    parser.add_argument(
        "--similarity",
        action="store_true",
        help="Verify clone clusters by normalized instruction & operand-shape similarity (implies --clusters)",
    )
    parser.add_argument(
        "--min-sim",
        type=float,
        default=0.80,
        help="Minimum normalized instruction similarity for --similarity clusters (0.0-1.0, default: 0.80)",
    )
    parser.add_argument(
        "--size-tol",
        type=int,
        default=0,
        help="Optional size tolerance in bytes when grouping --similarity candidates (default: 0 = exact size)",
    )
    parser.add_argument(
        "--max-bucket",
        type=int,
        default=40,
        help="Max functions per size bucket for pairwise --similarity comparison (default: 40)",
    )
    parser.add_argument(
        "--pair",
        nargs=2,
        metavar=("VA1", "VA2"),
        help="Directly compute normalized instruction similarity between two function VAs",
    )
    args = parser.parse_args()

    db = json.loads((ROOT / "config" / "functions.json").read_text(encoding="utf-8"))

    if args.pair:
        fn_by_va = {int(f["va"], 16): f for f in db["functions"]}
        va1, va2 = int(args.pair[0], 16), int(args.pair[1], 16)
        f1, f2 = fn_by_va.get(va1), fn_by_va.get(va2)
        if not f1 or not f2:
            print(f"[top_unmatched] ERROR: VA not found in functions.json ({args.pair[0]}, {args.pair[1]})")
            return
        img_base, text_va, text_bytes = _load_text_section()
        md = _make_disassembler()
        o1 = (va1 - img_base) - text_va
        o2 = (va2 - img_base) - text_va
        s1 = normalize_function_insns(md, text_bytes[o1 : o1 + int(f1["size"])], va1)
        s2 = normalize_function_insns(md, text_bytes[o2 : o2 + int(f2["size"])], va2)
        sim = instruction_similarity(s1, s2)
        print(
            f"[top_unmatched] Pair similarity: {sim * 100.0:.2f}% | "
            f"{f1['va']} ({f1['size']}B, {len(s1)} insns) vs {f2['va']} ({f2['size']}B, {len(s2)} insns)"
        )
        return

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

    if args.similarity:
        args.clusters = True

    if not args.subsys and not args.clusters:
        print("\nRemaining unclaimed game functions in size range by subsystem:")
        rows = sorted(by_subsys.items(), key=lambda kv: sum(f["size"] for f in kv[1]), reverse=True)
        for sub, fns in rows:
            tot = sum(f["size"] for f in fns)
            print(f"  {sub:22s}  {len(fns):5d} funcs  {tot:9,d} B  (max={max(f['size'] for f in fns):,d} B)")

    if args.clusters and args.similarity:
        img_base, text_va, text_bytes = _load_text_section()
        md = _make_disassembler()

        # Group by (subsystem, size_bucket)
        tol = max(0, args.size_tol)
        buckets: dict[tuple[str, int], list[dict]] = collections.defaultdict(list)
        if tol == 0:
            for fn in unmatched:
                buckets[(fn.get("subsystem", "unknown"), int(fn["size"]))].append(fn)
        else:
            # Sliding-window buckets per subsystem sorted by size
            for sub, sub_fns in by_subsys.items():
                sub_fns_sorted = sorted(sub_fns, key=lambda f: int(f["size"]))
                group: list[dict] = []
                for fn in sub_fns_sorted:
                    if not group or int(fn["size"]) - int(group[-1]["size"]) <= tol:
                        group.append(fn)
                    else:
                        if len(group) >= 2:
                            buckets[(sub, int(group[0]["size"]))] = group
                        group = [fn]
                if len(group) >= 2:
                    buckets[(sub, int(group[0]["size"]))] = group

        cand_buckets = [
            (sum(int(f["size"]) for f in fns), sub, sz, fns)
            for (sub, sz), fns in buckets.items()
            if len(fns) >= 2
        ]
        cand_buckets.sort(reverse=True)

        seqs: dict[int, list[str]] = {}
        verified_clusters: list[tuple[int, float, float, str, list[dict]]] = []
        rejected_buckets = 0

        for _tot, sub, _sz, fns in cand_buckets:
            # Cap very large tiny-function buckets to keep runtime fast
            batch = fns[: args.max_bucket]
            for f in batch:
                va = int(f["va"], 16)
                if va not in seqs:
                    off = (va - img_base) - text_va
                    sz_f = int(f["size"])
                    if 0 <= off and off + sz_f <= len(text_bytes):
                        seqs[va] = normalize_function_insns(md, text_bytes[off : off + sz_f], va)
                    else:
                        seqs[va] = []
            comps = cluster_by_similarity(batch, seqs, args.min_sim)
            if not comps:
                rejected_buckets += 1
                continue
            for avg_s, min_s, comp_fns in comps:
                tot_bytes = sum(int(f["size"]) for f in comp_fns)
                verified_clusters.append((tot_bytes, avg_s, min_s, sub, comp_fns))

        verified_clusters.sort(key=lambda x: (x[0], x[1]), reverse=True)
        print(
            f"\nTop {args.limit} verified clone clusters (similarity >= {args.min_sim * 100.0:.0f}%, "
            f"size_tol={tol}B; {len(verified_clusters)} verified, {rejected_buckets} false-positive buckets filtered):"
        )
        for tot, avg_s, min_s, sub, fns in verified_clusters[: args.limit]:
            sz_min = min(int(f["size"]) for f in fns)
            sz_max = max(int(f["size"]) for f in fns)
            sz_lbl = f"{sz_min:5d} B" if sz_min == sz_max else f"{sz_min}-{sz_max} B"
            sample = ", ".join(f["va"] for f in fns[:5])
            more = f" (+{len(fns) - 5} more)" if len(fns) > 5 else ""
            print(
                f"  {tot:7,d} B  ({len(fns):2d} x {sz_lbl})  sim={avg_s * 100.0:5.1f}% "
                f"(min={min_s * 100.0:5.1f}%)  [{sub:18s}]  {sample}{more}"
            )
    elif args.clusters:
        buckets_exact: dict[tuple[str, int], list[dict]] = collections.defaultdict(list)
        for fn in unmatched:
            buckets_exact[(fn.get("subsystem", "unknown"), int(fn["size"]))].append(fn)
        clusters = [
            (len(fns) * sz, sub, sz, fns)
            for (sub, sz), fns in buckets_exact.items()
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
