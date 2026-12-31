"""Check COFF references and named imports in freshly verified units."""
import argparse
import json
import re
import struct
from collections import defaultdict
from pathlib import Path

import pefile
import datamap_cleanup
import registration_arrays
import script_cleanup
import static_guards
import verify_match as vm
from audit_relocs import RUNTIME_TARGETS, audit_object_path, identifier_address, named_function_address


# Global allocator references used by the platform and inlined container cleanup.
ALLOCATOR_TARGETS = {
    "g_entityAllocator": 0x14D40B538,
    "g_pMemAlloc": 0x14D40B538,
    "g_nMemAllocLock": 0x16721507C,
    "g_pGlobalMemAllocInstance": 0x16A27E000,
    "g_bTimePeriodSet": 0x1696CC5B9,
    "g_GlobalMemAllocStorage": 0x167F4D240,
    "InitGlobalMemAllocStorage": 0x140461980,
    "CreateGlobalMemAlloc": 0x140462930,
}


def allocator_target(name):
    """Recognize the global allocator in units with local interface declarations."""
    if name == "?SizedDelete@@YAXPEAX_K@Z":
        return RUNTIME_TARGETS["operator_delete_sized"]
    match = re.fullmatch(
        r"\?(g_pMemAlloc|CreateGlobalMemAlloc)@(?:(?:\w+|\?A0x[\da-fA-F]+)@)*@"
        r"(3PEA[UV]\w+@.+EA|YAPEA[UV]\w+@.+XZ)", name)
    if match and (match[1] == "g_pMemAlloc") == match[2].startswith("3"):
        return ALLOCATOR_TARGETS[match[1]]
    return None


def unit_conflicts(file, uses):
    """All uses of a symbol in the same linkage scope must agree on its base."""
    return [dict(file=file, symbol=name,
                 bases={hex(address): locations for address, locations in entries.items()})
            for name, entries in uses.items() if len(entries) > 1]


def thread_epoch_offset(pe, base):
    """Validate the static initializer epoch against the TLS template and both CRT writers."""
    tls = pe.DIRECTORY_ENTRY_TLS.struct
    offset = 0x40
    start = tls.StartAddressOfRawData
    if (tls.EndAddressOfRawData - start < offset + 4 or
            pe.get_data(start - base + offset, 4) != struct.pack("<i", -0x80000000)):
        raise ValueError("Unexpected initial thread epoch in the TLS template")

    # Both routines load the TLS block and store the process epoch through
    # the same offset. Check their immediate operands independently of users.
    sources = set()
    for symbol, prefix, suffix, store in (
        ("_Init_thread_header", "41 b8", "48 8b 14 c8 8b 05", "41 89 04 10"),
        ("_Init_thread_footer", "41 b9", "4c 8b 04 d0 8b 05", "43 89 04 01"),
    ):
        va = RUNTIME_TARGETS[symbol]
        code = pe.get_data(va - base, 84)
        sequence = bytes.fromhex(prefix) + struct.pack("<I", offset) + bytes.fromhex(suffix)
        if code.count(sequence) != 1:
            raise ValueError(f"Unexpected TLS epoch access in {symbol}")
        end = code.index(sequence) + len(sequence) + 4
        if code[end:end + 4] != bytes.fromhex(store):
            raise ValueError(f"Missing TLS epoch store in {symbol}")
        sources.add(va + end + struct.unpack_from("<i", code, end - 4)[0])
    if len(sources) != 1:
        raise ValueError("Thread initializers read different process epochs")
    return offset


