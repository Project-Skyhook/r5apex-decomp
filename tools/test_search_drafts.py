"""Shared queue scheduling and independent recheck invariants."""
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch

import auto_perm as ap
import body_batch as bb
import search_drafts as queue


class ArgumentLifetimeTests(unittest.TestCase):
    annotation = "// @decomp va=0x100001000 symbol=Read status=wip\n"

    def test_modes_combine_without_duplicate_baselines(self):
        source = self.annotation + 'extern "C" int Read(int i, const int* p) { return p[i]; }\n'
        edits = list(queue.variants(source, ["capture", "inline", "capture"]))
        self.assertEqual([tag for tag, _ in edits],
                         ["baseline", "capture_ref", "capture_value", "inline_body", "inline_reverse"])
        for _, text in edits:
            self.assertEqual(text.count(self.annotation), 1)
            self.assertEqual(text.count("return p[i];"), 1)

    def test_address_sensitive_locals_are_skipped(self):
        source = self.annotation + "int Read(int i) { static int n; return n += i; }\n"
        self.assertEqual(list(queue.variants(source, ["capture", "inline"])), [("baseline", source)])


class TransferTests(unittest.TestCase):
    def variants(self, body):
        return [code for _, code in ap.simplify_transfers("void f() {\n" + body + "\n}")]

    def test_simplify_zero_carry_and_round_trip(self):
        rows = self.variants("unsigned i; _addcarry_u32(0, 0, 0, &i);\n"
                             "int n = _mm_cvtsi128_si32(_mm_cvtsi32_si128(i));")
        self.assertEqual(len(rows), 3)
        self.assertIn("i = static_cast<unsigned>(0);", rows[-1])
        self.assertIn("int n = static_cast<int>(i);", rows[-1])

    def test_keep_carry_consumers_and_nonzero_inputs(self):
        for expr in ("return _addcarry_u32(0, x, 0, &n);", "b = _addcarry_u32(0, x, 0, &n);",
                     "_addcarry_u32(1, x, 0, &n);", "_addcarry_u64(0, x, 5, &m);",
                     "_mm_cvtsi128_si32(_mm_cvtsi64_si128(n));"):
            with self.subTest(expr=expr):
                self.assertEqual(self.variants(expr), [])

    def test_helper_preserves_by_value_result(self):
        rows = self.variants("use(PointerOps::ThroughCarry(table));")
        self.assertEqual(len(rows), 1)
        self.assertIn("static_cast<decltype(PointerOps::ThroughCarry(table))>(table)", rows[0])
        self.assertEqual(self.variants("use(IndexOps::ThroughCarry(i++));"), [])

    def test_skip_literals_comments_and_macros(self):
        body = ('// PointerOps::ThroughCarry(p)\nconst char* text = "IndexOps::ThroughSimd(n)";\n'
                '#if 0\n_addcarry_u64(0, x, 0, &n);\n#endif\n'
                '/* _mm_cvtsi128_si32(_mm_cvtsi32_si128(n)) */')
        self.assertEqual(self.variants(body), [])
        self.assertEqual(self.variants("#define ThroughSimd(x) x\nuse(IndexOps::ThroughSimd(i));"), [])

    def test_overlap_is_never_spliced_twice(self):
        rows = self.variants("x = _mm_cvtsi128_si32(_mm_cvtsi32_si128(IndexOps::ThroughCarry(i)));")
        self.assertEqual(len(rows), 2)
        for text in rows:
            self.assertEqual(text.count("("), text.count(")"))


