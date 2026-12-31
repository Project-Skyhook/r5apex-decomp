"""Search a list of WIP files with a shared MSVC worker pool.

Example: python tools/search_drafts.py --list build/shorts.txt --mode receivers
Use --rounds 2 to retry only the best improvement per unresolved address.
Each input line names one .cpp draft relative to build/wip. Only single-function
drafts are eligible. Results stay in a new scratch directory for review.
"""
import argparse
from functools import lru_cache
from itertools import islice
import json
from pathlib import Path
import tempfile
import time

import auto_perm as ap
import ast_perm
import body_batch
import verify_match as vm


TYPED_MODES = {
    "addresses": ast_perm.address_edits,
    "arithmetic": ast_perm.arithmetic_edits,
    "ast": ast_perm.edits,
    "calls": ast_perm.call_edits,
    "elements": ast_perm.element_edits,
    "fields": ast_perm.field_edits,
    "floats": ast_perm.float_edits,
    "guards": ast_perm.guard_edits,
    "handles": ast_perm.handle_edits,
    "literals": ast_perm.literal_edits,
    "loads": ast_perm.load_edits,
    "pointers": ast_perm.pointer_result_edits,
    "reads": ast_perm.read_edits,
    "results": ast_perm.result_edits,
    "returns": ast_perm.call_result_edits,
    "sizes": ast_perm.size_edits,
    "tables": ast_perm.table_edits,
    "wide": ast_perm.index_edits,
}

MODES = {
    **TYPED_MODES,
    "receivers": ap.receiver_combinations,
    "single": ap.pointer_receivers,
    "indices": ap.index_uses,
    "scalars": ap.scalar_uses,
    "arguments": ap.materialize_args,
    "pairs": ap.materialize_pairs,
    "late": ap.materialize_late_args,
    "locals": ap.materialize_locals,
    "zeros": ap.simd_zeros,
    "direct": ap.direct_receivers,
}


def queue_paths(root, lines):
    root = root.resolve()
    seen = set()
    for line in lines:
        if not line.strip():
            continue
        path = (root / line.strip()).resolve()
        if not path.is_relative_to(root) or path.suffix.lower() != ".cpp" or not path.is_file():
            raise ValueError(f"Expected a .cpp file under {root}: {line}")
        if path not in seen:
            seen.add(path)
            yield path


def variants(source, modes):
    yield "baseline", source
    seen = {source}
    # Scope the parse to this draft. A later search can see different headers
    # even when the source string has not changed.
    parse = lru_cache(maxsize=1)(ast_perm.parse_functions)
    for mode in modes:
        kwargs = {"parse": parse} if mode in TYPED_MODES else {}
        for name, code in MODES[mode](source, **kwargs):
            if code not in seen:
                seen.add(code)
                yield name, code


def screen(groups, directory, args):
    indices = body_batch.shortlist_many(
        groups, ap._select_argument_definition, jobs=args.jobs, batch_size=args.batch_bodies,
        units_per_job=args.units, keep=args.keep)
    return body_batch.evaluate_many(groups, indices, directory, jobs=args.jobs, units_per_job=args.units)


def improved_paths(records, folder, floor):
    """Discard solved addresses and require progress over the best input per address."""
    best, previous, solved = {}, {}, set()
    for row in records:
        if "baseline" not in row:
            continue
        va = row["va"]
        previous[va] = max(previous.get(va, 0), row["baseline"])
        if row["exact"]:
            solved.add(va)
        elif "candidate" in row and row["pct"] > best.get(va, (0, ""))[0]:
            best[va] = row["pct"], row["candidate"]
    return [folder / name for va, (pct, name) in sorted(best.items(), key=lambda pair: -pair[1][0])
            if va not in solved and pct >= floor and pct > previous[va]]


