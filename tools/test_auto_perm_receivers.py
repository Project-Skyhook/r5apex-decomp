"""Tests of pointer receiver rewrites on standalone C++ snippets."""
import unittest

from auto_perm import pointer_receivers, receiver_combinations


FIRST = "// @decomp va=0x100001000 symbol=Toy status=wip\n"
SECOND = "// @decomp va=0x100002000 symbol=Other status=wip\n"


class PointerReceiverTests(unittest.TestCase):
    def test_member_call_does_not_shadow_its_only_argument(self):
        source = FIRST + """void Toy(Node* node, Owner& owner) {
    node->methods->Release(node);
    owner.Release(node);
    owner.ptr = node->next;
}
"""
        pairs = receiver_combinations(source)
        self.assertEqual(len(pairs), 4)
        for _, text in pairs:
            self.assertEqual(text.count("PointerOps::Through"), 2)
            self.assertEqual(text.count("Release(node)"), 2)
            self.assertIn("owner.ptr = PointerOps::", text)
        self.assertEqual(receiver_combinations(FIRST + "void Toy(Node* p) { Alias(p); p->a = p->b; }"), [])

    def test_combinations_target_unique_reads_and_only_the_selected_body(self):
        first = FIRST + "int Toy(Node* node) { return node->value; }\n"
        source = first + SECOND + "int Other(Node* p) { return p->a + p->b + p->c; }\n"
        with self.assertRaisesRegex(ValueError, "requires --va"):
            receiver_combinations(source)
        self.assertEqual(receiver_combinations(source, "0x100001000"), [])
        variants = receiver_combinations(source, "0x100002000")
        self.assertEqual(len({tag for tag, _ in variants}), 20)
        self.assertEqual(len({text for _, text in variants}), 20)
        for _, text in variants:
            self.assertIn(first, text)
            self.assertEqual(text.count('#include "tier0/pointer_bits.h"'), 1)
            self.assertNotIn("(PointerOps::", text)

    def test_combination_budget_is_deterministic_and_reaches_late_reads(self):
        source = FIRST + "void Toy(Node* p) {\n" + "    p->a = 1;\n" * 30 + "    p->last = 2;\n}\n"
        variants = receiver_combinations(source)
        self.assertEqual(len(variants), 384)
        self.assertEqual(receiver_combinations(source, max_variants=7), variants[:7])
        self.assertEqual(receiver_combinations(source, max_variants=0), [])
        self.assertTrue(any("ThroughCarry(p)->last" in text for _, text in variants))

    def test_rewrites_one_raw_pointer_receiver_in_each_variant(self):
        source = FIRST + """int Toy(Node* node, Node* data) {
    auto* local = data;
    Node array[2] = {};
    node -> value = local[1].value;
    return array[0].value + node->value;
}
"""
        variants = pointer_receivers(source)
        self.assertEqual(len(variants), 6)
        self.assertEqual(len({tag for tag, _ in variants}), len(variants))
        self.assertEqual(len({candidate for _, candidate in variants}), len(variants))
        for tag, candidate in variants:
            self.assertTrue(candidate.startswith('#include "tier0/pointer_bits.h"\n'))
            self.assertEqual(candidate.count("PointerOps::Through"), 1)
            self.assertIn("Node array[2] = {};", candidate)
            self.assertIn("auto* local = data;", candidate)
            self.assertNotIn("_array_", tag)
            self.assertNotIn("_data_", tag)
        self.assertTrue(any("PointerOps::ThroughCarry(local)[1]" in candidate
                            for _, candidate in variants))

    def test_ignores_members_macros_comments_strings_and_unresolved_bindings(self):
        source = '#define MACRO(x) (x)\n' + FIRST + """int Toy(Node* node, Owner* owner, Owner& holder) {
    MACRO(node->value);
    MaybeMacro(node->value);
    static_assert(sizeof("node->value") > 0, "node[0]");
    // node->value and node[0].
    owner->node /* before arrow */ ->value = 1;
    holder /* separator */ . node[0].value = 2;
    global_node->value = 3;
    return node->value;
}
"""
        variants = pointer_receivers(source)
        self.assertEqual(len(variants), 4)
        for _, candidate in variants:
            self.assertIn("MACRO(node->value);", candidate)
            self.assertIn("MaybeMacro(node->value);", candidate)
            self.assertIn('"node->value"', candidate)
            self.assertIn("// node->value and node[0].", candidate)
            self.assertIn("global_node->value", candidate)
            self.assertIn("holder /* separator */ . node[0]", candidate)
        self.assertTrue(any("PointerOps::ThroughSimd(owner)->node" in candidate
                            for _, candidate in variants))

    def test_rejects_ambiguous_shadowing_and_unsupported_pointer_bindings(self):
        source = FIRST + """int Toy(Node* p, Node* volatile v, Node*& ref) {
    int sum = p->value;
    {
        Node p[2] = {};
        sum += p[1].value;
    }
    return sum + v->value + ref->value;
}
"""
        self.assertEqual(pointer_receivers(source), [])
        for body in (
            "auto binary = [p = Node{}] { return p.value; }; return p->value;",
            "auto [x, y] = Read(); return p->value;",
            "for (Node p[2] = {}; Ready(); ) Use(p[0]); return p->value;",
            "using Alias = Node; { Alias(p); Use(p); } return p->value;",
            "{ decltype(global_node) p; Use(p); } return p->value;",
        ):
            with self.subTest(body=body):
                self.assertEqual(pointer_receivers(FIRST + f"int Toy(Node* p) {{ {body} }}\n"), [])

    def test_active_include_and_selected_definition_are_preserved(self):
        first = FIRST + "int Toy(Node* ptr) { return ptr->value; }\n"
        second = SECOND + "int Other(Node* ptr) { return ptr[0].value; }\n"
        source = '#if MAYBE\n#include "tier0/pointer_bits.h"\n#endif\n' + first + second
        with self.assertRaisesRegex(ValueError, "requires --va"):
            pointer_receivers(source)
        selected = pointer_receivers(source, "0x100002000", max_variants=1)
        self.assertEqual(len(selected), 1)
        self.assertIn(first, selected[0][1])
        self.assertIn("return PointerOps::ThroughCarry(ptr)[0]", selected[0][1])
        self.assertEqual(selected[0][1].count('#include "tier0/pointer_bits.h"'), 2)
        active = '#include "tier0/pointer_bits.h"\n' + first
        self.assertTrue(all(candidate.count('#include "tier0/pointer_bits.h"') == 1
                            for _, candidate in pointer_receivers(active)))

    def test_cap_applies_even_if_many_sites_match(self):
        source = FIRST + "int Toy(Node* ptr) {\n" + "    ptr->value = 1;\n" * 16 + "    return 0;\n}\n"
        self.assertEqual(len(pointer_receivers(source, max_variants=100)), 24)
        self.assertEqual(pointer_receivers(source, max_variants=0), [])

    def test_nested_const_pointer_has_block_scope(self):
        source = FIRST + """int Toy(Node* data, bool enabled) {
    if (enabled) {
        Node* const item = data;
        if (item->active)
            return item[1].value;
    }
    return globals.item[0].value;
}
"""
        variants = pointer_receivers(source)
        self.assertEqual(len(variants), 4)
        self.assertTrue(all("_item_" in tag for tag, _ in variants))
        self.assertTrue(all("globals.item[0]" in candidate for _, candidate in variants))
        self.assertTrue(all("Node* const item = data;" in candidate for _, candidate in variants))

    def test_unrelated_type_and_short_conditional_do_not_hide_pointer_uses(self):
        source = FIRST + """int Toy(Node* item) {
    struct alignas(16) Local { unsigned flags; } view;
    if (Ready())
        Observe(item);
    view.flags = item->flags;
    return view.flags;
}
"""
        variants = pointer_receivers(source)
        self.assertEqual(len(variants), 2)
        self.assertTrue(all("struct alignas(16) Local { unsigned flags; } view;" in candidate
                            for _, candidate in variants))
        self.assertTrue(all("Observe(item);" in candidate for _, candidate in variants))

    def test_multiplication_and_explicit_function_pointer_cast_are_expressions(self):
        source = FIRST + """float Toy(Node* item, const float* samples, float weight) {
    float value = weight * samples[0];
    return reinterpret_cast<Callback>(item->methods[0])(&item->value, value);
}
"""
        variants = pointer_receivers(source)
        self.assertEqual(len(variants), 6)
        self.assertTrue(any("weight * PointerOps::ThroughSimd(samples)[0]" in candidate
                            for _, candidate in variants))
        self.assertTrue(any("(&PointerOps::ThroughCarry(item)->value, value)" in candidate
                            for _, candidate in variants))


if __name__ == "__main__":
    unittest.main()