class GuardedLoopTests(unittest.TestCase):
    def variants(self, body, header="int i = 0; i < list->size; ++i"):
        src = ('// @decomp va=0x140001000 symbol=Visit status=wip\n'
               'void Visit(List* list)\n{\n    for (' + header + ')\n    {\n'
               + body + '\n    }\n}\n')
        return [text for _, text in queue.MODES["loops"](src)]

    def test_dynamic_bound_and_body_scope(self):
        body = '        Guard hold(list);\n        if (list->done) { break; }'
        result, = self.variants(body)
        self.assertIn('if (i < list->size)', result)
        self.assertIn('while (i < list->size);', result)
        self.assertIn(body + '\n    }', result)
        self.assertLess(result.index(body), result.index('++i;'))
        self.assertEqual(result.count('++i'), 1)

    def test_unsupported_headers_and_control_flow(self):
        for header in ('int i = 1; i < n; ++i', 'int i = 0; i < GetSize(); ++i',
                       'int i = 0; i < n; ++j', 'int i = 0; i < n; i += 2'):
            self.assertEqual(self.variants('        Visit(i);', header), [])
        for body in ('continue;', 'goto next;', 'next: Visit(i);', 'if (i) { continue; }'):
            self.assertEqual(self.variants(body), [])

    def test_comments_and_literals_are_not_flow(self):
        result, = self.variants('        Log("} continue"); // {', 's32 j = 0; j < count; j++')
        self.assertIn('j++;', result)
        self.assertIn('Log("} continue"); // {', result)


