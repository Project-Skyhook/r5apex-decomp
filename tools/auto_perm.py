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


def _materialize_code(src: str, *, keep_annotations: bool = False, keep_intrin: bool = False) -> str:
    """Mask non-code and conditional preprocessor regions without moving offsets."""
    def blank(text):
        return re.sub(r"[^\n]", " ", text)

    def mask(match):
        if keep_annotations and re.fullmatch(r"// @decomp [^\n]*", match[0]):
            return match[0]
        if keep_intrin and match[0] == '"intrin.h"':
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
        intrin = keep_intrin and directive and _INTRIN_INCLUDE.fullmatch(line.rstrip("\n"))
        preserve = not (continued or depth) and (not directive or intrin)
        lines.append(line if preserve else blank(line))
        if directive and directive[1] == "endif":
            depth = max(depth - 1, 0)
        continued = bool(continued or directive) and line.rstrip().endswith("\\")
    return "".join(lines)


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


def _materialize_arg_candidates(src, target_va, option) -> tuple[int, str, list[_MaterializeArg]]:
    code = _materialize_code(src, keep_annotations=True, keep_intrin=True)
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
        return 0, "", []
    if re.search(r"\b(?:constexpr|consteval|volatile)\b", signature["head"]):
        return 0, "", []
    body_start = annotation_end + signature.end()
    signature_source = src[annotation_end:body_start]
    if re.search(r"(?m)^[ \t]*#|/\*|//|\\\r?\n", signature_source):
        return 0, "", []

    depth = 1
    for brace in re.finditer(r"[{}]", code[body_start:]):
        depth += 1 if brace[0] == "{" else -1
        if depth == 0:
            break
    if depth:
        return 0, "", []
    body_end = body_start + brace.start()
    if re.search(r"(?m)^[ \t]*#", src[body_start:body_end]):
        return 0, "", []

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
        rows = {}
        for d in directives:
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
    mode.add_argument("--materialize", action="store_true",
                      help="Test separate integer and pointer results for register allocation differences")
    mode.add_argument("--materialize-simd", action="store_true",
                      help="Test separate integer and pointer results via SIMD intrinsics")
    mode.add_argument("--materialize-args", action="store_true",
                      help="Test carry and SIMD transfers for annotated function arguments")
    mode.add_argument("--materialize-pairs", action="store_true",
                      help="Test up to 24 carry and SIMD combinations for pairs of annotated function arguments")
    mode.add_argument("--materialize-late-args", action="store_true",
                      help="Test carry and SIMD transfers near later uses of annotated function arguments")
    mode.add_argument("--order-lines", metavar="FIRST-LAST",
                      help="Only reorder 2-6 adjacent stores you have checked for independence")
    ap.add_argument("--jobs", "-j", type=int, default=8, help="Parallel compile workers (default 8)")
    ap.add_argument("--out", help="Optional path to write best winning variant")
    args = ap.parse_args()
    generator = None
    if args.materialize_args:
        generator = materialize_args
    elif args.materialize_pairs:
        generator = materialize_pairs
    elif args.materialize_late_args:
        generator = materialize_late_args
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
