"""Check data and function references in freshly verified COFF units."""
import argparse
import re
import struct
from collections import defaultdict
from pathlib import Path

import pefile
import verify_match as vm
from audit_relocs import RUNTIME_TARGETS


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("files", nargs="+", type=Path)
    args = ap.parse_args()
    config = vm.load_config()
    src = vm.ROOT / config["paths"]["src_dir"]
    objects = vm.ROOT / config["paths"]["build_dir"] / "obj"
    pe = pefile.PE(str(vm.ROOT / config["binary_path"]), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    symbols = defaultdict(set)
    for va, (name, _) in vm.collect_live_src_symbols(src).items():
        symbols[name].add(va)
    for name, va in RUNTIME_TARGETS.items():
        symbols[name].add(va)
    pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
    for library in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
        for item in library.imports:
            if item.name:
                symbols["__imp_" + item.name.decode("ascii")].add(item.address)
    checked = 0
    failures = []
    for path in args.files:
        _, _, ltcg, directives = vm.parse_directives(path)
        if ltcg or not directives:
            ap.error(f"{path} needs a verified, non-LTCG unit")
        obj = (objects / path.resolve().relative_to(src)).with_suffix(".obj")
        if obj.stat().st_mtime_ns < path.stat().st_mtime_ns:
            ap.error(f"Recompile {path} before auditing")
        data = vm.parse_coff_obj(obj)
        for directive in directives:
            va = int(directive["va"], 16)
            body = data[directive["symbol"]]
            target = pe.get_data(va - base, len(body["bytes"]))
            for reloc in body["relocs"]:
                name = reloc["target"]
                if reloc["const_bytes"] is not None:
                    continue
                off = reloc["offset"]
                kind = reloc["type"]
                dest = symbols.get(name, set())
                # Specializations of the local script binding helper share one entry point.
                if not dest and name.startswith("??$CastType@") and "@ScriptBinding@@YA" in name:
                    dest = symbols.get("SQUserData_CastType", set())
                if not dest:
                    # Include namespace scopes on free functions with an address suffix.
                    function = re.fullmatch(r"\?(\w+)@(?:\w+@)*@Y.+", name)
                    identifier = function[1] if function else name
                    suffix = re.search(r"_(?:0x)?(1[0-9a-fA-F]{8})$", identifier)
                    if suffix:
                        dest = {int(suffix[1], 16)}
                if len(dest) != 1 or not 4 <= kind <= 9:
                    failures.append(f"{va:#x}+{off:#x} unresolved {name}")
                    continue
                expected = next(iter(dest)) + struct.unpack_from("<i", body["bytes"], off)[0]
                actual = va + off + kind + struct.unpack_from("<i", target, off)[0]
                if actual != expected:
                    failures.append(f"{va:#x}+{off:#x} {name} {expected:#x} != {actual:#x}")
                checked += 1
    print(f"{checked} nonconstant references checked, {len(failures)} mismatched or unresolved")
    for msg in failures[:20]:
        print(msg)
    if failures:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
