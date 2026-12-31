#!/usr/bin/env python3
"""
MSVC 14.13 local mini-permuter for 95-99.99% near-match WIP drafts.

Tests compiler flag matrices, /LTCG toggles,
and declaration order in parallel with the shared verifier.
Use --out to save an improved draft. Exact winners must also pass the strict audit.

Usage:
    python tools/auto_perm.py build/wip/foo.cpp
    python tools/auto_perm.py build/wip/foo.cpp --flags-only
    python tools/auto_perm.py build/wip/foo.cpp --out build/wip/foo_best.cpp --jobs 8
    python tools/auto_perm.py build/wip/foo.cpp --order-lines 24-29 --batch-bodies 32 --jobs 16
    python tools/auto_perm.py build/wip/foo.cpp --receiver-combinations --batch-bodies 32
"""

from __future__ import annotations

import argparse
import concurrent.futures
import itertools
import json
import re
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from typing import NamedTuple

import pefile
import verify_match as vm

ROOT = Path(__file__).resolve().parent.parent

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


_CPP_NONCODE = re.compile(
    r'R"(?P<delimiter>[^ ()\\\t\n]{0,16})\(.*?\)(?P=delimiter)"'
    r'|//(?:\\\n|[^\n])*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',
    re.DOTALL,
)
_INTRIN_INCLUDE = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]*(?:<intrin\.h>|"intrin\.h")[ \t\r]*$')
_POINTER_BITS_INCLUDE = re.compile(
    r'(?m)^[ \t]*#[ \t]*include[ \t]*(?:<tier0/pointer_bits\.h>|"tier0/pointer_bits\.h")[ \t\r]*$')


def _materialize_code(src: str, *, keep_annotations: bool = False, keep_intrin: bool = False,
                      keep_pointer_bits: bool = False) -> str:
    """Mask non-code and conditional preprocessor regions without moving offsets."""
    def blank(text):
        return re.sub(r"[^\n]", " ", text)

    def mask(match):
        if keep_annotations and re.fullmatch(r"// @decomp [^\n]*", match[0]):
            return match[0]
        if keep_intrin and match[0] == '"intrin.h"':
            return match[0]
        if keep_pointer_bits and match[0] == '"tier0/pointer_bits.h"':
            return match[0]
        return blank(match[0])

    code = _CPP_NONCODE.sub(mask, src)
    depth = 0
    continued = False
    lines = []
    for line in code.splitlines(keepends=True):
        directive = re.match(r"\s*#\s*(\w+)", line) if not continued else None
        if directive and directive[1] in ("if", "ifdef", "ifndef"):
            depth += 1
        keep_include = directive and (
            (keep_intrin and _INTRIN_INCLUDE.fullmatch(line.rstrip("\n"))) or
            (keep_pointer_bits and _POINTER_BITS_INCLUDE.fullmatch(line.rstrip("\n"))))
        preserve = not (continued or depth) and (not directive or keep_include)
        lines.append(line if preserve else blank(line))
        if directive and directive[1] == "endif":
            depth = max(depth - 1, 0)
        continued = bool(continued or directive) and line.rstrip().endswith("\\")
    return "".join(lines)


_TRANSFER_ARG = r'(?:[^(),;{}"\n]|\([^();{}"\n]*\))+'
_TRANSFER_HELPER = re.compile(
    r'(?<![:.\w])(?:PointerOps|IndexOps|WideOps)::Through(?:Carry|Simd)\((?P<arg>' + _TRANSFER_ARG + r')\)')
_TRANSFER_SIMD = re.compile(
    r'\b_mm_cvtsi128_si(?P<bits>32|64)\(_mm_cvtsi(?P=bits)_si128\((?P<arg>' + _TRANSFER_ARG + r')\)\)')
_TRANSFER_CARRY = re.compile(
    r'\b_addcarry_u(?P<bits>32|64)\(0,\s*(?P<arg>' + _TRANSFER_ARG + r'),\s*0,\s*&(?P<out>\w+)\);')


def simplify_transfers(source: str):
    """Try simplifying redundant integer round trips in a scratch draft."""
    if not any(word in source for word in ("_addcarry_u", "_mm_cvtsi128_si", "ThroughCarry", "ThroughSimd")):
        return
    if re.search(r'(?m)^\s*#\s*define\s+(?:Through\w+|\w+Ops|_mm_cvtsi\w*|_addcarry\w*)\b', source):
        return
    code = _materialize_code(source)
    sites = []
    for pattern in (_TRANSFER_HELPER, _TRANSFER_SIMD, _TRANSFER_CARRY):
        for match in pattern.finditer(code):
            start, end = match.span()
            if source[start:end] != match[0] or not match["arg"].strip():
                continue
            arg = match["arg"]
            if pattern is _TRANSFER_CARRY:
                # The carry result must be unused. Retain the width of the output store.
                if not code[:start].rstrip().endswith((";", "{", "}")):
                    continue
                value_type = "unsigned" if match["bits"] == "32" else "unsigned __int64"
                replacement = f'{match["out"]} = static_cast<{value_type}>({arg});'
            elif pattern is _TRANSFER_SIMD:
                value_type = "int" if match["bits"] == "32" else "__int64"
                replacement = f"static_cast<{value_type}>({arg})"
            else:
                # Keep the by-value result even for lvalue and array arguments.
                if any(marker in arg for marker in ("++", "--", "=", "__COUNTER__", "__LINE__")):
                    continue
                replacement = f"static_cast<decltype({match[0]})>({arg})"
            sites.append((start, end, replacement))
    sites.sort()

    def edit(group):
        end = len(source)
        text = source
        for i in reversed(group):
            start, stop, value = sites[i]
            if stop > end:
                return
            text = text[:start] + value + text[stop:]
            end = start
        yield "simplify_" + "_".join(map(str, group)), text

    for i in range(min(len(sites), 12)):
        yield from edit([i])
    if 3 <= len(sites) <= 4:
        for pair in itertools.combinations(range(len(sites)), 2):
            yield from edit(pair)
    if 2 <= len(sites) <= 7:
        yield from edit(list(range(len(sites))))


def _materialize_bits(declared, name, *, pointer, narrow, simd):
    storage = "unsigned" if narrow else "unsigned __int64"
    cast = "reinterpret_cast" if pointer else "static_cast"
    input_bits = f"{cast}<{storage}>({name}Input)"
    width = 32 if narrow else 64
    if simd:
        simd_bits = f"_mm_cvtsi128_si{width}(_mm_cvtsi{width}_si128({input_bits}))"
        lines = [f"{storage} {name}Bits = {simd_bits};"]
    else:
        lines = [f"{storage} {name}Bits;", f"_addcarry_u{width}(0, {input_bits}, 0, &{name}Bits);"]
    return [*lines, f"{declared} {name} = {cast}<{declared}>({name}Bits);"]


def materialize_locals(src: str, max_variants: int = 32, *, simd: bool = False) -> list[tuple[str, str]]:
    """Try one scalar or pointer temporary at a time using MSVC intrinsics.

    Copy-initialize the declared type before passing its bits to the intrinsic.
    Review the winning source and run the data reference checks before promotion.
    """
    pattern = re.compile(
        r"(?m)^([ \t]+)(const[ \t]+)?"
        r"(unsigned|int|u32|s32|u64|s64|size_t|ptrdiff_t|uintptr_t|[A-Za-z_]\w*[ \t]*\*)"
        r"[ \t]+([A-Za-z_]\w*)[ \t]*=[ \t]*([^;\n]+);[ \t]*$"
    )
    # Keep this include outside any conditional or nested scope in the input.
    include = "#include <intrin.h>\n"
    code = _materialize_code(src)
    braces = iter(re.finditer(r"[{}]", code))
    brace = next(braces, None)
    scopes = []
    results = []
    for match in pattern.finditer(src):
        if len(results) >= max_variants:
            break
        while brace and brace.start() < match.start():
            if brace[0] == "{":
                prefix = code[:brace.start()].rstrip()
                header = re.split(r"[;{}]", prefix)[-1]
                type_body = re.match(r"\s*(?:class|struct|union|enum)\b", header)
                body = re.search(r"\)\s*(?:(?:const|noexcept|override|final|mutable)\s*)*$", header)
                nested = scopes and scopes[-1] and (
                    prefix.endswith((";", "{", "}", ":")) or re.search(r"\b(?:else|try|do)$", header)
                )
                scopes.append(not type_body and bool(body or nested))
            elif scopes:
                scopes.pop()
            brace = next(braces, None)
        if not scopes or not scopes[-1] or not code[match.start():match.end()].strip():
            continue
        if not code[:match.start()].rstrip().endswith((";", "{", "}")):
            continue
        indent, qualifier, kind, name, expr = match.groups()
        pointer = kind.endswith("*")
        if qualifier and not pointer:
            continue  # A const integer can be used in a constant expression.
        if (name + "Bits" in src or name + "Input" in src or
                re.search(rf"\b{re.escape(name)}\b", expr) or "{" in expr or
                kind.startswith("auto") or expr.strip() in ("nullptr", "NULL", "0")):
            continue
        declared = (qualifier or "") + kind
        lines = [
            f"{declared} {name}Input = {expr};",
            *_materialize_bits(declared, name, pointer=pointer,
                               narrow=kind in ("unsigned", "int", "u32", "s32"), simd=simd),
        ]
        line_number = src.count("\n", 0, match.start()) + 1
        tag = f"{'materialize_simd' if simd else 'materialize'}_{line_number}"
        replacement = "\n".join(indent + line for line in lines)
        results.append((tag, include + src[:match.start()] + replacement + src[match.end():]))
    return results


