"""Optional typed edits for search_drafts. MSVC remains the scoring compiler."""
from functools import lru_cache
from itertools import combinations, islice
import os
import re
import sys

import verify_match as vm


@lru_cache(maxsize=1)
def parser():
    local = vm.ROOT / "build/ast_deps"
    if local.is_dir():
        sys.path.insert(0, str(local))
    try:
        from clang import cindex as ci
        index = ci.Index.create()
    except (ImportError, OSError) as error:
        raise RuntimeError("Install libclang==18.1.1 into build/ast_deps for --mode ast") from error
    cl = vm.find_msvc_cl(None)[0]
    includes = [vm.ROOT / "src" / folder for folder in ("", "common", "public")]
    if cl and (sdk := vm.portable_include(cl)):
        includes.extend(sdk.split(os.pathsep))
    args = ["-x", "c++", "-std=c++14", "-target", "x86_64-pc-windows-msvc",
            "-fms-extensions", "-fms-compatibility", "-fms-compatibility-version=19.13",
            # The SDK's cast-based offsetof fails Clang's constant expression checks.
            "-D_CRT_USE_BUILTIN_OFFSETOF", "-D_HAS_EXCEPTIONS=0", "-DNDEBUG", "-w",
            *("-I" + str(p) for p in includes)]
    return ci, index, args


def plain_integer(t):
    t = t.get_canonical()
    return not t.is_volatile_qualified() and t.kind.name in {
        "CHAR_S", "CHAR_U", "SCHAR", "UCHAR", "SHORT", "USHORT", "INT", "UINT",
        "LONG", "ULONG", "LONGLONG", "ULONGLONG", "BOOL"}


def unwrap(node):
    while node.kind.name == "UNEXPOSED_EXPR":
        children = list(node.get_children())
        if len(children) != 1:
            break
        node = children[0]
    return node


def simple_store(node, data):
    """Require a direct integer field and a by-value parameter or literal."""
    if node.kind.name != "BINARY_OPERATOR":
        return
    start, end = node.extent.start.offset, node.extent.end.offset
    match = re.fullmatch(rb"(\w+)\s*->\s*(\w+)\s*=\s*(\w+);", data[start:end+1])
    if not match:
        return
    children = list(node.get_children())
    if len(children) != 2:
        return
    field, rhs = children[0], unwrap(children[1])
    if field.kind.name != "MEMBER_REF_EXPR" or not plain_integer(field.type):
        return
    decl = field.referenced
    if not decl or decl.kind.name != "FIELD_DECL" or decl.is_bitfield():
        return
    owner = decl.semantic_parent
    if owner.kind.name not in ("STRUCT_DECL", "CLASS_DECL"):
        return
    base = next(field.get_children(), None)
    if not base:
        return
    base = unwrap(base)
    if base.kind.name != "DECL_REF_EXPR" or not base.referenced:
        return
    pointer = base.referenced.type.get_canonical()
    if (pointer.kind.name != "POINTER" or pointer.is_volatile_qualified()
            or pointer.get_pointee().is_volatile_qualified()
            or pointer.get_pointee().get_declaration() != owner):
        return
    if (base.spelling.encode(), decl.spelling.encode()) != match.groups()[:2]:
        return
    if rhs.kind.name == "DECL_REF_EXPR":
        param = rhs.referenced
        if (not param or param.kind.name != "PARM_DECL" or not plain_integer(param.type)
                or param.spelling.encode() != match[3]):
            return
    elif rhs.kind.name != "INTEGER_LITERAL" or not match[3].isdigit():
        return
    return base.referenced, decl, start, end + 1


def scalar(t):
    t = t.get_canonical()
    return plain_integer(t) or (not t.is_volatile_qualified() and t.kind.name in ("FLOAT", "DOUBLE"))


def read_group(statement, data):
    """Allow only one scalar declaration with unconditional arithmetic reads."""
    if statement.kind.name != "DECL_STMT":
        return None
    decls = list(statement.get_children())
    if len(decls) != 1 or decls[0].kind.name != "VAR_DECL" or not scalar(decls[0].type):
        return None
    start = statement.extent.start.offset
    raw = data[start:statement.extent.end.offset]
    if raw.count(b"=") != 1 or re.search(rb"[#?&|]|[+*/%-]=|\+\+|--|//|/\*|\b(static|thread_local|extern|constexpr)\b", raw):
        return None
    reads = []
    for expr in decls[0].walk_preorder():
        if expr.kind.name not in {
                "VAR_DECL", "TYPE_REF", "UNEXPOSED_EXPR", "CXX_STATIC_CAST_EXPR", "PAREN_EXPR",
                "BINARY_OPERATOR", "DECL_REF_EXPR", "MEMBER_REF_EXPR", "INTEGER_LITERAL", "FLOATING_LITERAL"}:
            return None
        if expr.type.get_canonical().is_volatile_qualified():
            return None
        if expr.kind.name != "MEMBER_REF_EXPR":
            continue
        field = expr.referenced
        base = next(expr.get_children(), None)
        if not base or not field or field.kind.name != "FIELD_DECL" or field.is_bitfield() or not scalar(expr.type):
            return None
        ref = unwrap(base)
        param = ref.referenced
        if ref.kind.name != "DECL_REF_EXPR" or not param or param.kind.name != "PARM_DECL":
            return None
        pointer = param.type.get_canonical()
        if pointer.kind.name != "POINTER" or pointer.get_pointee().is_volatile_qualified():
            return None
        a, b = expr.extent.start.offset, expr.extent.end.offset
        if data[a:b] != (ref.spelling + "->" + field.spelling).encode():
            return None
        reads.append((a, b, field.spelling))
    return reads


def capture_fields(block, data):
    seen = {}
    for stmt in block.get_children():
        reads = read_group(stmt, data)
        if reads is None:
            seen.clear()
            continue
        for a, b, field in reads:
            key = data[a:b]
            start = stmt.extent.start.offset
            if key not in seen:
                seen[key] = start, []
            first, spans = seen[key]
            spans.append((a, b))
            if len(spans) < 2:
                continue
            local = (field + "Value").encode()
            indent = data[data.rfind(b"\n", 0, first)+1:first]
            if local in data or indent.strip() or not first <= spans[0][0]:
                continue
            edited = data
            for left, right in reversed(spans):
                edited = edited[:left] + local + edited[right:]
            line = b"const auto " + local + b" = " + key + b";\n" + indent
            yield f"ast_capture_{a}", (edited[:first] + line + edited[first:]).decode("utf-8")


def widened_indices(block, data):
    """Capture a repeated, immutable integer subscript before its first statement."""
    hits = {}
    for statement in block.get_children():
        first = statement.extent.start.offset
        for subscript in statement.walk_preorder():
            if subscript.kind.name != "ARRAY_SUBSCRIPT_EXPR":
                continue
            operands = list(subscript.get_children())
            if len(operands) != 2:
                continue
            ref = unwrap(operands[1])
            if ref.kind.name != "DECL_REF_EXPR" or not ref.referenced:
                continue
            decl = ref.referenced
            if decl.kind.name not in ("VAR_DECL", "PARM_DECL"):
                continue
            t = decl.type.get_canonical()
            if not plain_integer(t) or not t.is_const_qualified() or not 0 < t.get_size() <= 4:
                continue
            if not decl.location.file or decl.location.file.name != "draft.cpp" or decl.extent.end.offset >= first:
                continue
            if decl.kind.name == "VAR_DECL" and decl.storage_class.name != "NONE":
                continue
            start, end = ref.extent.start.offset, ref.extent.end.offset
            if data[start:end] != decl.spelling.encode() or data[start-1:end+1] != b"[" + data[start:end] + b"]":
                continue
            hits.setdefault(decl.location.offset, (first, decl, set()))[2].add((start, end))
    for first, decl, spans in hits.values():
        if len(spans) < 2:
            continue
        name = decl.spelling.encode()
        local = name + b"Wide"
        indent = data[data.rfind(b"\n", 0, first)+1:first]
        # Never cross a label or a nested function boundary. Require a direct
        # declaration in this block for locals to keep the scope unambiguous.
        if (local in data or indent.strip() or re.search(rb"\b(?:goto|case|default)\b|#|\]\s*\(",
                data[block.extent.start.offset:block.extent.end.offset])):
            continue
        if decl.kind.name == "VAR_DECL" and not any(
                s.kind.name == "DECL_STMT" and any(c == decl for c in s.get_children())
                for s in block.get_children()):
            continue
        kind = decl.type.get_canonical().kind.name
        width = b"size_t" if kind in {"UINT", "ULONG", "USHORT", "UCHAR", "CHAR_U"} else b"ptrdiff_t"
        text = data
        for start, end in sorted(spans, reverse=True):
            text = text[:start] + local + text[end:]
        line = b"const " + width + b" " + local + b" = static_cast<" + width + b">(" + name + b");\n" + indent
        yield f"ast_index_{first}_{decl.spelling}", (text[:first] + line + text[first:]).decode("utf-8")


