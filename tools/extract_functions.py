#!/usr/bin/env python3
"""
Extract the complete function catalog for r5apex.exe and classify functions by
subsystem and default decompilation status (unmatched / library / sdk / matched / cleaned).

Data sources combined:
  1. PE .pdata + UNWIND_INFO (merges chained unwind fragments into root parent functions)
  2. Gap recovery for leaf functions (direct call targets, vtable slots, IAT thunks, code runs)
  3. PE exports + IAT import jump thunks (FF 25 [rip+disp32])
  4. MSVC x64 RTTI CompleteObjectLocators & vtables (3,000+ classes)
  5. CRT _initterm tables (.CRT$XIA..XIZ, .CRT$XCA..XCZ) for startup initializers & atexit dtors
  6. skyhook-sdk Module_FindPattern(g_GameDll, ...) signatures for canonical function names
  7. RIP-relative string references for subsystem refinement & inspector hints
  8. Preserved user overrides (config/overrides.json) and matched unit results
"""

from __future__ import annotations

import argparse
from bisect import bisect_left
import json
import os
import re
import struct
import sys
import time
from collections import Counter, defaultdict
from pathlib import Path

import pefile


ROOT = Path(__file__).resolve().parent.parent


def load_config() -> dict:
    with open(ROOT / "decomp.json", "r", encoding="utf-8") as f:
        return json.load(f)


def load_subsystems(cfg: dict) -> dict:
    with open(ROOT / cfg["paths"]["subsystems_config"], "r", encoding="utf-8") as f:
        return json.load(f)


def parse_hex(val: str | int) -> int:
    return int(val, 16) if isinstance(val, str) else int(val)


def find_pattern_bytes(buf: bytes, pat_str: str) -> list[int]:
    tokens = pat_str.strip().split()
    if not tokens:
        return []
    # Build regex for fast C-level search in bytes
    regex_parts = []
    for tok in tokens:
        if "?" in tok:
            regex_parts.append(b".")
        else:
            b = int(tok, 16)
            regex_parts.append(re.escape(bytes([b])))
    rx = re.compile(b"".join(regex_parts), re.DOTALL)
    # Limit to first 2 matches to detect uniqueness quickly
    out = []
    for m in rx.finditer(buf):
        out.append(m.start())
        if len(out) >= 2:
            break
    return out


def extract_skyhook_patterns(sdk_src: Path, text_bytes: bytes, text_va: int) -> dict[int, tuple[str, str]]:
    """Scan skyhook-sdk for Module_FindPattern(g_GameDll, ...) -> GetPtr(v_Name)."""
    if not sdk_src.exists():
        return {}
    pat_re = re.compile(
        r'Module_FindPattern\s*\(\s*g_GameDll\s*,\s*"([0-9A-Fa-f? ]+)"\s*\)'
        r'(?:\s*\.[A-Za-z0-9_]+\([^)]*\))*'
        r'\s*\.GetPtr\s*\(\s*([A-Za-z0-9_]+)\s*\)'
    )
    # Also detect simple .FindPatternSingle / offset patterns with no chained offset modifications
    simple_re = re.compile(
        r'Module_FindPattern\s*\(\s*g_GameDll\s*,\s*"([0-9A-Fa-f? ]+)"\s*\)\s*\.GetPtr\s*\(\s*([A-Za-z0-9_]+)\s*\)'
    )
    found: dict[int, tuple[str, str]] = {}
    for root, _, files in os.walk(sdk_src):
        for fn in files:
            if not fn.endswith((".h", ".cpp")):
                continue
            p = Path(root) / fn
            rel = str(p.relative_to(sdk_src)).replace("\\", "/")
            try:
                txt = p.read_text(encoding="utf-8", errors="ignore")
            except OSError:
                continue
            for m in simple_re.finditer(txt):
                pat_str = m.group(1)
                raw_name = m.group(2)
                clean_name = raw_name[2:] if raw_name.startswith(("v_", "p_")) else raw_name
                hits = find_pattern_bytes(text_bytes, pat_str)
                if len(hits) == 1:
                    rva = text_va + hits[0]
                    found[rva] = (clean_name, rel)
    return found


def clean_rtti_name(mangled: str) -> str:
    # Basic demangling for MSVC RTTI .?AVFoo@Bar@@ -> Bar::Foo
    if mangled.startswith("?$"):
        # Template name: take template head before first @
        head = mangled[2:].split("@", 1)[0]
        return head
    parts = [p for p in mangled.split("@") if p and not p.startswith("?")]
    if not parts:
        return mangled
    return "::".join(reversed(parts))