def material_mode_offset(pe, base):
    """Verify the queued material data index in two independent parameter readers."""
    tls = pe.DIRECTORY_ENTRY_TLS.struct
    start = tls.StartAddressOfRawData
    offset = 0x20
    if (tls.EndAddressOfRawData - start < offset + 4 or
            pe.get_data(start - base + offset, 4) != bytes(4)):
        raise ValueError("Unexpected material mode in the TLS template")

    # Check the block load, offset, signed index and indexed material data access.
    for va, block, index, slot, load, access, select in (
        (0x1403B0620, 0x35, 0x2B, 0x3E, 0x41, "49 63 04 09", "48 03 4c c3 40"),
        (0x1403B0990, 0x23, 0x30, 0x36, 0x3D, "4d 63 0c 09", "4e 03 54 cb 40"),
    ):
        code = pe.get_data(va - base, 0x50)
        if (code[block:block + 9] != bytes.fromhex("65 48 8b 04 25 58 00 00 00") or
                code[index:index + 6] != b"\x41\xb9" + struct.pack("<I", offset) or
                code[slot:slot + 3] != bytes.fromhex("48 8b 08") or
                code[load:load + 4] != bytes.fromhex(access) or
                code[0x4B:0x50] != bytes.fromhex(select)):
            raise ValueError(f"Unexpected material TLS access at {va:#x}")
    return offset


def job_thread_index_offset(pe, base):
    """Cross-check the TLS slot against two other users of the per-thread job cache."""
    offset = 8
    tls = pe.DIRECTORY_ENTRY_TLS.struct
    start = tls.StartAddressOfRawData
    if (tls.EndAddressOfRawData - start < offset + 4 or
            pe.get_data(start - base + offset, 4) != struct.pack("<I", 28)):
        raise ValueError("Unexpected job thread index in the TLS template")

    # Each reader loads the TLS index, scales it by the 64-byte cache stride,
    # adds the same cache base and reads a 16-bit queue cursor.
    for va, index, slot, access in (
        (0x14045B0D6, "44 8b c1 b9", "48 8b 10",
         "44 8b 0c 11 ba ff 07 00 00 49 c1 e1 06 4c 03 c8 45 0f b7 51 1e"),
        (0x14045CF74, "ba", "48 8b 08",
         "8b 14 0a 48 c1 e2 06 48 03 d0 0f b7 4a 1c 0f b7 42 1e"),
    ):
        prefix = (bytes.fromhex("65 48 8b 04 25 58 00 00 00 " + index) +
                  struct.pack("<I", offset) + bytes.fromhex(slot + " 48 8d 05"))
        displacement = 0x167F4CA40 - (va + len(prefix) + 4)
        expected = prefix + struct.pack("<i", displacement) + bytes.fromhex(access)
        if pe.get_data(va - base, len(expected)) != expected:
            raise ValueError(f"Unexpected job thread cache access at {va:#x}")
    return offset


def current_job_handle_offset(pe, base):
    """Check the scheduler's current handle against its writer and table lookup."""
    offset = 12
    tls = pe.DIRECTORY_ENTRY_TLS.struct
    start = tls.StartAddressOfRawData
    if (tls.EndAddressOfRawData - start < offset + 4 or
            pe.get_data(start - base + offset, 4) != bytes(4)):
        raise ValueError("Unexpected current job handle in the TLS template")

    # The scheduler saves the previous handle and installs the next one.
    block = bytes.fromhex("65 48 8b 04 25 58 00 00 00")
    index = struct.pack("<I", offset)
    writer = (block + bytes.fromhex("0f b6 4b 10 be") + index +
              bytes.fromhex("48 03 30 8b 2e 89 3e"))
    if pe.get_data(0x14045B9A8 - base, len(writer)) != writer:
        raise ValueError("Unexpected current job handle store")

    # The low 12 bits select a 64-byte job entry. Read its field at +0x28.
    va = 0x14045C013
    prefix = (block + b"\xb9" + index +
              bytes.fromhex("48 89 6c 24 30 48 8b 10 8b 04 11 48 8d 0d"))
    displacement = 0x167EE3E10 + 0x28 - (va + len(prefix) + 4)
    reader = (prefix + struct.pack("<i", displacement) +
              bytes.fromhex("25 ff 0f 00 00 48 c1 e0 06 8b 2c 08"))
    if pe.get_data(va - base, len(reader)) != reader:
        raise ValueError("Unexpected current job table lookup")
    return offset


def reference_address(target, base, va, off, kind):
    """Decode an image-relative jump table entry or a PC-relative displacement."""
    if kind == 3:  # IMAGE_REL_AMD64_ADDR32NB
        return base + struct.unpack_from("<I", target, off)[0]
    if 4 <= kind <= 9:
        return va + off + kind + struct.unpack_from("<i", target, off)[0]
    raise ValueError(f"Unsupported COFF reference type {kind}")