def index_edits(source, *, parse=None):
    names = re.findall(r"\[(\w+)\]", source)
    if any(not n.isdigit() and names.count(n) > 1 for n in set(names)):
        yield from edits(source, indices_only=True, parse=parse)


def field_edits(source, *, parse=None):
    """Stage a pointer field immediately before a subscript or another member access."""
    if re.search(r"(?:->|\.)\s*\w+\s*(?:->|\[)", source):
        yield from edits(source, fields_only=True, parse=parse)


def helper_field_edits(source, *, parse=None):
    """Stage pointer members used by a draft's internal helpers, including templates."""
    if not re.search(r"(?:->|\.)\s*\w+\s*(?:->|\[)", source):
        return
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1 or not directives[0].get("symbol"):
        return
    data = source.encode()
    for fn in (parse or parse_functions)(data, templates=True):
        if fn.linkage.name == "INTERNAL" and fn.spelling != directives[0]["symbol"]:
            yield from _stage_fields(fn, data, skip_volatile=True)


def table_edits(source, *, parse=None):
    """Try the base address of a global table at individual indexing sites."""
    if "[" in source:
        yield from islice(edits(source, tables_only=True, parse=parse), 40)


def _stage_fields(function, data, *, tables=False, skip_volatile=False):
    include = b'#include "tier0/pointer_bits.h"\n'
    if include in data:
        include = b""
    if re.search(rb"(?m)^\s*#\s*define\s+(?:PointerOps|ThroughCarry|ThroughSimd)\b", data):
        return
    seen = set()
    for expression in function.walk_preorder():
        kind = expression.kind.name
        if kind not in ("ARRAY_SUBSCRIPT_EXPR", "MEMBER_REF_EXPR"):
            continue
        operand = next(expression.get_children(), None)
        if not operand:
            continue
        field = unwrap(operand)
        if not field.referenced:
            continue
        start, end = field.extent.start.offset, field.extent.end.offset
        text = data[start:end]
        t = field.type.get_canonical()
        if tables:
            if kind != "ARRAY_SUBSCRIPT_EXPR" or field.kind.name != "DECL_REF_EXPR":
                continue
            decl = field.referenced
            if (decl.kind.name != "VAR_DECL" or decl.linkage.name not in ("EXTERNAL", "INTERNAL")
                    or t.kind.name not in ("CONSTANTARRAY", "INCOMPLETEARRAY", "POINTER")
                    or t.is_volatile_qualified()):
                continue
            path = re.fullmatch(rb"(?:::)?(?:\w+::)*(\w+)", text)
        else:
            # Restrict edits to simple paths rooted in a variable, never calls.
            if field.kind.name != "MEMBER_REF_EXPR" or field.referenced.kind.name != "FIELD_DECL":
                continue
            if t.kind.name not in ("POINTER", "CONSTANTARRAY"):
                continue
            path = re.fullmatch(rb"\w+(?:(?:->|\.)\w+)*(?:->|\.)(\w+)", text)
        suffix = b"[" if kind == "ARRAY_SUBSCRIPT_EXPR" else b"->"
        if (not path or path[1] != field.spelling.encode()
                or not data[end:].lstrip().startswith(suffix) or (start, end) in seen):
            continue
        if any(child.kind.name == "CALL_EXPR" or (skip_volatile and child.type.is_volatile_qualified())
               for child in field.walk_preorder()):
            continue
        seen.add((start, end))
        for method in ("ThroughCarry", "ThroughSimd"):
            replacement = b"PointerOps::" + method.encode() + b"(" + text + b")"
            prefix = "table" if tables else "field"
            yield f"{prefix}_{start}_{method}", (include + data[:start] + replacement + data[end:]).decode()
        if len(seen) >= 20:
            return


def call_edits(source, *, parse=None):
    """Try moving a pointer into a register at its call site, singly or in pairs."""
    yield from edits(source, calls_only=True, parse=parse)


def _stage_calls(function, data):
    if re.search(rb"(?m)^\s*#\s*define\s+(?:PointerOps|ThroughCarry|ThroughSimd)\b", data):
        return
    include = b'#include "tier0/pointer_bits.h"\n'
    if include in data:
        include = b""
    count = 0
    for call in function.walk_preorder():
        if call.kind.name != "CALL_EXPR" or not call.referenced:
            continue
        callee = call.referenced
        if (callee.kind.name != "FUNCTION_DECL" or callee.spelling.startswith("operator")
                or callee.spelling in ("ThroughCarry", "ThroughSimd")):
            continue
        sites = []
        for param, arg in zip(callee.get_arguments(), call.get_arguments()):
            if param.type.get_canonical().kind.name != "POINTER":
                continue
            value = unwrap(arg)
            if value.type.get_canonical().kind.name != "POINTER":
                continue
            start, end = value.extent.start.offset, value.extent.end.offset
            if not (call.extent.start.offset < start < end < call.extent.end.offset):
                continue
            if not re.fullmatch(rb"&?\w+(?:(?:->|\.)\w+)*", data[start:end]):
                continue
            if any(node.kind.name == "CALL_EXPR" for node in value.walk_preorder()):
                continue
            if not sites or start >= sites[-1][1]:
                sites.append((start, end))
        groups = [(site,) for site in sites] + list(zip(sites, sites[1:]))
        for group in groups:
            for method in ("ThroughSimd", "ThroughCarry"):
                variant = data
                for start, end in reversed(group):
                    expr = b"PointerOps::" + method.encode() + b"(" + data[start:end] + b")"
                    variant = variant[:start] + expr + variant[end:]
                offsets = "_".join(str(start) for start, _ in group)
                yield f"call_{offsets}_{method}", (include + variant).decode()
            count += 1
            if count >= 20:
                return


def handle_edits(source, *, parse=None):
    """Stage handle reads in the target function and its local lookup helpers."""
    if re.search(r">>\s*(?:16|0x10)\b", source):
        yield from islice(edits(source, handles_only=True, parse=parse), 40)


