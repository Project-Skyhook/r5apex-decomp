"""Tests for conservative late argument materialization on toy C++ input."""
import unittest

from auto_perm import materialize_late_args


FIRST = "// @decomp va=0x100001000 symbol=Toy status=matched\n"
SECOND = "// @decomp va=0x100002000 symbol=Other status=matched\n"


class LateArgTests(unittest.TestCase):
    def test_branch_local_and_later_transfers_leave_signature_intact(self):
        src = "#include <intrin.h>\n" + FIRST + """int Toy(const Node* ptr, unsigned count) {
    Prepare();
    if (Ready()) {
        Observe(ptr);
    }
    return Read(ptr, count);
}
"""
        variants = dict(materialize_late_args(src))
        self.assertEqual(len(variants), 6)
        branch = variants["materialize_late_args_carry_ptr_6"]
        self.assertIn("int Toy(const Node* ptr, unsigned count) {", branch)
        self.assertNotIn("ptrLateRef", branch)
        self.assertIn("        _addcarry_u64(0, reinterpret_cast<unsigned __int64>(ptr), "
                      "0, &ptrLateBits);", branch)
        self.assertIn("        ptr = reinterpret_cast<const Node*>(ptrLateBits);\n"
                      "        Observe(ptr);", branch)
        late = variants["materialize_late_args_simd_count_8"]
        self.assertIn("    count = static_cast<unsigned>(_mm_cvtsi128_si32("
                      "_mm_cvtsi32_si128(static_cast<unsigned>(count))));\n"
                      "    return Read(ptr, count);", late)
        self.assertTrue(all(source.count("#include <intrin.h>") == 1 for source in variants.values()))

    def test_loop_and_aggregate(self):
        src = FIRST + """void Toy(int* ptr) {
    Vec origin = Vec{1, 2, 3};
    for (int i = 0; i < 4; ++i)
    {
        *ptr = i;
        ++ptr;
    }
}
"""
        variants = dict(materialize_late_args(src))
        self.assertEqual(len(variants), 4)
        self.assertTrue(all("Vec{1, 2, 3}" in source for source in variants.values()))
        self.assertIn("        ptr = reinterpret_cast<int*>(ptrLateBits);\n        ++ptr;",
                      variants["materialize_late_args_carry_ptr_7"])

    def test_nested_redeclaration_binds_outer_parameter(self):
        src = FIRST + """int Toy(int arg) {
    if (Ready()) {
        int arg = 1;
        Consume(arg);
    }
    return arg;
}
"""
        generated = dict(materialize_late_args(src))["materialize_late_args_carry_arg_5"]
        self.assertIn("auto& argLateRef = arg;", generated)
        self.assertIn("argLateRef = static_cast<int>(argLateBits);", generated)

    def test_ignores_immutable_reference_and_volatile_args(self):
        src = FIRST + """int Toy(const int fixed, Node* const locked, unsigned& ref,
        volatile unsigned sensor, const volatile Node* value, unsigned active) {
    Prepare();
    return Use(fixed, locked, ref, sensor, value, active);
}
"""
        variants = materialize_late_args(src)
        self.assertEqual(len(variants), 2)
        self.assertTrue(all("_active_" in name for name, _ in variants))

    def test_rejects_unsupported_flow_and_macros(self):
        for prefix, statement in [
            ("", "goto finish;\nfinish:"),
            ("", "while (Ready()) { Use(arg); }"),
            ("", "switch (arg) { case 1: Use(arg); }"),
            ("", "auto lambda = [&] { return arg; };"),
            ("", "CALL(arg);"),
            ("#define invoke(x) Use(x)\n", "invoke(arg);"),
            ("", "#if FLAG\n    Use(arg);\n#endif"),
        ]:
            with self.subTest(statement=statement):
                src = prefix + FIRST + f"int Toy(int arg) {{\n    {statement}\n    return arg;\n}}\n"
                self.assertEqual(materialize_late_args(src), [])

    def test_does_not_split_unbraced_control_or_multiline_expressions(self):
        src = FIRST + """int Toy(int arg) {
    if (Ready())
        Consume(arg);
    else
        Consume(arg + 1);
    Begin(
        Consume(arg));
    // Mention arg here without generating a site.
    Print("arg");
    return arg;
}
"""
        variants = materialize_late_args(src)
        self.assertEqual(len(variants), 2)
        self.assertTrue(all(name.endswith("_arg_11") for name, _ in variants))

    def test_caps_variants_and_isolates_the_selected_body(self):
        first = FIRST + "int Toy(int arg) {\n    Prepare();\n    return arg;\n}\n"
        second = SECOND + "int Other(int arg) {\n" + "    Observe(arg);\n" * 16 + "    return arg;\n}\n"
        src = first + second
        with self.assertRaisesRegex(ValueError, "requires --va"):
            materialize_late_args(src)
        capped = materialize_late_args(src, "0x100002000", max_variants=100)
        self.assertEqual(len(capped), 24)
        self.assertEqual(len({name for name, _ in capped}), 24)
        self.assertTrue(all(first in source for _, source in capped))
        self.assertEqual(materialize_late_args(src, "0x100002000", max_variants=3), capped[:3])
        self.assertEqual(materialize_late_args(src, "0x100002000", max_variants=0), [])


if __name__ == "__main__":
    unittest.main()
