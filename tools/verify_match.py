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
import bisect
import collections
import concurrent.futures
import difflib
import functools
import hashlib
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


def parse_directives(cpp_path: Path) -> tuple[list[str], list[str], bool, list[dict]]:
    """Parse // @decomp-flags, // @decomp-remove-flag(s), // @decomp-ltcg, and // @decomp directives."""
    return parse_source_directives(cpp_path.read_text(encoding="utf-8", errors="ignore"))


def parse_source_directives(txt: str) -> tuple[list[str], list[str], bool, list[dict]]:
    extra_flags: list[str] = []
    remove_flags: list[str] = []
    use_ltcg = False
    funcs: list[dict] = []

    for line in txt.splitlines():
        s = line.strip()
        if s == "// @decomp-ltcg" or s.startswith("// @decomp-ltcg "):
            use_ltcg = True
        elif s.startswith("// @decomp-remove-flags"):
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
    return extra_flags, remove_flags, use_ltcg, funcs


def collect_live_src_symbols(src_dir: Path) -> dict[int, tuple[str, str]]:
    """Read every annotation using the same field rules as the verifier."""
    result = {}
    for path in sorted(src_dir.rglob("*.cpp")):
        rel = path.relative_to(ROOT).as_posix()
        for entry in parse_directives(path)[3]:
            va = int(entry["va"], 16)
            if va in result:
                raise ValueError(f"Duplicate VA {va:#x} in {result[va][1]} and {rel}")
            result[va] = (entry["symbol"], rel)
    return result


_LTCG_DATA_STUB_STRIDE = 0x10000  # 64 KB per synthetic data stub to avoid addend overlap


@functools.lru_cache(maxsize=1)
def verified_epoch_offset():
    """Resolve the CRT thread epoch from the TLS template and both initializer routines."""
    from check_data_refs import thread_epoch_offset
    image = ROOT / load_config()["binary_path"]
    with pefile.PE(str(image), fast_load=True) as pe:
        pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_TLS"]])
        return thread_epoch_offset(pe, pe.OPTIONAL_HEADER.ImageBase)


def _make_stub_coff(syms: list[str], out_path: Path) -> None:
    """Write a minimal native AMD64 COFF .obj with .text (code) and .bss (spaced data) stubs for LTCG."""
    code_syms: list[str] = []
    data_syms: list[str] = []
    epoch = "_Init_thread_epoch" in syms
    for s in syms:
        if s == "_Init_thread_epoch":
            continue
        if s in ("_fltused", "_tls_index") or s.startswith("g_") or "@@3" in s:
            data_syms.append(s)
        else:
            code_syms.append(s)

    text_data = b"\xC3" * (16 * max(1, len(code_syms)))
    bss_size = _LTCG_DATA_STUB_STRIDE * max(1, len(data_syms))
    strtab = bytearray(4)
    sym_recs = bytearray()

    def _add_sym(name: str, val: int, sec_num: int) -> None:
        sb = name.encode("latin1")
        if len(sb) <= 8:
            name_field = sb.ljust(8, b"\x00")
        else:
            off = len(strtab)
            strtab.extend(sb + b"\x00")
            name_field = struct.pack("<II", 0, off)
        sym_recs.extend(name_field + struct.pack("<IhHBB", val, sec_num, 0, 2, 0))

    for idx, s in enumerate(code_syms):
        _add_sym(s, idx * 16, 1)
    for idx, s in enumerate(data_syms):
        _add_sym(s, idx * _LTCG_DATA_STUB_STRIDE, 2)

    # SECREL uses the offset in the TLS section, independent of code symbol
    # order. Keep the resulting immediate in the strict byte comparison.
    sec_tls = b""
    if epoch:
        offset = verified_epoch_offset()
        _add_sym("_Init_thread_epoch", offset, 3)
        sec_tls = b".tls\0\0\0\0" + struct.pack("<IIIIIIHHI", 0, 0, offset + 4, 0, 0, 0, 0, 0, 0xC0000080)
    struct.pack_into("<I", strtab, 0, len(strtab))
    section_count = 2 + int(epoch)
    raw_ptr_text = 20 + section_count * 40
    sym_ptr = raw_ptr_text + len(text_data)
    total_syms = len(code_syms) + len(data_syms) + int(epoch)

    hdr = struct.pack("<HHIIIHH", 0x8664, section_count, 0, sym_ptr, total_syms, 0, 0)
    sec_text = b".text\x00\x00\x00" + struct.pack("<IIIIIIHHI", 0, 0, len(text_data), raw_ptr_text, 0, 0, 0, 0, 0x60000020)
    # Use uninitialized .bss (PointerToRawData=0) so 64 KB spacing per data stub costs 0 disk bytes
    sec_bss = b".bss\x00\x00\x00\x00" + struct.pack("<IIIIIIHHI", 0, 0, bss_size, 0, 0, 0, 0, 0, 0xC0000080)
    out_path.write_bytes(hdr + sec_text + sec_bss + sec_tls + text_data + sym_recs + strtab)


def _extract_unresolved_symbols(link_out: str) -> list[str]:
    """Parse LNK2001/LNK2019 unresolved external symbol names from MSVC link.exe output."""
    found: list[str] = []
    seen: set[str] = set()
    for m in re.finditer(r'unresolved external symbol (?:"[^"]+" \(([^)]+)\)|(\S+))', link_out):
        sym = (m.group(1) or m.group(2)).rstrip(".,;:")
        if sym and sym not in seen:
            seen.add(sym)
            found.append(sym)
    return found


