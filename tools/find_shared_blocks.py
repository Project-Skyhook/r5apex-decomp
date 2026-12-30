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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--min-size", type=int, default=350)
    parser.add_argument("--window", type=int, default=12)
    parser.add_argument("--min-coverage", type=float, default=0.3)
    parser.add_argument("--limit", type=int, default=30)
    parser.add_argument("--json", type=Path)
    args = parser.parse_args()
    if args.window < 4 or not 0 <= args.min_coverage <= 1:
        parser.error("Expected window >= 4 and coverage in [0, 1]")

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
            if size >= args.min_size:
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
        print("{target} {shared}/{size} B  {symbol}  {file}".format(**row))


if __name__ == "__main__":
    main()
