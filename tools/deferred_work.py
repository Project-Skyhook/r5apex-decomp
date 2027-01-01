"""Archive worker journals and rank deferred targets against the last full verification.

Run from the repository root. Each worker appends one JSON object per attempt batch to
build/phase2/WORKER.jsonl, or WORKER-wins.jsonl for successful batches. The database,
draft snapshots, retry queue and performance records stay in the ignored build directory.
"""
import argparse
import hashlib
import json
import re
import sqlite3
import time
from collections import defaultdict
from contextlib import closing
from pathlib import Path

WORK = Path("build/phase2")
INDEX = WORK / "history.sqlite3"


def digest(data):
    return hashlib.sha256(data).hexdigest()


def address(value):
    return hex(int(str(value), 16))


def values(value):
    return value if isinstance(value, list) else [value]


def header_versions(row, data):
    names = values(row.get("dependencies", [])) + re.findall(r'#include\s+"([^"]+)"', data.decode("utf8", "ignore"))
    result = {}
    for name in names:
        if not str(name).endswith((".h", ".hpp")):
            continue
        for root in (Path("."), Path("src"), Path("src/public"), Path(row["file"]).parent):
            path = root / name
            if path.is_file():
                result[path.as_posix()] = digest(path.read_bytes())
                break
    return result


def journal_entries():
    for journal in sorted(WORK.glob("*.jsonl")):
        if journal.stem == "metrics":
            continue
        won = journal.stem.endswith("-wins")
        for n, line in enumerate(journal.read_text(encoding="utf-8-sig").splitlines(), 1):
            if not line.strip():
                continue
            try:
                row = json.loads(line)
                address(row["va"])
            except (KeyError, TypeError, ValueError) as exc:
                raise ValueError(f"{journal}:{n} invalid journal entry: {exc}") from exc
            key = digest(f"{journal.name}:{n}:{line}".encode())
            if won:
                required = {"techniques"}
            else:
                required = {"file", "pct", "diffs", "cause", "flags", "techniques", "related",
                            "dependencies", "seconds", "attempts"}
            missing = required.difference(row)
            if missing:
                raise ValueError(f"{journal}:{n} missing {', '.join(sorted(missing))}")
            if not won:
                if not isinstance(row["file"], str) or not row["file"].strip():
                    raise ValueError(f"{journal}:{n} invalid draft path")
                pct = row["pct"]
                if type(pct) not in (int, float) or not 0 <= pct <= 100:
                    raise ValueError(f"{journal}:{n} invalid match percentage")
            yield journal, n, line, row, key, won


def check_journals():
    """Validate worker records and check that new drafts can be archived."""
    archived = set()
    if INDEX.is_file():
        with closing(sqlite3.connect(INDEX.resolve().as_uri() + "?mode=ro", uri=True)) as db:
            if db.execute("SELECT 1 FROM sqlite_schema WHERE type='table' AND name='events'").fetchone():
                archived = {key for key, in db.execute("SELECT id FROM events WHERE won=0")}
    checked = set()
    for journal, n, _, row, key, won in journal_entries():
        if won or key in archived or row["file"] in checked:
            continue
        try:
            with Path(row["file"]).open("rb") as draft:
                draft.read(1)
        except (OSError, ValueError) as exc:
            raise ValueError(f"{journal}:{n} unreadable draft {row['file']!r}: {exc}") from exc
        checked.add(row["file"])