def compile_ltcg_unit(
    cl_path: Path,
    cpp_path: Path,
    obj_path: Path,
    flags: list[str],
    include_dirs: list[Path],
    directives: list[dict],
    env: dict[str, str] | None = None,
) -> tuple[bool, str, Path, Path]:
    """Compile with /GL and link via link.exe /LTCG with iterative unresolved-symbol stubbing."""
    ltcg_flags = list(flags) + ([] if "/GL" in flags else ["/GL"])
    ok, out = compile_unit(cl_path, None, cpp_path, obj_path, ltcg_flags, include_dirs, env=env)
    dll_path = obj_path.with_suffix(".ltcg.dll")
    map_path = obj_path.with_suffix(".ltcg.map")
    if not ok:
        return False, out, dll_path, map_path

    link_path = cl_path.parent / "link.exe"
    # Keep private helpers in their original calling convention. The linker
    # must retain them through real references from the annotated roots.
    exports = [f"/EXPORT:{d['symbol']}" for d in directives if d.get("linkage") != "internal"]
    base_cmd = [
        str(link_path), "/nologo", "/LTCG", "/DLL", "/NOENTRY", "/NODEFAULTLIB",
        "/OPT:REF", "/OPT:NOICF", f"/MAP:{map_path}", f"/OUT:{dll_path}",
    ] + exports + [str(obj_path)]

    stub_path = obj_path.with_suffix(".ltcg_stubs.obj")
    unresolved: list[str] = []
    seen: set[str] = set()
    last_out = ""

    for _attempt in range(6):
        cmd = base_cmd + ([str(stub_path)] if unresolved else [])
        proc = subprocess.run(cmd, env=env, capture_output=True, text=True)
        last_out = (proc.stdout + "\n" + proc.stderr).strip()
        if proc.returncode == 0:
            return True, last_out, dll_path, map_path

        newly_found = [s for s in _extract_unresolved_symbols(last_out) if s not in seen]
        if not newly_found:
            rem = _extract_unresolved_symbols(last_out)
            if rem:
                last_out += f"\n[ltcg] remaining unresolved symbols: {rem}"
            return False, last_out, dll_path, map_path

        for s in newly_found:
            seen.add(s)
            unresolved.append(s)
        _make_stub_coff(unresolved, stub_path)

    rem = _extract_unresolved_symbols(last_out)
    if rem:
        last_out += f"\n[ltcg] max stub iterations reached; remaining unresolved symbols: {rem}"
    return False, last_out, dll_path, map_path


def linked_internal_entries(directives, entries, roots):
    """Resolve private functions uniquely in the code section of the link map."""
    occupied = set(roots.values())
    result = {}
    for d in directives:
        if d.get("linkage") != "internal":
            continue
        name = d["symbol"]
        # Constructors and assignment operators have fixed C++ names. Match
        # their entire decorated signature and verify each incoming branch.
        special = name.startswith(("??0", "??4"))
        if not special:
            suffix = re.fullmatch(r"\w+_(1[0-9A-Fa-f]{8})", name)
            if not suffix or int(suffix[1], 16) != int(d["va"], 16):
                raise ValueError(f"Private symbol needs a matching address suffix: {name}")
        matches = [(rva, symbol) for rva, section, symbol, stub in entries
                   if section == 1 and not stub and
                   (symbol == name if special else symbol.startswith("?" + name + "@"))]
        if (len(matches) != 1 or name in roots or matches[0][0] in occupied or
                sum(rva == matches[0][0] for rva, _, _, _ in entries) != 1):
            raise ValueError(f"Missing, folded or ambiguous private function: {name}")
        result[name] = matches[0]
        occupied.add(matches[0][0])
    return result


