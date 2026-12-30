"""Verify the compiler-generated cleanup routines for static script bindings."""
import struct


# These bindings are initialized in place. Their address is passed as the
# second argument to the registration routine, without a constructor call.
DEFAULT_REGISTRATIONS = {
    0x1405AC130: 9,
    0x14087FEB0: 5,
    0x1409F6A30: 5,
    0x140C01EE0: 7,
    0x140C06B20: 1,
    0x140C0BB80: 4,
    0x140C29420: 1,
    0x140C35460: 15,
    0x140C4CC80: 20,
    0x140D0BAF0: 3,
    0x140E0BDE0: 3,
    0x140E23AF0: 5,
    0x140E40530: 16,
    0x140FBD4F0: 2,
    0x1410464A0: 3,
}

INITIALIZED_REGISTRATIONS = {
    0x1407A01E0: 5,
    0x140830850: 5,
    0x140830D20: 4,
    0x140833EA0: 11,
    0x140834A00: 7,
    0x140874880: 7,
    0x140893C30: 2,
    0x14089EC20: 16,
    0x1408A36D0: 5,
}

INLINE_REGISTRATIONS = {
    0x1402B75D0: 5,
    0x140C38D80: 5,
    **INITIALIZED_REGISTRATIONS,
    **DEFAULT_REGISTRATIONS,
    0x1407FDBC0: 33,
    0x1407F1F80: 19,
    0x14077FEC0: 11,
    0x140752BC0: 9,
    0x14062E8C0: 8,
    0x140702D30: 9,
    0x14077FA50: 4,
    0x1406408C0: 2,
    0x140976810: 3,
    0x1409A83A0: 21,
    0x1409A61E0: 9,
    0x1409A9420: 9,
    0x14088B690: 12,
    0x140784ED0: 18,
    0x140BB9ED0: 4,
    0x140B75920: 19,
    0x140BB97F0: 2,
    0x140BBA250: 2,
    0x140B83010: 20,
    0x140BB6AF0: 32,
    0x140B71370: 2,
    0x140871830: 1,
    0x140834FE0: 50,
    0x140C19BB0: 13,
    0x1409D8DA0: 2,
    0x1409D9910: 1,
    0x1409DD1A0: 4,
    0x140FA05C0: 4,
    0x140FA15C0: 3,
    0x140FA53D0: 6,
    0x140FB9620: 5,
    0x140FEA950: 1,
    0x140BFEAB0: 1,
    0x140BB9B40: 2,
    0x140E48370: 1,
    0x140CB8EF0: 47,
    0x141042340: 21,
    0x14082DA70: 32,
    0x1408BA710: 27,
}