class QueueTests(unittest.TestCase):
    def setUp(self):
        self.root = Path(self.enterContext(tempfile.TemporaryDirectory()))
        self.groups = []
        for k in (1, 4):
            va = 0x140001000 * k
            source = (f'// @decomp va={va:#x} symbol=Find status=wip\n'
                      'extern "C" int Find(int x) { return x + 1; }\n')
            search = SimpleNamespace(
                directives=ap.vm.parse_source_directives(source)[3], targets={va: bytes([k])},
                cl="cl", flags=["/O2"], includes=[], env={}, raw=b"", base=0, sections={},
                score_symbols=Mock(return_value={"exact": True}), evaluate=Mock(return_value={"exact": False}))
            tasks = [(f"v{i}", source.replace("+ 1", f"+ {i}"), self.root) for i in range(6)]
            self.groups.append((search, tasks))

    def test_same_symbols_are_ranked_per_address(self):
        def symbols(path):
            return {f"AutoPermBatch_{i}": dict(bytes=bytes([i]), reloc_mask=b"\0", relocs=[])
                    for i in range(1, 6)}

        with patch.object(bb, "_compile_sources", return_value=[True, True]) as compile_group, \
             patch.object(bb.vm, "parse_coff_obj", side_effect=symbols):
            ids = bb.shortlist_many(self.groups, ap._select_argument_definition,
                                    jobs=1, batch_size=10, keep=1)
        self.assertEqual(ids, [[0, 1, 2], [0, 1, 4]])
        compile_group.assert_called_once()
        self.assertEqual(len(set(compile_group.call_args.args[1])), 2)

    def test_changed_flags_and_environment_split_processes(self):
        for field, value in (("flags", ["/Os"]), ("env", {"INCLUDE": "different"}),
                             ("includes", ["one"]), ("cl", "another")):
            search = self.groups[1][0]
            with self.subTest(field=field), patch.object(search, field, value), \
                 patch.object(bb, "_compile_sources", return_value=[False]) as compile_group:
                ids = bb.shortlist_many(self.groups, ap._select_argument_definition,
                                        jobs=1, batch_size=10, keep=1)
                self.assertEqual(compile_group.call_count, 2)
                self.assertEqual(ids, [list(range(6)), list(range(6))])

    def test_failed_process_retries_each_input(self):
        paths = [self.root / "one.cpp", self.root / "two.cpp"]
        with patch.object(bb.vm, "portable_include", return_value=None), \
             patch.object(bb.subprocess, "run", return_value=SimpleNamespace(returncode=1)), \
             patch.object(bb.vm, "compile_unit", side_effect=[(True, ""), (False, "")]) as single:
            self.assertEqual(bb._compile_sources(self.groups[0][0], paths, ("/c",)), [True, False])
        self.assertEqual(single.call_count, 2)

    def test_recheck_wins_and_keep_result_order(self):
        with patch.object(bb, "_compile_sources", return_value=[True, True]), \
             patch.object(bb.vm, "parse_coff_obj", return_value={}):
            rows = bb.evaluate_many(self.groups, [[3], [4]], self.root, jobs=1)
        self.assertEqual([group[0]["name"] for group in rows], ["v3", "v4"])
        for group, (search, _) in zip(rows, self.groups):
            self.assertFalse(group[0]["exact"])
            search.evaluate.assert_called_once()

    def test_linked_tasks_are_always_independent(self):
        search, tasks = self.groups[0]
        tasks[2] = ("linked", "// @decomp-ltcg\n" + tasks[2][1], self.root)
        with patch.object(bb, "_compile_sources") as compile_group:
            rows = bb.evaluate_many([(search, tasks)], [[2]], self.root, jobs=1)
        compile_group.assert_not_called()
        search.evaluate.assert_called_once()
        self.assertEqual(rows[0][0]["name"], "linked")

    def test_limit_inputs_to_wip_and_deduplicate(self):
        path = self.root / "a.cpp"
        path.touch()
        self.assertEqual(list(queue.queue_paths(self.root, ["", "a.cpp", "./a.cpp"])), [path.resolve()])
        with self.assertRaises(ValueError):
            list(queue.queue_paths(self.root, ["../b.cpp"]))

    def test_baseline_is_always_first(self):
        code = self.groups[0][1][0][1]
        variants = list(queue.variants(code, queue.MODES))
        self.assertEqual(variants[0], ("baseline", code))
        self.assertEqual(len(variants), len({text for _, text in variants}))

    def test_zero_constructors_only_change_the_selected_body(self):
        prefix = 'auto other() { return _mm_setzero_ps(); }\n'
        src = prefix + self.groups[0][1][1][1].replace(
            "x + 1", "_mm_add_ss(_mm_setzero_ps(), _mm_set_ss(0.f))")
        rows = list(queue.variants(src, ["zeros"]))
        self.assertEqual(len(rows), 4)
        self.assertEqual(rows[0], ("baseline", src))
        self.assertTrue(all(text.startswith(prefix) for _, text in rows))
        self.assertIn("_mm_add_ss(_mm_set_ss(0.0f), _mm_setzero_ps())", rows[-1][1])

    def test_zero_constructor_preserves_literals_comments_and_negative_zero(self):
        for expr in ('"_mm_setzero_ps()"', '_mm_set_ss(-0.0f)', '_mm_set_ss(0.01f)',
                     '/* _mm_setzero_ps() */ x', '_mm_set_ss(/* zero */ 0.f)',
                     'obj._mm_setzero_ps()', 'my_mm_setzero_ps()', '_mm_set_ss(x)'):
            src = self.groups[0][1][1][1].replace("x + 1", expr)
            self.assertEqual(list(queue.variants(src, ["zeros"])), [("baseline", src)])

    def test_scalar_lane_combinations_stay_in_one_body(self):
        prefix = "auto helper() { return _mm_set_ss(v); }\n"
        expr = "_mm_add_ss(_mm_load_ss(&v.x), _mm_set_ss(x)) + _mm_set_ss(f(y))"
        src = prefix + self.groups[0][1][1][1].replace("x + 1", expr)
        rows = list(queue.variants(src, ["lanes"]))
        self.assertEqual(len(rows), 8)
        self.assertTrue(all(text.startswith(prefix) and text.count("f(y)") == 1 for _, text in rows))
        combined = next(text for _, text in rows if text.count("_mm_move_ss") == 3)
        self.assertIn("_mm_move_ss(_mm_setzero_ps(), _mm_load_ss(&v.x))", combined)
        self.assertEqual(list(queue.variants(combined, ["lanes"])), [("baseline", combined)])

    def test_packed_integer_lanes_keep_bits_until_conversion(self):
        expr = "_mm_cvtepi32_ps(_mm_cvtsi32_si128(x))"
        src = self.groups[0][1][1][1].replace("x + 1", expr)
        rows = list(queue.variants(src, ["lanes"]))
        self.assertEqual(len(rows), 2)
        new = rows[1][1]
        self.assertIn("_mm_cvtepi32_ps(_mm_castps_si128(_mm_move_ss(_mm_setzero_ps(), "
                      "_mm_castsi128_ps(_mm_cvtsi32_si128(x)))))", new)
        self.assertEqual(list(queue.variants(new, ["lanes"])), [("baseline", new)])
        for other in ("_mm_cvtepi32_ps(x)", "_mm_cvtsi32_si128(x)", "obj." + expr,
                      "_mm_cvtepi32_ps(/* keep */ _mm_cvtsi32_si128(x))"):
            unchanged = src.replace(expr, other)
            self.assertEqual(list(queue.variants(unchanged, ["lanes"])), [("baseline", unchanged)])

    def test_scalar_lanes_skip_noncode_and_unrelated_calls(self):
        for expr in ('"_mm_set_ss(x)"', 'obj._mm_set_ss(x)', 'my_mm_load_ss(&x)',
                     '/* _mm_load_ss(&x) */ x', '_mm_set_ss(/* v */ x)',
                     '\n#define LOAD(v) _mm_set_ss(v)\n x', '_mm_set_ps(x, y, z, w)'):
            src = self.groups[0][1][1][1].replace("x + 1", expr)
            self.assertEqual(list(queue.variants(src, ["lanes"])), [("baseline", src)])

    def test_direct_receivers_keep_other_pointer_uses(self):
        src = self.groups[0][1][1][1].replace("int x", "Node* p").replace(
            "x + 1", "PointerOps::ThroughSimd(p)->a + PointerOps::ThroughCarry(p)->b")
        suffix = "\nvoid other(Node* p) { PointerOps::ThroughCarry(p)->Update(); }\n"
        rows = list(queue.variants(src + suffix, ["direct"]))
        self.assertEqual(len(rows), 4)
        self.assertIn("return p->a + p->b;", rows[-1][1])
        self.assertTrue(all(code.endswith(suffix) for _, code in rows))
        for expr in ("PointerOps::ThroughSimd(p)", "Other::PointerOps::ThroughCarry(p)->b",
                     "PointerOps::ThroughCarry(*p)->b", "PointerOps::ThroughCarry(/*p*/p)->b",
                     "/* PointerOps::ThroughCarry(p)->b */ 0", '"PointerOps::ThroughSimd(p)->a"'):
            code = self.groups[0][1][1][1].replace("x + 1", expr)
            self.assertEqual(list(queue.variants(code, ["direct"])), [("baseline", code)])

    def test_read_barriers_are_scoped_and_do_not_split_conditional_bodies(self):
        src = """// @decomp va=0x140001000 symbol=Store
extern "C" int Store(Node* p) {
    if (p->mode)
        p->x = 4;
    p->field = 2;
    p->items[0] |= 4;
    return p->result;
}
"""
        rows = list(queue.variants(src, ["store-reads"]))
        self.assertEqual(len(rows), 4)
        self.assertEqual(rows[-1][1].count("_ReadBarrier();"), 2)
        self.assertTrue(all("p->x = 4;\n    p->field" in text for _, text in rows))
        self.assertTrue(rows[-1][1].startswith("#include <intrin.h>\n"))
        self.assertFalse(list(ap.ordered_reads(rows[-1][1])))
        self.assertFalse(list(ap.ordered_reads("#define _ReadBarrier() foo()\n" + src)))

    def test_typed_modes_share_one_parse_per_draft(self):
        source = self.groups[0][1][1][1].replace("x + 1", "table[x] + (x >> 16)")
        modes = ["calls", "tables", "handles"]
        with patch.object(queue.ast_perm, "parse_functions", return_value=()) as parse:
            self.assertEqual(list(queue.variants(source, iter(modes))), [("baseline", source)])
            parse.assert_called_once_with(source.encode())
            # Even unchanged text must see a new parse when a header changes.
            list(queue.variants(source, modes))
            self.assertEqual(parse.call_count, 2)

    def test_no_parse_when_prefilters_reject_every_site(self):
        source = self.groups[0][1][0][1]
        with patch.object(queue.ast_perm, "parse_functions") as parse:
            list(queue.variants(source, ["ast", "tables", "wide", "fields", "handles"]))
            parse.assert_not_called()

    def test_preparation_keeps_input_order_and_rejects_ineligible_drafts_before_submit(self):
        folder = self.root / "build/wip"
        folder.mkdir(parents=True)
        src = self.groups[0][1][1][1].replace("x + 1", "_mm_setzero_ps()")
        other = self.groups[1][1][1][1]
        paths = []
        for i, text in enumerate([src, other, src + other, "// @decomp-ltcg\n" + src,
                                  src.replace("_mm_setzero_ps()", "x")]):
            path = folder / f"f{i}.cpp"
            path.write_text(text)
            paths.append(path)
        ctx = SimpleNamespace(sizes={0x140001000: 32, 0x500004000: 32})
        args = SimpleNamespace(mode=["zeros"], max_size=64, linked=False)
        def prepare(pool):
            return list(queue._prepare(paths, {0x500004000}, ctx, args, pool))
        with patch.object(ap, "ROOT", self.root):
            serial = prepare(None)
            with queue.ProcessPoolExecutor(max_workers=2) as pool:
                with patch.object(pool, "submit", wraps=pool.submit) as submit:
                    self.assertEqual(prepare(pool), serial)
                    self.assertEqual(submit.call_count, 2)
        self.assertEqual([row[0] for row in serial], paths)
        self.assertEqual([row[1].get("skipped") for row in serial],
                         [None, "Already claimed, unknown, or out of size range",
                          "Expected a single function", "LTCG requires --linked", "No eligible edits"])
        self.assertEqual([key for key, _ in serial[0][2]][0], "baseline")

    def test_address_counts_are_unique_across_alternates_and_rounds(self):
        def attempt(va, start, end, number=1):
            return dict(va=va, baseline=start, pct=end, candidate="x", exact=end == 100, round=number)
        rows = [attempt(1, 80, 88), attempt(1, 90, 90), attempt(2, 50, 78), attempt(2, 78, 89, 2),
                attempt(3, 90, 100), attempt(3, 95, 100), attempt(4, 80, 94), attempt(4, 94, 100, 2),
                dict(va=5, skipped="Baseline failed"), attempt(6, 80, 85)]
        self.assertEqual(queue.address_totals(rows, {6: 95}),
                         dict(scored_addresses=5, improved_nonexact_addresses=1, exact_candidate_addresses=2))
        self.assertEqual(queue.address_totals(rows, {})["improved_nonexact_addresses"], 2)

    def test_retry_only_best_unsolved_improvements_above_floor(self):
        def result(va, start, end, name):
            return dict(va=va, baseline=start, pct=end, exact=end == 100, candidate=name)
        rows = [result(1, 65, 78, "a"), result(1, 68, 92, "b"), result(2, 67, 99, "c"),
                result(2, 68, 100, "d"), result(3, 20, 62, "e"), result(4, 78, 89, "f"),
                dict(va=4, baseline=90, pct=90, exact=False), dict(skipped="No eligible edits")]
        self.assertEqual(queue.improved_paths(rows, self.root, 72), [self.root / "b"])
        self.assertEqual(queue.improved_paths(rows, self.root, 93), [])