_ARG_INTEGER = re.compile(
    r"(?P<type>(?:unsigned|signed)(?:[ \t]+int)?|int|u32|s32|u64|s64|size_t|ptrdiff_t|uintptr_t)"
    r"[ \t]+(?P<name>[A-Za-z_]\w*)"
)
_ARG_POINTER = re.compile(
    r"(?P<type>(?:const[ \t]+)?[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*(?:[ \t]+const)?[ \t]*\*)"
    r"[ \t]*(?P<name>[A-Za-z_]\w*)"
)


class _MaterializeArg(NamedTuple):
    declared: str
    name: str
    name_end: int
    pointer: bool
    narrow: bool


def _select_argument_definition(src, target_va, option, *, keep_pointer_bits=False):
    code = _materialize_code(src, keep_annotations=True, keep_intrin=True,
                             keep_pointer_bits=keep_pointer_bits)
    annotations = []
    for line in re.finditer(r"(?m)^[ \t]*// @decomp [^\n]*", code):
        entries = vm.parse_source_directives(line[0])[3]
        if entries:
            annotations.append((line.end(), int(entries[0]["va"], 16)))
    if target_va is None and len(annotations) > 1:
        raise ValueError(f"{option} requires --va when more than one function is annotated")
    if target_va is not None:
        try:
            address = int(target_va, 16)
        except ValueError:
            raise ValueError("--va must be a hexadecimal address") from None
        annotations = [(end, va) for end, va in annotations if va == address]
    if len(annotations) != 1:
        raise ValueError(f"{option} requires exactly one selected active annotation")
    annotation_end = annotations[0][0]
    signature = re.match(
        r"\s*(?P<head>[A-Za-z_][A-Za-z_0-9:\s*&]+)\("
        r"(?P<params>[A-Za-z_0-9,:\s*&]*)\)\s*(?:const\s*)?(?:noexcept\s*)?\{",
        code[annotation_end:],
    )
    if not signature or len(signature["head"].split()) < 2:
        return None
    if re.search(r"\b(?:constexpr|consteval|volatile)\b", signature["head"]):
        return None
    body_start = annotation_end + signature.end()
    signature_source = src[annotation_end:body_start]
    if re.search(r"(?m)^[ \t]*#|/\*|//|\\\r?\n", signature_source):
        return None

    depth = 1
    for brace in re.finditer(r"[{}]", code[body_start:]):
        depth += 1 if brace[0] == "{" else -1
        if depth == 0:
            break
    if depth:
        return None
    body_end = body_start + brace.start()
    if re.search(r"(?m)^[ \t]*#", src[body_start:body_end]):
        return None
    return code, annotation_end, signature, body_start, body_end


_COUNTED_LOOP = re.compile(
    r"(?m)^(?P<indent>[ \t]*)for[ \t]*\([ \t]*"
    r"(?P<init>(?:int|unsigned(?: int)?|[su](?:32|64)|size_t)\s+(?P<index>[a-zA-Z_]\w*)"
    r"[ \t]*=[ \t]*0[uU]?);[ \t]*"
    r"(?P<test>(?P=index)[ \t]*<[ \t]*(?:\d+[uU]?|\w+(?:(?:->|\.)\w+)*));[ \t]*"
    r"(?P<step>\+\+(?P=index)|(?P=index)\+\+)[ \t]*\)\s*\{")


def guarded_loops(src: str, target_va: str | None = None):
    """Try a guarded do/while without lifting the bound out of the loop."""
    selected = _select_argument_definition(src, target_va, "--mode loops", keep_pointer_bits=True)
    if not selected:
        return
    code, _, _, start, end = selected
    for i, loop in enumerate(_COUNTED_LOOP.finditer(code, start, end)):
        if loop[0] != src[loop.start():loop.end()]:
            continue
        depth = 1
        for brace in re.finditer(r"[{}]", code[loop.end():end]):
            depth += 1 if brace[0] == "{" else -1
            if not depth:
                break
        if depth:
            continue
        close = loop.end() + brace.start()
        # A continue must execute the step. Conservatively skip jumps and labels.
        if re.search(r"\b(?:continue|goto|case|default|__leave)\b|(?<!:):(?!:)",
                     code[loop.end():close]):
            continue
        pad = loop["indent"]
        inner = pad + "    "
        # Retain the original block, including local destruction before the increment.
        body = src[loop.end() - 1:close + 1]
        replacement = (
            f"{pad}{{\n{inner}{loop['init']};\n{inner}if ({loop['test']})\n"
            f"{inner}{{\n{inner}    do\n{inner}    {{\n{inner}        {body}\n"
            f"{inner}        {loop['step']};\n{inner}    }} while ({loop['test']});\n"
            f"{inner}}}\n{pad}}}")
        yield f"guarded_loop{i}", src[:loop.start()] + replacement + src[close + 1:]


_SIMD_ZERO = re.compile(
    r"(?<![\w.:>])_mm_(?:setzero_ps\s*\(\s*\)|set_ss\s*\(\s*(?:0|0\.0*|\.0+)[fF]?\s*\))")


def simd_zeros(src: str, target_va: str | None = None):
    """Try the scalar and vector zero constructors in the selected body."""
    if "_mm_set" not in src:
        return
    selected = _select_argument_definition(src, target_va, "--mode zeros")
    if not selected:
        return
    code, _, _, start, end = selected
    sites = []
    for m in _SIMD_ZERO.finditer(code, start, end):
        if src[m.start():m.end()] != m[0]:
            continue
        replacement = "_mm_set_ss(0.0f)" if m[0].startswith("_mm_setzero") else "_mm_setzero_ps()"
        sites.append((m.start(), m.end(), replacement))
    yield from _individual_and_combined(src, sites, "zero")


_SCALAR_LANE = re.compile(
    r"(?<![\w.:>])_mm_(?:load|set)_ss\s*\((?:[^();\n]|\([^();\n]*\))+\)")
_ZERO_MOVE_PREFIX = re.compile(r"_mm_move_ss\s*\(\s*_mm_setzero_ps\s*\(\s*\)\s*,\s*$")
_PACKED_INT = re.compile(
    r"(?<![\w.:>])_mm_cvtepi32_ps\s*\(\s*(_mm_cvtsi32_si128\s*\([^();\n]+\))\s*\)")


def scalar_lanes(src: str, target_va: str | None = None):
    """Make the zero upper lanes of scalar loads explicit without reloading."""
    if not any(name in src for name in ("_mm_set_ss", "_mm_load_ss", "_mm_cvtepi32_ps")):
        return
    selected = _select_argument_definition(src, target_va, "--mode lanes")
    if not selected:
        return
    code, _, _, start, end = selected
    sites = []
    for match in _SCALAR_LANE.finditer(code, start, end):
        a, b = match.span()
        if src[a:b] != match[0] or _ZERO_MOVE_PREFIX.search(code, start, a):
            continue
        sites.append((a, b, "_mm_move_ss(_mm_setzero_ps(), " + match[0] + ")"))
    # Move the bits before conversion. A float cast here would change the value.
    for match in _PACKED_INT.finditer(code, start, end):
        a, b = match.span(1)
        if src[match.start():match.end()] != match[0]:
            continue
        sites.append((a, b, "_mm_castps_si128(_mm_move_ss(_mm_setzero_ps(), "
                            "_mm_castsi128_ps(" + match[1] + ")))"))
    sites.sort()
    yield from _individual_and_combined(src, sites, "lane", limit=24)
    if 2 < len(sites) <= 8:
        for (a, b, first), (c, d, second) in itertools.combinations(sites, 2):
            yield f"lane_{a}_{c}", src[:a] + first + src[b:c] + second + src[d:]


def _individual_and_combined(src, sites, label, limit=12):
    """Apply ordered, disjoint edits in the original source coordinates."""
    for pos, stop, text in sites[:limit]:
        yield f"{label}_{pos}", src[:pos] + text + src[stop:]
    if len(sites) > 1:
        parts = []
        last = 0
        for pos, stop, text in sites:
            parts.extend((src[last:pos], text))
            last = stop
        yield f"{label}_all", "".join(parts) + src[last:]