def extract_rtti_vtables(raw: bytes, img_base: int, s_text, s_rdata, s_data) -> tuple[dict[int, str], dict[int, list[tuple[str, int]]]]:
    """Return (vtable_rva -> class_name, func_rva -> [(class_name, slot_idx), ...])."""
    data_bytes = raw[s_data.PointerToRawData : s_data.PointerToRawData + s_data.SizeOfRawData]
    rdata_bytes = raw[s_rdata.PointerToRawData : s_rdata.PointerToRawData + s_rdata.SizeOfRawData]
    rdata_va = s_rdata.VirtualAddress

    td_map: dict[int, str] = {}
    for m in re.finditer(rb"\.\?A[VU]([A-Za-z0-9_@$?]+)@@\x00", data_bytes):
        td_rva = s_data.VirtualAddress + m.start() - 16
        td_map[td_rva] = clean_rtti_name(m.group(1).decode("latin1"))

    col_by_rva: dict[int, str] = {}
    for off in range(0, len(rdata_bytes) - 24, 4):
        sig = struct.unpack_from("<I", rdata_bytes, off)[0]
        if sig != 1:
            continue
        col_rva = rdata_va + off
        p_td, _p_cd, p_self = struct.unpack_from("<III", rdata_bytes, off + 12)
        if p_self == col_rva and p_td in td_map:
            col_by_rva[col_rva] = td_map[p_td]

    text_lo = img_base + s_text.VirtualAddress
    text_hi = text_lo + s_text.Misc_VirtualSize
    vtable_classes: dict[int, str] = {}
    func_vtable_refs: dict[int, list[tuple[str, int]]] = defaultdict(list)

    for off in range(0, len(rdata_bytes) - 16, 8):
        ptr = struct.unpack_from("<Q", rdata_bytes, off)[0]
        col_rva = ptr - img_base
        if col_rva in col_by_rva:
            cls = col_by_rva[col_rva]
            vtable_rva = rdata_va + off + 8
            m_off = off + 8
            slot = 0
            while m_off + 8 <= len(rdata_bytes):
                fp = struct.unpack_from("<Q", rdata_bytes, m_off)[0]
                if text_lo <= fp < text_hi:
                    func_vtable_refs[fp - img_base].append((cls, slot))
                    slot += 1
                    m_off += 8
                else:
                    break
            if slot > 0:
                vtable_classes[vtable_rva] = cls

    return vtable_classes, func_vtable_refs


def extract_initterm_functions(raw: bytes, img_base: int, pe: pefile.PE, s_text, s_rdata) -> tuple[set[int], set[int]]:
    """Extract .CRT$XI* and .CRT$XC* startup initializers and atexit-registered destructors."""
    init_funcs: set[int] = set()
    atexit_dtors: set[int] = set()

    text_lo = img_base + s_text.VirtualAddress
    text_hi = text_lo + s_text.Misc_VirtualSize
    rdata_va = s_rdata.VirtualAddress
    rdata_bytes = raw[s_rdata.PointerToRawData : s_rdata.PointerToRawData + s_rdata.SizeOfRawData]

    # Locate _initterm tables from __scrt_common_main_seh (reached from EntryPoint)
    # In r5apex.exe Season 3: .CRT$XC* is 0x1297360..0x12a5628, .CRT$XI* is 0x12a5630..0x12a5678.
    # Also scan dynamically from EntryPoint -> jmp -> LEA rcx/rdx pairs feeding calls.
    entry_rva = pe.OPTIONAL_HEADER.AddressOfEntryPoint
    text_bytes = raw[s_text.PointerToRawData : s_text.PointerToRawData + s_text.SizeOfRawData]
    text_va = s_text.VirtualAddress

    def read_table(start_rva: int, end_rva: int):
        if not (rdata_va <= start_rva < end_rva <= rdata_va + len(rdata_bytes)):
            return
        if end_rva - start_rva > 0x40000:
            return
        off0 = start_rva - rdata_va
        off1 = end_rva - rdata_va
        for o in range(off0, off1, 8):
            ptr = struct.unpack_from("<Q", rdata_bytes, o)[0]
            if text_lo <= ptr < text_hi:
                init_funcs.add(ptr - img_base)

    # Walk entry stub to __scrt_common_main_seh
    e_off = entry_rva - text_va
    scrt_rva = None
    for i in range(e_off, min(e_off + 32, len(text_bytes) - 5)):
        if text_bytes[i] == 0xE9:
            disp = struct.unpack_from("<i", text_bytes, i + 1)[0]
            scrt_rva = text_va + i + 5 + disp
            break

    if scrt_rva is not None and text_va <= scrt_rva < text_va + len(text_bytes) - 256:
        soff = scrt_rva - text_va
        # Find LEA rdx, [rip+disp] followed closely by LEA rcx, [rip+disp] (MSVC _initterm pattern)
        chunk = text_bytes[soff : soff + 256]
        leas = []
        for idx in range(len(chunk) - 7):
            if chunk[idx] == 0x48 and chunk[idx + 1] == 0x8D and chunk[idx + 2] in (0x0D, 0x15):
                reg = "rcx" if chunk[idx + 2] == 0x0D else "rdx"
                disp = struct.unpack_from("<i", chunk, idx + 3)[0]
                target = scrt_rva + idx + 7 + disp
                leas.append((idx, reg, target))
        for k in range(len(leas) - 1):
            idx1, r1, t1 = leas[k]
            idx2, r2, t2 = leas[k + 1]
            if idx2 - idx1 <= 16 and {r1, r2} == {"rcx", "rdx"}:
                start_rva = t1 if r1 == "rcx" else t2
                end_rva = t2 if r2 == "rdx" else t1
                if start_rva < end_rva:
                    read_table(start_rva, end_rva)

    # Detect atexit targets passed as `lea rcx, [rip+disp]; ... jmp/call atexit` inside init_funcs
    # First find atexit target (most common tail-jmp/call target of init_funcs)
    tail_targets = Counter()
    for fn_rva in init_funcs:
        foff = fn_rva - text_va
        # scan up to 128 bytes for E9 / E8
        for i in range(foff, min(foff + 128, len(text_bytes) - 5)):
            op = text_bytes[i]
            if op in (0xE8, 0xE9):
                disp = struct.unpack_from("<i", text_bytes, i + 1)[0]
                tgt = text_va + i + 5 + disp
                if 0x1170000 <= tgt < 0x11c0000:
                    tail_targets[tgt] += 1
    atexit_rvas = {tgt for tgt, cnt in tail_targets.most_common(4) if cnt >= 20}

    for fn_rva in init_funcs:
        foff = fn_rva - text_va
        window = text_bytes[foff : min(foff + 256, len(text_bytes))]
        for idx in range(len(window) - 7):
            if window[idx] == 0x48 and window[idx + 1] == 0x8D and window[idx + 2] == 0x0D:  # lea rcx, [rip+disp]
                disp = struct.unpack_from("<i", window, idx + 3)[0]
                cand = fn_rva + idx + 7 + disp
                if text_va <= cand < text_va + len(text_bytes):
                    # Check if an atexit call/jmp appears shortly after
                    for j in range(idx + 7, min(idx + 24, len(window) - 5)):
                        if window[j] in (0xE8, 0xE9):
                            d2 = struct.unpack_from("<i", window, j + 1)[0]
                            t2 = fn_rva + j + 5 + d2
                            if t2 in atexit_rvas:
                                atexit_dtors.add(cand)
                                break

    return init_funcs, atexit_dtors


