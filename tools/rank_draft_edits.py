"""Rank compiled drafts by insertion/deletion distance for manual comparison.

This is a search index only. A zero distance still requires recompilation,
exact verification, and relocation and data checks before promotion.
"""
import argparse
import collections
from contextlib import suppress
import hashlib
import heapq
from importlib.metadata import version
import json
from pathlib import Path
import struct
import tempfile

import pefile

import verify_match as vm
from wip_dashboard import draft_object


def classify_difference(va, target, code, mask):
    """Return search hints for a retained candidate, never a verification result."""
    if len(code) != len(mask):
        raise ValueError("Wrong relocation mask length")
    if len(target) != len(code):
        return {"group": "length", "delta": len(code) - len(target)}
    offsets = [i for i, (t, c) in enumerate(zip(target, code)) if t != c and not mask[i]]
    if not offsets:
        return {"group": "audit", "differences": 0}
    diag = vm.diagnose_mismatch(va, target, code, mask)
    hints = [label for key, label in (("swapped_sib", "addressing"), ("stack_shifts", "stack"),
                                      ("sched_windows", "schedule"), ("reg_perms", "registers"))
             if diag[key]]
    return {"group": "+".join(hints) or "other", "differences": len(offsets),
            "first": offsets[0], "last": offsets[-1], "detail": diag["summary"]}


def edit_cost(target, code, reloc_mask):
    """Byte insertions plus deletions from a bit-parallel longest common subsequence."""
    if len(code) != len(reloc_mask):
        raise ValueError("Wrong relocation mask length")
    positions = collections.defaultdict(int)
    for i, value in enumerate(target):
        positions[value] |= 1 << i
    # Each set bit marks an increase in the current LCS row. Relocation
    # slots can align to any byte but must still consume one position.
    all_bits = (1 << len(target)) - 1
    row = 0
    for value, reloc in zip(code, reloc_mask):
        choices = row | (all_bits if reloc else positions[value])
        row = choices & ~(choices - ((row << 1) | 1))
    return len(target) + len(code) - 2 * row.bit_count()


def current_drafts(candidates, functions):
    """Skip obsolete entry points and sizes after function boundaries change."""
    sizes = {int(f["va"], 16): f["size"] for f in functions}
    return [d for d in candidates if sizes.get(int(d["va"], 16)) == d["target_size"]]


def ltcg_cache_version():
    parser = hashlib.sha256(Path(vm.__file__).read_bytes()).hexdigest()
    return ("1", parser, version("pefile"), version("capstone"))


def ltcg_fingerprint(dll, link_map, directives, parser_version):
    metadata = json.dumps([parser_version, directives], sort_keys=True)
    key = hashlib.sha256(metadata.encode("utf-8"))
    for path in (dll, link_map):
        key.update(hashlib.sha256(path.read_bytes()).digest())
    return key.hexdigest()


def cached_ltcg_bodies(cache_dir, parser_version, dll, link_map, directives):
    cache_name = hashlib.sha256(str(dll).encode("utf-8")).hexdigest()
    cache_path = cache_dir / (cache_name + ".json")
    key = ltcg_fingerprint(dll, link_map, directives, parser_version)
    try:
        saved_key, bodies = json.loads(cache_path.read_text(encoding="utf-8"))
        if saved_key == key:
            syms = {}
            for name, (code, mask) in bodies.items():
                code, mask = bytes.fromhex(code), bytes.fromhex(mask)
                if len(code) != len(mask):
                    raise ValueError("Wrong cached relocation mask length")
                syms[name] = {"bytes": code, "reloc_mask": mask}
            return syms
    except (OSError, ValueError, TypeError, AttributeError):
        pass
    syms = vm.parse_ltcg_dll(dll, link_map, directives)
    # A refresh during extraction must not populate the cache under the old key.
    if key != ltcg_fingerprint(dll, link_map, directives, parser_version):
        raise ValueError(f"LTCG inputs changed during extraction: {dll}")
    bodies = {name: (syms[name]["bytes"].hex(), bytes(syms[name]["reloc_mask"]).hex())
              for name in {d["symbol"] for d in directives} if name in syms}
    tmp = None
    try:
        cache_dir.mkdir(parents=True, exist_ok=True)
        with tempfile.NamedTemporaryFile(mode="w", encoding="utf-8",
                                         dir=cache_dir, delete=False) as output:
            tmp = Path(output.name)
            json.dump([key, bodies], output)
        tmp.replace(cache_path)
        tmp = None
    except OSError:
        # The cache is optional, including during concurrent scans.
        pass
    finally:
        if tmp is not None:
            with suppress(OSError):
                tmp.unlink()
    return syms


