#!/usr/bin/env python3
"""
Compile decomp C++ units with MSVC x64, extract per-function machine code and
relocations from the generated COFF .obj files, and compare byte-for-byte
against r5apex.exe.

Directive syntax in src/**/*.cpp:
    // @decomp va=0x140xxxxxx symbol=FuncName status=matched [name=DisplayName] [subsys=engine_core]
    // @decomp-flags /O1 /GS   (optional per-file extra compiler flags)

Compiler discovery order:
  1. --cl <path> CLI override or DECOMP_CL env var
  2. decomp/toolchain/msvc-14.13/.../Hostx64/x64/cl.exe (exact target compiler)
  3. Any installed Visual Studio v141 (14.1x) x64 cl.exe
  4. Latest installed Visual Studio x64 cl.exe (with mismatch warning)
"""

from __future__ import annotations

import argparse
import concurrent.futures
import functools
import hashlib
import json
import os
import struct
import subprocess
import sys
import time
from pathlib import Path

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_64


ROOT = Path(__file__).resolve().parent.parent

# AMD64 COFF relocation sizes (bytes patched by linker)
AMD64_REL_SIZES = {
    0x0001: 8,  # IMAGE_REL_AMD64_ADDR64
    0x0002: 4,  # IMAGE_REL_AMD64_ADDR32
    0x0003: 4,  # IMAGE_REL_AMD64_ADDR32NB
    0x0004: 4,  # IMAGE_REL_AMD64_REL32
    0x0005: 4,  # IMAGE_REL_AMD64_REL32_1
    0x0006: 4,  # IMAGE_REL_AMD64_REL32_2
    0x0007: 4,  # IMAGE_REL_AMD64_REL32_3
    0x0008: 4,  # IMAGE_REL_AMD64_REL32_4
    0x0009: 4,  # IMAGE_REL_AMD64_REL32_5
    0x000A: 2,  # IMAGE_REL_AMD64_SECTION
    0x000B: 4,  # IMAGE_REL_AMD64_SECREL
}


def load_config() -> dict:
    with open(ROOT / "decomp.json", "r", encoding="utf-8") as f:
        return json.load(f)


def find_msvc_cl(explicit_cl: str | None = None) -> tuple[Path | None, Path | None, str]:
    """Return (cl_path, vcvars64_path, version_label)."""
    if explicit_cl:
        p = Path(explicit_cl)
        return (p if p.exists() else None), None, str(p)
    env_cl = os.environ.get("DECOMP_CL")
    if env_cl and Path(env_cl).exists():
        return Path(env_cl), None, env_cl

    local_hits = sorted(ROOT.glob("toolchain/**/Hostx64/x64/cl.exe")) + sorted(
        ROOT.glob("toolchain/**/x64/cl.exe")
    )
    if local_hits:
        cl = next((p for p in local_hits if p.parents[3].name.startswith("14.13.")), local_hits[0])
        return cl, None, f"MSVC {cl.parents[3].name} (local)"

    candidates: list[tuple[int, str, Path, Path | None]] = []
    search_roots = [
        Path(r"C:\Program Files\Microsoft Visual Studio"),
        Path(r"C:\Program Files (x86)\Microsoft Visual Studio"),
    ]
    for base in search_roots:
        if not base.exists():
            continue
        for cl in base.glob("*/*/VC/Tools/MSVC/*/bin/Hostx64/x64/cl.exe"):
            ver = cl.parents[3].name
            vcvars = cl.parents[6] / "Auxiliary" / "Build" / "vcvars64.bat"
            if ver.startswith("14.13"):
                prio = 0
            elif ver.startswith("14.1"):
                prio = 1
            else:
                prio = 2
            candidates.append((prio, ver, cl, vcvars if vcvars.exists() else None))

    if not candidates:
        return None, None, "not found"
    candidates.sort(key=lambda c: (c[0], c[1]))
    _prio, ver, cl, vcvars = candidates[0]
    return cl, vcvars, f"MSVC {ver}"


