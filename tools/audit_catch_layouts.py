"""Compare separate MSVC x64 catch block lengths after audit_relocs --compile.

Only the single-try, single-catch FH3 layout is supported. Matching lengths
do not verify instructions, relocations, other unwind handlers or metadata.
"""
import argparse
from collections import Counter
import json
from pathlib import Path
import struct

import pefile

import audit_relocs
import verify_match as vm


class HandlerIndex:
    def __init__(self, pe):
        self.pe = pe
        self.base = pe.OPTIONAL_HEADER.ImageBase
        table = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
        raw = pe.get_data(table.VirtualAddress, table.Size)
        self.entries = {begin: (end, unwind) for begin, end, unwind in struct.iter_unpack("<III", raw)}

    def words(self, rva, count):
        return struct.unpack("<" + "I" * count, self.pe.get_data(rva, count * 4))

    def catch(self, va):
        """Follow UNWIND_INFO, FuncInfo, TryBlockMapEntry and HandlerType."""
        _, unwind = self.entries[va - self.base]
        flags, _, codes, _ = self.pe.get_data(unwind, 4)
        if flags & 7 != 1 or flags & 0x20 or not flags & 0x18:
            raise ValueError("Expected an unchained v1 exception handler")
        # Unwind codes occupy two bytes each and end on a DWORD boundary.
        _, info = self.words(unwind + 4 + ((codes + 1) // 2) * 4, 2)
        magic, _, _, count, blocks = self.words(info, 5)
        if magic != 0x19930522 or count != 1:
            raise ValueError("Expected one FH3 try block")
        _, _, _, catches, handlers = self.words(blocks, 5)
        if catches != 1:
            raise ValueError("Expected one catch")
        _, _, _, start, _ = self.words(handlers, 5)
        end, _ = self.entries[start]
        if end <= start:
            raise ValueError("Invalid handler length")
        return self.base + start, end - start


def inspect_function(index, directive, sections):
    symbol = directive.get("symbol")
    if not symbol:
        return None
    prefix = symbol + "$catch$"
    body = "__catch$" + symbol + "$"
    # The prologue's label is a basic block number, independent of the catch ordinal.
    headers = {name for name in sections if
               (name.startswith(prefix) and name[len(prefix):].isdigit()) or
               (symbol.startswith("?") and name.startswith("?catch$") and
                name.endswith("@?0?" + symbol + "@4HA"))}
    bodies = {name for name in sections if name.startswith(body)}
    names = headers | bodies
    if not names:
        return None
    row = dict(va=directive["va"], symbol=symbol, status="unsupported")
    if len(headers) != 1 or bodies != {body + "0"}:
        return dict(row, reason="Expected one split COFF catch")
    compiled = sum(len(sections[name]["bytes"]) for name in names)
    try:
        handler, target = index.catch(int(row["va"], 16))
    except (ValueError, KeyError, struct.error, pefile.PEFormatError) as error:
        return dict(row, reason=str(error))
    return dict(row, handler=hex(handler), compiled=compiled, target=target,
                status="same_length" if target == compiled else "different_length")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("units", nargs="*", type=Path, help="Default is the full src tree")
    parser.add_argument("--json", type=Path)
    args = parser.parse_args()
    cfg = vm.load_config()
    src = (vm.ROOT / cfg["paths"]["src_dir"]).resolve()
    objects = vm.ROOT / cfg["paths"]["build_dir"] / "obj"
    with pefile.PE(str(vm.ROOT / cfg["binary_path"]), fast_load=True) as pe:
        index = HandlerIndex(pe)
        rows = []
        skipped = 0
        for source in args.units or sorted(src.rglob("*.cpp")):
            source = source.resolve()
            _, _, linked, directives = vm.parse_directives(source)
            if linked:
                skipped += 1
                continue
            obj = audit_relocs.audit_object_path(source, src, objects)
            if not obj.is_file() or obj.stat().st_mtime_ns < source.stat().st_mtime_ns:
                parser.error(f"Recompile with audit_relocs.py --compile --strict first: {source}")
            if b"$catch$" not in obj.read_bytes():
                continue
            sections = audit_relocs.parse_coff_with_strings(obj)
            for directive in directives:
                row = inspect_function(index, directive, sections)
                if row:
                    rows.append(dict(row, source=source.relative_to(vm.ROOT).as_posix()))
    if args.json:
        args.json.write_text(json.dumps(rows, indent=2) + "\n", encoding="utf-8")
    print(f"Split catch blocks: {len(rows)}, linked units excluded: {skipped}")
    for row in rows:
        if row["status"] != "same_length":
            print(row["va"], row["symbol"], row["status"], row.get("reason") or
                  f'{row["compiled"]} compiled vs {row["target"]} target')
    print(dict(Counter(row["status"] for row in rows)))
    return int(any(row["status"] != "same_length" for row in rows))


if __name__ == "__main__":
    raise SystemExit(main())