def record_external(uses, operand, code, target, base, va):
    """Record a referenced COFF external independently of its inferred name or type."""
    kind = operand["type"]
    if not operand["undefined_external"] or not 3 <= kind <= 9:
        return
    offset = operand["offset"]
    address = reference_address(target, base, va, offset, kind)
    addend, = struct.unpack_from("<i", code, offset)
    uses[operand["target"]][address - addend].append(f"{va:#x}+{offset:#x}")


def expected_address(symbol, code, offset, linked):
    """Only unlinked COFF operands contain an addend relative to the symbol."""
    if linked:
        return symbol
    return symbol + struct.unpack_from("<i", code, offset)[0]


def conflicting_base(bases, name, address, code, off):
    """Track a single symbol base per function without treating it as verified."""
    inferred = address - struct.unpack_from("<i", code, off)[0]
    first = bases.setdefault(name, inferred)
    return (first, inferred) if first != inferred else None


def is_local_label(name):
    # Switch tables may also point to a named C++ label. MSVC appends
    # a decimal discriminator. Its address must still be inside this body.
    return (name.startswith(("$LN", "$base$")) or
            re.fullmatch(r"\$[A-Za-z_]\w*\$[0-9]+", name, re.ASCII) is not None)


def local_label_target(va, relocation):
    """A compiler label belongs to its enclosing COFF function, even when names repeat."""
    offset = relocation.get("local_offset")
    return set() if offset is None else {va + offset}