def _stage_handles(function, data):
    include = b'#include "tier0/index_bits.h"\n'
    if include in data:
        include = b""
    if re.search(rb"(?m)^\s*#\s*define\s+(?:IndexOps|ThroughCarry|ThroughSimd)\b", data):
        return
    # Keep the three uses of the same unsigned value distinct. A transfer on
    # the invalid-handle test need not extend the lifetime of the serial.
    uses = {}
    for expr in function.walk_preorder():
        if expr.kind.name != "DECL_REF_EXPR" or not expr.referenced:
            continue
        decl = expr.referenced
        if decl.kind.name not in ("PARM_DECL", "VAR_DECL") or decl.semantic_parent != function:
            continue
        t = expr.type.get_canonical()
        if t.kind.name != "UINT" or t.is_volatile_qualified():
            continue
        a, b = expr.extent.start.offset, expr.extent.end.offset
        if data[a:b] != decl.spelling.encode() or a < function.extent.start.offset:
            continue
        before, after = data[max(0, a - 48):a], data[b:b + 36]
        serial = re.match(rb"\s*>>\s*(?:16|0x10)[uU]?\b", after)
        if not (serial or re.match(rb"\s*(?:==|!=)\s*(?:~0|0x[fF]{8}|-1)[uU]?\b", after)
                or re.match(rb"\s*&\s*(?:65535|0x[fF]{4})[uU]?\b", after)
                or re.search(rb"\b(?:u16|uint16_t|static_cast<(?:u16|unsigned short)>)\s*\(\s*$", before)):
            continue
        uses.setdefault(decl.hash, {})[(a, b)] = bool(serial)
    for sites in uses.values():
        if not any(sites.values()) or all(sites.values()) or len(sites) > 8:
            continue
        for width in (1, 2):
            for group in combinations(sorted(sites), width):
                for method in ("ThroughSimd", "ThroughCarry"):
                    variant = data
                    for a, b in reversed(group):
                        expr = b"IndexOps::" + method.encode() + b"(" + data[a:b] + b")"
                        variant = variant[:a] + expr + variant[b:]
                    offsets = "_".join(str(start) for start, _ in group)
                    yield f"handle_{offsets}_{method}", (include + variant).decode()


def _sum_steps(statement, data):
    """Split a left-associated float sum only at its original addition nodes."""
    if statement.kind.name != "DECL_STMT":
        return
    start, stop = statement.extent.start.offset, statement.extent.end.offset
    raw = data[start:stop]
    match = re.fullmatch(rb"(const\s+)?(float|f32|vec_t)\s+(\w+)\s*=\s*([^;]+);", raw)
    if not match or b"+" not in raw or re.search(rb"#|//|/\*|\+\+|--|[?=]", match[4]):
        return
    decls = list(statement.get_children())
    if len(decls) != 1 or decls[0].spelling.encode() != match[3]:
        return
    decl = decls[0]
    if decl.type.get_canonical().kind.name != "FLOAT":
        return
    for node in decl.walk_preorder():
        if node.kind.name not in {
                "VAR_DECL", "TYPE_REF", "UNEXPOSED_EXPR", "BINARY_OPERATOR", "PAREN_EXPR",
                "DECL_REF_EXPR", "MEMBER_REF_EXPR", "FLOATING_LITERAL", "INTEGER_LITERAL",
                "ARRAY_SUBSCRIPT_EXPR", "CXX_STATIC_CAST_EXPR"}:
            return
        if node.type.get_canonical().is_volatile_qualified():
            return
        if node.kind.name == "DECL_REF_EXPR" and node.referenced and node.referenced == decl:
            return
    expr = list(decl.get_children())[-1]
    terms = []
    while expr.kind.name == "BINARY_OPERATOR" and expr.type.get_canonical().kind.name == "FLOAT":
        left, right = expr.get_children()
        a, b = left.extent.end.offset, right.extent.start.offset
        if data[a:b].strip() != b"+" or unwrap(left).type.get_canonical().kind.name != "FLOAT":
            break
        terms.append(data[b:right.extent.end.offset])
        expr = left
    if not terms or expr.extent.start.offset != start + match.start(4):
        return
    name = match[3]
    if match[1]:
        name += b"Sum"
        if re.search(rb"\b" + name + rb"\b", data):
            return
    indent = re.match(rb"[ \t]*", data[data.rfind(b"\n", 0, start) + 1:start])[0]
    lines = [match[2] + b" " + name + b" = " + data[expr.extent.start.offset:expr.extent.end.offset] + b";"]
    lines.extend(name + b" += " + term + b";" for term in reversed(terms))
    if match[1]:
        lines.append(raw[:match.start(4)] + name + b";")
    return start, stop, (b"\n" + indent).join(lines)


def sum_edits(source, *, parse=None):
    """Try incremental accumulation without reordering operands or changing const uses."""
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1 or "+" not in source:
        return
    data = source.encode()
    for fn in (parse or parse_functions)(data):
        if fn.spelling != directives[0].get("symbol") and fn.linkage.name != "INTERNAL":
            continue
        for block in fn.walk_preorder():
            if block.kind.name != "COMPOUND_STMT":
                continue
            for statement in block.get_children():
                steps = _sum_steps(statement, data)
                if steps:
                    start, stop, replacement = steps
                    yield f"sum_{start}", (data[:start] + replacement + data[stop:]).decode()


def _float_field_reads(fn, data):
    for node in fn.walk_preorder():
        if node.kind.name != "UNEXPOSED_EXPR" or node.type.get_canonical().kind.name != "FLOAT":
            continue
        field = unwrap(node)
        if field.kind.name != "MEMBER_REF_EXPR" or field.type.get_canonical().kind.name != "FLOAT":
            continue
        if not field.referenced or field.referenced.kind.name != "FIELD_DECL":
            continue
        start, end = field.extent.start.offset, field.extent.end.offset
        name = data[start:end]
        if not re.fullmatch(rb"\w+(?:(?:->|\.)\w+)+", name):
            continue
        if re.split(rb"\.|->", name)[-1] != field.spelling.encode():
            continue
        if any(n.type.get_canonical().is_volatile_qualified() or n.kind.name == "CALL_EXPR"
               for n in field.walk_preorder()):
            continue
        if re.search(rb"_mm_set_ss\s*\(\s*$", data[max(0, start - 60):start]):
            continue
        yield start, end


def _repeated_float_reads(fn, data):
    """Group local scalar reads by declaration, including shadowed names."""
    groups = {}
    for node in fn.walk_preorder():
        if node.kind.name != "UNEXPOSED_EXPR" or node.type.get_canonical().kind.name != "FLOAT":
            continue
        value = unwrap(node)
        if value.kind.name != "DECL_REF_EXPR":
            continue
        decl = value.referenced
        if not decl or decl.kind.name not in ("VAR_DECL", "PARM_DECL"):
            continue
        if decl.semantic_parent != fn:
            continue
        scalar = decl.type.get_canonical()
        if scalar.kind.name != "FLOAT" or scalar.is_volatile_qualified():
            continue
        start, end = value.extent.start.offset, value.extent.end.offset
        if data[start:end] != decl.spelling.encode() or not decl.spelling:
            continue
        if re.search(rb"_mm_set_ss\s*\(\s*$", data[max(0, start - 60):start]):
            continue
        groups.setdefault(decl.location.offset, set()).add((start, end))
    for sites in groups.values():
        if 2 <= len(sites) <= 8:
            yield tuple(sorted(sites))


def component_edits(source, *, parse=None):
    """Stage a float member, adjacent coordinates, or repeated field or local reads."""
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1 or re.search(r"(?m)^\s*#\s*define\s+_mm_", source):
        return
    data = source.encode()
    include = b"#include <xmmintrin.h>\n"
    if re.search(rb"(?m)^#include <(?:intrin|[ex]mmintrin)\.h>", data):
        include = b""
    for fn in (parse or parse_functions)(data):
        if fn.spelling != directives[0].get("symbol") and fn.linkage.name != "INTERNAL":
            continue
        reads = sorted(set(_float_field_reads(fn, data)))
        if len(reads) > 24:
            reads = []
        repeated = {}
        groups = [(site,) for site in reads]
        for site in reads:
            start, end = site
            repeated.setdefault(data[start:end], []).append(site)
        groups.extend(tuple(sites) for sites in repeated.values() if len(sites) > 1)
        for (a, b), (c, d) in zip(reads, reads[1:]):
            if b <= c and re.split(rb"\.|->", data[a:b])[:-1] == re.split(rb"\.|->", data[c:d])[:-1]:
                groups.append(((a, b), (c, d)))
        groups.extend(_repeated_float_reads(fn, data))
        for group in dict.fromkeys(groups):
            for kind in ("set", "load"):
                result = data
                for a, b in reversed(group):
                    value = data[a:b]
                    if kind == "set":
                        expr = b"_mm_set_ss(" + value + b")"
                    else:
                        expr = b"_mm_move_ss(_mm_setzero_ps(), _mm_load_ss(&" + value + b"))"
                    result = result[:a] + b"_mm_cvtss_f32(" + expr + b")" + result[b:]
                offsets = "_".join(str(a) for a, _ in group)
                yield f"component_{kind}_{offsets}", (include + result).decode()


