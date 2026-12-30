"""Check the name buffers and exit callbacks of data map registrations."""
import struct
from dataclasses import dataclass

from script_cleanup import relocate_cleanup

DESTRUCTOR = 0x1405A81D0


@dataclass(frozen=True)
class NameStorage:
    storage: int
    cleanup: int
    label: bytes

    def validate(self, va, body, code, functions, pe):
        names = {item["target"] for item in body["relocs"]
                 if item["target"].endswith("@4UNames@DataMapStorage@@A")}
        if len(names) != 1:
            raise ValueError(f"Missing or ambiguous data map name buffer at {va:#x}")
        symbol = names.pop()
        name = "??__F" + symbol[1:-len("4UNames@DataMapStorage@@A")] + "YAXXZ"
        live = False
        registered = False
        for i, item in enumerate(body["relocs"]):
            off = item["offset"]
            if item["target"] == symbol:
                data = item["const_bytes"]
                if (item["type"] not in range(4, 10) or item["size"] != 4 or
                        data != struct.pack("<QQ", 0, len(self.label))):
                    raise ValueError(f"Expected initialized name buffer for {symbol}")
                addend, = struct.unpack_from("<i", body["bytes"], off)
                target = va + off + item["type"] + struct.unpack_from("<i", code, off)[0]
                if target != self.storage + addend or not 0 <= addend < 48:
                    raise ValueError(f"Invalid data map buffer reference at {va:#x}+{off:#x}")
                live = True
            if item["target"] != name:
                continue
            pair = body["relocs"][i:i + 2]
            if (registered or len(pair) != 2 or pair[1]["target"] != "atexit" or
                    pair[1]["offset"] != off + 5 or off < 3 or
                    any(x["type"] != 4 or x["size"] != 4 for x in pair) or
                    body["bytes"][off-3:off+9] != bytes.fromhex("48 8d 0d 00 00 00 00 e8 00 00 00 00") or
                    code[off-3:off] != b"\x48\x8d\x0d" or code[off+4] != 0xe8 or
                    va + off + 4 + struct.unpack_from("<i", code, off)[0] != self.cleanup):
                raise ValueError(f"Invalid cleanup registration at {va:#x}+{off:#x}")
            registered = True
        if not (registered and live and name in functions):
            raise ValueError(f"Missing data map cleanup for {va:#x}")
        base = pe.OPTIONAL_HEADER.ImageBase
        relocated = relocate_cleanup(functions[name], self.cleanup, {
            symbol: self.storage, "PhysPtrVector_Dtor": DESTRUCTOR,
        })
        if len(relocated) != 12 or pe.get_data(self.cleanup - base, 12) != relocated:
            raise ValueError(f"Data map destructor differs at {self.cleanup:#x}")
        return {name: self.cleanup}


def load(path, pe):
    base = pe.OPTIONAL_HEADER.ImageBase
    sections = {s.Name.rstrip(b"\0"): s for s in pe.sections}
    records = {}
    callbacks = set()
    objects = set()
    for line in path.read_text(encoding="ascii").splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        owner, data, callback, text = line.split()
        va, addr, dest = (int(x, 16) for x in (owner, data, callback))
        label = text.encode("ascii")
        if va in records or dest in callbacks or addr in objects or addr % 8 or dest % 16:
            raise ValueError(f"Invalid or duplicate name buffer record at {owner}")
        storage = pe.get_data(addr - base, 48)
        if len(storage) != 48:
            raise ValueError(f"Truncated data map name buffer at {owner}")
        pointer, = struct.unpack_from("<Q", storage)
        for sec, start, length in [(b".data", addr, 48), (b".text", dest, 12),
                                    (b".rdata", pointer, len(label) + 1)]:
            segment = sections[sec]
            offset = start - base - segment.VirtualAddress
            if offset < 0 or offset + length > segment.Misc_VirtualSize:
                raise ValueError(f"Invalid data map section for {owner}")
        if (storage[8:] != struct.pack("<Q", len(label)) + bytes(32) or
                pe.get_data(pointer - base, len(label) + 1) != label + b"\0"):
            raise ValueError(f"Invalid data map class name or initial state at {owner}")
        records[va] = NameStorage(addr, dest, label)
        callbacks.add(dest)
        objects.add(addr)
    ordered = sorted(objects)
    if any(b - a < 48 for a, b in zip(ordered, ordered[1:])):
        raise ValueError("Overlapping data map name storage")
    return records
