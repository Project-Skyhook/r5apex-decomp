"""Tests for opt-in array index variants."""
import unittest

from auto_perm import index_uses


FIRST = "// @decomp va=0x100001000 symbol=Lookup status=wip\n"
SECOND = "// @decomp va=0x100002000 symbol=Read status=wip\n"
INCLUDE = '#include "tier0/index_bits.h"\n'
LOOKUP = FIRST + """int Lookup(const int* table, const byte* map, int key) {
    s32 mid = key / 2;
    s32 slot = map[mid];
    return table[slot];
}
"""


class IndexUseTests(unittest.TestCase):
    def test_combined_and_individual(self):
        variants = index_uses(LOOKUP)
        self.assertEqual(len({key for key, _ in variants}), 6)
        both = variants[0][1]
        self.assertIn("map[IndexOps::ThroughSimd(mid)]", both)
        self.assertIn("table[IndexOps::ThroughSimd(slot)]", both)
        self.assertEqual(both.replace("ThroughSimd", "ThroughCarry"), variants[1][1])
        self.assertIn("table[slot]", variants[2][1])
        self.assertIn("map[mid]", variants[4][1])

    def test_select_definition_and_preserve_include(self):
        source = INCLUDE + LOOKUP + SECOND + "int Read(int* data, u16 i) { return data[i]; }\n"
        with self.assertRaisesRegex(ValueError, "--va"):
            index_uses(source)
        variants = index_uses(source, "0x100002000")
        self.assertEqual(len(variants), 2)
        self.assertEqual(variants[0][1], source.replace("data[i]", "data[IndexOps::ThroughSimd(i)]"))

    def test_skip_unknown_or_complex_subscripts(self):
        source = FIRST + """int Lookup(int* data, int key, size_t large, Flag f) {
    int local[key];
    // return data[key];
    Log("return data[key];");
    return data[large] + data[f] + data[key++] + data[4] + data[unknown];
}
"""
        self.assertFalse(index_uses(source))
        self.assertFalse(index_uses("#define mid Index\n" + LOOKUP.replace("table[slot]", "0")))

    def test_cap_and_pairing(self):
        source = LOOKUP.replace("table[slot]", "table[slot] + map[key]")
        variants = index_uses(source)
        self.assertEqual(len(variants), 14)
        self.assertEqual(len({text for _, text in variants}), 14)
        self.assertEqual(len(index_uses(source, max_variants=2)), 2)
        self.assertFalse(index_uses(source, max_variants=0))