def capture_vcvars_env(vcvars_path: Path | None) -> dict[str, str]:
    """Run vcvars64.bat once and capture its environment dictionary for fast parallel cl.exe calls."""
    env = os.environ.copy()
    if not vcvars_path or not vcvars_path.exists():
        return env
    proc = subprocess.run(
        f'call "{vcvars_path}" >nul && set',
        shell=True,
        capture_output=True,
        text=True,
    )
    if proc.returncode != 0:
        return env
    captured = {}
    for line in proc.stdout.splitlines():
        if "=" in line:
            k, v = line.split("=", 1)
            captured[k] = v
    return captured if captured else env


def parse_directives(cpp_path: Path) -> tuple[list[str], list[str], list[dict]]:
    """Parse // @decomp-flags, // @decomp-remove-flag(s), and // @decomp directives from a .cpp file."""
    txt = cpp_path.read_text(encoding="utf-8", errors="ignore")
    extra_flags: list[str] = []
    remove_flags: list[str] = []
    funcs: list[dict] = []

    for line in txt.splitlines():
        s = line.strip()
        if s.startswith("// @decomp-remove-flags"):
            remove_flags.extend(s[len("// @decomp-remove-flags"):].strip().split())
        elif s.startswith("// @decomp-remove-flag"):
            remove_flags.extend(s[len("// @decomp-remove-flag"):].strip().split())
        elif s.startswith("// @decomp-flags"):
            extra_flags.extend(s[len("// @decomp-flags"):].strip().split())
        elif s.startswith("// @decomp "):
            kv_str = s[len("// @decomp "):].strip()
            entry: dict[str, str] = {}
            for tok in kv_str.split():
                if "=" in tok:
                    k, v = tok.split("=", 1)
                    entry[k.strip()] = v.strip()
            if "va" in entry and "symbol" in entry:
                funcs.append(entry)
    return extra_flags, remove_flags, funcs