_STAGED_RECEIVER = re.compile(
    r"(?<![\w.:>])PointerOps::Through(?:Simd|Carry)\(\s*([a-zA-Z_]\w*)\s*\)(?=\s*->)")


def direct_receivers(src: str, target_va: str | None = None):
    """Try direct member access for pointers staged by earlier searches."""
    if "PointerOps::Through" not in src:
        return
    selected = _select_argument_definition(src, target_va, "--mode direct")
    if not selected:
        return
    code, _, _, start, end = selected
    macros = set(re.findall(r"(?m)^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)", src))
    if {"PointerOps", "ThroughCarry", "ThroughSimd"}.intersection(macros):
        return
    sites = [(m.start(), m.end(), m[1]) for m in _STAGED_RECEIVER.finditer(code, start, end)
             if src[m.start():m.end()] == m[0] and m[1] not in macros]
    yield from _individual_and_combined(src, sites, "direct")


_FIELD_WRITE = re.compile(
    r"(?m)^([ \t]+)(?:[A-Za-z_]\w*(?:->|\.)\w+(?:\[\w+\])?|\w+\[\d+\]|\*\w+)"
    r"[ \t]*(?:[|&+-]?=)(?!=)[ \t]*[^;{}\n]+;[ \t]*\r?\n")


def ordered_reads(src: str, target_va: str | None = None):
    """Try a compiler read barrier after a field store with a following statement."""
    if not _FIELD_WRITE.search(src) or re.search(r"(?m)^\s*#\s*define\s+_ReadBarrier\b", src):
        return
    selected = _select_argument_definition(src, target_va, "--mode store-reads", keep_pointer_bits=True)
    if not selected:
        return
    code, _, _, start, end = selected
    if re.search(r"\\\r?\n|<%|%>", src[start:end]):
        return
    sites = []
    for match in _FIELD_WRITE.finditer(code, start, end):
        if src[match.start():match.end()] != match[0]:
            continue
        before = code[start:match.start()].rstrip()
        after = code[match.end():end].lstrip()
        if before and not before.endswith((';', '{', '}')):
            continue
        if not after or after.startswith(('}', 'else', '_Read', '_Write', 'return;', 'break;', 'continue;')):
            continue
        newline = '\r\n' if match[0].endswith('\r\n') else '\n'
        sites.append((match.end(), match.end(), match[1] + '_ReadBarrier();' + newline))
    include = '' if re.search(r'(?m)^[ \t]*#[ \t]*include[ \t]*[<"]intrin\.h[>"]', code[:start]) else '#include <intrin.h>\n'
    for name, candidate in _individual_and_combined(src, sites, "read_after_store", limit=18):
        yield name, include + candidate


_INLINE_SCALAR = re.compile(
    r"(?:const\s+)?(?:bool|char|byte|float|double|f32|f64|[su](?:8|16|32|64)|"
    r"(?:(?:signed|unsigned)\s+)?(?:int|short|long|char)|unsigned|size_t|ptrdiff_t|uintptr_t)"
)
_INLINE_POINTER = re.compile(r"(?:const\s+)?[A-Za-z_]\w*(?:::\w+)*(?:\s+const)?\s*\*+")


def independent_pointers(src: str, target_va: str | None, names: list[str]) -> list[tuple[str, str]]:
    """Only try __restrict on parameters whose independence the caller confirmed.

    A byte comparison cannot establish the aliasing contract at call sites.
    """
    requested = set(names)
    if not requested:
        return []
    selected = _select_argument_definition(src, target_va, "--independent-pointer")
    if selected is None:
        raise ValueError("Expected a plain function definition for --independent-pointer")
    _, end, signature, _, _ = selected
    start = end + signature.start("params")
    edits = []
    for segment in re.finditer(r"[^,]+", signature["params"]):
        arg = _ARG_POINTER.fullmatch(segment[0].strip())
        if not arg or arg["name"] not in requested:
            continue
        if arg["name"] in {"const", "volatile", "__restrict"} or re.search(
                r"\b(?:auto|volatile|__restrict)\b", arg["type"]):
            continue
        requested.remove(arg["name"])
        offset = start + segment.start() + len(segment[0].rstrip()) - len(arg["name"])
        edits.append((offset, arg["name"]))
    if requested:
        raise ValueError("Expected unqualified pointer parameters: " + ", ".join(sorted(requested)))

    def apply(group):
        result = src
        for offset, _ in reversed(group):
            space = "" if src[offset - 1].isspace() else " "
            result = result[:offset] + space + "__restrict " + result[offset:]
        return result

    variants = [("restrict_" + name, apply([(offset, name)])) for offset, name in edits]
    if len(edits) > 1:
        variants.append(("restrict_combined", apply(edits)))
    return variants


def capture_body(src: str, target_va: str | None = None) -> list[tuple[str, str]]:
    """Try immediate lambdas to change argument lifetimes in the selected draft."""
    selected = _select_argument_definition(src, target_va, "--capture-body")
    if selected is None:
        return []
    code, end, signature, start, stop = selected
    header = re.fullmatch(
        r'\s*(?:extern\s+"C"\s+)?(?:DECOMP_NOINLINE\s+)?'
        r'(?P<result>[\w:* ]+?)(?:\s+|(?<=\*))(?:__fastcall\s+)?[A-Za-z_]\w*\s*'
        r'\([^()]*\)\s*(?:noexcept\s*)?\{', src[end:start])
    if not header:
        return []
    result = header["result"].strip()
    if result != "void" and not (_INLINE_SCALAR.fullmatch(result) or _INLINE_POINTER.fullmatch(result)):
        return []
    # Capturing a reference by value could copy its referent. Skip class
    # arguments too, even if their copy constructor happens to be trivial.
    for param in signature["params"].split(","):
        param = re.sub(r"\b__restrict\b", "", param).strip()
        if param in ("", "void"):
            continue
        if _INLINE_SCALAR.fullmatch(param) or _INLINE_POINTER.fullmatch(param):
            continue
        arg = re.fullmatch(r"(.+?)(?:\s+|(?<=\*))([A-Za-z_]\w*)", param)
        if not arg or not (_INLINE_SCALAR.fullmatch(arg[1]) or _INLINE_POINTER.fullmatch(arg[1])):
            return []
    body = code[start:stop]
    if not body.strip() or re.search(
            r"\b(?:static|thread_local|__func__|__FUNCTION__|__FUNCSIG__|__LINE__|"
            r"__COUNTER__|_ReturnAddress|_AddressOfReturnAddress|__asm|va_start|this)\b"
            r"|\[\s*[=&]\s*\]", body):
        return []
    # Do not reindent lines inside raw literals or continuations.
    if 'R"' in src[start:stop] or re.search(r"\\\r?\n", src[start:stop]):
        return []
    lines = src[start:stop].strip("\r\n").splitlines()
    nested = "\n".join("    " + line if line.strip() else "" for line in lines)
    prefix = "" if result == "void" else "return "
    variants = []
    for tag, capture in (("capture_ref", "[&]()"), ("capture_value", "[=]() mutable")):
        wrapper = f"\n    {prefix}{capture} -> {result}\n    {{\n{nested}\n    }}();\n"
        variants.append((tag, src[:start] + wrapper + src[stop:]))
    return variants


def inline_body(src: str, target_va: str | None = None) -> list[tuple[str, str]]:
    """Try a forced-inline helper while keeping the annotated entry point intact."""
    selected = _select_argument_definition(src, target_va, "--inline-body")
    if selected is None:
        return []
    code, end, signature, start, stop = selected
    line = src.rfind("\n", 0, end) + 1
    # Only move free functions at file scope. Avoid methods and templates.
    if code[:line].count("{") != code[:line].count("}"):
        return []
    header = re.fullmatch(
        r'\s*(?:extern\s+"C"\s+)?(?:DECOMP_NOINLINE\s+)?'
        r'(?P<result>[\w:* ]+?)(?:\s+|(?<=\*))(?P<name>[A-Za-z_]\w*)\s*'
        r'\([^()]*\)\s*(?P<suffix>noexcept\s*)?\{', src[end:start])
    if not header:
        return []
    name, result = header["name"], header["result"].strip()
    helper = name + "Impl"
    if result != "void" and not (_INLINE_SCALAR.fullmatch(result) or _INLINE_POINTER.fullmatch(result)):
        return []
    body = code[start:stop]
    if helper in src or re.search(
            rf"\b(?:{name}|static|thread_local|__func__|__FUNCTION__|__FUNCSIG__|__LINE__|"
            r"__COUNTER__|_ReturnAddress|_AddressOfReturnAddress|__asm|va_start)\b", body):
        return []
    params = [p.strip() for p in signature["params"].split(",")]
    names = []
    for param in params:
        arg = re.fullmatch(r"(.+?)(?:\s+|(?<=\*))([A-Za-z_]\w*)", param)
        if not arg or arg[2] in {"const", "int", "long", "short", "char"}:
            return []
        if not (_INLINE_SCALAR.fullmatch(arg[1]) or _INLINE_POINTER.fullmatch(arg[1])):
            return []
        names.append(arg[2])

    suffix = " noexcept" if header["suffix"] else ""
    prefix = "" if result == "void" else "return "
    variants = []
    for tag, step in (("inline_body", 1), ("inline_reverse", -1)):
        decl = ", ".join(params[::step])
        call = ", ".join(names[::step])
        impl = f"static __forceinline {result} {helper}({decl}){suffix}\n{src[start-1:stop+1]}\n\n"
        wrapper = f"\n    {prefix}{helper}({call});\n"
        variants.append((tag, src[:line] + impl + src[line:start] + wrapper + src[stop:]))
        if len(params) == 1:
            break
    return variants


