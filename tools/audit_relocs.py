#!/usr/bin/env python3
"""
Read-only relocation audit for masked direct calls (E8), tail jumps (E9),
and full NUL-terminated .rdata string literals.

Resolves unambiguous C symbols against live definitions or catalogued address suffixes,
compares against the original PE destination in r5apex.exe, and compares
full NUL-terminated string literals against r5apex.exe .rdata — reporting
discrepancies completely separately from exact-byte verification so
publishing remains unchanged while legacy findings are triaged.

Usage:
    python tools/audit_relocs.py                           # audit all src/ units (reuses build/obj/)
    python tools/audit_relocs.py src/particles/particles.cpp
    python tools/audit_relocs.py --json build/reloc_audit.json --limit 50
    python tools/audit_relocs.py --compile                 # force fresh compile of missing/stale units
"""

from __future__ import annotations

import argparse
import collections
import concurrent.futures
import hashlib
import json
import os
import re
import struct
import sys
import time
from pathlib import Path

import pefile

TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

import verify_match as vm  # noqa: E402

ROOT = vm.ROOT
MAX_STR_BYTES = 4096

# Runtime entry points without game source annotations. The linker shares
# the overlapping and non-overlapping copies in this executable.
RUNTIME_TARGETS = {
    "_Init_thread_header": 0x14117F8E4,
    "_Init_thread_footer": 0x14117F884,
    "operator_delete_sized": 0x14117FCF0,
    "??3@YAXPEAX_K@Z": 0x14117FCF0,  # MSVC operator delete(void*, size_t)
    "atexit": 0x14117FCD8,
    "__chkstk": 0x1411801F0,
    "expf": 0x1412014F0,
    "_setjmp": 0x141205460,
    "__security_check_cookie": 0x141180130,
    "__security_cookie": 0x141715C70,
    "memcpy": 0x14119E100,
    "memmove": 0x14119E100,
    "memset": 0x14119FFD0,
    "memcmp": 0x14119FEF0,
    "floorf": 0x141201848,
    "ceilf": 0x1412009E0,
    "fread": 0x1411BD5EC,
    "strtok": 0x1411BC25C,
    "fopen": 0x1411B2A54,
    "strncat": 0x1411C1A80,
    "fmodf": 0x141201D94,
    "__vdecl_fmodf4": 0x1411FE460,
    "strncpy": 0x1411BD6D0,
    "strcmp": 0x1411C3A50,
    "strncmp": 0x1411BC620,
    "strstr": 0x14119E548,
    "atoi": 0x1411ADD80,
    "atof": 0x1411B2F0C,
    "wcsncpy": 0x1411BC214,
    "__acrt_iob_func": 0x1411AC5A8,
    "__local_stdio_printf_options": 0x1401B5A00,
    "__stdio_common_vsprintf": 0x1411ABF48,
    "__stdio_common_vsscanf": 0x1411B8DE4,
    "__stdio_common_vswscanf": 0x1411B8F2C,
    "_Wcrtomb": 0x14115F830,
}


def identifier_address(symbol: str) -> int | None:
    """Some source identifiers keep a numeric unit tag after the address."""
    suffix = re.search(r"_(?:0x)?(1[0-9a-fA-F]{8})(?:_[Ww][0-9][a-zA-Z0-9]*)?\Z", symbol)
    return int(suffix[1], 16) if suffix else None


def named_function_address(symbol: str) -> int | None:
    """Read an address suffix on a C, MSVC free or public member function."""
    suffix = identifier_address(symbol)
    if not suffix and symbol.startswith("?"):
        match = re.fullmatch(r"\?(\w+)@(?:(?:\w+|\?A0x[\da-fA-F]+)@)*@Y[^+]+", symbol)
        if not match:
            # Q and U denote public x64 nonvirtual and virtual methods. Exclude the W
            # adjustor itself, which shares the method name at a different VA.
            match = re.fullmatch(r"\?(\w+)@(?:\w+@)+@[QU]EAA[\w@?$]+Z", symbol)
        if match:
            suffix = identifier_address(match[1])
    return suffix


def incompatible_comparison(symbol: str, destination: int) -> bool:
    return symbol in {"_stricmp", "_strnicmp", "stricmp", "strnicmp"} and destination in (
        RUNTIME_TARGETS["strcmp"], RUNTIME_TARGETS["strncmp"])


def _extract_nul_ascii(buf: bytes, start: int = 0, limit: int = MAX_STR_BYTES) -> bytes | None:
    end = buf.find(b"\x00", start, min(len(buf), start + limit))
    if end == -1:
        return None
    return buf[start : end + 1]