def parse_coff_obj(obj_path: Path) -> dict[str, dict]:
    """Parse an x64 COFF .obj file and return {symbol_name: {bytes, reloc_mask, relocs, section}}."""
    data = obj_path.read_bytes()
    machine, num_sections, _ts, symtab_off, num_syms, opt_sz, _chars = struct.unpack_from("<HHIIIHH", data, 0)
    if machine != 0x8664:
        raise ValueError(f"Expected AMD64 COFF (0x8664), got {hex(machine)}")

    strtab_off = symtab_off + num_syms * 18

    def read_name(raw8: bytes) -> str:
        if raw8[:4] == b"\x00\x00\x00\x00":
            off = struct.unpack_from("<I", raw8, 4)[0]
            end = data.find(b"\x00", strtab_off + off)
            return data[strtab_off + off : end].decode("latin1", errors="ignore")
        return raw8.rstrip(b"\x00").decode("latin1", errors="ignore")

    sec_off = 20 + opt_sz
    sections = []
    for i in range(num_sections):
        hdr = data[sec_off + i * 40 : sec_off + (i + 1) * 40]
        sname = read_name(hdr[:8])
        raw_sz, raw_ptr, rel_ptr, _ln_ptr, num_rel, _num_ln, s_chars = struct.unpack_from("<IIIIHHI", hdr, 16)
        sec_bytes = data[raw_ptr : raw_ptr + raw_sz] if raw_ptr and raw_sz else b""
        relocs = []
        if rel_ptr and num_rel:
            # Handle extended relocations (IMAGE_SCN_LNK_NRELOC_OVFL)
            actual_num_rel = num_rel
            start_r = 0
            if (s_chars & 0x01000000) and num_rel == 0xFFFF:
                actual_num_rel = struct.unpack_from("<I", data, rel_ptr)[0]
                start_r = 1
            for r in range(start_r, actual_num_rel):
                r_vaddr, r_symidx, r_type = struct.unpack_from("<IIH", data, rel_ptr + r * 10)
                relocs.append((r_vaddr, r_symidx, r_type))
        sections.append({
            "name": sname,
            "bytes": sec_bytes,
            "relocs": relocs,
            "chars": s_chars,
        })

    sym_names: dict[int, str] = {}
    sym_data: dict[int, tuple[int, int]] = {}  # sym_idx -> (sec_num, val)
    symbols_by_sec: dict[int, list[tuple[int, str, int]]] = {}
    i = 0
    while i < num_syms:
        off = symtab_off + i * 18
        name = read_name(data[off : off + 8])
        val, sec_num, sym_type, storage_cls, num_aux = struct.unpack_from("<IhHBB", data, off + 8)
        sym_names[i] = name
        sym_data[i] = (sec_num, val)
        if sec_num > 0 and storage_cls in (2, 3):
            is_code = (sections[sec_num - 1]["chars"] & 0x00000020) != 0
            if is_code and not name.startswith((".", "$")):
                symbols_by_sec.setdefault(sec_num, []).append((val, name, sym_type))
        i += 1 + num_aux

    result: dict[str, dict] = {}
    for sec_num, syms in symbols_by_sec.items():
        sec = sections[sec_num - 1]
        syms.sort(key=lambda x: x[0])
        sec_bytes = sec["bytes"]
        for idx, (val, name, _st) in enumerate(syms):
            end = syms[idx + 1][0] if idx + 1 < len(syms) else len(sec_bytes)
            fn_bytes = sec_bytes[val:end]
            mask = bytearray(len(fn_bytes))
            fn_relocs = []
            for r_vaddr, r_symidx, r_type in sec["relocs"]:
                if val <= r_vaddr < end:
                    rel_off = r_vaddr - val
                    r_sz = AMD64_REL_SIZES.get(r_type, 4)
                    for b_i in range(rel_off, min(rel_off + r_sz, len(mask))):
                        mask[b_i] = 1
                    t_sec, t_val = sym_data.get(r_symidx, (0, 0))
                    const_bytes = None
                    if t_sec > 0 and (sections[t_sec - 1]["chars"] & 0x00000040):
                        # Initialized data (.rdata constant like __real@...)
                        sb = sections[t_sec - 1]["bytes"]
                        const_bytes = sb[t_val : t_val + 16]
                    fn_relocs.append({
                        "offset": rel_off,
                        "size": r_sz,
                        "type": r_type,
                        "target": sym_names.get(r_symidx, f"sym#{r_symidx}"),
                        "const_bytes": const_bytes,
                    })
            result[name] = {
                "bytes": fn_bytes,
                "reloc_mask": bytes(mask),
                "relocs": fn_relocs,
                "section": sec["name"],
            }
    return result


@functools.lru_cache(maxsize=None)
def portable_include(cl: Path) -> str | None:
    """Resolve the portable v141 headers and newest complete Windows 10 SDK."""
    cl = cl.resolve()
    if ROOT / "toolchain" not in cl.parents or not cl.parents[3].name.startswith("14.13."):
        return None
    headers = cl.parents[3] / "include"
    if not headers.is_dir():
        raise FileNotFoundError(f"Missing portable MSVC headers at {headers}")
    kits = Path(os.environ.get("WindowsSdkDir", r"C:\Program Files (x86)\Windows Kits\10")) / "Include"
    parts = ("ucrt", "shared", "um")
    versions = [p for p in kits.glob("10.*") if all(x.isdigit() for x in p.name.split("."))
                and all((p / part).is_dir() for part in parts)]
    if not versions:
        raise FileNotFoundError(f"Missing Windows SDK ucrt/shared/um headers under {kits}")
    sdk = max(versions, key=lambda p: tuple(map(int, p.name.split("."))))
    return os.pathsep.join(str(p) for p in [headers, *(sdk / part for part in parts)])


