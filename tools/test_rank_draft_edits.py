"""Regression tests for the incremental draft-ranking cache."""
import os
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import rank_draft_edits as rank


class RankDraftCacheTests(unittest.TestCase):
    def setUp(self):
        folder = self.enterContext(tempfile.TemporaryDirectory())
        work = Path(folder)
        self.cache = work / "cache"
        self.dll = work / "draft.dll"
        self.link_map = work / "draft.map"
        self.dll.write_bytes(b"body")
        self.link_map.write_bytes(b"map1")
        self.directives = [{"symbol": "Draft", "va": "0x140001000"}]
        self.parse = self.enterContext(patch.object(rank.vm, "parse_ltcg_dll", side_effect=self.parse_ltcg))

    def parse_ltcg(self, dll, link_map, directives):
        code = dll.read_bytes() + link_map.read_bytes()
        return {directives[0]["symbol"]: {"bytes": code, "reloc_mask": bytes(len(code))}}

    def bodies(self, parser_version="v1"):
        return rank.cached_ltcg_bodies(self.cache, parser_version, self.dll, self.link_map,
                                      self.directives)

    def test_hits_and_invalidates_on_each_input(self):
        first = self.bodies()
        self.assertEqual(self.bodies(), first)
        self.parse.assert_called_once()

        for path, replacement, expected in [(self.dll, b"next", b"nextmap1"),
                                            (self.link_map, b"map2", b"nextmap2")]:
            with self.subTest(artifact=path.name):
                stamp = path.stat()
                path.write_bytes(replacement)
                os.utime(path, ns=(stamp.st_atime_ns, stamp.st_mtime_ns))
                self.assertEqual(self.bodies()["Draft"]["bytes"], expected)
        self.assertEqual(self.parse.call_count, 3)

        self.directives[0]["symbol"] = "Other"
        self.assertEqual(set(self.bodies()), {"Other"})
        self.bodies(parser_version="v2")
        self.assertEqual(self.parse.call_count, 5)

    def test_extracting_from_changing_artifacts_leaves_no_cache_entry(self):
        def mutate(dll, link_map, directives):
            bodies = self.parse_ltcg(dll, link_map, directives)
            dll.write_bytes(b"next")
            return bodies

        self.parse.side_effect = mutate
        with self.assertRaisesRegex(ValueError, "inputs changed"):
            self.bodies()
        self.assertEqual(list(self.cache.glob("*.json")), [])
        self.parse.side_effect = self.parse_ltcg
        self.assertEqual(self.bodies()["Draft"]["bytes"], b"nextmap1")

    def test_invalid_cache_reparses(self):
        first = self.bodies()
        cache_path, = self.cache.glob("*.json")
        cache_path.write_text("{", encoding="utf-8")
        self.assertEqual(self.bodies(), first)
        self.assertEqual(self.parse.call_count, 2)


if __name__ == "__main__":
    unittest.main()