def parse_ltcg_dll(dll_path: Path, map_path: Path, directives=()) -> dict[str, dict]:
    """Extract exported and annotated private functions, relocation masks and constants."""
    import capstone
    from capstone.x86 import X86_OP_MEM, X86_REG_RIP

    # Keep the temporary DLL removable while parsed sections are still referenced.
    pe = pefile.PE(data=dll_path.read_bytes(), fast_load=False)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    md.detail = True

    # Parse all .pdata RUNTIME_FUNCTION entries and resolve UNW_FLAG_CHAININFO chains
    pdata_entries: list[tuple[int, int, int]] = []
    pdata_by_begin: dict[int, tuple[int, int, int]] = {}
    for sec in pe.sections:
        if sec.Name.rstrip(b"\x00") == b".pdata":
            pb = sec.get_data()
            for off in range(0, len(pb) - 11, 12):
                b, e, u = struct.unpack_from("<III", pb, off)
                if b == 0 and e == 0:
                    break
                pdata_entries.append((b, e, u))
                pdata_by_begin[b] = (b, e, u)
    pdata_entries.sort(key=lambda x: x[0])

    root_cache: dict[int, int] = {}

    def _resolve_root(begin_rva: int) -> int:
        if begin_rva in root_cache:
            return root_cache[begin_rva]
        cur = begin_rva
        visited: set[int] = set()
        while cur in pdata_by_begin and cur not in visited:
            visited.add(cur)
            _b, _e, u_rva = pdata_by_begin[cur]
            try:
                hdr = pe.get_data(u_rva, 4)
            except Exception:
                break
            if len(hdr) < 4:
                break
            flags = (hdr[0] >> 3) & 0x1F
            if (flags & 0x04) == 0:  # UNW_FLAG_CHAININFO not set -> this is root
                break
            code_cnt = hdr[2]
            chain_off = 4 + ((code_cnt + 1) & ~1) * 2
            try:
                chain_rf = pe.get_data(u_rva + chain_off, 12)
            except Exception:
                break
            if len(chain_rf) < 12:
                break
            chain_b, _chain_e, _chain_u = struct.unpack_from("<III", chain_rf, 0)
            if chain_b == 0 or chain_b == cur:
                break
            cur = chain_b
        root_cache[begin_rva] = cur
        return cur

    # Parse linker .map for code boundaries, .rdata constant symbols, and stub-aware addend resolution
    map_code_rvas: list[int] = []
    map_sym_by_rva: dict[int, str] = {}
    map_stub_rvas: set[int] = set()
    map_sorted_entries: list[tuple[int, int, str, bool]] = []  # (rva, sec_idx, sym_name, is_stub)
    if map_path.exists():
        img_base = pe.OPTIONAL_HEADER.ImageBase
        for line in map_path.read_text(encoding="utf-8", errors="ignore").splitlines():
            m = re.match(r"^\s*([0-9a-fA-F]{4}):[0-9a-fA-F]+\s+(\S+)\s+([0-9a-fA-F]{8,16})\s+(.*)$", line)
            if m:
                sec_idx = int(m.group(1), 16)
                sym_name = m.group(2)
                addr = int(m.group(3), 16)
                tail = m.group(4)
                is_stub = ".ltcg_stubs.obj" in tail
                rva = addr - img_base
                if rva > 0:
                    map_sym_by_rva[rva] = sym_name
                    if is_stub:
                        map_stub_rvas.add(rva)
                    map_sorted_entries.append((rva, sec_idx, sym_name, is_stub))
                    if sec_idx == 1:
                        map_code_rvas.append(rva)
        map_code_rvas = sorted(set(map_code_rvas))
        map_sorted_entries.sort(key=lambda x: x[0])
    map_sorted_rvas = [e[0] for e in map_sorted_entries]

    def _sec_index_for_rva(rva_val: int) -> int:
        for idx_s, s in enumerate(pe.sections, start=1):
            if s.VirtualAddress <= rva_val < s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData):
                return idx_s
        return 0

    def _resolve_map_symbol(target_rva: int, default_prefix: str) -> tuple[str, bool, bool]:
        """
        Resolve target_rva to (symbol_or_sym_plus_addend, is_stub, stub_overlap).
        Accounts for addends into synthetic data stubs and detects overlapping stub ranges.
        """
        if target_rva in map_sym_by_rva:
            is_s = target_rva in map_stub_rvas
            # Check if a preceding stub sits closer than _LTCG_DATA_STUB_STRIDE (legacy overlap)
            overlap = False
            if is_s:
                pos = bisect.bisect_left(map_sorted_rvas, target_rva)
                if pos > 0:
                    p_rva, p_sec, _p_name, p_stub = map_sorted_entries[pos - 1]
                    if p_stub and p_sec == map_sorted_entries[pos][1] and (target_rva - p_rva) < 0x100:
                        overlap = True
            return map_sym_by_rva[target_rva], is_s, overlap

        t_sec = _sec_index_for_rva(target_rva)
        pos = bisect.bisect_right(map_sorted_rvas, target_rva) - 1
        if pos >= 0:
            s_rva, s_sec, s_name, s_stub = map_sorted_entries[pos]
            if s_sec == t_sec and s_rva <= target_rva:
                addend = target_rva - s_rva
                # For spaced synthetic data stubs, addends within stride belong unambiguously to s_name
                if s_stub:
                    overlap = False
                    if pos + 1 < len(map_sorted_entries):
                        n_rva, n_sec, _n_name, n_stub = map_sorted_entries[pos + 1]
                        if n_stub and n_sec == s_sec and (n_rva - s_rva) < 0x100:
                            overlap = True
                    return f"{s_name}+0x{addend:x}", True, overlap
                if addend <= 0x10000:
                    return f"{s_name}+0x{addend:x}", False, False
        return f"{default_prefix}_{target_rva:x}", False, False

    text_sec = next((s for s in pe.sections if s.Name.rstrip(b"\x00").startswith(b".text")), None)
    text_end = (text_sec.VirtualAddress + text_sec.Misc_VirtualSize) if text_sec else 0
    rdata_secs = [
        s for s in pe.sections
        if (s.Characteristics & 0x00000040) != 0 and (s.Characteristics & 0x80000000) == 0
    ]
    all_init_data_secs = [s for s in pe.sections if (s.Characteristics & 0x00000040) != 0]

    # FP/SIMD instruction prefixes that reference scalar/vector constants in .rdata
    _FP_SIMD_PREFIXES = (
        "movss", "movsd", "movaps", "movups", "movapd", "movupd", "movdqa", "movdqu", "movd", "movq",
        "lddqu", "vbroadcast", "vmov", "addss", "addsd", "addps", "addpd", "subss", "subsd", "subps", "subpd",
        "mulss", "mulsd", "mulps", "mulpd", "divss", "divsd", "divps", "divpd",
        "minss", "minsd", "minps", "minpd", "maxss", "maxsd", "maxps", "maxpd",
        "sqrtss", "sqrtsd", "sqrtps", "sqrtpd", "rsqrt", "rcp",
        "comiss", "comisd", "ucomiss", "ucomisd", "cmpss", "cmpsd", "cmpps", "cmppd",
        "andps", "andpd", "andnps", "andnpd", "orps", "orpd", "xorps", "xorpd",
        "pand", "por", "pxor", "padd", "psub", "pmul", "pcmp", "pshuf", "shufps", "shufpd",
        "cvtss", "cvtsd", "cvtps", "cvtpd", "cvtsi", "cvtdq", "roundss", "roundsd", "roundps", "roundpd",
        "unpck", "punpck", "pack", "blend",
    )

    result: dict[str, dict] = {}
    if not hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
        return result

    roots = {exp.name.decode("latin1"): exp.address
             for exp in pe.DIRECTORY_ENTRY_EXPORT.symbols if exp.name}
    internal = linked_internal_entries(directives, map_sorted_entries, roots)
    functions = dict(roots)
    functions.update({name: rva for name, (rva, _) in internal.items()})
    declared = {d["symbol"]: int(d["va"], 16) for d in directives} if internal else {}
    private_vas = {rva: declared[key] for key, (rva, _) in internal.items()}
    for name, b in functions.items():
        frag_count = 1

        if b in pdata_by_begin:
            cur_end = pdata_by_begin[b][1]
            # Follow contiguous chained/sibling unwind fragments belonging to root `b`
            for fb, fe, _fu in pdata_entries:
                if fb < cur_end:
                    continue
                if _resolve_root(fb) != b:
                    break
                if fb > cur_end:
                    gap = pe.get_data(cur_end, fb - cur_end)
                    if not all(byte in (0xCC, 0x90) for byte in gap):
                        break
                cur_end = max(cur_end, fe)
                frag_count += 1
            e = min(cur_end, text_end) if text_end else cur_end
        else:
            nxt = [r for r in map_code_rvas if r > b]
            e = min(nxt[0], text_end) if (nxt and text_end) else (nxt[0] if nxt else text_end)

        if e <= b:
            continue

        fn_bytes = pe.get_data(b, e - b)
        mask = bytearray(len(fn_bytes))
        fn_relocs = []

        from capstone.x86 import (
            X86_OP_REG,
            X86_REG_RAX, X86_REG_RCX, X86_REG_RDX,
            X86_REG_R8, X86_REG_R9, X86_REG_R10, X86_REG_R11,
        )
        _VOLATILE_REGS = {
            X86_REG_RAX, X86_REG_RCX, X86_REG_RDX,
            X86_REG_R8, X86_REG_R9, X86_REG_R10, X86_REG_R11,
        }
        imgbase_regs: set[int] = set()
        used_imgbase = False

        for ins in md.disasm(fn_bytes, b):
            ins_off = ins.address - b
            # Check for RIP-relative memory operand (always disp32 in x64, even if Capstone reports disp_size==2)
            rip_op = next(
                (op for op in ins.operands if op.type == X86_OP_MEM and op.mem.base == X86_REG_RIP),
                None,
            )
            if rip_op is not None and ins.disp_offset > 0 and ins.disp_offset + 4 <= ins.size:
                rel_off = ins_off + ins.disp_offset
                for bi in range(rel_off, min(rel_off + 4, len(mask))):
                    mask[bi] = 1
                disp = struct.unpack_from("<i", ins.bytes, ins.disp_offset)[0]
                target_rva = (ins.address + ins.size + disp) & 0xFFFFFFFF
                rip_adj = ins.size - (ins.disp_offset + 4)

                # Track registers loaded with __ImageBase (lea reg, [rip - cur_rva] -> target_rva == 0)
                if ins.mnemonic == "lea" and len(ins.operands) >= 2 and ins.operands[0].type == X86_OP_REG:
                    dst_reg = ins.operands[0].reg
                    if target_rva == 0:
                        imgbase_regs.add(dst_reg)
                        used_imgbase = True
                    else:
                        imgbase_regs.discard(dst_reg)

                sym_name, is_stub, stub_overlap = _resolve_map_symbol(target_rva, "rva")
                const_bytes = None
                in_rdata = (not is_stub) and any(
                    ds.VirtualAddress <= target_rva < ds.VirtualAddress + ds.Misc_VirtualSize
                    for ds in rdata_secs
                )
                in_init_data = in_rdata or ((not is_stub) and any(
                    ds.VirtualAddress <= target_rva < ds.VirtualAddress + ds.Misc_VirtualSize
                    for ds in all_init_data_secs
                ))
                if in_init_data:
                    const_bytes = pe.get_data(target_rva, 16)

                is_fp_const = in_rdata and (
                    sym_name.startswith(("__real@", "__xmm@", "__ymm@"))
                    or (
                        ins.mnemonic.startswith(_FP_SIMD_PREFIXES)
                        and rip_op.size in (4, 8, 16)
                    )
                )
                check_len = None
                if is_fp_const:
                    if sym_name.startswith("__xmm@") or rip_op.size == 16:
                        check_len = 16
                    elif sym_name.startswith("__real@"):
                        check_len = 8 if len(sym_name) > 15 else 4
                    else:
                        check_len = rip_op.size

                fn_relocs.append({
                    "offset": rel_off,
                    "size": 4,
                    "type": 4 + rip_adj,
                    "target": sym_name,
                    "const_bytes": const_bytes,
                    "verify_const": is_fp_const,
                    "check_len": check_len,
                    "is_stub": is_stub,
                    "stub_overlap": stub_overlap,
                })
            elif used_imgbase:
                # Mask IMAGE_REL_AMD64_ADDR32NB (type=3) disp32 operands:
                #   (a) memory op indexed off an active __ImageBase register with disp32 in a PE section, OR
                #   (b) LEA with disp32 matching an exact linker .map symbol RVA (e.g. lea rdx, [rax*8 + rva_sym])
                mem_op = next((op for op in ins.operands if op.type == X86_OP_MEM), None)
                if mem_op is not None and ins.disp_offset > 0 and ins.disp_offset + 4 <= ins.size:
                    disp32 = struct.unpack_from("<I", ins.bytes, ins.disp_offset)[0]
                    is_base_rel = (
                        mem_op.mem.base in imgbase_regs
                        or (mem_op.mem.index in imgbase_regs and mem_op.mem.scale == 1)
                    )
                    in_any_sec = any(
                        s.VirtualAddress <= disp32 < s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData)
                        for s in pe.sections
                    )
                    is_exact_lea_sym = (ins.mnemonic == "lea" and disp32 in map_sym_by_rva)
                    if (is_base_rel and in_any_sec) or is_exact_lea_sym:
                        rel_off = ins_off + ins.disp_offset
                        for bi in range(rel_off, min(rel_off + 4, len(mask))):
                            mask[bi] = 1
                        sym_name, is_stub, stub_overlap = _resolve_map_symbol(disp32, "rva")
                        fn_relocs.append({
                            "offset": rel_off,
                            "size": 4,
                            "type": 3,  # IMAGE_REL_AMD64_ADDR32NB
                            "target": sym_name,
                            "const_bytes": None,
                            "verify_const": False,
                            "check_len": None,
                            "is_stub": is_stub,
                            "stub_overlap": stub_overlap,
                        })

                # Propagate or invalidate __ImageBase register tracking
                if ins.mnemonic == "call":
                    imgbase_regs.difference_update(_VOLATILE_REGS)
                elif ins.mnemonic == "mov" and len(ins.operands) == 2 and ins.operands[0].type == X86_OP_REG:
                    if ins.operands[1].type == X86_OP_REG and ins.operands[1].reg in imgbase_regs:
                        imgbase_regs.add(ins.operands[0].reg)
                    else:
                        imgbase_regs.discard(ins.operands[0].reg)
                elif len(ins.operands) >= 1 and ins.operands[0].type == X86_OP_REG:
                    if ins.mnemonic not in ("cmp", "test", "push"):
                        imgbase_regs.discard(ins.operands[0].reg)

            # Mask external CALL / JMP rel32 displacements
            if ins.size == 5 and ins.bytes[0] in (0xE8, 0xE9):
                disp = struct.unpack_from("<i", ins.bytes, 1)[0]
                target_rva = (ins.address + 5 + disp) & 0xFFFFFFFF
                if not (b <= target_rva < e):
                    rel_off = ins_off + 1
                    for bi in range(rel_off, min(rel_off + 4, len(mask))):
                        mask[bi] = 1
                    call_sym, call_is_stub, call_overlap = _resolve_map_symbol(target_rva, "call")
                    fn_relocs.append({
                        "offset": rel_off,
                        "size": 4,
                        "type": 4,
                        "target": call_sym,
                        "const_bytes": None,
                        "is_stub": call_is_stub,
                        "stub_overlap": call_overlap,
                    })
                    if target_rva in private_vas and name in declared:
                        fn_relocs[-1]["expected_disp"] = private_vas[target_rva] - (declared[name] + rel_off + 4)

        result[name] = {
            "bytes": fn_bytes,
            "reloc_mask": bytes(mask),
            "relocs": fn_relocs,
            "section": ".text",
            "frag_count": frag_count,
        }
    if internal:
        # Every private body must have a direct, image-checked path from an
        # annotated export. A named private parent must itself be reachable.
        owners = {d["symbol"] for d in directives if d["symbol"] in roots}
        references = collections.defaultdict(set)
        for owner in owners | internal.keys():
            body = result[owner]
            for rel in body["relocs"]:
                pos = rel["offset"]
                if ("expected_disp" in rel and not rel["is_stub"] and rel["type"] == 4 and pos > 0 and
                        body["bytes"][pos - 1] in (0xe8, 0xe9)):
                    disp, = struct.unpack_from("<i", body["bytes"], pos)
                    references[owner].add((functions[owner] + pos + 4 + disp, rel["target"]))
        check_private_callers(directives, internal, owners, references)
    return result


