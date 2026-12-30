"""Regression tests for opt-in LTCG extraction caching."""
from contextlib import redirect_stdout
import io
from pathlib import Path
import os
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import wip_dashboard as dashboard
from wip_ltcg_cache import LtcgExtractionCache, main


class ExtractionCacheTests(unittest.TestCase):
    def setUp(self):
        self.work = Path(self.enterContext(tempfile.TemporaryDirectory()))
        self.dll = self.work / "unit.ltcg.dll"
        self.link_map = self.work / "unit.ltcg.map"
        self.dll.write_bytes(b"code")
        self.link_map.write_bytes(b"map1")
        self.directives = [{"va": "0x100001000", "symbol": "Toy"}]
        self.parse = self.enterContext(patch.object(
            dashboard.vm, "parse_ltcg_dll", side_effect=self.parse_unit))
        self.cache = LtcgExtractionCache(self.work / "cache", dashboard.fingerprint, self.parse)

    @staticmethod
    def parse_unit(dll, link_map, directives):
        code = dll.read_bytes() + link_map.read_bytes()
        return {d["symbol"]: {"bytes": code, "reloc_mask": bytearray(len(code)),
                              "relocs": [{"offset": 0, "const_bytes": b"\x01\x02"}]}
                for d in directives}

    def extract(self):
        digest = dashboard.fingerprint([self.dll, self.link_map])
        return self.cache.extract(self.dll, self.link_map, self.directives, digest)

    def test_reuses_product_and_invalidates_contents_directives_and_parser(self):
        baseline = self.extract()
        self.assertEqual(self.extract(), baseline)
        self.parse.assert_called_once()
        for path, replacement, expected in [(self.dll, b"new!", b"new!map1"),
                                            (self.link_map, b"map2", b"new!map2")]:
            with self.subTest(path=path.name):
                stat = path.stat()
                path.write_bytes(replacement)
                os.utime(path, ns=(stat.st_atime_ns, stat.st_mtime_ns))
                self.assertEqual(self.extract()["Toy"]["bytes"], expected)
        self.assertEqual(self.parse.call_count, 3)
        self.directives[0]["symbol"] = "Other"
        self.assertEqual(set(self.extract()), {"Other"})
        self.cache.parser_version += ("changed",)
        self.extract()
        self.assertEqual(self.parse.call_count, 5)

    def test_corrupt_cache_and_changed_products_fall_back(self):
        baseline = self.extract()
        entry, = self.cache.directory.glob("*.json")
        entry.write_bytes(entry.read_bytes()[:-4] + b"{}")
        self.assertEqual(self.extract(), baseline)
        self.assertEqual(self.parse.call_count, 2)
        entry.unlink()

        def refresh(dll, link_map, directives):
            result = self.parse_unit(dll, link_map, directives)
            dll.write_bytes(b"next")
            return result

        self.parse.side_effect = refresh
        self.assertEqual(self.extract(), baseline)
        self.assertFalse(entry.exists())

    def test_unwritable_cache_returns_extraction(self):
        self.cache.directory.write_bytes(b"ordinary file")
        self.assertEqual(self.extract(), self.parse_unit(self.dll, self.link_map, self.directives))


