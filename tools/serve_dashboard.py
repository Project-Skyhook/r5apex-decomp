#!/usr/bin/env python3
"""
Local server for the r5apex.exe decomp treemap dashboard.

Serves static assets from decomp/dashboard/ and exposes live API endpoints:
  GET  /api/disasm?rva=0x...   -> Live Capstone disassembly + string refs from r5apex.exe
  POST /api/verify             -> Runs tools/verify_match.py and returns updated summary
  POST /api/override           -> Saves function rename / subsystem / status override to config/overrides.json
"""

from __future__ import annotations

import argparse
import json
import subprocess
import sys
import urllib.parse
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

import pefile

ROOT = Path(__file__).resolve().parent.parent
DASHBOARD_DIR = ROOT / "dashboard"

# Import disassembly helper from tools/diff_func.py
sys.path.insert(0, str(ROOT / "tools"))
from diff_func import disassemble_function  # noqa: E402


class BinaryCache:
    def __init__(self):
        self.cfg = json.loads((ROOT / "decomp.json").read_text(encoding="utf-8"))
        exe_path = (ROOT / self.cfg["binary_path"]).resolve()
        self.pe = pefile.PE(str(exe_path), fast_load=True)
        self.img_base = self.pe.OPTIONAL_HEADER.ImageBase
        self.raw = exe_path.read_bytes()
        self.secs = {s.Name.rstrip(b"\x00").decode("latin1"): s for s in self.pe.sections}
        self._load_funcs()

    def _load_funcs(self):
        db = json.loads((ROOT / self.cfg["paths"]["functions_db"]).read_text(encoding="utf-8"))
        self.func_by_rva = {f["rva"]: f for f in db["functions"]}


CACHE: BinaryCache | None = None


def draft_diff(cache: BinaryCache, rva: int, size: int, scan: str):
    """Read a local scan object without compiling or serving draft source."""
    import verify_match as vm
    from wip_dashboard import draft_object

    build = ROOT / cache.cfg["paths"]["build_dir"]
    report = json.loads((build / "wip_report.json").read_text(encoding="utf-8"))
    if report["generated_at"] != scan:
        return None
    va = cache.img_base + rva
    entry = next((e for e in report["candidates"] if int(e["va"], 16) == va), None)
    if not entry or entry["target_size"] != size:
        return None
    rel = entry["file"]
    root = Path(report["wip_dir"]).resolve()
    cpp = root / rel
    if not root.is_relative_to((build / "wip").resolve()) or not cpp.resolve().is_relative_to(root):
        return None
    if not cpp.is_file() or int(cpp.stat().st_mtime) != entry["updated"]:
        return None
    obj = draft_object(build, cpp, rel, report.get("incremental", False))
    if entry["ltcg"]:
        symbols = vm.parse_ltcg_dll(obj.with_suffix(".ltcg.dll"), obj.with_suffix(".ltcg.map"),
                                    vm.parse_directives(cpp)[3])
    else:
        symbols = vm.parse_coff_obj(obj)
    if entry["symbol"] not in symbols:
        return None
    compiled = symbols[entry["symbol"]]["bytes"]
    offset = cache.pe.get_offset_from_rva(rva)
    return vm.format_asm_diff(va, cache.raw[offset:offset + size], compiled)


class DashboardHandler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(DASHBOARD_DIR), **kwargs)

    def log_message(self, format, *args):
        # Keep console output clean
        if args and str(args[0]).startswith(("POST", "GET /api/")):
            super().log_message(format, *args)

    def _send_json(self, obj: dict, status: int = 200):
        body = json.dumps(obj).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        parsed = urllib.parse.urlparse(self.path)
        if parsed.path == "/api/disasm":
            qs = urllib.parse.parse_qs(parsed.query)
            rva_s = (qs.get("rva") or [""])[0]
            try:
                rva = int(rva_s, 16) if rva_s.startswith("0x") else int(rva_s)
            except ValueError:
                return self._send_json({"error": "invalid rva"}, 400)
            fn = CACHE.func_by_rva.get(rva)
            if not fn:
                return self._send_json({"error": "function not found"}, 404)
            limit = min(int((qs.get("limit") or ["300"])[0]), 2000)
            res = disassemble_function(CACHE.raw, CACHE.img_base, CACHE.secs, rva, fn["size"], max_insns=limit)
            res["name"] = fn["name"]
            res["name_source"] = fn.get("name_source", "auto")
            res["subsystem"] = fn["subsystem"]
            res["status"] = fn["status"]
            res["kind"] = fn.get("kind", "pdata")
            if "scan" in qs:
                try:
                    res["draft_diff"] = draft_diff(CACHE, rva, fn["size"], qs["scan"][0])
                except (OSError, KeyError, ValueError):
                    res["draft_diff"] = None
            # If matched source exists, include snippet
            match_path = ROOT / CACHE.cfg["paths"]["build_dir"] / "match_results.json"
            if match_path.exists():
                mr = json.loads(match_path.read_text(encoding="utf-8")).get("functions", {}).get(fn["va"])
                if mr:
                    res["match_info"] = mr
            return self._send_json(res)
        return super().do_GET()

    def do_POST(self):
        parsed = urllib.parse.urlparse(self.path)
        length = int(self.headers.get("Content-Length", "0"))
        body = self.rfile.read(length) if length > 0 else b"{}"
        try:
            payload = json.loads(body.decode("utf-8"))
        except Exception:
            payload = {}

        if parsed.path == "/api/verify":
            proc = subprocess.run(
                [sys.executable, str(ROOT / "tools" / "verify_match.py")],
                capture_output=True,
                text=True,
            )
            return self._send_json({
                "ok": proc.returncode == 0,
                "output": (proc.stdout + "\n" + proc.stderr).strip(),
            })

        if parsed.path == "/api/override":
            va = payload.get("va")
            if not va or not isinstance(va, str):
                return self._send_json({"error": "missing va"}, 400)
            ov_path = ROOT / CACHE.cfg["paths"]["overrides_db"]
            overrides = json.loads(ov_path.read_text(encoding="utf-8")) if ov_path.exists() else {}
            entry = overrides.get(va, {})
            for field in ("name", "subsystem", "status", "notes"):
                if field in payload and payload[field] is not None and payload[field] != "":
                    entry[field] = payload[field]
            overrides[va] = entry
            ov_path.write_text(json.dumps(overrides, indent=2), encoding="utf-8")
            subprocess.run([sys.executable, str(ROOT / "tools" / "export_dashboard_data.py")], check=False)
            return self._send_json({"ok": True, "override": entry})

        return self._send_json({"error": "unknown endpoint"}, 404)


def main():
    global CACHE
    parser = argparse.ArgumentParser(description="Serve the r5apex.exe decomp treemap dashboard.")
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=8765)
    args = parser.parse_args()

    print("[serve] Loading r5apex.exe binary cache for live disassembly...")
    CACHE = BinaryCache()
    server = ThreadingHTTPServer((args.host, args.port), DashboardHandler)
    print(f"[serve] r5apex.exe Decomp Dashboard running at http://{args.host}:{args.port}/")
    print("[serve] Press Ctrl+C to stop.")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\n[serve] Shutting down.")


if __name__ == "__main__":
    main()
