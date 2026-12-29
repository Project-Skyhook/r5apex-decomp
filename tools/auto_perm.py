#!/usr/bin/env python3
"""
MSVC 14.13 local mini-permuter for 95-99.99% near-match WIP drafts.

Tests compiler flag matrices, /LTCG toggles, local variable declaration swaps,
and memory barrier insertions in parallel using verify_match.py --check-only.
Automatically saves any 100.00% [EXACT MATCH] or strictly improved variant.

Usage:
    python tools/auto_perm.py build/wip/foo.cpp
    python tools/auto_perm.py build/wip/foo.cpp --flags-only
    python tools/auto_perm.py build/wip/foo.cpp --out build/wip/foo_best.cpp --jobs 8
"""

from __future__ import annotations

import argparse
import concurrent.futures
import re
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

RESULT_RE = re.compile(
    r"^\s*\[(EXACT MATCH|DIFF \(([\d.]+)%\))\s*\]\s+(0x[0-9a-fA-F]+)\s+(\S+)\s+\(target=(\d+)B,\s+compiled=(\d+)B"
)

FLAG_PRESETS = [
    ("baseline", "", ""),
    ("ltcg", "// @decomp-ltcg\n", ""),
    ("Ob1", "// @decomp-flags /Ob1\n", ""),
    ("Ob1_ltcg", "// @decomp-ltcg\n// @decomp-flags /Ob1\n", ""),
    ("O1", "// @decomp-flags /O1\n", ""),
    ("Os", "// @decomp-flags /Os\n", ""),
    ("Oi_minus", "// @decomp-flags /Oi-\n", ""),
    ("Oy_minus", "// @decomp-flags /Oy-\n", ""),
    ("GS_minus", "// @decomp-flags /GS-\n", ""),
    ("fp_precise", "// @decomp-remove-flags /fp:fast\n// @decomp-flags /fp:precise\n", ""),
    ("fp_strict", "// @decomp-remove-flags /fp:fast\n// @decomp-flags /fp:strict\n", ""),
    ("fp_fast", "// @decomp-remove-flags /fp:precise /fp:strict\n// @decomp-flags /fp:fast\n", ""),
    ("d2SSA_off", "// @decomp-flags /d2SSAOptimizer-\n", ""),
    ("d2SSA_off_ltcg", "// @decomp-ltcg\n// @decomp-flags /d2SSAOptimizer-\n", ""),
    ("favor_INTEL64", "// @decomp-flags /favor:INTEL64\n", ""),
    ("favor_AMD64", "// @decomp-flags /favor:AMD64\n", ""),
    ("GA_noGT", "// @decomp-remove-flags /GT\n// @decomp-flags /GA\n", ""),
    ("volatile_iso", "// @decomp-flags /volatile:iso\n", ""),
    ("cpp17", "// @decomp-flags /std:c++17\n", ""),
    ("d2Qvec_off", "// @decomp-flags /d2Qvec-\n", ""),
    ("d2Loop1", "// @decomp-flags /d2Loop1\n", ""),
    ("no_ltcg", "", "STRIP_LTCG"),
]


def apply_directive(src: str, header: str, mode: str) -> str:
    if mode == "STRIP_LTCG":
        return re.sub(r"^\s*//\s*@decomp-ltcg\b.*$", "", src, flags=re.M)
    if not header:
        return src
    return header + src


