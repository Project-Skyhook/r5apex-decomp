"""Find direct calls with inconsistent argument counts in the C++ sources.

This is a review aid, independent of byte verification. An omitted forwarded
argument can leave the register untouched and still produce identical code.
Scan address-suffixed names and compare their uses across files. Restrict
reports to groups involving a particular source or draft by passing its path.
"""

from __future__ import annotations

import argparse
import json
import re
from collections import defaultdict
from pathlib import Path

from audit_relocs import ROOT, identifier_address

# Keep line numbers and suppress punctuation inside comments and literals.
TOKENS = re.compile(r"""//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""", re.S)
NAME = re.compile(r"\b(\w+_(?:0x)?1[0-9A-Fa-f]{8}(?:_[wW]\d\w*)?)\s*\(")
PREFIX = re.compile(r"[\w:<>*&\s]+")


def arguments(text, start):
    """Read a balanced list after its opening parenthesis. Skip ambiguous syntax."""
    stack = [")"]
    close = {"(": ")", "[": "]", "{": "}"}
    count = 0
    for i in range(start, min(len(text), start + 4096)):
        c = text[i]
        if c in close:
            stack.append(close[c])
        elif c in ")]}":
            if stack.pop() != c:
                return None
            if not stack:
                body = text[start:i].strip()
                return (count + 1 if body and body != "void" else 0, body, i + 1)
        elif len(stack) == 1:
            if c == ",":
                count += 1
            elif c in "<>;#":
                # Comparisons and templates can both occur here.
                if c != ">" or text[i - 1] != "-":
                    return None
    return None


def scan(path, text):
    def blank(match):
        return (" " if match[0].startswith("/") else "0") + "\n" * match[0].count("\n")

    code = TOKENS.sub(blank, text)
    for m in NAME.finditer(code):
        parsed = arguments(code, m.end())
        if parsed is None:
            continue
        n, body, end = parsed
        prefix = code[max(code.rfind(c, 0, m.start()) for c in "\n;{}") + 1:m.start()].strip()
        if prefix.endswith((".", "->", "::")):
            continue
        decl = bool(prefix and prefix != "return" and PREFIX.fullmatch(prefix))
        if decl:
            if "..." in body or "=" in body:
                kind = "variable"
            elif code[end:end + 128].lstrip().startswith("{"):
                kind = "definition"
            else:
                # A declaration alone can be an address-only callback.
                continue
        else:
            kind = "call"
        yield identifier_address(m[1]), dict(file=str(path), line=code.count("\n", 0, m.start()) + 1,
                                             name=m[1], count=n, kind=kind)


def conflicts(sources, focus=()):
    groups = defaultdict(list)
    for path, text in sources:
        for va, item in scan(path, text):
            groups[va].append(item)
    focus = set(map(str, focus))
    for va, rows in sorted(groups.items()):
        if focus and not any(r["file"] in focus for r in rows):
            continue
        if any(r["kind"] == "variable" for r in rows):
            continue
        if len({r["count"] for r in rows}) > 1 and any(r["kind"] == "call" for r in rows):
            yield {"va": hex(va), "sites": rows}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("files", nargs="*", type=Path, help="Only report conflicts involving these files.")
    ap.add_argument("--json", type=Path)
    args = ap.parse_args()
    focus = {f.resolve() for f in args.files}
    paths = sorted(set((ROOT / "src").rglob("*.cpp")) | focus)
    sources = ((p, p.read_text(encoding="utf-8-sig", errors="replace")) for p in paths)
    found = list(conflicts(sources, focus))
    if args.json:
        args.json.write_text(json.dumps(found, indent=2) + "\n", encoding="utf-8")
    for group in found:
        print(group["va"])
        for r in group["sites"]:
            print(f"  {r['count']} args  {r['kind']}  {r['name']}  {r['file']}:{r['line']}")
    print(f"{len(found)} addresses with inconsistent argument counts in {len(paths)} files")


if __name__ == "__main__":
    main()