class DashboardCacheTests(unittest.TestCase):
    def test_opt_in_replays_identical_report(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            build = root / "build"
            draft = build / "wip" / "toy.cpp"
            draft.parent.mkdir(parents=True)
            draft.write_text("// @decomp-ltcg\n// @decomp va=0x100001000 symbol=Toy status=wip\n")
            (root / "toy.exe").write_bytes(b"\x01\x02\x03\x04")
            config = {
                "binary_path": "toy.exe",
                "paths": {"src_dir": "src", "build_dir": "build", "functions_db": "missing.json"},
                "expected_compiler": {"default_flags": []},
            }
            image = SimpleNamespace(
                OPTIONAL_HEADER=SimpleNamespace(ImageBase=0x100000000),
                sections=[SimpleNamespace(Name=b".text", VirtualAddress=0x1000,
                                          PointerToRawData=0, SizeOfRawData=4)],
            )

            def write_products(_, cpp, obj, *args, **kwargs):
                obj.parent.mkdir(parents=True, exist_ok=True)
                dll, link_map = obj.with_suffix(".ltcg.dll"), obj.with_suffix(".ltcg.map")
                dll.write_bytes(b"compiled")
                link_map.write_bytes(b"symbols")
                return True, "", dll, link_map

            relocs = [{"offset": 1, "expected_disp": 0, "const_bytes": b"\x00", "target": "Toy"}]
            symbols = {"Toy": {"bytes": b"\x01\x02\x77\x04",
                               "reloc_mask": bytearray(b"\0\0\0\0"), "relocs": relocs,
                               "section": ".text", "frag_count": 1}}
            parsed = []

            def parse_unit(dll_path, map_path, directives=()):
                parsed.append((dll_path, map_path))
                return symbols

            output = root / "report.json"
            args = ["wip_dashboard.py", "--incremental", "--json", str(output)]
            with (
                patch.object(dashboard, "ROOT", root),
                patch.object(dashboard.vm, "load_config", return_value=config),
                patch.object(dashboard.vm, "find_msvc_cl", return_value=(root / "cl.exe", None, "toy")),
                patch.object(dashboard.vm, "capture_vcvars_env", return_value={}),
                patch.object(dashboard.pefile, "PE", return_value=image),
                patch.object(dashboard, "cache_keys", return_value=lambda *args: "source-key"),
                patch.object(dashboard.vm, "compile_ltcg_unit", side_effect=write_products) as compile_unit,
                patch.object(dashboard.vm, "parse_ltcg_dll", parse_unit),
                patch.object(dashboard.time, "strftime", return_value="fixture time"),
                redirect_stdout(io.StringIO()),
            ):
                with patch.object(sys, "argv", args):
                    dashboard.main()
                baseline = output.read_bytes()
                self.assertFalse((build / "obj" / "_wip_extract").exists())
                dll, link_map = parsed[0]
                stamp = dll.with_suffix("").with_suffix(".sha256")
                products = (dll, link_map, stamp)
                originals = [(path.read_bytes(), path.stat().st_mtime_ns) for path in products]
                with patch.object(sys, "argv", ["wip_ltcg_cache.py", *args[1:]]):
                    main()
                    self.assertEqual(output.read_bytes(), baseline)
                    self.assertIs(dashboard.vm.parse_ltcg_dll, parse_unit)
                    main()
                    self.assertEqual(output.read_bytes(), baseline)
                    self.assertIs(dashboard.vm.parse_ltcg_dll, parse_unit)
                compile_unit.assert_called_once()
                self.assertEqual(len(parsed), 2)
                self.assertEqual([(path.read_bytes(), path.stat().st_mtime_ns) for path in products], originals)

    def test_unrecognized_parser_api_bypasses_even_if_dashboard_fails(self):
        def different_api(source):
            return {}

        with (
            patch.object(sys, "argv", ["wip_ltcg_cache.py", "--incremental"]),
            patch.object(dashboard.vm, "parse_ltcg_dll", different_api),
            patch.object(dashboard, "main", side_effect=ValueError("dashboard failure")) as run,
        ):
            with self.assertRaisesRegex(ValueError, "dashboard failure"):
                main()
            run.assert_called_once()
            self.assertIs(dashboard.vm.parse_ltcg_dll, different_api)

    def test_original_parser_restored_on_dashboard_failure(self):
        parser = dashboard.vm.parse_ltcg_dll

        def run():
            self.assertIsNot(dashboard.vm.parse_ltcg_dll, parser)
            raise RuntimeError("interrupted dashboard")

        with (
            patch.object(sys, "argv", ["wip_ltcg_cache.py", "--incremental"]),
            patch.object(dashboard, "main", side_effect=run),
        ):
            with self.assertRaisesRegex(RuntimeError, "interrupted dashboard"):
                main()
            self.assertIs(dashboard.vm.parse_ltcg_dll, parser)


if __name__ == "__main__":
    unittest.main()