def alignment_edits(source, *, parse=None):
    """Test 16-byte stack alignment for aggregate locals without changing their types."""
    entries = vm.parse_source_directives(source)[3]
    if len(entries) != 1 or not entries[0].get("symbol"):
        return
    data = source.encode()
    sites = set()
    for fn in (parse or parse_functions)(data):
        if fn.spelling != entries[0]["symbol"] and fn.linkage.name != "INTERNAL":
            continue
        for block in fn.walk_preorder():
            if block.kind.name != "COMPOUND_STMT":
                continue
            for stmt in block.get_children():
                if stmt.kind.name != "DECL_STMT":
                    continue
                children = list(stmt.get_children())
                if len(children) != 1 or children[0].kind.name != "VAR_DECL":
                    continue
                var = children[0]
                if var.storage_class.name not in ("AUTO", "NONE") or not var.spelling:
                    continue
                ty = var.type.get_canonical()
                if ty.kind.name not in ("RECORD", "CONSTANTARRAY") or ty.is_volatile_qualified():
                    continue
                if not 0 < ty.get_align() < 16 or ty.get_size() < 12:
                    continue
                a, b = stmt.extent.start.offset, stmt.extent.end.offset
                text = data[a:b]
                if not re.match(rb"[a-zA-Z_]", text) or re.search(
                        rb"\b(?:alignas|__declspec|__attribute__|static|thread_local|register|extern)\b", text):
                    continue
                # A macro may spell the variable outside the declaration range.
                pos = var.location.offset
                if not a <= pos < b or not data.startswith(var.spelling.encode(), pos, b):
                    continue
                sites.add(a)
    offsets = sorted(sites)[:16]
    for pos in offsets:
        yield f"align16_{pos}", (data[:pos] + b"alignas(16) " + data[pos:]).decode()
    if 1 < len(sites) <= 16:
        for pos in reversed(offsets):
            data = data[:pos] + b"alignas(16) " + data[pos:]
        yield "align16_all", data.decode()


def float_edits(source, *, parse=None):
    """Try explicit grouping and scalar SSE for a single float operation."""
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1 or not directives[0].get("symbol"):
        return
    data = source.encode()
    if re.search(rb"(?m)^\s*#\s*define\s+_mm_", data):
        return
    include = b"#include <xmmintrin.h>\n"
    if re.search(rb"(?m)^#include <(?:intrin|[ex]mmintrin)\.h>", data):
        include = b""
    operators = {b"*": b"mul", b"/": b"div", b"+": b"add", b"-": b"sub"}
    count = 0
    for fn in (parse or parse_functions)(data):
        if fn.spelling != directives[0]["symbol"] and fn.linkage.name != "INTERNAL":
            continue
        for node in fn.walk_preorder():
            if node.kind.name != "BINARY_OPERATOR" or node.type.get_canonical().kind.name != "FLOAT":
                continue
            operands = list(node.get_children())
            if len(operands) != 2:
                continue
            left, right = operands
            a, b = left.extent.start.offset, left.extent.end.offset
            c, d = right.extent.start.offset, right.extent.end.offset
            if not a < b < c < d or a != node.extent.start.offset or d != node.extent.end.offset:
                continue
            op = operators.get(data[b:c].strip())
            if not op or re.search(rb"\+\+|--|(?<![=<>!])=(?!=)|#|//|/\*", data[a:d]):
                continue
            if any(x.kind.name in ("CALL_EXPR", "COMPOUND_ASSIGNMENT_OPERATOR") or
                   x.type.is_volatile_qualified() for x in node.walk_preorder()):
                continue
            # An extra pair of parentheses can affect MSVC even for x * x.
            # Preserve operand order, including the order of NaN propagation.
            yield f"fp_group_{a}_{d}", (data[:a] + b"(" + data[a:d] + b")" + data[d:]).decode()
            expr = b"_mm_cvtss_f32(_mm_%s_ss(_mm_set_ss(%s), _mm_set_ss(%s)))" % (
                op, data[a:b], data[c:d])
            yield f"fp_ss_{a}_{d}", (include + data[:a] + expr + data[d:]).decode()
            count += 1
            if count >= 24:
                return


def guard_edits(source, *, parse=None):
    """Stage one pointer or 32-bit integer at a truth test or comparison with zero."""
    yield from _value_edits(source, parse, _guard_inputs, "guard")


def arithmetic_edits(source, *, parse=None):
    """Stage a single pointer or integer operand of a built-in operation."""
    yield from _value_edits(source, parse, _arithmetic_inputs, "arithmetic", limit=20)


def read_edits(source, *, parse=None):
    """Try one integer or pointer load, including initializers and return values."""
    yield from _value_edits(source, parse, _read_inputs, "read", limit=20)


_DEFAULT_KINDS = ("INT", "UINT", "POINTER")
_SIZED_KINDS = ("UCHAR", "SCHAR", "CHAR_S", "CHAR_U", "SHORT", "USHORT", "LONGLONG", "ULONGLONG")


def size_edits(source, *, parse=None):
    """Try integer loads of 8, 16 or 64 bits without changing their signedness."""
    yield from _value_edits(source, parse, _sized_inputs, "size", limit=20, kinds=_SIZED_KINDS)


def _sized_inputs(fn, data):
    # Narrow integer operands may be promoted to int before the expression is evaluated.
    yield from _read_inputs(fn, data, _SIZED_KINDS + ("INT", "UINT"))


def element_edits(source, *, parse=None):
    """Stage a scalar read through a pointer or a built-in array subscript."""
    yield from _value_edits(source, parse, _element_inputs, "elem", limit=18,
                            kinds=_DEFAULT_KINDS + _SIZED_KINDS)


def pointer_result_edits(source, *, parse=None):
    """Stage array decay, pointer arithmetic or the address of an element."""
    yield from _value_edits(source, parse, _pointer_results, "addr", limit=16)


def _pointer_results(fn, data):
    for node in fn.walk_preorder():
        if node.type.get_canonical().kind.name != "POINTER":
            continue
        a, b = node.extent.start.offset, node.extent.end.offset
        text = data[a:b]
        if not 0 < b - a <= 125 or re.search(rb"\+\+|--|[=;#{}?,]|\b(?:volatile|Through\w*)\b", text):
            continue
        if node.kind.name == "UNARY_OPERATOR":
            if not text.startswith(b"&") or b"[" not in text:
                continue
        elif node.kind.name == "BINARY_OPERATOR":
            children = list(node.get_children())
            if len(children) != 2:
                continue
            left, right = children
            if data[left.extent.end.offset:right.extent.start.offset].strip() not in (b"+", b"-"):
                continue
        elif node.kind.name == "UNEXPOSED_EXPR":
            # Only move array expressions that already decay to a pointer here.
            ref = node.referenced
            if not ref or ref.kind.name not in ("FIELD_DECL", "VAR_DECL"):
                continue
            if "ARRAY" not in ref.type.get_canonical().kind.name:
                continue
            if not re.fullmatch(rb"(?:\w+(?:\.|->))*\w+", text):
                continue
        else:
            continue
        if re.search(rb"\bThrough\w*\s*\(\s*$", data[max(0, a - 64):a]):
            continue
        if not any(c.type.is_volatile_qualified() for c in node.walk_preorder()):
            yield node


