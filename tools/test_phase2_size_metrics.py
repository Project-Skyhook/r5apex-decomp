"""Tests for checkpoint size attribution and CLI output."""
from contextlib import redirect_stdout
import io
import json
import sys
import unittest
from unittest.mock import patch

import phase2_size_metrics as metrics


BASE = 0x100000000


def snapshot(rows, sdk=None):
    game = [row for row in rows if row[3] < 3]
    matched = [row for row in game if row[3] in (1, 2)]
    return {
        "meta": {"image_base": hex(BASE)},
        "functions": rows,
        "verified_sdk": sdk or {},
        "summary": {
            "game_funcs": len(game), "game_bytes": sum(row[1] for row in game),
            "matched_funcs": len(matched), "matched_bytes": sum(row[1] for row in matched),
        },
    }


class SizeMetricsTests(unittest.TestCase):
    def test_buckets_include_exact_boundaries(self):
        self.assertEqual(metrics.size_buckets([1, 255, 256, 1023, 1024]), {
            "1 KiB+": {"count": 1, "bytes": 1024},
            "256–1023": {"count": 2, "bytes": 1279},
            "Under 256": {"count": 2, "bytes": 256},
        })

    def test_separates_game_reclassification_growth_and_sdk(self):
        start = 0x100
        suffix = start + 40
        end = suffix + 350
        before = snapshot([
            [start, 40, 0, 0, "", ""],
            [suffix, 350, 0, 2, "", "src/existing.cpp"],
            [0x300, 1024, 0, 0], [0x800, 1111, 0, 3],
            [0xe00, 256, 0, 0], [0xf00, 96, 0, 4],
        ])
        after = snapshot([
            [start, 390, 0, 2, "", "src/existing.cpp"],
            [0x300, 1024, 0, 2], [0x800, 1111, 0, 2],
            [0xe00, 256, 0, 2], [0xf00, 96, 0, 4],
        ], {hex(BASE + 0xf00): 96})
        sites = [f"x y {BASE + start:#x} {BASE + suffix:#x} {BASE + end:#x} command"]
        result = metrics.dashboard_delta(before, after, sites, {BASE + 0xe00})
        self.assertEqual(result["game_additions"], {hex(BASE + 0x300): 1024})
        self.assertEqual(result["game_reclassified_matches"], {hex(BASE + 0x800): 1111})
        self.assertEqual(result["game_recovered_matches"], {hex(BASE + 0xe00): 256})
        self.assertEqual(result["prefix_growth"], {hex(BASE + start): 40})
        self.assertEqual(result["sdk_changes"], {hex(BASE + 0xf00): {"before": None, "after": 96}})
        self.assertEqual(result["dashboard_delta"]["matched_bytes"], 2431)
        self.assertEqual(result["dashboard_delta"]["game_bytes"], 1111)
        self.assertEqual(result["other_matched_bytes"], 0)
        self.assertEqual(result["classifications"], [{
            "va": hex(BASE + 0x800), "before": "library", "after": "cleaned",
            "before_bytes": 1111, "after_bytes": 1111,
        }])

    def test_cli_forwards_commit_limit_and_working_tree(self):
        args = ["phase2_size_metrics", "--head", "branch", "--limit", "17", "--working-tree", "--json"]
        report = {"checkpoints": [], "working_tree": {}}
        with (
            patch.object(sys, "argv", args),
            patch.object(metrics, "build_report", return_value=report) as build,
            redirect_stdout(io.StringIO()) as output,
        ):
            metrics.main()
        build.assert_called_once_with("branch", 17, True)
        self.assertEqual(json.loads(output.getvalue()), report)


if __name__ == "__main__":
    unittest.main()
