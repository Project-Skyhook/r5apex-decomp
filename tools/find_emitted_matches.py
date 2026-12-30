"""Find unclaimed game functions already emitted in cached COFF objects.

Run after verification. Add --wip to include objects from the incremental
draft scan. Candidates still need source review, recompilation and both gates.
"""
import argparse
import collections
import hashlib
import json
import os
from pathlib import Path
import struct

import pefile
import verify_match as vm


def cached_units(source, build, include_wip):
    objects = build / "obj"
    for path in source.rglob("*.cpp"):
        yield path, (objects / path.relative_to(source)).with_suffix(".obj")
    if include_wip:
        for path in (build / "wip").rglob("*.cpp"):
            key = hashlib.sha256(os.fsencode(path)).hexdigest()[:16]
            yield path, objects / "_wip_dash" / f"{key}_{path.stem}.obj"


def candidates(body, targets, base, raw, sections):
    code = body["bytes"]
    mask = body["reloc_mask"]
    # Use integer XOR as a fast rejection filter, then run the normal comparator.
    value = int.from_bytes(code, "little")
    keep = int.from_bytes(mask.translate(bytes([255]) + bytes(255)), "little")
    shortest = len(code.rstrip(b"\xcc\x90"))
    for size in range(len(code), shortest - 1, -1):
        for va, target, bits in targets.get(size, ()):
            if (value ^ bits) & keep & ((1 << (size * 8)) - 1):
                continue
            result = vm.compare_bytes(target, code, mask, body["relocs"], va - base, raw, sections)
            if result["exact"]:
                yield va, size


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--wip", action="store_true", help="Include cached draft objects")
    parser.add_argument("--min-size", type=int, default=64)
    parser.add_argument("--json", type=Path, help="Save the complete candidate list")
    args = parser.parse_args()
    cfg = vm.load_config()
    paths = cfg["paths"]
    src = vm.ROOT / paths["src_dir"]
    build = vm.ROOT / paths["build_dir"]
    raw = (vm.ROOT / cfg["binary_path"]).read_bytes()
    pe = pefile.PE(data=raw, fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    sections = {s.Name.rstrip(b"\0").decode("latin1"): s for s in pe.sections}
    claimed = vm.collect_live_src_symbols(src)
    targets = collections.defaultdict(list)
    for row in json.loads((vm.ROOT / paths["functions_db"]).read_bytes())["functions"]:
        va, size = int(row["va"], 16), row["size"]
        if row["status"] != "unmatched" or va in claimed or size < args.min_size:
            continue
        target = pe.get_data(va - base, size)
        targets[size].append((va, target, int.from_bytes(target, "little")))

    found = []
    scanned = skipped = 0
    for path, obj in cached_units(src, build, args.wip):
        try:
            if obj.stat().st_mtime_ns < path.stat().st_mtime_ns:
                skipped += 1
                continue
            symbols = vm.parse_coff_obj(obj)
        except (OSError, ValueError, struct.error):
            # Includes missing objects and units built with whole-program optimization.
            skipped += 1
            continue
        scanned += 1
        for name, body in symbols.items():
            if len(body["bytes"]) < args.min_size:
                continue
            for va, size in candidates(body, targets, base, raw, sections):
                found.append(dict(va=hex(va), size=size, symbol=name,
                                  file=path.relative_to(vm.ROOT).as_posix()))
    found.sort(key=lambda row: (-row["size"], row["va"], row["file"]))
    print(f"{scanned} cached objects read, {skipped} skipped, {len({r['va'] for r in found})} candidate addresses")
    for row in found[:30]:
        print(row["va"], row["size"], row["file"], row["symbol"])
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(found, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
