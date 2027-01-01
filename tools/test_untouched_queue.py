"""Tests for read-only draft evidence and candidate selection."""
from contextlib import redirect_stderr, redirect_stdout
import io
import json
import os
from pathlib import Path
import sqlite3
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

from untouched_queue import (FlowInstruction, NO_ATTEMPT, NO_DRAFT, build_queue, flow_stats,
                             main, simple_candidate, unwind_metadata)


BASE = 0x100000000


def va(i):
    return hex(BASE + i * 16)


class UntouchedQueueTests(unittest.TestCase):
    def setUp(self):
        self.root = Path(self.enterContext(tempfile.TemporaryDirectory()))
        entries = []
        rows = []
        for i in range(1, 16):
            size = 3200 - i
            if i == 14:
                size = 1023
            status = {10: "library", 11: "sdk", 12: "matched"}.get(i, "unmatched")
            code = {"library": 3, "sdk": 4, "matched": 1}.get(status, 0)
            entries.append(dict(va=va(i), size=size, name=f"Catalog{i}", subsystem="first", status=status))
            rows.append([i * 16, size, int(i == 9), code, f"Dashboard{i}", ""])
        self.write_json("decomp.json", {"binary_path": "missing.exe", "paths": {
            "functions_db": "catalog.json", "src_dir": "src", "build_dir": "build",
        }})
        self.write_json("catalog.json", {"functions": entries})
        self.write_json("dashboard/data/progress.json", {
            "meta": {"image_base": hex(BASE)}, "functions": rows,
            "subsystems": [{"id": "first", "name": "First"}, {"id": "second", "name": "Second"}],
        })
        self.write_json("dashboard/data/drafts.json", {"drafts": {"96": {"pct": 67}}})
        self.write("src/live.h", f"// @decomp va={va(2)} symbol=Live\n")
        self.write(f"build/phase2/claims/{va(3)[2:]}", "worker")
        self.write("build/phase2/team.jsonl", json.dumps({"va": va(4), "file": "missing.cpp"}) + "\n")
        failed = self.write("build/wip/failed.cpp", f"// @decomp va={va(5)} symbol=Failed\n")
        present = self.write("build/wip/present.cpp", f"// @decomp va={va(7)} symbol=Present\n")
        os.utime(present, (25, 25))
        os.utime(failed, (25, 25))
        self.write_json("build/wip_report.json", {
            "candidates": [
                {"va": va(i), "target_size": 3200 - i, "compiled_size": 500,
                 "updated": stamp, "file": file}
                for i, file, stamp in [(7, "present.cpp", 25), (5, "failed.cpp", 24), (13, "gone.cpp", 25)]
            ]
        })
        self.index = self.write_json("attempts.json", {
            "missing": [{"va": va(8), "file": "removed.cpp"}, {"bogus": True}],
            "failed": [va(15)],
        })
        self.prior = json.dumps({"drafts": {str(16): {"pct": 99.2}, str(64): {"pct": 80}}}).encode()
        db = sqlite3.connect(self.root / "build/phase2/history.sqlite3")
        try:
            with db:
                db.executescript("""
                    CREATE TABLE events (va TEXT, snapshot TEXT);
                    CREATE TABLE snapshots (hash TEXT PRIMARY KEY);
                    INSERT INTO snapshots VALUES ('stored');
                """)
                db.execute("INSERT INTO events VALUES (?, 'stored')", (va(13),))
        finally:
            db.close()

    def write(self, path, text):
        target = self.root / path
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(text, encoding="utf-8")
        return target

    def write_json(self, path, payload):
        return self.write(path, json.dumps(payload))

    def test_combines_evidence_and_exclusions(self):
        with patch("untouched_queue.subprocess.check_output", return_value=self.prior):
            result = build_queue(self.root, attempt_indexes=[self.index])
        queue = {row["va"]: row for row in result["queue"]}
        self.assertEqual(set(queue), {va(i) for i in (4, 5, 6, 8, 9, 13, 15)})
        self.assertEqual(result["counts"], {"excluded_reserved": 2, "excluded_live_source": 1,
                                           "excluded_current_draft": 1, NO_DRAFT: 6, NO_ATTEMPT: 1})
        self.assertEqual(queue[va(9)], {
            "va": va(9), "size": 3191, "subsystem": "second", "section": "Second",
            "name": "Dashboard9", "file": None, "bucket": NO_ATTEMPT, "evidence": [],
        })
        for i, evidence in [(4, "worker journal"), (5, "WIP annotation"), (6, "dashboard draft"),
                            (8, "index:attempts.json"), (13, "index:wip_report.json"),
                            (15, "index:attempts.json")]:
            self.assertIn(evidence, queue[va(i)]["evidence"])
            self.assertEqual(queue[va(i)]["bucket"], NO_DRAFT)
        self.assertIn("prior dashboard draft", queue[va(4)]["evidence"])
        self.assertIn("archived snapshot", queue[va(13)]["evidence"])
        self.assertEqual(queue[va(4)]["file"], "missing.cpp")
        self.assertEqual(len(result["warnings"]), 1)

    def test_limits_by_section_and_can_select_attempt_bucket(self):
        with patch("untouched_queue.subprocess.check_output", return_value=self.prior):
            result = build_queue(self.root, per_subsystem=1, attempt_indexes=[self.index])
            attempted = build_queue(self.root, per_subsystem=1, bucket=NO_DRAFT, attempt_indexes=[self.index])
            non_game = build_queue(self.root, bucket=NO_ATTEMPT, include_non_game=True, attempt_indexes=[self.index])
        self.assertEqual([r["va"] for r in result["queue"]], [va(9), va(4)])
        self.assertEqual([r["va"] for r in attempted["queue"]], [va(4)])
        self.assertEqual([r["va"] for r in non_game["queue"]], [va(9), va(10), va(11)])

    def test_flow_ordering_skips_incomplete_fresh_entries_only(self):
        metrics = {int(va(10), 16): {"score": 20}, int(va(11), 16): {"score": 10}}
        with (
            patch("untouched_queue.subprocess.check_output", return_value=self.prior),
            patch("untouched_queue.image_flow_stats", return_value=metrics) as inspect,
        ):
            default = build_queue(self.root, include_non_game=True, attempt_indexes=[self.index])
            inspect.assert_not_called()
            self.assertEqual([r["va"] for r in default["queue"][:3]], [va(9), va(10), va(11)])
            ranked = build_queue(self.root, per_subsystem=3, include_non_game=True,
                                 attempt_indexes=[self.index], rank_by_flow=True)
        self.assertEqual([r["va"] for r in ranked["queue"]], [va(11), va(10), va(4)])
        self.assertEqual(ranked["counts"]["excluded_incomplete_flow"], 1)
        self.assertEqual({row["va"] for row in inspect.call_args.args[2]}, {va(9), va(10), va(11)})
        self.assertNotIn("flow", ranked["queue"][-1])

    def test_simple_flow_uses_strict_limits_and_never_backfills_attempted_rows(self):
        flow = dict(score=1, branch_density=0.1, simd=0, indirect_jump=False,
                    frame_register=0, segment_access=False, unwind_flags=0)
        metrics = {int(va(9), 16): flow, int(va(10), 16): dict(flow, simd=1),
                   int(va(11), 16): dict(flow, branch_density=0.11)}
        with (
            patch("untouched_queue.subprocess.check_output", return_value=self.prior),
            patch("untouched_queue.image_flow_stats", return_value=metrics) as inspect,
        ):
            options = dict(simple_flow=True, include_non_game=True, attempt_indexes=[self.index])
            result = build_queue(self.root, **options)
            self.assertTrue(inspect.call_args.kwargs["profile"])
            self.assertEqual([x["va"] for x in result["queue"]], [va(9)])
            self.assertEqual(result["counts"]["excluded_complex_flow"], 2)
            relaxed = build_queue(self.root, max_simd=1, **options)
            self.assertEqual([x["va"] for x in relaxed["queue"]], [va(9), va(10)])
        for key in ("frame_register", "unwind_flags", "indirect_jump", "segment_access"):
            self.assertFalse(simple_candidate({"flow": dict(flow, **{key: 1})}, 0, 0.1))

    def test_unwind_directory_size_and_leaf_entries(self):
        from types import SimpleNamespace
        import struct
        entry = SimpleNamespace(Size=12, VirtualAddress=0x2000)
        image = SimpleNamespace(OPTIONAL_HEADER=SimpleNamespace(DATA_DIRECTORY=[None] * 3 + [entry]),
                                get_data=lambda offset, size: struct.pack("<III", 10, 20, 30))
        self.assertEqual(unwind_metadata(image), {10: 30})
        entry.Size = 24
        with self.assertRaises(ValueError):
            unwind_metadata(image)
        entry.Size = 0
        self.assertEqual(unwind_metadata(image), {})

    def test_missing_pinned_history_exits_without_printing_candidates(self):
        with (
            patch("untouched_queue.ROOT", self.root),
            patch("untouched_queue.subprocess.check_output",
                  side_effect=subprocess.CalledProcessError(128, "git show")),
            patch.object(sys, "argv", ["untouched_queue.py", "--json"]),
            redirect_stderr(io.StringIO()) as stderr,
            redirect_stdout(io.StringIO()) as stdout,
            self.assertRaises(SystemExit) as failure,
        ):
            main()
        self.assertEqual(failure.exception.code, 2)
        self.assertIn("Prior draft snapshot unavailable or invalid at 772d690", stderr.getvalue())
        self.assertEqual(stdout.getvalue(), "")

    def test_additional_history_cannot_clear_pinned_reservation(self):
        alternate = json.dumps({"drafts": {"16": {"pct": 80}, "144": {"pct": 99}}}).encode()
        with patch("untouched_queue.subprocess.check_output", side_effect=[self.prior, alternate]):
            result = build_queue(self.root, prior_ref="alternate", attempt_indexes=[self.index])
        queue = {row["va"] for row in result["queue"]}
        self.assertNotIn(va(1), queue)
        self.assertNotIn(va(9), queue)
        self.assertEqual(result["counts"]["excluded_reserved"], 3)

    def test_bad_dashboard_draft_key_preserves_later_evidence(self):
        self.write_json("dashboard/data/drafts.json", {"drafts": {"bad": {}, "96": {"pct": 67}}})
        with patch("untouched_queue.subprocess.check_output", return_value=self.prior):
            result = build_queue(self.root, attempt_indexes=[self.index])
        queue = {row["va"]: row for row in result["queue"]}
        self.assertEqual(queue[va(6)]["bucket"], NO_DRAFT)
        self.assertIn("dashboard draft", queue[va(6)]["evidence"])
        self.assertTrue(any("1 invalid RVA keys" in warning for warning in result["warnings"]))

    def test_rejects_duplicate_dashboard_addresses(self):
        path = self.root / "dashboard/data/progress.json"
        dashboard = json.loads(path.read_text(encoding="utf-8"))
        dashboard["functions"].append([144, 3191, 1, 1])
        self.write_json("dashboard/data/progress.json", dashboard)
        with self.assertRaisesRegex(ValueError, f"Duplicate dashboard VA {va(9)}"):
            build_queue(self.root)

    def test_rejects_duplicate_catalog_addresses_even_if_one_row_was_matched(self):
        path = self.root / "catalog.json"
        catalog = json.loads(path.read_text(encoding="utf-8"))
        catalog["functions"].append(dict(va=va(9), status="matched", size=3191))
        self.write_json("catalog.json", catalog)
        with patch("untouched_queue.subprocess.check_output", return_value=self.prior):
            with self.assertRaisesRegex(ValueError, f"Duplicate catalog VA {va(9)}"):
                build_queue(self.root)

    def test_new_claim_is_removed_before_applying_section_cap(self):
        already_claimed = {int(va(3), 16)}
        late_claim = {int(va(9), 16)}
        with (
            patch("untouched_queue.subprocess.check_output", return_value=self.prior),
            patch("untouched_queue.claimed_addresses", side_effect=[already_claimed, already_claimed | late_claim]),
        ):
            result = build_queue(self.root, per_subsystem=1, attempt_indexes=[self.index])
        self.assertEqual([row["va"] for row in result["queue"]], [va(4)])
        self.assertEqual(result["counts"]["excluded_reserved"], 3)
        self.assertEqual(result["counts"][NO_ATTEMPT], 0)


class FlowStatsTests(unittest.TestCase):
    def test_counts_branches_and_repeated_direct_targets(self):
        stats = flow_stats([
            FlowInstruction(0x100, 2, branch=True),
            FlowInstruction(0x102, 5, call=True, direct_target=0x200),
            FlowInstruction(0x107, 2, call=True),
            FlowInstruction(0x109, 5, call=True, direct_target=0x200),
        ], 0x100, 14)
        self.assertEqual(stats, {"instructions": 4, "branches": 1, "branch_density": .25,
                                 "calls": 3, "repeated_calls": 1, "score": 3.75})

    def test_rejects_missing_gapped_overlapping_or_invalid_decodes(self):
        for instructions in (
            [],
            [FlowInstruction(0x100, 2)],
            [FlowInstruction(0x100, 1), FlowInstruction(0x102, 2)],
            [FlowInstruction(0x100, 3), FlowInstruction(0x102, 2)],
            [FlowInstruction(0x100, 0)],
            [FlowInstruction(0x100, 5)],
        ):
            with self.subTest(instructions=instructions):
                self.assertIsNone(flow_stats(instructions, 0x100, 4))


if __name__ == "__main__":
    unittest.main()
