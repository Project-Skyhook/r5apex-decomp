#!/usr/bin/env python3
"""
Near-match dashboard for build/wip/**/*.cpp candidates.

Compiles and verifies WIP units read-only (never modifies WIP files, never
writes build/match_results.json or dashboard/data/progress.json), then ranks
near-matches by recoverable bytes — with a dedicated spotlight on 95-99.99%
candidates and register-allocation / scheduling diagnostics.

Usage:
    python tools/wip_dashboard.py
    python tools/wip_dashboard.py --min-pct 95 --limit 40
    python tools/wip_dashboard.py --filter ce2_ --include-exact
    python tools/wip_dashboard.py --dir build/wip/ag_vgui_big --json build/wip_report.json
"""

from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import json
import os
import re
import sys
import time
from functools import lru_cache
from pathlib import Path

import pefile

TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

import verify_match as vm  # noqa: E402

ROOT = vm.ROOT
VA_RE = re.compile(r"@decomp\b[^\n]*?\bva=(0x[0-9a-fA-F]{9,16})\b")


def draft_object(build, cpp, rel_wip, incremental):
    key = (hashlib.sha256(os.fsencode(cpp)).hexdigest()[:16] if incremental
           else hashlib.md5(rel_wip.encode("utf-8")).hexdigest()[:8])
    return build / "obj" / "_wip_dash" / f"{key}_{cpp.stem}.obj"


def fingerprint(paths):
    h = hashlib.sha256()
    for path in paths:
        h.update(os.fsencode(path) + b"\0")
        h.update(hashlib.sha256(path.read_bytes()).digest())
    return h.hexdigest()


def cache_keys(cl, env, includes):
    """Cache only draft build products. Always compare with the live executable."""
    search = vm.portable_include(cl) or env.get("INCLUDE", "")
    system = [Path(d) for d in search.split(os.pathsep) if d]
    binaries = [p for p in cl.parent.iterdir() if p.suffix.lower() in (".exe", ".dll")]
    sdk = [p for d in system for p in d.rglob("*") if p.is_file()]
    compiler = fingerprint([Path(__file__), Path(vm.__file__), *sorted(binaries), *sorted(sdk)])
    options = [env.get(k) for k in ("CL", "_CL_", "LINK", "_LINK_")]
    roots = tuple(includes + system)

    @lru_cache(None)
    def header(path):
        return source(path, path.read_bytes())

    def source(path, data):
        if re.search(rb"__(?:DATE|TIME|TIMESTAMP)__|#\s*import\b|\\\r?\n\s*#\s*include", data):
            return None
        h = hashlib.sha256(data)
        for line in re.findall(rb"(?m)^\s*#\s*include\b([^\n]*)", data):
            m = re.match(rb'\s*([<"])([^>"]+)[>"]', line)
            if not m:
                return None
            name = os.fsdecode(m[2])
            dirs = (path.parent, *roots) if m[1] == b'"' else roots
            dep = next((d / name for d in dirs if (d / name).is_file()), None)
            if not dep:
                return None
            dep = dep.resolve()
            h.update(os.fsencode(dep) + b"\0")
            if not any(root in dep.parents for root in system):
                digest = header(dep)
                if digest is None:
                    return None
                h.update(digest)
        return h.digest()

    def key(cpp, flags, ltcg):
        if any(options) or any(f.lower().startswith(("/fi", "/i", "/yu")) for f in flags):
            return None
        try:
            value = source(cpp, cpp.read_bytes())
        except (OSError, RecursionError):
            return None
        if value is None:
            return None
        inputs = [compiler, str(cpp), search, flags, ltcg, value.hex()]
        return hashlib.sha256(json.dumps(inputs).encode()).hexdigest()

    return key


