"""Compare newly matched game functions between two dashboard revisions.

Run python tools/phase2_worker_metrics.py BASE..HEAD from this checkout.
Local win journals supply worker attribution. Reported effort covers successful
attempts only. Historical entries without batch IDs use consecutive identical
metadata to identify shared effort. Ambiguous addresses remain unassigned.
"""
import argparse
from collections import defaultdict
import json
from pathlib import Path
import subprocess


ROOT = Path(__file__).resolve().parents[1]
WORK = ROOT / "build" / "phase2"
DASHBOARD = "dashboard/data/progress.json"


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT)


def revision(ref):
    return git("rev-parse", "--verify", "--end-of-options", f"{ref}^{{commit}}").decode().strip()


def snapshot(ref):
    data = json.loads(git("show", f"{ref}:{DASHBOARD}"))
    base = int(data["meta"]["image_base"], 16)
    return {base + row[0]: row[1] for row in data["functions"] if row[3] in (1, 2)}


def journal(path):
    with path.open(encoding="utf-8-sig") as stream:
        for line in stream:
            if line.strip():
                yield json.loads(line)


def win_batches(journals):
    """Collapse consecutive rows whose batch metadata agrees."""
    for path in sorted(journals):
        worker = path.stem.removesuffix("-wins")
        previous = None
        batch = 0
        for row in journal(path):
            address = int(row.pop("va"), 16)
            batch_tag = row.get("batch_id")
            if batch_tag is None:
                if row != previous:
                    batch += 1
                batch_tag = ("row", batch)
            else:
                batch_tag = ("id", str(batch_tag))
            previous = row
            yield worker, address, batch_tag, row.get("attempts"), row.get("seconds")


def checkpoint_metadata(base, head):
    path = WORK / "metrics.jsonl"
    if not path.is_file():
        return {}
    checkpoints = {(row["baseline"], row["head"]): row for row in journal(path)}
    direct = checkpoints.get((base, head))
    if direct is not None:
        return direct
    # Sum recorded periods only when every step connects exactly to the next one.
    by_head = {end: row for (_, end), row in checkpoints.items()}
    totals = dict.fromkeys(("elapsed", "verified_functions", "verified_bytes"), 0)
    scope = head
    seen = set()
    while scope != base:
        if scope in seen or scope not in by_head:
            return {}
        seen.add(scope)
        row = by_head[scope]
        if any(row.get(key) is None for key in totals):
            return {}
        for key in totals:
            totals[key] += row[key]
        scope = row["baseline"]
    return totals


def batch_totals(reports):
    """Link reports through any shared batch ID before counting their costs."""
    groups = {}
    for batches, _ in reports:
        group = set(batches)
        for batch in batches:
            group.update(groups.get(batch, ()))
        for batch in group:
            groups[batch] = group

    measurements_by_group = defaultdict(set)
    for batches, measurement in reports:
        group = frozenset(groups[next(iter(batches))])
        measurements_by_group[group].add(measurement)

    totals = {"reported_batches": 0, "reported_attempts": 0, "reported_elapsed_seconds": 0,
              "incomplete_batches": 0}
    for measurements in measurements_by_group.values():
        if len(measurements) != 1:
            totals["incomplete_batches"] += 1
            continue
        (attempts, seconds), = measurements
        totals["reported_batches"] += 1
        if attempts is None or seconds is None:
            totals["incomplete_batches"] += 1
        totals["reported_attempts"] += attempts if attempts is not None else 0
        totals["reported_elapsed_seconds"] += seconds if seconds is not None else 0
    return totals


def compare(base, head):
    before, after = snapshot(base), snapshot(head)
    added = {address: after[address] for address in after.keys() - before.keys()}
    extensions = {}
    if before.keys() - after.keys():
        from phase2_metrics import verified_extensions
        extensions = verified_extensions(json.loads(git("show", f"{base}:{DASHBOARD}")),
                                         json.loads(git("show", f"{head}:{DASHBOARD}")))
        for start, mid in extensions.items():
            added[start] = mid - start
    changed = [
        {"address": hex(address), "before": size, "after": after.get(address)}
        for address, size in sorted(before.items())
        if after.get(address) != size and address not in extensions.values()
    ]
    claims = defaultdict(lambda: defaultdict(set))
    for worker, address, batch, attempts, seconds in win_batches(WORK.glob("*-wins.jsonl")):
        if address in added:
            claims[address][worker].add((batch, attempts, seconds))

    workers = {}
    worker_reports = defaultdict(list)
    unassigned = []
    for address, size in sorted(added.items()):
        candidates = claims.get(address, {})
        if len(candidates) != 1:
            unassigned.append({"address": hex(address), "verified_bytes": size, "workers": sorted(candidates)})
            continue
        (worker, batches), = candidates.items()
        stats = workers.setdefault(worker, {
            "verified_functions": 0, "verified_bytes": 0, "ambiguous_reports": [],
        })
        stats["verified_functions"] += int(address not in extensions)
        stats["verified_bytes"] += size
        measurements = {(attempts, seconds) for _, attempts, seconds in batches}
        if len(measurements) != 1:
            stats["ambiguous_reports"].append(hex(address))
            continue
        (measurement,) = measurements
        worker_reports[worker].append(({batch for batch, _, _ in batches}, measurement))

    metrics = checkpoint_metadata(base, head)
    totals = {
        "verified_functions": len(added) - len(extensions),
        "verified_bytes": sum(added.values()),
        "net_verified_bytes": sum(after.values()) - sum(before.values()),
        "checkpoint_elapsed_seconds": metrics.get("elapsed"),
    }
    elapsed = metrics.get("elapsed")
    totals["verified_bytes_per_hour"] = (
        round(totals["verified_bytes"] * 3600 / elapsed, 1) if elapsed else None)
    for worker, stats in workers.items():
        stats.update(batch_totals(worker_reports[worker]))
    return {
        "baseline": base, "head": head, "totals": totals,
        "matches_checkpoint_metrics": (
            all(totals[key] == metrics[key] for key in ("verified_functions", "verified_bytes"))
            if "verified_functions" in metrics else None
        ),
        "workers": dict(sorted(workers.items())),
        "unassigned": unassigned,
        "changed_or_removed_matches": changed,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("range", help="Git revision range BASE..HEAD")
    args = parser.parse_args()
    base, separator, head = args.range.partition("..")
    if not separator or not base or not head or head.startswith("."):
        parser.error("use BASE..HEAD")
    base, head = revision(base), revision(head)
    if subprocess.call(["git", "merge-base", "--is-ancestor", base, head], cwd=ROOT) != 0:
        parser.error("BASE must be an ancestor of HEAD")
    print(json.dumps(compare(base, head), indent=2))


if __name__ == "__main__":
    main()