def extract_iat_thunks(raw: bytes, img_base: int, pe: pefile.PE, s_text) -> dict[int, str]:
    """Identify FF 25 [rip+disp32] jump thunks to IAT entries."""
    iat_map: dict[int, str] = {}
    if hasattr(pe, "DIRECTORY_ENTRY_IMPORT"):
        for entry in pe.DIRECTORY_ENTRY_IMPORT:
            dll = entry.dll.decode("latin1", errors="ignore")
            for imp in entry.imports:
                if imp.address:
                    sym = imp.name.decode("latin1", errors="ignore") if imp.name else f"ordinal_{imp.ordinal}"
                    iat_map[imp.address - img_base] = f"{dll}!{sym}"

    text_va = s_text.VirtualAddress
    text_bytes = raw[s_text.PointerToRawData : s_text.PointerToRawData + s_text.SizeOfRawData]
    thunks: dict[int, str] = {}
    pos = 0
    while True:
        idx = text_bytes.find(b"\xff\x25", pos)
        if idx == -1 or idx + 6 > len(text_bytes):
            break
        disp = struct.unpack_from("<i", text_bytes, idx + 2)[0]
        target_rva = text_va + idx + 6 + disp
        if target_rva in iat_map:
            thunks[text_va + idx] = f"__imp_{iat_map[target_rva]}"
        pos = idx + 2
    return thunks


def is_empty_or_trivial_stub(code: bytes) -> bool:
    """Detect empty functions (ret, xor eax,eax; ret, mov al,1; ret, jmp ...)."""
    # Strip trailing int3 / nop
    c = code.rstrip(b"\xcc\x90")
    if len(c) == 0:
        return True
    if c in (
        b"\xc3",                    # ret
        b"\x32\xc0\xc3",            # xor al, al; ret
        b"\x33\xc0\xc3",            # xor eax, eax; ret
        b"\xb0\x01\xc3",            # mov al, 1; ret
        b"\xb8\x01\x00\x00\x00\xc3",# mov eax, 1; ret
        b"\x48\x8b\xc1\xc3",        # mov rax, rcx; ret
        b"\xf3\xc3",                # rep ret
    ):
        return True
    # Pure jump thunk (e.g., FF 25 xx xx xx xx or E9 xx xx xx xx)
    if len(c) == 6 and c[:2] == b"\xff\x25":
        return True
    return False


def confirmed_import_jumps(pe, image_base, path, thunks):
    """Identify FF 25 matches inside seven-byte, REX-prefixed tail jumps."""
    import capstone

    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    interiors = {}
    for line in path.read_text(encoding="ascii").splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        leaf, site, name = line.split()
        start = int(leaf, 16) - image_base
        jump = int(site, 16) - image_base
        interior = jump + 1
        if start > jump or interior in interiors or thunks.get(interior) != "__imp_" + name:
            raise ValueError(f"Invalid import jump evidence {line}")
        code = pe.get_data(start, jump + 7 - start)
        decoded = list(decoder.disasm_lite(code, start))
        if (code[-7:-4] != b"\x48\xff\x25" or not decoded
                or decoded[-1][:3] != (jump, 7, "jmp")):
            raise ValueError(f"Expected complete import jump at {site}")
        interiors[interior] = start
    return interiors


