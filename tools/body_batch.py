"""Screen independent x64 COFF body variants in shared compiler invocations.

Only a shortlist is returned. The caller must compile every retained candidate
in isolation before displaying scores or saving any source.
"""
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory, mkdtemp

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
    suffix = code[end + 1:]
    # A consolidated draft may have unchanged companion functions or close
    # a namespace after this definition. Emit that exact suffix once. Any
    # reference to the original symbol still needs an individual compile.
    if suffix.strip() and not re.match(r"\s*(?:\}|//\s*other\s+va=)", suffix):
        return None
    if re.search(rf"\b{re.escape(symbol)}\b", masked[begin:]):
        return None
    if name < signature_start or re.search(r"(?m)^\s*#|\\\r?\n", code[begin:end]):
        return None
    prefix = code[:code.rfind("\n", 0, annotation_end) + 1]
    part = code[annotation_end:name] + "AutoPermBatch_{slot}" + code[name + len(symbol):end + 1]
    return (prefix, tuple(extra), tuple(remove), suffix), part


def _prepare(search, tasks, select_definition, batch_size, keep):
    if len(tasks) <= keep or len(search.directives) != 1:
        return set(range(len(tasks))), []
    directive = search.directives[0]
    groups = defaultdict(list)
    retain = {0}
    for i, (_, code, _) in enumerate(tasks):
        if i == 0:
            continue
        split = split_variant(code, directive, select_definition)
        if split is None:
            retain.add(i)
            continue
        key, part = split
        groups[key].append((i, part))
    batches = []
    for (prefix, extra, remove, suffix), group in groups.items():
        flags = tuple(f for f in search.flags if f not in remove) + extra
        for start in range(0, len(group), batch_size):
            chunk = group[start:start + batch_size]
            if len(chunk) < 3:
                retain.update(i for i, _ in chunk)
            else:
                batches.append((flags, prefix, suffix, chunk))
    return retain, batches


def _compile_sources(search, paths, flags):
    """Share a compiler launch, never preprocessor state or a COFF object."""
    if len(paths) == 1:
        path = paths[0]
        ok, _ = vm.compile_unit(search.cl, None, path, path.with_suffix(".obj"),
                                list(flags), search.includes, env=search.env)
        return [ok]
    env = search.env if search.env is not None else vm.capture_vcvars_env(None)
    include = vm.portable_include(search.cl)
    if include:
        env = {**env, "INCLUDE": include}
    cmd = [str(search.cl), *flags, *(f"/I{d}" for d in search.includes),
           f"/Fo{paths[0].parent}{os.sep}", *map(str, paths)]
    try:
        proc = subprocess.run(cmd, env=env, capture_output=True)
    except OSError:
        proc = None
    if proc is not None and proc.returncode == 0:
        return [p.with_suffix(".obj").is_file() for p in paths]
    # One bad translation unit must not invalidate its neighbours. Retry
    # independently and never score an object from a failed invocation.
    return [_compile_sources(search, [path], flags)[0] for path in paths]