def literal_edits(source, *, parse=None):
    """Stage nonzero 32-bit integer literals passed by value to a function."""
    yield from _value_edits(source, parse, _literal_arguments, "literal", limit=12,
                            kinds=("INT", "UINT"))


def _literal_arguments(fn, data):
    for call in fn.walk_preorder():
        if call.kind.name != "CALL_EXPR" or not call.referenced:
            continue
        callee = call.referenced
        if callee.kind.name not in ("FUNCTION_DECL", "CXX_METHOD"):
            continue
        if callee.spelling.startswith(("_", "operator", "Through")):
            continue
        params = list(callee.get_arguments())
        for i, arg in enumerate(call.get_arguments()):
            if arg.kind.name != "INTEGER_LITERAL":
                continue
            if i < len(params) and params[i].type.get_canonical().kind.name not in ("INT", "UINT"):
                continue
            a, b = arg.extent.start.offset, arg.extent.end.offset
            if not call.extent.start.offset <= a < b <= call.extent.end.offset:
                continue
            # Zero can be a null pointer constant. Keep macro spellings intact.
            if re.fullmatch(rb"(?:[1-9][0-9]*|0[xX][1-9a-fA-F][0-9a-fA-F]*)[uU]?", data[a:b]):
                yield arg


def address_edits(source, *, parse=None):
    """Stage a built-in address-of operation on a local or a field."""
    yield from _value_edits(source, parse, _addresses, "addr", limit=20)


def _addresses(fn, data):
    for node in fn.walk_preorder():
        if node.kind.name != "UNARY_OPERATOR" or node.type.get_canonical().kind.name != "POINTER":
            continue
        a, b = node.extent.start.offset, node.extent.end.offset
        if not re.fullmatch(rb"&\s*(?:\w+(?:\.|->))*\w+", data[a:b]):
            continue
        if re.search(rb"\bThrough\w*\s*\(\s*$", data[max(0, a - 64):a]):
            continue
        operand = next(node.get_children(), None)
        if not operand or not operand.referenced or operand.referenced.kind.name not in (
                "VAR_DECL", "PARM_DECL", "FIELD_DECL"):
            continue
        if not any(c.type.is_volatile_qualified() for c in node.walk_preorder()):
            yield node


def call_result_edits(source, *, parse=None):
    """Move a single scalar or pointer call result without repeating the call."""
    yield from _value_edits(source, parse, _call_results, "ret", limit=14,
                            kinds=_DEFAULT_KINDS + _SIZED_KINDS)


def _call_results(fn, data):
    # Only consider direct calls that supply a value to another expression.
    for node in fn.walk_preorder():
        if node.kind.name != "CALL_EXPR" or not node.referenced:
            continue
        callee = node.referenced
        if callee.kind.name not in ("FUNCTION_DECL", "CXX_METHOD"):
            continue
        if not callee.spelling or callee.spelling.startswith(("_", "operator", "Through")):
            continue
        if callee.result_type.get_canonical().kind.name not in _DEFAULT_KINDS + _SIZED_KINDS:
            continue
        a, b = node.extent.start.offset, node.extent.end.offset
        text = data[a:b]
        if not 0 < b - a <= 132 or not text.endswith(b")") or callee.spelling.encode() not in text:
            continue
        if re.search(rb"\+\+|--|[;#{}=]|\b(?:volatile|Through\w*)\b", text):
            continue
        prefix = data[max(0, a - 64):a].rstrip()
        if re.search(rb"\bThrough(?:Simd|Carry)\s*\($", prefix):
            continue
        if data[b:].lstrip().startswith(b";") and not re.search(rb"(?:\breturn|[=+*/&|^-])$", prefix):
            continue
        if any(c.type.is_volatile_qualified() or (c != node and c.kind.name == "CALL_EXPR")
               for c in node.walk_preorder()):
            continue
        yield node


def result_edits(source, *, parse=None):
    """Stage the result of a built-in operation or a scalar conversion."""
    yield from _value_edits(source, parse, _results, "result", limit=24,
                            kinds=_DEFAULT_KINDS + _SIZED_KINDS)


def _results(fn, data):
    for node in fn.walk_preorder():
        kind = node.kind.name
        a, b = node.extent.start.offset, node.extent.end.offset
        if kind == "BINARY_OPERATOR":
            args = list(node.get_children())
            if len(args) != 2:
                continue
            left, right = args
            if left.extent.start.offset != a or right.extent.end.offset != b:
                continue
            op = data[left.extent.end.offset:right.extent.start.offset].strip()
            if op not in (b"+", b"-", b"*", b"/", b"%", b">>", b"<<", b"&", b"|", b"^"):
                continue
        elif kind in ("CSTYLE_CAST_EXPR", "CXX_STATIC_CAST_EXPR",
                      "CXX_REINTERPRET_CAST_EXPR", "CXX_FUNCTIONAL_CAST_EXPR"):
            # A cast to a reference may designate writable storage.
            if b"&" in data[a:b]:
                continue
        else:
            continue
        if not 0 < b - a <= 128 or re.search(rb"\+\+|--|[=;#{}?,]|\b(?:volatile|Through\w*)\b", data[a:b]):
            continue
        if re.search(rb"\b(?:ThroughSimd|ThroughCarry)\s*\(\s*$", data[max(0, a - 48):a]):
            continue
        nodes = list(node.walk_preorder())
        if any(child.type.is_volatile_qualified() for child in nodes):
            continue
        if any(child.kind.name == "DECL_REF_EXPR" for child in nodes):
            yield node


def _element_inputs(fn, data):
    for node in fn.walk_preorder():
        if node.kind.name != "UNEXPOSED_EXPR":
            continue
        value = unwrap(node)
        a, b = value.extent.start.offset, value.extent.end.offset
        if value.kind.name == "UNARY_OPERATOR":
            if data[a:a + 1] != b"*":
                continue
        elif value.kind.name != "ARRAY_SUBSCRIPT_EXPR":
            continue
        if re.match(rb"\s*(?:->|\.|\[|\+\+|--|=(?!=))", data[b:b + 32]):
            continue
        if re.search(rb"\b(?:ThroughSimd|ThroughCarry)\s*\(\s*$", data[max(0, a - 48):a]):
            continue
        if b - a > 120 or re.search(rb"\+\+|--|[=;{},#]|\bvolatile\b", data[a:b]):
            continue
        if any(child.type.is_volatile_qualified() for child in value.walk_preorder()):
            continue
        yield value


def _read_inputs(fn, data, kinds=_DEFAULT_KINDS):
    for node in fn.walk_preorder():
        if node.kind.name != "UNEXPOSED_EXPR":
            continue
        if node.type.get_canonical().kind.name not in kinds:
            continue
        value = unwrap(node)
        a, b = value.extent.start.offset, value.extent.end.offset
        # Avoid receiver and comparison trials already covered by other modes.
        if re.match(rb"\s*(?:->|\.|\[|==|!=|<=|>=|<[^<]|>[^>])", data[b:b + 32]):
            continue
        if re.search(rb"\b(?:if|while|ThroughSimd|ThroughCarry)\s*\(\s*!?\s*$", data[max(0, a - 48):a]):
            continue
        yield value


def _arithmetic_inputs(fn, data):
    for node in fn.walk_preorder():
        if node.kind.name != "BINARY_OPERATOR":
            continue
        operands = list(node.get_children())
        if len(operands) != 2:
            continue
        left, right = operands
        op = data[left.extent.end.offset:right.extent.start.offset].strip()
        if op in (b"+", b"-", b"*", b"/", b"%", b"&", b"|", b"^", b"<<", b">>"):
            yield unwrap(left)
            yield unwrap(right)


