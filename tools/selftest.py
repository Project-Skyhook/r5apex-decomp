#!/usr/bin/env python3
"""
End-to-end smoke test for the MSVC compiler + COFF .obj extractor + byte matcher.
Compiles a tiny temporary C++ snippet matching a real trivial function from r5apex.exe,
verifies 100% byte-for-byte match via verify_match.py's helpers, and cleans up so
decomp/src/ stays completely untouched at 0% until decompilation begins.
"""

from __future__ import annotations

import json
import sys
import tempfile
from pathlib import Path

import pefile

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import verify_match as vm  # noqa: E402


def main():
    cfg = vm.load_config()
    exe_path = (ROOT / cfg["binary_path"]).resolve()
    cl_path, vcvars_path, cl_label = vm.find_msvc_cl()
    if not cl_path:
        print("[selftest] FAIL: no MSVC x64 cl.exe found")
        sys.exit(1)

    pe = pefile.PE(str(exe_path), fast_load=True)
    img_base = pe.OPTIONAL_HEADER.ImageBase
    s_text = next(s for s in pe.sections if s.Name.startswith(b".text"))
    raw = exe_path.read_bytes()
    text_va = s_text.VirtualAddress
    text_bytes = raw[s_text.PointerToRawData : s_text.PointerToRawData + s_text.SizeOfRawData]

    # Find a real `xor eax, eax; ret` (33 c0 c3) or `mov eax, [rcx]; ret` (8b 01 c3) function in r5apex.exe
    db = json.loads((ROOT / cfg["paths"]["functions_db"]).read_text(encoding="utf-8"))
    target_fn = None
    target_kind = None
    for fn in db["functions"]:
        if fn["size"] in (3, 4):
            off = fn["rva"] - text_va
            b = text_bytes[off : off + fn["size"]]
            if b == b"\x33\xc0\xc3":
                target_fn = fn
                target_kind = "return_zero"
                break
            if b == b"\x8b\x01\xc3":
                target_fn = fn
                target_kind = "deref_u32"
                break

    if not target_fn:
        print("[selftest] FAIL: could not locate a simple probe function in r5apex.exe")
        sys.exit(1)

    cpp_body = (
        '#include "decomp_types.h"\n'
        'extern "C" DECOMP_NOINLINE u32 SmokeTestFunc(const u32* p) {\n'
        + ("    return 0;\n" if target_kind == "return_zero" else "    return *p;\n")
        + "}\n"
    )

    with tempfile.TemporaryDirectory() as td:
        td_p = Path(td)
        cpp_p = td_p / "smoke.cpp"
        obj_p = td_p / "smoke.obj"
        cpp_p.write_text(cpp_body, encoding="utf-8")

        ok, out = vm.compile_unit(
            cl_path,
            vcvars_path,
            cpp_p,
            obj_p,
            cfg["expected_compiler"]["default_flags"],
            [ROOT / "src", ROOT / "src" / "common"],
        )
        if not ok:
            print(f"[selftest] FAIL: cl.exe compilation failed:\n{out}")
            sys.exit(1)

        syms = vm.parse_coff_obj(obj_p)
        if "SmokeTestFunc" not in syms:
            print(f"[selftest] FAIL: SmokeTestFunc not found in COFF symbols: {list(syms.keys())}")
            sys.exit(1)

        off = target_fn["rva"] - text_va
        t_bytes = text_bytes[off : off + target_fn["size"]]
        c_sym = syms["SmokeTestFunc"]
        res = vm.compare_bytes(t_bytes, c_sym["bytes"], c_sym["reloc_mask"])

        print(f"[selftest] Compiler : {cl_label}")
        print(f"[selftest] Probe fn : {target_fn['va']} ({target_fn['name']}, {target_fn['size']}B)")
        print(f"[selftest] Target   : {t_bytes.hex(' ')}")
        print(f"[selftest] Compiled : {c_sym['bytes'].hex(' ')}")
        print(f"[selftest] Result   : {'EXACT MATCH (100%)' if res['exact'] else res}")
        if not res["exact"]:
            sys.exit(1)


if __name__ == "__main__":
    main()