def shortlist_many(groups, select_definition, *, jobs, batch_size, keep=6, units_per_job=8):
    """Screen a window of (Search, tasks) pairs. Return separate shortlists of indices.

    Each draft keeps its own declarations, flags, symbol table and ranking.
    As with shortlist(), all retained candidates still need isolated compilation.
    """
    if jobs < 1 or batch_size < 3 or keep < 1 or not 1 <= units_per_job <= 32:
        raise ValueError("Expected positive jobs and keep, batch_size >= 3, and 1-32 units per job")
    groups = list(groups)
    retained = []
    scores = [[] for _ in groups]
    queues = defaultdict(list)
    for group, (search, tasks) in enumerate(groups):
        retain, batches = _prepare(search, tasks, select_definition, batch_size, keep)
        retained.append(retain)
        if not batches:
            continue
        env = tuple(sorted(search.env.items())) if search.env is not None else None
        for flags, prefix, suffix, chunk in batches:
            key = (search.cl, tuple(search.includes), env, flags)
            queues[key].append((group, prefix, suffix, chunk))
    if not queues:
        return [sorted(indices) for indices in retained]

    def score(job):
        job_id, flags, batch = job
        paths = []
        for unit, (_, prefix, suffix, chunk) in enumerate(batch):
            path = root / f"screen_{job_id}_{unit}.cpp"
            bodies = (part.replace("AutoPermBatch_{slot}", f"AutoPermBatch_{i}", 1) for i, part in chunk)
            path.write_text(prefix + "\n".join(bodies) + "\n" + suffix, encoding="utf-8")
            paths.append(path)
        compiler = groups[batch[0][0]][0]
        success = _compile_sources(compiler, paths, flags)
        results = []
        for path, ok, (group, _, _, chunk) in zip(paths, success, batch):
            search = groups[group][0]
            va = int(search.directives[0]["va"], 16)
            symbols = vm.parse_coff_obj(path.with_suffix(".obj")) if ok else {}
            for i, _ in chunk:
                sym = symbols.get(f"AutoPermBatch_{i}")
                if sym is None:
                    results.append((group, i, None))
                    continue
                row = vm.compare_bytes(search.targets[va], sym["bytes"], sym["reloc_mask"],
                                       sym["relocs"], va - search.base, search.raw, search.sections)
                results.append((group, i, row["mismatch_count"]))
        return results

    work = []
    for (_, _, _, flags), queue in queues.items():
        # Keep small searches parallel even if the configured maximum is large.
        width = min(units_per_job, max(1, len(queue) // jobs))
        for start in range(0, len(queue), width):
            work.append((len(work), flags, queue[start:start + width]))
    with TemporaryDirectory(prefix="screen_") as temp, ThreadPoolExecutor(max_workers=jobs) as pool:
        root = Path(temp)
        for result in pool.map(score, work):
            for group, i, diff in result:
                if diff is None or diff == 0:
                    retained[group].add(i)
                else:
                    scores[group].append((diff, i))
    for indices, ranking in zip(retained, scores):
        indices.update(i for _, i in sorted(ranking)[:keep])
    return [sorted(indices) for indices in retained]


def shortlist(search, tasks, select_definition, *, jobs, batch_size, keep=6):
    """Return indices for normal evaluation, falling back on any unsupported source."""
    return shortlist_many([(search, tasks)], select_definition, jobs=jobs, batch_size=batch_size,
                          keep=keep, units_per_job=1)[0]


def evaluate_many(groups, selections, directory, *, jobs, units_per_job=8):
    """Rebuild one independent object per retained task, in per-run scratch space.

    The caller owns directory and can remove it once finished with result paths.
    Every perfect score is rechecked with the original single-input compiler path.
    This is a search stage. Normal source verification and audits still apply.
    """
    if jobs < 1 or not 1 <= units_per_job <= 32:
        raise ValueError("Expected positive jobs and 1-32 units per job")
    groups, selections = list(groups), list(selections)
    if len(groups) != len(selections):
        raise ValueError("Expected one selection per search")
    root = Path(mkdtemp(prefix="units_", dir=directory)).resolve()
    results = [[None] * len(ids) for ids in selections]
    queues = defaultdict(list)
    singles = []
    for group, ((search, tasks), ids) in enumerate(zip(groups, selections)):
        env = tuple(sorted(search.env.items())) if search.env is not None else None
        for slot, index in enumerate(ids):
            name, code, _ = tasks[index]
            extra, remove, linked, entries = vm.parse_source_directives(code)
            if entries != search.directives:
                continue
            item = (group, slot, name, code)
            if linked:
                singles.append(item)
                continue
            flags = tuple(f for f in search.flags if f not in remove) + tuple(extra)
            queues[search.cl, tuple(search.includes), env, flags].append(item)

    def single(item):
        group, slot, name, code = item
        row = groups[group][0].evaluate((f"check_{group}_{slot}", code, root))
        if row is not None:
            row["name"] = name
        results[group][slot] = row

    def compile_group(work):
        flags, items = work
        paths = []
        for group, slot, _, code in items:
            path = root / f"unit_{group}_{slot}.cpp"
            path.write_text(code, encoding="utf-8")
            paths.append(path)
        success = _compile_sources(groups[items[0][0]][0], paths, flags)
        for item, path, ok in zip(items, paths, success):
            if not ok:
                continue
            group, slot, name, code = item
            symbols = vm.parse_coff_obj(path.with_suffix(".obj"))
            row = groups[group][0].score_symbols(name, code, path, symbols)
            if row is None or row["exact"]:
                single(item)
            else:
                results[group][slot] = row

    work = []
    for (_, _, _, flags), queue in queues.items():
        width = min(units_per_job, max(1, len(queue) // jobs))
        work.extend((flags, queue[i:i + width]) for i in range(0, len(queue), width))
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        pending = [pool.submit(single, item) for item in singles]
        pending.extend(pool.submit(compile_group, job) for job in work)
        for future in pending:
            future.result()
    return results