# The registration routines construct distinct local statics. Their exit
# callbacks are emitted separately and are outside the game function totals.
REGISTRATIONS = {
    **INLINE_REGISTRATIONS,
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


def inline_initializers(va, body):
    """Pair a local static with its guard, registration argument and exit callback."""
    code = body["bytes"]
    relocs = body["relocs"]
    initializers = []
    pending = None
    arguments = {}
    guards = {}
    callbacks = {}
    for i, operand in enumerate(relocs):
        name = operand["target"]
        off = operand["offset"]
        if code[off-3:off] == b"\x48\x8d\x15" and name.startswith("?") and "@4U" in name:
            if pending is not None:
                raise ValueError(f"Overwritten registration argument at {va:#x}+{off:#x}")
            pending = operand
        if name in ("Register_141058EA0", "_Init_thread_header", "_Init_thread_footer", "atexit"):
            if (operand["type"] != 4 or operand["size"] != 4 or off < 1 or
                    code[off-1:off] != b"\xe8" or code[off:off+4] != bytes(4)):
                raise ValueError(f"Invalid call to {name} at {va:#x}+{off:#x}")
        if name == "Register_141058EA0":
            if pending is None or pending["target"] in arguments:
                raise ValueError(f"Invalid registration argument at {va:#x}+{off:#x}")
            arguments[pending["target"]] = pending
            pending = None
        if name == "_Init_thread_header":
            if i < 1 or i + 1 >= len(relocs):
                raise ValueError(f"Incomplete guard at {va:#x}")
            guard = relocs[i-1]
            key = guard["target"]
            if (not key.startswith("?$TSS") or key in guards or
                    relocs[i+1]["target"] != key):
                raise ValueError(f"Invalid guard at {va:#x}+{off:#x}")
            guards[key] = guard
        if name.startswith("??__F") and name.endswith("YAXXZ"):
            if name in callbacks:
                raise ValueError(f"Duplicate callback {name}")
            callbacks[name] = operand
        if name == "atexit":
            if len(callbacks) != 1 or i + 2 >= len(relocs):
                raise ValueError(f"Missing exit callback at {va:#x}+{off:#x}")
            callback, cleanup = callbacks.popitem()
            local = callback[5:-5]
            key = relocs[i+1]["target"]
            if (key not in guards or relocs[i+2]["target"] != "_Init_thread_footer" or
                    "@" not in local or not key.endswith("@" + local.split("@", 1)[1] + "4HA")):
                raise ValueError(f"Wrong guard for {callback}")
            lock = guards.pop(key)
            if lock["offset"] >= cleanup["offset"]:
                raise ValueError(f"Misplaced guard for {callback}")
            initializers.append((lock, local, cleanup))
    if pending or guards or callbacks:
        raise ValueError(f"Incomplete static registration at {va:#x}")
    return initializers, arguments


def static_bindings(va, body):
    initializers, arguments = inline_initializers(va, body)
    plain = "StaticBinding@ScriptRegistration@@A"
    initialized = "InitializedBinding@ScriptRegistration@@A"
    dynamic = "ScriptFuncBinding@W10RegDyn@detail_reg_dyn@@A"
    default = "DefaultBinding@ScriptRegistration@@A"
    runtime = "RuntimeBinding@ScriptRegistration@@A"
    client = "ScriptFuncBindingDyn@ClientScriptRegistration@@A"
    types = {
        0x1407FDBC0: (plain, "ScriptFuncBindingCtor@W10ParticleReg@@A"),
        0x14088B690: (initialized, "ScriptFuncBindingDyn@ClientCommonInputReg@@A"),
        0x140784ED0: (initialized,),
        0x140BB9ED0: (initialized,),
        0x140B75920: (initialized,),
        0x140BB97F0: (dynamic,),
        0x140BBA250: (dynamic,),
        0x140B83010: (initialized, "ScriptFuncBindingDyn@W10RegFx@detail_reg_fx@@A"),
        0x140BB6AF0: (initialized, "ScriptFuncBindingDyn@W10RegPlaylist@detail_reg_playlist@@A"),
        0x140B71370: (initialized,),
        0x140871830: ("Entry@ClientScript@@A",),
        0x140834FE0: ("Entry@ClientScript@@A", "RuntimeEntry@GameRulesScript@src_u2@@A",
                      "InlineEntry@GameRulesScript@src_u2@@A"),
        0x140C19BB0: ("Entry@NetworkVariables@src_u5@@A", "DynamicEntry@NetworkVariables@src_u5@@A"),
        0x140BFEAB0: ("Entry@ServerFreefallScript@src_m4@@A",),
        0x140BB9B40: ("ScriptFuncBinding@TrainingBindings@src_m7@@A",),
        0x140E48370: ("Entry@FileNotificationsScript@@A",),
        0x140CB8EF0: (default, runtime),
        0x141042340: (default, runtime),
        0x1402B75D0: (runtime,),
        0x140C38D80: ("RuntimeEntry@DamageDefScript@@A",),
        0x14082DA70: (initialized, client),
        0x1408BA710: (initialized, client),
    }.get(va, (plain,))
    if va in INITIALIZED_REGISTRATIONS:
        types = (initialized,)
    if va in DEFAULT_REGISTRATIONS:
        types = (default,)
    for lock, local, cleanup in initializers:
        candidates = ["?" + local + "4U" + kind for kind in types]
        matches = [symbol for symbol in candidates if symbol in arguments]
        if len(matches) != 1:
            raise ValueError(f"Missing or ambiguous binding for {local}")
        yield lock, arguments.pop(matches[0]), cleanup
    if arguments:
        raise ValueError(f"Unpaired registration arguments at {va:#x}")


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

    @staticmethod
    def constructed_bindings(va, relocs):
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

            yield lock, binding, cleanup

    def check(self, va, body, target, functions):
        """Require a unique guard and a fully relocated callback for each binding."""
        names = {}
        count = 0
        inline = va in INLINE_REGISTRATIONS
        initializers = static_bindings(va, body) if inline else self.constructed_bindings(va, body["relocs"])
        for lock, binding, cleanup in initializers:
            guard, symbol, name = (op["target"] for op in (lock, binding, cleanup))
            for operand in (lock, binding, cleanup):
                offset = operand["offset"]
                lea = bytes.fromhex("48 8d 15" if inline and operand is binding else "48 8d 0d")
                if (operand["type"] != 4 or operand["size"] != 4 or offset < 3 or
                        target[offset-3:offset] != lea or body["bytes"][offset-3:offset] != lea or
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
