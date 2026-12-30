"""List large catalog entries with no observed attempt or no current compiled draft.

Evidence is limited to the current WIP tree and available reports, journals,
and archive. A current compiled draft needs a report matching the catalog
size and the still-annotated source file's recorded timestamp.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
from contextlib import closing
import json
import os
from pathlib import Path
import re
import sqlite3
import subprocess
from typing import NamedTuple


ROOT = Path(__file__).resolve().parents[1]
PRIOR_DRAFT_REF = "772d690"
NO_ATTEMPT = "no-recorded-attempt"
NO_DRAFT = "attempted-no-current-draft"
ANNOTATION = re.compile(rb"(?m)^[ \t]*//[ \t]*@decomp[ \t]+[^\r\n]*?\bva=(0x[\da-fA-F]+)\b")
SOURCE_SUFFIXES = {".cpp", ".cc", ".cxx", ".c", ".h", ".hpp"}


class FlowInstruction(NamedTuple):
    address: int
    size: int
    branch: bool = False
    call: bool = False
    direct_target: int | None = None


def flow_stats(instructions, start, size):
    """Measure a contiguous stream, counting direct calls beyond a target's first use."""
    end = start + size
    cursor = start
    count = branches = calls = repeated = 0
    targets = set()
    for insn in instructions:
        if insn.address != cursor or insn.size <= 0 or cursor + insn.size > end:
            return None
        cursor += insn.size
        count += 1
        branches += insn.branch
        if insn.call:
            calls += 1
            if insn.direct_target is not None:
                repeated += insn.direct_target in targets
                targets.add(insn.direct_target)
    if cursor != end or count == 0:
        return None
    density = branches / count
    # Prefer smaller instruction streams and fewer branches, discounting reusable direct calls.
    score = count * (1 + density) / (1 + repeated / max(1, calls))
    return dict(instructions=count, branches=branches, branch_density=density, calls=calls,
                repeated_calls=repeated, score=score)


def image_flow_stats(path, base, rows):
    import capstone
    from capstone.x86 import X86_OP_IMM
    import pefile

    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_64)
    decoder.detail = True

    def instructions(data, va):
        for insn in decoder.disasm(data, va):
            call = insn.group(capstone.CS_GRP_CALL)
            direct = call and insn.operands and insn.operands[0].type == X86_OP_IMM
            branch = insn.group(capstone.CS_GRP_JUMP) or insn.mnemonic in ("loop", "loope", "loopne")
            yield FlowInstruction(insn.address, insn.size, branch, call,
                                  insn.operands[0].imm if direct else None)

    results = {}
    try:
        with pefile.PE(str(path), fast_load=True) as image:
            if image.FILE_HEADER.Machine != 0x8664 or image.OPTIONAL_HEADER.ImageBase != base:
                raise ValueError("Flow ranking requires an x64 image matching the catalog base")
            for row in rows:
                va, size = address(row["va"]), row["size"]
                rva = va - base
                section = image.get_section_by_rva(rva)
                if section is None or not section.Characteristics & 0x20000000:
                    continue
                file_size = min(section.SizeOfRawData, section.Misc_VirtualSize or section.SizeOfRawData)
                if rva < section.VirtualAddress or rva + size > section.VirtualAddress + file_size:
                    continue
                try:
                    data = image.get_data(rva, size)
                    info = flow_stats(instructions(data, va), va, size) if len(data) == size else None
                except (capstone.CsError, pefile.PEFormatError):
                    continue
                if info is not None:
                    results[va] = info
    except (OSError, pefile.PEFormatError) as exc:
        raise ValueError(f"Could not open image for flow ranking: {exc}") from exc
    return results


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def address(value):
    return value if type(value) is int else int(value, 16)


def annotated_sources(directory, warnings):
    """Read source annotations without relying on compiler or generated reports."""
    if not directory.is_dir():
        warnings.append(f"Source tree unavailable: {directory}")
        return
    errors = 0

    def on_error(_error):
        nonlocal errors
        errors += 1

    for folder, _, files in os.walk(directory, onerror=on_error):
        for name in files:
            path = Path(folder) / name
            if path.suffix.lower() not in SOURCE_SUFFIXES:
                continue
            try:
                data = path.read_bytes()
            except OSError:
                errors += 1
                continue
            vas = {int(match[1], 16) for match in ANNOTATION.finditer(data)}
            if vas:
                yield path, vas
    if errors:
        warnings.append(f"{errors} unreadable source files or directories under {directory}")