def scan(build, report, image, claimed, args, *, cache_dir=None):
    work = build / "wip"
    rows = {int(d["va"], 16): d for d in report["candidates"]
            if args.min_size <= d["target_size"] <= args.max_size
            and d["match_pct"] <= args.max_pct
            and (not args.subsystem or d["subsystem"] in args.subsystem)
            and int(d["va"], 16) not in claimed}
    paths = (work.rglob("*.cpp") if args.all_variants else
             sorted({work / d["file"] for d in rows.values()}))
    best = collections.defaultdict(list)
    per_address = getattr(args, "per_address", 1)
    scanned = skipped = 0
    image_base = image.OPTIONAL_HEADER.ImageBase
    parser_version = ltcg_cache_version() if cache_dir is not None else None
    seen = set()
    for cpp in paths:
        try:
            version = cpp.stat().st_mtime_ns
            _, _, ltcg, directives = vm.parse_directives(cpp)
            selected = [(int(d["va"], 16), d["symbol"]) for d in directives
                        if int(d["va"], 16) in rows]
            if not selected:
                continue
            rel = cpp.relative_to(work).as_posix()
            obj = draft_object(build, cpp, rel, report.get("incremental", False))
            if obj.stat().st_mtime_ns < version:
                skipped += 1
                continue
            if ltcg:
                dll, link_map = obj.with_suffix(".ltcg.dll"), obj.with_suffix(".ltcg.map")
                if min(dll.stat().st_mtime_ns, link_map.stat().st_mtime_ns) < version:
                    skipped += 1
                    continue
                if cache_dir is None:
                    syms = vm.parse_ltcg_dll(dll, link_map, directives)
                else:
                    syms = cached_ltcg_bodies(cache_dir, parser_version, dll, link_map, directives)
            else:
                syms = vm.parse_coff_obj(obj)
            if cpp.stat().st_mtime_ns != version:
                skipped += 1
                continue
        except (OSError, ValueError, KeyError, IndexError, pefile.PEFormatError, struct.error):
            # A concurrent draft refresh can temporarily leave an incomplete object.
            skipped += 1
            continue
        for va, sym in selected:
            if sym not in syms:
                continue
            d = rows[va]
            size = d["target_size"]
            body = syms[sym]
            code, mask = body["bytes"], body["reloc_mask"]
            if abs(len(code) - size) > args.max_edits:
                continue
            key = (va, code, bytes(mask))
            if key in seen:
                continue
            seen.add(key)
            target = image.get_data(va - image_base, size)
            cost = edit_cost(target, code, mask)
            scanned += 1
            if cost > args.max_edits:
                continue
            variants = best[va]
            if len(variants) == per_address and cost >= -variants[0][0]:
                continue
            row = dict(va=hex(va), size=size, edits=cost, delta=len(code)-size,
                       subsystem=d["subsystem"], symbol=sym, file=rel,
                       best_report_pct=d["match_pct"])
            # Keep the worst candidate at the root, preferring earlier sources on ties.
            # Defer disassembly until the per-address shortlist is final.
            inputs = (va, target, code, mask) if getattr(args, "classify", False) else None
            entry = (-cost, -scanned, row, inputs)
            if len(variants) == per_address:
                heapq.heapreplace(variants, entry)
            else:
                heapq.heappush(variants, entry)
    print(f"Compared {scanned} distinct bodies, skipped {skipped} unavailable units")
    ranked = (entry for variants in best.values() for entry in variants)
    result = []
    for _, _, row, inputs in sorted(
            ranked, key=lambda entry: ((1 - entry[0]) / entry[2]["size"], entry[2]["va"], -entry[1])):
        if inputs is not None:
            row["diagnostic"] = classify_difference(*inputs)
        result.append(row)
    return result


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--min-size", type=int, default=200)
    ap.add_argument("--max-size", type=int, default=10000)
    ap.add_argument("--max-edits", type=int, default=80)
    ap.add_argument("--max-pct", type=float, default=100.0,
                    help="Filter by the best strict percentage in the draft report")
    ap.add_argument("--subsystem", action="append", help="Restrict to a named subsystem (repeatable)")
    ap.add_argument("--all-variants", action="store_true", help="Include alternate cached sources for each draft address")
    ap.add_argument("--per-address", type=int, default=1, metavar="K",
                    help="Keep up to K distinct variants per address (default 1; K > 1 requires --all-variants)")
    ap.add_argument("--json", type=Path)
    ap.add_argument("--classify", action="store_true",
                    help="Add instruction difference hints to shortlisted variants without recompiling")
    args = ap.parse_args()
    if args.per_address < 1:
        ap.error("--per-address must be positive")
    if args.per_address > 1 and not args.all_variants:
        ap.error("--per-address greater than 1 requires --all-variants")
    cfg = vm.load_config()
    build = vm.ROOT / cfg["paths"]["build_dir"]
    src = vm.ROOT / cfg["paths"]["src_dir"]
    report = json.loads((build / "wip_report.json").read_text(encoding="utf-8"))
    functions = vm.ROOT / cfg["paths"]["functions_db"]
    report["candidates"] = current_drafts(
        report["candidates"], json.loads(functions.read_text(encoding="utf-8"))["functions"])
    with pefile.PE(str(vm.ROOT / cfg["binary_path"]), fast_load=True) as image:
        cache_dir = build / "rank_draft_ltcg" if report.get("incremental") else None
        ranked = scan(build, report, image, vm.collect_live_src_symbols(src), args,
                      cache_dir=cache_dir)
    if args.classify:
        groups = collections.Counter()
        counted = set()
        for d in ranked:
            if d["va"] not in counted:
                groups[d["diagnostic"]["group"]] += 1
                counted.add(d["va"])
        print("Best draft per address:", dict(groups.most_common()))
    for d in ranked[:20]:
        hint = " " + d["diagnostic"]["group"] if args.classify else ""
        print(f"{d['va']} {d['size']:5} B {d['edits']:3} edits {d['delta']:+4} B "
              f"{d['subsystem']:<20} {d['file']}{hint}")
    if args.json:
        args.json.write_text(json.dumps(ranked, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
