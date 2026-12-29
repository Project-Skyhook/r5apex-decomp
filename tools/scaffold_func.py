#!/usr/bin/env python3
"""
Auto-scaffold a ready-to-compile C++ skeleton for an r5apex.exe function VA.

Automatically resolves:
- Exact @decomp header (va, symbol, status=cleaned, name, subsys)
- All direct CALL / external JMP targets -> pre-mapped to LIVE src/ symbol names
  (so audit_relocs.py passes on try #1!)
- All RIP-relative string literals (NUL-terminated ASCII) and scalar/SIMD float constants
- Shared Source-SDK #includes (tier0/platform.h, tier0/memalloc.h, tier1/utlvector.h, mathlib/vector.h)

Usage:
    python tools/scaffold_func.py 0x1406c2b10
    python tools/scaffold_func.py 0x1406c2b10 --out build/wip/my_func.cpp
    python tools/scaffold_func.py 0x1406c2b10 --name C_RopeKeyframe_Update
"""

from __future__ import annotations

import argparse
import json
import os
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DECOMP_LINE_RE = re.compile(
    r"@decomp\b[^\n]*?\bva=(0x[0-9a-fA-F]{9,16})\b[^\n]*?(?:\bsymbol=([^\s]+))?"
)


def collect_live_src_symbols(src_dir: Path) -> dict[int, tuple[str, str]]:
    """Map VA -> (symbol, rel_path) for all @decomp functions currently in src/."""
    out: dict[int, tuple[str, str]] = {}
    for dp, _dirs, fns in os.walk(src_dir):
        for fn in fns:
            if not fn.endswith(".cpp"):
                continue
            p = Path(dp, fn)
            try:
                txt = p.read_text(encoding="utf-8", errors="ignore")
            except OSError:
                continue
            rel = str(p.relative_to(ROOT)).replace("\\", "/")
            for m in DECOMP_LINE_RE.finditer(txt):
                va = int(m.group(1), 16)
                sym = m.group(2) or ""
                if va not in out and sym:
                    out[va] = (sym, rel)
    return out


def va_to_raw(pe, img_base: int, va: int) -> tuple[int | None, str]:
    rva = va - img_base
    for s in pe.sections:
        sva = s.VirtualAddress
        vsz = max(s.Misc_VirtualSize, s.SizeOfRawData)
        if sva <= rva < sva + vsz:
            off = rva - sva
            if off < s.SizeOfRawData:
                return s.PointerToRawData + off, s.Name.rstrip(b"\x00").decode("ascii", "ignore")
            return None, s.Name.rstrip(b"\x00").decode("ascii", "ignore")
    return None, ""


def try_read_cstring(raw: bytes, off: int, max_len: int = 160) -> str | None:
    if off is None or off < 0 or off >= len(raw):
        return None
    end = raw.find(b"\x00", off, min(len(raw), off + max_len))
    if end == -1 or end == off:
        return None
    bs = raw[off:end]
    if len(bs) < 2:
        return None
    if all(32 <= b < 127 or b in (9, 10, 13) for b in bs):
        return bs.decode("ascii")
    return None