def _guard_inputs(fn, data):
    for node in fn.walk_preorder():
        if node.kind.name == "UNEXPOSED_EXPR" and node.type.kind.name == "BOOL":
            yield unwrap(node)
        elif node.kind.name == "BINARY_OPERATOR" and node.type.kind.name == "BOOL":
            operands = list(node.get_children())
            if len(operands) != 2:
                continue
            left, right = operands
            operator = data[left.extent.end.offset:right.extent.start.offset].strip()
            if operator not in (b"==", b"!=", b"<", b">", b"<=", b">="):
                continue
            if re.fullmatch(rb"0[uU]?|nullptr", data[right.extent.start.offset:right.extent.end.offset]):
                yield unwrap(left)


def _value_edits(source, parse, inputs, kind, *, limit=None, kinds=_DEFAULT_KINDS):
    data = source.encode("utf-8")
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1 or not directives[0].get("symbol"):
        return
    if re.search(rb"(?m)^\s*#\s*define\s+(?:PointerOps|IndexOps|WideOps|ThroughCarry|ThroughSimd)\b", data):
        return
    seen = set()
    for fn in (parse or parse_functions)(data):
        if fn.spelling != directives[0]["symbol"] and fn.linkage.name != "INTERNAL":
            continue
        for value in inputs(fn, data):
            t = value.type.get_canonical()
            if t.is_volatile_qualified() or t.kind.name not in kinds:
                continue
            a, b = value.extent.start.offset, value.extent.end.offset
            text = data[a:b]
            if not text.strip() or (a, b) in seen:
                continue
            if kind not in ("elem", "result", "ret", "addr", "literal"):
                if value.kind.name not in ("DECL_REF_EXPR", "MEMBER_REF_EXPR") or not value.referenced:
                    continue
                if value.referenced.kind.name not in ("VAR_DECL", "PARM_DECL", "FIELD_DECL"):
                    continue
                if value.referenced.kind.name == "FIELD_DECL" and value.referenced.is_bitfield():
                    continue
                path = re.fullmatch(rb"(?:\w+(?:->|\.))*(\w+)", text)
                if not path or path[1] != value.spelling.encode():
                    continue
            if any(c.kind.name == "DECL_REF_EXPR" and
                   data[c.extent.start.offset:c.extent.end.offset] != c.spelling.encode()
                   for c in value.walk_preorder()):
                continue
            if kind != "ret" and any(c.kind.name == "CALL_EXPR" for c in value.walk_preorder()):
                continue
            seen.add((a, b))
            ns = "Pointer" if t.kind.name == "POINTER" else "Index"
            if t.kind.name in ("LONGLONG", "ULONGLONG"):
                ns = "Wide"
            include = f'#include "tier0/{ns.lower()}_bits.h"\n'.encode()
            for method in ("ThroughSimd", "ThroughCarry"):
                expr = f"{ns}Ops::{method}(".encode() + text + b")"
                variant = (b"" if include in data else include) + data[:a] + expr + data[b:]
                yield f"{kind}_{a}_{method}", variant.decode()
            if limit is not None and len(seen) >= limit:
                return


def _scalar_load(statement, data):
    """One scalar declaration initialized by ordinary reads and arithmetic."""
    if statement.kind.name != "DECL_STMT":
        return
    declarations = list(statement.get_children())
    if len(declarations) != 1 or declarations[0].kind.name != "VAR_DECL":
        return
    var = declarations[0]
    value_type = var.type.get_canonical()
    if (value_type.is_volatile_qualified() or
            not (plain_integer(value_type) or value_type.kind.name in {"FLOAT", "DOUBLE"})):
        return
    a, b = statement.extent.start.offset, statement.extent.end.offset
    text = data[a:b]
    if not re.fullmatch(rb"(?:const\s+)?(?:unsigned\s+|signed\s+)?\w+\s+" +
                        re.escape(var.spelling.encode()) + rb"\s*=\s*[\w\s.>+*-]+;", text):
        return
    allowed = {"VAR_DECL", "TYPE_REF", "UNEXPOSED_EXPR", "MEMBER_REF_EXPR", "DECL_REF_EXPR",
               "BINARY_OPERATOR", "INTEGER_LITERAL", "FLOATING_LITERAL"}
    for node in var.walk_preorder():
        if node.kind.name not in allowed or node.type.get_canonical().is_volatile_qualified():
            return
    return var.spelling.encode(), a, b


def load_edits(source, *, parse=None):
    """Swap adjacent independent scalar initializers in the selected function."""
    if "->" not in source and "." not in source:
        return
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1:
        return
    data = source.encode()
    for function in (parse or parse_functions)(data):
        if function.spelling != directives[0].get("symbol"):
            continue
        for block in function.walk_preorder():
            if block.kind.name != "COMPOUND_STMT":
                continue
            previous = None
            for statement in block.get_children():
                current = _scalar_load(statement, data)
                if previous and current:
                    first, a, b = previous
                    second, c, d = current
                    if (b <= c and not data[b:c].strip()
                            and first not in re.findall(rb"\w+", data[c:d])
                            and second not in re.findall(rb"\w+", data[a:b])):
                        swapped = data[:a] + data[c:d] + data[b:c] + data[a:b] + data[d:]
                        yield f"ast_load_{a}", swapped.decode()
                previous = current


def conditional_return_edits(source, *, parse=None):
    """Try both early exits for a scalar conditional returned directly from a block."""
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1 or "?" not in source:
        return
    data = source.encode("utf-8")
    for fn in (parse or parse_functions)(data):
        if fn.spelling != directives[0].get("symbol") and fn.linkage.name != "INTERNAL":
            continue
        result = fn.result_type.get_canonical()
        if not plain_integer(result) and result.kind.name not in {"POINTER", "FLOAT", "DOUBLE"}:
            continue
        for block in fn.walk_preorder():
            if block.kind.name != "COMPOUND_STMT":
                continue
            for stmt in block.get_children():
                if stmt.kind.name != "RETURN_STMT":
                    continue
                expr = next(stmt.get_children(), None)
                if not expr or expr.kind.name != "CONDITIONAL_OPERATOR" or expr.type.get_canonical() != result:
                    continue
                test, yes, no = expr.get_children()
                # A temporary in the test can live until after the selected value
                # is computed. Splitting the expression would destroy it earlier.
                if any(n.kind.name in {"CALL_EXPR", "CXX_NEW_EXPR", "LAMBDA_EXPR", "INIT_LIST_EXPR"}
                       or (n.type.get_canonical().kind.name == "RECORD"
                           and n.kind.name not in {"DECL_REF_EXPR", "MEMBER_REF_EXPR", "ARRAY_SUBSCRIPT_EXPR"})
                       for n in test.walk_preorder()):
                    continue
                if any(arm.type.get_canonical() != result for arm in (yes, no)):
                    continue
                if any(unwrap(arm).type.get_canonical().kind.name == "RECORD" for arm in (yes, no)):
                    continue
                begin, end = stmt.extent.start.offset, stmt.extent.end.offset
                a, b = test.extent.start.offset, test.extent.end.offset
                c, d = yes.extent.start.offset, yes.extent.end.offset
                e, f = no.extent.start.offset, no.extent.end.offset
                if not (begin < a < b < c < d < e < f == end):
                    continue
                if (data[begin:a].strip() != b"return" or data[b:c].strip() != b"?"
                        or data[d:e].strip() != b":" or data[end:end+1] != b";"):
                    continue
                if any(x in data[begin:end] for x in (b"#", b"//", b"/*", b"__LINE__", b"__COUNTER__")):
                    continue
                cond, left, right = data[a:b], data[c:d], data[e:f]
                for mode, check, early, last in (
                    ("then", cond, left, right),
                    ("else", b"!static_cast<bool>(" + cond + b")", right, left),
                ):
                    code = b"if (" + check + b") return " + early + b"; return " + last
                    yield f"ast_conditional_{mode}_{begin}", (data[:begin] + code + data[end:]).decode()


