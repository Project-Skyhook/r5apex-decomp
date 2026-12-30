"""Check the name buffers and exit callbacks of data map registrations."""
import struct
from dataclasses import dataclass

from script_cleanup import relocate_cleanup

CONSTRUCTOR = 0x1405A8190
DESTRUCTOR = 0x1405A81D0


@dataclass(frozen=True)
class NameStorage:
    storage: int
    cleanup: int
    label: bytes
    dynamic: bool = False
    cleanup_only: bool = False

    def validate_storage(self, symbol, initializers):
        section, start = initializers[symbol]
        refs = [(offset - start, target, kind) for offset, target, kind in section["named_relocs"]
                if start <= offset < start + 48]
        if start + 48 > section["size"]:
            raise ValueError(f"Truncated storage for {symbol}")
        if self.dynamic:
            if section["name"] != ".bss" or refs or section["bytes"]:
                raise ValueError(f"Expected zero-initialized name buffer for {symbol}")
            return
        if (section["name"] != ".data" or len(refs) != 1 or refs[0][0] or refs[0][2] != 1 or
                section["bytes"][start:start+48] != struct.pack("<QQ", 0, len(self.label)) + bytes(32)):
            raise ValueError(f"Invalid data map initializer for {symbol}")
        self.validate_literal(refs[0][1], initializers)

    def validate_literal(self, target, initializers):
        section, start = initializers[target]
        if (section["name"] != ".rdata" or
                section["bytes"][start:start+len(self.label)+1] != self.label + b"\0"):
            raise ValueError(f"Invalid data map class name for {target}")

    def validate(self, va, body, code, functions, pe, initializers):
        suffix = "4U" + ("DynamicNames" if self.dynamic else "Names") + "@DataMapStorage@@A"
        refs = body["relocs"]
        if self.cleanup_only:
            refs = [reloc for item in refs if item["target"].startswith("??__F")
                    for reloc in functions[item["target"]]["relocs"]]
        names = {item["target"] for item in refs
                 if item["target"].endswith("@" + suffix)}
        if len(names) != 1:
            raise ValueError(f"Missing or ambiguous data map name buffer at {va:#x}")
        symbol = names.pop()
        self.validate_storage(symbol, initializers)
        name = "??__F" + symbol[1:-len(suffix)] + "YAXXZ"
        live = False
        registered = False
        for i, item in enumerate(body["relocs"]):
            off = item["offset"]
            if item["target"] == symbol:
                data = item["const_bytes"]
                expected = None if self.dynamic else struct.pack("<QQ", 0, len(self.label))
                if item["type"] not in range(4, 10) or item["size"] != 4 or data != expected:
                    raise ValueError(f"Expected initialized name buffer for {symbol}")
                addend, = struct.unpack_from("<i", body["bytes"], off)
                target = va + off + item["type"] + struct.unpack_from("<i", code, off)[0]
                if target != self.storage + addend or not 0 <= addend < 48:
                    raise ValueError(f"Invalid data map buffer reference at {va:#x}+{off:#x}")
                live = True
            if item["target"] != name:
                continue
            if self.dynamic:
                args = body["relocs"][i-3:i]
                if (len(args) != 3 or args[1]["target"] != symbol or args[2]["target"] != "InitTextSource" or
                        [x["offset"] - off for x in args] != [-19, -12, -7] or
                        any(x["type"] != 4 or x["size"] != 4 for x in args) or
                        body["bytes"][off-22:off-3] != bytes.fromhex(
                            "48 8d 15 00 00 00 00 48 8d 0d 00 00 00 00 e8 00 00 00 00") or
                        va + off - 3 + struct.unpack_from("<i", code, off-7)[0] != CONSTRUCTOR):
                    raise ValueError(f"Invalid data map name construction at {va:#x}")
                self.validate_literal(args[0]["target"], initializers)
                ptr = va + off - 15 + struct.unpack_from("<i", code, off-19)[0]
                if pe.get_data(ptr - pe.OPTIONAL_HEADER.ImageBase, len(self.label) + 1) != self.label + b"\0":
                    raise ValueError(f"Wrong data map class name at {va:#x}")
            pair = body["relocs"][i:i + 2]
            if (registered or len(pair) != 2 or pair[1]["target"] != "atexit" or
                    pair[1]["offset"] != off + 5 or off < 3 or
                    any(x["type"] != 4 or x["size"] != 4 for x in pair) or
                    body["bytes"][off-3:off+9] != bytes.fromhex("48 8d 0d 00 00 00 00 e8 00 00 00 00") or
                    code[off-3:off] != b"\x48\x8d\x0d" or code[off+4] != 0xe8 or
                    va + off + 4 + struct.unpack_from("<i", code, off)[0] != self.cleanup):
                raise ValueError(f"Invalid cleanup registration at {va:#x}+{off:#x}")
            registered = True
        if not (registered and (live or self.cleanup_only) and name in functions):
            raise ValueError(f"Missing data map cleanup for {va:#x}")
        base = pe.OPTIONAL_HEADER.ImageBase
        relocated = relocate_cleanup(functions[name], self.cleanup, {
            symbol: self.storage, "PhysPtrVector_Dtor": DESTRUCTOR,
        })
        if len(relocated) != 12 or pe.get_data(self.cleanup - base, 12) != relocated:
            raise ValueError(f"Data map destructor differs at {self.cleanup:#x}")
        return {name: self.cleanup, symbol: self.storage}


def load(path, pe):
    base = pe.OPTIONAL_HEADER.ImageBase
    sections = {s.Name.rstrip(b"\0"): s for s in pe.sections}
    records = {}
    callbacks = set()
    objects = set()
    for line in path.read_text(encoding="ascii").splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        owner, data, callback, text, *options = line.split()
        if options and options != ["cleanup_only"]:
            raise ValueError(f"Invalid data map options for {owner}")
        va, addr, dest = (int(x, 16) for x in (owner, data, callback))
        label = text.encode("ascii")
        if va in records or dest in callbacks or addr in objects or addr % 8 or dest % 16:
            raise ValueError(f"Invalid or duplicate name buffer record at {owner}")
        checks = [(b".data", addr, 48), (b".text", dest, 12)]
        dynamic = addr - base >= sections[b".data"].VirtualAddress + sections[b".data"].SizeOfRawData
        if not dynamic:
            storage = pe.get_data(addr - base, 48)
            if len(storage) != 48:
                raise ValueError(f"Truncated data map name buffer at {owner}")
            pointer, = struct.unpack_from("<Q", storage)
            checks.append((b".rdata", pointer, len(label) + 1))
        for sec, start, length in checks:
            segment = sections[sec]
            offset = start - base - segment.VirtualAddress
            if offset < 0 or offset + length > segment.Misc_VirtualSize:
                raise ValueError(f"Invalid data map section for {owner}")
        if not dynamic and (storage[8:] != struct.pack("<Q", len(label)) + bytes(32) or
                            pe.get_data(pointer - base, len(label) + 1) != label + b"\0"):
            raise ValueError(f"Invalid data map class name or initial state at {owner}")
        if dynamic and options:
            raise ValueError(f"Missing dynamic name constructor for {owner}")
        records[va] = NameStorage(addr, dest, label, dynamic, bool(options))
        callbacks.add(dest)
        objects.add(addr)
    ordered = sorted(objects)
    if any(b - a < 48 for a, b in zip(ordered, ordered[1:])):
        raise ValueError("Overlapping data map name storage")
    return records
