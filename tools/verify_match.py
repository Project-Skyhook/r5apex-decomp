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
import glob
import json
import os
import re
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

    # 1. Local exact toolchain under decomp/toolchain/
    local_hits = sorted(ROOT.glob("toolchain/**/Hostx64/x64/cl.exe")) + sorted(
        ROOT.glob("toolchain/**/x64/cl.exe")
    )
    if local_hits:
        return local_hits[0], None, f"local ({local_hits[0].parent.parent.parent.name})"

    # 2. Installed Visual Studio toolsets (prefer 14.13 / 14.1x)
    candidates: list[tuple[int, str, Path, Path | None]] = []
    search_roots = [
        Path(r"C:\Program Files\Microsoft Visual Studio"),
        Path(r"C:\Program Files (x86)\Microsoft Visual Studio"),
    ]
    for base in search_roots:
        if not base.exists():
            continue
        for cl in base.glob("*/*/VC/Tools/MSVC/*/bin/Hostx64/x64/cl.exe"):
            ver = cl.parents[3].name  # e.g. 14.13.26128 or 14.44.35207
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


def parse_directives(cpp_path: Path) -> tuple[list[str], list[dict]]:
    """Parse // @decomp-flags and // @decomp directives from a .cpp file."""
    txt = cpp_path.read_text(encoding="utf-8", errors="ignore")
    extra_flags: list[str] = []
    funcs: list[dict] = []

    for line in txt.splitlines():
        s = line.strip()
        if s.startswith("// @decomp-flags"):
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
    return extra_flags, funcs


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

    # Sections (1-based index in COFF symbols)
    sec_off = 20 + opt_sz
    sections = []
    for i in range(num_sections):
        hdr = data[sec_off + i * 40 : sec_off + (i + 1) * 40]
        sname = read_name(hdr[:8])
        raw_sz, raw_ptr, rel_ptr, _ln_ptr, num_rel, _num_ln, s_chars = struct.unpack_from("<IIIIHHI", hdr, 16)
        sec_bytes = data[raw_ptr : raw_ptr + raw_sz] if raw_ptr and raw_sz else b""
        relocs = []
        if rel_ptr and num_rel:
            for r in range(num_rel):
                r_vaddr, r_symidx, r_type = struct.unpack_from("<IIH", data, rel_ptr + r * 10)
                relocs.append((r_vaddr, r_symidx, r_type))
        sections.append({
            "name": sname,
            "bytes": sec_bytes,
            "relocs": relocs,
            "chars": s_chars,
        })

    # Symbols
    sym_names: dict[int, str] = {}
    symbols_by_sec: dict[int, list[tuple[int, str, int]]] = {}
    i = 0
    while i < num_syms:
        off = symtab_off + i * 18
        name = read_name(data[off : off + 8])
        val, sec_num, sym_type, storage_cls, num_aux = struct.unpack_from("<IhHBB", data, off + 8)
        sym_names[i] = name
        # Function symbols (storage class EXTERNAL=2 or STATIC=3, sec_num > 0)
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
            # Strip trailing int3/nop alignment padding only at end of section if needed
            mask = bytearray(len(fn_bytes))
            fn_relocs = []
            for r_vaddr, r_symidx, r_type in sec["relocs"]:
                if val <= r_vaddr < end:
                    rel_off = r_vaddr - val
                    r_sz = AMD64_REL_SIZES.get(r_type, 4)
                    for b_i in range(rel_off, min(rel_off + r_sz, len(mask))):
                        mask[b_i] = 1
                    fn_relocs.append({
                        "offset": rel_off,
                        "size": r_sz,
                        "type": r_type,
                        "target": sym_names.get(r_symidx, f"sym#{r_symidx}"),
                    })
            result[name] = {
                "bytes": fn_bytes,
                "reloc_mask": bytes(mask),
                "relocs": fn_relocs,
                "section": sec["name"],
            }
    return result


def compile_unit(
    cl_path: Path,
    vcvars_path: Path | None,
    cpp_path: Path,
    obj_path: Path,
    flags: list[str],
    include_dirs: list[Path],
) -> tuple[bool, str]:
    obj_path.parent.mkdir(parents=True, exist_ok=True)
    inc_args = [f'/I"{d}"' for d in include_dirs]
    cl_cmd = f'"{cl_path}" ' + " ".join(flags) + " " + " ".join(inc_args) + f' /Fo"{obj_path}" "{cpp_path}"'
    if vcvars_path and vcvars_path.exists():
        # Run via cmd with vcvars64 to set INCLUDE/LIB for Windows/CRT headers
        full_cmd = f'call "{vcvars_path}" >nul && {cl_cmd}'
        proc = subprocess.run(full_cmd, shell=True, capture_output=True, text=True)
    else:
        proc = subprocess.run(cl_cmd, shell=True, capture_output=True, text=True)
    out = (proc.stdout + "\n" + proc.stderr).strip()
    return proc.returncode == 0, out


def compare_bytes(target: bytes, compiled: bytes, reloc_mask: bytes) -> dict:
    # Trim trailing 0xCC/0x90 padding from compiled if target is shorter and extra bytes are padding
    c_bytes = compiled
    c_mask = reloc_mask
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

    exact = (len(target) == len(c_bytes)) and (len(mismatches) == 0)
    pct = round((matched_bytes / max_n) * 100.0, 2)
    return {
        "exact": exact,
        "match_pct": 100.0 if exact else pct,
        "target_size": len(target),
        "compiled_size": len(c_bytes),
        "mismatch_count": len(mismatches) + abs(len(target) - len(c_bytes)),
        "first_mismatches": mismatches[:8],
    }


