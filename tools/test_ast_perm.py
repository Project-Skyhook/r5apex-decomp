import unittest

import ast_perm


def variants(body, fields="unsigned x, y;", params="int a, int b", record="struct", receiver="S*"):
    src = f"""// UTF-8 check α
{record} S {{ {fields} }};
int get();
// @decomp va=0x140001000 symbol=Test
extern "C" void Test({receiver} p, {params})
{{
    {body}
}}
"""
    return [code for name, code in ast_perm.edits(src)]


class TypedEdits(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        try:
            ast_perm.parser()
        except RuntimeError as error:
            if "Install libclang" not in str(error):
                raise
            raise unittest.SkipTest(str(error))

    def test_helper_fields_only_stages_internal_helper_receivers(self):
        src = """struct Item { int* values; int* volatile shared; };
static int Read(Item* p) { return p->values[2] + p->shared[3]; }
int Other(Item* p) { return p->values[4]; }
// @decomp va=0x140001000 symbol=Test
int Test(Item* p) { return p->values[1] + Read(p); }
"""
        rows = [code for _, code in ast_perm.helper_field_edits(src)]
        self.assertEqual(len(rows), 2)
        for code in rows:
            self.assertIn("(p->values)[2] + p->shared[3]", code)
            self.assertIn("return p->values[4]", code)
            self.assertIn("return p->values[1]", code)
        self.assertEqual(list(ast_perm.helper_field_edits(src + "// @decomp va=0x140002000 symbol=Other\n")), [])

    def test_counter_checks_statement_boundaries_inside_a_local_template(self):
        src = """// UTF-8 α
struct State { int count; void next(); void write(); };
template<class T> static void Run(T* p) {
    int left = p->count;
    do {
        p->next();
        p->write();
    } while (--left);
}
// @decomp va=0x140001000 symbol=Test
void Test(State* p) { Run(p); }
"""
        rows = [code for _, code in ast_perm.counter_edits(src)]
        self.assertEqual(len(rows), 4)
        self.assertIn('left = IndexOps::ThroughCarry(left);\n        p->write();', rows[2])
        self.assertTrue(rows[2].startswith('#include "tier0/index_bits.h"\n'))
        self.assertIn('left = IndexOps::ThroughSimd(left);', rows[3])

    def test_counter_retains_width_and_skips_restaging(self):
        src = """// @decomp va=0x140001000 symbol=Test
void Test(int* p) {
    for (unsigned long long i = 0; i < 4; ++i) {
        ++p[i];
    }
}
"""
        rows = [code for _, code in ast_perm.counter_edits(src)]
        self.assertEqual(len(rows), 2)
        self.assertIn('i = WideOps::ThroughCarry(i);', rows[0])
        self.assertTrue(ast_perm.parse_functions(rows[0].encode()))
        self.assertEqual(list(ast_perm.counter_edits(rows[0])), [])

    def test_counter_widens_before_transfer_and_can_replace_pointer_transfer(self):
        src = """#include "tier0/pointer_bits.h"
// @decomp va=0x140001000 symbol=Test
void Test(int count, float* p) {
  p = PointerOps::ThroughCarry(p);

  s64 left = count;
  if (count > 0) {
    do {
      ++p;
    } while (--left);
  }
}
"""
        rows = [code for name, code in ast_perm.counter_edits(src) if name.startswith("counter_init_")]
        self.assertEqual(len(rows), 4)
        self.assertIn("p = PointerOps::ThroughCarry(p);", rows[0])
        self.assertIn("{\n  s64 left = WideOps::ThroughCarry<s64>(count);", rows[2])
        self.assertTrue(ast_perm.parse_functions(rows[2].encode()))
        changed = src.replace("float* p", "float*& p")
        rows = [code for name, code in ast_perm.counter_edits(changed) if name.startswith("counter_init_")]
        self.assertEqual(len(rows), 2)
        self.assertTrue(all("p = PointerOps::ThroughCarry(p);" in code for code in rows))

    def test_counter_excludes_shared_or_hidden_values(self):
        src = """int shared;
void Other(int n) {
    while (n--) {
        ++shared;
    }
}
// @decomp va=0x140001000 symbol=Test
void Test(int& ref, volatile int io, int n) {
    int uninitialized;
    static int saved = 10;
    while (--saved) {
        ++n;
    }
    while (--uninitialized) {
        ++n;
    }
    while (--ref) {
        ++n;
    }
    while (--io) {
        ++n;
    }
    while (--shared) {
        ++n;
    }
    while (--n) {
        int n = 0;
    }
}
"""
        self.assertTrue(ast_perm.parse_functions(src.encode()))
        self.assertEqual(list(ast_perm.counter_edits(src)), [])

    def test_alignment_keeps_layout_and_tests_local_storage_separately(self):
        src = """// UTF-8 α
// @decomp-ltcg
struct Buffer { void* data; long long capacity; };
// @decomp va=0x140001000 symbol=Test
void Test() {
    Buffer buffer;
    unsigned char block[16] = {};
}
"""
        outputs = [code for _, code in ast_perm.alignment_edits(src)]
        one = src.replace("Buffer buffer", "alignas(16) Buffer buffer")
        two = src.replace("unsigned char", "alignas(16) unsigned char")
        self.assertEqual(outputs, [one, two, one.replace("unsigned char", "alignas(16) unsigned char")])
        self.assertEqual(list(ast_perm.alignment_edits(outputs[-1])), [])

    def test_alignment_skips_ineligible_storage_and_unrelated_functions(self):
        src = """struct Buffer { long long first, second; };
struct alignas(32) Wide { Buffer item; };
void Other() { Buffer other; }
// @decomp va=0x140001000 symbol=Test
void Test() {
    static Buffer cache;
    volatile Buffer shared;
    Buffer *pointer;
    Buffer a, b;
    Wide wide;
    alignas(16) Buffer aligned;
    char small[8];
}
"""
        self.assertTrue(ast_perm.parse_functions(src.encode()))
        self.assertEqual(list(ast_perm.alignment_edits(src)), [])

    def test_components_stage_adjacent_and_repeated_float_members(self):
        src = """// UTF-8 α
struct Point { float x, y; };
// @decomp va=0x140001000 symbol=Test
float Test(Point* p, Point q) {
    float a = p->x;
    float b = p->y;
    return a * b + q.x - p->x;
}
"""
        edits = list(ast_perm.component_edits(src))
        self.assertTrue(any("_mm_set_ss(p->x)" in text and "_mm_set_ss(p->y)" in text
                            for _, text in edits))
        self.assertTrue(any(text.count("_mm_load_ss(&p->x)") == 2 for _, text in edits))
        for _, text in edits:
            self.assertEqual(text.count("#include <xmmintrin.h>"), 1)
            self.assertEqual(text.count("p->x"), 2)
            self.assertFalse("_mm_set_ss(q.x)" in text and "_mm_set_ss(p->y)" in text)
            self.assertTrue(ast_perm.parse_functions(text.encode()))

    def test_helper_pointers_reaches_shared_loop_template(self):
        src = """// UTF-8 α
template<int N>
static int Sum(int* p) {
    int result = 0;
    for (int i = 0; i < N; ++i) result += p[i];
    return result;
}
// @decomp va=0x140001000 symbol=One
int One(int* p) { return Sum<1>(p); }
// @decomp va=0x140002000 symbol=Two
int Two(int* p) { return Sum<2>(p); }
"""
        edits = list(ast_perm.helper_pointer_edits(src))
        self.assertEqual(len(edits), 2)
        for name, text in edits:
            self.assertEqual(text.count('#include "tier0/pointer_bits.h"'), 1)
            self.assertIn("p = PointerOps::", text)
            self.assertEqual(text[text.index("// @decomp"):], src[src.index("// @decomp"):])
            self.assertFalse(list(ast_perm.helper_pointer_edits(text)))
            self.assertTrue(ast_perm.parse_functions(text.encode()))

    def test_helper_pointers_skips_unrelated_or_nonassignable_parameters(self):
        src = """
static void Direct(int* p) { *p = 1; }
void External(int* p) { while (*p) ++p; }
static void Local(int* const p, int* ignored, int* volatile q, int* __restrict r) {
    while (*p && *q && *r) --*p;
}
"""
        self.assertTrue(ast_perm.parse_functions(src.encode()))
        self.assertFalse(list(ast_perm.helper_pointer_edits(src)))

    def test_components_group_local_reads_by_declaration(self):
        src = """// @decomp va=0x140001000 symbol=Test
float Test(float scale, volatile float v) {
    const float y = 1.0f / scale;
    float result = -2.0f * y;
    { float y = v; result += y; }
    return result + scale * y + v;
}
"""
        edits = list(ast_perm.component_edits(src))
        self.assertEqual(len(edits), 4)
        self.assertTrue(any(text.count("_mm_set_ss(y)") == 2 for _, text in edits))
        self.assertTrue(any(text.count("_mm_load_ss(&scale)") == 2 for _, text in edits))
        for _, text in edits:
            self.assertIn("{ float y = v; result += y; }", text)
            self.assertIn("+ v;", text)
            self.assertTrue(ast_perm.parse_functions(text.encode()))

    def test_components_ignore_writes_volatile_reads_and_conversions(self):
        src = """struct S { float x; volatile float y; int z; };
// @decomp va=0x140001000 symbol=Test
float Test(S* p) {
    p->x = 0;
    ++p->x;
    return p->y + p->z;
}
"""
        self.assertFalse(list(ast_perm.component_edits(src)))
        macro = "#define _mm_set_ss(v) (v)\n" + src.replace("p->y +", "p->x +")
        self.assertFalse(list(ast_perm.component_edits(macro)))

    def test_sum_preserves_order_grouping_and_const(self):
        src = """// UTF-8 α
// @decomp va=0x140001000 symbol=Test
float Test(float x, float y, float z) {
    const float r = x * x + y * y + (z + x);
    return r;
}
"""
        [(name, result)] = ast_perm.sum_edits(src)
        self.assertIn("float rSum = x * x;\n    rSum += y * y;\n    rSum += (z + x);", result)
        self.assertIn("const float r = rSum;", result)
        self.assertTrue(ast_perm.parse_functions(result.encode()))
        self.assertFalse(list(ast_perm.sum_edits(src.replace("return r;", "float rSum; return r;"))))
        [(name, result)] = ast_perm.sum_edits(src.replace("const ", ""))
        self.assertIn("float r = x * x;\n    r += y * y;\n    r += (z + x);", result)

    def test_sum_rejects_unsafe_inputs(self):
        for body in ("float r = x + f();", "float r = x + v;", "float r = x + 2.0;",
                     "float r = x + x++;", "float r = x + /*keep*/ x;",
                     "float r = x + r;", "if (x) float r = x + x;",
                     "float r = x + x, s = x;", "static float r = x + x;"):
            src = "// @decomp va=0x140001000 symbol=Test\nfloat f();\n"
            src += "void Test(float x, volatile float v) { " + body + " }"
            self.assertEqual(list(ast_perm.sum_edits(src)), [], body)

    def test_branch_swaps_terminating_tail_in_helper(self):
        src = """// UTF-8 α
int next();
static int choose(int x) { if (next()) return -1; int n = x + 1; return n; }
// @decomp va=0x140001000 symbol=Test
int Test(int x) { return choose(x); }
"""
        edits = list(ast_perm.branch_edits(src))
        self.assertEqual(len(edits), 2)
        for _, variant in edits:
            self.assertIn("if (!static_cast<bool>(next()))", variant)
            self.assertEqual(variant.count("next()"), 2)
            self.assertLess(variant.index("return n;"), variant.index("return -1;"))
            self.assertTrue(ast_perm.parse_functions(variant.encode()))

    def test_branch_void_guard_at_function_scope_only(self):
        src = """// @decomp va=0x140001000 symbol=Test
void emit(int);
void Test(int x) { if (!x) return; emit(x); }
"""
        edits = list(ast_perm.branch_edits(src))
        self.assertEqual(len(edits), 2)
        self.assertIn("else return;", edits[0][1])
        self.assertNotIn("return;", edits[1][1])
        for _, variant in edits:
            self.assertTrue(ast_perm.parse_functions(variant.encode()))
        nested = src.replace("if (!x) return; emit(x);", "{ if (!x) return; emit(x); } emit(42);")
        self.assertEqual(list(ast_perm.branch_edits(nested)), [])
        guarded = src.replace("return;", "{ emit(0); return; }")
        edits = list(ast_perm.branch_edits(guarded))
        self.assertEqual(len(edits), 1)
        self.assertIn("else { emit(0); return; }", edits[0][1])

    def test_branch_preserves_fallthrough_and_scope(self):
        src = """// @decomp va=0x140001000 symbol=Test
int Test(int x) { if (x) { int n = x; x += n; } else { x++; } return x; }
"""
        edits = list(ast_perm.branch_edits(src))
        self.assertEqual(len(edits), 1)
        self.assertIn("{ x++; } else { int n = x; x += n; }", edits[0][1])
        self.assertTrue(ast_perm.parse_functions(edits[0][1].encode()))

    def test_branch_skips_unsafe_or_duplicate_edits(self):
        for body in ("if (x) return 1; return 0;",
                     "if (x) { x++; } return x;",
                     "if (int y = x) { return y; } else return 0;",
                     "if (x) return 1; /* default */ x++; return x;",
                     "if (x) { return 2; } else return __LINE__;",
                     "if (x) { goto done; } else return 1; done: return 2;",
                     "if (x) return 1; else x++; return x;"):
            with self.subTest(body=body):
                src = "// @decomp va=0x140001000 symbol=Test\nint Test(int x) { " + body + " }"
                self.assertEqual(list(ast_perm.branch_edits(src)), [])

    def test_direct_conditional_return_orders(self):
        src = """// UTF-8 α
struct Slot { int serial; int* value; };
static int* choose(const Slot& slot, int id) {
    return slot.serial == id ? slot.value : nullptr;
}
// @decomp va=0x140001000 symbol=Test
int* Test(const Slot& slot) { return choose(slot, 3); }
"""
        rows = list(ast_perm.conditional_return_edits(src))
        self.assertEqual(len(rows), 2)
        self.assertIn("if (slot.serial == id) return slot.value; return nullptr;", rows[0][1])
        self.assertIn("if (!static_cast<bool>(slot.serial == id)) return nullptr; return slot.value;", rows[1][1])
        for _, variant in rows:
            self.assertTrue(ast_perm.parse_functions(variant.encode()))

    def test_conditional_does_not_split_lifetime_or_conversions(self):
        prelude = """struct Guard { explicit operator bool(); ~Guard(); };
int other(int x) { return x ? 1 : 2; }
// @decomp va=0x140001000 symbol=Test
"""
        for body in ("int Test() { return Guard() ? 1 : 2; }",
                     "int Test(int x) { if (x) return x > 2 ? 1 : 0; return -1; }",
                     "int Test(int x) { return x ? 1.5 : 3; }",
                     "int Test(int x) { return x ? /* a */ 1 : 2; }",
                     "int Test(int x) { return x ? __LINE__ : 2; }"):
            with self.subTest(body=body):
                self.assertTrue(ast_perm.parse_functions((prelude + body).encode()))
                self.assertEqual(list(ast_perm.conditional_return_edits(prelude + body)), [])

    def test_conditional_does_not_repeat_side_effect(self):
        src = """// @decomp va=0x140001000 symbol=Test
int Test(int& n) { return ++n > 1 ? 42 : -1; }
"""
        rows = list(ast_perm.conditional_return_edits(src))
        self.assertEqual(len(rows), 2)
        for _, variant in rows:
            self.assertEqual(variant.count("++n"), 1)

    def test_exit_order_with_one_condition_evaluation(self):
        src = """// UTF-8 α
bool test();
int left(), right();
// @decomp va=0x140001000 symbol=Test
int Test() {
    if (test()) return left();
    return right();
}
"""
        rows = list(ast_perm.exit_edits(src))
        self.assertEqual(len(rows), 1)
        self.assertIn("if (!static_cast<bool>(test())) return right();\n    return left();", rows[0][1])
        self.assertTrue(ast_perm.parse_functions(rows[0][1].encode()))

    def test_exit_order_inside_private_helper(self):
        src = """struct Flag { explicit operator bool(); bool operator!() = delete; };
static int choose(Flag f) { if (f) return 1; return 0; }
int other(int x) { if (x) return 1; return 0; }
// @decomp va=0x140001000 symbol=Test
int Test(Flag f) { return choose(f); }
"""
        rows = list(ast_perm.exit_edits(src))
        self.assertEqual(len(rows), 1)
        self.assertIn("if (!static_cast<bool>(f)) return 0; return 1;", rows[0][1])
        self.assertTrue(ast_perm.parse_functions(rows[0][1].encode()))

    def test_exit_order_skips_nonadjacent_returns(self):
        for body in ("if (x) return 1; else return 0;",
                     "if (x) return 1; x++; return 0;",
                     "if (x) return 1; /* default */ return 0;",
                     "if (int y = x) return y; return 0;",
                     "if (x) return __LINE__; return 0;"):
            with self.subTest(body=body):
                src = "// @decomp va=0x140001000 symbol=Test\nint Test(int x) { " + body + " }"
                self.assertEqual(list(ast_perm.exit_edits(src)), [])

    def test_adjacent_scalar_reads(self):
        src = """// UTF-8 α
typedef float f32;
struct Vec { float x, y; volatile float z; };
float get();
// @decomp va=0x140001000 symbol=Test
void Test(Vec* p, Vec* q) {
    f32 a = p->x + q->y;
    f32 b = p->y + q->x;
}
"""
        rows = list(ast_perm.load_edits(src))
        self.assertEqual(len(rows), 1)
        self.assertIn("f32 b = p->y + q->x;\n    f32 a = p->x + q->y;", rows[0][1])
        self.assertIn("α", rows[0][1])
        for expr in ("a + q->x", "p->z", "get()", "q->y++", "p->x = 1"):
            self.assertFalse(list(ast_perm.load_edits(src.replace("p->y + q->x", expr))))
        self.assertFalse(list(ast_perm.load_edits(src.replace("f32 b", "// comment\n    f32 b"))))

    def test_scalar_float_sites(self):
        src = """// UTF-8 α
static float square(float x) { return x * x; }
// @decomp va=0x140001000 symbol=Test
float Test(float x, float y) { return (x - y) + square(x); }
"""
        rows = list(ast_perm.float_edits(src))
        self.assertEqual(len(rows), 4)
        self.assertTrue(all("α" in text for _, text in rows))
        self.assertTrue(any("return ((x - y))" in text for _, text in rows))
        self.assertTrue(any("return (x * x)" in text for _, text in rows))
        self.assertTrue(any("_mm_sub_ss(_mm_set_ss(x), _mm_set_ss(y))" in text for _, text in rows))
        self.assertTrue(any("_mm_mul_ss(_mm_set_ss(x), _mm_set_ss(x))" in text for _, text in rows))

    def test_restricted_float_sites(self):
        src = """float get();
// @decomp va=0x140001000 symbol=Test
float Test(float x, float y, volatile float z) { return EXPR; }
"""
        for expr in ("x++ + y", "x + get()", "z + x", "x * 2.0", "x += y", "x / missing"):
            with self.subTest(expr):
                self.assertFalse(list(ast_perm.float_edits(src.replace("EXPR", expr))))

    def test_arithmetic_inputs(self):
        src = """struct E { int* data; int count; };
// @decomp va=0x140001000 symbol=Test
int* Test(E* p, int slot) { return p->data + slot * p->count; }
"""
        rows = list(ast_perm.arithmetic_edits(src))
        self.assertEqual(len(rows), 6)
        for site in ("PointerOps::ThroughCarry(p->data)", "IndexOps::ThroughSimd(slot)",
                     "IndexOps::ThroughCarry(p->count)"):
            self.assertEqual(sum(site in text for _, text in rows), 1, site)
        self.assertFalse(list(ast_perm.guard_edits(src)))

    def test_loads_outside_arithmetic(self):
        src = """struct Node { int index; };
// @decomp va=0x140001000 symbol=Test
int Test(Node* first) { Node* current = first; return current->index; }
"""
        edits = dict(ast_perm.read_edits(src))
        self.assertEqual(len(edits), 4)
        self.assertTrue(any("PointerOps::ThroughSimd(first)" in v for v in edits.values()))
        self.assertTrue(any("IndexOps::ThroughCarry(current->index)" in v for v in edits.values()))
        self.assertFalse(list(ast_perm.arithmetic_edits(src)))

    def test_sized_reads_preserve_integer_width(self):
        src = """struct Entry { unsigned char multiplier; short offset; };
// @decomp va=0x140001000 symbol=Test
long long Test(Entry* e, long long delta, int index) {
    return delta + e->multiplier * index + e->offset;
}
"""
        rows = list(ast_perm.size_edits(src))
        self.assertEqual(len(rows), 6)
        for ns, expr in (("Wide", "delta"), ("Index", "e->multiplier"), ("Index", "e->offset")):
            for method in ("ThroughSimd", "ThroughCarry"):
                matched = [s for _, s in rows if f"{ns}Ops::{method}({expr})" in s]
                self.assertEqual(len(matched), 1, expr)
                self.assertIn(f'#include "tier0/{ns.lower()}_bits.h"', matched[0])

    def test_skip_volatile_sized_reads_and_bitfields(self):
        src = """struct Entry { unsigned short flags : 5; volatile long long state; };
// @decomp va=0x140001000 symbol=Test
long long Test(Entry* e) { return e->state + e->flags; }
"""
        self.assertFalse(list(ast_perm.size_edits(src)))

    def test_array_and_pointer_reads(self):
        src = """// @decomp va=0x140001000 symbol=Test
int Test(const unsigned char* done, int i, const int* p) { return done[i] + *p; }
"""
        rows = list(ast_perm.element_edits(src))
        self.assertEqual(len(rows), 4)
        self.assertTrue(any("IndexOps::ThroughSimd(done[i])" in s for _, s in rows))
        self.assertTrue(any("IndexOps::ThroughCarry(*p)" in s for _, s in rows))

    def test_element_read_restrictions(self):
        src = """int next();
// @decomp va=0x140001000 symbol=Test
int Test(int* p, volatile int* v, int i) { p[i] = 0; return EXPR; }
"""
        for expr in ("v[i]", "*v", "p[next()]", "p[i++]", "p[++i]", "p[i]++", "(*p)++"):
            with self.subTest(expr):
                self.assertFalse(list(ast_perm.element_edits(src.replace("EXPR", expr))))

    def test_integer_call_literals_include_variadic_arguments(self):
        src = """void issue(const char*, ...); void run(unsigned);
// @decomp va=0x140001000 symbol=Test
void Test(int x) { issue("range", x, 2); run(0x80u); }
"""
        variants = [s for _, s in ast_perm.literal_edits(src)]
        self.assertEqual(len(variants), 4)
        self.assertTrue(any("IndexOps::ThroughCarry(2)" in s for s in variants))
        self.assertTrue(any("IndexOps::ThroughSimd(0x80u)" in s for s in variants))

    def test_integer_call_literals_skip_zero_macros_and_intrinsics(self):
        src = """#define LIMIT 2
void issue(int, ...); void _shift(int); void ThroughSimd(int); void ref(const int&);
// @decomp va=0x140001000 symbol=Test
void Test() { issue(0, LIMIT, 0x0, 8ULL, -1); _shift(7); ThroughSimd(4); ref(3); }
"""
        self.assertFalse(list(ast_perm.literal_edits(src)))

    def test_pointer_results_keep_array_extent(self):
        src = """struct Buffer { char text[128]; };
// @decomp va=0x140001000 symbol=Test
void Test(Buffer* p) { p->text[sizeof(p->text) - 1] = 0; }
"""
        variants = [s for _, s in ast_perm.pointer_result_edits(src)]
        self.assertEqual(len(variants), 2)
        self.assertTrue(all("sizeof(p->text)" in s for s in variants))
        self.assertTrue(any("PointerOps::ThroughSimd(p->text)[" in s for s in variants))

    def test_pointer_results_reject_effects(self):
        src = """int count();
// @decomp va=0x140001000 symbol=Test
int* Test(int* p, int i, volatile int v) { return EXPR; }
"""
        for expr in ("p + i", "&p[i]"):
            self.assertEqual(len(list(ast_perm.pointer_result_edits(src.replace("EXPR", expr)))), 2)
        for expr in ("p + i++", "&p[++i]", "p + v", "p + count()", "p += 3"):
            self.assertFalse(list(ast_perm.pointer_result_edits(src.replace("EXPR", expr))))

    def test_address_of_field_and_local(self):
        src = """struct Record { int* list; };
void fill(int**);
// @decomp va=0x140001000 symbol=Test
void Test(Record* p) { int* data; fill(&data); fill(&p->list); }
"""
        variants = [s for _, s in ast_perm.address_edits(src)]
        self.assertEqual(len(variants), 4)
        self.assertTrue(any("ThroughCarry(&p->list)" in s for s in variants))
        self.assertTrue(any("ThroughSimd(&data)" in s for s in variants))

    def test_address_skips_calls_volatile_and_overloads(self):
        src = """struct Record { int* operator&(); };
void fill(int*); void set(volatile int*);
// @decomp va=0x140001000 symbol=Test
void Test(Record p, int* base, volatile int x) {
    fill(&p); set(&x); fill(&base[1]); auto fn = &fill;
}
"""
        self.assertFalse(list(ast_perm.address_edits(src)))

    def test_call_results_use_return_type_once(self):
        src = """int* owner(int); void update(int*); unsigned long long value();
// @decomp va=0x140001000 symbol=Test
unsigned long long Test(int h) { update(owner(h)); return value(); }
"""
        variants = [s for _, s in ast_perm.call_result_edits(src)]
        self.assertEqual(len(variants), 4)
        self.assertTrue(any("PointerOps::ThroughCarry(owner(h))" in s for s in variants))
        self.assertTrue(any("WideOps::ThroughSimd(value())" in s for s in variants))
        for s in variants:
            self.assertEqual(s.count("owner(h)"), 1)

    def test_call_results_exclude_unused_intrinsic_and_reference(self):
        src = """int read(int); int& slot(); int _intrinsic(int);
// @decomp va=0x140001000 symbol=Test
int Test(int x, volatile int y) {
    read(x);
    slot() = 3;
    return read(y) + _intrinsic(x) + read(x++) + slot();
}
"""
        self.assertFalse(list(ast_perm.call_result_edits(src)))

    def test_results_after_shift_and_conversion(self):
        src = """typedef unsigned short u16;
// @decomp va=0x140001000 symbol=Test
int Test(unsigned h, int* entries) { return entries[(u16)h] + (h >> 16); }
"""
        variants = list(ast_perm.result_edits(src))
        for site in ("IndexOps::ThroughSimd((u16)h)", "IndexOps::ThroughCarry(h >> 16)"):
            self.assertEqual(sum(site in s for _, s in variants), 1, site)
        self.assertFalse(any("ThroughSimd(h)" in s for _, s in variants))

    def test_results_reject_mutations_and_calls(self):
        src = """int get();
// @decomp va=0x140001000 symbol=Test
int Test(int x, volatile int y) { return EXPR; }
"""
        for expr in ("x++ + 1", "x += 2", "x * get()", "y >> 2", "int(y)", "x && y", "2 + 7"):
            with self.subTest(expr):
                self.assertFalse(list(ast_perm.result_edits(src.replace("EXPR", expr))))

    def test_skip_writes_and_volatile_reads(self):
        src = """struct Node { volatile int state; int index; };
// @decomp va=0x140001000 symbol=Test
int Test(Node* p) { p->index = 3; return p->state; }
"""
        self.assertFalse(list(ast_perm.read_edits(src)))

    def test_restricted_arithmetic(self):
        src = """struct E { volatile int count; };
E* get();
// @decomp va=0x140001000 symbol=Test
int Test(int i) { i += 1; return get()->count + i++; }
"""
        self.assertFalse(list(ast_perm.arithmetic_edits(src)))

    def test_guard_reads(self):
        src = """// UTF-8 α
struct S { int* data; unsigned count; };
static bool ok(int* p) { return p != nullptr; }
// @decomp va=0x140001000 symbol=Test
void Test(S* s, int n) {
    if (!s || !s->data) return;
    if (s->count > 0u && n <= 0) ok(s->data);
}
"""
        result = [text for _, text in ast_perm.guard_edits(src)]
        self.assertEqual(len(result), 10)
        for site in ("PointerOps::ThroughCarry(s)", "PointerOps::ThroughSimd(s->data)",
                     "IndexOps::ThroughSimd(s->count)", "IndexOps::ThroughCarry(n)",
                     "PointerOps::ThroughSimd(p)"):
            self.assertEqual(sum(site in text for text in result), 1, site)
        self.assertTrue(all("α" in text for text in result))

    def test_restricted_guards(self):
        src = """// @decomp va=0x140001000 symbol=Test
struct S { int* p; };
S* get();
void Test(volatile unsigned n, long long wide, int* volatile ptr, int count) {
    if (n || wide < 0 || ptr || get()->p || count == 4) return;
}
"""
        self.assertFalse(list(ast_perm.guard_edits(src)))
        self.assertFalse(list(ast_perm.guard_edits("#define ThroughCarry(x) x\n" + src.replace("== 4", "== 0"))))

    def test_independent_stores(self):
        result, = variants("p->x = a;\n    p->y = b;")
        self.assertIn("p->y = b;\n    p->x = a;", result)
        self.assertIn("α", result)

    def test_restricted_stores(self):
        body = "p->x = a; p->y = b;"
        for options in [dict(record="union"), dict(fields="int x:1, y:1;"),
                        dict(receiver="volatile S*"), dict(params="int& a, int b"),
                        dict(fields="volatile int x, y;"), dict(params="int a, volatile int b")]:
            with self.subTest(options):
                self.assertFalse(variants(body, **options))
        for other in ["p->x = b;", "p->y = get();", "p->y = p->x;", "p->y += b;",
                      "get(); p->y = b;", "p->y = unknown;", "/* keep */ p->y = b;"]:
            self.assertFalse(variants("p->x = a; " + other))

    def test_capture(self):
        result, = variants("const int m = p->x * 2;\n    const float n = static_cast<float>(m) + p->x;")
        self.assertIn("const auto xValue = p->x;", result)
        self.assertEqual(result.count("xValue"), 3)

    def test_capture_barriers(self):
        for middle in ["get();", "p->x = 0;", "int t = get();", "int t = a ? p->y : b;",
                       "int t = ++a;", "volatile int t = a;"]:
            self.assertFalse(variants(f"int m = p->x; {middle} int n = p->x;"))
        self.assertFalse(variants("int m = p->x; int n = p->x;", receiver="volatile S*"))
        self.assertFalse(variants("int xValue = p->x; int n = p->x;"))

    def test_handle_helper_and_serial(self):
        source = """// UTF-8 α
typedef unsigned short u16;
namespace {
static unsigned lookup(unsigned h) {
    if (h == ~0u) return 0;
    return u16(h) + (h >> 16);
}
}
// @decomp va=0x140001000 symbol=Test
extern "C" unsigned Test(unsigned value) { return lookup(value); }
"""
        edits = list(ast_perm.handle_edits(source))
        self.assertEqual(len(edits), 12)
        self.assertEqual(len({name for name, _ in edits}), 12)
        results = [variant for _, variant in edits]
        prefix = '#include "tier0/index_bits.h"\n'
        self.assertIn(prefix + source.replace("h >>", "IndexOps::ThroughCarry(h) >>"), results)
        self.assertIn(prefix + source.replace("h ==", "IndexOps::ThroughSimd(h) ==")
                      .replace("u16(h)", "u16(IndexOps::ThroughSimd(h))"), results)
        for replacement in ["int h", "unsigned long long h", "volatile unsigned h"]:
            self.assertFalse(list(ast_perm.handle_edits(source.replace("unsigned h", replacement))))
        self.assertFalse(list(ast_perm.handle_edits(source.replace("h >> 16", "h >> 8"))))
        self.assertFalse(list(ast_perm.handle_edits(source.replace("static unsigned", "extern unsigned")
                                                   .replace("namespace {", "namespace External {")
                                                   .replace("return lookup", "return External::lookup"))))

    def test_pointer_call_arguments(self):
        source = """// UTF-8 α
#include <stddef.h>
struct S { int* slot; };
static_assert(offsetof(S, slot) == 0, "slot offset");
void consume(int, int*, int*);
// @decomp va=0x140001000 symbol=Test
extern "C" void Test(S* p, int n)
{
    consume(n, &n, p->slot);
}
"""
        edits = list(ast_perm.call_edits(source))
        self.assertEqual(len(edits), 6)
        self.assertEqual(len({name for name, _ in edits}), 6)
        for op in ("ThroughSimd", "ThroughCarry"):
            prefix = "PointerOps::" + op
            for a, b in (("&n", prefix + "(p->slot)"), (prefix + "(&n)", "p->slot"),
                         (prefix + "(&n)", prefix + "(p->slot)")):
                self.assertIn('#include "tier0/pointer_bits.h"\n' +
                              source.replace("&n, p->slot", a + ", " + b), [s for _, s in edits])

    def test_skip_references_variadic_tail_and_side_effects(self):
        source = """int* get();
void consume(int*&, int*, int*, ...);
// @decomp va=0x140001000 symbol=Test
extern "C" void Test(int* p)
{
    consume(p, get(), p + 1, p);
}
"""
        self.assertFalse(list(ast_perm.call_edits(source)))
        self.assertFalse(list(ast_perm.call_edits(source.replace("get(),", "missing(),"))))

    def test_table_base_in_helpers_and_target(self):
        source = """// UTF-8 α
namespace Client { extern const int slot[]; }
extern int table[128];
static int lookup(unsigned i) { return Client::slot[i]; }
int unrelated(unsigned i) { return table[i]; }
// @decomp va=0x140001000 symbol=Test
extern "C" int Test(unsigned i) { return lookup(i) + table[i]; }
"""
        codes = [s for _, s in ast_perm.table_edits(source)]
        self.assertEqual(len(codes), 4)
        for method in ("ThroughCarry", "ThroughSimd"):
            for table in ("Client::slot", "table"):
                expr = f"PointerOps::{method}({table})[i]"
                code, = [s for s in codes if expr in s]
                self.assertIn("int unrelated(unsigned i) { return table[i]; }", code)
                start = source.rindex(table + "[i]")
                expected = source[:start] + expr + source[start + len(table) + 3:]
                self.assertEqual(code, '#include "tier0/pointer_bits.h"\n' + expected)

    def test_skip_locals_macros_and_table_members(self):
        source = """struct S { int slot[4]; };
extern int table[4];
#define ALIAS table
// @decomp va=0x140001000 symbol=Test
extern "C" int Test(S* s, int* data, int i)
{
    int local[4] = {};
    return local[i] + data[i] + s->slot[i] + ALIAS[i];
}
"""
        self.assertFalse(list(ast_perm.table_edits(source)))

    def test_pointer_field_uses(self):
        source = """// UTF-8 α
struct Item { int value; };
struct Table { Item* next; int* volatile slots; int fixed[2]; };
// @decomp va=0x140001000 symbol=Test
extern "C" int Test(Table* p, int i)
{
    if (i) return p->slots[i] + p->next->value;
    return p->fixed[0];
}
"""
        edits = list(ast_perm.field_edits(source))
        self.assertEqual(len(edits), 6)
        self.assertEqual(len({name for name, _ in edits}), 6)
        for field in ("slots", "next", "fixed"):
            for method in ("ThroughCarry", "ThroughSimd"):
                expr = f"PointerOps::{method}(p->{field})"
                code, = [s for _, s in edits if expr in s]
                self.assertEqual(code, '#include "tier0/pointer_bits.h"\n' +
                                 source.replace("p->" + field, expr))

    def test_pointer_field_boundaries(self):
        source = """struct Table { int* slots; int x; };
Table* get();
int ignored(Table* p) { return p->slots[0]; }
// @decomp va=0x140001000 symbol=Test
extern "C" int Test(Table* p)
{
    // p->slots[0]
    int* saved = p->slots;
    return saved[p->x] + get()->slots[1];
}
"""
        self.assertFalse(list(ast_perm.field_edits(source)))
        self.assertFalse(list(ast_perm.field_edits(source.replace("saved[p->x]", "p->missing[0]"))))

    def test_wide_index(self):
        code = """typedef long long ptrdiff_t;
// @decomp va=0x140001000 symbol=Test
extern "C" int Test(int* values, int n)
{
    const int i = n;
    if (n)
        return values[i];
    else
        return values[i] + 1;
}
"""
        (_, result), = ast_perm.index_edits(code)
        self.assertIn("const ptrdiff_t iWide = static_cast<ptrdiff_t>(i);", result)
        self.assertEqual(result.count("values[iWide]"), 2)
        for declaration in ("int", "const volatile int", "const long long", "int&"):
            self.assertFalse(list(ast_perm.index_edits(code.replace("const int i", declaration + " i"))))
        self.assertFalse(list(ast_perm.index_edits(code.replace("values[i]", "values[n]", 1))))
