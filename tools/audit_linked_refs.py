"""Identify external references in verified LTCG objects by moving their link targets."""
from __future__ import annotations

import argparse
import collections
import concurrent.futures
from pathlib import Path
import re
import subprocess
import tempfile

import pefile

import verify_match as vm
from audit_relocs import RUNTIME_TARGETS, audit_object_path, named_function_address
from check_data_refs import ALLOCATOR_TARGETS, allocator_target, reference_address


def layout(path):
    functions = collections.defaultdict(list)
    stubs = {}
    data_count = 0
    base = None
    for line in path.read_text(errors="replace").splitlines():
        if "Preferred load address is" in line:
            base = int(line.split()[-1], 16)
        m = re.match(r"^\s*([0-9a-fA-F]{4}):\w+\s+(\S+)\s+([0-9a-fA-F]{8,16})\s+(.*)$", line)
        if not m or m[1] == "0000":
            continue
        name = m[2]
        rva = int(m[3], 16) - base
        if ".ltcg_stubs.obj" in m[4]:
            if name in stubs:
                raise ValueError(f"Duplicate linker symbol {name}")
            stubs[name] = rva
            data_count += int(m[1] != "0001" and name != "_Init_thread_epoch")
        elif m[1] == "0001":
            functions[name].append(rva)
    if base is None or not functions:
        raise ValueError(f"Missing code layout in {path}")
    return functions, stubs, data_count


def relink(link, env, obj, directives, output, stubs, data_count):
    # Reversal gives distinct displacements within each section. Add a
    # leading slot to odd groups so even the middle symbol must move.
    names = list(reversed(stubs))
    code_count = len(stubs) - data_count - int("_Init_thread_epoch" in stubs)
    if code_count % 2:
        names.insert(0, "ProbeCodePadding")
    if data_count % 2:
        names.insert(0, "g_ProbePadding")
    probe = output.with_suffix(".ltcg_stubs.obj")
    vm._make_stub_coff(names, probe)
    args = [str(link), "/nologo", "/LTCG", "/DLL", "/NOENTRY", "/NODEFAULTLIB",
            "/OPT:REF", "/OPT:NOICF", f"/MAP:{output.with_suffix('.ltcg.map')}",
            f"/OUT:{output.with_suffix('.ltcg.dll')}"]
    args += [f"/EXPORT:{d['symbol']}" for d in directives if d.get("linkage") != "internal"]
    proc = subprocess.run([*args, str(obj), str(probe)], env=env, capture_output=True, text=True)
    if proc.returncode:
        raise ValueError(proc.stdout + proc.stderr)


def movement_index(original, moved):
    """Require a unique displacement for each ordinary external symbol."""
    moves = {}
    for name, address in original.items():
        if name == "_Init_thread_epoch":  # Section-relative TLS offset checked separately.
            continue
        delta = moved[name] - address
        if not delta:
            raise ValueError(f"Unmoved external symbol {name}")
        if delta in moves:
            raise ValueError(f"Ambiguous movement of {name} and {moves[delta]}")
        moves[delta] = name
    return moves


def function_rva(symbol, functions):
    matches = functions.get(symbol) or [
        rva for name, values in functions.items() if name.startswith("?" + symbol + "@")
        for rva in values]
    if len(matches) != 1:
        raise ValueError(f"Cannot identify linked function {symbol}")
    return matches[0]


def lookup(name, known):
    if name in known:
        return known[name]
    target = allocator_target(name) or named_function_address(name)
    if target:
        return target
    match = re.match(r"^\?(\w+)@(?:[\w?]+@)*@3", name)
    return named_function_address(match[1]) if match else None