def _materialize_arg_candidates(src, target_va, option) -> tuple[int, str, list[_MaterializeArg]]:
    selected = _select_argument_definition(src, target_va, option)
    if selected is None:
        return 0, "", []
    code, annotation_end, signature, body_start, _ = selected

    params_start = annotation_end + signature.start("params")
    candidates = []
    for segment in re.finditer(r"[^,]+", signature["params"]):
        text = segment[0]
        start = params_start + segment.start() + len(text) - len(text.lstrip())
        text = text.strip()
        if re.search(r"\b(?:volatile|restrict|__restrict|__restrict__)\b", text):
            continue
        pointer = _ARG_POINTER.fullmatch(text)
        param = pointer or _ARG_INTEGER.fullmatch(text)
        if not param:
            continue
        declared, name = param["type"], param["name"]
        if name in ("const", "int") or re.search(r"\bauto\b", declared):
            continue
        if name + "Input" in src or name + "Bits" in src:
            continue
        name_end = start + param.end("name")
        narrow = not pointer and " ".join(declared.split()) in (
            "unsigned", "unsigned int", "signed", "signed int", "int", "u32", "s32",
        )
        candidates.append(_MaterializeArg(declared, name, name_end, bool(pointer), narrow))
    include = "#include <intrin.h>\n"
    for existing in _INTRIN_INCLUDE.finditer(code, 0, annotation_end):
        prefix = code[:existing.start()]
        if prefix.count("{") == prefix.count("}"):
            include = ""
            break
    return body_start, include, candidates


def _materialize_arg_source(src, body_start, include, transfers):
    fragments = [include]
    cursor = 0
    lines = []
    for arg, simd in transfers:
        fragments.extend((src[cursor:arg.name_end], "Input"))
        cursor = arg.name_end
        lines.extend(_materialize_bits(arg.declared, arg.name, pointer=arg.pointer, narrow=arg.narrow, simd=simd))
    suffix = src[body_start:]
    separator = "" if suffix.startswith(("\n", "\r\n")) else "\n"
    fragments.extend((src[cursor:body_start], "\n", "\n".join("    " + line for line in lines), separator, suffix))
    return "".join(fragments)


def aggregate_args(src: str, target_va: str | None = None) -> list[tuple[str, str]]:
    """Explore one-field inputs for C entry points in x64 drafts.

    This changes the source signature. Check the caller declarations and
    replace the trial type with the actual handle or wrapper before use.
    Floating-point parameters would change register class and are excluded.
    """
    selected = _select_argument_definition(src, target_va, "--aggregate-args")
    if selected is None:
        return []
    code, end, signature, start, stop = selected
    head = src[end:end + signature.start("params")]
    entry = re.fullmatch(r'\s*extern\s+"C"\s+[\w:*\s]+?(\b[A-Za-z_]\w*)\s*\(', head)
    if not entry:
        return []
    line = src.rfind("\n", 0, end) + 1
    body = code[start:stop]
    if re.search(r"\b(?:__FUNCSIG__|va_start|_AddressOfReturnAddress|__asm)\b", body):
        return []
    base = end + signature.start("params")
    results = []
    for segment in re.finditer(r"[^,]+", signature["params"]):
        arg = re.fullmatch(r"\s*(.+?)(?:\s+|(?<=\*))([A-Za-z_]\w*)\s*", segment[0])
        if not arg:
            continue
        declared, name = arg.groups()
        if name in {"int", "long", "short", "char", "const", "volatile", "__restrict"}:
            continue
        if not _INLINE_POINTER.fullmatch(declared) and (
                not _INLINE_SCALAR.fullmatch(declared) or
                re.search(r"\b(?:const|float|double|f32|f64)\b", declared)):
            continue
        if re.search(r"\b(?:volatile|auto|__restrict)\b", declared):
            continue
        wrapper = f"{entry[1]}_{name}_t"
        param = name + "Input"
        if wrapper in src or param in src or not re.search(rf"\b{name}\b", body):
            continue
        if re.search(rf"(?:&\s*|decltype\s*\(\s*){name}\b", body):
            continue
        lo = base + segment.start() + arg.start(1)
        hi = base + segment.start() + arg.end(2)
        decl = f"struct {wrapper} {{ {declared} value; }};\n\n"
        init = f"\n    {declared} {name} = {param}.value;"
        value = (src[:line] + decl + src[line:lo] + f"{wrapper} {param}"
                 + src[hi:start] + init + src[start:])
        results.append(("aggregate_" + name, value))
    return results


def materialize_args(src: str, target_va: str | None = None, max_variants: int = 32) -> list[tuple[str, str]]:
    """Try carry and SIMD transfers for one typed parameter of a direct definition."""
    body_start, include, candidates = _materialize_arg_candidates(src, target_va, "--materialize-args")
    results = []
    for arg, (mode, simd) in itertools.product(candidates, (("carry", False), ("simd", True))):
        if len(results) >= max_variants:
            break
        tag = f"materialize_args_{mode}_{arg.name}"
        results.append((tag, _materialize_arg_source(src, body_start, include, ((arg, simd),))))
    return results


def materialize_pairs(src: str, target_va: str | None = None, max_variants: int = 24) -> list[tuple[str, str]]:
    """Try at most 24 carry/SIMD combinations for pairs in declaration order."""
    body_start, include, candidates = _materialize_arg_candidates(src, target_va, "--materialize-pairs")
    results = []
    modes = (("carry", False), ("simd", True))
    for (i, first), (j, second) in itertools.combinations(enumerate(candidates, 1), 2):
        if first.name == second.name:
            continue
        for (first_mode, first_simd), (second_mode, second_simd) in itertools.product(modes, repeat=2):
            if len(results) >= min(max_variants, 24):
                return results
            tag = f"materialize_pairs_{i}_{first_mode}_{j}_{second_mode}"
            transfers = ((first, first_simd), (second, second_simd))
            results.append((tag, _materialize_arg_source(src, body_start, include, transfers)))
    return results


def _late_arg_sites(src, body_start):
    """Find statement starts in ordinary blocks and braced branches and loops."""
    code = _materialize_code(src)[body_start:]
    depth = 1
    for brace in re.finditer(r"[{}]", code):
        depth += 1 if brace[0] == "{" else -1
        if depth == 0:
            break
    if depth:
        return []
    body = code[:brace.start()]
    if re.search(r"\b(?:goto|switch|case|try|catch|do|_?setjmp|_?longjmp|"
                 r"asm|__asm|__try|__except|__finally|"
                 r"co_await|co_return|co_yield)\b|(?m:^[ \t]*\w+\s*:(?!:))"
                 r"|\\\r?\n|<%|%>|%:", body):
        return []
    macros = re.findall(r"(?m)^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)", src)
    if (any(re.search(rf"\b{name}\b", body) for name in macros) or
            re.search(r"\b[A-Z_][A-Z0-9_]*\s*\(", body)):
        return []
    # Keep offsets intact when skipping single-line aggregate initializers.
    body = re.sub(r"(?<=\w)\{[ \t+\-.\w,]*\}(?=[ \t]*;)",
                  lambda m: " " * len(m[0]), body)
    # A for header contains its own semicolons. Mask those before splitting
    # statements, and reject loops without an explicit block on separate lines.
    loop_headers = list(re.finditer(r"(?m)^[ \t]*(?:for|while)[ \t]*\([^\n{}]*\)"
                                     r"[ \t\r\n]*(?=\{[ \t]*\r?$)", body))
    if len(loop_headers) != len(re.findall(r"\b(?:for|while)\b", body)):
        return []
    for header in loop_headers:
        body = body[:header.start()] + header[0].replace(";", " ") + body[header.end():]
    previous = 0
    for brace in re.finditer(r"[{}]", body):
        header = re.split(r";", body[previous:brace.start()])[-1].strip()
        if brace[0] == "{" and header and not re.fullmatch(
                r"(?:(?:else\s+)?if|for|while)\s*\(.*\)|else", header, re.DOTALL):
            return []
        previous = brace.end()

    sites = []
    delimiters = 0
    previous = 0
    last_token = ""
    for line in re.finditer(r"(?m)^([ \t]+)((?:[A-Za-z_*]|\+\+|--)[^\n]*)", body):
        preceding = body[previous:line.start()].rstrip()
        previous = line.start()
        delimiters += sum(1 if char in "([" else -1 for char in re.findall(r"[()\[\]]", preceding))
        if preceding:
            last_token = preceding[-1]
        if delimiters or last_token not in (";", "{", "}"):
            continue
        indent, statement = line.groups()
        offset = body_start + line.start()
        if not src.startswith(indent + statement[0], offset):
            continue
        if re.match(r"else\b", statement):
            continue
        sites.append((offset, indent, statement))
    return sites