def confirmed_operand_sites(pe, image_base, path):
    """Exclude embedded E8 bytes whose apparent targets lie inside a known leaf."""
    import capstone

    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    sites = set()
    for line in path.read_text(encoding="ascii").splitlines():
        if not line or line.startswith("#"):
            continue
        fields = line.split()
        source, site, start, interior, end = (int(v, 16) for v in fields[:5])
        if fields[5:] not in ([], ["fallthrough"], ["condition"], ["loop"], ["float_update"],
                              ["command"], ["slot_scan"], ["either"], ["context_action"]):
            raise ValueError(f"Invalid operand evidence {line}")
        raw = pe.get_data(site - image_base, 5)
        if raw != b"\xe8" + struct.pack("<i", interior - site - 5):
            raise ValueError(f"Stale operand evidence at {site:#x}")
        for first, pos, stop in ((source, site, site + 15), (start, interior, end)):
            data = pe.get_data(first - image_base, stop - first)
            ins = list(decoder.disasm_lite(data, first))
            if pos == interior and fields[5:] == ["context_action"]:
                # The success path uses the receiver saved in R8 before the
                # conditional branch. The warning path ends in a tail call.
                if (len(ins) == 19 and ins[0][2:] == ("movsxd", "rax, dword ptr [rcx + 0x17fc]")
                        and ins[1][2:] == ("mov", "r8, rcx")
                        and ins[2][2:] == ("cmp", "eax, 0xa")
                        and ins[3][2:] == ("je", hex(pos))
                        and ins[8][2] == "jmp" and ins[8][3].startswith("0x")
                        and ins[8][0] + ins[8][1] == pos
                        and ins[9] == (pos, 4, "movzx", "eax, word ptr [rcx + 0x58]")
                        and ins[10][2:] == ("cmp", "ax, -1")
                        and ins[11][2:] == ("je", hex(ins[17][0]))
                        and ins[16][2:] == ("lock or", "word ptr [rcx + rdx*2 + 0x40], r9w")
                        and ins[17][2:] == ("mov", "dword ptr [r8 + 0x17fc], 0")
                        and ins[18][2] == "ret"):
                    continue
                raise ValueError(f"Expected context action branch at {pos:#x}")
            if pos == interior and fields[5:] == ["either"]:
                # Two adjacent field tests share the same true return.
                if (source == start and site == start + 2 and pos == start + 9
                        and [i[2:] for i in ins] == [
                            ("cmp", "dword ptr [rcx + 0x2e8], 0"), ("jne", hex(end - 3)),
                            ("cmp", "dword ptr [rcx + 0x308], 0"), ("jne", hex(end - 3)),
                            ("xor", "al, al"), ("ret", ""), ("mov", "al, 1"), ("ret", "")]):
                    continue
                raise ValueError(f"Expected paired field tests at {pos:#x}")
            if pos == interior and fields[5:] == ["slot_scan"]:
                # The displacement in CMP looks like a call to the next instruction.
                # LEA preserves the flags consumed by CMOVNE in the unrolled scan.
                offsets = {ip for ip, _, _, _ in ins if ip < site}
                if (source == start and site + 5 == pos
                        and (site - 3, 8, "cmp", "qword ptr [r8 + 0xe8], 0") in ins
                        and (pos, 3, "lea", "ecx, [rax + 0x1f]") in ins
                        and (pos + 3, 3, "cmovne", "ecx, edx") in ins
                        and any(ip > pos + 3 and op == "jl" and int(dest, 16) in offsets
                                for ip, _, op, dest in ins)
                        and ins[-1][2] == "ret"):
                    continue
                raise ValueError(f"Expected slot comparison and selection at {pos:#x}")
            if pos == interior and fields[5:] == ["command"]:
                # The key-up handler selects a command name in RDX before
                # reading the key code. Both paths join at the same load.
                if (len(ins) > 5 and ins[0][2:] == ("cmp", "dword ptr [rcx + 4], 0")
                        and ins[1][2] == "lea" and ins[1][3].startswith("rdx, [rip ")
                        and ins[2][2:] == ("jle", hex(pos))
                        and ins[3][2:] == ("mov", "rdx, qword ptr [rcx + 0x410]")
                        and ins[4] == (pos, 2, "mov", "eax, dword ptr [rcx]")
                        and ins[5][2:] == ("cmp", "eax, -1")):
                    continue
                raise ValueError(f"Expected command argument selection at {pos:#x}")
            if pos == interior and fields[5:] == ["float_update"]:
                # The comparison consumes the float loaded at entry. The update
                # writes the same field through the saved object pointer.
                if (len(ins) >= 8 and ins[2][:3] == (pos, 3, "ucomiss")
                        and ins[2][3] == "xmm0, xmm1"
                        and ins[0][2:] == ("movss", "xmm0, dword ptr [rcx + 0xff4]")
                        and ins[1][2:] == ("mov", "r8, rcx")
                        and ins[3][2] == "jp" and ins[4][2:] == ("je", hex(ins[-2][0]))
                        and ins[-3][2:] == ("movss", "dword ptr [r8 + 0xff4], xmm1")
                        and ins[-2][2:] == ("mov", "rcx, r8") and ins[-1][2] == "jmp"):
                    continue
                raise ValueError(f"Expected dependent float comparison at {pos:#x}")
            if pos == interior and fields[5:] == ["loop"]:
                # The apparent entry is a branch destination within a single loop.
                offsets = {ip for ip, _, _, _ in ins}
                branches = [(ip, int(dest, 16)) for ip, _, op, dest in ins
                            if op.startswith("j") and op != "jmp" and dest.startswith("0x")]
                if (pos in offsets and any(ip < pos and target == pos for ip, target in branches)
                        and any(ip > pos and target in offsets and start <= target < pos
                                for ip, target in branches)
                        and not any(op == "int3" for _, _, op, _ in ins)):
                    continue
                raise ValueError(f"Expected internal loop at {pos:#x}")
            if pos == interior and fields[5:] == ["condition"]:
                # A displacement inside CMP can resemble a call to the branch using its flags.
                if any(ip + size == pos and mnemonic == "cmp" and ip2 == pos
                       and op2 in ("je", "jne") and pos < int(dest, 16) < end
                       for (ip, size, mnemonic, _), (ip2, _, op2, dest) in zip(ins, ins[1:])):
                    continue
                raise ValueError(f"Expected dependent conditional jump at {pos:#x}")
            if pos == interior and fields[5:]:
                # A conditional branch skips the apparent entry and lands on the return.
                if any(ip + size == pos and mnemonic in ("je", "jne") and operand == hex(end - 1)
                       for ip, size, mnemonic, operand in ins) and ins[-1][2] == "ret":
                    continue
                raise ValueError(f"Expected conditional fallthrough at {pos:#x}")
            if not any(ip < pos < ip + size for ip, size, _, _ in ins):
                raise ValueError(f"Expected instruction interior at {pos:#x}")
        if ins[-1][0] + ins[-1][1] != end or ins[-1][2] not in ("ret", "jmp"):
            raise ValueError(f"Incomplete leaf at {start:#x}")
        sites.add(site - image_base)
    return sites


