"""Test extraction of inline helper variants without changing the entry point."""
import unittest

from auto_perm import capture_body, independent_pointers, inline_body


FIRST = "// @decomp va=0x100001000 symbol=Read status=wip\n"
SECOND = "// @decomp va=0x100002000 symbol=Other status=wip\n"


class IndependentPointerTests(unittest.TestCase):
    def test_explicit_names_and_combined_variant(self):
        source = FIRST + 'void Read(const NS::VM*vm,\n  byte* out , int id) { vm->Copy(out, id); }\n'
        first, second, both = independent_pointers(source, None, ["out", "vm", "vm"])
        self.assertEqual(first[1], source.replace("*vm", "* __restrict vm"))
        self.assertEqual(second[1], source.replace("* out", "* __restrict out"))
        self.assertEqual(both[1], first[1].replace("* out", "* __restrict out"))
        self.assertEqual(independent_pointers(source, None, []), [])

    def test_select_one_body_and_reject_bad_names(self):
        first = FIRST + "void Read(byte* out) { Fill(out); }\n"
        both = first + SECOND + "void Other(byte* out, int index) { Fill(out + index); }\n"
        [(tag, updated)] = independent_pointers(both, "0x100002000", ["out"])
        self.assertTrue(updated.startswith(first))
        self.assertEqual(tag, "restrict_out")
        self.assertIn("Other(byte* __restrict out, int index)", updated)
        for names in (["missing"], ["out", "index"]):
            with self.assertRaises(ValueError):
                independent_pointers(both, "0x100002000", names)
        for param in ("void** out", "byte* __restrict out", "volatile int* out", "int& out"):
            with self.assertRaises(ValueError):
                independent_pointers(FIRST + f"void Read({param}) {{ Use(out); }}", None, ["out"])


class CaptureBodyTests(unittest.TestCase):
    def test_named_and_unused_parameters(self):
        header = 'extern "C" DECOMP_NOINLINE void Read(void*, State* __restrict state, int x)'
        source = FIRST + header + "\n{\n    state->Set(x);\n}\n"
        ref, value = capture_body(source)
        self.assertIn("[&]() -> void", ref[1])
        self.assertIn("[=]() mutable -> void", value[1])
        for _, variant in (ref, value):
            self.assertTrue(variant.startswith(FIRST + header))
            self.assertIn("        state->Set(x);\n    }();", variant)
            self.assertFalse(capture_body(variant))

    def test_selected_function_with_pointer_result(self):
        first = FIRST + 'int Read(int n) { return n; }\n'
        source = first + SECOND + 'VM* Other(VM* v) { Log("}"); return v; }\n'
        with self.assertRaises(ValueError):
            capture_body(source)
        for _, variant in capture_body(source, "0x100002000"):
            self.assertTrue(variant.startswith(first + SECOND))
            self.assertIn(" -> VM*", variant)
            self.assertIn('Log("}"); return v;', variant)
            self.assertIn("return [", variant)

    def test_skip_unsafe_captures(self):
        for definition in [
            "void Read(int& x) { ++x; }",
            "void Read(State s) { Consume(s); }",
            "void Read(int x) { static int n; n += x; }",
            "void Read(int x) { Log(__FUNCTION__); }",
            'void Read(int x) { Log(R"(foo)"); }',
            "int Read(int x) {\n#if A\nreturn x;\n#endif\n}",
        ]:
            with self.subTest(definition=definition):
                self.assertFalse(capture_body(FIRST + definition))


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
