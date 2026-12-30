"""Validate storage for function-local prediction and network property tables."""
import struct
from dataclasses import dataclass

import capstone


@dataclass(frozen=True)
class RegistrationArray:
    address: int
    stride: int
    count: int

    @property
    def end(self):
        return self.address + self.stride * self.count

    def validate(self, initializer, code, symbol, body):
        # Registration passes the first real record, skipping the sentinel.
        # Decode the executable independently of the object relocation list.
        decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
        addresses = []
        pointers = set()
        counts = set()
        for ip, size, mnemonic, operands in decoder.disasm_lite(code, initializer):
            if "rip" not in operands:
                continue
            if mnemonic == "lea":
                address = ip + size + struct.unpack_from("<i", code, ip - initializer + size - 4)[0]
                if self.address <= address < self.end:
                    addresses.append(address)
            elif mnemonic == "mov" and operands.startswith("qword ptr [rip") and operands.endswith(", rax"):
                pointers.add(ip + size + struct.unpack_from("<i", code, ip - initializer + size - 4)[0])
            elif mnemonic == "mov" and operands.startswith("dword ptr [rip") and size == 10:
                displacement, count = struct.unpack_from("<iI", code, ip - initializer + 2)
                if count == self.count - 1:
                    counts.add(ip + size + displacement)

        if not addresses or addresses[0] != self.address + self.stride:
            raise ValueError(f"Invalid first registration record at {initializer:#x}")
        if self.stride == 128:
            if len(addresses) != 1 or not any(pointer + 8 in counts for pointer in pointers):
                raise ValueError(f"Invalid prediction map count or pointer at {initializer:#x}")
            local = "fields"
        else:
            if set(addresses) != set(range(self.address, self.end, self.stride)):
                raise ValueError(f"Incomplete property table at {initializer:#x}")
            local = "props"

        # Only the private array defined inside this exact initializer qualifies.
        prefix = f"?{local}@?1??{symbol}@@9@4PAU"
        names = set()
        records = set()
        for rel in body["relocs"]:
            name = rel["target"]
            if not name.startswith(prefix):
                continue
            if rel["const_bytes"] is not None or not 4 <= rel["type"] <= 9:
                raise ValueError(f"Unexpected registration relocation for {name}")
            offset, = struct.unpack_from("<i", body["bytes"], rel["offset"])
            if not 0 <= offset < self.end - self.address:
                raise ValueError(f"Out-of-range registration field for {name}")
            names.add(name)
            records.add(offset // self.stride)
        if len(names) != 1:
            raise ValueError(f"Missing or ambiguous registration symbol at {initializer:#x}")
        if records != set(range(self.count)):
            raise ValueError(f"Unexpected registration record count at {initializer:#x}")
        return {names.pop(): self.address}


def load_arrays(path, pe):
    image = pe.OPTIONAL_HEADER.ImageBase
    ranges = [(image + section.VirtualAddress + section.SizeOfRawData,
               image + section.VirtualAddress + section.Misc_VirtualSize)
              for section in pe.sections if section.Name.rstrip(b"\0") == b".data"
              and section.Characteristics & 0x80000000]
    arrays = {}
    for line in path.read_text(encoding="ascii").splitlines():
        if not line or line.startswith("#"):
            continue
        va, address, stride, count = (int(value, 0) for value in line.split())
        array = RegistrationArray(address, stride, count)
        if (va in arrays or address % 16 or stride not in (104, 128, 136) or count < 2
                or not any(lo <= address < array.end <= hi for lo, hi in ranges)):
            raise ValueError(f"Invalid registration storage at {va:#x}")
        arrays[va] = array
    previous_end = 0
    for array in sorted(arrays.values(), key=lambda item: item.address):
        if array.address < previous_end:
            raise ValueError(f"Overlapping registration arrays at {array.address:#x}")
        previous_end = array.end
    return arrays