def confirmed_leaf_entries(pe, image_base, path):
    """Validate observed references before using them to divide leaf ranges."""
    starts = set()
    with path.open(encoding="ascii") as stream:
        for line in stream:
            if line.startswith("#") or not line.strip():
                continue
            address, source, kind = line.split()
            target, site = int(address, 16), int(source, 16)
            rva = site - image_base
            kind, _, boundary = kind.partition("_after_")
            if kind == "pointer":
                valid = pe.get_data(rva, 8) == struct.pack("<Q", target)
            elif kind == "jump":
                valid = pe.get_data(rva, 5) == b"\xe9" + struct.pack("<i", target - site - 5)
            elif kind == "lea":
                code = pe.get_data(rva, 7)
                valid = (len(code) == 7 and 0x48 <= code[0] <= 0x4f and code[1] == 0x8d
                         and code[2] & 0xc7 == 5 and site + 7 + struct.unpack_from("<i", code, 3)[0] == target)
            else:
                raise ValueError(f"Unknown leaf reference kind {kind}")
            if boundary == "vcall":
                code = pe.get_data(target - image_base - 7, 7)
                preceded = len(code) == 7 and code[:3] == b"\x48\xff\xa0"
            elif boundary == "vcall8":
                code = pe.get_data(target - image_base - 7, 7)
                preceded = (len(code) == 7 and code[:6] == b"\x48\x8b\x01\x48\xff\x60"
                            and code[6] < 128 and code[6] % 8 == 0)
            elif boundary == "jmp":
                code = pe.get_data(target - image_base - 5, 5)
                preceded = len(code) == 5 and code[0] == 0xe9
            elif boundary == "thunk":
                code = pe.get_data(target - image_base, 9)
                preceded = (pe.get_data(target - image_base - 3, 3) == b"\xcc" * 3
                            and code[:5] == b"\x48\x8b\x01\xff\xa0")
            elif boundary == "pmf":
                # A short virtual dispatch ends with jmp [rax+disp8].
                prefix = pe.get_data(target - image_base - 8, 8)
                code = pe.get_data(target - image_base, 9)
                short = (prefix[:5] == b"\x48\x8b\x01\xff\x60"
                         and prefix[6:] == b"\xcc\xcc")
                preceded = ((short or prefix[-3:] in (b"\xc3\xcc\xcc", b"\xcc" * 3))
                            and len(code) == 9 and code[:4] == b"\x48\x8b\x01\xff"
                            and code[4] in (0x60, 0xa0) and code[5] % 8 == 0)
            else:
                previous = {"ret": b"\xc3", "": b"\xcc"}[boundary]
                preceded = pe.get_data(target - image_base - 1, 1) == previous
            alignment = 4 if boundary in ("thunk", "pmf") else 16
            if not valid or target % alignment or not preceded:
                raise ValueError(f"Invalid leaf evidence {line.strip()}")
            starts.add(target - image_base)
    return starts


def join_epilogue_returns(primary, leaves, known_starts, text, text_rva):
    """Keep a fall-through RET after stack restoration in the comparison span."""
    import capstone

    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    joined = []
    for start, record in primary.items():
        end = record["end"]
        if end in known_starts or record["chunks"] != [(start, end)]:
            continue
        leaf = leaves.get(end)
        if not leaf or leaf["size"] != 1 or text[end - text_rva] != 0xC3:
            continue
        # An unwind range can end just before the final return. Require a
        # contiguous decode ending in a stack adjustment, nonvolatile pop and RET.
        code = text[start - text_rva:end - text_rva + 1]
        ops = list(decoder.disasm_lite(code, start))
        if len(ops) < 3 or ops[-1] != (end, 1, "ret", ""):
            continue
        if ops[-3][2] != "add" or not ops[-3][3].startswith("rsp, "):
            continue
        if ops[-2][2] != "pop" or ops[-2][3] not in {"rbx", "rbp", "rsi", "rdi", "r12", "r13", "r14", "r15"}:
            continue
        record.update(end=end + 1, size=end + 1 - start, chunks=[(start, end + 1)])
        del leaves[end]
        joined.append(start)
    return joined