def _extract_nul_utf16(buf: bytes, start: int = 0, limit: int = MAX_STR_BYTES) -> bytes | None:
    max_end = min(len(buf), start + limit)
    pos = start
    while pos + 1 < max_end:
        if buf[pos] == 0 and buf[pos + 1] == 0:
            return buf[start : pos + 2]
        pos += 2
    return None


def _literal_bytes(name: str, data: bytes, start: int = 0) -> bytes | None:
    """MSVC encodes the byte count including the terminator in ??_C@_0/1 symbols."""
    wide = name.startswith("??_C@_1")
    first = (_extract_nul_utf16 if wide else _extract_nul_ascii)(data, start)
    encoded = name[7:]
    if not encoded:
        return first
    if "0" <= encoded[0] <= "9":
        length = int(encoded[0]) + 1
    else:
        digits, sep, _ = encoded.partition("@")
        if not sep or not 1 <= len(digits) <= 8 or not all("A" <= d <= "P" for d in digits):
            return first
        length = 0
        for d in digits:
            length = length * 16 + ord(d) - ord("A")
    if first is not None and length <= len(first):
        return first
    payload = data[start:start + length]
    unit = 2 if wide else 1
    if len(payload) == length and length % unit == 0 and payload.endswith(b"\0" * unit):
        return payload
    return first


def _preview_str(raw: bytes, is_wide: bool) -> str:
    try:
        if is_wide:
            txt = raw[:-2].decode("utf-16le", errors="replace")
        else:
            txt = raw[:-1].decode("utf-8", errors="replace")
    except Exception:
        txt = repr(raw)
    txt = txt.replace("\0", "\\0").replace("\r", "\\r").replace("\n", "\\n").replace("\t", "\\t")
    if len(txt) > 96:
        txt = txt[:93] + "..."
    return repr(txt)


def parse_coff_with_strings(obj_path: Path) -> dict[str, dict]:
    """
    Parse an x64 COFF .obj file, returning per-function bytes, relocs, and full
    NUL-terminated string payloads for MSVC string literal COMDATs (??_C@...).
    """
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
            actual_num_rel = num_rel
            start_r = 0
            if (s_chars & 0x01000000) and num_rel == 0xFFFF:
                actual_num_rel = struct.unpack_from("<I", data, rel_ptr)[0]
                start_r = 1
            for r in range(start_r, actual_num_rel):
                r_vaddr, r_symidx, r_type = struct.unpack_from("<IIH", data, rel_ptr + r * 10)
                relocs.append((r_vaddr, r_symidx, r_type))
        sections.append({"name": sname, "bytes": sec_bytes, "relocs": relocs, "chars": s_chars})

    sym_names: dict[int, str] = {}
    sym_data: dict[int, tuple[int, int]] = {}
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
            fn_relocs = []
            for r_vaddr, r_symidx, r_type in sec["relocs"]:
                if val <= r_vaddr < end:
                    rel_off = r_vaddr - val
                    tname = sym_names.get(r_symidx, f"sym#{r_symidx}")
                    t_sec, t_val = sym_data.get(r_symidx, (0, 0))
                    str_bytes = None
                    str_wide = False
                    if tname.startswith("??_C@") and t_sec > 0:
                        sb = sections[t_sec - 1]["bytes"]
                        if tname.startswith(("??_C@_0", "??_C@_1")):
                            str_wide = tname.startswith("??_C@_1")
                            str_bytes = _literal_bytes(tname, sb, t_val)
                    fn_relocs.append({
                        "offset": rel_off,
                        "type": r_type,
                        "target": tname,
                        "str_bytes": str_bytes,
                        "str_wide": str_wide,
                    })
            result[name] = {"bytes": fn_bytes, "relocs": fn_relocs}
    return result