def materialize_late_args(src: str, target_va: str | None = None,
                          max_variants: int = 24) -> list[tuple[str, str]]:
    """Try one carry or SIMD transfer immediately before a later argument use."""
    body_start, include, candidates = _materialize_arg_candidates(src, target_va, "--materialize-late-args")
    if not candidates or max_variants <= 0:
        return []
    sites = _late_arg_sites(src, body_start)
    if not sites:
        return []
    prefix = _materialize_code(src)[body_start:sites[-1][0]]
    results = []
    newline = "\r\n" if src[body_start:].startswith("\r\n") else "\n"
    for arg in candidates:
        alias, bits = arg.name, f"{arg.name}LateBits"
        if bits in src:
            continue
        use = re.compile(rf"(?<![.>:])\b{re.escape(arg.name)}\b")
        # Taking a reference can affect register allocation. Only bind the original
        # argument when a declaration in a nested scope could hide its name.
        declaration = ""
        if re.search(rf"(?:\b(?!return\b)\w+[\s*&]+|[>,][\s*&]*){arg.name}\b"
                     rf"\s*(?:[=;{{\[(,]|:\s*[^:])", prefix):
            alias = f"{arg.name}LateRef"
            if alias in src:
                continue
            declaration = f"{newline}    auto& {alias} = {arg.name};"
        storage = "unsigned" if arg.narrow else "unsigned __int64"
        cast = "reinterpret_cast" if arg.pointer else "static_cast"
        width = 32 if arg.narrow else 64
        value = f"{cast}<{storage}>({alias})"
        restore = f"{alias} = {cast}<{arg.declared}>"
        for offset, indent, statement in sites:
            if not use.search(statement):
                continue
            transfers = (
                ("carry", (f"{storage} {bits};", f"_addcarry_u{width}(0, {value}, 0, &{bits});",
                           f"{restore}({bits});")),
                ("simd", (f"{restore}(_mm_cvtsi128_si{width}(_mm_cvtsi{width}_si128({value})));",)),
            )
            for mode, lines in transfers:
                if len(results) >= min(max_variants, 24):
                    return results
                line_number = src.count("\n", 0, offset) + 1
                tag = f"materialize_late_args_{mode}_{arg.name}_{line_number}"
                transfer = "".join(indent + line + newline for line in lines)
                output = include + src[:body_start] + declaration + src[body_start:offset] + transfer + src[offset:]
                results.append((tag, output))
    return results


_LOCAL_POINTER = re.compile(
    r"(?m)^[ \t]*(?P<declared>(?:const[ \t]+)?[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*"
    r"(?:[ \t]+const)?[ \t]*\*(?:[ \t]*(?:const|volatile)\b)?)"
    r"[ \t]*(?P<name>[A-Za-z_]\w*)[ \t]*(?==(?!=)|;)"
)
_RECEIVER_TOKEN = re.compile(r"[A-Za-z_]\w*|->|::|&&|>>|==|!=|<=|>=|\S")
_NON_CALL_PAREN = {"if", "for", "while", "switch", "return", "throw", "case"}
_EXPRESSION_PREFIX = _NON_CALL_PAREN | {"delete", "co_return", "co_yield"}
_SUBSCRIPT_PREFIX = _EXPRESSION_PREFIX | {"(", "=", ";", "{"}
_RESTRICTED_POINTER = re.compile(r"\b(?:volatile|restrict|__restrict|__restrict__)\b")
_BUILTIN_CAST = re.compile(r"\b(?:reinterpret_cast|static_cast|const_cast|dynamic_cast)"
                           r"\s*<[^;(){}<>]+>\s*$")


def _mask_receiver_types(body):
    """Skip plain local type definitions while retaining all source offsets."""
    chunks = []
    names = set()
    cursor = 0
    for start in re.finditer(r"\b(?:class|struct|union|enum)\b[^;{}]*\{", body):
        if start.start() < cursor:
            continue
        tail = re.match(r"[^{}]*\}[ \t]*(?:(\w+)[ \t]*)?;", body[start.end():])
        if tail is None:
            return None
        end = start.end() + tail.end() - 1
        chunks.extend((body[cursor:start.start()], re.sub(r"[^\n]", " ", body[start.start():end])))
        names.update(re.findall(r"[A-Za-z_]\w*", start[0]))
        if tail[1]:
            names.add(tail[1])
        cursor = end
    chunks.append(body[cursor:])
    return "".join(chunks), names


def _pointer_receiver_sites(body, params, macros):
    """Recognize plain pointer bindings and unambiguous uses in a C++ subset."""
    declarations = {match.start("name"): match for match in _LOCAL_POINTER.finditer(body)}
    names = set(params) | {match["name"] for match in declarations.values()}
    bindings = dict.fromkeys(params)
    ambiguous = set(macros)
    hits = {}
    tokens = list(_RECEIVER_TOKEN.finditer(body))
    delimiters = []
    closed_parentheses = {}
    scopes = []
    blocked = 0
    assignment = False
    for i, token in enumerate(tokens):
        word = token[0]
        prev = tokens[i-1][0] if i else ""
        prev2 = tokens[i-2][0] if i >= 2 else ""
        nxt = tokens[i+1][0] if i+1 < len(tokens) else ""
        nxt2 = tokens[i+2][0] if i+2 < len(tokens) else ""
        if word in names:
            offset = token.start()
            declaration = declarations.get(offset)
            before = body[:declaration.start()].rstrip() if declaration else ""
            if (declaration and not delimiters and (not before or before.endswith((";", "{", "}"))) and
                    not _RESTRICTED_POINTER.search(declaration["declared"])):
                if word in bindings:
                    ambiguous.add(word)
                else:
                    bindings[word] = scopes[-1] if scopes else None
            elif prev not in (".", "->", "::"):
                # A shadowing or unsupported declarator can invalidate any use of this name.
                pointer_declarator = prev in ("*", "&", "&&", ">", ">>") and (
                    nxt != "->" and not (nxt == "[" and (assignment or prev2 in _SUBSCRIPT_PREFIX)))
                type_expression = closed_parentheses.get(i-1) in ("decltype", "typeof", "__typeof__")
                typed_name = re.fullmatch(r"[A-Za-z_]\w*", prev) and prev not in _EXPRESSION_PREFIX
                unbraced_control = (closed_parentheses.get(i-3) in _NON_CALL_PAREN or
                                    (i >= 3 and tokens[i-3][0] == "else"))
                parenthesized_name = (prev == "(" and re.fullmatch(r"[A-Za-z_]\w*", prev2)
                                      and prev2 not in _NON_CALL_PAREN and not unbraced_control
                                      and not (i >= 3 and tokens[i-3][0] in (".", "->"))
                                      and nxt == ")" and nxt2 in ("=", "[", ";"))
                if (declaration or pointer_declarator or type_expression or typed_name or parenthesized_name or
                        prev == "]" or (prev == "," and not delimiters)):
                    ambiguous.add(word)
                elif (word in bindings and (bindings[word] is None or bindings[word] in scopes)
                      and not blocked and nxt in ("->", "[")):
                    hits.setdefault(word, []).append((offset, token.end()))
        if word in ("(", "["):
            # An arbitrary invocation can be a macro that stringifies or pastes its arguments.
            builtin_cast = prev == ">" and _BUILTIN_CAST.search(body[:token.start()]) is not None
            cast_receiver = prev == ")" and closed_parentheses.get(i-1) == "cast"
            is_blocked = word == "[" or (
                prev not in _NON_CALL_PAREN and not (builtin_cast or cast_receiver) and
                (re.fullmatch(r"[A-Za-z_]\w*", prev) is not None or prev in (")", "]", ">", ">>")))
            introducer = "cast" if builtin_cast else prev if word == "(" else ""
            delimiters.append((is_blocked, introducer))
            blocked += is_blocked
        elif word in (")", "]"):
            if not delimiters:
                return []
            was_blocked, introducer = delimiters.pop()
            blocked -= was_blocked
            if word == ")" and introducer:
                closed_parentheses[i] = introducer
        elif word == "{":
            scopes.append(i)
            assignment = False
        elif word == "}":
            if not scopes:
                return []
            scopes.pop()
            assignment = False
        elif word in ("=", ";"):
            assignment = word == "="
    if delimiters or scopes:
        return []
    return [(name, offsets) for name, offsets in hits.items()
            if name not in ambiguous and not name.isupper()]


