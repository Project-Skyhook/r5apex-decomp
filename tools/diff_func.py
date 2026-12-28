#!/usr/bin/env python3
"""
Inspect and disassemble any function in r5apex.exe by VA, RVA, or name.
Optionally compares against a compiled COFF .obj symbol.

Usage:
    python tools/diff_func.py 0x140462930
    python tools/diff_func.py Host_Init
    python tools/diff_func.py 0x140462930 --obj build/obj/tier0/foo.obj --symbol Foo
"""

from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_64


ROOT = Path(__file__).resolve().parent.parent


def load_context():
    cfg = json.loads((ROOT / "decomp.json").read_text(encoding="utf-8"))
    exe_path = (ROOT / cfg["binary_path"]).resolve()
    pe = pefile.PE(str(exe_path), fast_load=True)
    img_base = pe.OPTIONAL_HEADER.ImageBase
    raw = exe_path.read_bytes()
    secs = {s.Name.rstrip(b"\x00").decode("latin1"): s for s in pe.sections}
    db = json.loads((ROOT / cfg["paths"]["functions_db"]).read_text(encoding="utf-8"))
    return cfg, pe, img_base, raw, secs, db


def read_cstr(raw: bytes, secs: dict, rva: int) -> str | None:
    for sname in (".rdata", ".data"):
        s = secs.get(sname)
        if s and s.VirtualAddress <= rva < s.VirtualAddress + s.SizeOfRawData:
            off = s.PointerToRawData + (rva - s.VirtualAddress)
            end = raw.find(b"\x00", off, off + 120)
            if end != -1 and end - off >= 2:
                b = raw[off:end]
                if all(32 <= c < 127 for c in b):
                    return b.decode("ascii")
    return None


def disassemble_function(raw: bytes, img_base: int, secs: dict, rva: int, size: int, max_insns: int = 250) -> dict:
    s_text = secs[".text"]
    off = s_text.PointerToRawData + (rva - s_text.VirtualAddress)
    code = raw[off : off + size]
    md = Cs(CS_ARCH_X86, CS_MODE_64)
    insns = []
    strings = []
    seen_str = set()
    for idx, ins in enumerate(md.disasm(code, img_base + rva)):
        if idx >= max_insns:
            break
        comment = ""
        # Resolve simple [rip + disp] string refs
        if "rip" in ins.op_str:
            m_pos = ins.op_str.find("[rip + 0x")
            m_neg = ins.op_str.find("[rip - 0x")
            target_rva = None
            if m_pos != -1:
                disp = int(ins.op_str[m_pos + 7 : ins.op_str.find("]", m_pos)], 16)
                target_rva = (ins.address + ins.size + disp) - img_base
            elif m_neg != -1:
                disp = int(ins.op_str[m_neg + 7 : ins.op_str.find("]", m_neg)], 16)
                target_rva = (ins.address + ins.size - disp) - img_base
            if target_rva is not None:
                s = read_cstr(raw, secs, target_rva)
                if s:
                    comment = f'"{s}"'
                    if s not in seen_str:
                        seen_str.add(s)
                        strings.append(s)
        insns.append({
            "addr": f"0x{ins.address:x}",
            "off": f"+0x{ins.address - (img_base + rva):x}",
            "bytes": ins.bytes.hex(" "),
            "mnemonic": ins.mnemonic,
            "op_str": ins.op_str,
            "comment": comment,
        })
    return {
        "rva": f"0x{rva:x}",
        "va": f"0x{img_base + rva:x}",
        "size": size,
        "raw_hex": code[:256].hex(" "),
        "truncated_hex": len(code) > 256,
        "instructions": insns,
        "truncated_insns": len(insns) >= max_insns,
        "strings": strings,
    }


def main():
    parser = argparse.ArgumentParser(description="Inspect and disassemble a function from r5apex.exe")
    parser.add_argument("target", help="VA (0x140...), RVA (0x...), or function name substring")
    parser.add_argument("--limit", type=int, default=200, help="Max instructions to print")
    args = parser.parse_args()

    _cfg, _pe, img_base, raw, secs, db = load_context()
    q = args.target.strip()
    fn = None
    try:
        val = int(q, 16)
        rva = val - img_base if val >= img_base else val
        for f in db["functions"]:
            if f["rva"] == rva:
                fn = f
                break
        if fn is None:
            # Find containing function
            for f in db["functions"]:
                if f["rva"] <= rva < f["rva"] + f["size"]:
                    fn = f
                    break
    except ValueError:
        ql = q.lower()
        exact = [f for f in db["functions"] if f["name"].lower() == ql]
        if exact:
            fn = exact[0]
        else:
            partial = [f for f in db["functions"] if ql in f["name"].lower()]
            if partial:
                fn = partial[0]
                if len(partial) > 1:
                    print(f"[diff_func] Matched {len(partial)} functions; showing first: {fn['name']}")

    if fn is None:
        print(f"[diff_func] Function not found for '{q}'")
        sys.exit(1)

    print(f"=== {fn['name']} ({fn['va']} / RVA 0x{fn['rva']:x}) ===")
    print(f"Size: {fn['size']} bytes | Subsystem: {fn['subsystem']} | Status: {fn['status']} | Kind: {fn['kind']}")
    res = disassemble_function(raw, img_base, secs, fn["rva"], fn["size"], max_insns=args.limit)
    if res["strings"]:
        print("Strings:", res["strings"][:10])
    print()
    for ins in res["instructions"]:
        cmt = f"  ; {ins['comment']}" if ins["comment"] else ""
        print(f"  {ins['addr']} ({ins['off']:>6s})  {ins['bytes']:<26s} {ins['mnemonic']:<8s} {ins['op_str']}{cmt}")


if __name__ == "__main__":
    main()
