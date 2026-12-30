"""Rank C symbols whose REL32 references imply multiple target addresses within a unit.

Run after full verification. This is a triage report, since aliases and linker
transformations may need manual review. LTCG units have no usable COFF relocations.
"""
import argparse
from collections import defaultdict
import json
from pathlib import Path
import re
import struct

import pefile
import verify_match as vm


def references(va, body, target):
    for rel in body["relocs"]:
        symbol = rel["target"]
        kind = rel["type"]
        if rel["const_bytes"] is not None or not 4 <= kind <= 9:
            continue
        if not re.fullmatch(r"[a-zA-Z_]\w*", symbol) or symbol.startswith("__"):
            continue
        offset = rel["offset"]
        addend, = struct.unpack_from("<i", body["bytes"], offset)
        displacement, = struct.unpack_from("<i", target, offset)
        yield symbol, va + offset + kind + displacement - addend, va + offset


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--json", type=Path, default=Path("build/symbol_conflicts.json"))
    ap.add_argument("--limit", type=int, default=15)
    args = ap.parse_args()
    cfg = vm.load_config()
    src = vm.ROOT / cfg["paths"]["src_dir"]
    build = vm.ROOT / cfg["paths"]["build_dir"]
    results = json.loads((build / "match_results.json").read_text())["functions"]
    pe = pefile.PE(str(vm.ROOT / cfg["binary_path"]), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    conflicts = []
    checked = excluded = 0
    for path in sorted(src.rglob("*.cpp")):
        _, _, ltcg, directives = vm.parse_directives(path)
        if not directives:
            continue
        if ltcg:
            excluded += 1
            continue
        obj = (build / "obj" / path.relative_to(src)).with_suffix(".obj")
        if not obj.exists() or obj.stat().st_mtime_ns < path.stat().st_mtime_ns:
            ap.error(f"Verify {path} before scanning")
        data = vm.parse_coff_obj(obj)
        by_name = defaultdict(lambda: defaultdict(list))
        for d in directives:
            va = int(d["va"], 16)
            result = results.get(hex(va))
            if not result or not result["exact"]:
                ap.error(f"Full verification missing for {va:#x}")
            body = data[d["symbol"]]
            target = pe.get_data(va - base, result["target_size"])
            for name, dest, site in references(va, body, target):
                by_name[name][hex(dest)].append(hex(site))
                checked += 1
        for name, addresses in by_name.items():
            if len(addresses) > 1:
                conflicts.append(dict(file=path.relative_to(vm.ROOT).as_posix(),
                                      symbol=name, destinations=dict(addresses)))
    conflicts.sort(key=lambda x: -len(x["destinations"]))
    report = dict(references=checked, excluded_ltcg_units=excluded, conflicts=conflicts)
    args.json.parent.mkdir(parents=True, exist_ok=True)
    args.json.write_text(json.dumps(report, indent=2))
    print(f"{checked} references, {len(conflicts)} conflicts, {excluded} LTCG units excluded")
    for row in conflicts[:args.limit]:
        print(len(row["destinations"]), row["symbol"], row["file"])


if __name__ == "__main__":
    main()