def generate_local_decl_swaps(src: str, max_variants: int = 24) -> list[tuple[str, str]]:
    """Generate variants swapping adjacent simple local variable declaration lines inside @decomp functions."""
    lines = src.splitlines(keepends=True)
    # Find lines after the first @decomp annotation
    start = 0
    for i, ln in enumerate(lines):
        if "@decomp" in ln and "va=" in ln:
            start = i
            break
    decl_re = re.compile(
        r"^(\s+)(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:int|float|double|bool|char|short|long|u8|u16|u32|u64|s8|s16|s32|s64|size_t|ptrdiff_t|uintptr_t|byte|auto|[A-Z][A-Za-z0-9_]*)\s*\*?\s+[A-Za-z_][A-Za-z0-9_]*\s*=[^;]+;\s*$"
    )
    variants: list[tuple[str, str]] = []
    for i in range(start, len(lines) - 1):
        if len(variants) >= max_variants:
            break
        m1 = decl_re.match(lines[i])
        m2 = decl_re.match(lines[i + 1])
        if m1 and m2 and m1.group(1) == m2.group(1):
            # Avoid obvious dependency (var1 name used on line 2)
            var1 = re.findall(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*=", lines[i])
            if var1 and re.search(rf"\b{re.escape(var1[0])}\b", lines[i + 1]):
                continue
            swapped = lines[:i] + [lines[i + 1], lines[i]] + lines[i + 2 :]
            variants.append((f"swap_decl_L{i+1}_{i+2}", "".join(swapped)))
    return variants


def eval_variant(args_tuple: tuple[str, str, Path, str | None]) -> dict:
    name, code, tmp_dir, target_va = args_tuple
    p = tmp_dir / f"perm_{name}.cpp"
    p.write_text(code, encoding="utf-8")
    cmd = [sys.executable, str(ROOT / "tools" / "verify_match.py"), "--check-only", str(p)]
    res = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, text=True, errors="ignore")
    best = None
    for line in res.stdout.splitlines():
        m = RESULT_RE.match(line)
        if not m:
            continue
        is_exact = m.group(1) == "EXACT MATCH"
        pct = 100.0 if is_exact else float(m.group(2))
        va = m.group(3).lower()
        if target_va and va != target_va.lower():
            continue
        tbytes = int(m.group(5))
        cbytes = int(m.group(6))
        row = {
            "name": name,
            "exact": is_exact,
            "pct": pct,
            "va": va,
            "target": tbytes,
            "compiled": cbytes,
            "size_delta": abs(tbytes - cbytes),
            "code": code,
        }
        if best is None or (row["exact"] and not best["exact"]) or (row["pct"] > best["pct"]):
            best = row
    if best is None:
        return {"name": name, "exact": False, "pct": -1.0, "va": "", "target": 0, "compiled": 0, "size_delta": 999999, "code": code}
    return best


def main() -> None:
    ap = argparse.ArgumentParser(description="Parallel MSVC 14.13 mini-permuter for WIP drafts.")
    ap.add_argument("file", help="Path to WIP .cpp file")
    ap.add_argument("--va", help="Optional specific target VA hex to score")
    ap.add_argument("--flags-only", action="store_true", help="Only test compiler flag presets")
    ap.add_argument("--jobs", "-j", type=int, default=8, help="Parallel compile workers (default 8)")
    ap.add_argument("--out", help="Optional path to write best winning variant")
    args = ap.parse_args()

    src_path = Path(args.file).resolve()
    src = src_path.read_text(encoding="utf-8", errors="ignore")

    variants: list[tuple[str, str]] = []
    for name, hdr, mode in FLAG_PRESETS:
        variants.append((name, apply_directive(src, hdr, mode)))
    if not args.flags_only:
        variants.extend(generate_local_decl_swaps(src))

    t0 = time.time()
    results = []
    perm_root = ROOT / "build" / "wip" / "_perm_tmp"
    perm_root.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="p_", dir=str(perm_root)) as td:
        tmp_dir = Path(td)
        tasks = [(n, c, tmp_dir, args.va) for n, c in variants]
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
            for r in ex.map(eval_variant, tasks):
                results.append(r)

    valid = [r for r in results if r["pct"] >= 0]
    valid.sort(key=lambda r: (not r["exact"], -r["pct"], r["size_delta"]))
    dt = time.time() - t0

    base = next((r for r in results if r["name"] == "baseline"), None)
    base_pct = base["pct"] if base else -1.0
    print(f"[auto_perm] Tested {len(variants)} variants in {dt:.2f}s | Baseline: {base_pct:.2f}%")
    for r in valid[:12]:
        tag = "EXACT!" if r["exact"] else f"{r['pct']:6.2f}%"
        delta = r["pct"] - base_pct if base_pct >= 0 else 0.0
        print(f"  {tag:8s} ({delta:+6.2f}%)  {r['compiled']:5d}/{r['target']:5d}B  {r['name']}")

    if valid and args.out and (valid[0]["exact"] or valid[0]["pct"] > base_pct):
        out_p = Path(args.out)
        out_p.parent.mkdir(parents=True, exist_ok=True)
        out_p.write_text(valid[0]["code"], encoding="utf-8")
        print(f"[auto_perm] Saved best variant ({valid[0]['name']}, {valid[0]['pct']:.2f}%) -> {out_p}")


if __name__ == "__main__":
    main()
