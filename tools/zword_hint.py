"""Get advisory pseudocode for selected target functions, using the local Zword CLI.

Set ZWORD_EXE or use --exe. Output is inference only. The MSVC verification
and relocation checks remain authoritative for promotion.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import time

import verify_match as vm


def query(exe, binary, digest, address, store, timeout):
    args = [str(exe), "decompile", str(binary), hex(address), "--detail", "full", "--store", str(store)]
    result = subprocess.run(args, capture_output=True, timeout=timeout)
    if result.returncode:
        raise RuntimeError((result.stdout or result.stderr).decode("utf-8", "replace")[-500:])
    data = json.loads(result.stdout)
    if data.get("binary_id") != digest or int(data["address"], 16) != address:
        raise ValueError(f"Unexpected binary or entry for {address:#x}")
    if data.get("address_match") != "entry" or not data.get("pseudocode"):
        raise ValueError(f"No entry at {address:#x}")
    return data


def main():
    cfg = vm.load_config()
    work = vm.ROOT / cfg["paths"]["build_dir"] / "phase2"
    path = work / "zword.path"
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("addresses", nargs="+", type=lambda s: int(s, 16))
    ap.add_argument("--exe", type=Path)
    ap.add_argument("--summary", action="store_true")
    ap.add_argument("--timeout", type=int, default=45)
    args = ap.parse_args()
    exe = args.exe or os.getenv("ZWORD_EXE") or shutil.which("zword")
    if not exe and path.exists():
        exe = path.read_text(encoding="utf-8-sig").strip()
    if not exe or not Path(exe).is_file():
        ap.error("Set ZWORD_EXE or pass --exe with the CLI path")
    binary = vm.ROOT / cfg["binary_path"]
    digest = hashlib.sha256(binary.read_bytes()).hexdigest()
    store = work / "zword"
    (work / "hints").mkdir(parents=True, exist_ok=True)
    head = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=vm.ROOT, text=True).strip()
    sizes = {int(row["va"], 16): row["size"] for row in
             json.loads((vm.ROOT / cfg["paths"]["functions_db"]).read_text())["functions"]}
    failed = False
    for va in dict.fromkeys(args.addresses):
        start = time.monotonic()
        try:
            data = query(exe, binary, digest, va, store, args.timeout)
        except (ValueError, RuntimeError, OSError, subprocess.TimeoutExpired, KeyError) as exc:
            print(f"{va:#x} unavailable ({exc})")
            failed = True
            continue
        info = data["decompilation"]
        row = dict(head=head, va=hex(va), binary=digest, seconds=round(time.monotonic()-start, 3),
                   status=info["status"], analysis=data["analysis_status"], unknowns=info["unknown_count"],
                   complete_text=data["complete_text"], catalog_size=sizes.get(va),
                   inferred_size=(data.get("function") or {}).get("size"), summary=args.summary)
        with (work / "hints" / "zword_queries.jsonl").open("a", encoding="utf8") as log:
            log.write(json.dumps(row) + "\n")
        print(f"{va:#x} {row['status']} analysis={row['analysis']} unknowns={row['unknowns']} "
              f"catalog={row['catalog_size']} inferred={row['inferred_size']} full={row['complete_text']}")
        if not args.summary:
            print(data["pseudocode"])
    if failed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