def check_private_callers(directives, internal, owners, references):
    parents = {d["symbol"]: d.get("caller") for d in directives}
    reached = set(owners)
    remaining = set(internal)
    while remaining:
        ready = set()
        for key in remaining:
            parent = parents[key]
            candidates = {parent} & reached if parent else owners
            if any(internal[key] in references.get(owner, ()) for owner in candidates):
                ready.add(key)
        if not ready:
            raise ValueError(f"Missing direct reference to private function: {sorted(remaining)}")
        reached.update(ready)
        remaining.difference_update(ready)


def parse_coff_obj(obj_path: Path, *, data_symbols: dict | None = None) -> dict[str, dict]:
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
            "size": raw_sz,
            "relocs": relocs,
            "chars": s_chars,
        })

    sym_names: dict[int, str] = {}
    external_symbols = set()
    sym_data: dict[int, tuple[int, int]] = {}  # sym_idx -> (sec_num, val)
    symbols_by_sec: dict[int, list[tuple[int, str, int]]] = {}
    i = 0
    while i < num_syms:
        off = symtab_off + i * 18
        name = read_name(data[off : off + 8])
        val, sec_num, sym_type, storage_cls, num_aux = struct.unpack_from("<IhHBB", data, off + 8)
        # Undefined externals share a single identity across object files.
        # Exclude common symbols, which encode their allocation size in val.
        if storage_cls == 2 and sec_num == 0 and val == 0:
            external_symbols.add(i)
        sym_names[i] = name
        sym_data[i] = (sec_num, val)
        if sec_num > 0 and storage_cls in (2, 3):
            is_code = (sections[sec_num - 1]["chars"] & 0x00000020) != 0
            if is_code and not name.startswith((".", "$")):
                symbols_by_sec.setdefault(sec_num, []).append((val, name, sym_type))
        i += 1 + num_aux

    if data_symbols is not None:
        # Expose section-relative offsets and named data relocations to the initializer audit.
        for index, (sec_num, value) in sym_data.items():
            name = sym_names[index]
            if sec_num <= 0 or not name.startswith("?"):
                continue
            sec = sections[sec_num - 1]
            if sec["chars"] & 0xc0:
                if "named_relocs" not in sec:
                    sec["named_relocs"] = [(pos, sym_names[sym], kind)
                                           for pos, sym, kind in sec["relocs"]]
                data_symbols[name] = (sec, value)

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
                        "undefined_external": r_symidx in external_symbols,
                        "target": sym_names.get(r_symidx, f"sym#{r_symidx}"),
                        "local_offset": t_val - val if t_sec == sec_num and val <= t_val < end else None,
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

    # Check private calls even when the symbol has not yet been added to src.
    for rel in relocs or ():
        if "expected_disp" in rel:
            pos = rel["offset"]
            if pos + 4 <= n:
                expected = struct.pack("<i", rel["expected_disp"])
                for j, value in enumerate(expected, pos):
                    if value != target[j]:
                        mismatches.append((j, target[j], value))
                        matched_bytes -= 1

    # Verify float/xmm .rdata constants referenced via REL32 relocations match target binary's constant values
    const_mismatches = []
    verified_consts = 0
    if relocs and rva is not None and raw_exe is not None and secs is not None and len(mismatches) == 0 and len(target) == len(c_bytes):
        s_rdata = secs.get(".rdata")
        if s_rdata:
            for rel in relocs:
                tname = rel["target"]
                cb = rel.get("const_bytes")
                should_check = rel.get("verify_const") or tname.startswith("__real@") or tname.startswith("__xmm@")
                if cb and should_check:
                    ro = rel["offset"]
                    if ro + 4 <= len(target):
                        disp = struct.unpack_from("<i", target, ro)[0]
                        # REL32_N adjusts RIP end by N bytes
                        adj = max(0, rel["type"] - 0x0004)
                        tgt_rva = rva + ro + 4 + adj + disp
                        if s_rdata.VirtualAddress <= tgt_rva < s_rdata.VirtualAddress + s_rdata.SizeOfRawData:
                            off = s_rdata.PointerToRawData + (tgt_rva - s_rdata.VirtualAddress)
                            check_len = rel.get("check_len") or (16 if tname.startswith("__xmm@") else (8 if len(tname) > 15 else 4))
                            exe_val = raw_exe[off : off + check_len]
                            verified_consts += 1
                            if exe_val != cb[:check_len]:
                                const_mismatches.append((tname, exe_val.hex(), cb[:check_len].hex()))

    exact = (len(target) == len(c_bytes)) and (len(mismatches) == 0) and (len(const_mismatches) == 0)
    pct = round((matched_bytes / max_n) * 100.0, 2)
    return {
        "exact": exact,
        "match_pct": 100.0 if exact else min(pct, 99.9 if const_mismatches else 99.99),
        "target_size": len(target),
        "compiled_size": len(c_bytes),
        "mismatch_count": len(mismatches) + abs(len(target) - len(c_bytes)) + len(const_mismatches),
        "first_mismatches": mismatches[:8],
        "const_mismatches": const_mismatches,
        "verified_consts": verified_consts,
    }


