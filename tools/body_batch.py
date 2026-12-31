"""Screen independent x64 COFF body variants in shared compiler invocations.

Only a shortlist is returned. The caller must compile every retained candidate
in isolation before displaying scores or saving any source.
"""
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import re

import verify_match as vm


def split_variant(code, directive, select_definition):
    """Accept one plain C linkage function with no self-reference or directives in its body."""
    extra, remove, linked, entries = vm.parse_source_directives(code)
    if linked or entries != [directive] or any(x in code for x in (
            "__COUNTER__", "__LINE__", "__FUNCTION__", "__FUNCSIG__", "__func__",
            "__declspec(dllexport)", "__asm", "AutoPermBatch_")):
        return None
    symbol = directive["symbol"]
    if not re.fullmatch(r"[A-Za-z_]\w*", symbol):
        return None
    try:
        selected = select_definition(code, None, "--batch-bodies")
    except ValueError:
        return None
    if selected is None:
        return None
    masked, annotation_end, signature, begin, end = selected
    signature_start = annotation_end + signature.start("head")
    name = annotation_end + signature.end("head") - len(symbol)
    if code[name:name + len(symbol)] != symbol:
        return None
    if not re.match(r'\s*extern\s+"C"\s+', code[annotation_end:begin]):
        return None
    if re.search(rf"\b{re.escape(symbol)}\b", masked[begin:end]) or code[end + 1:].strip():
        return None
    if name < signature_start or re.search(r"(?m)^\s*#|\\\r?\n", code[begin:end]):
        return None
    prefix = code[:code.rfind("\n", 0, annotation_end) + 1]
    part = code[annotation_end:name] + "AutoPermBatch_{slot}" + code[name + len(symbol):end + 1]
    return (prefix, tuple(extra), tuple(remove)), part


def shortlist(search, tasks, select_definition, *, jobs, batch_size, keep=6):
    """Return indices for normal evaluation, falling back on any unsupported source."""
    if jobs < 1 or batch_size < 3 or keep < 1:
        raise ValueError("Expected positive jobs and keep, and batch_size >= 3")
    if len(tasks) <= keep or len(search.directives) != 1:
        return list(range(len(tasks)))
    directive = search.directives[0]
    va = int(directive["va"], 16)
    groups = defaultdict(list)
    retain = set()
    for i, (_, code, folder) in enumerate(tasks):
        # The caller's first candidate is always the independently compiled baseline.
        if not i:
            retain.add(i)
            continue
        split = split_variant(code, directive, select_definition)
        if split is None:
            retain.add(i)
            continue
        key, part = split
        groups[(folder, *key)].append((i, part))
    batches = []
    for key, group in groups.items():
        for start in range(0, len(group), batch_size):
            chunk = group[start:start + batch_size]
            if len(chunk) < 3:
                retain.update(i for i, _ in chunk)
            else:
                batches.append((key, chunk))

    def score(batch):
        (folder, prefix, extra, remove), chunk = batch
        path = folder / f"{folder.name}_screen_{chunk[0][0]}.cpp"
        obj = path.with_suffix(".obj")
        flags = [f for f in search.flags if f not in remove] + list(extra)
        path.write_text(prefix + "\n".join(part.replace("AutoPermBatch_{slot}", f"AutoPermBatch_{i}", 1)
                                            for i, part in chunk) + "\n", encoding="utf-8")
        ok, _ = vm.compile_unit(search.cl, None, path, obj, flags, search.includes, env=search.env)
        symbols = vm.parse_coff_obj(obj) if ok else {}
        result = []
        for i, _ in chunk:
            sym = symbols.get(f"AutoPermBatch_{i}")
            if sym is None:
                result.append((i, None))
                continue
            row = vm.compare_bytes(search.targets[va], sym["bytes"], sym["reloc_mask"],
                                   sym["relocs"], va - search.base, search.raw, search.sections)
            result.append((i, row["mismatch_count"]))
        return result

    scores = []
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        for result in pool.map(score, batches):
            for i, diff in result:
                if diff is None or diff == 0:
                    retain.add(i)
                else:
                    scores.append((diff, i))
    retain.update(i for _, i in sorted(scores)[:keep])
    return sorted(retain)