def run(paths, out, args):
    if not TYPED_MODES.keys().isdisjoint(args.mode):
        ast_perm.parser()
    ctx = ap.SearchContext()
    claimed = vm.collect_live_src_symbols(ap.ROOT / "src")
    total = dict(drafts=0, skipped=0, generated=0, retained=0, improved=0, exact=0)
    started = time.perf_counter()
    with (out / "results.jsonl").open("x", encoding="utf-8") as report:
        def log(row):
            row["round"] = number
            records_in_round.append(row)
            print(json.dumps(row), file=report, flush=True)

        number = 1
        records_in_round = []
        iterator = iter(paths)
        while True:
            window = list(islice(iterator, args.window))
            if not window:
                if number >= args.rounds:
                    break
                improved = improved_paths(records_in_round, out, args.retry_floor)
                if not improved:
                    break
                number += 1
                print(f"Round {number} with {len(improved)} improvements", flush=True)
                records_in_round.clear()
                iterator = iter(improved)
                continue
            begin = time.perf_counter()
            with tempfile.TemporaryDirectory(dir=out) as scratch:
                groups, records = [], []
                for path in window:
                    record = {"file": path.relative_to(ap.ROOT / "build/wip").as_posix()}
                    source = path.read_text(encoding="utf-8-sig")
                    _, _, linked, directives = vm.parse_source_directives(source)
                    try:
                        if len(directives) != 1:
                            raise ValueError("Expected a single function")
                        va = int(directives[0]["va"], 16)
                        record["va"] = hex(va)
                        if va in claimed or va not in ctx.sizes or not 0 < ctx.sizes[va] <= args.max_size:
                            raise ValueError("Already claimed, unknown, or out of size range")
                        if linked and not args.linked:
                            raise ValueError("LTCG requires --linked")
                        tasks = [(name, text, Path(scratch)) for name, text in variants(source, args.mode)]
                        if len(tasks) == 1:
                            raise ValueError("No eligible edits")
                        search = ap.Search(path, None, context=ctx)
                    except ValueError as error:
                        total["skipped"] += 1
                        log(dict(record, skipped=str(error)))
                        continue
                    records.append(record)
                    groups.append((search, tasks))
                if not groups:
                    continue
                scores = screen(groups, scratch, args)
                # Time is apportioned across drafts, since they share compiler processes.
                seconds = (time.perf_counter() - begin) / len(groups)
                for record, (_, tasks), rows in zip(records, groups, scores):
                    total["drafts"] += 1
                    total["generated"] += len(tasks)
                    total["retained"] += len(rows)
                    record.update(generated=len(tasks), retained=len(rows), seconds=seconds)
                    if not rows[0]:
                        log(dict(record, skipped="Baseline failed"))
                        continue
                    base = rows[0]
                    record.update(baseline=base["pct"], pct=base["pct"], exact=False)
                    for row in sorted((r for r in rows if r), key=lambda r: (not r["exact"], -r["pct"])):
                        if row["exact"] and not ap.passes_gates(row["path"]):
                            record["failed_gate"] = True
                            continue
                        if row["pct"] > base["pct"] or row["exact"]:
                            target = out / f"{record['va']}_{total['drafts']}.cpp"
                            target.write_text(row["code"], encoding="utf-8")
                            record.update(pct=row["pct"], exact=row["exact"], candidate=target.name,
                                          variant=row["name"])
                            total["improved"] += int(row["pct"] > base["pct"])
                            total["exact"] += int(row["exact"])
                            if row["exact"]:
                                print(f"Exact candidate for review: {target}", flush=True)
                        break
                    log(record)
            print(total, flush=True)
    print(f"Final totals {total}", flush=True)
    print(f"Elapsed {time.perf_counter() - started:.2f}s. Check references before promotion.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--list", type=Path, required=True)
    parser.add_argument("--mode", nargs="+", choices=MODES, default=["receivers"])
    parser.add_argument("--rounds", type=int, default=1, help="Stop after this many passes or on a plateau")
    parser.add_argument("--retry-floor", type=float, default=0, help="Minimum improved score to retry")
    parser.add_argument("--max-size", type=int, default=1023)
    parser.add_argument("--window", type=int, default=96)
    parser.add_argument("--jobs", type=int, default=12)
    parser.add_argument("--units", type=int, default=8)
    parser.add_argument("--batch-bodies", type=int, default=32)
    parser.add_argument("--keep", type=int, default=2)
    parser.add_argument("--linked", action="store_true", help="Also test LTCG drafts individually")
    args = parser.parse_args()
    if args.rounds < 1 or not 0 <= args.retry_floor <= 100:
        parser.error("Expected positive --rounds and --retry-floor between 0 and 100")
    if min(args.jobs, args.max_size, args.window, args.keep) < 1 or args.batch_bodies < 3 or not 1 <= args.units <= 32:
        parser.error("Expected positive sizes, at least 3 bodies, and 1-32 units")
    root = ap.ROOT / "build/wip"
    paths = list(queue_paths(root, args.list.read_text(encoding="utf-8-sig").splitlines()))
    out = Path(tempfile.mkdtemp(prefix="queue_", dir=root))
    print(out, flush=True)
    run(paths, out, args)


if __name__ == "__main__":
    main()
