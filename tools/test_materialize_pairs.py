"""Regression checks for paired argument materialization."""

import io
from pathlib import Path
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import auto_perm
from auto_perm import materialize_pairs


ANNOTATION = "// @decomp va=0x20 symbol=Example\n"


class MaterializePairsTests(unittest.TestCase):
    def test_rewrites_two_distinct_parameters_at_original_offsets(self):
        target = ANNOTATION + """extern "C" int Example(
    int first, const Widget*second,
    int& alias, const int constant, volatile int changing) {
    // The original names remain available in the body.
    return Read(first, second, alias, constant, changing);
}
"""
        other = "// @decomp va=0x10 symbol=Other\nint Other(int untouched) { return untouched; }\n"
        source = other + target
        variants = dict(materialize_pairs(source, "0x20"))
        self.assertEqual(list(variants), [
            "materialize_pairs_1_carry_2_carry", "materialize_pairs_1_carry_2_simd",
            "materialize_pairs_1_simd_2_carry", "materialize_pairs_1_simd_2_simd",
        ])
        for tag, text in variants.items():
            with self.subTest(tag=tag):
                self.assertEqual(text.count("#include <intrin.h>"), 1)
                self.assertIn(other, text)
                self.assertIn("int firstInput, const Widget*secondInput,", text)
                self.assertIn("int& alias, const int constant, volatile int changing)", text)
                self.assertIn("int first = static_cast<int>(firstBits);", text)
                self.assertIn("const Widget* second = reinterpret_cast<const Widget*>(secondBits);", text)
                self.assertIn("return Read(first, second, alias, constant, changing);", text)
                self.assertEqual("_addcarry_u32" in text, "_1_carry_" in tag)
                self.assertEqual("_mm_cvtsi32_si128" in text, "_1_simd_" in tag)
                self.assertEqual("_addcarry_u64" in text, tag.endswith("_2_carry"))
                self.assertEqual("_mm_cvtsi64_si128" in text, tag.endswith("_2_simd"))

    def test_existing_unconditional_intrin_include_stays_single(self):
        for header in ("#include <intrin.h> // existing\n", '# include "intrin.h"\n'):
            with self.subTest(header=header):
                source = header + ANNOTATION + "int Example(int a, int b) { return a + b; }\n"
                variant = materialize_pairs(source, max_variants=1)[0][1]
                self.assertTrue(variant.startswith(header))
                self.assertEqual(variant.count("intrin.h"), 1)

    def test_capped_sweep_is_deterministic_and_unique(self):
        params = ", ".join(f"int a{i}" for i in range(7))
        src = ANNOTATION + f"void Example({params}) {{}}\n"
        variants = materialize_pairs(src)
        self.assertEqual(len(variants), 24)
        self.assertEqual(len({code for _, code in variants}), 24)
        self.assertEqual(materialize_pairs(src, max_variants=100), variants)
        self.assertEqual(materialize_pairs(src, max_variants=5), variants[:5])

    def test_reuses_annotation_and_signature_guards(self):
        one_arg = ANNOTATION + "void Example(int eligible, int& ref) {}\n"
        self.assertEqual(materialize_pairs(one_arg), [])
        defaulted = ANNOTATION + "void Example(int a, int b = 2) {}\n"
        self.assertEqual(materialize_pairs(defaulted), [])
        multiple = one_arg + "// @decomp va=0x10 symbol=Other\nvoid Other(int a, int b) {}\n"
        with self.assertRaisesRegex(ValueError, "--materialize-pairs requires --va"):
            materialize_pairs(multiple)
        with self.assertRaisesRegex(ValueError, "selected active annotation"):
            materialize_pairs(multiple, "0x999")

    def test_pair_mode_checks_exact_baseline_before_compiling_pairs(self):
        with tempfile.TemporaryDirectory() as folder:
            src = Path(folder) / "example.cpp"
            src.write_text(ANNOTATION + "void Example(int a, int b) {}\n")
            row = dict(errors={0x20: 0}, exact=True, path=src, pct=100.0,
                       size_delta=0, compiled=1, target=1, name="baseline")
            search = SimpleNamespace(focus=0x20)
            with (
                patch.object(sys, "argv", ["auto_perm", str(src), "--materialize-pairs", "--va", "0x20"]),
                patch.object(auto_perm, "ROOT", Path(folder)),
                patch.object(auto_perm, "Search", return_value=search),
                patch.object(auto_perm, "passes_gates", return_value=True),
                patch.object(search, "evaluate", create=True, return_value=row) as evaluate,
                patch("sys.stdout", new_callable=io.StringIO),
            ):
                auto_perm.main()
            evaluate.assert_called_once()
            self.assertEqual(evaluate.call_args.args[0][0], "baseline")


if __name__ == "__main__":
    unittest.main()