def _receiver_edits(src, target_va):
    """Collect validated receiver sites in the original source coordinates."""
    selected = _select_argument_definition(src, target_va, "--pointer-receivers", keep_pointer_bits=True)
    if selected is None:
        return "", []
    code, annotation_end, signature, body_start, body_end = selected
    params = set()
    for part in signature["params"].split(","):
        pointer = _ARG_POINTER.fullmatch(part.strip())
        if pointer and not _RESTRICTED_POINTER.search(pointer["type"]):
            params.add(pointer["name"])
    body = code[body_start:body_end]
    if re.search(r"\]\s*(?:<[^;{}]+>)?\s*(?:\([^;{}]*\))?\s*(?:mutable\s*)?(?:noexcept\s*)?(?:->[^;{}]+)?\{|"
                 r"\bauto\s*(?:(?:&&|&)\s*)?\[|\\\r?\n|<%|%>|%:", body):
        return "", []
    masked = _mask_receiver_types(body)
    if masked is None:
        return "", []
    body, local_types = masked
    macros = set(re.findall(r"(?m)^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)", src))
    if {"PointerOps", "ThroughCarry", "ThroughSimd"}.intersection(macros):
        return "", []
    hits = _pointer_receiver_sites(body, params, macros | local_types)
    include = '#include "tier0/pointer_bits.h"\n'
    for match in _POINTER_BITS_INCLUDE.finditer(code, 0, annotation_end):
        prefix = code[:match.start()]
        if prefix.count("{") == prefix.count("}"):
            include = ""
            break
    sites = [(start + body_start, end + body_start, name)
             for name, offsets in sorted(hits, key=lambda item: -len(item[1]))
             for start, end in offsets]
    return include, sites


def pointer_receivers(src: str, target_va: str | None = None,
                      max_variants: int = 24) -> list[tuple[str, str]]:
    """Try one carry or SIMD transfer at a plain pointer receiver use."""
    if max_variants <= 0:
        return []
    include, sites = _receiver_edits(src, target_va)
    results = []
    for start, end, name in sites:
        line = src.count("\n", 0, start) + 1
        column = start - src.rfind("\n", 0, start)
        for mode, method in (("carry", "ThroughCarry"), ("simd", "ThroughSimd")):
            if len(results) >= min(max_variants, 24):
                return results
            tag = f"pointer_receivers_{mode}_{name}_{line}_{column}"
            results.append((tag, include + src[:start] + f"PointerOps::{method}({name})" + src[end:]))
    return results