def _arm_span(node, data):
    """Return complete block or return-statement bounds, including a final semicolon."""
    start, end = node.extent.start.offset, node.extent.end.offset
    if node.kind.name == "RETURN_STMT":
        if data[start:end].startswith(b"return") and data[end:end + 1] == b";":
            return start, end + 1
    elif node.kind.name == "COMPOUND_STMT":
        if data[start:start + 1] == b"{" and data[end - 1:end] == b"}":
            return start, end
    return None


def _ends_in_return(node):
    if node.kind.name == "RETURN_STMT":
        return True
    if node.kind.name != "COMPOUND_STMT":
        return False
    children = list(node.get_children())
    return bool(children) and children[-1].kind.name == "RETURN_STMT"


def branch_edits(source, *, parse=None):
    """Swap full branch bodies or move a terminating block ahead of an early return."""
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1 or "if" not in source:
        return
    data = source.encode("utf-8")
    for fn in (parse or parse_functions)(data):
        if fn.spelling != directives[0].get("symbol") and fn.linkage.name != "INTERNAL":
            continue
        void_body = None
        if fn.result_type.get_canonical().kind.name == "VOID":
            void_body = next((n for n in fn.get_children() if n.kind.name == "COMPOUND_STMT"), None)
        for block in fn.walk_preorder():
            if block.kind.name != "COMPOUND_STMT":
                continue
            statements = list(block.get_children())
            for index, branch in enumerate(statements):
                if branch.kind.name != "IF_STMT":
                    continue
                parts = list(branch.get_children())
                if len(parts) not in (2, 3):
                    continue
                test, body = parts[:2]
                span = _arm_span(body, data)
                if not span or not test.kind.is_expression():
                    continue
                start = branch.extent.start.offset
                a, b = test.extent.start.offset, test.extent.end.offset
                c, d = span
                if not (start < a < b < c < d and re.fullmatch(rb"if\s*\(\s*", data[start:a])
                        and data[b:c].strip() == b")"):
                    continue
                if len(parts) == 3:
                    span = _arm_span(parts[2], data)
                    if not span or span[0] <= d or data[d:span[0]].strip() != b"else":
                        continue
                    e, end = span
                    other = data[e:end]
                    can_exit = _ends_in_return(parts[2])
                else:
                    tail = statements[index + 1:]
                    if not tail or not _ends_in_return(body):
                        continue
                    if len(tail) == 1 and body.kind.name == tail[0].kind.name == "RETURN_STMT":
                        continue  # Already covered by exit_edits.
                    e = tail[0].extent.start.offset
                    if e < d or data[d:e].strip():
                        continue
                    can_exit = _ends_in_return(tail[-1])
                    if void_body is not None and block == void_body:
                        # Only the outermost block of a void function can fall off the end.
                        end = block.extent.end.offset - 1
                        if end <= e or data[end:end + 1] != b"}":
                            continue
                    elif can_exit:
                        span = _arm_span(tail[-1], data)
                        if not span:
                            continue
                        end = span[1]
                    else:
                        continue
                    other = b"{\n" + data[e:end] + b"\n}"
                # Moving a label or a preprocessor boundary can change entry into a block.
                if re.search(rb"#|//|/\*|\b(?:goto|case|default|__LINE__|__COUNTER__)\b", data[start:end]):
                    continue
                if any(node.kind.name == "LABEL_STMT" for node in block.walk_preorder()):
                    continue
                inverse = b"!static_cast<bool>(" + data[a:b] + b")"
                prefix = data[:a] + inverse + data[b:c] + other
                suffix = data[c:d] + data[end:]
                yield f"ast_flip_{start}", (prefix + b" else " + suffix).decode()
                if can_exit:
                    yield f"ast_early_{start}", (prefix + b"\n" + suffix).decode()
                elif len(parts) == 2 and re.fullmatch(rb"(?:return\s*;|\{\s*return\s*;\s*\})", data[c:d]):
                    yield f"ast_void_{start}", (prefix + b"\n" + data[end:]).decode()


def exit_edits(source, *, parse=None):
    """Exchange two direct returns while evaluating the condition just once."""
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1 or source.count("return") < 2 or "if" not in source:
        return
    data = source.encode("utf-8")
    for fn in (parse or parse_functions)(data):
        if fn.spelling != directives[0].get("symbol") and fn.linkage.name != "INTERNAL":
            continue
        for block in fn.walk_preorder():
            if block.kind.name != "COMPOUND_STMT":
                continue
            statements = list(block.get_children())
            for branch, fallback in zip(statements, statements[1:]):
                if branch.kind.name != "IF_STMT" or fallback.kind.name != "RETURN_STMT":
                    continue
                parts = list(branch.get_children())
                if len(parts) != 2 or parts[1].kind.name != "RETURN_STMT":
                    continue
                condition, early = parts
                start = branch.extent.start.offset
                a, b = condition.extent.start.offset, condition.extent.end.offset
                c, d = early.extent.start.offset, early.extent.end.offset
                e, f = fallback.extent.start.offset, fallback.extent.end.offset
                if not (start < a < b < c < d < e < f):
                    continue
                if (not re.fullmatch(rb"if\s*\(\s*", data[start:a])
                        or data[b:c].strip() != b")" or data[d:e].strip() != b";"
                        or data[f:f+1] != b";" or not data[c:d].startswith(b"return")
                        or not data[e:f].startswith(b"return")):
                    continue
                if any(token in data[start:f] for token in (b"#", b"//", b"/*", b"__LINE__", b"__COUNTER__")):
                    continue
                # A bool conversion avoids overloaded operator! and retains NaN handling.
                inverse = b"!static_cast<bool>(" + data[a:b] + b")"
                edited = data[:a] + inverse + data[b:c] + data[e:f] + data[d:e] + data[c:d] + data[f:]
                yield f"ast_exit_{start}", edited.decode("utf-8")


def parse_functions(data, *, templates=False):
    """Keep only definitions in the draft. Each cursor owns its translation unit."""
    ci, index, args = parser()
    name = "draft.cpp"
    unit = index.parse(name, args=args, unsaved_files=[(name, data)])
    if any(d.severity >= ci.Diagnostic.Error for d in unit.diagnostics):
        return ()
    functions = []
    pending = [unit.cursor]
    while pending:
        cursor = pending.pop()
        for child in cursor.get_children():
            if not child.location.file or child.location.file.name != name:
                continue
            if child.kind.name != "FUNCTION_DECL" and not (
                    templates and child.kind.name == "FUNCTION_TEMPLATE"):
                if child.kind.is_declaration() or child.kind.name == "LINKAGE_SPEC":
                    pending.append(child)
                continue
            if not child.is_definition():
                continue
            functions.append(child)
    return tuple(functions)


def counter_edits(source, *, parse=None):
    """Move an initialized local loop counter through a register at statement boundaries."""
    data = source.encode()
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1 or not directives[0].get("symbol"):
        return
    if re.search(rb"(?m)^\s*#\s*define\b|\bgoto\b", data):
        return
    for fn in (parse or parse_functions)(data, templates=True):
        if fn.spelling != directives[0]["symbol"] and fn.linkage.name != "INTERNAL":
            continue
        for loop in fn.walk_preorder():
            if loop.kind.name not in ("DO_STMT", "WHILE_STMT", "FOR_STMT"):
                continue
            parts = list(loop.get_children())
            body = parts.pop(0 if loop.kind.name == "DO_STMT" else -1)
            if body.kind.name != "COMPOUND_STMT":
                continue
            block = data[body.extent.start.offset:body.extent.end.offset]
            if not block.startswith(b"{") or b"#" in block:
                continue
            # Only take a built-in increment or decrement in the loop header.
            # It identifies the counter even when other integers are live.
            for part in parts:
                for op in part.walk_preorder():
                    if op.kind.name != "UNARY_OPERATOR":
                        continue
                    text = data[op.extent.start.offset:op.extent.end.offset]
                    if not re.fullmatch(rb"(?:(?:\+\+|--)\s*\w+|\w+\s*(?:\+\+|--))", text):
                        continue
                    ref = next(op.get_children(), None)
                    if ref is None or ref.kind.name != "DECL_REF_EXPR" or not ref.referenced:
                        continue
                    yield from _counter_positions(ref.referenced, fn, body, data, block)