def collect_src_vas(src_dir: Path) -> set[int]:
    claimed: set[int] = set()
    if not src_dir.is_dir():
        return claimed
    for dp, _dirs, fns in os.walk(src_dir):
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
    t0 = time.time()
    parser = argparse.ArgumentParser(description="Rank build/wip near-match candidates by recoverable bytes.")
    parser.add_argument("--dir", default=None, help="Directory to scan (default: build/wip)")
    parser.add_argument("--filter", default=None, help="Case-insensitive substring filter on relative path or symbol")
    parser.add_argument("--min-pct", type=float, default=0.0, help="Minimum match percentage (default: 0.0)")
    parser.add_argument("--max-pct", type=float, default=99.99, help="Maximum match percentage (default: 99.99)")
    parser.add_argument("--include-exact", action="store_true", help="Include 100%% exact WIPs (sets max-pct=100)")
    parser.add_argument("--include-promoted", action="store_true", help="Include VAs already present in src/")
    parser.add_argument("--min-size", type=int, default=0, help="Minimum target function size in bytes (default: 0)")
    parser.add_argument(
        "--sort",
        choices=("recoverable", "pct", "diff", "size"),
        default="recoverable",
        help="Sort order (default: recoverable = target_size desc)",
    )
    parser.add_argument("--limit", type=int, default=40, help="Max rows to print per table (default: 40)")
    parser.add_argument("--jobs", "-j", type=int, default=max(2, (os.cpu_count() or 4)), help="Parallel compile jobs")
    parser.add_argument("--cl", default=None, help="Explicit path to MSVC x64 cl.exe")
    parser.add_argument("--incremental", action="store_true", help="Reuse unchanged draft objects only")
    parser.add_argument("--json", dest="json_out", default=None, help="Optional path to write full JSON report")
    args = parser.parse_args()

    if args.include_exact:
        args.max_pct = 100.0

    cfg = vm.load_config()
    exe_path = (ROOT / cfg["binary_path"]).resolve()
    src_dir = ROOT / cfg["paths"]["src_dir"]
    build_dir = ROOT / cfg["paths"]["build_dir"]
    funcs_db_path = ROOT / cfg["paths"]["functions_db"]
    wip_dir = Path(args.dir).resolve() if args.dir else (build_dir / "wip")

    if not wip_dir.exists():
        print(f"[wip_dashboard] No WIP directory found at {wip_dir}")
        return

    cl_path, vcvars_path, cl_label = vm.find_msvc_cl(args.cl)
    if not cl_path:
        print("[wip_dashboard] ERROR: No MSVC x64 cl.exe found.")
        sys.exit(1)

    msvc_env = vm.capture_vcvars_env(vcvars_path)
    pe = pefile.PE(str(exe_path), fast_load=True)
    img_base = pe.OPTIONAL_HEADER.ImageBase
    secs = {s.Name.rstrip(b"\x00").decode("latin1"): s for s in pe.sections}
    s_text = secs[".text"]
    raw = exe_path.read_bytes()
    text_va = s_text.VirtualAddress
    text_bytes = raw[s_text.PointerToRawData : s_text.PointerToRawData + s_text.SizeOfRawData]

    func_by_va: dict[int, dict] = {}
    if funcs_db_path.exists():
        db = json.loads(funcs_db_path.read_text(encoding="utf-8"))
        for f in db["functions"]:
            func_by_va[int(f["va"], 16)] = f

    src_vas = collect_src_vas(src_dir)
    default_flags = list(cfg["expected_compiler"]["default_flags"])
    include_dirs = [src_dir, src_dir / "common", src_dir / "public"]
    cache_key = cache_keys(cl_path, msvc_env, include_dirs) if args.incremental else None
    reused = set()

    cpp_files = sorted(wip_dir.rglob("*.cpp"))
    flt = args.filter.lower() if args.filter else None

    work_items = []
    draft_versions = {}
    for cpp in cpp_files:
        try:
            rel_wip = str(cpp.relative_to(wip_dir)).replace("\\", "/")
        except ValueError:
            rel_wip = cpp.name
        try:
            before = cpp.stat()
            extra_flags, remove_flags, use_ltcg, directives = vm.parse_directives(cpp)
        except FileNotFoundError:
            continue
        if not directives:
            continue
        if not args.include_promoted and all(
            re.fullmatch(r"0x[0-9a-fA-F]+", d["va"]) and int(d["va"], 16) in src_vas
            for d in directives
        ):
            continue
        if flt and flt not in rel_wip.lower() and not any(flt in d["symbol"].lower() for d in directives):
            continue
        remove_set = set(remove_flags)
        unit_flags = [f for f in default_flags if f not in remove_set] + extra_flags
        obj_path = draft_object(build_dir, cpp, rel_wip, args.incremental)
        draft_versions[cpp] = before
        work_items.append((cpp, rel_wip, obj_path, unit_flags, use_ltcg, directives))

    def _compile_task(item):
        cpp, rel_wip, obj_path, flags, use_ltcg, directives = item
        key = cache_key(cpp, flags, use_ltcg) if cache_key else None
        stamp = obj_path.with_suffix(".sha256")
        dll_path = obj_path.with_suffix(".ltcg.dll") if use_ltcg else None
        map_path = obj_path.with_suffix(".ltcg.map") if use_ltcg else None
        products = [dll_path, map_path] if use_ltcg else [obj_path]
        if key and stamp.exists():
            try:
                if stamp.read_text() == key + fingerprint(products):
                    reused.add(cpp)
                    return cpp, rel_wip, obj_path, directives, True, "", use_ltcg, dll_path, map_path
            except OSError:
                pass
        if cache_key:
            stamp.unlink(missing_ok=True)
        if use_ltcg:
            ok, out, dll_path, map_path = vm.compile_ltcg_unit(
                cl_path, cpp, obj_path, flags, include_dirs, directives, env=msvc_env
            )
        else:
            ok, out = vm.compile_unit(cl_path, None, cpp, obj_path, flags, include_dirs, env=msvc_env)
        if ok and key and key == cache_key(cpp, flags, use_ltcg):
            stamp.write_text(key + fingerprint(products))
        return cpp, rel_wip, obj_path, directives, ok, out, use_ltcg, dll_path, map_path

    best_by_va: dict[str, dict] = {}
    counts = {}
    diagnostic_inputs = {}
    compile_failed = 0
    missing_syms = 0

    with concurrent.futures.ThreadPoolExecutor(max_workers=min(args.jobs, max(1, len(work_items)))) as ex:
        for cpp, rel_wip, obj_path, directives, ok, out, use_ltcg, dll_path, map_path in ex.map(
            _compile_task, work_items
        ):
            # Concurrent searches replace or remove temporary drafts during a scan.
            # Only report results for the version whose directives we parsed.
            try:
                current = cpp.stat()
            except FileNotFoundError:
                continue
            before = draft_versions[cpp]
            if (current.st_mtime_ns, current.st_size) != (before.st_mtime_ns, before.st_size):
                continue
            if not ok:
                compile_failed += 1
                continue
            try:
                obj_syms = vm.parse_ltcg_dll(dll_path, map_path, directives) if use_ltcg else vm.parse_coff_obj(obj_path)
            except Exception:
                compile_failed += 1
                continue

            for d in directives:
                sym = d["symbol"]
                if flt and flt not in rel_wip.lower() and flt not in sym.lower():
                    continue
                if sym not in obj_syms:
                    missing_syms += 1
                    continue
                try:
                    va = int(d["va"], 16)
                except ValueError:
                    continue
                in_src = va in src_vas
                if in_src and not args.include_promoted:
                    continue

                fn_meta = func_by_va.get(va)
                rva = va - img_base
                target_sz = int(fn_meta["size"]) if fn_meta else len(obj_syms[sym]["bytes"])
                if target_sz < args.min_size:
                    continue
                t_off = rva - text_va
                target_bytes = text_bytes[t_off : t_off + target_sz]
                comp = obj_syms[sym]
                cmp_res = vm.compare_bytes(
                    target_bytes,
                    comp["bytes"],
                    comp["reloc_mask"],
                    relocs=comp["relocs"],
                    rva=rva,
                    raw_exe=raw,
                    secs=secs,
                )
                pct = cmp_res["match_pct"]
                if not (args.min_pct <= pct <= args.max_pct):
                    continue

                key = f"0x{va:x}"
                counts[key] = counts.get(key, 0) + 1
                cur = best_by_va.get(key)
                if cur and (pct, -cmp_res["mismatch_count"]) <= (cur["match_pct"], -cur["diff_bytes"]):
                    continue
                # Instruction alignment can be expensive. Diagnose only the winning variant.
                diagnostic_inputs[key] = (target_bytes, comp["bytes"], comp["reloc_mask"])
                const_count = len(cmp_res["const_mismatches"])
                best_by_va[key] = {
                    "va": f"0x{va:x}",
                    "symbol": sym,
                    "file": rel_wip,
                    "subsystem": (fn_meta.get("subsystem") if fn_meta else d.get("subsys")) or "unknown",
                    "ltcg": use_ltcg,
                    "in_src": in_src,
                    "exact": cmp_res["exact"],
                    "match_pct": pct,
                    "target_size": cmp_res["target_size"],
                    "compiled_size": cmp_res["compiled_size"],
                    "size_delta": cmp_res["compiled_size"] - cmp_res["target_size"],
                    "diff_bytes": cmp_res["mismatch_count"],
                    "recoverable_bytes": 0 if in_src else cmp_res["target_size"],
                    "diag": f"const-diff({const_count})" if const_count else "",
                    "updated": int(current.st_mtime),
                    "offsets": [m[0] for m in cmp_res["first_mismatches"][:6]],
                }

    deduped = list(best_by_va.values())
    if cache_key:
        print(f"[wip_dashboard] Reused {len(reused)} of {len(work_items)} draft units")
    for e in deduped:
        key = e["va"]
        e["variants"] = counts[key]
        if not e["exact"]:
            diag = vm.diagnose_mismatch(int(key, 16), *diagnostic_inputs[key])
            e["diag"] = "; ".join(filter(None, (e["diag"], diag["summary"])))

    def _sort_key(e: dict):
        if args.sort == "pct":
            return (e["match_pct"], e["recoverable_bytes"], -e["diff_bytes"])
        if args.sort == "diff":
            return (-e["diff_bytes"], e["recoverable_bytes"])
        if args.sort == "size":
            return (e["target_size"], e["match_pct"])
        # Default: recoverable bytes desc, then pct desc
        return (e["recoverable_bytes"], e["match_pct"], -e["diff_bytes"])

    deduped.sort(key=_sort_key, reverse=True)
    sweet_spot = [e for e in deduped if 95.0 <= e["match_pct"] < 100.0]
    exact_ready = [e for e in deduped if e["exact"] and not e["in_src"]]

    print(
        f"[wip_dashboard] Compiler: {cl_label} | Scanned {len(work_items)} WIP units in {time.time() - t0:.2f}s | "
        f"Unique VAs: {len(deduped)} (compile_fail={compile_failed}, missing_sym={missing_syms})"
    )
    print(
        f"[wip_dashboard] Near-match 95-99.99%: {len(sweet_spot)} funcs "
        f"({sum(e['recoverable_bytes'] for e in sweet_spot):,} B recoverable) | "
        f"All filtered: {len(deduped)} funcs ({sum(e['recoverable_bytes'] for e in deduped):,} B recoverable)"
    )
    if exact_ready:
        print(
            f"[wip_dashboard] Ready-to-promote 100% exact in WIP: {len(exact_ready)} funcs "
            f"({sum(e['recoverable_bytes'] for e in exact_ready):,} B)"
        )

    def _print_table(title: str, rows: list[dict], limit: int) -> None:
        if not rows:
            return
        print(f"\n{title} (showing {min(len(rows), limit)}/{len(rows)}):")
        print(
            f"  {'PCT':>6s}  {'TARGET':>7s}  {'COMP':>7s}  {'DIFF':>5s}  {'VA':11s}  "
            f"{'SUBSYS':16s}  {'FILE / SYMBOL'}"
        )
        print("  " + "-" * 102)
        for e in rows[:limit]:
            ltcg_tag = " [LTCG]" if e["ltcg"] else ""
            src_tag = " [IN SRC]" if e["in_src"] else ""
            print(
                f"  {e['match_pct']:5.2f}%  {e['target_size']:6,d}B  {e['compiled_size']:6,d}B  "
                f"{e['diff_bytes']:4d}B  {e['va']:11s}  {e['subsystem'][:16]:16s}  "
                f"{e['file']} :: {e['symbol']}{ltcg_tag}{src_tag}"
            )
            if e["diag"]:
                print(f"          diag: {e['diag']}")

    _print_table("Near-Match Spotlight (95.00% - 99.99%, ranked by recoverable bytes)", sweet_spot, args.limit)
    if args.min_pct < 95.0 or args.include_exact:
        others = [e for e in deduped if not (95.0 <= e["match_pct"] < 100.0)]
        _print_table("Other WIP Candidates", others, min(args.limit, 25))

    if args.json_out:
        out_p = Path(args.json_out)
        out_p.parent.mkdir(parents=True, exist_ok=True)
        payload = {
            "generated_at": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
            "compiler": cl_label,
            "wip_dir": str(wip_dir),
            "incremental": args.incremental,
            "sweet_spot_count": len(sweet_spot),
            "sweet_spot_recoverable_bytes": sum(e["recoverable_bytes"] for e in sweet_spot),
            "candidates": deduped,
        }
        out_p.write_text(json.dumps(payload, indent=2), encoding="utf-8")
        print(f"\n[wip_dashboard] Wrote JSON report to {out_p}")


if __name__ == "__main__":
    main()