def prior_drafts(root, ref):
    try:
        raw = subprocess.check_output(
            ["git", "show", f"{ref}:dashboard/data/drafts.json"],
            cwd=root, stderr=subprocess.DEVNULL,
        )
        drafts = json.loads(raw)["drafts"]
        # Require enough valid data to make a reliable reservation decision.
        scores = {}
        for rva, item in drafts.items():
            pct = item["pct"]
            if type(pct) not in (int, float) or not 0 <= pct <= 100:
                raise ValueError(f"Invalid historical draft percentage for RVA {rva}")
            scores[int(rva)] = pct
        return scores
    except (OSError, subprocess.CalledProcessError, ValueError, KeyError, TypeError, AttributeError) as exc:
        raise ValueError(f"Prior draft snapshot unavailable or invalid at {ref}") from exc


def claimed_addresses(phase):
    return {int(path.name, 16) for path in (phase / "claims").glob("*")
            if re.fullmatch(r"(?:0x)?[\da-fA-F]{9,16}", path.name)}


def journal_rows(phase, warnings):
    for path in sorted(phase.glob("*.jsonl")):
        if path.stem == "metrics":
            continue
        bad = 0
        try:
            with path.open(encoding="utf-8-sig") as journal:
                for line in journal:
                    if not line.strip():
                        continue
                    try:
                        row = json.loads(line)
                        va = address(row["va"])
                    except (ValueError, KeyError, TypeError):
                        bad += 1
                        continue
                    yield va, row
        except (OSError, UnicodeError):
            warnings.append(f"Could not read all records from {path}")
        if bad:
            warnings.append(f"Skipped {bad} invalid records in {path}")


def archive_addresses(path, warnings):
    if not path.is_file():
        return
    try:
        with closing(sqlite3.connect(path.resolve().as_uri() + "?mode=ro", uri=True)) as db:
            for va, snapshot in db.execute("""
                SELECT e.va, max(s.hash IS NOT NULL)
                FROM events e LEFT JOIN snapshots s ON s.hash=e.snapshot
                GROUP BY e.va
            """):
                yield address(va), snapshot
    except (sqlite3.Error, ValueError) as exc:
        warnings.append(f"Could not read all archive entries from {path}: {exc}")


