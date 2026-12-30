"""Rank unmatched functions by instruction windows shared with verified source.

Repeated inline helpers can span functions of very different sizes. Coverage
here is only a search heuristic. No part of it counts towards exact matches.
"""
import argparse
import collections
import json
import re
from pathlib import Path

from top_unmatched import _load_text_section, _make_disassembler
from verify_match import ROOT, collect_live_src_symbols


def coverage(intervals):
    """Union size for half-open instruction ranges in one target."""
    end = total = 0
    for start, stop in sorted(intervals):
        total += max(0, stop - max(start, end))
        end = max(stop, end)
    return total


def shape(mnemonic, operands):
    if (mnemonic == "call" or mnemonic.startswith("j")) and operands.startswith("0x"):
        operands = "direct"
    else:
        operands = re.sub(r"0x[0-9a-f]+", "N", operands)
    return mnemonic, operands


def choose_sources(ranges, limit):
    """Greedily choose helpers by previously uncovered target bytes."""
    candidates = {k: v for k, v in ranges.items() if len(v) >= 4}
    covered = []
    used = 0
    for _ in range(limit):
        if not candidates:
            break
        source = max(candidates, key=lambda k: (coverage(covered + candidates[k]), -k))
        covered.extend(candidates.pop(source))
        total = coverage(covered)
        if total == used:
            break
        yield source, total - used
        used = total


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--min-size", type=int, default=350)
    parser.add_argument("--window", type=int, default=12)
    parser.add_argument("--min-coverage", type=float, default=0.3)
    parser.add_argument("--limit", type=int, default=30)
    parser.add_argument("--combine", type=int, metavar="N",
                        help="Rank each target once using up to N complementary sources")
    parser.add_argument("--claims", type=Path, help="Skip VAs claimed in this directory")
    parser.add_argument("--json", type=Path)
    args = parser.parse_args()
    if args.window < 4 or not 0 <= args.min_coverage <= 1:
        parser.error("Expected window >= 4 and coverage in [0, 1]")
    if args.combine is not None and args.combine < 1:
        parser.error("--combine requires a positive source count")
    if args.claims and not args.claims.is_dir():
        parser.error("--claims requires an existing directory")
    claimed = set()
    if args.claims:
        for path in args.claims.iterdir():
            if path.is_file() and re.fullmatch(r"(?:0[xX])?[a-fA-F0-9]+", path.name):
                claimed.add(int(path.name, 16))

    base, rva, text = _load_text_section()
    md = _make_disassembler()
    md.detail = False
    tokens = {}

    def windows(va, size, step):
        off = va - base - rva
        if off < 0 or off + size > len(text):
            return
        ins = list(md.disasm_lite(text[off:off + size], 0))
        codes = [tokens.setdefault(shape(m, o), len(tokens)) for _, _, m, o in ins]
        for i in range(0, len(ins) - args.window + 1, step):
            pos, length = ins[i + args.window - 1][:2]
            yield tuple(codes[i:i + args.window]), ins[i][0], pos + length

    sources = collect_live_src_symbols(ROOT / "src")
    data = json.loads((ROOT / "config/functions.json").read_text(encoding="utf8"))
    index = {}
    pending = []
    for fn in data["functions"]:
        va, size = int(fn["va"], 16), fn["size"]
        if fn.get("status") in ("library", "sdk"):
            continue
        if va not in sources:
            if size >= args.min_size and va not in claimed:
                pending.append((va, size))
            continue
        for key, start, _ in windows(va, size, 4):
            # Discard boilerplate shared across many different functions.
            hits = index.setdefault(key, {})
            if len(hits) <= 4:
                hits.setdefault(va, start)

    rows = []
    for va, size in pending:
        ranges = collections.defaultdict(list)
        first = {}
        for key, start, end in windows(va, size, 1):
            hits = index.get(key)
            if hits and len(hits) <= 4:
                for src, pos in hits.items():
                    ranges[src].append((start, end))
                    first.setdefault(src, (start, pos))
        if args.combine:
            helpers = []
            for src, gain in choose_sources(ranges, args.combine):
                name, path = sources[src]
                helpers.append(dict(source=hex(src), symbol=name, file=str(path),
                                    offsets=first[src], added=gain))
            count = sum(h["added"] for h in helpers)
            if helpers and count >= size * args.min_coverage:
                primary = {k: v for k, v in helpers[0].items() if k != "added"}
                rows.append(dict(target=hex(va), size=size, shared=count,
                                 helpers=helpers, **primary))
            continue
        for src, intervals in ranges.items():
            count = coverage(intervals)
            if count < size * args.min_coverage or len(intervals) < 4:
                continue
            name, path = sources[src]
            rows.append(dict(target=hex(va), size=size, shared=count, source=hex(src),
                             symbol=name, file=str(path), offsets=first[src]))
    rows.sort(key=lambda r: r["shared"] ** 1.42 / r["size"], reverse=True)
    if args.json:
        args.json.write_text(json.dumps(rows, indent=2) + "\n", encoding="utf8")
    for row in rows[:args.limit]:
        if not args.combine:
            print("{target} {shared}/{size} B  {symbol}  {file}".format(**row))
            continue
        print("{target} {shared}/{size} B".format(**row))
        for helper in row["helpers"]:
            print("    +{added} B  {symbol}  {file}".format(**helper))


if __name__ == "__main__":
    main()