def main() -> None:
    import pefile
    from capstone import Cs, CS_ARCH_X86, CS_MODE_64
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_REG_RIP

    ap = argparse.ArgumentParser(description="Scaffold a C++ file for an r5apex.exe VA.")
    ap.add_argument("va", help="Function virtual address (hex, e.g. 0x1406c2b10)")
    ap.add_argument("--name", help="Override C++ function symbol name")
    ap.add_argument("--out", help="Output .cpp path (prints to stdout if omitted)")
    args = ap.parse_args()

    va = int(args.va, 16)
    funcs_data = json.loads((ROOT / "config" / "functions.json").read_text(encoding="utf-8"))
    funcs = funcs_data["functions"] if isinstance(funcs_data, dict) else funcs_data
    fn_by_va = {int(f["va"], 16): f for f in funcs}
    finfo = fn_by_va.get(va)
    if not finfo:
        print(f"ERROR: VA 0x{va:x} not found in build/functions.json", file=sys.stderr)
        sys.exit(1)

    fsize = int(finfo["size"])
    subsys = finfo.get("subsystem", "unknown")
    orig_name = finfo.get("name", f"sub_{va:x}")
    sym_name = args.name or f"Func_{va:X}"

    cfg = json.loads((ROOT / "decomp.json").read_text(encoding="utf-8"))
    exe_path = (ROOT / cfg["binary_path"]).resolve()
    pe = pefile.PE(str(exe_path), fast_load=True)
    img_base = pe.OPTIONAL_HEADER.ImageBase
    raw = exe_path.read_bytes()

    fn_off, _ = va_to_raw(pe, img_base, va)
    if fn_off is None:
        print(f"ERROR: Could not map 0x{va:x} to raw file offset", file=sys.stderr)
        sys.exit(1)
    fn_bytes = raw[fn_off : fn_off + fsize]

    src_syms = collect_live_src_symbols(ROOT / "src")

    md = Cs(CS_ARCH_X86, CS_MODE_64)
    md.detail = True

    callees: dict[int, str] = {}
    globals_ref: dict[int, tuple[str, str]] = {}
    strings_ref: dict[int, str] = {}
    floats_ref: dict[int, str] = {}

    for ins in md.disasm(fn_bytes, va):
        mn = ins.mnemonic
        if mn in ("call", "jmp") and ins.operands and ins.operands[0].type == X86_OP_IMM:
            tgt = ins.operands[0].imm
            if not (va <= tgt < va + fsize):
                if tgt not in callees:
                    if tgt in src_syms:
                        callees[tgt] = f"{src_syms[tgt][0]}  // matched in {src_syms[tgt][1]}"
                    elif tgt in fn_by_va:
                        callees[tgt] = f"sub_{tgt:X}  // unmatched ({fn_by_va[tgt]['size']}B, {fn_by_va[tgt].get('name', '')})"
                    else:
                        callees[tgt] = f"sub_{tgt:X}"
        for op in ins.operands:
            if op.type == X86_OP_MEM and op.mem.base == X86_REG_RIP:
                tgt = ins.address + ins.size + op.mem.disp
                roff, sec = va_to_raw(pe, img_base, tgt)
                if sec in (".rdata", ".data") and roff is not None:
                    s = try_read_cstring(raw, roff)
                    if s is not None:
                        strings_ref[tgt] = s
                        continue
                    if op.size == 4 and roff + 4 <= len(raw) and (mn.endswith("ss") or mn.startswith("movd")):
                        fv = struct.unpack_from("<f", raw, roff)[0]
                        u32v = struct.unpack_from("<I", raw, roff)[0]
                        floats_ref[tgt] = f"{fv!r}f (0x{u32v:08x})"
                        continue
                    if op.size == 8 and roff + 8 <= len(raw) and mn.endswith("sd"):
                        dv = struct.unpack_from("<d", raw, roff)[0]
                        floats_ref[tgt] = f"{dv!r} (f64)"
                        continue
                    if op.size == 16 and roff + 16 <= len(raw):
                        q0, q1 = struct.unpack_from("<QQ", raw, roff)
                        f4 = struct.unpack_from("<4f", raw, roff)
                        floats_ref[tgt] = f"xmm=({f4[0]!r}, {f4[1]!r}, {f4[2]!r}, {f4[3]!r}) [0x{q0:016x}, 0x{q1:016x}]"
                        continue
                if tgt not in globals_ref and tgt not in strings_ref and tgt not in floats_ref:
                    globals_ref[tgt] = (sec or "bss", f"{mn} ({op.size}B)")

    lines = [
        '#include "tier0/platform.h"',
        '#include "tier0/memalloc.h"',
        '#include "tier1/utlvector.h"',
        '#include "mathlib/vector.h"',
        "",
    ]

    if callees:
        lines.append("// Referenced callees (matched src/ symbols pre-resolved for audit_relocs):")
        for cva, desc in sorted(callees.items()):
            sym = desc.split()[0]
            comment = desc[len(sym):].strip()
            if sym.startswith("?"):
                lines.append(f"// mangled C++ callee at 0x{cva:x}: {sym} {comment}")
            else:
                lines.append(f'extern "C" void {sym}(); {comment}')
        lines.append("")

    if globals_ref:
        lines.append("// Referenced globals:")
        for gva, (sec, usage) in sorted(globals_ref.items()):
            lines.append(f'extern "C" u8 g_Global_{gva:X}[]; // {sec}, {usage}')
        lines.append("")

    if strings_ref:
        lines.append("// Referenced string literals:")
        for sva, s in sorted(strings_ref.items()):
            esc = s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\r", "\\r")
            lines.append(f'//   0x{sva:x}: "{esc}"')
        lines.append("")

    if floats_ref:
        lines.append("// Referenced float/SIMD constants:")
        for fva, desc in sorted(floats_ref.items()):
            lines.append(f"//   0x{fva:x}: {desc}")
        lines.append("")

    lines.extend(
        [
            f"// @decomp va=0x{va:x} symbol={sym_name} status=cleaned name={orig_name} subsys={subsys}",
            f'extern "C" DECOMP_NOINLINE void {sym_name}()',
            "{",
            f"    // Target size: {fsize} bytes | Subsystem: {subsys}",
            "}",
            "",
        ]
    )

    content = "\n".join(lines)
    if args.out:
        out_path = Path(args.out)
        out_path.parent.mkdir(parents=True, exist_ok=True)
        out_path.write_text(content, encoding="utf-8")
        print(
            f"[scaffold] Wrote {out_path} ({fsize}B, {len(callees)} callees "
            f"[{sum(1 for d in callees.values() if 'matched in' in d)} already in src/], "
            f"{len(strings_ref)} strings, {len(floats_ref)} float/SIMD consts)"
        )
    else:
        print(content)


if __name__ == "__main__":
    main()