def compile_unit(
    cl_path: Path,
    vcvars_path: Path | None,
    cpp_path: Path,
    obj_path: Path,
    flags: list[str],
    include_dirs: list[Path],
    env: dict[str, str] | None = None,
) -> tuple[bool, str]:
    obj_path.parent.mkdir(parents=True, exist_ok=True)
    if env is None:
        env = capture_vcvars_env(vcvars_path)
    include = portable_include(cl_path)
    if include:
        env = {**env, "INCLUDE": include}
    cmd = (
        [str(cl_path)]
        + flags
        + [f"/I{d}" for d in include_dirs]
        + [f"/Fo{obj_path}", str(cpp_path)]
    )
    proc = subprocess.run(cmd, env=env, capture_output=True, text=True)
    out = (proc.stdout + "\n" + proc.stderr).strip()
    return proc.returncode == 0, out


def compare_bytes(
    target: bytes,
    compiled: bytes,
    reloc_mask: bytes,
    relocs: list[dict] | None = None,
    rva: int | None = None,
    raw_exe: bytes | None = None,
    secs: dict | None = None,
) -> dict:
    c_bytes = compiled
    c_mask = reloc_mask
    # Trim trailing 0xCC/0x90 alignment padding if compiled section is padded past target
    if len(c_bytes) > len(target) and all(b in (0xCC, 0x90) for b in c_bytes[len(target):]):
        c_bytes = c_bytes[: len(target)]
        c_mask = c_mask[: len(target)]

    n = min(len(target), len(c_bytes))
    max_n = max(len(target), len(c_bytes), 1)
    matched_bytes = 0
    mismatches = []
    for i in range(n):
        if c_mask[i] or target[i] == c_bytes[i]:
            matched_bytes += 1
        else:
            mismatches.append((i, target[i], c_bytes[i]))

    # Verify float/xmm .rdata constants referenced via REL32 relocations match target binary's constant values
    const_mismatches = []
    if relocs and rva is not None and raw_exe is not None and secs is not None and len(mismatches) == 0 and len(target) == len(c_bytes):
        s_rdata = secs.get(".rdata")
        if s_rdata:
            for rel in relocs:
                tname = rel["target"]
                cb = rel.get("const_bytes")
                if cb and (tname.startswith("__real@") or tname.startswith("__xmm@")):
                    ro = rel["offset"]
                    if ro + 4 <= len(target):
                        disp = struct.unpack_from("<i", target, ro)[0]
                        # REL32_N adjusts RIP end by N bytes
                        adj = max(0, rel["type"] - 0x0004)
                        tgt_rva = rva + ro + 4 + adj + disp
                        if s_rdata.VirtualAddress <= tgt_rva < s_rdata.VirtualAddress + s_rdata.SizeOfRawData:
                            off = s_rdata.PointerToRawData + (tgt_rva - s_rdata.VirtualAddress)
                            check_len = 16 if tname.startswith("__xmm@") else (8 if len(tname) > 15 else 4)
                            exe_val = raw_exe[off : off + check_len]
                            if exe_val != cb[:check_len]:
                                const_mismatches.append((tname, exe_val.hex(), cb[:check_len].hex()))

    exact = (len(target) == len(c_bytes)) and (len(mismatches) == 0) and (len(const_mismatches) == 0)
    pct = round((matched_bytes / max_n) * 100.0, 2)
    return {
        "exact": exact,
        "match_pct": 100.0 if exact else (min(pct, 99.9) if const_mismatches else pct),
        "target_size": len(target),
        "compiled_size": len(c_bytes),
        "mismatch_count": len(mismatches) + abs(len(target) - len(c_bytes)) + len(const_mismatches),
        "first_mismatches": mismatches[:8],
        "const_mismatches": const_mismatches,
    }