def parse_ltcg_with_strings(dll_path: Path, map_path: Path, directives=()) -> dict[str, dict]:
    """Wrap verify_match.parse_ltcg_dll and attach full NUL-terminated .rdata string payloads."""
    syms = vm.parse_ltcg_dll(dll_path, map_path, directives)
    pe = pefile.PE(str(dll_path), fast_load=True)
    rdata_secs = [
        s for s in pe.sections
        if (s.Characteristics & 0x00000040) != 0 and (s.Characteristics & 0x80000000) == 0
    ]
    map_rva_by_sym: dict[str, int] = {}
    if map_path.exists():
        img_base = pe.OPTIONAL_HEADER.ImageBase
        import re
        for line in map_path.read_text(encoding="utf-8", errors="ignore").splitlines():
            m = re.match(r"^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]+\s+(\S+)\s+([0-9a-fA-F]{8,16})\s+", line)
            if m:
                rva = int(m.group(2), 16) - img_base
                if rva > 0:
                    map_rva_by_sym[m.group(1)] = rva

    for sym_info in syms.values():
        for rel in sym_info["relocs"]:
            tname = rel["target"]
            rel["str_bytes"] = None
            rel["str_wide"] = False
            if tname.startswith("??_C@"):
                rva = map_rva_by_sym.get(tname)
                if rva is not None and any(
                    ds.VirtualAddress <= rva < ds.VirtualAddress + ds.Misc_VirtualSize for ds in rdata_secs
                ):
                    try:
                        chunk = pe.get_data(rva, MAX_STR_BYTES)
                    except Exception:
                        chunk = b""
                    if tname.startswith(("??_C@_0", "??_C@_1")):
                        rel["str_wide"] = tname.startswith("??_C@_1")
                        rel["str_bytes"] = _literal_bytes(tname, chunk)
    return syms


def build_live_symbol_table(src_dir: Path) -> tuple[dict[str, int], dict[int, list[str]], dict[str, set[int]]]:
    """
    Scan all live @decomp directives in src/ and return:
      - unambiguous_sym_to_va: {symbol: va} for symbols mapping to exactly one VA
      - va_to_syms: {va: [symbols]}
      - all_sym_to_vas: {symbol: {vas}}
    """
    sym_to_vas: dict[str, set[int]] = collections.defaultdict(set)
    va_to_syms: dict[int, list[str]] = collections.defaultdict(list)
    for cpp in src_dir.rglob("*.cpp"):
        _ef, _rf, _ltcg, directives = vm.parse_directives(cpp)
        for d in directives:
            try:
                va = int(d["va"], 16)
            except ValueError:
                continue
            sym = d["symbol"]
            sym_to_vas[sym].add(va)
            if sym not in va_to_syms[va]:
                va_to_syms[va].append(sym)
    unambiguous = {s: next(iter(vas)) for s, vas in sym_to_vas.items() if len(vas) == 1}
    return unambiguous, va_to_syms, sym_to_vas


def audit_object_path(cpp: Path, src_dir: Path, objects: Path) -> Path:
    """Return the object compiled by the strict audit for this source path."""
    cpp = cpp.resolve()
    if cpp.is_relative_to(src_dir):
        return (objects / cpp.relative_to(src_dir)).with_suffix(".obj")
    key = hashlib.md5(str(cpp).encode("utf-8")).hexdigest()[:8]
    return objects / "_audit" / f"{key}_{cpp.stem}.obj"