def main():
    parser = argparse.ArgumentParser(description="Build the function catalog")
    parser.add_argument("--output", type=Path, help="Write a separate catalog for comparison")
    args = parser.parse_args()
    t0 = time.time()
    cfg = load_config()
    subsys_cfg = load_subsystems(cfg)
    exe_path = (ROOT / cfg["binary_path"]).resolve()
    sdk_src = (ROOT / cfg["skyhook_sdk_src"]).resolve()

    print(f"[extract] Loading {exe_path} ...")
    pe = pefile.PE(str(exe_path), fast_load=True)
    pe.parse_data_directories(directories=[
        pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXPORT"],
        pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"],
        pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_EXCEPTION"],
    ])
    raw = exe_path.read_bytes()
    img_base = pe.OPTIONAL_HEADER.ImageBase

    sec_map = {s.Name.rstrip(b"\x00").decode("latin1"): s for s in pe.sections}
    s_text = sec_map[".text"]
    s_rdata = sec_map[".rdata"]
    s_data = sec_map[".data"]
    s_pdata = sec_map[".pdata"]

    text_va = s_text.VirtualAddress
    text_end = text_va + s_text.SizeOfRawData
    text_bytes = raw[s_text.PointerToRawData : s_text.PointerToRawData + s_text.SizeOfRawData]

    def rva_to_off(rva: int) -> int | None:
        for s in pe.sections:
            if s.VirtualAddress <= rva < s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData):
                off = s.PointerToRawData + (rva - s.VirtualAddress)
                if off < len(raw):
                    return off
        return None

    # 1. Parse .pdata and resolve chained UNWIND_INFO entries to their root parent
    exc_sz = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3].Size
    pdata_raw = raw[s_pdata.PointerToRawData : s_pdata.PointerToRawData + exc_sz]

    pdata_entries: list[tuple[int, int, int]] = []
    entry_by_begin: dict[int, tuple[int, int, int]] = {}
    for i in range(0, len(pdata_raw), 12):
        b, e, u = struct.unpack_from("<III", pdata_raw, i)
        if b == 0 and e == 0 or e <= b:
            continue
        pdata_entries.append((b, e, u))
        entry_by_begin[b] = (b, e, u)

    def get_chained_parent(u_rva: int) -> int | None:
        uoff = rva_to_off(u_rva)
        if uoff is None or uoff + 4 > len(raw):
            return None
        vf = raw[uoff]
        flags = vf >> 3
        if not (flags & 4):  # UNW_FLAG_CHAININFO
            return None
        count_codes = raw[uoff + 2]
        aligned_codes = count_codes + (count_codes & 1)
        chain_off = uoff + 4 + aligned_codes * 2
        if chain_off + 12 > len(raw):
            return None
        pb, _pe, _pu = struct.unpack_from("<III", raw, chain_off)
        return pb

    # Group chained ranges into root primary functions
    # primary_funcs[root_begin] = {"rva": root_begin, "end": max_end, "size": sum_of_ranges, "chunks": [(b, e), ...]}
    primary_funcs: dict[int, dict] = {}
    chained_count = 0
    orphan_chained = 0
    eh_handler_rvas: set[int] = set()

    # First pass: register all non-chained entries
    for b, e, u in pdata_entries:
        parent = get_chained_parent(u)
        if parent is None:
            primary_funcs[b] = {
                "rva": b,
                "end": e,
                "size": e - b,
                "chunks": [(b, e)],
                "source": "pdata",
            }
            # Also collect EH handler RVAs if UNW_FLAG_EHANDLER or UNW_FLAG_UHANDLER
            uoff = rva_to_off(u)
            if uoff is not None and uoff + 4 <= len(raw):
                flags = raw[uoff] >> 3
                if (flags & 3) and not (flags & 4):
                    count_codes = raw[uoff + 2]
                    aligned_codes = count_codes + (count_codes & 1)
                    h_off = uoff + 4 + aligned_codes * 2
                    if h_off + 4 <= len(raw):
                        eh_handler_rvas.add(struct.unpack_from("<I", raw, h_off)[0])

    # Second pass: attach chained entries to root parent (following chain links up to 16 hops)
    for b, e, u in pdata_entries:
        parent = get_chained_parent(u)
        if parent is None:
            continue
        chained_count += 1
        cur = parent
        seen = {b}
        for _ in range(16):
            if cur in primary_funcs:
                pf = primary_funcs[cur]
                pf["size"] += (e - b)
                pf["end"] = max(pf["end"], e)
                pf["chunks"].append((b, e))
                break
            if cur in entry_by_begin and cur not in seen:
                seen.add(cur)
                nxt = get_chained_parent(entry_by_begin[cur][2])
                if nxt is None:
                    break
                cur = nxt
            else:
                orphan_chained += 1
                primary_funcs[b] = {
                    "rva": b,
                    "end": e,
                    "size": e - b,
                    "chunks": [(b, e)],
                    "source": "pdata_orphan",
                }
                break

    print(f"[extract] .pdata: {len(primary_funcs)} primary functions (merged {chained_count} chained entries, {orphan_chained} orphans)")

    # 2. Gather exports, IAT thunks, RTTI vtables, _initterm, skyhook-sdk names
    exports: dict[int, str] = {}
    if hasattr(pe, "DIRECTORY_ENTRY_EXPORT"):
        for exp in pe.DIRECTORY_ENTRY_EXPORT.symbols:
            if exp.address:
                name = exp.name.decode("latin1") if exp.name else f"export_{exp.ordinal}"
                exports[exp.address] = name

    iat_thunks = extract_iat_thunks(raw, img_base, pe, s_text)
    vtable_classes, func_vtable_refs = extract_rtti_vtables(raw, img_base, s_text, s_rdata, s_data)
    init_funcs, atexit_dtors = extract_initterm_functions(raw, img_base, pe, s_text, s_rdata)
    sdk_names = extract_skyhook_patterns(sdk_src, text_bytes, text_va)

    print(
        f"[extract] Symbols: {len(exports)} exports, {len(iat_thunks)} IAT thunks, "
        f"{len(vtable_classes)} vtables ({len(func_vtable_refs)} unique vfuncs), "
        f"{len(init_funcs)} initterm ctors, {len(atexit_dtors)} atexit dtors, "
        f"{len(sdk_names)} skyhook-sdk signatures"
    )

    # 3. Discover leaf functions in gaps between .pdata ranges
    # Build sorted list of all covered [b, e) intervals from .pdata
    intervals = sorted((b, e) for b, e, _ in pdata_entries)
    merged_intervals: list[tuple[int, int]] = []
    for b, e in intervals:
        if merged_intervals and b <= merged_intervals[-1][1]:
            merged_intervals[-1] = (merged_intervals[-1][0], max(merged_intervals[-1][1], e))
        else:
            merged_intervals.append((b, e))

    # Collect known entry points outside .pdata (direct CALL targets, vtable targets, initterm, exports, iat thunks, sdk_names)
    # Fast scan for E8 rel32 direct CALL targets in .text
    call_targets: set[int] = set()
    operands = confirmed_operand_sites(pe, img_base, ROOT / "config/operand_sites.tsv")
    pos = 0
    while True:
        idx = text_bytes.find(b"\xe8", pos)
        if idx == -1 or idx + 5 > len(text_bytes):
            break
        disp = struct.unpack_from("<i", text_bytes, idx + 1)[0]
        tgt = text_va + idx + 5 + disp
        if text_va <= tgt < text_end and text_va + idx not in operands:
            call_targets.add(tgt)
        pos = idx + 1

    # Confirmed leaf entries with no ordinary direct CALL or named vtable slot.
    extra_entries = confirmed_leaf_entries(pe, img_base, ROOT / "config/leaf_entries.tsv")
    interiors = confirmed_import_jumps(pe, img_base, ROOT / "config/import_jumps.tsv", iat_thunks)
    for interior in interiors:
        del iat_thunks[interior]

    known_starts = (
        set(exports.keys())
        | set(iat_thunks.keys())
        | set(func_vtable_refs.keys())
        | init_funcs
        | atexit_dtors
        | set(sdk_names.keys())
        | call_targets
        | extra_entries
    )

    if known_starts.intersection(interiors):
        raise ValueError("Unexpected independent entry at an import jump interior")
    starts = sorted(known_starts)
    leaf_funcs: dict[int, dict] = {}
    gap_ranges: list[tuple[int, int]] = []
    cur_pos = text_va
    for b, e in merged_intervals:
        if b > cur_pos:
            gap_ranges.append((cur_pos, b))
        cur_pos = max(cur_pos, e)
    if cur_pos < text_end:
        gap_ranges.append((cur_pos, text_end))

    for g_start, g_end in gap_ranges:
        # Advance past leading padding (0xCC / 0x90)
        off0 = g_start - text_va
        off1 = g_end - text_va
        # Find candidate starts inside [g_start, g_end)
        cands = starts[bisect_left(starts, g_start):bisect_left(starts, g_end)]
        # Also include the first non-padding aligned address in the gap if not already covered
        p = off0
        while p < off1 and text_bytes[p] in (0xCC, 0x90, 0x00):
            p += 1
        if p < off1:
            first_rva = text_va + p
            if not cands or cands[0] > first_rva:
                cands.insert(0, first_rva)

        for idx_c, c_rva in enumerate(cands):
            c_off = c_rva - text_va
            if text_bytes[c_off] in (0xCC, 0x90):
                continue
            nxt_rva = cands[idx_c + 1] if idx_c + 1 < len(cands) else g_end
            # Trim trailing 0xCC / 0x90 padding
            end_off = nxt_rva - text_va
            while end_off > c_off and text_bytes[end_off - 1] in (0xCC, 0x90):
                end_off -= 1
            sz = end_off - c_off
            if sz <= 0:
                continue
            leaf_funcs[c_rva] = {
                "rva": c_rva,
                "end": c_rva + sz,
                "size": sz,
                "chunks": [(c_rva, c_rva + sz)],
                "source": "leaf",
            }

    for interior, start in interiors.items():
        if start not in leaf_funcs or leaf_funcs[start]["end"] < interior + 6:
            raise ValueError(f"Import jump outside expected leaf {img_base + start:#x}")

    joined = join_epilogue_returns(primary_funcs, leaf_funcs, known_starts, text_bytes, text_va)
    print(f"[extract] Included {len(joined)} trailing returns in their parent functions")
    print(f"[extract] Recovered {len(leaf_funcs)} leaf/thunk functions from .pdata gaps")

    # Combine primary + leaf functions
    all_funcs_raw: list[dict] = sorted(
        list(primary_funcs.values()) + list(leaf_funcs.values()),
        key=lambda f: f["rva"],
    )

    # 4. Build subsystem range matcher
    subsys_list = subsys_cfg["subsystems"]
    subsys_by_id = {s["id"]: s for s in subsys_list}
    parsed_ranges: list[tuple[int, int, str]] = []
    sdk_dir_to_subsys: dict[str, str] = {}
    for s in subsys_list:
        for lo_s, hi_s in s.get("rva_ranges", []):
            parsed_ranges.append((parse_hex(lo_s), parse_hex(hi_s), s["id"]))
        for d in s.get("sdk_dirs", []):
            sdk_dir_to_subsys[d.lower()] = s["id"]

    def classify_by_rva(rva: int) -> str:
        for lo, hi, sid in parsed_ranges:
            if lo <= rva < hi:
                return sid
        return "engine_core"

    def classify_by_sdk_path(rel_path: str) -> str | None:
        lp = rel_path.lower()
        # longest prefix match
        best = None
        best_len = -1
        for d, sid in sdk_dir_to_subsys.items():
            if lp.startswith(d + "/") or lp == d:
                if len(d) > best_len:
                    best = sid
                    best_len = len(d)
        return best

    # 5. Load user overrides if present (preserves matched/cleaned statuses & custom names)
    overrides_path = ROOT / cfg["paths"]["overrides_db"]
    overrides: dict[str, dict] = {}
    if overrides_path.exists():
        with open(overrides_path, "r", encoding="utf-8") as f:
            overrides = json.load(f)

    # 6. Assemble final function records
    records = []
    status_counts = Counter()
    subsys_counts = Counter()
    named_count = 0

    for fn in all_funcs_raw:
        rva = fn["rva"]
        size = fn["size"]
        va = img_base + rva
        rva_hex = f"0x{rva:x}"
        va_hex = f"0x{va:x}"

        # Determine name + source
        name = None
        name_source = None
        sdk_file = None

        if rva in exports:
            name = exports[rva]
            name_source = "export"
        elif rva in sdk_names:
            name, sdk_file = sdk_names[rva]
            name_source = "skyhook_sdk"
        elif rva in iat_thunks:
            name = iat_thunks[rva]
            name_source = "iat_thunk"
        elif rva in func_vtable_refs:
            refs = func_vtable_refs[rva]
            # Prefer a non-trivial class name if multiple vtables share a stub
            if len(refs) <= 3:
                cls, slot = refs[0]
                name = f"{cls}::vfunc_{slot}"
                name_source = "rtti_vtable"
            else:
                name = f"shared_vfunc_{rva:x}"
                name_source = "rtti_shared"
        elif rva in init_funcs:
            name = f"dynamic_initializer_{rva:x}"
            name_source = "initterm"
        elif rva in atexit_dtors:
            name = f"dynamic_atexit_destructor_{rva:x}"
            name_source = "atexit"

        if name is None:
            name = f"sub_{va:x}"
            name_source = "auto"
        else:
            named_count += 1

        # Determine subsystem
        subsys = classify_by_rva(rva)
        if sdk_file:
            sdk_sub = classify_by_sdk_path(sdk_file)
            if sdk_sub:
                subsys = sdk_sub
        if rva in init_funcs or rva in atexit_dtors:
            subsys = "startup_and_filler"
        elif rva in iat_thunks:
            subsys = "crt_and_runtime"
        elif name_source == "rtti_vtable" and name.startswith("Origin::"):
            subsys = "origin_sdk"

        # Determine default status: unmatched | matched | cleaned | library | sdk
        code_slice = text_bytes[rva - text_va : rva - text_va + min(size, 64)]
        sub_meta = subsys_by_id.get(subsys, {})
        default_status = sub_meta.get("default_status", "unmatched")

        if rva in iat_thunks or rva in eh_handler_rvas:
            status = "sdk"
        elif rva in init_funcs or rva in atexit_dtors:
            status = "library"
        elif default_status in ("sdk", "library"):
            status = default_status
        elif fn["source"] == "leaf" and size <= 16 and is_empty_or_trivial_stub(code_slice):
            status = "library"
        else:
            status = "unmatched"

        # Apply user override if present (keyed by VA or RVA hex)
        ov = overrides.get(va_hex) or overrides.get(rva_hex)
        src_file = None
        match_pct = 0.0
        if ov:
            if "name" in ov:
                name = ov["name"]
                name_source = "override"
            if "subsystem" in ov:
                subsys = ov["subsystem"]
            if "status" in ov:
                status = ov["status"]
            if "source_file" in ov:
                src_file = ov["source_file"]
            if "match_pct" in ov:
                match_pct = float(ov["match_pct"])

        status_counts[status] += 1
        subsys_counts[subsys] += 1

        rec = {
            "rva": rva,
            "va": va_hex,
            "size": size,
            "name": name,
            "name_source": name_source,
            "subsystem": subsys,
            "status": status,
            "kind": fn["source"],
        }
        if len(fn["chunks"]) > 1:
            rec["chunks"] = len(fn["chunks"])
        if src_file:
            rec["source_file"] = src_file
        if match_pct:
            rec["match_pct"] = match_pct
        records.append(rec)

    out_path = args.output or ROOT / cfg["paths"]["functions_db"]
    out_path.parent.mkdir(parents=True, exist_ok=True)
    payload = {
        "meta": {
            "binary": cfg["binary_name"],
            "image_base": f"0x{img_base:x}",
            "text_rva": f"0x{text_va:x}",
            "text_size": s_text.SizeOfRawData,
            "generated_at": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
            "total_functions": len(records),
            "named_functions": named_count,
            "status_counts": dict(status_counts),
        },
        "functions": records,
    }
    with open(out_path, "w", encoding="utf-8") as f:
        json.dump(payload, f, separators=(",", ":"))

    elapsed = time.time() - t0
    print(f"[extract] Wrote {len(records)} functions ({named_count} named) to {out_path} in {elapsed:.2f}s")
    print("[extract] Status breakdown:", dict(status_counts))
    print("[extract] Top subsystems:")
    for sid, cnt in subsys_counts.most_common():
        b_sz = sum(r["size"] for r in records if r["subsystem"] == sid)
        print(f"  {sid:22s}: {cnt:6d} funcs  ({b_sz / 1024:8.1f} KB)")


if __name__ == "__main__":
    main()
