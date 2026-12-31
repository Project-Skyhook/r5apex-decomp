"""Group small byte differences in supplied drafts before choosing compiler experiments.

Pass --list a text file with one path per line relative to build/wip. Each unit
is compiled once, including linked units. Output is diagnostic JSON lines on
stdout. Even a clean comparison still requires the normal promotion checks.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from capstone import Cs, CS_ARCH_X86, CS_MODE_64

import auto_perm as ap
from search_drafts import queue_paths
import verify_match as vm


def classify(target, compiled, result):
    """Use only offsets reported by the verifier, with no independent masking."""
    if result["exact"]:
        return "review", []
    if result["const_mismatches"]:
        return "constant", []
    if result["target_size"] != result["compiled_size"]:
        return "length", []
    compiled = compiled[:result["compiled_size"]]
    offsets = {i for i, _, _ in result["first_mismatches"]}
    if not offsets or len(offsets) != result["mismatch_count"]:
        return "incomplete", []

    def instructions(data):
        md = Cs(CS_ARCH_X86, CS_MODE_64)
        return {i: (size, op, args) for i, size, op, args in md.disasm_lite(data, 0)}

    left, right = instructions(target), instructions(compiled)
    changes = []
    groups = set()
    for start, (size, op, args) in left.items():
        hits = offsets.intersection(range(start, start + size))
        if not hits:
            continue
        offsets -= hits
        if start not in right or right[start][0] != size:
            return "layout", changes
        _, other, operands = right[start]
        changes.append(dict(offset=hex(start), target=f"{op} {args}".strip(),
                            draft=f"{other} {operands}".strip()))
        if op == other and op.startswith("j") and args != operands and all(
                re.fullmatch(r"(?:0x[\da-f]+|\d+)", v) for v in (args, operands)):
            groups.add("branch-target")
        elif op != other:
            groups.add("opcode")
        elif args == operands:
            groups.add("encoding")
        else:
            groups.add("operand")
    if offsets:
        return "undecoded", changes
    return next(iter(groups)) if len(groups) == 1 else "mixed", changes


def inspect_unit(path, ctx, claimed, limit):
    extra, remove, linked, directives = vm.parse_directives(path)
    vas = [int(d["va"], 16) for d in directives]
    if not vas or len(vas) != len(set(vas)):
        raise ValueError("Expected unique annotated functions")
    pending = [va for va in vas if va not in claimed]
    if not pending:
        return []
    targets = ctx.targets_for(pending)
    flags = [flag for flag in ctx.flags if flag not in remove] + extra
    with TemporaryDirectory(dir=ap.ROOT / "build") as tmp:
        obj = Path(tmp) / "draft.obj"
        if linked:
            ok, log, dll, link_map = vm.compile_ltcg_unit(
                ctx.cl, path, obj, flags, ctx.includes, directives, env=ctx.env)
        else:
            ok, log = vm.compile_unit(ctx.cl, None, path, obj, flags, ctx.includes, env=ctx.env)
        if not ok:
            raise ValueError(f"Compilation failed: {log[-300:]}")
        symbols = vm.parse_ltcg_dll(dll, link_map, directives) if linked else vm.parse_coff_obj(obj)
    rows = []
    for va, directive in zip(vas, directives):
        if va not in targets:
            continue
        sym = symbols[directive["symbol"]]
        code = sym["bytes"]
        result = vm.compare_bytes(targets[va], code, sym["reloc_mask"], sym["relocs"],
                                  va - ctx.base, ctx.raw, ctx.sections)
        if result["mismatch_count"] > limit:
            continue
        kind, changes = classify(targets[va], code, result)
        rows.append(dict(va=hex(va), size=len(targets[va]), compiled=result["compiled_size"], kind=kind,
                         differences=result["mismatch_count"], changes=changes))
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--list", type=Path, required=True)
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--limit", type=int, choices=range(1, 9), default=4,
                        help="Maximum differing bytes per function")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    root = (ap.ROOT / "build/wip").resolve()
    paths = list(queue_paths(root, args.list.read_text(encoding="utf-8-sig").splitlines()))
    ctx = ap.SearchContext()
    claimed = vm.collect_live_src_symbols(ap.ROOT / "src")

    def scan(path):
        try:
            return inspect_unit(path, ctx, claimed, args.limit)
        except (KeyError, ValueError, OSError) as exc:
            return [dict(kind="error", detail=str(exc))]

    with ThreadPoolExecutor(args.jobs) as pool:
        for path, rows in zip(paths, pool.map(scan, paths)):
            for row in rows:
                print(json.dumps(dict(file=path.relative_to(root).as_posix(), **row)))


if __name__ == "__main__":
    main()
