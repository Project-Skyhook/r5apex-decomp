"""Regression tests for draft ranking and its incremental cache."""
from contextlib import redirect_stderr
import io
import os
from pathlib import Path
import sys
import tempfile
from types import SimpleNamespace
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


class RankVariantsTests(unittest.TestCase):
    def test_keeps_cheapest_distinct_variants_with_source_order_ties(self):
        with tempfile.TemporaryDirectory() as folder:
            build = Path(folder)
            work = build / "wip"
            work.mkdir()
            first, second = "0x100001000", "0x100002000"
            entries = [
                ("early", first, b"abxd", b"\0" * 4),
                ("duplicate", first, b"abxd", b"\0" * 4),
                ("later", first, b"abcy", b"\0" * 4),
                ("unmasked", first, b"abxy", b"\0" * 4),
                ("masked", first, b"abxy", b"\0\0\1\1"),
                ("other", second, b"abcdefgx", b"\0" * 8),
                ("exact", first, b"abcd", b"\0" * 4),
            ]
            paths, directives, bodies = [], {}, {}
            for name, va, code, mask in entries:
                cpp = work / f"{name}.cpp"
                cpp.touch()
                obj = cpp.with_suffix(".obj")
                obj.touch()
                paths.append(cpp)
                directives[cpp] = ([], [], False, [{"va": va, "symbol": name}])
                bodies[obj] = {name: {"bytes": code, "reloc_mask": mask}}
            report = {"candidates": [
                {"va": va, "target_size": size, "match_pct": 50, "subsystem": "test", "file": f"{file}.cpp"}
                for va, size, file in [(first, 4, "early"), (second, 8, "other")]
            ]}
            image = SimpleNamespace(OPTIONAL_HEADER=SimpleNamespace(ImageBase=0x100000000),
                                    get_data=lambda _, size: b"abcdefgh"[:size])
            args = SimpleNamespace(all_variants=True, min_size=1, max_size=10,
                                   max_pct=100, max_edits=4, subsystem=None)
            with (
                patch.object(Path, "rglob", return_value=paths),
                patch.object(rank.vm, "parse_directives", side_effect=directives.__getitem__),
                patch.object(rank.vm, "parse_coff_obj", side_effect=bodies.__getitem__),
                patch.object(rank, "draft_object", side_effect=lambda _, cpp, *args: cpp.with_suffix(".obj")),
            ):
                default = rank.scan(build, report, image, set(), args)
                self.assertEqual([row["symbol"] for row in default], ["masked", "other"])
                args.per_address = 3
                top_three = rank.scan(build, report, image, set(), args)
                self.assertEqual([row["symbol"] for row in top_three],
                                 ["masked", "exact", "other", "early"])
                args.per_address = 8
                all_rows = rank.scan(build, report, image, set(), args)
                self.assertEqual([row["symbol"] for row in all_rows],
                                 ["masked", "exact", "other", "early", "later", "unmasked"])

    def test_invalid_per_address_options_are_rejected(self):
        for flags, diagnostic in [
            (["--per-address", "0", "--all-variants"], "must be positive"),
            (["--per-address", "2"], "requires --all-variants"),
        ]:
            with self.subTest(flags=flags), patch.object(sys, "argv", ["rank_draft_edits", *flags]):
                with redirect_stderr(io.StringIO()) as stderr, self.assertRaises(SystemExit) as error:
                    rank.main()
                self.assertEqual(error.exception.code, 2)
                self.assertIn(diagnostic, stderr.getvalue())


if __name__ == "__main__":
    unittest.main()
