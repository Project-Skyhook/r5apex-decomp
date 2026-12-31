"""Test extraction of inline helper variants without changing the entry point."""
import unittest

from auto_perm import inline_body


FIRST = "// @decomp va=0x100001000 symbol=Read status=wip\n"
SECOND = "// @decomp va=0x100002000 symbol=Other status=wip\n"


class InlineBodyTests(unittest.TestCase):
    def test_void_wrapper_preserves_argument_mapping(self):
        sig = 'extern "C" DECOMP_NOINLINE void Read(State* self, byte* data,\n    int bits)'
        body = '{\n    if (bits) { self->ReadBytes(data, bits); }\n}'
        source = FIRST + sig + "\n" + body + "\n"
        forward, reverse = inline_body(source)
        self.assertIn("ReadImpl(State* self, byte* data, int bits)", forward[1])
        self.assertIn("ReadImpl(int bits, byte* data, State* self)", reverse[1])
        self.assertIn("ReadImpl(bits, data, self);", reverse[1])
        for _, variant in (forward, reverse):
            self.assertEqual(variant.count(FIRST + sig), 1)
            self.assertEqual(variant.count(body), 1)
            self.assertNotIn("return ReadImpl", variant)

    def test_single_argument_and_masked_braces(self):
        source = FIRST + 'int Read(const NS::VM*vm) noexcept { Status("}"); return vm->top; }\n'
        [(tag, result)] = inline_body(source)
        self.assertEqual(tag, "inline_body")
        self.assertIn("int ReadImpl(const NS::VM*vm) noexcept", result)
        self.assertIn('Status("}"); return vm->top;', result)
        self.assertIn("return ReadImpl(vm);", result)

    def test_only_selected_annotation_changes(self):
        first = FIRST + "void Read(int i) { Consume(i); }\n"
        both = first + SECOND + "bool Other(float amount) { return amount > 0; }\n"
        with self.assertRaises(ValueError):
            inline_body(both)
        [(tag, result)] = inline_body(both, "0x100002000")
        self.assertTrue(result.startswith(first))
        self.assertIn("return OtherImpl(amount);", result)
        self.assertEqual(result.count(SECOND), 1)

    def test_declines_uncertain_extractions(self):
        for definition in [
            "int Read(int n) { return n ? Read(n-1) : 0; }",
            "void Read(int n) { static int a; a += n; }",
            "void Read(int i) { Emit(__FUNCTION__); }",
            "void Read(int i) { Use(ReadImpl(i)); }",
            "void Read(int) {}",
            "void Read(unsigned int) {}",
            "void Read(Thing value) {}",
            "void Read(Thing& value) {}",
            "void Read(int x = 2) {}",
            "int Object::Read(int x) { return x; }",
            "void Read(int n) {\n#if TEST\n Test(n);\n#endif\n}",
        ]:
            with self.subTest(definition=definition):
                self.assertFalse(inline_body(FIRST + definition))


if __name__ == "__main__":
    unittest.main()