def main() -> None:
    t0 = time.time()
    parser = argparse.ArgumentParser(
        description="Read-only audit of masked direct calls/tail jumps and full NUL-terminated strings."
    )
    parser.add_argument("units", nargs="*", help="Specific .cpp files to audit (default: all under src/)")
    parser.add_argument("--compile", action="store_true", help="Compile missing/stale units automatically")
    parser.add_argument("--cl", default=None, help="Explicit path to MSVC x64 cl.exe (only needed with --compile)")
    parser.add_argument("--limit", type=int, default=50, help="Max findings to display per section (default: 50)")
    parser.add_argument("--all", action="store_true", help="Display all findings without truncation")
    parser.add_argument("--json", dest="json_out", default=None, help="Optional path to write full JSON audit report")
    parser.add_argument("--jobs", "-j", type=int, default=max(2, (os.cpu_count() or 4)), help="Parallel jobs")
    parser.add_argument("--strict", action="store_true", help="Require complete unit and symbol coverage and zero discrepancies")
    args = parser.parse_args()

    cfg = vm.load_config()
    exe_path = (ROOT / cfg["binary_path"]).resolve()
    src_dir = ROOT / cfg["paths"]["src_dir"]
    build_dir = ROOT / cfg["paths"]["build_dir"]
    funcs_db_path = ROOT / cfg["paths"]["functions_db"]

    pe = pefile.PE(str(exe_path), fast_load=True)
    img_base = pe.OPTIONAL_HEADER.ImageBase
    secs = {s.Name.rstrip(b"\x00").decode("latin1"): s for s in pe.sections}
    s_text = secs[".text"]
    s_rdata = secs[".rdata"]
    raw = exe_path.read_bytes()
    text_va = s_text.VirtualAddress
    text_bytes = raw[s_text.PointerToRawData : s_text.PointerToRawData + s_text.SizeOfRawData]
    rdata_va = s_rdata.VirtualAddress
    rdata_end = rdata_va + s_rdata.SizeOfRawData
    rdata_raw = s_rdata.PointerToRawData

    func_by_va: dict[int, dict] = {}
    if funcs_db_path.exists():
        db = json.loads(funcs_db_path.read_text(encoding="utf-8"))
        for f in db["functions"]:
            func_by_va[int(f["va"], 16)] = f

    unambiguous_sym_to_va, va_to_syms, all_sym_to_vas = build_live_symbol_table(src_dir)

    if args.units:
        cpp_files = [Path(u).resolve() for u in args.units]
    else:
        cpp_files = sorted(src_dir.rglob("*.cpp"))

    default_flags = list(cfg["expected_compiler"]["default_flags"])
    include_dirs = [src_dir, src_dir / "common", src_dir / "public"]
    cl_path = None
    msvc_env = None

    def _ensure_compiler():
        nonlocal cl_path, msvc_env
        if cl_path is None:
            cl_path, vcvars_path, _lbl = vm.find_msvc_cl(args.cl)
            msvc_env = vm.capture_vcvars_env(vcvars_path)

    work_items = []
    incomplete = []
    for cpp in cpp_files:
        extra_flags, remove_flags, use_ltcg, directives = vm.parse_directives(cpp)
        if not directives:
            if args.units:
                incomplete.append(f"{cpp}: no function annotations")
            continue
        in_src = cpp.is_relative_to(src_dir)
        obj_path = audit_object_path(cpp, src_dir, build_dir / "obj")
        dll_path = obj_path.with_suffix(".ltcg.dll")
        map_path = obj_path.with_suffix(".ltcg.map")
        artifact = dll_path if use_ltcg else obj_path
        need_compile = args.compile or (not artifact.exists()) or (not in_src)
        if not need_compile:
            try:
                if artifact.stat().st_mtime < cpp.stat().st_mtime:
                    need_compile = True
            except OSError:
                need_compile = True
        remove_set = set(remove_flags)
        unit_flags = [f for f in default_flags if f not in remove_set] + extra_flags
        work_items.append((cpp, obj_path, dll_path, map_path, unit_flags, use_ltcg, directives, need_compile))

    if any(w[7] for w in work_items):
        _ensure_compiler()

    def _process_unit(item):
        cpp, obj_path, dll_path, map_path, flags, use_ltcg, directives, need_compile = item
        try:
            rel_cpp = str(cpp.relative_to(ROOT)).replace("\\", "/")
        except ValueError:
            rel_cpp = str(cpp)

        if need_compile:
            if cl_path is None:
                return rel_cpp, directives, use_ltcg, None, "no_compiler"
            if use_ltcg:
                ok, _out, dll_path, map_path = vm.compile_ltcg_unit(
                    cl_path, cpp, obj_path, flags, include_dirs, directives, env=msvc_env
                )
            else:
                ok, _out = vm.compile_unit(cl_path, None, cpp, obj_path, flags, include_dirs, env=msvc_env)
            if not ok:
                return rel_cpp, directives, use_ltcg, None, "compile_failed"

        try:
            syms = parse_ltcg_with_strings(dll_path, map_path, directives) if use_ltcg else parse_coff_with_strings(obj_path)
            return rel_cpp, directives, use_ltcg, syms, None
        except Exception as exc:
            return rel_cpp, directives, use_ltcg, None, f"parse_error: {exc}"

    call_jmp_mismatches: list[dict] = []
    string_mismatches: list[dict] = []
    audited_units = 0
    audited_funcs = 0
    skipped_units = 0
    checked_calls_jmps = 0
    checked_conditional = 0
    checked_strings = 0

    with concurrent.futures.ThreadPoolExecutor(max_workers=min(args.jobs, max(1, len(work_items)))) as ex:
        for rel_cpp, directives, use_ltcg, obj_syms, err in ex.map(_process_unit, work_items):
            if err or obj_syms is None:
                skipped_units += 1
                incomplete.append(f"{rel_cpp}: {err or 'missing compiled symbols'}")
                continue
            audited_units += 1
            # A candidate may call a second function in the same unit before
            # either symbol exists in the live source index.
            local_vas = collections.defaultdict(set)
            for decl in directives:
                try:
                    local_vas[decl["symbol"]].add(int(decl["va"], 16))
                except ValueError:
                    continue

            for d in directives:
                sym = d["symbol"]
                if sym not in obj_syms:
                    incomplete.append(f"{rel_cpp}: missing symbol {sym}")
                    continue
                try:
                    va = int(d["va"], 16)
                except ValueError:
                    incomplete.append(f"{rel_cpp}: invalid VA for {sym}")
                    continue
                audited_funcs += 1
                fn_meta = func_by_va.get(va)
                rva = va - img_base
                comp = obj_syms[sym]
                target_sz = int(fn_meta["size"]) if fn_meta else len(comp["bytes"])
                t_off = rva - text_va
                target_bytes = text_bytes[t_off : t_off + target_sz]

                for rel in comp["relocs"]:
                    ro = rel["offset"]
                    rtype = rel["type"]
                    tname = rel["target"]

                    # 1. Direct CALL, JMP and near conditional jumps with REL32 targets.
                    if rtype == 0x0004 and ro >= 1 and ro + 4 <= len(target_bytes):
                        op_byte = target_bytes[ro - 1]
                        conditional = ro >= 2 and target_bytes[ro - 2] == 0x0F and 0x80 <= op_byte <= 0x8F
                        if op_byte in (0xE8, 0xE9) or conditional:
                            # Strip exact +0x0 if present; skip non-zero addends
                            clean_sym = tname[:-4] if tname.endswith("+0x0") else tname
                            defined_va = unambiguous_sym_to_va.get(clean_sym)
                            if clean_sym not in all_sym_to_vas:
                                defined_va = RUNTIME_TARGETS.get(clean_sym)
                            if clean_sym not in all_sym_to_vas and "_" in clean_sym:
                                named_va = named_function_address(clean_sym)
                                if named_va in func_by_va:
                                    defined_va = named_va
                            if defined_va is None and len(local_vas.get(clean_sym, ())) == 1:
                                defined_va = next(iter(local_vas[clean_sym]))
                            disp = struct.unpack_from("<i", target_bytes, ro)[0]
                            pe_dst_va = (va + ro + 4 + disp) & 0xFFFFFFFFFFFFFFFF
                            wrong_case = incompatible_comparison(clean_sym, pe_dst_va)
                            if "expected_disp" in rel and disp != rel["expected_disp"]:
                                defined_va = va + ro + 4 + rel["expected_disp"]
                            if "+" not in clean_sym and (defined_va is not None or wrong_case):
                                checked_calls_jmps += 1
                                checked_conditional += int(conditional)
                                if defined_va != pe_dst_va or wrong_case:
                                    pe_dst_meta = func_by_va.get(pe_dst_va)
                                    pe_dst_live = va_to_syms.get(pe_dst_va, [])
                                    call_jmp_mismatches.append({
                                        "insn_va": f"0x{va + ro - 1:x}",
                                        "fn_va": f"0x{va:x}",
                                        "fn_symbol": sym,
                                        "file": rel_cpp,
                                        "op": "jcc" if conditional else ("call" if op_byte == 0xE8 else "jmp"),
                                        "offset": f"+0x{ro - (2 if conditional else 1):x}",
                                        "reloc_symbol": clean_sym,
                                        "defined_va": hex(defined_va) if defined_va is not None else "case-insensitive comparison",
                                        "pe_dst_va": f"0x{pe_dst_va:x}",
                                        "pe_dst_name": (
                                            pe_dst_live[0]
                                            if pe_dst_live
                                            else (pe_dst_meta.get("name") if pe_dst_meta else "")
                                        ),
                                    })

                    # 2. Full NUL-terminated .rdata string literal comparison
                    str_bytes = rel.get("str_bytes")
                    if str_bytes is not None and 4 <= rtype <= 9 and ro + 4 <= len(target_bytes):
                        # In COFF .obj, unlinked REL32 bytes may carry a positive byte addend into the literal
                        # (e.g. inline memcpy loading tail chunks of a string literal at +7 / +9).
                        if not use_ltcg and ro + 4 <= len(comp["bytes"]):
                            comp_addend = struct.unpack_from("<i", comp["bytes"], ro)[0]
                            if 0 < comp_addend < len(str_bytes):
                                str_bytes = str_bytes[comp_addend:]
                        disp = struct.unpack_from("<i", target_bytes, ro)[0]
                        adj = max(0, rtype - 4)
                        tgt_rva = rva + ro + 4 + adj + disp
                        # A literal targeting a different section still needs a full check.
                        if rdata_va <= tgt_rva and tgt_rva + len(str_bytes) <= rdata_end:
                            pe_off = rdata_raw + (tgt_rva - rdata_va)
                            pe_str = raw[pe_off:pe_off + len(str_bytes)]
                        else:
                            section = pe.get_section_by_rva(tgt_rva)
                            pe_str = section.get_data(tgt_rva, len(str_bytes)) if section else None
                        is_wide = bool(rel.get("str_wide"))
                        # Include any characters after an embedded NUL. The final
                        # terminator is part of str_bytes and must match too.
                        checked_strings += 1
                        if pe_str != str_bytes:
                            string_mismatches.append({
                                "fn_va": f"0x{va:x}",
                                "fn_symbol": sym,
                                "file": rel_cpp,
                                "offset": f"+0x{ro:x}",
                                "encoding": "utf16" if is_wide else "ascii",
                                "pe_va": f"0x{img_base + tgt_rva:x}",
                                "compiled_len": len(str_bytes),
                                "pe_len": len(pe_str) if pe_str is not None else -1,
                                "compiled_preview": _preview_str(str_bytes, is_wide),
                                "pe_preview": _preview_str(pe_str, is_wide) if pe_str is not None else "<unterminated>",
                            })
    ambiguous_syms = sum(1 for vas in all_sym_to_vas.values() if len(vas) > 1)
    print(
        f"[audit_relocs] Audited {audited_units} units / {audited_funcs} funcs in {time.time() - t0:.2f}s "
        f"(skipped={skipped_units}, unambiguous_syms={len(unambiguous_sym_to_va)}, ambiguous_syms={ambiguous_syms})"
    )
    print(
        f"[audit_relocs] Direct CALL/JMP check: {checked_calls_jmps} checked ({checked_conditional} conditional), "
        f"{len(call_jmp_mismatches)} discrepancies"
    )
    print(
        f"[audit_relocs] Full NUL-terminated string check: {checked_strings} checked, "
        f"{len(string_mismatches)} discrepancies"
    )

    show_n = None if args.all else args.limit

    if call_jmp_mismatches:
        rows = call_jmp_mismatches if show_n is None else call_jmp_mismatches[:show_n]
        print(f"\nDirect CALL / Tail JMP Discrepancies (showing {len(rows)}/{len(call_jmp_mismatches)}):")
        for m in rows:
            dst_hint = f" ({m['pe_dst_name']})" if m["pe_dst_name"] else ""
            print(
                f"  {m['insn_va']} ({m['op']:4s}) in {m['file']} :: {m['fn_symbol']} ({m['fn_va']}{m['offset']}): "
                f"calls '{m['reloc_symbol']}' (defined={m['defined_va']}) != PE dst {m['pe_dst_va']}{dst_hint}"
            )

    if string_mismatches:
        rows = string_mismatches if show_n is None else string_mismatches[:show_n]
        print(f"\nFull NUL-Terminated String Literal Discrepancies (showing {len(rows)}/{len(string_mismatches)}):")
        for m in rows:
            print(
                f"  {m['fn_va']}{m['offset']} [{m['encoding']}] in {m['file']} :: {m['fn_symbol']}: "
                f"compiled={m['compiled_preview']} != PE@{m['pe_va']}={m['pe_preview']}"
            )

    if not work_items:
        incomplete.append("No annotated units selected")
    for reason in incomplete:
        print(f"[audit_relocs] Incomplete: {reason}")

    if args.json_out:
        out_p = Path(args.json_out)
        out_p.parent.mkdir(parents=True, exist_ok=True)
        payload = {
            "generated_at": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
            "audited_units": audited_units,
            "audited_funcs": audited_funcs,
            "skipped_units": skipped_units,
            "incomplete": incomplete,
            "unambiguous_symbols": len(unambiguous_sym_to_va),
            "ambiguous_symbols": ambiguous_syms,
            "checked_calls_jmps": checked_calls_jmps,
            "checked_conditional": checked_conditional,
            "call_jmp_mismatches_count": len(call_jmp_mismatches),
            "checked_strings": checked_strings,
            "string_mismatches_count": len(string_mismatches),
            "call_jmp_mismatches": call_jmp_mismatches,
            "string_mismatches": string_mismatches,
        }
        out_p.write_text(json.dumps(payload, indent=2), encoding="utf-8")
        print(f"\n[audit_relocs] Wrote JSON report to {out_p}")

    if args.strict and (incomplete or call_jmp_mismatches or string_mismatches):
        sys.exit(1)


if __name__ == "__main__":
    main()
