"""Verify the compiler-generated cleanup routines for static script bindings."""
import struct


# The registration routines construct distinct local statics. Their exit
# callbacks are emitted separately and are outside the game function totals.
REGISTRATIONS = {
    0x1408CEF60: 94,
    0x1408D6640: 134,
    0x1408310C0: 54,
    0x140774A00: 168,
    0x140791B80: 274,
    0x1409908B0: 204,
    0x140BBA540: 78,
    0x140C61E50: 101,
    0x140C693F0: 119,
    0x140E496C0: 143,
}
CONSTRUCTOR = "??0ScriptFuncBinding@ScriptRegistration@@QEAA@XZ"


def relocate_cleanup(body, address, targets):
    """Place a COFF exit callback at its image address and resolve every operand."""
    code = bytearray(body["bytes"])
    used = set()
    end = 0
    for relocation in sorted(body["relocs"], key=lambda r: r["offset"]):
        offset = relocation["offset"]
        name = relocation["target"]
        if (relocation["type"] != 4 or relocation["size"] != 4 or
                not end <= offset <= len(code) - 4 or name not in targets):
            raise ValueError(f"Unexpected cleanup relocation {name} at {address:#x}+{offset:#x}")
        end = offset + 4
        used.add(name)
        addend, = struct.unpack_from("<i", code, offset)
        struct.pack_into("<i", code, offset, targets[name] + addend - address - end)
    if used != targets.keys():
        raise ValueError(f"Missing cleanup operands at {address:#x}")
    return bytes(code)


class BindingAudit:
    def __init__(self, pe):
        self.pe = pe
        self.base = pe.OPTIONAL_HEADER.ImageBase
        sections = {s.Name.rstrip(b"\0"): s for s in pe.sections}
        data = sections[b".data"]
        self.lo = self.base + data.VirtualAddress
        self.hi = self.lo + data.Misc_VirtualSize
        # Use the exception directory, excluding the section's trailing padding.
        directory = pe.OPTIONAL_HEADER.DATA_DIRECTORY[3]
        records = pe.get_data(directory.VirtualAddress, directory.Size)
        self.sizes = {self.base + start: end - start
                      for start, end, _ in struct.iter_unpack("<III", records)}
        self.callbacks = set()
        self.storage = []
        self.owners = set()
        self.byte_count = 0

    def check(self, va, body, target, functions):
        """Pair each constructor's object and guard with its own atexit callback."""
        names = {}
        relocs = body["relocs"]
        count = 0
        for index, ctor in enumerate(relocs):
            if ctor["target"] != CONSTRUCTOR:
                continue
            if index < 4 or index + 4 >= len(relocs):
                raise ValueError(f"Incomplete initializer at {va:#x}")
            lock, enter, test, binding, _, cleanup, register, unlock, leave = relocs[index-4:index+5]
            symbol = binding["target"]
            guard = lock["target"]
            name = cleanup["target"]
            if (not name.startswith("??__F") or not name.endswith("YAXXZ") or
                    symbol != "?" + name[5:-5] + "4UScriptFuncBinding@ScriptRegistration@@A" or
                    not guard.startswith("?$TSS") or test["target"] != guard or unlock["target"] != guard or
                    enter["target"] != "_Init_thread_header" or leave["target"] != "_Init_thread_footer" or
                    register["target"] != "atexit"):
                raise ValueError(f"Unexpected initialization sequence for {name}")

            # Registration passes the binding address to its constructor, then
            # the callback to atexit. Neither LEA may have a nonzero addend.
            for operand in (lock, binding, cleanup):
                offset = operand["offset"]
                if (operand["type"] != 4 or target[offset-3:offset] != b"\x48\x8d\x0d" or
                        body["bytes"][offset:offset+4] != bytes(4)):
                    raise ValueError(f"Invalid initializer operand at {va:#x}+{offset:#x}")
                address = va + offset + 4 + struct.unpack_from("<i", target, offset)[0]
                if operand["target"] in names:
                    raise ValueError(f"Repeated initializer for {operand['target']}")
                names[operand["target"]] = address

            self.storage.extend([(names[guard], 4), (names[symbol], 0x68)])
            address = names[name]
            if name not in functions or address in self.callbacks or address not in self.sizes:
                raise ValueError(f"Missing or duplicate exit callback at {address:#x}")
            code = relocate_cleanup(functions[name], address, {
                symbol: names[symbol],
                "g_pMemAlloc_14D40B538": 0x14D40B538,
                "CreateGlobalMemAlloc_140462930": 0x140462930,
            })
            size = self.sizes[address]
            if len(code) != size or code != self.pe.get_data(address - self.base, size):
                raise ValueError(f"Script binding cleanup differs at {address:#x}")
            self.callbacks.add(address)
            self.byte_count += size
            count += 1
        if count != REGISTRATIONS[va]:
            raise ValueError(f"Expected {REGISTRATIONS[va]} script bindings at {va:#x}, got {count}")
        self.owners.add(va)
        return names

    def finish(self):
        if self.owners != REGISTRATIONS.keys():
            raise ValueError("Missing script registration units")
        self.check_storage()
        print(f"Script binding cleanup: {len(self.callbacks)} exact exit callbacks, "
              f"{self.byte_count:,} fully relocated bytes")

    def check_storage(self):
        end = self.lo
        for address, size in sorted(self.storage):
            if address < end or address + size > self.hi or address % min(size, 8):
                raise ValueError(f"Overlapping or invalid binding storage at {address:#x}")
            end = address + size
