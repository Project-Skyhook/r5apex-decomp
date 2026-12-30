"""Publish draft metrics and fixed diagnostic labels, keyed by game function RVA."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DATA = ROOT / "dashboard/data"


HINTS = {
    "reg-perm": "register allocation",
    "stack-shift": "stack layout",
    "ins-sched": "instruction order",
    "swapped-SIB": "addressing mode",
    "const-diff": "constants",
}


def main():
    progress = json.loads((DATA / "progress.json").read_text(encoding="utf-8"))
    report = json.loads((ROOT / "build/wip_report.json").read_text(encoding="utf-8"))
    base = int(progress["meta"]["image_base"], 16)
    remaining = {r[0]: r[1] for r in progress["functions"] if r[3] == 0}
    drafts = {}
    for entry in report["candidates"]:
        rva = int(entry["va"], 16) - base
        if remaining.get(rva) != entry["target_size"]:
            continue
        drafts[rva] = {
            "pct": entry["match_pct"] if entry["exact"] else min(99.99, entry["match_pct"]),
            "target": entry["target_size"],
            "diff": entry["diff_bytes"],
            "compiled": entry["compiled_size"],
            "variants": entry["variants"],
            "updated": entry["updated"],
            "offsets": entry["offsets"],
            "hints": [name for key, name in HINTS.items() if key in entry["diag"]],
        }
    payload = {"generated_at": report["generated_at"], "drafts": drafts}
    (DATA / "drafts.json").write_text(json.dumps(payload, separators=(",", ":")) + "\n", encoding="utf-8")
    print(f"Exported {len(drafts):,} compiled drafts for {len(remaining):,} remaining functions")


if __name__ == "__main__":
    main()