def build_queue(root, *, min_size=1024, per_subsystem=8, bucket=None, include_non_game=False,
                prior_ref=PRIOR_DRAFT_REF, attempt_indexes=(), rank_by_flow=False):
    cfg = read_json(root / "decomp.json")
    paths = cfg["paths"]
    catalog = read_json(root / paths["functions_db"])["functions"]
    dashboard = read_json(root / "dashboard/data/progress.json")
    base = address(dashboard["meta"]["image_base"])
    dashboard_rows = {}
    for row in dashboard["functions"]:
        if not isinstance(row, list) or len(row) < 4 or type(row[0]) is not int or row[0] < 0:
            raise ValueError("Dashboard function row is missing a valid RVA")
        va = base + row[0]
        if va in dashboard_rows:
            raise ValueError(f"Duplicate dashboard VA {va:#x}")
        dashboard_rows[va] = row
    sections = dashboard["subsystems"]
    build = root / paths["build_dir"]
    phase = build / "phase2"
    work = build / "wip"
    warnings = []
    prior = prior_drafts(root, PRIOR_DRAFT_REF)
    if prior_ref and prior_ref != PRIOR_DRAFT_REF:
        for rva, pct in prior_drafts(root, prior_ref).items():
            prior[rva] = max(prior.get(rva, 0), pct)
    reserved = {base + rva for rva, pct in prior.items() if pct >= 99}
    reserved.update(claimed_addresses(phase))
    live = {va for _, vas in annotated_sources(root / paths["src_dir"], warnings) for va in vas}
    candidates = {}
    counts = Counter()
    catalog_addresses = set()
    for entry in catalog:
        va, size = address(entry["va"]), entry["size"]
        if va in catalog_addresses:
            raise ValueError(f"Duplicate catalog VA {va:#x}")
        catalog_addresses.add(va)
        row = dashboard_rows.get(va)
        status = entry.get("status", "unmatched")
        dash_status = row[3] if row else None
        if size < min_size or status in {"matched", "cleaned"} or dash_status in {1, 2}:
            continue
        if not include_non_game and (status in {"library", "sdk"} or dash_status in {3, 4}):
            continue
        if va in live:
            counts["excluded_live_source"] += 1
            continue
        if va in reserved:
            counts["excluded_reserved"] += 1
            continue
        section = sections[row[2]] if row else {"id": entry.get("subsystem", "unknown")}
        name = (row[4] if row and len(row) > 4 else "") or entry.get("name")
        file = (row[5] if row and len(row) > 5 else "") or entry.get("source_file")
        candidates[va] = dict(va=hex(va), size=size, subsystem=section["id"],
                              section=section.get("name", section["id"]), name=name, file=file)

    evidence = defaultdict(set)
    current = set()
    reports = defaultdict(list)

    def record(va, kind, file=None):
        if va in candidates:
            evidence[va].add(kind)
            if file and not candidates[va]["file"]:
                candidates[va]["file"] = file

    dashboard_drafts = root / "dashboard/data/drafts.json"
    try:
        bad = 0
        for rva in read_json(dashboard_drafts)["drafts"].keys():
            try:
                offset = int(rva)
                if offset < 0:
                    raise ValueError("RVA must be nonnegative")
            except (TypeError, ValueError):
                bad += 1
                continue
            record(base + offset, "dashboard draft")
        if bad:
            warnings.append(f"Skipped {bad} invalid RVA keys in {dashboard_drafts}")
    except (OSError, ValueError, KeyError, TypeError, AttributeError) as exc:
        warnings.append(f"Could not read all dashboard draft entries from {dashboard_drafts}: {exc}")
    for rva in prior:
        record(base + rva, "prior dashboard draft")

    report_paths = (build / "wip_report.json", build / "wip_fast.json", *sorted(phase.glob("wip*.json")))
    for path in (*report_paths, *attempt_indexes):
        if not path.is_file():
            if path in attempt_indexes or path == report_paths[0]:
                warnings.append(f"Attempt index unavailable: {path}")
            continue
        try:
            report = read_json(path)
            groups = (report if isinstance(report, dict) else {"attempts": report})
            bad = 0
            for key in ("candidates", "attempts", "failed", "missing"):
                rows = groups.get(key, [])
                if not isinstance(rows, list):
                    continue
                for item in rows:
                    try:
                        row = item if isinstance(item, dict) else {"va": item}
                        va = address(row["va"])
                    except (ValueError, KeyError, TypeError):
                        bad += 1
                        continue
                    if va not in candidates:
                        continue
                    name = row.get("file")
                    full_path = work / name if isinstance(name, str) and name else None
                    if full_path and full_path.is_relative_to(root):
                        name = full_path.relative_to(root).as_posix()
                    record(va, f"index:{path.name}", name if isinstance(name, str) else None)
                    compiled_size = row.get("compiled_size")
                    if (key == "candidates" and full_path and row.get("target_size") == candidates[va]["size"]
                            and type(compiled_size) is int and compiled_size > 0 and type(row.get("updated")) is int):
                        reports[(va, full_path)].append(row["updated"])
            if bad:
                warnings.append(f"Skipped {bad} invalid records in {path}")
        except (OSError, ValueError, KeyError, TypeError) as exc:
            warnings.append(f"Could not read all entries from {path}: {exc}")

    for path, vas in annotated_sources(work, warnings):
        for va in vas & candidates.keys():
            if "WIP annotation" not in evidence[va]:
                candidates[va]["file"] = path.relative_to(root).as_posix()
            record(va, "WIP annotation", path.relative_to(root).as_posix())
            stamps = reports.get((va, path))
            if stamps:
                try:
                    if int(path.stat().st_mtime) in stamps:
                        current.add(va)
                except OSError:
                    continue
    for va, row in journal_rows(phase, warnings):
        record(va, "worker journal", row.get("file"))
    for va, snapshot in archive_addresses(phase / "history.sqlite3", warnings):
        record(va, "archived snapshot" if snapshot else "archived journal")

    selected = []
    for va, row in candidates.items():
        if va in current:
            counts["excluded_current_draft"] += 1
            continue
        row["bucket"] = NO_DRAFT if va in evidence else NO_ATTEMPT
        row["evidence"] = sorted(evidence.get(va, ()))
        counts[row["bucket"]] += 1
        if bucket is None or row["bucket"] == bucket:
            selected.append(row)
    incomplete_flow = set()
    if rank_by_flow:
        fresh = [row for row in selected if row["bucket"] == NO_ATTEMPT]
        touched = [row for row in selected if row["bucket"] == NO_DRAFT]
        if fresh:
            metrics = image_flow_stats(root / cfg["binary_path"], base, fresh)
            incomplete_flow = {address(row["va"]) for row in fresh} - metrics.keys()
            counts["excluded_incomplete_flow"] = len(incomplete_flow)
            fresh = [row for row in fresh if address(row["va"]) in metrics]
            for row in fresh:
                row["flow"] = metrics[address(row["va"])]
        fresh.sort(key=lambda row: (row["flow"]["score"], -row["size"], row["va"]))
        touched.sort(key=lambda row: (-row["size"], row["va"]))
        selected = fresh + touched
    else:
        selected.sort(key=lambda row: (row["bucket"] != NO_ATTEMPT, -row["size"], row["va"]))
    section_counts = Counter()
    queue = []
    late_claims = (claimed_addresses(phase) - reserved) & candidates.keys() - current
    for va in late_claims:
        counts[candidates[va]["bucket"]] -= 1
        counts["excluded_reserved"] += 1
        if va in incomplete_flow:
            counts["excluded_incomplete_flow"] -= 1
    for row in selected:
        if address(row["va"]) in late_claims:
            continue
        subsystem = row["subsystem"]
        if section_counts[subsystem] < per_subsystem:
            queue.append(row)
            section_counts[subsystem] += 1
    return {"counts": dict(counts), "queue": queue, "warnings": warnings}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--min-size", type=int, default=1024, help="Minimum catalog size in bytes")
    parser.add_argument("--per-subsystem", type=int, default=8, help="Maximum rows per dashboard subsystem")
    parser.add_argument("--bucket", choices=(NO_ATTEMPT, NO_DRAFT))
    parser.add_argument("--include-non-game", action="store_true")
    parser.add_argument("--prior-draft-ref", default=PRIOR_DRAFT_REF,
                        help="Additional Git revision for historical evidence and reservations")
    parser.add_argument("--attempt-index", type=Path, action="append", default=[],
                        help="Additional JSON list or report with candidates, attempts, failed, or missing rows")
    parser.add_argument("--rank-by-flow", action="store_true",
                        help="Rank no-attempt entries by instruction count, branch density, and repeated calls")
    parser.add_argument("--json", action="store_true", help="Emit JSON on stdout")
    args = parser.parse_args()
    if min(args.min_size, args.per_subsystem) < 1:
        parser.error("--min-size and --per-subsystem must be positive")
    try:
        result = build_queue(ROOT, min_size=args.min_size, per_subsystem=args.per_subsystem,
                             bucket=args.bucket, include_non_game=args.include_non_game,
                             prior_ref=args.prior_draft_ref, attempt_indexes=args.attempt_index,
                             rank_by_flow=args.rank_by_flow)
    except ValueError as exc:
        parser.error(str(exc))
    if args.json:
        print(json.dumps(result, indent=2))
        return
    for key, count in sorted(result["counts"].items()):
        print(f"{key:30} {count:7,}")
    for row in result["queue"]:
        flow = row.get("flow")
        metrics = (f' | {flow["instructions"]} insns, {flow["branch_density"]:.1%} branches, '
                   f'{flow["repeated_calls"]} repeated calls') if flow else ""
        print(f'{row["va"]} {row["size"]:6,} B  {row["subsystem"]:24} {row["bucket"]:26} '
              f'{row["name"] or ""} {row["file"] or ""}{metrics}')
    for warning in result["warnings"]:
        print(f"Warning: {warning}")


if __name__ == "__main__":
    main()