def binding_targets(va, bindings, guards):
    """Cross-check the initializer addresses against independently recorded guards."""
    observed = {name: address for name, address in bindings.items() if name.startswith("?$TSS")}
    if not observed or observed != guards:
        raise ValueError(f"Script guard inventory mismatch at {va:#x}")
    return {name: address for name, address in bindings.items() if name not in observed}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("files", nargs="*", type=Path)
    ap.add_argument("--report", type=Path, help="Save every unresolved or mismatched reference")
    ap.add_argument("--conflict-report", type=Path,
                    help="List inconsistent symbol addresses within objects and across external references")
    ap.add_argument("--require-script-cleanup", action="store_true",
                    help="Require all script binding registrations and their generated exit callbacks")
    ap.add_argument("--va", action="append", type=lambda s: int(s, 0),
                    help="Audit a specific function in the supplied files, repeatable")
    scope = ap.add_mutually_exclusive_group()
    scope.add_argument("--imports-only", action="store_true",
                       help="Check only imported symbols, reporting every discrepancy")
    scope.add_argument("--local-labels-only", action="store_true",
                       help="Check COFF function-local labels, including switch table entries")
    scope.add_argument("--resolved-only", action="store_true",
                       help="Check all known COFF addresses and record unresolved names in --report")
    group = ap.add_mutually_exclusive_group()
    group.add_argument("--all-coff", action="store_true",
                       help="Use all annotated non-LTCG units from a full verification")
    group.add_argument("--all-ltcg", action="store_true",
                       help="Check named imports in all verified LTCG units")
    args = ap.parse_args()
    scan = args.all_coff or args.all_ltcg
    requested = set(args.va or [])
    if requested and scan:
        ap.error("--va requires explicit files")
    seen = set()
    if bool(args.files) == scan:
        ap.error("Supply files, --all-coff or --all-ltcg")
    if args.all_ltcg:
        if args.local_labels_only:
            ap.error("Linked functions do not retain COFF labels")
        args.imports_only = True
    if args.conflict_report and not args.resolved_only:
        ap.error("--conflict-report requires --resolved-only")
    if args.resolved_only and not (args.all_coff and args.report):
        ap.error("--resolved-only requires --all-coff and --report")
    if args.require_script_cleanup and not args.resolved_only:
        ap.error("--require-script-cleanup requires --resolved-only")
    config = vm.load_config()
    src = vm.ROOT / config["paths"]["src_dir"]
    objects = vm.ROOT / config["paths"]["build_dir"] / "obj"
    pe = pefile.PE(str(vm.ROOT / config["binary_path"]), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    symbols = defaultdict(set)
    symbols["__ImageBase"].add(base)
    for va, (name, _) in vm.collect_live_src_symbols(src).items():
        symbols[name].add(va)
    for name, va in RUNTIME_TARGETS.items():
        symbols[name].add(va)
    for name, va in ALLOCATOR_TARGETS.items():
        symbols[name].add(va)
    pe.parse_data_directories(directories=[
        pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"],
        pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_TLS"],
    ])
    tls_symbols = {"_Init_thread_epoch": thread_epoch_offset,
                   "g_JobThreadIndex": job_thread_index_offset,
                   "g_CurrentJobHandle": current_job_handle_offset,
                   "g_MaterialMode": material_mode_offset}
    tls_offsets = {}
    imports = {}
    for library in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
        for item in library.imports:
            if item.name:
                symbols["__imp_" + item.name.decode("ascii")].add(item.address)
                imports[item.address] = item.name.decode("ascii")
    conflicts = []
    externals = defaultdict(lambda: defaultdict(list))
    checked = 0
    check_bindings = args.require_script_cleanup or (
        not scan and not args.imports_only and not args.local_labels_only)
    cleanup = script_cleanup.BindingAudit(pe) if check_bindings else None
    arrays = {}
    guards = {}
    name_buffers = {}
    if not (args.imports_only or args.local_labels_only):
        arrays = registration_arrays.load_arrays(vm.ROOT / "config/registration_arrays.tsv", pe)
        guards = static_guards.load_guards(vm.ROOT / "config/static_guards.tsv", pe)
        name_buffers = datamap_cleanup.load(vm.ROOT / "config/datamap_cleanup.tsv", pe)
        if name_buffers and symbols.get("PhysPtrVector_Dtor") != {datamap_cleanup.DESTRUCTOR}:
            raise ValueError("Missing or ambiguous data map name destructor")
        if any(x.dynamic for x in name_buffers.values()) and symbols.get("InitTextSource") != {datamap_cleanup.CONSTRUCTOR}:
            raise ValueError("Missing or ambiguous data map name constructor")
    validated_buffers = set()
    validated_arrays = set()
    validated_guards = set()
    failures = []
    units = 0
    for path in sorted(src.rglob("*.cpp")) if scan else args.files:
        _, _, ltcg, directives = vm.parse_directives(path)
        if args.all_coff and ltcg and guards:
            owners = [d for d in directives if int(d["va"], 16) in guards]
            if owners:
                obj = audit_object_path(path, src, objects)
                dll, link_map = obj.with_suffix(".ltcg.dll"), obj.with_suffix(".ltcg.map")
                if min(f.stat().st_mtime_ns for f in (obj, dll, link_map)) < path.stat().st_mtime_ns:
                    ap.error(f"Relink {path} before checking initialization guards")
                linked = vm.parse_ltcg_dll(dll, link_map, directives)
                with pefile.PE(str(dll), fast_load=True) as image:
                    for d in owners:
                        va = int(d["va"], 16)
                        body = linked[d["symbol"]]
                        target = pe.get_data(va - base, len(body["bytes"]))
                        static_guards.linked_guard_targets(
                            va, body, target, guards[va], link_map, d["symbol"], image)
                        validated_guards.add(va)
        if scan and (not directives or bool(ltcg) != args.all_ltcg):
            continue
        if not directives or (ltcg and not args.imports_only):
            ap.error(f"{path} needs annotations and --imports-only for LTCG")
        units += 1
        obj = audit_object_path(path, src, objects)
        if not obj.is_file():
            ap.error(f"Missing object for {path}. Run audit_relocs.py --compile --strict first")
        if obj.stat().st_mtime_ns < path.stat().st_mtime_ns:
            ap.error(f"Recompile {path} before auditing")
        initializers = {}
        if ltcg:
            dll = obj.with_suffix(".ltcg.dll")
            link_map = obj.with_suffix(".ltcg.map")
            if min(dll.stat().st_mtime_ns, link_map.stat().st_mtime_ns) < path.stat().st_mtime_ns:
                ap.error(f"Relink {path} before auditing")
            if not requested and b"__imp_" not in link_map.read_bytes():
                continue
            data = vm.parse_ltcg_dll(dll, link_map, directives)
        elif any(int(d["va"], 16) in name_buffers or int(d["va"], 16) in static_guards.GUARDED_POINTERS
                 for d in directives):
            data = vm.parse_coff_obj(obj, data_symbols=initializers)
        else:
            data = vm.parse_coff_obj(obj)
        uses = defaultdict(lambda: defaultdict(list))
        for directive in directives:
            va = int(directive["va"], 16)
            if requested and va not in requested:
                continue
            seen.add(va)
            if directive["symbol"] not in data:
                ap.error(f"Missing {directive['symbol']} in {obj}. Recompile {path} before auditing")
            body = data[directive["symbol"]]
            target = pe.get_data(va - base, len(body["bytes"]))
            local_targets = {}
            guard_symbols = None
            if va in guards:
                guard_symbols = static_guards.guard_targets(va, body, target, guards[va])
            if (not ltcg and not args.imports_only and not args.local_labels_only
                    and va in static_guards.GUARDED_POINTERS):
                local_targets.update(static_guards.guarded_pointer(
                    va, directive["symbol"], body, target, initializers, pe, guard_symbols or {}))
            if cleanup and va in script_cleanup.REGISTRATIONS:
                local_targets = cleanup.check(va, body, target, data)
                if guard_symbols is not None:
                    local_targets = binding_targets(va, local_targets, guard_symbols)
            if va in arrays:
                local_targets.update(arrays[va].validate(va, target, directive["symbol"], body))
                validated_arrays.add(va)
            if va in name_buffers:
                resolved = name_buffers[va].validate(va, body, target, data, pe, initializers)
                if local_targets.keys() & resolved.keys() or va in validated_buffers:
                    raise ValueError(f"Duplicate data map cleanup at {va:#x}")
                local_targets.update(resolved)
                validated_buffers.add(va)
            if guard_symbols is not None:
                if guard_symbols.keys() & local_targets.keys():
                    raise ValueError(f"Duplicate guard ownership at {va:#x}")
                local_targets.update(guard_symbols)
                validated_guards.add(va)
            unresolved_bases = {}
            for reloc in body["relocs"]:
                name = reloc["target"]
                if args.resolved_only:
                    record_external(externals, reloc, body["bytes"], target, base, va)
                if args.local_labels_only and not is_local_label(name):
                    continue
                if args.imports_only and not name.startswith("__imp_"):
                    continue
                if reloc["const_bytes"] is not None:
                    continue
                off = reloc["offset"]
                kind = reloc["type"]
                if kind == 11 and name in tls_symbols and not ltcg:
                    # IMAGE_REL_AMD64_SECREL stores an offset, not an image address.
                    if name not in tls_offsets:
                        tls_offsets[name] = tls_symbols[name](pe, base)
                    expected = expected_address(tls_offsets[name], body["bytes"], off, False)
                    actual = struct.unpack_from("<I", target, off)[0]
                    if actual != expected:
                        failures.append(f"{va:#x}+{off:#x} {name} {expected:#x} != {actual:#x}")
                    checked += 1
                    continue
                detail = ""
                if args.imports_only and 3 <= kind <= 9:
                    address = reference_address(target, base, va, off, kind)
                    detail = f" in {path.name}, target {imports.get(address, hex(address))}"
                dest = symbols.get(name, set())
                if name in local_targets:
                    dest = {local_targets[name]}
                if is_local_label(name):
                    dest = local_label_target(va, reloc)
                # Specializations of the local script binding helper share one entry point.
                if not dest and name.startswith("??$CastType@") and "@ScriptBinding@@YA" in name:
                    dest = symbols.get("SQUserData_CastType", set())
                if not dest:
                    allocator = allocator_target(name)
                    if allocator is not None:
                        dest = {allocator}
                if not dest:
                    # Free functions and globals may be nested in anonymous namespaces.
                    decorated = re.fullmatch(r"\?(\w+)@(?:(?:\w+|\?A0x[0-9a-fA-F]+)@)*@[Y3].+", name)
                    identifier = decorated[1] if decorated else name
                    if decorated and name.startswith(f"?{identifier}@BufferCleanup@@") and identifier in ALLOCATOR_TARGETS:
                        dest = symbols[identifier]
                    suffix = identifier_address(identifier) or named_function_address(name)
                    if not dest and suffix is not None:
                        dest = {suffix}
                if len(dest) != 1 or not 3 <= kind <= 9:
                    # Even without a symbol map, every use within one COFF function
                    # must resolve to the same base once the addend is removed.
                    if not ltcg and 3 <= kind <= 9 and name and not dest:
                        address = reference_address(target, base, va, off, kind)
                        conflict = conflicting_base(unresolved_bases, name, address, body["bytes"], off)
                        if args.resolved_only:
                            uses[name][unresolved_bases[name]].append(f"{va:#x}+{off:#x}")
                        if conflict:
                            first, inferred = conflict
                            failures.append(f"{va:#x}+{off:#x} conflicting bases for {name}: "
                                            f"{first:#x} != {inferred:#x} in {path.name}")
                    failures.append(f"{va:#x}+{off:#x} unresolved {name}{detail}")
                    continue
                expected = expected_address(next(iter(dest)), body["bytes"], off, ltcg)
                actual = reference_address(target, base, va, off, kind)
                if actual != expected:
                    failures.append(f"{va:#x}+{off:#x} {name} {expected:#x} != {actual:#x}{detail}")
                checked += 1
        if args.resolved_only:
            conflicts.extend(unit_conflicts(path.relative_to(src).as_posix(), uses))
    if args.require_script_cleanup:
        cleanup.finish()
    elif cleanup and cleanup.owners:
        cleanup.check_storage()
    if args.all_coff and arrays.keys() - validated_arrays:
        raise ValueError(f"Missing registration initializers: {sorted(arrays.keys() - validated_arrays)}")
    if validated_arrays:
        print(f"Validated storage for {len(validated_arrays)} registration arrays")
    if args.all_coff and name_buffers.keys() - validated_buffers:
        raise ValueError(f"Missing data map cleanups: {sorted(name_buffers.keys() - validated_buffers)}")
    if validated_buffers:
        print(f"Validated {len(validated_buffers)} data map name buffers and relocated exit callbacks")
    if args.all_coff and guards.keys() - validated_guards:
        raise ValueError(f"Missing guard owners: {sorted(guards.keys() - validated_guards)}")
    if validated_guards:
        count = len({addr for owner in validated_guards for addr in guards[owner]})
        print(f"Validated {count} distinct initialization guards in {len(validated_guards)} functions")
    if args.resolved_only:
        shared = unit_conflicts("External linkage", externals)
        print(f"{len(shared)} conflicting external names across {len(externals)} COFF symbols")
        conflicts.extend(shared)
    if args.conflict_report:
        conflicts.sort(key=lambda row: -sum(map(len, row["bases"].values())))
        args.conflict_report.write_text(json.dumps(conflicts, indent=2) + "\n", encoding="utf-8")
        print(f"{len(conflicts)} names with different bases in the same linkage scope")
    if requested - seen:
        ap.error("Missing functions " + ", ".join(map(hex, sorted(requested - seen))))
    mismatches = [message for message in failures if " unresolved " not in message]
    unresolved = len(failures) - len(mismatches)
    print(f"{checked} resolved nonconstant references checked, {len(mismatches)} mismatched, "
          f"{unresolved} unresolved across {units} units")
    if args.report:
        with args.report.open("w", encoding="utf-8") as report:
            report.writelines(message + "\n" for message in failures)
    errors = mismatches if args.resolved_only else failures
    for msg in errors if args.imports_only else errors[:20]:
        print(msg)
    for row in conflicts[:20]:
        print(f"{row['file']} conflicting bases for {row['symbol']}: {', '.join(row['bases'])}")
    if errors or conflicts:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
