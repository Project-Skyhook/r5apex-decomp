"""Tests for the opt-in scalar-use generator on standalone C++ snippets."""
import unittest

from auto_perm import scalar_uses


FIRST = "// @decomp va=0x100001000 symbol=Toy status=wip\n"
SECOND = "// @decomp va=0x100002000 symbol=Other status=wip\n"


class ScalarUseTests(unittest.TestCase):
    def test_independent_typed_transfers(self):
        source = FIRST + """int Toy(int signedValue, unsigned int unsignedValue) {
    int saved = signedValue + 1;
    if (unsignedValue > 0x80000000u)
        saved++;
    return saved;
}
"""
        variants = scalar_uses(source)
        self.assertEqual(len(variants), 4)
        self.assertEqual(len({tag for tag, _ in variants}), 4)
        self.assertIn("int saved = _mm_cvtsi128_si32(_mm_cvtsi32_si128(signedValue)) + 1;", variants[0][1])
        self.assertIn("static_cast<unsigned>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(unsignedValue)))", variants[1][1])
        self.assertIn("AutoPermScalarUse::CarryUnsigned(unsignedValue)", variants[2][1])
        self.assertIn("return _mm_cvtsi128_si32(_mm_cvtsi32_si128(saved));", variants[3][1])
        for _, candidate in variants:
            self.assertEqual(candidate.count("#include <intrin.h>"), 1)
            self.assertEqual(candidate.count("_mm_cvtsi128_") + candidate.count("AutoPermScalarUse::CarryUnsigned("), 1)

    def test_skips_uncertain_types_and_non_read_sites(self):
        source = FIRST + """int Toy(int value, int* data, int& ref, Custom custom) {
    Sink(value);
    int copy = data[value];
    int address = Load(&value);
    int size = sizeof(value);
    int cast = static_cast<int>(value);
    int overloaded = value + custom;
    int indirect = ref;
    constexpr int constant = sizeof(value);
    const int other = value;
    if (++value) { }
    if (value = 1) { }
    if (data[value]) { }
    // return value;
    Sink("return value;");
    return data[value];
}
"""
        self.assertEqual(scalar_uses(source), [])
        self.assertEqual(scalar_uses(FIRST + "int& Toy(int value) { return value; }"), [])
        self.assertEqual(scalar_uses(FIRST + "int Toy(volatile int value) { return value; }"), [])

    def test_nested_scope_macros_and_individual_operands(self):
        source = '#define ValueMacro 5\n#include <intrin.h>\n' + FIRST + """unsigned Toy(unsigned value) {
    {
        int value = 0;
        return value;
    }
    unsigned local = ValueMacro;
    return value + local;
}
"""
        variants = scalar_uses(source)
        self.assertEqual(len(variants), 4)
        for tag, candidate in variants:
            self.assertNotIn("ValueMacro", tag)
            self.assertIn("        return value;", candidate)
            self.assertIn("unsigned local = ValueMacro;", candidate)
            self.assertEqual(candidate.count("#include <intrin.h>"), 1)

    def test_targets_and_cap(self):
        first = FIRST + "unsigned Toy(unsigned first) { return first; }\n"
        second = SECOND + "unsigned Other(unsigned second) { return second; }\n"
        with self.assertRaises(ValueError):
            scalar_uses(first + second)
        variants = scalar_uses(first + second, "0x100002000", max_variants=1)
        self.assertEqual(len(variants), 1)
        self.assertIn(first, variants[0][1])
        self.assertIn("_second_", variants[0][0])
        self.assertEqual(scalar_uses(first, max_variants=0), [])
        large = FIRST + "int Toy(int value) {\n" + "    if (value) { }\n" * 40 + "}\n"
        self.assertEqual(len(scalar_uses(large, max_variants=100)), 24)


if __name__ == "__main__":
    unittest.main()