def _counter_positions(decl, fn, body, data, block):
    t = decl.type.get_canonical()
    if not plain_integer(t) or t.is_const_qualified() or t.kind.name == "BOOL":
        return
    if decl.semantic_parent != fn or decl.kind.name not in ("PARM_DECL", "VAR_DECL"):
        return
    name = decl.spelling.encode()
    if decl.kind.name == "VAR_DECL":
        raw = data[decl.extent.start.offset:decl.extent.end.offset]
        if decl.storage_class.name != "NONE" or b"=" not in raw or b"thread_local" in raw:
            return
    if re.search(rb"Through(?:Carry|Simd)\s*\(\s*" + name + rb"\s*\)", block):
        return
    if any(n.kind.is_declaration() and n.spelling == decl.spelling for n in body.walk_preorder()):
        return
    ns = b"Wide" if t.get_size() == 8 else b"Index"
    header = b'#include "tier0/' + ns.lower() + b'_bits.h"\n'
    prefix = b"" if header.rstrip() in data else header
    if decl.kind.name == "VAR_DECL":
        yield from _counter_initializer(decl, fn, data, ns, prefix)
    for stmt in body.get_children():
        pos = stmt.extent.start.offset
        indent = data[data.rfind(b"\n", 0, pos) + 1:pos]
        if indent.strip() or stmt.kind.name in ("LABEL_STMT", "CASE_STMT", "DEFAULT_STMT"):
            continue
        for method in ("ThroughCarry", "ThroughSimd"):
            assign = name + b" = " + ns + b"Ops::" + method.encode() + b"(" + name + b");\n"
            yield f"counter_{pos}_{method}", (prefix + data[:pos] + assign + indent + data[pos:]).decode()


def _counter_initializer(decl, fn, data, ns, prefix):
    """Stage a copy of a by-value argument at the counter's destination width."""
    start, end = decl.extent.start.offset, decl.extent.end.offset
    match = re.fullmatch(rb"(\w+)\s+" + decl.spelling.encode() + rb"\s*=\s*(\w+)", data[start:end])
    if not match or match[1] == b"auto":
        return
    refs = [n for n in decl.walk_preorder() if n.kind.name == "DECL_REF_EXPR"]
    if len(refs) != 1 or not refs[0].referenced or refs[0].spelling.encode() != match[2]:
        return
    arg = refs[0].referenced
    if arg.kind.name != "PARM_DECL" or not plain_integer(arg.type) or arg.semantic_parent != fn:
        return
    # A prior pointer transfer can compete with the count for a saved register.
    # Only remove a standalone self-assignment to an ordinary pointer parameter.
    prefixes = [data[:start]]
    lead = data[fn.extent.start.offset:start]
    for param in fn.get_children():
        if param.kind.name != "PARM_DECL" or not param.spelling:
            continue
        t = param.type.get_canonical()
        if t.kind.name != "POINTER" or t.is_volatile_qualified():
            continue
        name = param.spelling.encode()
        tail = rb"\n[ \t]*" + name + rb" = PointerOps::Through(?:Carry|Simd)\(" + name + rb"\);[ \t\r\n]+$"
        remove = re.search(tail, lead)
        if remove and lead[:remove.start()].rstrip().endswith(b"{"):
            indent = lead[lead.rfind(b"\n"):]
            prefixes.append(data[:fn.extent.start.offset + remove.start()] + indent)
    for i, pre in enumerate(prefixes):
        for method in ("ThroughCarry", "ThroughSimd"):
            expr = ns + b"Ops::" + method.encode() + b"<" + match[1] + b">(" + match[2] + b")"
            variant = prefix + pre + match[0][:match.start(2)] + expr + data[end:]
            yield f"counter_init_{start}_{i}_{method}", variant.decode()


def helper_pointer_edits(source):
    """Stage one pointer on entry to a local loop helper shared by callers."""
    data = source.encode()
    if re.search(rb"(?m)^\s*#\s*define\s+(?:PointerOps|ThroughSimd|ThroughCarry)\b", data):
        return
    include = b'#include "tier0/pointer_bits.h"\n'
    if re.search(rb'(?m)^\s*#\s*include\s*["<]tier0/pointer_bits\.h[">]', data):
        include = b""
    for fn in parse_functions(data, templates=True):
        if fn.linkage.name != "INTERNAL":
            continue
        nodes = list(fn.get_children())
        body = next((c for c in nodes if c.kind.name == "COMPOUND_STMT"), None)
        if body is None or not any(n.kind.name in ("FOR_STMT", "WHILE_STMT", "DO_STMT")
                                   for n in body.walk_preorder()):
            continue
        start = body.extent.start.offset
        if data[start:start + 1] != b"{":
            continue
        block = data[start:body.extent.end.offset]
        for arg in nodes:
            if arg.kind.name != "PARM_DECL" or not arg.spelling:
                continue
            t = arg.type.get_canonical()
            if (t.kind.name != "POINTER" or t.is_const_qualified() or t.is_volatile_qualified()
                    or t.is_restrict_qualified() or t.get_pointee().kind.name == "FUNCTIONPROTO"):
                continue
            name = arg.spelling.encode()
            if not re.fullmatch(rb"[a-zA-Z_]\w*", name) or not any(
                    c.kind.name == "DECL_REF_EXPR" and c.referenced == arg for c in body.walk_preorder()):
                continue
            if re.search(rb"PointerOps::Through(?:Simd|Carry)\s*\(\s*" + name + rb"\s*\)", block):
                continue
            for method in ("ThroughSimd", "ThroughCarry"):
                assignment = b"\n    %s = PointerOps::%s(%s);" % (name, method.encode(), name)
                text = include + data[:start + 1] + assignment + data[start + 1:]
                yield f"helper_{method}_{start}_{arg.spelling}", text.decode()


def edits(source, *, indices_only=False, fields_only=False, calls_only=False, handles_only=False,
          tables_only=False, parse=None):
    """Try typed edits within one compound statement at a time."""
    directives = vm.parse_source_directives(source)[3]
    if len(directives) != 1 or not directives[0].get("symbol"):
        return
    if not any((indices_only, fields_only, calls_only, handles_only, tables_only)) and source.count("->") < 2:
        return
    data = source.encode("utf-8")
    functions = parse if parse is not None else parse_functions
    for child in functions(data):
        if handles_only or tables_only:
            if child.spelling == directives[0]["symbol"] or child.linkage.name == "INTERNAL":
                if tables_only:
                    yield from _stage_fields(child, data, tables=True)
                else:
                    yield from _stage_handles(child, data)
            continue
        if child.spelling != directives[0]["symbol"]:
            continue
        if calls_only:
            yield from _stage_calls(child, data)
            continue
        if fields_only:
            yield from _stage_fields(child, data)
            continue
        for block in child.walk_preorder():
            if block.kind.name != "COMPOUND_STMT":
                continue
            if indices_only:
                yield from widened_indices(block, data)
                continue
            yield from capture_fields(block, data)
            previous = None
            for statement in block.get_children():
                current = simple_store(statement, data)
                if previous and current:
                    base, field, a, b = previous
                    other, dest, c, d = current
                    if base == other and field != dest and b <= c and not data[b:c].strip():
                        swapped = data[:a] + data[c:d] + data[b:c] + data[a:b] + data[d:]
                        yield f"ast_store_{a}", swapped.decode("utf-8")
                previous = current