_REG_CANON_MAP = {
    "al": "rax", "ah": "rax", "ax": "rax", "eax": "rax", "rax": "rax",
    "bl": "rbx", "bh": "rbx", "bx": "rbx", "ebx": "rbx", "rbx": "rbx",
    "cl": "rcx", "ch": "rcx", "cx": "rcx", "ecx": "rcx", "rcx": "rcx",
    "dl": "rdx", "dh": "rdx", "dx": "rdx", "edx": "rdx", "rdx": "rdx",
    "sil": "rsi", "si": "rsi", "esi": "rsi", "rsi": "rsi",
    "dil": "rdi", "di": "rdi", "edi": "rdi", "rdi": "rdi",
    "bpl": "rbp", "bp": "rbp", "ebp": "rbp", "rbp": "rbp",
    "spl": "rsp", "sp": "rsp", "esp": "rsp", "rsp": "rsp",
}
for _rn in range(8, 16):
    _base = f"r{_rn}"
    for _suf in ("", "d", "w", "b"):
        _REG_CANON_MAP[f"{_base}{_suf}"] = _base


def _canon_reg(name: str) -> str:
    if not name:
        return ""
    if name in _REG_CANON_MAP:
        return _REG_CANON_MAP[name]
    if name.startswith(("xmm", "ymm", "zmm")):
        return "xmm" + name[3:]
    return name


