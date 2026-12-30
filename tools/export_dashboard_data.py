#!/usr/bin/env python3
"""
Export compact dashboard/data/progress.json from config/functions.json,
config/subsystems.json, config/overrides.json, and build/match_results.json.

Status codes (compact integer encoding for fast browser loading):
  0 = unmatched  (Not matched yet)
  1 = matched    (Still to clean up - matched byte-for-byte, raw code)
  2 = cleaned    (Cleaned up - readable matching code)
  3 = library    (Library and filler - nothing to clean up, excluded from game %)
  4 = sdk        (SDK or linker, excluded from game % even when verified)
"""

from __future__ import annotations

import json
import time
from collections import defaultdict
from pathlib import Path


ROOT = Path(__file__).resolve().parent.parent

STATUS_TO_CODE = {
    "unmatched": 0,
    "matched": 1,
    "cleaned": 2,
    "library": 3,
    "sdk": 4,
}


def main():
    cfg = json.loads((ROOT / "decomp.json").read_text(encoding="utf-8"))
    subsys_cfg = json.loads((ROOT / cfg["paths"]["subsystems_config"]).read_text(encoding="utf-8"))
    funcs_db = json.loads((ROOT / cfg["paths"]["functions_db"]).read_text(encoding="utf-8"))

    overrides_path = ROOT / cfg["paths"]["overrides_db"]
    overrides = json.loads(overrides_path.read_text(encoding="utf-8")) if overrides_path.exists() else {}

    match_path = ROOT / cfg["paths"]["build_dir"] / "match_results.json"
    match_data = json.loads(match_path.read_text(encoding="utf-8")) if match_path.exists() else {}
    match_funcs = match_data.get("functions", {})

    subsystems = subsys_cfg["subsystems"]
    subsys_index = {s["id"]: idx for idx, s in enumerate(subsystems)}
    img_base = int(cfg["image_base"], 16)

    # Stats buckets
    bytes_by_status = [0, 0, 0, 0, 0]
    count_by_status = [0, 0, 0, 0, 0]
    sub_stats = [
        {
            "id": s["id"],
            "name": s["name"],
            "description": s.get("description", ""),
            "priority": s.get("priority", "normal"),
            "bytes_by_status": [0, 0, 0, 0, 0],
            "count_by_status": [0, 0, 0, 0, 0],
            "total_bytes": 0,
            "total_funcs": 0,
            "game_bytes": 0,
            "game_funcs": 0,
            "matched_bytes": 0,
            "matched_funcs": 0,
            "cleaned_bytes": 0,
            "cleaned_funcs": 0,
        }
        for s in subsystems
    ]

    # Compact function rows: [rva, size, subsys_idx, status_code, name_or_empty, source_file_or_empty]
    # (Empty name means auto-named sub_<va>, reconstructed client-side to cut JSON size by ~40%)
    compact_rows = []
    verified_sdk = {}
    for fn in funcs_db["functions"]:
        rva = fn["rva"]
        va_hex = fn["va"]
        size = fn["size"]
        name = fn["name"]
        sub_id = fn["subsystem"]
        status = fn["status"]
        src_file = fn.get("source_file", "")

        # Apply override
        ov = overrides.get(va_hex) or overrides.get(f"0x{rva:x}")
        if ov:
            name = ov.get("name", name)
            sub_id = ov.get("subsystem", sub_id)
            status = ov.get("status", status)
            src_file = ov.get("source_file", src_file)

        # Apply verified match results (takes precedence for matched/cleaned)
        mr = match_funcs.get(va_hex)
        if mr:
            if mr.get("exact") and status == "sdk":
                # SDK support code can satisfy game references without enlarging the game.
                verified_sdk[va_hex] = size
            elif mr.get("exact"):
                status = mr.get("verified_status", "matched")
            if mr.get("name"):
                name = mr["name"]
            if mr.get("subsystem") and mr["subsystem"] in subsys_index:
                sub_id = mr["subsystem"]
            if mr.get("source_file"):
                src_file = mr["source_file"]

        s_idx = subsys_index.get(sub_id, 0)
        st_code = STATUS_TO_CODE.get(status, 0)

        bytes_by_status[st_code] += size
        count_by_status[st_code] += 1

        ss = sub_stats[s_idx]
        ss["bytes_by_status"][st_code] += size
        ss["count_by_status"][st_code] += 1
        ss["total_bytes"] += size
        ss["total_funcs"] += 1
        if st_code in (0, 1, 2):  # game code (counted)
            ss["game_bytes"] += size
            ss["game_funcs"] += 1
        if st_code in (1, 2):  # matched byte-for-byte
            ss["matched_bytes"] += size
            ss["matched_funcs"] += 1
        if st_code == 2:
            ss["cleaned_bytes"] += size
            ss["cleaned_funcs"] += 1

        auto_name = f"sub_{img_base + rva:x}"
        stored_name = "" if name == auto_name else name
        if src_file:
            compact_rows.append([rva, size, s_idx, st_code, stored_name, src_file])
        elif stored_name:
            compact_rows.append([rva, size, s_idx, st_code, stored_name])
        else:
            compact_rows.append([rva, size, s_idx, st_code])

    # Compute overall summary metrics matching reference screenshot semantics:
    # - Game code = unmatched(0) + matched(1) + cleaned(2)
    # - Excluded = library(3) + sdk(4)
    # - Main headline % = matched / game_code; parenthetical % = matched / all_code
    all_bytes = sum(bytes_by_status)
    all_funcs = sum(count_by_status)
    game_bytes = bytes_by_status[0] + bytes_by_status[1] + bytes_by_status[2]
    game_funcs = count_by_status[0] + count_by_status[1] + count_by_status[2]
    matched_bytes = bytes_by_status[1] + bytes_by_status[2]
    matched_funcs = count_by_status[1] + count_by_status[2]

    def pct(num: int, den: int) -> float:
        return round((num / den) * 100.0, 2) if den > 0 else 0.0

    for ss in sub_stats:
        ss["matched_code_pct"] = pct(ss["matched_bytes"], ss["game_bytes"]) if ss["game_bytes"] > 0 else 100.0
        ss["cleaned_code_pct"] = pct(ss["cleaned_bytes"], ss["game_bytes"]) if ss["game_bytes"] > 0 else 0.0

    out = {
        "meta": {
            "project_name": cfg["display_name"],
            "binary_name": cfg["binary_name"],
            "build_label": cfg["build_label"],
            "image_base": cfg["image_base"],
            "expected_compiler": cfg["expected_compiler"]["name"],
            "active_compiler": match_data.get("compiler", "Not run yet"),
            "updated_at": time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime()),
            "updated_display": time.strftime("%d %b %Y, %I:%M %p", time.localtime()),
        },
        "summary": {
            "all_bytes": all_bytes,
            "all_funcs": all_funcs,
            "game_bytes": game_bytes,
            "game_funcs": game_funcs,
            "matched_bytes": matched_bytes,
            "matched_funcs": matched_funcs,
            "verified_sdk_bytes": sum(verified_sdk.values()),
            "verified_sdk_funcs": len(verified_sdk),
            "matched_code_pct": pct(matched_bytes, game_bytes),
            "matched_code_all_pct": pct(matched_bytes, all_bytes),
            "matched_funcs_pct": pct(matched_funcs, game_funcs),
            "matched_funcs_all_pct": pct(matched_funcs, all_funcs),
            "bytes_by_status": bytes_by_status,
            "count_by_status": count_by_status,
            "pct_game_bytes_by_status": [
                pct(bytes_by_status[0], game_bytes),
                pct(bytes_by_status[1], game_bytes),
                pct(bytes_by_status[2], game_bytes),
                pct(bytes_by_status[3], all_bytes),
                pct(bytes_by_status[4], all_bytes),
            ],
            "pct_game_funcs_by_status": [
                pct(count_by_status[0], game_funcs),
                pct(count_by_status[1], game_funcs),
                pct(count_by_status[2], game_funcs),
                pct(count_by_status[3], all_funcs),
                pct(count_by_status[4], all_funcs),
            ],
        },
        "subsystems": sub_stats,
        "verified_sdk": verified_sdk,
        "functions": compact_rows,
    }

    out_path = ROOT / cfg["paths"]["dashboard_data"]
    out_path.parent.mkdir(parents=True, exist_ok=True)
    with open(out_path, "w", encoding="utf-8") as f:
        json.dump(out, f, separators=(",", ":"))

    mb = out_path.stat().st_size / (1024 * 1024)
    print(
        f"[export] Wrote {out_path} ({mb:.2f} MB) | "
        f"{all_funcs:,} total funcs ({game_funcs:,} game, {count_by_status[3]:,} library/filler, {count_by_status[4]:,} sdk/linker)"
    )


if __name__ == "__main__":
    main()