def format_asm_diff(va: int, target: bytes, compiled: bytes) -> str:
    md = Cs(CS_ARCH_X86, CS_MODE_64)
    t_ins = list(md.disasm(target, va))
    c_ins = list(md.disasm(compiled, va))
    lines = ["  Target (r5apex.exe)                          | Compiled (.obj)"]
    lines.append("  " + "-" * 44 + " + " + "-" * 44)
    rows = max(len(t_ins), len(c_ins))
    for i in range(min(rows, 40)):
        left = f"+{t_ins[i].address - va:03x} {t_ins[i].mnemonic:8s} {t_ins[i].op_str}" if i < len(t_ins) else ""
        right = f"+{c_ins[i].address - va:03x} {c_ins[i].mnemonic:8s} {c_ins[i].op_str}" if i < len(c_ins) else ""
        mark = " " if (i < len(t_ins) and i < len(c_ins) and t_ins[i].mnemonic == c_ins[i].mnemonic and t_ins[i].op_str == c_ins[i].op_str) else "!"
        lines.append(f"{mark} {left:44s} | {right}")
    if rows > 40:
        lines.append(f"  ... ({rows - 40} more instructions)")
    return "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(description="Compile and verify r5apex.exe matching C++ units.")
    parser.add_argument("units", nargs="*", help="Specific .cpp files to verify (default: all under src/)")
    parser.add_argument("--cl", default=None, help="Explicit path to MSVC x64 cl.exe")
    parser.add_argument("--verbose", "-v", action="store_true", help="Show ASM diff for non-matching functions")
    parser.add_argument("--no-export", action="store_true", help="Skip refreshing dashboard/data/progress.json")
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

    print(f"[verify] Compiler: {cl_label} ({cl_path})")
    if "14.13" not in cl_label:
        print(
            "[verify] NOTE: Target binary was built with MSVC 14.13 (VS 2017 15.6). "
            "Using a newer MSVC works for setup & simple functions, but exact 14.13 is "
            "recommended for strict byte-for-byte codegen parity (see decomp/README.md)."
        )

    # Load binary .text and function catalog
    pe = pefile.PE(str(exe_path), fast_load=True)
    img_base = pe.OPTIONAL_HEADER.ImageBase
    s_text = next(s for s in pe.sections if s.Name.startswith(b".text"))
    raw = exe_path.read_bytes()
    text_va = s_text.VirtualAddress
    text_bytes = raw[s_text.PointerToRawData : s_text.PointerToRawData + s_text.SizeOfRawData]

    func_by_va: dict[int, dict] = {}
    if funcs_db_path.exists():
        db = json.loads(funcs_db_path.read_text(encoding="utf-8"))
        for f in db["functions"]:
            func_by_va[int(f["va"], 16)] = f

    # Collect .cpp files
    if args.units:
        cpp_files = [Path(u).resolve() for u in args.units]
    else:
        cpp_files = sorted(src_dir.rglob("*.cpp"))

    default_flags = list(cfg["expected_compiler"]["default_flags"])
    include_dirs = [src_dir, src_dir / "common"]

    results_map: dict[str, dict] = {}
    total_checked = 0
    total_exact = 0
    compile_errors = 0

    for cpp in cpp_files:
        extra_flags, directives = parse_directives(cpp)
        if not directives:
            continue
        rel_cpp = str(cpp.relative_to(ROOT)).replace("\\", "/")
        obj_path = build_dir / "obj" / cpp.relative_to(src_dir).with_suffix(".obj")
        ok, out = compile_unit(cl_path, vcvars_path, cpp, obj_path, default_flags + extra_flags, include_dirs)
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
            if fn_meta:
                target_sz = fn_meta["size"]
            else:
                target_sz = len(obj_syms[sym]["bytes"])

            t_off = rva - text_va
            target_bytes = text_bytes[t_off : t_off + target_sz]
            comp = obj_syms[sym]
            cmp_res = compare_bytes(target_bytes, comp["bytes"], comp["reloc_mask"])

            if cmp_res["exact"]:
                total_exact += 1
                tag = "EXACT MATCH"
            else:
                tag = f"DIFF ({cmp_res['match_pct']:.1f}%)"

            print(
                f"  [{tag:13s}] {va_hex} {sym} "
                f"(target={cmp_res['target_size']}B, compiled={cmp_res['compiled_size']}B, relocs={len(comp['relocs'])})"
            )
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

    build_dir.mkdir(parents=True, exist_ok=True)
    out_results = {
        "compiler": cl_label,
        "updated_at": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
        "total_checked": total_checked,
        "total_exact": total_exact,
        "compile_errors": compile_errors,
        "functions": results_map,
    }
    res_path = build_dir / "match_results.json"
    res_path.write_text(json.dumps(out_results, indent=2), encoding="utf-8")
    print(f"[verify] Summary: {total_exact}/{total_checked} exact byte matches ({compile_errors} compile errors).")

    if not args.no_export:
        export_script = ROOT / "tools" / "export_dashboard_data.py"
        if export_script.exists():
            subprocess.run([sys.executable, str(export_script)], check=False)


if __name__ == "__main__":
    main()