def receiver_combinations(src: str, target_va: str | None = None,
                          max_variants: int = 384) -> list[tuple[str, str]]:
    """Try simultaneous transfers on two to four distinct receiver reads."""
    if max_variants <= 0:
        return []
    include, sites = _receiver_edits(src, target_va)
    sites.sort()
    if len(sites) > 12:
        # Keep both ends of long bodies and distribute the remaining sites evenly.
        sites = [sites[i * (len(sites) - 1) // 11] for i in range(12)]
    results = []
    for size in range(2, min(4, len(sites)) + 1):
        groups = list(itertools.combinations(range(len(sites)), size))
        limit = min(len(groups), 128 // (2 ** size))
        for i in range(limit):
            group = groups[i * (len(groups) - 1) // max(1, limit - 1)]
            for methods in itertools.product(("Carry", "Simd"), repeat=size):
                variant = src
                for index, method in reversed(list(zip(group, methods))):
                    start, end, name = sites[index]
                    variant = variant[:start] + f"PointerOps::Through{method}({name})" + variant[end:]
                tag = "_".join(f"{index}{method[0]}" for index, method in zip(group, methods))
                results.append(("receivers_" + tag, include + variant))
                if len(results) >= max_variants:
                    return results
    return results


_INDEX_DECL = re.compile(
    r"\b(?:const\s+)?(?:[su](?:8|16|32)|byte|(?:unsigned|signed)(?:\s+(?:int|short|char))?|int|short|char)"
    r"\s+([A-Za-z_]\w*)\s*(?=[=;,)]|$)"
)


def index_uses(src: str, target_va: str | None = None, max_variants: int = 24) -> list[tuple[str, str]]:
    """Try SIMD and carry transfers on integer subscripts in one function."""
    selected = _select_argument_definition(src, target_va, "--index-uses")
    if selected is None or max_variants <= 0:
        return []
    code, _, signature, begin, end = selected
    body = code[begin:end]
    names = {m[1] for arg in signature["params"].split(",") if (m := _INDEX_DECL.fullmatch(arg.strip()))}
    macros = set(re.findall(r"(?m)^[ \t]*#\s*define\s+(\w+)", src))
    if macros.intersection({"ThroughSimd", "ThroughCarry", "IndexOps"}) or re.search(r"\\\r?\n|<%|%>|%:", body):
        return []
    sites = []
    # Require an expression before the subscripted operand to avoid array declarations.
    pattern = re.compile(
        r"(?:\breturn\s+|[=(&,+*/!?|:]\s*|\)\s*(?=\[))"
        r"(?:[A-Za-z_]\w*(?:(?:->|\.)\w+)*\s*)?\[\s*([A-Za-z_]\w*)\s*\]"
    )
    for match in pattern.finditer(body):
        name = match[1]
        if name in macros:
            continue
        if name not in names and not any(decl[1] == name for decl in _INDEX_DECL.finditer(body, 0, match.start())):
            continue
        sites.append((begin + match.start(1), begin + match.end(1)))
        if len(sites) >= max_variants:
            break
    include = '#include "tier0/index_bits.h"\n'
    if include.rstrip() in src[:begin].splitlines():
        include = ""
    groups = [(i,) for i in range(len(sites))]
    if len(sites) > 1:
        groups.insert(0, tuple(range(len(sites))))
    if len(sites) > 2:
        groups.extend(itertools.islice(itertools.combinations(range(len(sites)), 2), max_variants))
    variants = []
    for group, method in itertools.islice(itertools.product(groups, ("ThroughSimd", "ThroughCarry")), max_variants):
        candidate = src
        for i in reversed(group):
            a, b = sites[i]
            candidate = candidate[:a] + f"IndexOps::{method}(" + src[a:b] + ")" + candidate[b:]
        variants.append((f"index_{method}_" + "_".join(map(str, group)), include + candidate))
    return variants


_SCALAR_TYPE = r"(?:int|(?:unsigned|signed)(?:[ \t]+int)?)"
_SCALAR_NAME = r"[A-Za-z_]\w*"
_SCALAR_DECL = rf"(?:(?P<const>const)[ \t]+)?(?P<type>{_SCALAR_TYPE})[ \t]+(?P<name>{_SCALAR_NAME})"
_SCALAR_LOCAL = re.compile(rf"{_SCALAR_DECL}(?:[ \t]*=[ \t]*(?P<expr>[^;]+))?[ \t]*;")
_SCALAR_RETURN_TYPE = re.compile(rf"\b(?:{_SCALAR_TYPE}|bool)[ \t]+(?:{_SCALAR_NAME}::)*{_SCALAR_NAME}$")
_SCALAR_TEST = re.compile(r"(?:if|while|switch)[ \t]*\([ \t]*(?P<expr>[^()]*)\)")
_SCALAR_RETURN = re.compile(r"return[ \t]+(?P<expr>[^;]+);")
_SCALAR_NUMBER = r"(?:0[xX][0-9a-fA-F]+|0[bB][01]+|[0-9]+)[uU]?"
_SCALAR_OPERAND = rf"(?:{_SCALAR_NAME}|{_SCALAR_NUMBER})"
_SCALAR_EXPRESSION = re.compile(
    rf"(?:[!~+-][ \t]*)?(?P<left>{_SCALAR_OPERAND})"
    rf"(?:[ \t]*(?:==|!=|<=|>=|<<|>>|&&|\|\||[+*/%<>&|^-])[ \t]*(?P<right>{_SCALAR_OPERAND}))?"
)
_UNSIGNED_CARRY_HELPER = """namespace AutoPermScalarUse
{
static __forceinline unsigned CarryUnsigned(unsigned value)
{
    unsigned result;
    _addcarry_u32(0, value, 0, &result);
    return result;
}
}
"""


def _scalar_expression_uses(expression, offset, bindings):
    """Identify operands of a single builtin operation or a by-value read."""
    match = _SCALAR_EXPRESSION.fullmatch(expression.rstrip())
    if match is None:
        return []
    uses = []
    for operand in ("left", "right"):
        word = match[operand]
        if word is None or re.fullmatch(_SCALAR_NUMBER, word):
            continue
        if word not in bindings:
            return []
        uses.append((word, bindings[word], offset + match.start(operand), offset + match.end(operand)))
    return uses


def _scalar_use_sites(body, params, macros, allow_return):
    bindings = {name: kind for name, kind in params.items() if name not in macros}
    sites = []
    cursor = 0
    previous = ""
    braces = parens = brackets = 0
    for line in body.splitlines(keepends=True):
        code = line.lstrip(" \t").rstrip()
        start = cursor + len(line) - len(line.lstrip(" \t"))
        cursor += len(line)
        if not (braces or parens or brackets) and previous in ("", ";", "}"):
            declaration = _SCALAR_LOCAL.fullmatch(code)
            statement = _SCALAR_TEST.match(code)
            if allow_return and statement is None:
                statement = _SCALAR_RETURN.fullmatch(code)
            if declaration and not declaration["const"]:
                statement = declaration
            if statement and statement["expr"] is not None:
                expr = statement["expr"]
                offset = start + statement.start("expr") + len(expr) - len(expr.lstrip())
                sites.extend(_scalar_expression_uses(expr.lstrip(), offset, bindings))
            if declaration and declaration["name"] not in macros:
                bindings[declaration["name"]] = declaration["type"].startswith("unsigned")
        braces += code.count("{") - code.count("}")
        parens += code.count("(") - code.count(")")
        brackets += code.count("[") - code.count("]")
        if code:
            previous = code[-1]
    return sites if not (braces or parens or brackets) else []


def scalar_uses(src: str, target_va: str | None = None, max_variants: int = 24) -> list[tuple[str, str]]:
    """Try one typed transfer in simple, top-level reads of builtin 32-bit integers."""
    selected = _select_argument_definition(src, target_va, "--scalar-uses")
    if selected is None or max_variants <= 0:
        return []
    code, annotation_end, signature, body_start, body_end = selected
    params = {}
    for part in signature["params"].split(","):
        declaration = re.fullmatch(_SCALAR_DECL, part.strip())
        if declaration:
            params[declaration["name"]] = declaration["type"].startswith("unsigned")
    macros = set(re.findall(r"(?m)^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)", src))
    if macros.intersection({"if", "while", "switch", "return", "int", "signed", "unsigned",
                            "_mm_cvtsi128_si32", "_mm_cvtsi32_si128", "_mm_cvtsi128_si64", "_mm_cvtsi64_si128"}):
        return []
    body = code[body_start:body_end]
    if re.search(r"\\\r?\n|<%|%>|%:", body):
        return []
    sites = _scalar_use_sites(body, params, macros, bool(_SCALAR_RETURN_TYPE.search(signature["head"].strip())))
    include = "#include <intrin.h>\n"
    for match in _INTRIN_INCLUDE.finditer(code, 0, annotation_end):
        prefix = code[:match.start()]
        if prefix.count("{") == prefix.count("}"):
            include = ""
            break
    allow_carry = "AutoPermScalarUse" not in src and "_addcarry_u32" not in macros
    results = []
    for name, unsigned, start, end in sites:
        if name.isupper():
            continue
        if unsigned:
            # Every unsigned int fits in the signed 64-bit SIMD input without wrapping.
            simd = f"static_cast<unsigned>(_mm_cvtsi128_si64(_mm_cvtsi64_si128({name})))"
        else:
            simd = f"_mm_cvtsi128_si32(_mm_cvtsi32_si128({name}))"
        options = [("simd", include, simd)]
        if unsigned and allow_carry:
            options.append(("carry", include + _UNSIGNED_CARRY_HELPER, f"AutoPermScalarUse::CarryUnsigned({name})"))
        start += body_start
        end += body_start
        line = src.count("\n", 0, start) + 1
        column = start - src.rfind("\n", 0, start)
        for mode, header, expr in options:
            if len(results) >= min(max_variants, 24):
                return results
            tag = f"scalar_uses_{mode}_{name}_{line}_{column}"
            results.append((tag, header + src[:start] + expr + src[end:]))
    return results


def store_orders(src: str, span: str) -> list[tuple[str, str]]:
    """Try orders of 2-6 adjacent stores the caller has checked for independence."""
    lines = src.splitlines(keepends=True)
    bounds = re.fullmatch(r"(\d+)-(\d+)", span)
    if not bounds:
        raise ValueError("Use --order-lines FIRST-LAST with one-based line numbers")
    first, last = map(int, bounds.groups())
    if not (1 <= first < last <= len(lines) and last - first < 6):
        raise ValueError("Select two to six adjacent stores in the file")
    block = lines[first - 1:last]
    member = r"\w+(?:(?:->|\.)\w+)+"
    indirect = r"\*reinterpret_cast<[\w :*&]+>\(\w+\s*\+\s*(?:0x[\da-fA-F]+|\d+)\)"
    store = re.compile(rf"(\s*)({member}|{indirect})\s*=\s*(\w+|[\d.]+f?|-?\d+);\s*")
    matches = [store.fullmatch(line) for line in block]
    if not all(matches) or len({m[1] for m in matches}) != 1:
        raise ValueError("Expected adjacent simple stores at the same indentation")
    if len({re.sub(r"\s+", "", m[2]) for m in matches}) != len(block):
        raise ValueError("Repeated store destination")
    prefix = "".join(lines[:first - 1])
    suffix = "".join(lines[last:])
    indices = tuple(range(len(block)))
    return [
        ("order_" + "".join(str(i) for i in order),
         prefix + "".join(block[i] for i in order) + suffix)
        for order in itertools.permutations(indices) if order != indices
    ]


class SearchContext:
    """Load the compiler, function catalog and target once for a batch of drafts.

    Create a fresh context when changing the target or project configuration.
    No compiler outputs, annotations or verification results are shared.
    """

    def __init__(self):
        cfg = vm.load_config()
        self.flags = cfg["expected_compiler"]["default_flags"]
        src = ROOT / cfg["paths"]["src_dir"]
        self.includes = [src, src / "common", src / "public"]
        self.cl, vc, _ = vm.find_msvc_cl(None)
        if not self.cl:
            raise SystemExit("MSVC compiler unavailable")
        self.env = vm.capture_vcvars_env(vc)
        catalog = ROOT / cfg["paths"]["functions_db"]
        self.sizes = {int(f["va"], 16): f["size"] for f in json.loads(catalog.read_bytes())["functions"]}
        self.raw = (ROOT / cfg["binary_path"]).read_bytes()
        self.image = pefile.PE(data=self.raw, fast_load=True)
        self.base = self.image.OPTIONAL_HEADER.ImageBase
        self.sections = {s.Name.rstrip(b"\0").decode("latin1"): s for s in self.image.sections}

    def targets_for(self, vas: list[int]) -> dict[int, bytes]:
        missing = [hex(v) for v in vas if v not in self.sizes]
        if missing:
            raise ValueError(f"Annotated addresses absent from function catalog: {', '.join(missing)}")
        return {v: self.image.get_data(v - self.base, self.sizes[v]) for v in vas}


class Search:
    """Compile and score variants of one unit with its own annotations."""

    def __init__(self, path: Path, target_va: str | None, *, context: SearchContext | None = None):
        self.directives = vm.parse_directives(path)[3]
        vas = [int(d["va"], 16) for d in self.directives]
        if not vas or len(vas) != len(set(vas)):
            raise SystemExit("Expected unique annotated functions")
        self.focus = int(target_va, 16) if target_va else None
        if self.focus is not None and self.focus not in vas:
            raise SystemExit("--va is absent from this unit")
        if context is None:
            context = SearchContext()
        self.targets = context.targets_for(vas)
        self.flags = list(context.flags)
        self.includes = list(context.includes)
        self.cl = context.cl
        self.env = context.env.copy() if context.env is not None else None
        self.raw = context.raw
        self.base = context.base
        self.sections = context.sections.copy()

    def shortlist(self, tasks, *, jobs=8, batch_size=32, keep=6):
        """Screen similar COFF bodies. Call evaluate separately on every returned task."""
        from body_batch import shortlist
        indices = shortlist(self, tasks, _select_argument_definition,
                            jobs=jobs, batch_size=batch_size, keep=keep)
        return [tasks[i] for i in indices]

    def evaluate(self, task):
        name, code, folder = task
        path = folder / f"{folder.name}_{name}.cpp"
        path.write_text(code, encoding="utf-8")
        extra, remove, ltcg, directives = vm.parse_directives(path)
        if directives != self.directives:
            return None
        flags = [f for f in self.flags if f not in remove] + extra
        obj = path.with_suffix(".obj")
        if ltcg:
            ok, _, dll, link_map = vm.compile_ltcg_unit(
                self.cl, path, obj, flags, self.includes, directives, env=self.env)
            if not ok:
                return None
            syms = vm.parse_ltcg_dll(dll, link_map, directives)
        else:
            ok, _ = vm.compile_unit(self.cl, None, path, obj, flags, self.includes, env=self.env)
            if not ok:
                return None
            syms = vm.parse_coff_obj(obj)
        return self.score_symbols(name, code, path, syms)

    def score_symbols(self, name, code, path, syms):
        """Score the annotated functions in one independently compiled object."""
        rows = {}
        for d in self.directives:
            va = int(d["va"], 16)
            c = syms.get(d["symbol"])
            if c is None:
                return None
            rows[va] = vm.compare_bytes(self.targets[va], c["bytes"], c["reloc_mask"],
                                        c["relocs"], va - self.base, self.raw, self.sections)
        selected = [rows[self.focus]] if self.focus is not None else list(rows.values())
        target = sum(r["target_size"] for r in selected)
        compiled = sum(r["compiled_size"] for r in selected)
        delta = sum(abs(r["target_size"] - r["compiled_size"]) for r in selected)
        span = sum(max(r["target_size"], r["compiled_size"]) for r in selected)
        diff = sum(r["mismatch_count"] for r in selected)
        return dict(name=name, code=code, path=path, target=target, compiled=compiled,
                    size_delta=delta, pct=100 * (1 - diff / max(1, span)),
                    errors={v: r["mismatch_count"] for v, r in rows.items()},
                    exact=all(r["exact"] for r in rows.values()))


def passes_gates(path):
    for script, flags in [("verify_match.py", ["--check-only"]),
                          ("audit_relocs.py", ["--compile", "--strict"])]:
        cmd = [sys.executable, str(ROOT / "tools" / script), *flags, str(path)]
        run = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
        if run.returncode:
            print(run.stdout, run.stderr, file=sys.stderr)
            return False
    return True


def main() -> None:
    ap = argparse.ArgumentParser(description="Parallel MSVC 14.13 mini-permuter for WIP drafts.")
    ap.add_argument("file", help="Path to WIP .cpp file")
    ap.add_argument("--va", help="Optional specific target VA hex to score")
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--flags-only", action="store_true", help="Only test compiler flag presets")
    mode.add_argument("--inline-body", action="store_true",
                      help="Test a forced-inline helper in original and reversed parameter order")
    mode.add_argument("--capture-body", action="store_true",
                      help="Test immediate lambdas capturing arguments by reference or value")
    mode.add_argument("--independent-pointer", action="append", metavar="NAME",
                      help="Try __restrict on a pointer known not to alias other accesses. "
                           "Repeat for multiple verified independent parameters.")
    mode.add_argument("--materialize", action="store_true",
                      help="Test separate integer and pointer results for register allocation differences")
    mode.add_argument("--materialize-simd", action="store_true",
                      help="Test separate integer and pointer results via SIMD intrinsics")
    mode.add_argument("--aggregate-args", action="store_true",
                      help="Try a one-field integer or pointer input on x64 C entry points. "
                           "Changes the C++ signature. Check callers before using a result.")
    mode.add_argument("--materialize-args", action="store_true",
                      help="Test carry and SIMD transfers for annotated function arguments")
    mode.add_argument("--helper-pointers", action="store_true",
                      help="Test pointer transfers in local loop helpers and templates using libclang")
    mode.add_argument("--materialize-pairs", action="store_true",
                      help="Test up to 24 carry and SIMD combinations for pairs of annotated function arguments")
    mode.add_argument("--materialize-late-args", action="store_true",
                      help="Test carry and SIMD transfers near later uses of annotated function arguments")
    mode.add_argument("--pointer-receivers", action="store_true",
                      help="Test carry and SIMD transfers at annotated pointer receiver uses")
    mode.add_argument("--receiver-combinations", action="store_true",
                      help="Test up to 384 combinations of 2-4 pointer receiver uses")
    mode.add_argument("--scalar-uses", action="store_true",
                      help="Test carry and SIMD transfers at simple by-value integer reads")
    mode.add_argument("--index-uses", action="store_true",
                      help="Test SIMD and carry transfers at individual and paired integer array indices")
    mode.add_argument("--order-lines", metavar="FIRST-LAST",
                      help="Only reorder 2-6 adjacent stores you have checked for independence")
    ap.add_argument("--jobs", "-j", type=int, default=8, help="Parallel compile workers (default 8)")
    ap.add_argument("--batch-bodies", type=int, metavar="N",
                    help="Screen similar single-function COFF drafts together (try 32). "
                         "Only the shortlist is recompiled individually. May miss isolated improvements.")
    ap.add_argument("--out", help="Optional path to write best winning variant")
    args = ap.parse_args()
    if args.jobs < 1 or (args.batch_bodies is not None and args.batch_bodies < 3):
        ap.error("--jobs must be positive and --batch-bodies must be at least 3")
    generator = None
    if args.inline_body:
        generator = inline_body
    elif args.capture_body:
        generator = capture_body
    elif args.independent_pointer:
        generator = lambda source, va: independent_pointers(source, va, args.independent_pointer)
    elif args.aggregate_args:
        generator = aggregate_args
    elif args.materialize_args:
        generator = materialize_args
    elif args.helper_pointers:
        import ast_perm
        generator = lambda source, va: ast_perm.helper_pointer_edits(source)
    elif args.materialize_pairs:
        generator = materialize_pairs
    elif args.materialize_late_args:
        generator = materialize_late_args
    elif args.pointer_receivers:
        generator = pointer_receivers
    elif args.receiver_combinations:
        generator = receiver_combinations
    elif args.scalar_uses:
        generator = scalar_uses
    elif args.index_uses:
        generator = index_uses
    materializing = args.materialize or args.materialize_simd or generator is not None

    src_path = Path(args.file).resolve()
    src = src_path.read_text(encoding="utf-8", errors="ignore")

    variants: list[tuple[str, str]] = []
    if materializing:
        variants.append(("baseline", src))
        if generator is not None:
            try:
                variants.extend(generator(src, args.va))
            except ValueError as error:
                ap.error(str(error))
        else:
            variants.extend(materialize_locals(src, simd=args.materialize_simd))
    elif args.order_lines:
        variants.append(("baseline", src))
        try:
            variants.extend(store_orders(src, args.order_lines))
        except ValueError as error:
            ap.error(str(error))
    else:
        for name, hdr, action in FLAG_PRESETS:
            variants.append((name, apply_directive(src, hdr, action)))
        if not args.flags_only:
            variants.extend(generate_local_decl_swaps(src))

    t0 = time.time()
    try:
        search = Search(src_path, args.va)
    except ValueError as error:
        ap.error(str(error))
    perm_root = ROOT / "build" / "wip" / "_perm_tmp"
    perm_root.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="p_", dir=str(perm_root)) as td:
        tmp_dir = Path(td)
        unique = {}
        for name, code in variants:
            unique.setdefault(code, name)
        tasks = [(name, code, tmp_dir) for code, name in unique.items()]
        if args.batch_bodies:
            tasks = search.shortlist(tasks, jobs=args.jobs, batch_size=args.batch_bodies)
            print(f"[auto_perm] Retained {len(tasks)} of {len(unique)} candidates for isolated compilation")
        tested = 0
        base = None
        valid = []
        protected = {}
        # Keep the baseline first. A target-only hit in a mixed unit cannot end the search.
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
            starts = range(0, len(tasks), args.jobs)
            if materializing:
                starts = itertools.chain((0,), range(1, len(tasks), args.jobs))
            for start in starts:
                stop = 1 if materializing and start == 0 else start + args.jobs
                results = list(ex.map(search.evaluate, tasks[start:stop]))
                tested += len(results)
                if start == 0:
                    base = results[0]
                    if base:
                        for va, errors in base["errors"].items():
                            if search.focus is None and errors == 0:
                                protected[va] = 0
                            elif search.focus is not None and va != search.focus:
                                protected[va] = errors
                for row in results:
                    if row is None or any(row["errors"][va] > n for va, n in protected.items()):
                        continue
                    if row["exact"] and not passes_gates(row["path"]):
                        continue
                    valid.append(row)
                    if row["exact"]:
                        break
                if valid and valid[-1]["exact"]:
                    break
                if materializing and base is None:
                    break
    valid.sort(key=lambda r: (not r["exact"], -r["pct"], r["size_delta"]))
    dt = time.time() - t0

    base_pct = base["pct"] if base else -1.0
    print(f"[auto_perm] Tested {tested} unique variants in {dt:.2f}s | Baseline: {base_pct:.2f}%")
    if not valid:
        raise SystemExit("No usable variants")
    for r in valid[:12]:
        tag = "EXACT!" if r["exact"] else f"DIFF {r['pct']:6.2f}%"
        if search.focus is not None and not r["exact"] and not r["errors"][search.focus]:
            tag = "Target only"
        delta = r["pct"] - base_pct if base_pct >= 0 else 0.0
        print(f"  {tag:8s} ({delta:+6.2f}%)  {r['compiled']:5d}/{r['target']:5d}B  {r['name']}")

    if valid and args.out and (valid[0]["exact"] or valid[0]["pct"] > base_pct):
        out_p = Path(args.out)
        out_p.parent.mkdir(parents=True, exist_ok=True)
        out_p.write_text(valid[0]["code"], encoding="utf-8")
        print(f"[auto_perm] Saved best variant ({valid[0]['name']}, {valid[0]['pct']:.2f}%) -> {out_p}")


if __name__ == "__main__":
    main()