def ingest(db, verified):
    db.executescript("""
        CREATE TABLE IF NOT EXISTS events(
            id TEXT PRIMARY KEY, worker TEXT, va TEXT, won INTEGER, pct REAL,
            recorded INTEGER, total INTEGER, payload TEXT, snapshot TEXT, headers TEXT);
        CREATE TABLE IF NOT EXISTS matched(va TEXT PRIMARY KEY, recorded INTEGER);
        CREATE TABLE IF NOT EXISTS snapshots(hash TEXT PRIMARY KEY, data BLOB);
        CREATE INDEX IF NOT EXISTS by_va ON events(va, pct);
    """)
    now = time.time_ns()
    db.executemany("INSERT OR IGNORE INTO matched VALUES(?,?)", ((va, now) for va in verified))
    for journal, _, line, row, key, won in journal_entries():
        if db.execute("SELECT 1 FROM events WHERE id=?", (key,)).fetchone():
            continue
        sha = None
        headers = {}
        if not won:
            data = Path(row["file"]).read_bytes()
            sha = digest(data)
            headers = header_versions(row, data)
            db.execute("INSERT OR IGNORE INTO snapshots VALUES(?,?)", (sha, data))
        db.execute("INSERT INTO events VALUES (?,?,?,?,?,?,?,?,?,?)",
                   (key, journal.stem.removesuffix("-wins"), address(row["va"]), won,
                    100 if won else row["pct"], now, len(verified), line, sha, json.dumps(headers)))


def attempt_totals(db):
    """Aggregate every worker's batches. An incomplete history has no safe upper bound."""
    totals = defaultdict(int)
    for va, payload in db.execute("SELECT va,payload FROM events"):
        count = json.loads(payload).get("attempts")
        if type(count) is float and count.is_integer():
            count = int(count)
        if type(count) is not int or count < 0:
            totals[va] = None
        elif totals[va] is not None:
            totals[va] += count
    return totals


def retry_queue(db, verified, *, max_attempts=None):
    catalog = json.loads(Path("config/functions.json").read_text())["functions"]
    sizes = {address(f["va"]): f["size"] for f in catalog if f["status"] == "unmatched"}
    matched = dict(db.execute("SELECT va,recorded FROM matched"))
    keyword_pattern = re.compile(r"[a-z]{5,}")
    wins_by_keyword = defaultdict(list)
    for at, payload in db.execute("SELECT recorded,payload FROM events WHERE won=1"):
        win = json.loads(payload)
        va = address(win["va"])
        if va in verified:
            # A reported technique becomes eligible only once the win has been verified.
            available = max(at, matched.get(va, at))
            for keyword in set(keyword_pattern.findall(str(win["techniques"]).lower())):
                wins_by_keyword[keyword].append((available, win["va"]))
    header_digests = {}
    queue = []
    totals = attempt_totals(db)
    for va, last, total in db.execute("SELECT va,max(recorded),max(total) FROM events WHERE won=0 GROUP BY va"):
        if va in verified or va not in sizes:
            continue
        attempts = totals[va]
        if max_attempts is not None and (attempts is None or attempts > max_attempts):
            continue
        payload, snapshot, worker = db.execute(
            "SELECT payload,snapshot,worker FROM events WHERE va=? AND won=0 ORDER BY pct DESC,recorded DESC,rowid DESC LIMIT 1",
            (va,)).fetchone()
        # A lower-scoring retry can already have tested newer headers.
        headers, = db.execute(
            "SELECT headers FROM events WHERE va=? AND won=0 ORDER BY recorded DESC,rowid DESC LIMIT 1",
            (va,)).fetchone()
        row = json.loads(payload)
        reasons = []
        for name in values(row["related"]) + values(row["dependencies"]):
            match = re.search(r"(1[0-9a-f]{8})$", str(name), re.I)
            if match and matched.get(address(match[1]), 0) > last:
                reasons.append(f"matched {name}")
        for name, old in json.loads(headers).items():
            if name not in header_digests:
                path = Path(name)
                header_digests[name] = digest(path.read_bytes()) if path.is_file() else None
            if header_digests[name] is None or header_digests[name] != old:
                reasons.append(f"changed {name}")
        dependency_changed = bool(reasons)
        if len(verified) >= total + 250:
            reasons.append("250 more matches")
        for keyword in set(keyword_pattern.findall(str(row["cause"]).lower())):
            for at, win_va in wins_by_keyword.get(keyword, ()):
                if at > last:
                    reasons.append(f"technique from {win_va}")
        if reasons:
            queue.append(dict(va=va, pct=row["pct"], file=row["file"], snapshot=snapshot,
                              worker=worker, target_bytes=sizes[va], attempts=attempts,
                              dependency_changed=dependency_changed,
                              reasons=sorted(set(reasons))))
    # Within each trigger group, prefer larger functions with fewer remaining differences.
    queue.sort(key=lambda r: (not r["dependency_changed"],
                              -r["target_bytes"] / (1 + r["target_bytes"] * (100 - r["pct"]) / 100),
                              -r["pct"], r["va"]))
    (WORK / "retries.json").write_text(json.dumps(queue, indent=2))
    return queue