def format_asm_diff(va: int, target: bytes, compiled: bytes) -> str:
    md = Cs(CS_ARCH_X86, CS_MODE_64)
    t_ins = list(md.disasm(target, va))
    c_ins = list(md.disasm(compiled, va))
    lines = ["  Target (r5apex.exe)                          | Compiled (.obj)"]
    lines.append("  " + "-" * 44 + " + " + "-" * 44)
    rows = max(len(t_ins), len(c_ins))
    for i in range(min(rows, 50)):
        left = f"+{t_ins[i].address - va:03x} {t_ins[i].mnemonic:8s} {t_ins[i].op_str}" if i < len(t_ins) else ""
        right = f"+{c_ins[i].address - va:03x} {c_ins[i].mnemonic:8s} {c_ins[i].op_str}" if i < len(c_ins) else ""
        mark = " " if (i < len(t_ins) and i < len(c_ins) and t_ins[i].mnemonic == c_ins[i].mnemonic and t_ins[i].op_str == c_ins[i].op_str) else "!"
        lines.append(f"{mark} {left:44s} | {right}")
    if rows > 50:
        lines.append(f"  ... ({rows - 50} more instructions)")
    return "\n".join(lines)


def main():
    t0 = time.time()
    parser = argparse.ArgumentParser(description="Compile and verify r5apex.exe matching C++ units.")
    parser.add_argument("units", nargs="*", help="Specific .cpp files to verify (default: all under src/)")
    parser.add_argument("--cl", default=None, help="Explicit path to MSVC x64 cl.exe")
    parser.add_argument("--verbose", "-v", action="store_true", help="Show ASM diff for non-matching functions")
    parser.add_argument("--quiet", "-q", action="store_true", help="Only print failures and summary")
    parser.add_argument("--no-export", action="store_true", help="Skip refreshing dashboard/data/progress.json")
    parser.add_argument("--check-only", action="store_true", help="Verify specified units without writing match_results.json or progress.json")
    parser.add_argument("--jobs", "-j", type=int, default=max(2, (os.cpu_count() or 4)), help="Parallel compile jobs")
    args = parser.parse_args()

    cfg = load_config()
    exe_path = (ROOT / cfg["binary_path"]).resolve()
    src_dir = ROOT / cfg["paths"]["src_dir"]
    build_dir = ROOT / cfg["paths"]["build_dir"]
    funcs_db_path = ROOT / cfg["paths"]["functions_db"]

    cl_path, vcvars_path, cl_label = find_msvc_cl(args.cl)
    if not cl_path:
        print("[verify] ERROR: No MSVC x64 cl.exe found. Install VS Build Tools or pass --cl.")
        sys.exit(1)

    print(f"[verify] Compiler: {cl_label}")
    msvc_env = capture_vcvars_env(vcvars_path)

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

    if args.units:
        cpp_files = [Path(u).resolve() for u in args.units]
    else:
        cpp_files = sorted(src_dir.rglob("*.cpp"))

    default_flags = list(cfg["expected_compiler"]["default_flags"])
    include_dirs = [src_dir, src_dir / "common", src_dir / "public"]

    work_items = []
    for cpp in cpp_files:
        extra_flags, remove_flags, directives = parse_directives(cpp)
        if not directives:
            continue
        remove_set = set(remove_flags)
        unit_flags = [f for f in default_flags if f not in remove_set] + extra_flags
        obj_path = build_dir / "obj" / cpp.relative_to(src_dir).with_suffix(".obj")
        work_items.append((cpp, obj_path, unit_flags, directives))

    def _compile_task(item):
        cpp, obj_path, flags, directives = item
        ok, out = compile_unit(cl_path, None, cpp, obj_path, flags, include_dirs, env=msvc_env)
        return cpp, obj_path, directives, ok, out

    compiled_results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=min(args.jobs, max(1, len(work_items)))) as ex:
        for res in ex.map(_compile_task, work_items):
            compiled_results.append(res)

    # Preserve previously verified results when running on a subset of units
    res_path = build_dir / "match_results.json"
    results_map: dict[str, dict] = {}
    if args.units and res_path.exists():
        results_map = json.loads(res_path.read_text(encoding="utf-8")).get("functions", {})

    total_checked = 0
    total_exact = 0
    compile_errors = 0

    for cpp, obj_path, directives, ok, out in compiled_results:
        rel_cpp = str(cpp.relative_to(ROOT)).replace("\\", "/")
        if not ok:
            compile_errors += 1
            print(f"[verify] COMPILE FAILED: {rel_cpp}\n{out}")
            continue

        obj_syms = parse_coff_obj(obj_path)
        for d in directives:
            total_checked += 1
            va = int(d["va"], 16)
            va_hex = f"0x{va:x}"
            sym = d["symbol"]
            desired_status = d.get("status", "matched")
            if desired_status not in ("matched", "cleaned"):
                desired_status = "matched"

            if sym not in obj_syms:
                print(f"[verify] MISSING SYMBOL '{sym}' in {rel_cpp} (available: {list(obj_syms.keys())[:8]})")
                continue

            fn_meta = func_by_va.get(va)
            rva = va - img_base
            target_sz = fn_meta["size"] if fn_meta else len(obj_syms[sym]["bytes"])

            t_off = rva - text_va
            target_bytes = text_bytes[t_off : t_off + target_sz]
            comp = obj_syms[sym]
            cmp_res = compare_bytes(
                target_bytes,
                comp["bytes"],
                comp["reloc_mask"],
                relocs=comp["relocs"],
                rva=rva,
                raw_exe=raw,
                secs=secs,
            )

            if cmp_res["exact"]:
                total_exact += 1
                tag = "EXACT MATCH"
            else:
                tag = f"DIFF ({cmp_res['match_pct']:.1f}%)"

            if not args.quiet or not cmp_res["exact"]:
                print(
                    f"  [{tag:13s}] {va_hex} {sym} "
                    f"(target={cmp_res['target_size']}B, compiled={cmp_res['compiled_size']}B, relocs={len(comp['relocs'])})"
                )
                if cmp_res["const_mismatches"]:
                    print(f"    const mismatches: {cmp_res['const_mismatches']}")
            if not cmp_res["exact"] and args.verbose:
                print(format_asm_diff(va, target_bytes, comp["bytes"]))

            results_map[va_hex] = {
                "va": va_hex,
                "symbol": sym,
                "name": d.get("name") or sym,
                "subsystem": d.get("subsys"),
                "source_file": rel_cpp,
                "desired_status": desired_status,
                "verified_status": desired_status if cmp_res["exact"] else "unmatched",
                "exact": cmp_res["exact"],
                "match_pct": cmp_res["match_pct"],
                "target_size": cmp_res["target_size"],
                "compiled_size": cmp_res["compiled_size"],
                "compiler": cl_label,
                "checked_at": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
            }

    if not args.check_only:
        build_dir.mkdir(parents=True, exist_ok=True)
        exact_all = sum(1 for v in results_map.values() if v.get("exact"))
        out_results = {
            "compiler": cl_label,
            "updated_at": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
            "total_checked": len(results_map),
            "total_exact": exact_all,
            "compile_errors": compile_errors,
            "functions": results_map,
        }
        res_path.write_text(json.dumps(out_results, indent=2), encoding="utf-8")
        print(
            f"[verify] Summary: {total_exact}/{total_checked} exact byte matches in this run "
            f"({exact_all} total exact, {compile_errors} compile errors) in {time.time() - t0:.2f}s."
        )

        if not args.no_export:
            export_script = ROOT / "tools" / "export_dashboard_data.py"
            if export_script.exists():
                subprocess.run([sys.executable, str(export_script)], check=False)
    else:
        print(
            f"[verify] Check-only: {total_exact}/{total_checked} exact byte matches "
            f"({compile_errors} compile errors) in {time.time() - t0:.2f}s."
        )
        if compile_errors > 0 or total_exact < total_checked:
            sys.exit(1)


if __name__ == "__main__":
    main()
