"""Read pseudocode for selected functions from an already open local IDA database."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import time
import urllib.request

import verify_match as vm


def validate_target(health, target):
    """Allow an identical local copy of the configured input file."""
    if health.get("status") != "ok" or not health.get("auto_analysis_ready"):
        raise ValueError("Wait for analysis to finish")
    source = Path(health["input_path"])
    if not source.is_absolute() or str(source).startswith(("//", "\\\\")):
        raise ValueError("Expected a local file")
    digest = hashlib.sha256(target.read_bytes()).hexdigest()
    if not source.samefile(target) and hashlib.sha256(source.read_bytes()).hexdigest() != digest:
        raise ValueError("The open database uses a different executable")
    return digest


def fetch(port, name, **args):
    if name not in {"server_health", "decompile"}:
        raise ValueError("Unknown query")
    body = dict(jsonrpc="2.0", id=1, method="tools/call", params=dict(name=name, arguments=args))
    request = urllib.request.Request(
        f"http://127.0.0.1:{port}/mcp", data=json.dumps(body).encode(),
        headers={"Content-Type": "application/json", "Accept": "application/json, text/event-stream"})
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({}))
    with opener.open(request, timeout=30) as stream:
        data = json.load(stream)
    result = data.get("result", {})
    if not result.get("structuredContent") or result.get("isError"):
        raise ValueError(data.get("error") or result.get("content", "No answer"))
    return result["structuredContent"]


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("addresses", nargs="+", type=lambda s: int(s, 16))
    ap.add_argument("--port", type=int, default=13337)
    ap.add_argument("--offset", type=int, default=0)
    ap.add_argument("--limit", type=int, default=150)
    ap.add_argument("--summary", action="store_true")
    args = ap.parse_args()
    if not 1 <= args.port <= 65535 or not 1 <= args.limit <= 5000 or args.offset < 0:
        ap.error("Invalid port, line limit or offset")
    cfg = vm.load_config()
    work = vm.ROOT / cfg["paths"]["build_dir"] / "phase2"
    (work / "hints").mkdir(parents=True, exist_ok=True)
    health = fetch(args.port, "server_health")
    target = vm.ROOT / cfg["binary_path"]
    digest = validate_target(health, target)
    database = json.loads((vm.ROOT / cfg["paths"]["functions_db"]).read_text())
    if int(health["imagebase"], 16) != int(database["meta"]["image_base"], 16):
        ap.error("Image base differs from the function catalog")
    known = {int(f["va"], 16) for f in database["functions"]}
    head = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=vm.ROOT, text=True).strip()
    for va in dict.fromkeys(args.addresses):
        if va not in known:
            ap.error(f"{va:#x} is outside the function catalog")
        start = time.monotonic()
        data = fetch(args.port, "decompile", addr=hex(va), include_addresses=False,
                     offset=args.offset, max_lines=args.limit)
        if not data.get("code") or int(data["addr"], 16) != va:
            raise ValueError(f"No function entry at {va:#x}")
        row = dict(head=head, va=hex(va), binary=digest, seconds=round(time.monotonic()-start, 3),
                   summary=args.summary, offset=args.offset, lines=data["line_count"])
        with (work / "hints" / "ida_queries.jsonl").open("a", encoding="utf8") as log:
            log.write(json.dumps(row) + "\n")
        print(f"{va:#x} lines={data['total_lines']} truncated={data['truncated']}")
        if not args.summary:
            print(data["code"])


if __name__ == "__main__":
    main()