def export_retry_list(db, queue):
    """Give search_drafts the actual ranked snapshots, even if a worker reused a path."""
    root = (WORK.parent / "wip").resolve()
    archive = root / "archived_retries"
    archive.mkdir(parents=True, exist_ok=True)
    paths = []
    for row in queue:
        sha = row["snapshot"]
        draft = Path(row["file"]).resolve()
        if not (draft.is_relative_to(root) and draft.suffix.lower() == ".cpp"
                and draft.is_file() and digest(draft.read_bytes()) == sha):
            record = db.execute("SELECT data FROM snapshots WHERE hash=?", (sha,)).fetchone()
            if not record or digest(record[0]) != sha:
                raise ValueError(f"Missing or corrupt snapshot for {row['va']}")
            draft = archive / f"{sha}.cpp"
            try:
                with draft.open("xb") as out:
                    out.write(record[0])
            except FileExistsError:
                if digest(draft.read_bytes()) != sha:
                    raise ValueError(f"Archived retry has been edited: {draft}") from None
        paths.append(draft.relative_to(root).as_posix())
    target = WORK / "retries.txt"
    target.write_text("".join(path + "\n" for path in dict.fromkeys(paths)), encoding="utf-8")
    return target


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--check-only", action="store_true", help="Validate journal records without changing the archive")
    ap.add_argument("--restore", help="Write the best archived draft for a VA into build/phase2/restored")
    ap.add_argument("--max-attempts", type=int, metavar="N",
                    help="Limit retry exports to at most N recorded attempts across all workers. "
                         "Exclude unknown totals. Use 14 for the first sweep.")
    ap.add_argument("--retry-list", action="store_true",
                    help="Export build/phase2/retries.txt for search_drafts using the ranked snapshot contents")
    args = ap.parse_args()
    if args.max_attempts is not None and (args.max_attempts < 0 or args.check_only):
        ap.error("--max-attempts requires a nonnegative number and cannot be used with --check-only")
    if args.check_only:
        if args.restore or args.retry_list:
            ap.error("--restore and --retry-list cannot be used with --check-only")
        check_journals()
        return
    WORK.mkdir(parents=True, exist_ok=True)
    report = json.loads(Path("build/match_results.json").read_text())
    verified = {address(k) for k, v in report["functions"].items() if v["exact"]}
    with sqlite3.connect(INDEX) as db:
        ingest(db, verified)
        queue = retry_queue(db, verified, max_attempts=args.max_attempts)
        if args.retry_list:
            print(export_retry_list(db, queue))
        pending = {v for v, in db.execute("SELECT DISTINCT va FROM events WHERE won=0")}
        print(f"Deferred {len(pending)}, subsequently verified {len(pending & verified)}, ready to revisit {len(queue)}")
        if args.restore:
            va = address(args.restore)
            record = db.execute("""SELECT data,hash FROM events JOIN snapshots ON hash=snapshot
                                   WHERE va=? ORDER BY pct DESC,recorded DESC,events.rowid DESC LIMIT 1""", (va,)).fetchone()
            if not record:
                ap.error(f"No archived draft for {va}")
            target = WORK / "restored" / f"{va}_{record[1][:12]}.cpp"
            target.parent.mkdir(exist_ok=True)
            with target.open("xb") as f:
                f.write(record[0])
            print(target)


if __name__ == "__main__":
    main()
