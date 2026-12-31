"""Screening tests use synthetic code and mocked compiler output."""
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import auto_perm as ap
import body_batch as batch


PREFIX = '#include "tier0/platform.h"\n'
TAG = '// @decomp va=0x140001000 symbol=F status=wip\n'
SOURCE = PREFIX + TAG + 'extern "C" int F(int x) { return x + 3; }\n'


class BodyBatchTests(unittest.TestCase):
    def setUp(self):
        self.directives = ap.vm.parse_source_directives(SOURCE)[3]
        self.root = Path(self.enterContext(tempfile.TemporaryDirectory()))
        self.search = SimpleNamespace(directives=self.directives, env=None, flags=["/O2"],
                                      includes=[], cl="cl", base=0x140000000, raw=b"",
                                      sections=[], targets={0x140001000: b"\xc3"})
        self.tasks = [(str(i), SOURCE.replace("+ 3", f"+ {i}"), self.root) for i in range(12)]

    def split(self, code):
        return batch.split_variant(code, self.directives[0], ap._select_argument_definition)

    def test_only_one_final_nonrecursive_entry(self):
        (prefix, _, _, _), part = self.split(SOURCE)
        self.assertEqual(prefix, PREFIX)
        self.assertNotIn("@decomp", prefix + part)
        self.assertIn("AutoPermBatch_{slot}(int x)", part)
        for code in ("// @decomp-ltcg\n" + SOURCE, SOURCE + SOURCE, SOURCE + "int next;",
                     SOURCE.replace("x + 3", "F(x)"), SOURCE.replace("3;", "__LINE__;"),
                     SOURCE.replace('extern "C"', 'static'), SOURCE.replace("x + 3", "__COUNTER__")):
            self.assertIsNone(self.split(code))

    def test_same_flags_and_prefix_required(self):
        key, _ = self.split(SOURCE)
        self.assertNotEqual(key, self.split("// @decomp-flags /Os\n" + SOURCE)[0])
        self.assertNotEqual(key, self.split("#define SIZE 3\n" + SOURCE)[0])

    def test_keep_unchanged_companions_once_and_reject_calls_to_replaced_name(self):
        other = '// other va=0x140002000\nextern "C" int Next() { return 1; }\n'
        source = SOURCE + other
        key, _ = self.split(source)
        self.assertNotEqual(key, self.split(source.replace("return 1;", "return 2;"))[0])
        self.assertIsNone(self.split(source.replace("return 1;", "return F(1);")))
        self.assertIsNotNone(self.split("namespace Example {\n" + SOURCE + "}\n"))
        self.tasks = [(name, text + other, folder) for name, text, folder in self.tasks]

        def check_file(cl, vcvars, path, *args, **kwargs):
            body = path.read_text()
            self.assertEqual(body.count("int Next()"), 1)
            self.assertTrue(body.endswith(other))
            return False, ""

        with patch.object(batch.vm, "compile_unit", side_effect=check_file) as compile_unit:
            self.assertEqual(self.run_screen(), list(range(12)))
            compile_unit.assert_called_once()

    def run_screen(self):
        return batch.shortlist(self.search, self.tasks, ap._select_argument_definition,
                               jobs=2, batch_size=16, keep=2)

    def test_failed_compilation_reverts_to_individual_trials(self):
        with patch.object(batch.vm, "compile_unit", return_value=(False, "error")) as compile_unit:
            self.assertEqual(self.run_screen(), list(range(12)))
        compile_unit.assert_called_once()

    def test_minimum_batch_has_three_bodies(self):
        with self.assertRaises(ValueError):
            batch.shortlist(self.search, self.tasks, ap._select_argument_definition,
                            jobs=1, batch_size=2, keep=2)

    def test_retain_baseline_hits_missing_and_best_nonexact(self):
        symbols = {f"AutoPermBatch_{i}": dict(bytes=bytes([i]), reloc_mask=b"\0", relocs=[])
                   for i in range(1, 11)}

        def compare(target, code, *args):
            return {"mismatch_count": 0 if code[0] in (4, 9) else code[0]}

        with patch.object(batch.vm, "compile_unit", return_value=(True, "")), \
             patch.object(batch.vm, "parse_coff_obj", return_value=symbols), \
             patch.object(batch.vm, "compare_bytes", side_effect=compare):
            self.assertEqual(self.run_screen(), [0, 1, 2, 4, 9, 11])

    def test_mixed_or_small_units_are_unfiltered(self):
        self.search.directives *= 2
        self.assertEqual(self.run_screen(), list(range(12)))
        self.tasks = self.tasks[:2]
        self.assertEqual(self.run_screen(), [0, 1])