def check_unit(path, src, build, scratch, link, env, image):
    _, _, ltcg, directives = vm.parse_directives(path)
    if not ltcg or not directives:
        return []
    obj = audit_object_path(path, src, build / "obj")
    dll, link_map = obj.with_suffix(".ltcg.dll"), obj.with_suffix(".ltcg.map")
    if min(p.stat().st_mtime_ns for p in (obj, dll, link_map)) < path.stat().st_mtime_ns:
        raise ValueError(f"Relink {path} before auditing")
    functions, original, count = layout(link_map)
    if not original:
        return []
    alt = scratch / obj.relative_to(build / "obj")
    alt.parent.mkdir(exist_ok=True, parents=True)
    relink(link, env, obj, directives, alt, original, count)
    later, moved, _ = layout(alt.with_suffix(".ltcg.map"))
    moves = movement_index(original, moved)
    linked = vm.parse_ltcg_dll(dll, link_map, directives)
    second = pefile.PE(data=alt.with_suffix(".ltcg.dll").read_bytes(), fast_load=True)
    base = image.OPTIONAL_HEADER.ImageBase
    found = []
    for d in directives:
        symbol, va = d["symbol"], int(d["va"], 16)
        start = function_rva(symbol, functions)
        end = function_rva(symbol, later)
        body = linked[symbol]
        code = body["bytes"]
        other = second.get_data(end, len(code))
        target = image.get_data(va - base, len(code))
        if len(other) != len(code) or any(
                a != b and not mask for a, b, mask in zip(code, other, body["reloc_mask"])):
            raise ValueError(f"Changed instruction layout at {va:#x} in {path}")
        for rel in body["relocs"]:
            if not rel["is_stub"]:
                continue
            off, kind = rel["offset"], rel["type"]
            old = reference_address(code, 0, start, off, kind)
            new = reference_address(other, 0, end, off, kind)
            name = moves.get(new - old)
            if name is None:
                raise ValueError(f"Unidentified external at {va:#x}+{off:#x} in {path}")
            addend = old - original[name]
            actual = reference_address(target, base, va, off, kind)
            found.append((name, actual - addend, f"{va:#x}+{off:#x}"))
    return found


def validate(rows, known):
    unresolved = collections.defaultdict(lambda: collections.defaultdict(list))
    checked = 0
    for name, address, site in rows:
        expected = lookup(name, known)
        if expected is None:
            unresolved[name][address].append(site)
        elif expected != address:
            raise ValueError(f"{site} {name}: expected {expected:#x}, got {address:#x}")
        else:
            checked += 1
    for name, targets in unresolved.items():
        if len(targets) != 1:
            raise ValueError(f"Conflicting linked targets for {name}: {dict(targets)}")
    return checked, unresolved


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=int, default=6)
    parser.add_argument("--report", type=Path)
    parser.add_argument("files", type=Path, nargs="*")
    args = parser.parse_args()
    cfg = vm.load_config()
    src = vm.ROOT / cfg["paths"]["src_dir"]
    build = vm.ROOT / cfg["paths"]["build_dir"]
    cl, vcvars, _ = vm.find_msvc_cl()
    if not cl:
        parser.error("MSVC is required to check linked references")
    link = cl.parent / "link.exe"
    env = vm.capture_vcvars_env(vcvars)
    image = pefile.PE(data=(vm.ROOT / cfg["binary_path"]).read_bytes(), fast_load=True)
    image.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
    known = {**RUNTIME_TARGETS, **ALLOCATOR_TARGETS}
    for library in image.DIRECTORY_ENTRY_IMPORT:
        for item in library.imports:
            if item.name:
                known["__imp_" + item.name.decode("ascii")] = item.address
    live = vm.collect_live_src_symbols(src)
    counts = collections.Counter(name for name, _ in live.values())
    known.update({name: va for va, (name, _) in live.items() if counts[name] == 1})
    files = [p.resolve() for p in args.files] or sorted(src.rglob("*.cpp"))
    with tempfile.TemporaryDirectory(dir=build) as folder:
        def scan(path):
            return check_unit(path, src, build, Path(folder), link, env, image)
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
            rows = [row for batch in pool.map(scan, files) for row in batch]
    checked, unresolved = validate(rows, known)
    if args.report:
        args.report.write_text("".join(
            f"{site} unresolved {name} {address:#x}\n" for name, targets in sorted(unresolved.items())
            for address, sites in targets.items() for site in sites), encoding="utf-8")
    print(f"Linked references: {checked} verified, {len(rows) - checked} unresolved, 0 conflicts")


if __name__ == "__main__":
    main()