def diagnose_mismatch(va: int, target: bytes, compiled: bytes, reloc_mask: bytes | None = None) -> dict:
    """
    Purely diagnostic analysis of non-exact x64 functions:
      - reg_perms: consistent register allocation permutations (e.g. rcx<->rdx)
      - swapped_sib: [base + index*1 + disp] vs [index + base*1 + disp]
      - stack_shifts: [rsp+X] / [rbp+X] displacement deltas
      - sched_windows: reordered 2..8 instruction windows with identical normalized multisets
    Does NOT affect strict byte-for-byte exactness acceptance.
    """
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG, X86_REG_RBP, X86_REG_RIP, X86_REG_RSP

    md = Cs(CS_ARCH_X86, CS_MODE_64)
    md.detail = True
    t_ins = list(md.disasm(target, va))
    c_ins = list(md.disasm(compiled, va))

    def _shape_token(ins) -> str:
        parts = []
        for op in ins.operands:
            if op.type == X86_OP_REG:
                r = op.reg
                parts.append("sp" if r in (X86_REG_RSP, X86_REG_RBP) else f"r{op.size}")
            elif op.type == X86_OP_MEM:
                if op.mem.base == X86_REG_RIP:
                    parts.append(f"rip{op.size}")
                elif op.mem.base in (X86_REG_RSP, X86_REG_RBP):
                    parts.append(f"spmem{op.size}")
                else:
                    parts.append(f"m{op.size}")
            elif op.type == X86_OP_IMM:
                parts.append("rel" if ins.mnemonic.startswith(("j", "call")) else "imm")
        return f"{ins.mnemonic}({','.join(parts)})"

    t_shapes = [_shape_token(i) for i in t_ins]
    c_shapes = [_shape_token(i) for i in c_ins]

    reg_pairs: collections.Counter[tuple[str, str]] = collections.Counter()
    swapped_sib: list[int] = []
    stack_shifts: collections.Counter[tuple[str, int]] = collections.Counter()
    sched_windows: list[tuple[int, int]] = []  # (offset, window_len)

    def _inspect_pair(ti, ci):
        if ti.mnemonic != ci.mnemonic or len(ti.operands) != len(ci.operands):
            return
        if bytes(ti.bytes) == bytes(ci.bytes):
            return
        # Skip pure RIP-relative masked diffs
        if (
            reloc_mask is not None
            and len(ti.bytes) == len(ci.bytes)
            and ti.address - va >= 0
            and (ti.address - va) + len(ti.bytes) <= len(reloc_mask)
        ):
            base_off = ti.address - va
            if all(reloc_mask[base_off + k] or ti.bytes[k] == ci.bytes[k] for k in range(len(ti.bytes))):
                return

        for to, co in zip(ti.operands, ci.operands):
            if to.type != co.type:
                return
            if to.type == X86_OP_REG:
                tr = _canon_reg(ti.reg_name(to.reg))
                cr = _canon_reg(ci.reg_name(co.reg))
                if tr and cr and tr != cr:
                    reg_pairs[(tr, cr)] += 1
            elif to.type == X86_OP_MEM:
                tb, ti_idx, ts, td = to.mem.base, to.mem.index, to.mem.scale, to.mem.disp
                cb, ci_idx, cs, cd = co.mem.base, co.mem.index, co.mem.scale, co.mem.disp
                if tb == X86_REG_RIP and cb == X86_REG_RIP:
                    continue
                # Swapped SIB: [base + index*1 + disp] vs [index + base*1 + disp]
                if ts == 1 and cs == 1 and td == cd and ti_idx != 0 and ci_idx != 0:
                    if _canon_reg(ti.reg_name(tb)) == _canon_reg(ci.reg_name(ci_idx)) and _canon_reg(ti.reg_name(ti_idx)) == _canon_reg(ci.reg_name(cb)):
                        swapped_sib.append(ti.address - va)
                        continue
                # Stack-slot shift: [rsp+X] / [rbp+X]
                if tb in (X86_REG_RSP, X86_REG_RBP) and tb == cb and ti_idx == ci_idx and td != cd:
                    stack_shifts[(ti.reg_name(tb), cd - td)] += 1
                    continue
                # Base/index register permutation inside memory operand
                if td == cd and ts == cs:
                    if tb and cb:
                        tbr, cbr = _canon_reg(ti.reg_name(tb)), _canon_reg(ci.reg_name(cb))
                        if tbr != cbr:
                            reg_pairs[(tbr, cbr)] += 1
                    if ti_idx and ci_idx:
                        tir, cir = _canon_reg(ti.reg_name(ti_idx)), _canon_reg(ci.reg_name(ci_idx))
                        if tir != cir:
                            reg_pairs[(tir, cir)] += 1

    sm = difflib.SequenceMatcher(None, t_shapes, c_shapes, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for k in range(i2 - i1):
                _inspect_pair(t_ins[i1 + k], c_ins[j1 + k])
        elif tag == "replace":
            n_t, n_c = i2 - i1, j2 - j1
            if n_t == n_c and 2 <= n_t <= 8:
                if collections.Counter(t_shapes[i1:i2]) == collections.Counter(c_shapes[j1:j2]):
                    sched_windows.append((t_ins[i1].address - va, n_t))
                    continue
            for k in range(min(n_t, n_c)):
                _inspect_pair(t_ins[i1 + k], c_ins[j1 + k])

    # Condense mutual swaps (a->b and b->a) and strong directional mappings
    perm_labels: list[str] = []
    used_pairs: set[tuple[str, str]] = set()
    for (a, b), cnt in reg_pairs.most_common(12):
        if (a, b) in used_pairs:
            continue
        rev = reg_pairs.get((b, a), 0)
        if rev > 0:
            perm_labels.append(f"{a}<->{b}({cnt + rev})")
            used_pairs.add((a, b))
            used_pairs.add((b, a))
        elif cnt >= 2:
            perm_labels.append(f"{a}->{b}({cnt})")
            used_pairs.add((a, b))

    summary_parts: list[str] = []
    if perm_labels:
        summary_parts.append("reg-perm: " + ", ".join(perm_labels[:5]))
    if swapped_sib:
        offs = ", ".join(f"+0x{o:x}" for o in swapped_sib[:5])
        summary_parts.append(f"swapped-SIB: {len(swapped_sib)} ({offs})")
    if stack_shifts:
        sh = ", ".join(f"{r}{d:+x}({c})" for (r, d), c in stack_shifts.most_common(4))
        summary_parts.append(f"stack-shift: {sh}")
    if sched_windows:
        sw = ", ".join(f"+0x{o:x}[{w}]" for o, w in sched_windows[:5])
        summary_parts.append(f"ins-sched: {len(sched_windows)} windows ({sw})")

    return {
        "reg_perms": perm_labels,
        "swapped_sib": swapped_sib,
        "stack_shifts": dict(stack_shifts),
        "sched_windows": sched_windows,
        "summary": "; ".join(summary_parts),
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
    owners = {}
    output_paths = set()
    for cpp in cpp_files:
        extra_flags, remove_flags, use_ltcg, directives = parse_directives(cpp)
        if not directives:
            if args.units:
                parser.error(f"No function annotations in {cpp}")
            continue
        for directive in directives:
            va = int(directive["va"], 16)
            if va in owners:
                parser.error(f"Duplicate VA {va:#x} in {owners[va]} and {cpp}")
            owners[va] = cpp
        remove_set = set(remove_flags)
        unit_flags = [f for f in default_flags if f not in remove_set] + extra_flags
        try:
            rel_obj = cpp.relative_to(src_dir).with_suffix(".obj")
        except ValueError:
            rel_obj = Path("_wip") / cpp.with_suffix(".obj").name
        obj_path = build_dir / "obj" / rel_obj
        if obj_path in output_paths:
            parser.error(f"Multiple units would overwrite {obj_path}")
        output_paths.add(obj_path)
        work_items.append((cpp, obj_path, unit_flags, use_ltcg, directives))

    if not work_items:
        parser.error("No annotated units selected")

    def _compile_task(item):
        cpp, obj_path, flags, use_ltcg, directives = item
        if use_ltcg:
            ok, out, dll_path, map_path = compile_ltcg_unit(
                cl_path, cpp, obj_path, flags, include_dirs, directives, env=msvc_env
            )
            return cpp, obj_path, directives, ok, out, use_ltcg, dll_path, map_path
        ok, out = compile_unit(cl_path, None, cpp, obj_path, flags, include_dirs, env=msvc_env)
        return cpp, obj_path, directives, ok, out, False, None, None

    compiled_results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=min(args.jobs, max(1, len(work_items)))) as ex:
        for res in ex.map(_compile_task, work_items):
            compiled_results.append(res)

    # Preserve previously verified results when running on a subset of units
    res_path = build_dir / "match_results.json"
    results_map: dict[str, dict] = {}
    if args.units and not args.check_only and res_path.exists():
        results_map = json.loads(res_path.read_text(encoding="utf-8")).get("functions", {})

    total_checked = 0
    total_exact = 0
    compile_errors = 0

    for cpp, obj_path, directives, ok, out, use_ltcg, dll_path, map_path in compiled_results:
        rel_cpp = str(cpp.relative_to(ROOT)).replace("\\", "/")
        if not ok:
            compile_errors += 1
            print(f"[verify] COMPILE FAILED: {rel_cpp}\n{out}")
            continue

        obj_syms = parse_ltcg_dll(dll_path, map_path, directives) if use_ltcg else parse_coff_obj(obj_path)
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
                tag = f"DIFF ({cmp_res['match_pct']:.2f}%)"

            if not args.quiet or not cmp_res["exact"]:
                extra_diag = ""
                if use_ltcg:
                    extra_diag = f", frags={comp.get('frag_count', 1)}, consts={cmp_res['verified_consts']}"
                elif cmp_res["verified_consts"]:
                    extra_diag = f", consts={cmp_res['verified_consts']}"
                print(
                    f"  [{tag:13s}] {va_hex} {sym} "
                    f"(target={cmp_res['target_size']}B, compiled={cmp_res['compiled_size']}B, relocs={len(comp['relocs'])}{extra_diag})"
                )
                if not cmp_res["exact"] and cmp_res["first_mismatches"]:
                    md_diag = Cs(CS_ARCH_X86, CS_MODE_64)
                    t_ins_offs = [ins.address for ins in md_diag.disasm(target_bytes, 0)]
                    mis_ins_offs = []
                    seen_mo = set()
                    for bo, _tb, _cb in cmp_res["first_mismatches"]:
                        io = max((a for a in t_ins_offs if a <= bo), default=bo)
                        if io not in seen_mo:
                            seen_mo.add(io)
                            mis_ins_offs.append(f"+0x{io:x}")
                    print(f"    first mismatching insns: {', '.join(mis_ins_offs[:6])}")
                if not cmp_res["exact"]:
                    diag = diagnose_mismatch(va, target_bytes, comp["bytes"], comp["reloc_mask"])
                    if diag["summary"]:
                        print(f"    diag: {diag['summary']}")
                    if use_ltcg:
                        overlaps = [r for r in comp["relocs"] if r.get("stub_overlap")]
                        if overlaps:
                            ov_desc = ", ".join(f"+0x{r['offset']:x}({r['target']})" for r in overlaps[:5])
                            print(f"    ltcg stub-overlap relocs: {ov_desc}")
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

    if not args.check_only and (compile_errors or total_exact != len(owners)):
        sys.exit(f"[verify] Failed: {total_exact}/{len(owners)} exact, "
                 f"{compile_errors} compile errors. Results and dashboard unchanged.")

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
                subprocess.run([sys.executable, str(export_script)], check=True)
    else:
        print(
            f"[verify] Check-only: {total_exact}/{total_checked} exact byte matches "
            f"({compile_errors} compile errors) in {time.time() - t0:.2f}s."
        )
        if compile_errors > 0 or total_exact < total_checked:
            sys.exit(1)


if __name__ == "__main__":
    main()
