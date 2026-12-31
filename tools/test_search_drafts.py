"""Shared queue scheduling and independent recheck invariants."""
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch

import auto_perm as ap
import body_batch as bb
import search_drafts as queue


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

    def test_typed_modes_share_one_parse_per_draft(self):
        source = self.groups[0][1][0][1].replace("x + 1", "table[x] + (x >> 16)")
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

    def test_retry_only_best_unsolved_improvements_above_floor(self):
        def result(va, start, end, name):
            return dict(va=va, baseline=start, pct=end, exact=end == 100, candidate=name)
        rows = [result(1, 65, 78, "a"), result(1, 68, 92, "b"), result(2, 67, 99, "c"),
                result(2, 68, 100, "d"), result(3, 20, 62, "e"), result(4, 78, 89, "f"),
                dict(va=4, baseline=90, pct=90, exact=False), dict(skipped="No eligible edits")]
        self.assertEqual(queue.improved_paths(rows, self.root, 72), [self.root / "b"])
        self.assertEqual(queue.improved_paths(rows, self.root, 93), [])
