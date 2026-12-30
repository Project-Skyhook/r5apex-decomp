"""Audit x64 function-local initialization guards in object files and linked units."""
import re
import struct
from collections import Counter, defaultdict

import capstone
from capstone.x86 import X86_REG_CH, X86_REG_CL, X86_REG_CX, X86_REG_ECX, X86_REG_RCX

from audit_relocs import RUNTIME_TARGETS


def load_guards(path, pe):
    base = pe.OPTIONAL_HEADER.ImageBase
    ranges = [(base + section.VirtualAddress + section.SizeOfRawData,
               base + section.VirtualAddress + section.Misc_VirtualSize)
              for section in pe.sections if section.Name.rstrip(b"\0") == b".data"
              and section.Characteristics & 0x80000000]
    owners = {}
    for line in path.read_text(encoding="ascii").splitlines():
        if not line or line.startswith("#"):
            continue
        va, *guards = (int(value, 16) for value in line.split())
        if va in owners or not guards or len(set(guards)) != len(guards):
            raise ValueError(f"Duplicate or empty guard record at {va:#x}")
        for guard in guards:
            if guard % 4 or not any(lo <= guard and guard + 4 <= hi for lo, hi in ranges):
                raise ValueError(f"Invalid guard storage at {guard:#x}")
        owners[va] = guards
    return owners


def runtime_call(decoder, va, code, start, calls):
    """Follow the first argument from a guard LEA to its thread runtime call."""
    # A large initializer can schedule several stores between the two.
    for ins in decoder.disasm(code[start:start + 1024], va + start):
        if ins.mnemonic == "call":
            if ins.size != 5 or ins.bytes[0] != 0xe8:
                break
            offset = ins.address + 1 - va
            name = calls.get(offset)
            dest = va + offset + 4 + struct.unpack_from("<i", code, offset)[0]
            if name in ("_Init_thread_header", "_Init_thread_footer") and dest == RUNTIME_TARGETS[name]:
                return name
            break
        if ins.group(capstone.CS_GRP_JUMP) or ins.group(capstone.CS_GRP_RET):
            break
        if set(ins.regs_access()[1]) & {X86_REG_RCX, X86_REG_ECX, X86_REG_CX, X86_REG_CL, X86_REG_CH}:
            break
    raise ValueError(f"Missing guard runtime call after {va + start:#x}")


def guard_targets(va, body, code, addresses, *, linked_addresses=None):
    """Bind each local guard to its recorded address and require matching entry and exit calls."""
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    decoder.detail = True
    calls = {r["offset"]: r["target"] for r in body["relocs"] if r["type"] == 4}
    uses = defaultdict(Counter)
    names = {}
    for rel in sorted(body["relocs"], key=lambda r: r["offset"]):
        name = rel["target"]
        if not name.startswith("?$TSS"):
            continue
        off = rel["offset"]
        if not name.endswith("@4HA") or rel["size"] != 4 or off < 2 or off + 4 > len(code):
            raise ValueError(f"Invalid guard operand for {name} at {va:#x}")
        if linked_addresses is None:
            if rel["const_bytes"] is not None or body["bytes"][off:off + 4] != bytes(4):
                raise ValueError(f"Invalid guard operand for {name} at {va:#x}")
        elif linked_addresses.get(off) != name:
            raise ValueError(f"Unverified linked guard at {va + off:#x}")
        if rel["type"] == 4 and code[off - 3:off] == b"\x48\x8d\x0d":
            role = runtime_call(decoder, va, code, off + 4, calls)
            if role == "_Init_thread_header" and name not in names:
                if len(names) >= len(addresses):
                    raise ValueError(f"Extra guard at {va:#x}")
                names[name] = addresses[len(names)]
        elif rel["type"] == 4 and code[off - 2:off] in (b"\x39\x05", b"\x8b\x05"):
            role = "read"
        elif rel["type"] == 5 and code[off - 2:off] == b"\x83\x3d" and code[off + 4:off + 5] == b"\xff":
            role = "test"
        else:
            raise ValueError(f"Unexpected guard use at {va + off:#x}")
        uses[name][role] += 1
    if len(names) != len(addresses) or names.keys() != uses.keys():
        raise ValueError(f"Guard inventory mismatch at {va:#x}")
    for name, count in uses.items():
        entries = count["_Init_thread_header"]
        if (entries != count["_Init_thread_footer"] or count["test"] == 0
                or count["read"] + count["test"] != 2 * entries):
            raise ValueError(f"Incomplete guard sequence for {name} at {va:#x}")
    return names


def linked_guard_targets(va, body, code, addresses, link_map, symbol, image):
    """Verify zero-initialized storage and exact symbol identity before checking guard uses."""
    entries = defaultdict(list)
    for line in link_map.read_text(errors="replace").splitlines():
        match = re.match(r"^\s*([0-9A-Fa-f]{4}):\w+\s+(\S+)\s+([0-9A-Fa-f]{8,16})\s+", line)
        if match and ".ltcg_stubs.obj" not in line:
            entries[match[2]].append((int(match[1], 16), int(match[3], 16)))
    owners = [addr for name, locs in entries.items() for section, addr in locs
              if section == 1 and (name == symbol or name.startswith("?" + symbol + "@"))]
    if len(owners) != 1:
        raise ValueError(f"Missing or ambiguous linked guard owner {symbol}")
    verified = {}
    for rel in body["relocs"]:
        name = rel["target"]
        if not name.startswith("?$TSS"):
            continue
        off = rel["offset"]
        if len(entries[name]) != 1 or rel["is_stub"] or rel["type"] not in (4, 5):
            raise ValueError(f"Invalid linked guard symbol {name}")
        section, address = entries[name][0]
        storage = image.sections[section - 1]
        offset = address - image.OPTIONAL_HEADER.ImageBase - storage.VirtualAddress
        disp, = struct.unpack_from("<i", body["bytes"], off)
        if (address != owners[0] + off + rel["type"] + disp or address % 4
                or not storage.Characteristics & 0x80000000
                or not storage.SizeOfRawData <= offset <= storage.Misc_VirtualSize - 4):
            raise ValueError(f"Wrong linked guard base or storage for {name}")
        verified[off] = name
    targets = guard_targets(va, body, code, addresses, linked_addresses=verified)
    for rel in body["relocs"]:
        if rel["target"] in targets:
            off = rel["offset"]
            disp, = struct.unpack_from("<i", code, off)
            if va + off + rel["type"] + disp != targets[rel["target"]]:
                raise ValueError(f"Wrong image guard address at {va + off:#x}")
    return targets
