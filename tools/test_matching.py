"""Integration checks for the matching and promotion tools. Run with Python from the repository root."""

import difflib
import hashlib
import io
import json
import struct
import subprocess
import sys
import tempfile
import unittest
from types import SimpleNamespace
from pathlib import Path
from unittest.mock import patch

import check_data_refs
import deferred_work
import datamap_cleanup
import find_src_clones
import audit_linked_refs
import export_dashboard_data
import pefile
import phase2_worker_metrics as workers
import verify_match as vm
from auto_perm import materialize_locals, store_orders
from audit_relocs import _literal_bytes, audit_object_path, named_function_address
from check_data_refs import (conflicting_base, expected_address, is_local_label, local_label_target,
                             reference_address, thread_epoch_offset)
from extract_functions import confirmed_import_jumps, confirmed_operand_sites, join_epilogue_returns
from find_easy_unmatched import repeated_windows
from find_emitted_matches import candidates
from find_src_clones import instruction_bag
from find_shared_blocks import choose_sources, coverage, shape
from phase2_checkpoint import check_all_references, check_merges, check_new_references, sdk_delta
from phase2_metrics import hint_usage, source_delta
from rank_draft_edits import current_drafts, edit_cost
from registration_arrays import RegistrationArray, load_arrays
from static_guards import RUNTIME_TARGETS, guard_targets, linked_guard_targets, load_guards
from script_cleanup import BindingAudit, REGISTRATIONS, relocate_cleanup, static_bindings
from ida_hint import validate_target
from wip_dashboard import cache_keys


class MatchingTools(unittest.TestCase):
    def test_preflight_reports_incomplete_journal_before_archiving(self):
        import sqlite3

        with (
            tempfile.TemporaryDirectory() as folder,
            patch.multiple(deferred_work, WORK=(work := Path(folder)),
                           INDEX=(index := work / "history.sqlite3")),
        ):
            journal = work / "client.jsonl"
            draft = work / "draft.cpp"
            entry = dict(va="0x140001000", file=str(draft), pct=97.5, attempts=2, seconds=3,
                         cause="register allocation", diffs=["+0x14"], flags=[], techniques=[],
                         dependencies=[], related=[])
            draft.write_text("void draft() {}")
            invalid_rows = ("{", json.dumps({"va": entry["va"]}),
                            json.dumps(dict(entry, va="invalid")),
                            json.dumps(dict(entry, file=None)),
                            json.dumps(dict(entry, pct={})))
            for invalid in invalid_rows:
                journal.write_text(json.dumps(entry) + "\n" + invalid)
                with self.subTest(invalid=invalid), self.assertRaisesRegex(ValueError, r"client\.jsonl:2"):
                    deferred_work.check_journals()
            journal.write_text(json.dumps(entry))
            wins = work / "client-wins.jsonl"
            wins.write_text(json.dumps({"va": entry["va"]}))
            with self.assertRaisesRegex(ValueError, r"client-wins\.jsonl:1 missing techniques"):
                deferred_work.check_journals()
            wins.write_text(json.dumps({"va": entry["va"], "techniques": ["test"]}))
            deferred_work.check_journals()
            self.assertFalse(index.exists())

            db = sqlite3.connect(index)
            try:
                with db:
                    deferred_work.ingest(db, set())
            finally:
                db.close()
            draft.unlink()
            deferred_work.check_journals()
            journal.write_text(json.dumps(entry) + "\n" + json.dumps(dict(entry, attempts=3)))
            with self.assertRaisesRegex(ValueError, r"client\.jsonl:2 unreadable draft"):
                deferred_work.check_journals()

    def test_retry_list_recovers_original_content_without_overwriting_drafts(self):
        import sqlite3
        from contextlib import closing

        with tempfile.TemporaryDirectory() as folder, closing(sqlite3.connect(":memory:")) as db:
            work = Path(folder) / "phase2"
            work.mkdir()
            root = Path(folder) / "wip"
            root.mkdir()
            live = root / "live.cpp"
            live.write_bytes(b"new")
            missing = root / "missing.cpp"
            old = deferred_work.digest(b"old")
            current = deferred_work.digest(b"new")
            with patch.object(deferred_work, "WORK", work):
                deferred_work.ingest(db, set())
                db.execute("INSERT INTO snapshots VALUES (?,?)", (old, b"old"))
                rows = [dict(va="0x140001000", file=str(live), snapshot=old),
                        dict(va="0x140002000", file=str(live), snapshot=current),
                        dict(va="0x140003000", file=str(missing), snapshot=old)]
                for _ in range(2):
                    paths = deferred_work.export_retry_list(db, rows).read_text().splitlines()
                    self.assertEqual(paths, [f"archived_retries/{old}.cpp", "live.cpp"])
                    self.assertEqual([(root / path).read_bytes() for path in paths], [b"old", b"new"])
                    self.assertFalse(missing.exists())
                (root / paths[0]).write_bytes(b"user change")
                with self.assertRaisesRegex(ValueError, "edited"):
                    deferred_work.export_retry_list(db, rows)
                self.assertEqual((root / paths[0]).read_bytes(), b"user change")
                db.execute("DELETE FROM snapshots")
                with self.assertRaisesRegex(ValueError, "corrupt snapshot"):
                    deferred_work.export_retry_list(db, rows)

    def test_retry_queue_indexes_wins_and_checks_each_current_header_once(self):
        import sqlite3
        from contextlib import closing

        first, second = "0x140001000", "0x140002000"
        fresh, old, unverified, unrelated = ("0x140003000", "0x140004000", "0x140005000", "0x140006000")
        delayed = "0x140007000"
        with tempfile.TemporaryDirectory() as folder, closing(sqlite3.connect(":memory:")) as db:
            work = Path(folder)
            header = work / "draft.h"
            header.write_bytes(b"current")
            current = deferred_work.digest(b"current")
            previous = deferred_work.digest(b"previous")
            catalog = work / "functions.json"
            catalog.write_text(json.dumps({"functions": [
                {"va": va, "size": 100, "status": "unmatched"} for va in (first, second)
            ]}))

            def resolve(path):
                return catalog if path == "config/functions.json" else Path(path)

            def attempt(va, at, pct, header_digest, snapshot):
                payload = dict(file="draft.cpp", pct=pct, cause="register allocation",
                               related=[], dependencies=[])
                return (snapshot, "client", va, 0, pct, at, 3, json.dumps(payload), snapshot,
                        json.dumps({str(header): header_digest}))

            with patch.multiple(deferred_work, WORK=work, Path=resolve):
                deferred_work.ingest(db, set())
                db.executemany("INSERT INTO events VALUES (?,?,?,?,?,?,?,?,?,?)", [
                    attempt(first, 10, 99, current, "best"),
                    attempt(first, 20, 85, previous, "latest"),
                    attempt(second, 20, 96, current, "other"),
                ])
                for va, at, techniques in [
                    (fresh, 21, ["REGISTER allocation", "register"]),
                    (old, 5, ["register allocation"]),
                    (unverified, 22, ["register allocation"]),
                    (unrelated, 23, ["alignment"]),
                    (delayed, 5, ["register allocation"]),
                ]:
                    payload = json.dumps(dict(va=va, techniques=techniques))
                    db.execute("INSERT INTO events VALUES (?,?,?,?,?,?,?,?,?,?)",
                               (va, "client", va, 1, 100, at, 3, payload, None, "{}"))
                db.executemany("INSERT INTO matched VALUES (?,?)",
                               [(fresh, 1), (old, 20), (unverified, 22), (delayed, 22)])
                verified = {fresh, old, unrelated, delayed}
                with patch.object(Path, "read_bytes", autospec=True, side_effect=Path.read_bytes) as read:
                    queue = deferred_work.retry_queue(db, verified)
                    read.assert_called_once_with(header)
                technique = f"technique from {fresh}"
                delayed_technique = f"technique from {delayed}"
                self.assertEqual([(row["va"], row["snapshot"], row["reasons"]) for row in queue], [
                    (first, "best", [f"changed {header}", technique, delayed_technique]),
                    (second, "other", [technique, delayed_technique]),
                ])
                header.write_bytes(b"previous")
                queue = deferred_work.retry_queue(db, verified)
                self.assertEqual([row["va"] for row in queue if row["dependency_changed"]], [second])

    def test_retry_limit_counts_every_worker_and_keeps_best_snapshot(self):
        import sqlite3
        from contextlib import closing

        first, second, unknown = "0x140001000", "0x140002000", "0x140003000"
        with tempfile.TemporaryDirectory() as folder, closing(sqlite3.connect(":memory:")) as db:
            work = Path(folder)
            catalog = work / "functions.json"
            catalog.write_text(json.dumps({"functions": [
                dict(va=va, size=128, status="unmatched") for va in (first, second, unknown)
            ]}))

            def resolve(path):
                return catalog if path == "config/functions.json" else Path(path)

            with patch.multiple(deferred_work, WORK=work, Path=resolve):
                deferred_work.ingest(db, set())
                for va, worker, pct, count in [
                    (first, "one", 90, 10), (first, "two", 80, 4.0),
                    (second, "one", 95, 14), (second, "two", 85, 1),
                    (unknown, "one", 92, None), (unknown, "two", 87, 1),
                ]:
                    row = dict(file="draft.cpp", pct=pct, related=[], dependencies=[],
                               cause="layout", attempts=count)
                    snapshot = va + worker
                    db.execute("INSERT INTO events VALUES (?,?,?,?,?,?,?,?,?,?)",
                               (snapshot, worker, va, 0, pct, 1, 0, json.dumps(row), snapshot, "{}"))
                verified = {hex(n) for n in range(250)}
                queue = deferred_work.retry_queue(db, verified, max_attempts=14)
                self.assertEqual([(r["va"], r["attempts"], r["snapshot"]) for r in queue],
                                 [(first, 14, first + "one")])
                self.assertEqual(json.loads((work / "retries.json").read_text()), queue)
                self.assertEqual(deferred_work.retry_queue(db, verified, max_attempts=0), [])
                all_rows = deferred_work.retry_queue(db, verified)
                self.assertEqual({r["va"]: r["attempts"] for r in all_rows},
                                 {first: 14, second: 15, unknown: None})

    def test_stack_cookie_targets(self):
        binary = vm.ROOT / vm.load_config()["binary_path"]
        if not binary.is_file():
            self.skipTest("Requires the target binary")
        address = RUNTIME_TARGETS["__security_check_cookie"]
        with pefile.PE(str(binary), fast_load=True) as pe:
            pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_LOAD_CONFIG"]])
            cookie = pe.DIRECTORY_ENTRY_LOAD_CONFIG.struct.SecurityCookie
            body = pe.get_data(address - pe.OPTIONAL_HEADER.ImageBase, 7)
        self.assertEqual(cookie, RUNTIME_TARGETS["__security_cookie"])
        # The runtime check starts by comparing RCX with the configured cookie.
        self.assertEqual(body[:3], b"\x48\x3b\x0d")
        self.assertEqual(address + 7 + struct.unpack_from("<i", body, 3)[0], cookie)

    def test_numeric_and_stdio_targets(self):
        binary = vm.ROOT / vm.load_config()["binary_path"]
        if not binary.is_file():
            self.skipTest("Requires the target binary")
        # Pin the reviewed bodies, including their calls and data displacements.
        functions = {
            "floorf": (130, "4f40802f564559eb12e8e2b60db228bc4f9c663344f706f4876b3576b86db402"),
            "ceilf": (141, "0a447a64657f4df06c3a0f4ac68dadd64501529cadf1cf0867b48383e905e215"),
            "fread": (29, "35d2eb429a6164ef1876aeed55ed10bda7f910bba21001a13522bf330b9c5dab"),
            "strtok": (46, "067ba2b29ec6f9e8468d5a1bfea0a596d005bb52d8656ddde8c86cf6e59cd84b"),
            "fopen": (11, "f8f23e0ae8514db537a042be6d41fc8f75f0fc551eac7e9595b49ecd09d23072"),
            "strncat": (405, "c7faaa2d9695f21f1a86a2848bbeb979272e81fa82912dcdd7713415fcb8a14c"),
            "atoi": (42, "7339d1c8eb527dd3b5474b58a1ca3f65dd88ac8f002021e86a8960dda4350f01"),
            "atof": (7, "01d71782b27b3360784c8f4db9891f16e7efc8bf9b94bbad7b5496ebb502fb84"),
            "wcsncpy": (72, "bbf8f8fb957409fad4577f3a2ccf75a3ddba4d4925bfbbd5767f16d4280a9d2c"),
            "__acrt_iob_func": (17, "b574f39568497c81d63b644c2713c6d4c966f525173266c6f6c483657514a815"),
            "__local_stdio_printf_options": (8, "1d3df289f9a515a58eaa5afdd67620b0e9d030e69b6594e7624c9f650da3d397"),
            "__stdio_common_vsprintf": (563, "994dfb5b8b2cf19b480fa65a528415b4fb1a5b4d6a1d5994b6237be68f152361"),
        }
        with pefile.PE(str(binary), fast_load=True) as pe:
            for name, (length, digest) in functions.items():
                with self.subTest(name=name):
                    body = pe.get_data(RUNTIME_TARGETS[name] - pe.OPTIONAL_HEADER.ImageBase, length)
                    self.assertEqual(hashlib.sha256(body).hexdigest(), digest)

    def test_sized_delete_forwarder(self):
        binary = vm.ROOT / vm.load_config()["binary_path"]
        if not binary.is_file():
            self.skipTest("Requires the target binary")
        address = RUNTIME_TARGETS["??3@YAXPEAX_K@Z"]
        self.assertEqual(address, RUNTIME_TARGETS["operator_delete_sized"])
        with pefile.PE(str(binary), fast_load=True) as pe:
            body = pe.get_data(address - pe.OPTIONAL_HEADER.ImageBase, 5)
        self.assertEqual(body, b"\xe9" + struct.pack("<i", 0x1402B01C0 - address - 5))

    def test_sdk_matches_keep_game_denominator(self):
        with tempfile.TemporaryDirectory() as folder, patch.object(
                export_dashboard_data, "ROOT", Path(folder)):
            root = Path(folder)
            cfg = json.loads((vm.ROOT / "decomp.json").read_text())
            cfg["paths"].update(functions_db="functions.json", overrides_db="overrides.json",
                                subsystems_config="systems.json", build_dir=".",
                                dashboard_data="progress.json")
            base = int(cfg["image_base"], 16)
            rows = [dict(rva=i, va=hex(base + i), size=8, name="test", subsystem="sample", status=s)
                    for i, s in [(0, "unmatched"), (8, "sdk"), (16, "sdk")]]
            (root / "decomp.json").write_text(json.dumps(cfg))
            (root / "systems.json").write_text(json.dumps({"subsystems": [
                dict(id="sample", name="Sample", description="Test functions")]}))
            (root / "functions.json").write_text(json.dumps({"functions": rows}))
            matches = {r["va"]: {"exact": r["rva"] != 16} for r in rows}
            (root / "match_results.json").write_text(json.dumps({"functions": matches}))
            with patch("sys.stdout", io.StringIO()):
                export_dashboard_data.main()
            after = json.loads((root / "progress.json").read_text())
        summary = after["summary"]
        self.assertEqual((summary["game_bytes"], summary["matched_bytes"]), (8, 8))
        self.assertEqual((summary["verified_sdk_funcs"], summary["verified_sdk_bytes"]), (1, 8))
        owners = {base, base + 8}
        self.assertEqual(sdk_delta({}, after, owners), {hex(base + 8)})
        self.assertFalse(sdk_delta(after, after, owners))
        with self.assertRaises(ValueError):
            sdk_delta({}, after, {base})
        with self.assertRaises(ValueError):
            sdk_delta(after, dict(after, verified_sdk={}), {base})
        with self.assertRaises(ValueError):
            sdk_delta({}, dict(after, verified_sdk={hex(base): 8}), owners)

    def test_vector_fmod_runtime(self):
        # The compiler lowers four independent fmodf calls to this library helper.
        cl, _, _ = vm.find_msvc_cl(None)
        library = cl.parents[3] / "lib/x64/libcmt.lib" if cl else None
        binary = vm.ROOT / vm.load_config()["binary_path"]
        if not library or not library.is_file() or not binary.is_file():
            self.skipTest("Requires the matching x64 runtime library and executable")
        archive = library.read_bytes()
        self.assertEqual(archive[:8], b"!<arch>\n")
        # The first linker member maps symbol names to big-endian member offsets.
        count, = struct.unpack_from(">I", archive, 68)
        symbol = "__vdecl_fmodf4"
        names = archive[72 + 4 * count:].split(b"\0", count)
        member, = struct.unpack_from(">I", archive, 72 + 4 * names.index(symbol.encode()))
        length = int(archive[member + 48:member + 58])
        with tempfile.TemporaryDirectory() as folder:
            obj = Path(folder) / "vector.obj"
            obj.write_bytes(archive[member + 60:member + 60 + length])
            body = vm.parse_coff_obj(obj)[symbol]
        data = bytearray(body["bytes"])
        start = RUNTIME_TARGETS[symbol]
        self.assertEqual(len(body["relocs"]), 4)
        for reloc in body["relocs"]:
            off = reloc["offset"]
            self.assertEqual((reloc["target"], reloc["type"]), ("fmodf", 4))
            self.assertEqual(data[off - 1:off + 4], b"\xe8\0\0\0\0")
            struct.pack_into("<i", data, off, RUNTIME_TARGETS["fmodf"] - (start + off + 4))
        with pefile.PE(str(binary), fast_load=True) as pe:
            self.assertEqual(pe.get_data(start - pe.OPTIONAL_HEADER.ImageBase, len(data)), data)

    def test_guard_calls(self):
        va = 0x140001000
        guard = 0x169000000
        name = "?$TSS0@?1??Example@@9@4HA"
        code = bytearray()
        obj = bytearray()
        relocs = []

        def emit(prefix, symbol=name, suffix=b""):
            target = guard if symbol == name else RUNTIME_TARGETS[symbol]
            off = len(code) + len(prefix)
            relocs.append(dict(offset=off, target=symbol, size=4, type=4 + len(suffix), const_bytes=None))
            obj.extend(prefix + bytes(4) + suffix)
            code.extend(prefix + struct.pack("<i", target - va - off - 4 - len(suffix)) + suffix)

        emit(b"\x39\x05")
        emit(b"\x48\x8d\x0d")
        emit(b"\xe8", "_Init_thread_header")
        emit(b"\x83\x3d", suffix=b"\xff")
        emit(b"\x48\x8d\x0d")
        emit(b"\x89\x10\xe8", "_Init_thread_footer")
        body = dict(bytes=obj, relocs=relocs)
        self.assertEqual(guard_targets(va, body, code, [guard]), {name: guard})
        for index, change in [(14, 1), (24, 1), (33, 0xc1), (35, 1)]:
            damaged = bytearray(code)
            damaged[index] ^= change
            with self.subTest(index=index), self.assertRaises(ValueError):
                guard_targets(va, body, damaged, [guard])
        with self.assertRaises(ValueError):
            guard_targets(va, body, code, [guard, guard + 4])
        obj[2] = 4
        with self.assertRaises(ValueError):
            guard_targets(va, body, code, [guard])

    def test_registration_storage_layout(self):
        section = SimpleNamespace(Name=b".data\0\0\0", VirtualAddress=0x2000,
                                  SizeOfRawData=0x100, Misc_VirtualSize=0x800,
                                  Characteristics=0x80000000)
        pe = SimpleNamespace(sections=[section], OPTIONAL_HEADER=SimpleNamespace(ImageBase=0x1000))
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "tables.tsv"
            path.write_text("0x1200 0x3100 0x3104\n", encoding="ascii")
            self.assertEqual(load_guards(path, pe)[0x1200], [0x3100, 0x3104])
            for bad in ("0x3100 0x3100", "0x3101", "0x3000", "0x3800"):
                path.write_text("0x1200 " + bad, encoding="ascii")
                with self.subTest(bad=bad), self.assertRaises(ValueError):
                    load_guards(path, pe)
            valid = "0x1200 0x3100 128 3\n"
            path.write_text(valid, encoding="ascii")
            self.assertEqual(load_arrays(path, pe)[0x1200].end, 0x3280)
            for row in ("0x1300 0x3100 104 2", "0x1200 0x3300 104 2", "0x1300 0x3000 128 3",
                        "0x1300 0x3700 136 3", "0x1300 0x3300 120 2", "0x1300 0x3301 128 2"):
                path.write_text(valid + row, encoding="ascii")
                with self.subTest(row=row), self.assertRaises(ValueError):
                    load_arrays(path, pe)

    def test_registration_operands(self):
        # The pointer skips a sentinel. The count excludes that first record.
        start, array = 0x1000, 0x5000

        def lea(offset, dest):
            return bytes.fromhex("48 8d 05") + struct.pack("<i", dest - start - offset - 7)

        def table(stride):
            local = "fields" if stride == 128 else "props"
            name = f"?{local}@?1??Init@@9@4PAURecord@@A"
            body = dict(bytes=struct.pack("<ii", 0, stride), relocs=[
                dict(target=name, type=4, offset=i, const_bytes=None) for i in (0, 4)])
            return RegistrationArray(array, stride, 2), name, body

        fields, name, body = table(128)
        code = lea(0, array + 128)
        code += bytes.fromhex("c7 05") + struct.pack("<iI", 0x7008 - start - 17, 1)
        code += bytes.fromhex("48 89 05") + struct.pack("<i", 0x7000 - start - 24)
        self.assertEqual(fields.validate(start, code, "Init", body), {name: array})
        for index in (3, 9, 13, 20):
            bad = bytearray(code)
            bad[index] ^= 1
            with self.subTest(index=index), self.assertRaises(ValueError):
                fields.validate(start, bad, "Init", body)
        for stride in (104, 136):
            props, name, body = table(stride)
            code = lea(0, array + stride) + lea(7, array)
            self.assertEqual(props.validate(start, code, "Init", body), {name: array})
            with self.assertRaises(ValueError):
                props.validate(start, code[:7], "Init", body)
            with self.assertRaises(ValueError):
                props.validate(start, code, "WrongOwner", body)
            for addend in (-1, 0, 2 * stride):
                with self.subTest(addend=addend), self.assertRaises(ValueError):
                    props.validate(start, code, "Init", dict(body, bytes=struct.pack("<ii", 0, addend)))

    def test_paired_field_tests(self):
        raw = bytearray.fromhex("83 b9 e8020000 00 750c 83 b9 08030000 00 7503 32c0 c3 b001 c3")
        pe = SimpleNamespace(get_data=lambda off, size: raw[off:off + size])
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "sites.tsv"
            path.write_text("1000 1002 1000 1009 1018 either\n", encoding="ascii")
            self.assertEqual(confirmed_operand_sites(pe, 0x1000, path), {2})
            for offset in (2, 8, 11, 17, 18, 22):
                raw[offset] ^= 1
                with self.subTest(offset=offset), self.assertRaises(ValueError):
                    confirmed_operand_sites(pe, 0x1000, path)
                raw[offset] ^= 1

    def test_slot_scan_operand(self):
        raw = bytearray.fromhex("49 83 b8 e8 00 00 00 00 8d 48 1f 0f 45 ca 7c f0 c3")
        pe = SimpleNamespace(get_data=lambda off, size: raw[off:off + size])
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "sites.tsv"
            path.write_text("1000 1003 1000 1008 1011 slot_scan\n", encoding="ascii")
            self.assertEqual(confirmed_operand_sites(pe, 0x1000, path), {3})
            for offset in (2, 3, 7, 10, 12, 13, 14, 15, 16):
                raw[offset] ^= 1
                with self.subTest(offset=offset), self.assertRaises(ValueError):
                    confirmed_operand_sites(pe, 0x1000, path)
                raw[offset] ^= 1

    def test_dependent_leaf_operands(self):
        examples = [
            ("context_action", 41,
             "486381fc170000 4c8bc1 83f80a 741a 488bd0 488d0d10000000 488d0520000000 "
             "488b14d0 e910000000 0fb74158 6683f8ff 741c 480fbfd0 41b900020000 "
             "488b0530000000 488b4878 66f044094c5140 41c780fc17000000000000 c3",
             (3, 9, 12, 14, 36, 44, 47, 50, 78, 82, 90)),
            ("command", 20, "83790400 488d1501000000 7e07 488b9110040000 8b01 83f8ff c3",
             (2, 12, 16, 21)),
            ("float_update", 11, "f30f1081f40f0000 4c8bc1 0f2ec1 7a02 7409 f3410f1188f40f0000 498bc8 e900000000",
             (4, 10, 13, 17, 23)),
        ]
        for kind, split, assembly, offsets in examples:
            raw = bytearray.fromhex("b8 e8") + struct.pack("<i", 16 + split - 6) + bytearray(10)
            raw.extend(bytes.fromhex(assembly))
            pe = SimpleNamespace(get_data=lambda off, size: raw[off:off + size])
            with tempfile.TemporaryDirectory() as folder:
                path = Path(folder) / "sites.tsv"
                path.write_text(f"1000 1001 1010 {0x1010+split:x} {0x1000+len(raw):x} {kind}\n",
                                encoding="ascii")
                self.assertEqual(confirmed_operand_sites(pe, 0x1000, path), {1})
                for off in offsets:
                    raw[16 + off] ^= 1
                    with self.subTest(kind=kind, off=off), self.assertRaises(ValueError):
                        confirmed_operand_sites(pe, 0x1000, path)
                    raw[16 + off] ^= 1

    def test_source_delta_preserves_verified_suffix(self):
        meta = {"image_base": "0x140000000"}
        start = 0x7001d0
        previous = [start + 20, 105, 6, 2, "", "src/key.cpp"]
        old = dict(meta=meta, functions=[[start, 20, 6, 0], previous])
        full = [start, 125, 6, 2, "", "src/key.cpp"]
        with patch("subprocess.check_output", return_value=b"// @decomp va=0x1407001e4"):
            new = dict(meta=meta, functions=[full, [0x740000, 31, 6, 2, "", "src/new.cpp"]])
            self.assertEqual(source_delta("HEAD", old, new),
                             ({"0x140740000"}, 51, 0, {"0x1407001d0"}))
            for index, invalid in ((0, start + 1), (1, 124), (1, 126), (2, 1), (3, 0), (5, "src/new.cpp")):
                changed = full.copy()
                changed[index] = invalid
                with self.subTest(index=index, invalid=invalid), self.assertRaises(ValueError):
                    source_delta("HEAD", old, dict(meta=meta, functions=[changed]))
            with self.assertRaises(ValueError):
                source_delta("HEAD", old, dict(meta=meta, functions=[full, [start+20, 104, 6, 2]]))

    def test_operand_inside_loop(self):
        # A MOV immediate resembles a call to the second arm of a loop.
        raw = bytearray.fromhex("b8 e8 0e 00 00 00") + bytearray(10)
        raw.extend(bytes.fromhex("75 02 eb 01 90 75 f9 c3"))
        pe = SimpleNamespace(get_data=lambda off, size: raw[off:off + size])
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "sites.tsv"
            path.write_text("1000 1001 1010 1014 1018 loop\n", encoding="ascii")
            self.assertEqual(confirmed_operand_sites(pe, 0x1000, path), {1})
            for offset, value in [(1, 0x90), (0x11, 0), (0x16, 0xfd), (0x17, 0x90)]:
                original = raw[offset]
                raw[offset] = value
                with self.subTest(offset=offset), self.assertRaises(ValueError):
                    confirmed_operand_sites(pe, 0x1000, path)
                raw[offset] = original

    def test_cpp_call_targets(self):
        method = "?AddText_140208FC0@Overlay@@UEAAXHHHPEBDZZ"
        self.assertEqual(named_function_address(method), 0x140208fc0)
        for invalid in (method.replace("UEAA", "W7EAA"), method + "+4",
                        method.replace("@Overlay@", "@"), "?F@C@@UEAAXPEAUItem_140208FC0@@@Z"):
            self.assertIsNone(named_function_address(invalid))
        for name in ("GetTransform_140A88CF0", "?GetTransform_140A88CF0@@YAXPEAX@Z",
                     "?GetTransform_0x140a88cf0@Physics@?A0xabcdef12@@YAXPEAX@Z"):
            self.assertEqual(named_function_address(name), 0x140a88cf0)
        for name in ("?Other@@YAXPEAUType_140A88CF0@@@Z", "?value_140A88CF0@@3HA",
                     "?GetTransform_140A88CF0@@YAXPEAX@Z+0x4", "Update"):
            self.assertIsNone(named_function_address(name))

    def test_address_before_unit_tag(self):
        symbol = "Queue_1427C9ED0_w3iu2"
        self.assertEqual(check_data_refs.identifier_address(symbol), 0x1427C9ED0)
        self.assertEqual(named_function_address("?Append_1401E97E0_w3iu2@@YAXXZ"), 0x1401E97E0)
        self.assertEqual(audit_linked_refs.lookup("?Nodes_1427BF0D8_W11@@3HA", {}), 0x1427BF0D8)
        self.assertEqual(audit_linked_refs.lookup(symbol, {symbol: 0x1427C9E70}), 0x1427C9E70)
        for tail in ("_w", "_Wip", "_w11_more", "_w1+4", "_w2@@3HA", "_v2"):
            self.assertIsNone(named_function_address("Queue_1427C9ED0" + tail))

    def test_binding_guard_inventory(self):
        guards = {"?$TSS0": 0x3100, "?$TSS1": 0x3200}
        entries = {"?entry": 0x2000, "??__Fentry": 0x1700}
        bindings = {**guards, **entries}
        self.assertEqual(check_data_refs.binding_targets(0x1000, bindings, guards), entries)
        for recorded in ({}, {"?$TSS0": 0x3100}, {**guards, "?$TSS2": 0x3300},
                         {"?$TSS0": 0x3200, "?$TSS1": 0x3100}):
            with self.subTest(recorded=recorded), self.assertRaises(ValueError):
                check_data_refs.binding_targets(0x1000, bindings, recorded)

    def test_cleanup_linkage(self):
        rel = dict(target="binding", offset=1, type=4, size=4)
        targets = {"binding": 0x2000}
        body = dict(bytes=b"\xe8\x08\0\0\0", relocs=[rel])
        self.assertEqual(relocate_cleanup(body, 0x1000, targets), b"\xe8\x03\x10\0\0")
        for relocs in ([], [rel, rel], [dict(rel, offset=2)], [dict(rel, type=5)],
                       [dict(rel, target="other")], [dict(rel, size=2)]):
            with self.subTest(relocs=relocs), self.assertRaises(ValueError):
                relocate_cleanup(dict(body, relocs=relocs), 0x1000, targets)

    def test_datamap_storage(self):
        sections = [SimpleNamespace(Name=name, VirtualAddress=start, Misc_VirtualSize=256, SizeOfRawData=256)
                    for start, name in [(0x100, b".text"), (0x200, b".data"), (0x300, b".rdata")]]
        memory = {0x200: struct.pack("<QQ", 0x1300, 4) + bytes(32), 0x300: b"Test\0"}
        pe = SimpleNamespace(OPTIONAL_HEADER=SimpleNamespace(ImageBase=0x1000), sections=sections,
                             get_data=lambda rva, size: memory.get(rva, b"")[:size])
        record = "1100 1200 1120 Test\n"
        self.path.write_text(record)
        self.assertEqual(datamap_cleanup.load(self.path, pe),
                         {0x1100: datamap_cleanup.NameStorage(0x1200, 0x1120, b"Test")})
        memory[0x208] = memory[0x200]
        for bad in (record + record, record + "1110 1208 1130 Test", "1100 1200 1200 Test",
                    "1100 1200 1120 Fail", "1100 1280 1120 Test"):
            self.path.write_text(bad)
            with self.subTest(record=bad), self.assertRaises(ValueError):
                datamap_cleanup.load(self.path, pe)

    def test_datamap_cleanup(self):
        base = 0x140000000
        symbol = "?names@?1??Init@@9@4UNames@DataMapStorage@@A"
        name = "??__Fnames@?1??Init@@9@YAXXZ"
        storage = datamap_cleanup.NameStorage(base + 0x200, base + 0x120, b"Test")
        load = b"\x48\x8d\x0d" + bytes(4)
        ref = dict(target=symbol, offset=3, type=4, size=4, const_bytes=struct.pack("<QQ", 0, 4))
        body = dict(bytes=load + load + b"\xe8" + bytes(4),
                    relocs=[ref, dict(ref, offset=10, target=name), dict(ref, offset=15, target="atexit")])
        code = bytearray(body["bytes"])
        struct.pack_into("<i", code, 3, 0x200 - 0x107)
        struct.pack_into("<i", code, 10, 0x120 - 0x10e)
        callback = dict(bytes=load + b"\xe9" + bytes(4),
                        relocs=[ref, dict(ref, offset=8, target="PhysPtrVector_Dtor")])
        expected = bytearray(callback["bytes"])
        struct.pack_into("<i", expected, 3, 0x200 - 0x127)
        struct.pack_into("<i", expected, 8, datamap_cleanup.DESTRUCTOR - base - 0x12c)
        pe = SimpleNamespace(OPTIONAL_HEADER=SimpleNamespace(ImageBase=base),
                             get_data=lambda rva, size: expected if (rva, size) == (0x120, 12) else None)
        data = dict(name=".data", size=48, bytes=ref["const_bytes"] + bytes(32),
                    named_relocs=[(0, "literal", 1)])
        literal = dict(name=".rdata", bytes=b"Test\0")
        objects = {symbol: (data, 0), "literal": (literal, 0)}
        args = (base + 0x100, body, code, {name: callback}, pe, objects)
        self.assertEqual(storage.validate(*args), {name: storage.cleanup, symbol: storage.storage})
        for bad in (dict(data, size=47), dict(data, named_relocs=[]),
                    dict(data, named_relocs=[(0, "literal", 4)]),
                    dict(data, bytes=data["bytes"][:-1] + b"x")):
            with self.assertRaises(ValueError):
                storage.validate_storage(symbol, dict(objects, **{symbol: (bad, 0)}))
        with self.assertRaises(ValueError):
            storage.validate_storage(symbol, dict(objects, literal=(dict(literal, bytes=b"Tent\0"), 0)))
        for buf, offset in [(expected, 3), (expected, 8), (code, 3), (code, 10)]:
            buf[offset] ^= 1
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                storage.validate(*args)
            buf[offset] ^= 1

    def test_datamap_runtime_initialization(self):
        base = 0x140000000
        va = base + 0x1000
        label = b"CEntity"
        name = "??__Fnames@?1??Init@@9@YAXXZ"
        storage = datamap_cleanup.NameStorage(base + 0x2000, base + 0x3000, label, dynamic=True)
        buffer = "?names@?1??Init@@9@4UDynamicNames@DataMapStorage@@A"
        objects = {
            buffer: (dict(name=".bss", bytes=b"", size=48, named_relocs=[]), 0),
            "text": (dict(name=".rdata", bytes=label + b"\0"), 0),
        }
        targets = {"text": va + 0x400, buffer: storage.storage, name: storage.cleanup,
                   "InitTextSource": datamap_cleanup.CONSTRUCTOR, "atexit": va + 0x100}

        def emit(*instructions):
            code, relocs = bytearray(), []
            for opcode, symbol in instructions:
                code.extend(bytes.fromhex(opcode))
                relocs.append(dict(offset=len(code), type=4, size=4, target=symbol, const_bytes=None))
                code.extend(bytes(4))
            return dict(bytes=code, relocs=relocs)

        body = emit(("48 8d 15", "text"), ("48 8d 0d", buffer), ("e8", "InitTextSource"),
                    ("48 8d 0d", name), ("e8", "atexit"))
        callback = emit(("48 8d 0d", buffer), ("e9", "PhysPtrVector_Dtor"))
        linked = relocate_cleanup(callback, storage.cleanup,
                                  {buffer: storage.storage, "PhysPtrVector_Dtor": datamap_cleanup.DESTRUCTOR})
        memory = {0x3000: linked, 0x1400: label + b"\0"}
        pe = SimpleNamespace(OPTIONAL_HEADER=SimpleNamespace(ImageBase=base),
                             get_data=lambda rva, size: memory.get(rva, b"")[:size])
        code = relocate_cleanup(body, va, targets)
        args = (va, body, code, {name: callback}, pe, objects)
        self.assertEqual(storage.validate(*args), {name: storage.cleanup, buffer: storage.storage})
        with self.assertRaises(ValueError):
            wrong = relocate_cleanup(body, va, dict(targets, InitTextSource=datamap_cleanup.CONSTRUCTOR + 1))
            storage.validate(va, body, wrong, *args[3:])
        objects["text"][0]["bytes"] = b"CPlayer\0"
        with self.assertRaises(ValueError):
            storage.validate(*args)

    def test_inline_registration(self):
        guard = "?$TSS0@?2??Register@@9@4HA"
        name = "?binding@?2??Register@@9@4UStaticBinding@ScriptRegistration@@A"
        callback = "??__Fbinding@?2??Register@@9@YAXXZ"
        code = bytearray()
        relocs = []
        for opcode, target in (
                ("48 8d 15", name), ("e8", "Register_141058EA0"),
                ("48 8d 0d", guard), ("e8", "_Init_thread_header"),
                ("8b 05", guard), ("48 8d 0d", callback), ("e8", "atexit"),
                ("48 8d 0d", guard), ("e8", "_Init_thread_footer")):
            code.extend(bytes.fromhex(opcode))
            relocs.append(dict(target=target, offset=len(code), type=4, size=4))
            code.extend(bytes(4))

        def pairs(ops):
            return list(static_bindings(0x14077FEC0, dict(bytes=code, relocs=ops)))

        self.assertEqual(pairs(relocs), [(relocs[2], relocs[0], relocs[5])])
        for index in range(len(relocs)):
            with self.subTest(missing=index), self.assertRaises(ValueError):
                pairs(relocs[:index] + relocs[index+1:])
        for i, target in ((0, name.replace("binding", "other")), (4, guard + "x"),
                          (5, callback.replace("?2", "?3")), (7, guard + "x")):
            with self.subTest(swapped=i), self.assertRaises(ValueError):
                pairs(relocs[:i] + [dict(relocs[i], target=target)] + relocs[i+1:])
        with self.assertRaises(ValueError):
            pairs([relocs[0]] + relocs)
        code[relocs[6]["offset"]] = 1
        with self.assertRaises(ValueError):
            pairs(relocs)

    def test_script_storage(self):
        audit = BindingAudit.__new__(BindingAudit)
        audit.lo, audit.hi = 0x1000, 0x1200
        audit.owners = set(REGISTRATIONS)
        audit.callbacks, audit.byte_count = set(), 0
        audit.storage = [(0x1068, 4), (0x1000, 0x68)]
        with patch("builtins.print"):
            audit.finish()
        for guard in (0xffc, 0x1064, 0x1069, 0x1200):
            audit.storage = [(0x1000, 0x68), (guard, 4)]
            with self.subTest(guard=guard), self.assertRaises(ValueError):
                audit.finish()
        audit.owners.clear()
        audit.storage = []
        with self.assertRaises(ValueError):
            audit.finish()

    def test_advisory_database_target(self):
        source = self.path.with_name("input.bin")
        self.path.write_bytes(b"sample")
        source.write_bytes(b"sample")
        health = dict(status="ok", auto_analysis_ready=True, input_path=str(source.resolve()))
        self.assertEqual(len(validate_target(health, self.path)), 64)
        source.write_bytes(b"other")
        with self.assertRaises(ValueError):
            validate_target(health, self.path)

    def test_hint_usage(self):
        self.path.write_text(
            '{"head":"a","va":"0x1","summary":true,"seconds":1}\n'
            '{"head":"a","va":"0x1","summary":false,"seconds":2}\n'
            '{"head":"a","va":"0x2","summary":true,"seconds":3}\n'
            '{"head":"b","va":"0x3","summary":false,"seconds":4}\n')
        self.assertEqual(hint_usage(self.path, "a", {"0x1", "0x2", "0x3"}),
                         dict(queries=3, unique=2, viewed=1, newly_matched=2,
                              viewed_and_matched=1, seconds=6))

    def test_switch_table_uses_function_local_destinations(self):
        base = 0x140000000
        va = base + 0x1200
        entry = (0x1238).to_bytes(4, "little")
        actual = reference_address(entry, base, va, 0, 3)
        label = {"target": "$LN5", "local_offset": 0x38}
        self.assertTrue(is_local_label(label["target"]))
        self.assertTrue(is_local_label("$base$67"))
        self.assertFalse(is_local_label("base"))
        self.assertTrue(is_local_label("$endhdr_2$970"))
        self.assertFalse(is_local_label("$endhdr_2"))
        self.assertFalse(is_local_label("$endhdr_2$970@"))
        self.assertFalse(is_local_label("endhdr_2$970"))
        named = {"target": "$endhdr_2$970", "local_offset": 0x21B1}
        self.assertEqual(local_label_target(va, named), {va + 0x21B1})
        self.assertNotIn(va + 0x21B2, local_label_target(va, named))
        self.assertFalse(local_label_target(va, dict(named, local_offset=None)))
        self.assertEqual(local_label_target(va, label), {actual})
        self.assertNotIn(actual, local_label_target(va + 16, label))
        self.assertNotIn(actual, local_label_target(va, dict(label, local_offset=0x40)))
        self.assertFalse(local_label_target(va, dict(label, local_offset=None)))

    def test_merged_units(self):
        files = ["src/sort.cpp"]
        owners = {1: Path(files[0]), 2: Path(files[0])}
        old = ["src/partition.cpp"]
        original = "// @decomp va=0x1 symbol=Sort\n// @decomp symbol=Median va=0x2"
        with patch("phase2_checkpoint.git", return_value=original):
            check_merges("HEAD", old, files, owners)
            for paths, targets, moved in ((old, [], owners), (old, files, {1: owners[1]}),
                                          (["tools/other.py"], files, owners)):
                with self.assertRaises(ValueError):
                    check_merges("HEAD", paths, targets, moved)
        with patch("phase2_checkpoint.git", return_value=""):
            with self.assertRaises(ValueError):
                check_merges("HEAD", old, files, owners)

    def test_checkpoint_detects_overwritten_source_and_allows_moves(self):
        from phase2_checkpoint import check_modified_units

        old = "src/game/server/entity.cpp"
        new = "src/game/server/target.cpp"
        previous = "// @decomp va=0x100 symbol=Entity\n"
        with patch("phase2_checkpoint.git", side_effect=[old, previous]):
            with self.assertRaisesRegex(ValueError, "0x100.*entity.cpp"):
                check_modified_units("HEAD", [old], {0x200: Path(old)})
        with patch("phase2_checkpoint.git", side_effect=[old, previous]):
            check_modified_units("HEAD", [old, new], {0x100: Path(new), 0x200: Path(old)})

    def test_checkpoint_reference_failures(self):
        scans = [
            ["--all-coff", "--imports-only"],
            ["--all-coff", "--local-labels-only"],
            ["--all-coff", "--resolved-only", "--require-script-cleanup",
             "--report", str(Path("build/phase2/references.txt")),
             "--conflict-report", str(Path("build/phase2/conflicts.json"))],
            ["--all-ltcg"],
        ]

        def simulate(cmd, **kwargs):
            self.assertEqual(cmd[:2], [sys.executable, "tools/check_data_refs.py"])
            index = scans.index(cmd[2:])
            return subprocess.CompletedProcess(cmd, 1 if index == failed else 0,
                                               str(index).encode(), b"error" if index == failed else b"")

        for failed in range(len(scans)):
            out, err = io.BytesIO(), io.BytesIO()
            with self.subTest(failed=failed), patch("phase2_checkpoint.subprocess.run", simulate), \
                    patch("sys.stdout", SimpleNamespace(buffer=out)), \
                    patch("sys.stderr", SimpleNamespace(buffer=err)):
                with self.assertRaises(subprocess.CalledProcessError) as raised:
                    check_all_references()
                self.assertEqual(raised.exception.cmd[2:], scans[failed])
                self.assertEqual(out.getvalue(), b"0123")
                self.assertEqual(err.getvalue(), b"error")

    def test_checkpoint_reference_scope(self):
        other = self.path.with_name("linked.cpp")
        other.write_text("// @decomp-ltcg\n")
        self.path.write_text("// Source unit\n")
        owners = {1: self.path, 2: self.path, 3: other, 4: self.path}
        with patch("phase2_checkpoint.run") as run:
            check_new_references({"0x2", "0x3", "0x4"}, owners)
            run.assert_called_once_with("check_data_refs", "--va", "0x2", "--va", "0x4", self.path)
        with self.assertRaises(KeyError):
            check_new_references({"0x5"}, owners)

    def test_linked_import_address(self):
        address = 0x141296848
        operand = bytes.fromhex("ff 15 fc ff ff ff")
        self.assertEqual(expected_address(address, operand, 2, True), address)
        self.assertEqual(expected_address(address, operand, 2, False), address - 4)

    def test_fallthrough_return_boundaries(self):
        def check(tail, known=False, chained=False):
            code = bytes.fromhex(tail)
            end = 0x1000 + len(code) - 1
            chunks = [(0x1000, end)]
            if chained:
                chunks.append((0x1100, 0x1108))
            parent = {0x1000: dict(size=len(code) - 1, end=end, chunks=chunks)}
            leaves = {end: dict(size=1)}
            result = join_epilogue_returns(parent, leaves, {end} if known else set(), code, 0x1000)
            if result:
                self.assertEqual(parent[0x1000]["chunks"], [(0x1000, end + 1)])
                self.assertEqual(parent[0x1000]["size"], len(code))
                self.assertFalse(leaves)
            else:
                self.assertIn(end, leaves)
                self.assertEqual(parent[0x1000]["size"], len(code) - 1)
            return result

        epilogue = "48 83 c4 20 5b c3"
        self.assertEqual(check(epilogue), [0x1000])
        self.assertEqual(check(epilogue, known=True), [])
        self.assertEqual(check(epilogue, chained=True), [])
        self.assertEqual(check("48 83 c4 20 5b cc"), [])
        self.assertEqual(check("48 83 c4 20 58 c3"), [])
        self.assertEqual(check("48 83 c4 20 c3 c3"), [])

    def test_import_jump_boundaries(self):
        class Image:
            def get_data(self, start, size):
                return bytes.fromhex("90 48 ff 25 00 00 00 00")[:size]

        self.path.write_text("1000 1001 Release\n")
        check = lambda names: confirmed_import_jumps(Image(), 0x1000, self.path, names)
        self.assertEqual(check({2: "__imp_Release"}), {2: 0})
        with self.assertRaises(ValueError):
            check({2: "__imp_Other"})
        self.path.write_text("1000 1000 Release\n")
        with self.assertRaises(ValueError):
            check({1: "__imp_Release"})

    def test_inline_block_ranking(self):
        self.assertEqual(coverage([(8, 16), (0, 12), (2, 4), (20, 25)]), 21)
        self.assertEqual(coverage([]), 0)
        self.assertEqual(shape("call", "0x140012340"), shape("call", "0x140023456"))
        self.assertNotEqual(shape("call", "rax"), shape("call", "0x140012340"))
        self.assertNotEqual(shape("mov", "rcx, rax"), shape("mov", "rax, rcx"))

    def test_complementary_sources(self):
        ranges = {2: [(i, i + 10) for i in range(4)],
                  1: [(i, i + 10) for i in range(4)],
                  3: [(i, i + 5) for i in range(10, 14)],
                  4: [(1, 40)]}
        self.assertEqual(list(choose_sources(ranges, 3)), [(1, 13), (3, 5)])
        self.assertEqual(list(choose_sources(ranges, 1)), [(1, 13)])
        self.assertEqual(list(choose_sources({}, 3)), [])

    def test_reference_bases(self):
        base = 0x140000000
        va = base + 0x1100
        data = b"\x00\xfc\xff\xff\xff"
        self.assertEqual(reference_address(data, base, va, 1, 3), base + 0xfffffffc)
        self.assertEqual(reference_address(data, base, va, 1, 4), va + 1)
        self.assertEqual(reference_address(data, base, va, 1, 9), va + 6)
        with self.assertRaises(ValueError):
            reference_address(data, base, va, 1, 2)

    def setUp(self):
        work = vm.ROOT / "build" / "wip"
        work.mkdir(parents=True, exist_ok=True)
        tmp = tempfile.TemporaryDirectory(dir=work)
        self.addCleanup(tmp.cleanup)
        self.path = Path(tmp.name) / "check.cpp"

    def tool(self, script, *args):
        cmd = [sys.executable, str(vm.ROOT / "tools" / script), *args, str(self.path)]
        return subprocess.run(cmd, cwd=vm.ROOT, capture_output=True, text=True)

    def test_private_reference_check(self):
        src = vm.ROOT / "src"
        objects = vm.ROOT / "build" / "obj"
        source = src / "networksystem/pending_job.cpp"
        self.assertEqual(audit_object_path(source, src, objects), objects / "networksystem/pending_job.obj")
        obj = audit_object_path(self.path, src, objects)
        other = self.path.parent / "second" / self.path.name
        self.assertNotEqual(obj, audit_object_path(other, src, objects))
        self.addCleanup(obj.unlink, missing_ok=True)
        self.path.write_bytes(source.read_bytes())
        missing = self.tool("check_data_refs.py")
        self.assertNotEqual(missing.returncode, 0)
        self.assertIn("Missing object", missing.stderr)
        audit = self.tool("audit_relocs.py", "--compile", "--strict")
        self.assertEqual(audit.returncode, 0, audit.stderr + audit.stdout)
        checked = self.tool("check_data_refs.py")
        self.assertEqual(checked.returncode, 0, checked.stderr + checked.stdout)
        self.assertIn("0 mismatched, 0 unresolved", checked.stdout)

    def test_clone_bound_counts_repeated_instructions(self):
        bits = {}
        for left, right in [("aaab", "abbb"), ("abb", "bba"), ("a", "bbb"), ("", "abc")]:
            bag = instruction_bag(left, bits) & instruction_bag(right, bits)
            expected = difflib.SequenceMatcher(None, left, right, autojunk=False).quick_ratio()
            self.assertEqual(2 * bag.bit_count() / (len(left) + len(right)), expected)

    def test_incremental_clone_search(self):
        root = self.path.parent
        (root / "config").mkdir()
        (root / "tools").mkdir()
        (root / "tools/top_unmatched.py").touch()
        catalog = root / "config/functions.json"
        catalog.write_text(json.dumps([dict(va=hex(i), size=4) for i in range(0, 20, 4)]))
        result = root / "hits.json"
        argv = ["find_src_clones.py", "--include-wip", "--min-size", "4", "--size-tol", "0",
                "--min-sim", "0.7", "--json", str(result)]

        def scan(known, incremental, image=b"aaaabbbaaabaaaaaaaba"):
            sources = {v: (f"function{v}", "unit.cpp") for v in known}
            with patch.object(find_src_clones, "ROOT", root), patch.object(
                    find_src_clones, "collect_live_src_symbols", return_value=sources), patch.object(
                    find_src_clones, "_load_text_section", return_value=(0, 0, image)), patch.object(
                    find_src_clones, "normalize_function_insns", side_effect=lambda _, b, va: list(b)), patch.object(
                    sys, "argv", argv + (["--incremental"] if incremental else [])), patch("builtins.print"):
                find_src_clones.main()
            return json.loads(result.read_text())

        for known in ([4], [4, 12], [4, 8, 12], [0, 4, 8, 12], [4, 12]):
            with self.subTest(known=known):
                self.assertEqual(scan(known, True), scan(known, False))
        changed = b"aaaabbbaaababbbaaaba"
        self.assertEqual(scan([4, 12], True, changed), scan([4, 12], False, changed))
        (root / "build/clone_index.json").write_text("{")
        self.assertEqual(scan([4], True), scan([4], False))

    def test_materialize_locals(self):
        src = """void Run() {
    const char* text = Lookup();
    unsigned mask = ReadMask();
    s64 index = total / stride;
    float amount = 1.0f;
    unsigned heldBits = 0;
    unsigned held = ReadMask();
    int negative = -1.5;
    int* pointer = proxy;
    const unsigned extent = 5;
    int array[extent];
}
"""
        options = dict(materialize_locals(src))
        self.assertEqual(list(options), ["materialize_2", "materialize_3", "materialize_4",
                                         "materialize_8", "materialize_9"])
        self.assertIn("reinterpret_cast<const char*>(textBits)", options["materialize_2"])
        self.assertIn("unsigned maskInput = ReadMask();", options["materialize_3"])
        self.assertIn("s64 indexInput = total / stride;", options["materialize_4"])
        self.assertIn("int negativeInput = -1.5;", options["materialize_8"])
        self.assertIn("_addcarry_u32(0, static_cast<unsigned>(negativeInput),",
                      options["materialize_8"])
        self.assertIn("int* pointerInput = proxy;", options["materialize_9"])
        self.assertIn("reinterpret_cast<unsigned __int64>(pointerInput)", options["materialize_9"])
        for option in options.values():
            self.assertEqual(option.count("Lookup()"), 1)
            self.assertEqual(option.count("ReadMask()"), 2)
            self.assertEqual(option.count("_addcarry_"), 1)
        self.assertEqual(len(materialize_locals(src, 1)), 1)

    def test_materialize_simd_locals(self):
        src = """void Run() {
    int narrow = Narrow();
    s64 wide = Wide();
    const char* pointer = Lookup();
    const int extent = 4;
}
"""
        options = dict(materialize_locals(src, simd=True))
        self.assertEqual(list(options), ["materialize_simd_2", "materialize_simd_3", "materialize_simd_4"])
        expected = (
            ("int narrowInput = Narrow();", "unsigned narrowBits = "
             "_mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<unsigned>(narrowInput)));"),
            ("s64 wideInput = Wide();", "unsigned __int64 wideBits = "
             "_mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<unsigned __int64>(wideInput)));"),
            ("const char* pointerInput = Lookup();", "unsigned __int64 pointerBits = "
             "_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(pointerInput)));"),
        )
        for option, (initializer, transfer) in zip(options.values(), expected):
            self.assertTrue(option.startswith("#include <intrin.h>\n"))
            self.assertIn(initializer, option)
            self.assertIn(transfer, option)
            self.assertNotIn("_addcarry_", option)
        self.assertIn("const char* pointer = reinterpret_cast<const char*>(pointerBits);",
                      options["materialize_simd_4"])
        self.assertEqual(len(materialize_locals(src, 1, simd=True)), 1)

    def test_materialize_locals_ignores_non_block_statements(self):
        src = """namespace Example {
    int shared = Read();
    class Example {
        int field = Read();
    };
    struct Derived : decltype(Base()) {
        int inherited = Read();
    };
    void Run()
    {
        /* A declaration-shaped comment:
        int commented = Read();
        */
        const char* raw = R"tag({
        int quoted = Read();
        })tag";
#if ENABLED
        int conditional = Read();
#endif
        if (Available())
            int single = Read();
        if (Available()) {
            int local = Read();
        }
    }
}
"""
        options = dict(materialize_locals(src))
        local_line = src.splitlines().index("            int local = Read();") + 1
        self.assertEqual(list(options), [f"materialize_{local_line}"])
        self.assertIn("int localInput = Read();", options[f"materialize_{local_line}"])

    def test_aggregate_args_selects_one_live_input(self):
        from auto_perm import aggregate_args
        src = """// @decomp va=0x10 symbol=First
extern "C" void First(int a) { Use(a); }
// @decomp va=0x20 symbol=Run
extern "C" DECOMP_NOINLINE void Run(const Item*ptr, u16 id, float scale, int& count,
                                    const int fixed, int untouched, int taken) noexcept
{
    Consume(ptr, id, scale, count, fixed, &taken);
}
"""
        with self.assertRaises(ValueError):
            aggregate_args(src)
        options = dict(aggregate_args(src, "0x20"))
        self.assertEqual(set(options), {"aggregate_ptr", "aggregate_id"})
        out = options["aggregate_ptr"]
        self.assertIn("struct Run_ptr_t { const Item* value; };\n\n// @decomp va=0x20", out)
        self.assertIn("Run(Run_ptr_t ptrInput, u16 id,", out)
        self.assertIn("const Item* ptr = ptrInput.value;", out)
        self.assertIn("u16 id = idInput.value;", options["aggregate_id"])
        self.assertNotIn("Run_ptr_t", options["aggregate_id"])

    def test_aggregate_args_skips_unsupported_signatures(self):
        from auto_perm import aggregate_args
        src = '// @decomp va=0x10 symbol=F\nextern "C" void F(int n) { Use(n); }'
        self.assertEqual(aggregate_args(src.replace('extern "C" ', '')), [])
        self.assertEqual(aggregate_args(src.replace("Use(n)", "Use(nInput, n)")), [])
        for declared in ("double", "int&", "volatile int", "Item* const", "Widget"):
            self.assertEqual(aggregate_args(src.replace("int n", declared + " n")), [])

    def test_materialize_args_selects_one_annotated_function(self):
        from auto_perm import materialize_args

        src = """#if DISABLED
// @decomp va=0xa0 symbol=Inactive
void Inactive(int thing) {}
#endif
// @decomp va=0x10 symbol=Other
void Other(int other) {}
// @decomp va=0x20 symbol=Example
extern "C" void Example(
    int value, u64 wide, const Widget*widget, Widget const* fallback,
    const int fixed, int& alias, volatile int changing, Widget* const frozen,
    volatile Widget* volatileWidget, unsigned int
) noexcept {
    // This comment and the two other functions must stay untouched.
    Consume(value, wide, widget, fallback);
}
"""
        with self.assertRaisesRegex(ValueError, "more than one function"):
            materialize_args(src)
        with self.assertRaisesRegex(ValueError, "hexadecimal"):
            materialize_args(src, "bad-number")
        with self.assertRaisesRegex(ValueError, "selected active annotation"):
            materialize_args(src, "0xa0")
        options = dict(materialize_args(src, "0x20"))
        self.assertEqual(len(options), 8)
        self.assertEqual(len(materialize_args(src, "0x20", 3)), 3)
        self.assertIn("int valueInput, u64 wide", options["materialize_args_carry_value"])
        self.assertIn("_addcarry_u32(0, static_cast<unsigned>(valueInput)", options["materialize_args_carry_value"])
        self.assertIn("_mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<unsigned __int64>(wideInput)))",
                      options["materialize_args_simd_wide"])
        self.assertIn("const Widget*widgetInput", options["materialize_args_simd_widget"])
        self.assertIn("const Widget* widget = reinterpret_cast<const Widget*>(widgetBits);",
                      options["materialize_args_simd_widget"])
        self.assertIn("Widget const* fallback = reinterpret_cast<Widget const*>(fallbackBits);",
                      options["materialize_args_carry_fallback"])
        for variant in options.values():
            self.assertEqual(variant.count("Input"), 2)
            self.assertIn("void Other(int other) {}", variant)
            self.assertIn("Consume(value, wide, widget, fallback);", variant)

    def test_materialize_args_skips_ambiguous_signatures_and_bodies(self):
        from auto_perm import materialize_args

        annotated = "// @decomp va=0x10 symbol=Example\n"
        definitions = (
            "void Example(int value = 1) {}",
            "void Example(int value, int defaulted = Other(1, 2)) {}",
            "void Example(int value /* Units */) {}",
            "void Example(int value, ...) {}",
            "void Example(int value);\nvoid Unannotated(int other) {}",
            "constexpr int Example(int value) { return value; }",
            "void Example(int value) {\n#if ACTIVE\n    Consume(value);\n#endif\n}",
            "void Example(int value) {",
        )
        for definition in definitions:
            with self.subTest(definition=definition):
                self.assertEqual(materialize_args(annotated + definition), [])
        self.assertEqual(len(materialize_args(annotated + "void Example(int value) {}")), 2)
        disguised = 'const char* text = R"foo(\n' + annotated + ')foo";\n'
        with self.assertRaisesRegex(ValueError, "selected active annotation"):
            materialize_args(disguised + "void Unannotated(int value) {}")

    def test_materialize_checks_baseline_before_variants(self):
        import auto_perm

        cases = [(option, baseline, gates_pass, expected)
                 for option, variants in (("--materialize", ["materialize_3"]),
                                          ("--materialize-simd", ["materialize_simd_3"]),
                                          ("--materialize-args", ["materialize_args_carry_n",
                                                                  "materialize_args_simd_n"]))
                 for baseline, gates_pass, expected in ((None, False, ["baseline"]),
                                                        (True, True, ["baseline"]),
                                                        (True, False, ["baseline", *variants]))]
        with tempfile.TemporaryDirectory() as folder:
            source = Path(folder) / "example.cpp"
            source.write_text("// @decomp va=0x1 symbol=Run\nvoid Run(int n) {\n    int x = Read();\n}\n")
            for option, baseline, gates_pass, expected in cases:
                with self.subTest(option=option, baseline=baseline, gates_pass=gates_pass):
                    row = dict(errors={1: 0}, exact=True, path=source, pct=100.0,
                               size_delta=0, compiled=1, target=1, name="baseline")
                    search = SimpleNamespace(focus=None)
                    called = []

                    def evaluate(task):
                        name = task[0]
                        called.append(name)
                        if name == "baseline":
                            return row if baseline else None
                        return dict(row, exact=False, name=name)

                    search.evaluate = evaluate
                    argv = ["auto_perm", str(source), option, "--jobs", "8"]
                    with (patch.object(sys, "argv", argv), patch.object(auto_perm, "ROOT", Path(folder)),
                          patch.object(auto_perm, "Search", return_value=search),
                          patch.object(auto_perm, "passes_gates", return_value=gates_pass),
                          patch("sys.stdout", new_callable=io.StringIO)):
                        if baseline is None:
                            with self.assertRaisesRegex(SystemExit, "No usable variants"):
                                auto_perm.main()
                        else:
                            auto_perm.main()
                    self.assertEqual(called[:1], expected[:1])
                    self.assertCountEqual(called[1:], expected[1:])

    def test_store_orders(self):
        block = ["    p->a = x;\n", "    p->b = 0;\n", "    *reinterpret_cast<int*>(data + 8) = y;\n"]
        source = "{\n" + "".join(block) + "}\n"
        outputs = dict(store_orders(source, "2-4"))
        self.assertEqual(len(outputs), 5)
        self.assertEqual(outputs["order_210"], "{\n" + "".join(reversed(block)) + "}\n")
        self.assertNotIn(source, outputs.values())
        for bounds in ("0-3", "2-8", "3-3", "2:4", "1-3"):
            with self.assertRaises(ValueError):
                store_orders(source, bounds)
        for edit in ("p->a = y;", "p->b = Pop();", "_ReadWriteBarrier();", "if (x) p->b = 0;"):
            with self.assertRaises(ValueError):
                store_orders(source.replace("p->b = 0;", edit), "2-4")

    def test_repeated_windows(self):
        self.assertEqual(repeated_windows([]), 0)
        self.assertEqual(repeated_windows("abcdef"), 0)
        self.assertEqual(repeated_windows("abcda"), 0)
        self.assertAlmostEqual(repeated_windows("abcdabcd"), 1 / 5)

    def test_embedded_zeros(self):
        key = b"\0\0KEY_F12\0"
        self.assertEqual(_literal_bytes("??_C@_09ABC@", b"x" + key + b"next", 1), key)
        wide = "a\0bcd\0".encode("utf-16-le")
        self.assertEqual(_literal_bytes("??_C@_1M@ABC@", wide + b"next"), wide)
        self.assertEqual(_literal_bytes("??_C@_03ABC@", b"abc\0next"), b"abc\0")

    def test_key_name_after_zero_prefix(self):
        source = (vm.ROOT / "src/inputsystem/win32_context.cpp").read_text()
        self.assertIn(r'"\0\0KEY_F12"', source)
        self.path.write_text(source.replace(r'"\0\0KEY_F12"', r'"\0\0KEY_Z12"'))
        run = self.tool("audit_relocs.py", "--compile", "--strict")
        self.assertNotEqual(run.returncode, 0)
        self.assertIn("KEY_Z12", run.stdout)
        self.assertIn("KEY_F12", run.stdout)

    def test_draft_cache_inputs(self):
        root = self.path.parent
        self.path.write_text('#include "outer.h"\n')
        (root / "outer.h").write_text('#include "inner.h"\n')
        inner = root / "inner.h"
        inner.write_text("#define VALUE 1\n")
        compiler = root / "cl.exe"
        compiler.write_bytes(b"first")

        def key(flags=(), ltcg=False):
            return cache_keys(compiler, {}, [root])(self.path, flags, ltcg)

        original = key()
        self.assertIsNotNone(original)
        self.assertEqual(original, key())
        self.assertNotEqual(original, key(("/Os",)))
        self.assertNotEqual(original, key(ltcg=True))
        inner.write_text("#define VALUE 2\n")
        self.assertNotEqual(original, key())
        inner.write_text("#define VALUE 1\n")
        compiler.write_bytes(b"second")
        self.assertNotEqual(original, key())
        self.path.write_text("#include UNKNOWN_HEADER\n")
        self.assertIsNone(key())

    def test_annotation_order_and_duplicates(self):
        self.path.write_text("// @decomp symbol=One status=cleaned va=0x1402702D0\n")
        symbols = vm.collect_live_src_symbols(self.path.parent)
        self.assertEqual(symbols[0x1402702D0][0], "One")
        with self.path.open("a") as out:
            out.write("// @decomp va=0x1402702d0 symbol=Two\n")
        with self.assertRaisesRegex(ValueError, "Duplicate VA"):
            vm.collect_live_src_symbols(self.path.parent)
        run = self.tool("verify_match.py", "--check-only")
        self.assertNotEqual(run.returncode, 0)
        self.assertIn("Duplicate VA", run.stderr)

    def test_incomplete_units(self):
        annotation = "// @decomp va=0x1402702d0 symbol=Missing\n"
        for source, reason in [
            ("int value;", "no function annotations"),
            (annotation + 'extern "C" int Other() { return 1; }', "missing symbol"),
            (annotation + "invalid code", "compile_failed"),
        ]:
            with self.subTest(reason=reason):
                self.path.write_text(source)
                run = self.tool("audit_relocs.py", "--compile", "--strict")
                self.assertNotEqual(run.returncode, 0)
                self.assertIn(reason, run.stdout)
                self.assertNotEqual(self.tool("verify_match.py", "--check-only").returncode, 0)

    def test_cached_emission_filter(self):
        target = b"\xe8\x23\x00\x00\x00\xc3"
        targets = {6: [(0x140001000, target, int.from_bytes(target, "little"))]}
        body = dict(bytes=b"\xe8\x00\x00\x00\x00\xc3\xcc",
                    reloc_mask=b"\x00\x01\x01\x01\x01\x00\x00", relocs=[])
        def matches():
            return list(candidates(body, targets, 0x140000000, b"", {}))
        self.assertEqual(matches(), [(0x140001000, 6)])
        body["bytes"] = body["bytes"][:-1] + b"\xc3"
        self.assertEqual(matches(), [])
        body["bytes"] = b"\xe9" + body["bytes"][1:-1]
        self.assertEqual(matches(), [])

    def test_job_tls_requires_template_slot_stride_and_cache_base(self):
        base = 0x140000000
        tls = SimpleNamespace(StartAddressOfRawData=base + 0x1000, EndAddressOfRawData=base + 0x1100)
        data = {
            0x1008: bytes.fromhex("1c000000"),
            0x45B0D6: bytes.fromhex(
                "65488b042558000000 448bc1 b908000000 488b10 488d054f19af27 "
                "448b0c11 baff070000 49c1e106 4c03c8 450fb7511e"),
            0x45CF74: bytes.fromhex(
                "65488b042558000000 ba08000000 488b08 488d05b4faae27 "
                "8b140a 48c1e206 4803d0 0fb74a1c 0fb7421e"),
        }
        image = SimpleNamespace(DIRECTORY_ENTRY_TLS=SimpleNamespace(struct=tls),
                                get_data=lambda rva, size: data[rva][:size])
        self.assertEqual(check_data_refs.job_thread_index_offset(image, base), 8)
        for rva, off in ((0x1008, 0), (0x45B0D6, 13), (0x45CF74, 10),
                         (0x45B0D6, 23), (0x45CF74, 20), (0x45CF74, 30)):
            saved = data[rva]
            data[rva] = saved[:off] + bytes([saved[off] ^ 1]) + saved[off + 1:]
            with self.assertRaises(ValueError):
                check_data_refs.job_thread_index_offset(image, base)
            data[rva] = saved

    def test_current_job_requires_template_writer_and_table_lookup(self):
        base = 0x140000000
        tls = SimpleNamespace(StartAddressOfRawData=base + 0x1000, EndAddressOfRawData=base + 0x1010)
        data = {
            0x100C: bytes(4),
            0x45B9A8: bytes.fromhex("65488b042558000000 0fb64b10 be0c000000 480330 8b2e 893e"),
            0x45C013: bytes.fromhex(
                "65488b042558000000 b90c000000 48896c2430 488b10 8b0411 488d0d057ea827 "
                "25ff0f0000 48c1e006 8b2c08"),
        }
        image = SimpleNamespace(DIRECTORY_ENTRY_TLS=SimpleNamespace(struct=tls),
                                get_data=lambda rva, size: data[rva][:size])
        self.assertEqual(check_data_refs.current_job_handle_offset(image, base), 12)
        for rva, off in ((0x100C, 0), (0x45B9A8, 14), (0x45B9A8, 24),
                         (0x45C013, 10), (0x45C013, 28), (0x45C013, 33), (0x45C013, 40)):
            changed = bytearray(data[rva])
            changed[off] ^= 1
            with patch.dict(data, {rva: bytes(changed)}), self.assertRaises(ValueError):
                check_data_refs.current_job_handle_offset(image, base)
        tls.EndAddressOfRawData -= 1
        with self.assertRaises(ValueError):
            check_data_refs.current_job_handle_offset(image, base)

    def test_material_mode_requires_template_and_both_readers(self):
        tls = SimpleNamespace(StartAddressOfRawData=0x1000, EndAddressOfRawData=0x1100)
        first = bytes(0x2B) + bytes.fromhex(
            "41 b9 20 00 00 00 4c 8d 04 40 65 48 8b 04 25 58 00 00 00 48 8b 08 "
            "49 63 04 09 42 0f b7 4c 42 02 48 03 4c c3 40")
        second = bytes(0x23) + bytes.fromhex(
            "65 48 8b 04 25 58 00 00 00 48 8b 53 38 41 b9 20 00 00 00 48 8b 08 "
            "48 0f bf c7 4d 63 0c 09 4c 8d 04 40 46 0f b7 54 42 02 4e 03 54 cb 40")
        data = {0x1020: bytes(4), 0x3B0620: first, 0x3B0990: second}
        image = SimpleNamespace(DIRECTORY_ENTRY_TLS=SimpleNamespace(struct=tls),
                                get_data=lambda rva, size: data[rva][:size])
        base = 0x140000000
        tls.StartAddressOfRawData += base
        tls.EndAddressOfRawData += base
        self.assertEqual(check_data_refs.material_mode_offset(image, base), 0x20)
        for rva, off in ((0x1020, 0), (0x3B0620, 0x2D), (0x3B0990, 0x32),
                         (0x3B0620, 0x41), (0x3B0990, 0x4F)):
            changed = bytearray(data[rva])
            changed[off] ^= 1
            with patch.dict(data, {rva: bytes(changed)}), self.assertRaises(ValueError):
                check_data_refs.material_mode_offset(image, base)

    def test_guarded_pointer_checks_both_operands_and_storage(self):
        from static_guards import guarded_pointer

        va, pointer, guard = 0x1404847A0, 0x16A28AC00, 0x16A28AC10
        symbol = "GetPanelService_1404847A0"
        local = f"?instance@?1??{symbol}@@9@4PEAXEA"
        segment = SimpleNamespace(Name=b".data", Characteristics=0x80000000,
                                  VirtualAddress=0x2A28AB00, SizeOfRawData=0x100,
                                  Misc_VirtualSize=0x114)
        image = SimpleNamespace(OPTIONAL_HEADER=SimpleNamespace(ImageBase=0x140000000),
                                get_section_by_rva=lambda rva: segment)
        section = dict(chars=0x80000080, size=12, bytes=b"", relocs=[])
        data = {local: (section, 0), "guard": (section, 8)}
        raw = bytes.fromhex("48 8b 05 00 00 00 00 48 89 05 00 00 00 00")
        target = bytearray(raw)
        body = {"bytes": raw, "relocs": []}
        for off in (3, 10):
            struct.pack_into("<i", target, off, pointer - va - off - 4)
            body["relocs"].append(dict(target=local, offset=off, size=4, type=4, const_bytes=None))

        def validate():
            return guarded_pointer(va, symbol, body, target, data, image, {"guard": guard})

        self.assertEqual(validate(), {local: pointer})
        for off in (3, 10):
            target[off] ^= 8
            with self.assertRaises(ValueError):
                validate()
            target[off] ^= 8
        data[local] = (section, 4)
        with self.assertRaises(ValueError):
            validate()
        data[local] = (section, 0)
        segment.SizeOfRawData += 8
        with self.assertRaises(ValueError):
            validate()

    def test_thread_epoch_requires_both_runtime_writers(self):
        tls = SimpleNamespace(StartAddressOfRawData=0x1000, EndAddressOfRawData=0x1100)
        block = bytes.fromhex("00 00 00 80")
        header = bytes.fromhex("41 b8 40 00 00 00 48 8b 14 c8 8b 05 00 01 00 00 41 89 04 10")
        footer = bytes.fromhex("41 b9 40 00 00 00 4c 8b 04 d0 8b 05 60 01 00 00 43 89 04 01")

        def read(*records):
            data = iter(records)
            image = SimpleNamespace(DIRECTORY_ENTRY_TLS=SimpleNamespace(struct=tls),
                                    get_data=lambda rva, size: next(data))
            return thread_epoch_offset(image, 0)

        self.assertEqual(read(block, header, footer), 0x40)
        for bad in [(bytes(4), header, footer), (block, b"", footer), (block, header, b""),
                    (block, header[:-4], footer), (block, header, footer[:-4]),
                    (block, header, footer[:12] + bytes(4) + footer[16:])]:
            with self.assertRaises(ValueError):
                read(*bad)

    def test_allocator_signatures(self):
        resolve = check_data_refs.allocator_target
        for suffix in ("@@3PEAUIMemAlloc@@EA", "@ServerFactory@@3PEAUAllocator@1@EA"):
            self.assertEqual(resolve("?g_pMemAlloc" + suffix), 0x14D40B538)
        self.assertEqual(resolve("?CreateGlobalMemAlloc@@YAPEAUIMemAlloc@@XZ"), 0x140462930)
        self.assertEqual(resolve("?SizedDelete@@YAXPEAX_K@Z"), 0x14117FCF0)
        self.assertIsNone(resolve("?g_pMemAlloc@@YAPEAUIMemAlloc@@XZ"))
        self.assertIsNone(resolve("?SizedDelete@@YAXPEAX@Z"))

    def test_unit_conflict_stops_checkpoint_without_json_report(self):
        root = self.path.parent
        (root / "config").mkdir()
        (root / "config/registration_arrays.tsv").touch()
        (root / "config/static_guards.tsv").touch()
        (root / "config/datamap_cleanup.tsv").touch()
        source = root / "src" / "sample.cpp"
        source.parent.mkdir()
        source.touch()
        obj = root / "obj" / "sample.obj"
        obj.parent.mkdir()
        obj.touch()
        image = SimpleNamespace(OPTIONAL_HEADER=SimpleNamespace(ImageBase=0x140000000), sections=[],
                                parse_data_directories=lambda **kw: None,
                                get_data=lambda offset, size: bytes(size))
        config = dict(binary_path="sample.exe", paths=dict(src_dir="src", build_dir="."))
        directives = [dict(va="0x140001000", symbol="a"), dict(va="0x140001010", symbol="b")]
        reloc = dict(target="state", const_bytes=None, offset=0, type=4, undefined_external=False)
        bodies = {name: dict(bytes=bytes(4), relocs=[reloc]) for name in ("a", "b")}
        args = ["check_data_refs", "--all-coff", "--resolved-only", "--report", str(root / "log")]
        with (patch.object(vm, "ROOT", root), patch.object(vm, "load_config", return_value=config),
              patch.object(vm, "collect_live_src_symbols", return_value={}),
              patch.object(vm, "parse_directives", return_value=([], [], False, directives)),
              patch.object(vm, "parse_coff_obj", return_value=bodies),
              patch.object(check_data_refs.pefile, "PE", return_value=image),
              patch.object(sys, "argv", args), patch.object(sys, "stdout", new_callable=io.StringIO) as out):
            with self.assertRaises(SystemExit) as error:
                check_data_refs.main()
            self.assertEqual(error.exception.code, 1)
            self.assertIn("conflicting bases for state", out.getvalue())
            bodies["b"]["bytes"] = (16).to_bytes(4, "little")
            check_data_refs.main()

            # A second object may have independent local storage with the same
            # name. An undefined external must agree across both objects.
            source.with_name("other.cpp").touch()
            obj.with_name("other.obj").touch()
            bodies["b"]["bytes"] = bytes(4)
            vm.parse_directives.side_effect = lambda path: (
                [], [], False, [directives[int(path.name == "other.cpp")]])
            check_data_refs.main()
            reloc["undefined_external"] = True
            with self.assertRaises(SystemExit) as error:
                check_data_refs.main()
            self.assertEqual(error.exception.code, 1)
            self.assertIn("External linkage conflicting bases for state", out.getvalue())

    def test_inconsistent_unresolved_offsets(self):
        bases = {}
        code = bytes.fromhex("00 04 00 00 00 fc ff ff ff")
        self.assertIsNone(conflicting_base(bases, "state", 0x1004, code, 1))
        self.assertIsNone(conflicting_base(bases, "state", 0xffc, code, 5))
        self.assertIsNone(conflicting_base(bases, "other", 0x1010, code, 1))
        self.assertEqual(conflicting_base(bases, "state", 0x1000, code, 5), (0x1000, 0x1004))

    def test_private_function_identity(self):
        d = dict(va="0x1401f95e0", symbol="WriteOneBit_1401F95E0", linkage="internal")
        decorated = "?WriteOneBit_1401F95E0@?A0x465de1cd@src_m0@@YAXPEAUBitWriter@12@I@Z"
        entry = (0x1020, 1, decorated, False)
        roots = {"Pack": 0x1000}
        self.assertEqual(vm.linked_internal_entries([d], [entry], roots),
                         {d["symbol"]: (entry[0], decorated)})
        self.assertEqual(named_function_address(decorated), int(d["va"], 16))
        for entries in ([], [entry, entry], [entry, (0x1020, 1, "Alias", False)],
                        [(0x1000, 1, decorated, False)],
                        [(0x1020, 1, decorated, True)], [(0x1020, 2, decorated, False)]):
            with self.subTest(entries=entries), self.assertRaises(ValueError):
                vm.linked_internal_entries([d], entries, roots)
        with self.assertRaises(ValueError):
            vm.linked_internal_entries([dict(d, va="0x1401f95e1")], [entry], roots)

    def test_rounding_keeps_drafts_below_exact(self):
        body = bytes(30000)
        self.assertEqual(vm.compare_bytes(body, body, body)["match_pct"], 100.0)
        result = vm.compare_bytes(body, body[:-1] + b"X", body)
        self.assertFalse(result["exact"])
        self.assertEqual(result["match_pct"], 99.99)

    def test_worker_batch_aggregation(self):
        totals = workers.batch_totals([
            ({1}, (5, 7)), ({2}, (5, 7)), ({1, 2}, (5, 7)), ({3}, (None, 4))
        ])
        self.assertEqual(totals, dict(reported_batches=2, reported_attempts=5,
                                      reported_elapsed_seconds=11, incomplete_batches=1))

    def test_worker_ambiguous_and_missing_claims(self):
        claims = [("a", 11, 1, 2, 1), ("b", 11, 2, 3, 4), ("b", 12, 3, 5, 6)]
        with patch.object(workers, "snapshot", side_effect=[{10: 4}, {10: 4, 11: 7, 12: 2, 13: 1}]), \
                patch.object(workers, "win_batches", return_value=claims), \
                patch.object(workers, "checkpoint_metadata", return_value={}):
            report = workers.compare("base", "head")
        self.assertEqual(report["totals"]["verified_bytes"], 10)
        self.assertIsNone(report["totals"]["verified_bytes_per_hour"])
        self.assertEqual([x["workers"] for x in report["unassigned"]], [["a", "b"], []])
        self.assertEqual(report["workers"]["b"]["verified_bytes"], 2)
        self.assertNotIn("a", report["workers"])

    def test_context_action_credit(self):
        meta = {"image_base": "0x140000000"}
        src = "src/particles/particle_ops.cpp"
        before = dict(meta=meta, functions=[[0xb562c0, 41, 10, 0],
                                             [0xb562e9, 50, 10, 2, "", src]])
        after = dict(meta=meta, functions=[[0xb562c0, 91, 10, 2, "", src]])
        with patch("subprocess.check_output", return_value=b"// @decomp va=0x140b562e9"):
            self.assertEqual(source_delta("HEAD", before, after),
                             (set(), 41, 0, {"0x140b562c0"}))
        with patch.object(workers, "git", side_effect=[json.dumps(d) for d in
                                                      (before, after, before, after)]), \
                patch.object(workers, "win_batches", return_value=[("main", 0x140b562c0, 1, 2, 3)]), \
                patch.object(workers, "checkpoint_metadata", return_value={}):
            report = workers.compare("base", "head")
        self.assertEqual(report["totals"]["verified_functions"], 0)
        self.assertEqual(report["totals"]["verified_bytes"], 41)
        self.assertEqual(report["workers"]["main"]["verified_bytes"], 41)

    def test_rank_only_current_boundaries(self):
        functions = [dict(va="0x10A", size=125)]
        live = dict(va="0x10a", target_size=125)
        interior = dict(va="0x11e", target_size=110)
        stale = dict(va="0x10a", target_size=130)
        self.assertEqual(current_drafts([interior, live, stale], functions), [live])

    def test_rank_shifted_drafts(self):
        code = bytes(range(100))
        self.assertEqual(edit_cost(code, code, bytes(100)), 0)
        self.assertEqual(edit_cost(code, code[1:], bytes(99)), 1)
        self.assertEqual(edit_cost(code, b"\xff" + code, bytes(101)), 1)
        self.assertEqual(edit_cost(b"abc", b"aXc", bytes(3)), 2)
        self.assertEqual(edit_cost(b"abc", b"aXc", b"\0\1\0"), 0)
        self.assertEqual(edit_cost(b"abc", b"aXbc", b"\0\1\0\0"), 1)
        self.assertEqual(edit_cost(b"aa", b"aaa", bytes(3)), 1)
        self.assertEqual(edit_cost(b"", b"", bytes()), 0)
        with self.assertRaises(ValueError):
            edit_cost(b"a", b"a", bytes())

    def test_moving_link_targets(self):
        old = {"block": 0x1000, "neighbor": 0x11000}
        new = {"block": 0x11000, "neighbor": 0x1000}
        movement = audit_linked_refs.movement_index(old, new)
        # The same large addend crosses a symbol boundary in the first image.
        a, b = old["block"] + 0x18000, new["block"] + 0x18000
        self.assertEqual(movement[b - a], "block")
        with self.assertRaises(ValueError):
            audit_linked_refs.movement_index(old, old)
        with self.assertRaisesRegex(ValueError, "Ambiguous movement"):
            audit_linked_refs.movement_index(old, {k: v + 16 for k, v in old.items()})
        validate = audit_linked_refs.validate
        rows = [("state", 0x140001000, "read"), ("state", 0x140001001, "write")]
        with self.assertRaises(ValueError):
            validate(rows, {})
        with self.assertRaises(ValueError):
            validate(rows, {"state": 0x140001000})
        self.assertEqual(validate(rows[:1], {"state": 0x140001000})[0], 1)
        self.assertEqual(validate(rows[:1], {})[0], 0)

    def test_private_caller_chain(self):
        ds = [dict(symbol="outer"), dict(symbol="inner", caller="outer")]
        private = {"outer": (16, "?outer"), "inner": (32, "?inner")}
        refs = {"root": {private["outer"]}, "outer": {private["inner"]}}
        vm.check_private_callers(ds, private, {"root"}, refs)
        with self.assertRaises(ValueError):
            vm.check_private_callers(ds, private, {"root"}, {"outer": refs["outer"]})
        ds[0]["caller"] = "inner"
        with self.assertRaises(ValueError):
            vm.check_private_callers(ds, private, {"root"}, dict(refs, inner=refs["root"]))

    def test_linked_tree_guard(self):
        self.path.write_text((vm.ROOT / "src/engine/engine_name_tree.cpp").read_text())
        self.assertEqual(self.tool("verify_match.py", "--check-only").returncode, 0)
        self.assertEqual(self.tool("audit_relocs.py", "--compile", "--strict").returncode, 0)
        obj = audit_object_path(self.path, vm.ROOT / "src", vm.ROOT / "build/obj")
        dll, link_map = obj.with_suffix(".ltcg.dll"), obj.with_suffix(".ltcg.map")
        ds = vm.parse_directives(self.path)[3]
        name = "TreeLinks_14026E7C0"
        va = 0x14026E7C0
        body = vm.parse_ltcg_dll(dll, link_map, ds)[name]
        with pefile.PE(str(vm.ROOT / vm.load_config()["binary_path"]), fast_load=True) as target:
            code = target.get_data(va - target.OPTIONAL_HEADER.ImageBase, len(body["bytes"]))
        with pefile.PE(str(dll), fast_load=True) as image:
            def check(data, guard):
                return linked_guard_targets(va, data, code, [guard], link_map, name, image)
            self.assertEqual(list(check(body, 0x16992CFFC).values()), [0x16992CFFC])
            with self.assertRaises(ValueError):
                check(body, 0x16992CFF8)
            damaged = bytearray(body["bytes"])
            offset = next(r["offset"] for r in body["relocs"] if r["target"].startswith("?$TSS"))
            damaged[offset] ^= 1
            with self.assertRaises(ValueError):
                check(dict(body, bytes=damaged), 0x16992CFFC)

    def test_private_cpp_calls(self):
        source = (vm.ROOT / "src/game/client/client_record_sort.cpp").read_text()
        self.path.write_text(source)
        self.assertEqual(self.tool("verify_match.py", "--check-only").returncode, 0)
        # Equal-sized constructor and assignment bodies use different
        # addresses. Swapping both annotations must also fail the call audit.
        swapped = source.replace("0x1407b6500", "TEMP").replace(
            "0x1407b6610", "0x1407b6500").replace("TEMP", "0x1407b6610")
        self.path.write_text(swapped)
        self.assertNotEqual(self.tool("audit_relocs.py", "--compile", "--strict").returncode, 0)
        code = b"\xe8\x00\x00\x00\x00"
        mask = b"\x00\x01\x01\x01\x01"
        branch = dict(offset=1, expected_disp=-32)
        target = b"\xe8" + struct.pack("<i", -32)
        self.assertTrue(vm.compare_bytes(target, code, mask, [branch])["exact"])
        self.assertFalse(vm.compare_bytes(code, code, mask, [branch])["exact"])

    def test_private_activity_writer(self):
        source = (vm.ROOT / "src/engine/activity.cpp").read_text()
        self.assertIn("linkage=internal", source)
        self.path.write_text(source)
        self.assertEqual(self.tool("verify_match.py", "--check-only").returncode, 0)
        self.assertEqual(self.tool("audit_relocs.py", "--compile", "--strict").returncode, 0)
        self.path.write_text(source.replace("buffer + 0x4000", "buffer + 0x3000"))
        self.assertNotEqual(self.tool("verify_match.py", "--check-only").returncode, 0)
        self.path.write_text(source.replace("Mtx_Lock_141159080", "Mtx_Lock_1411590E0"))
        self.assertNotEqual(self.tool("audit_relocs.py", "--compile", "--strict").returncode, 0)

    def test_external_linkage(self):
        from collections import defaultdict

        uses = defaultdict(lambda: defaultdict(list))

        def add(va, address, addend, external=True):
            operand = dict(offset=0, type=4, undefined_external=external, target="slot")
            code = struct.pack("<i", addend)
            target = struct.pack("<i", address + addend - va - 4)
            check_data_refs.record_external(uses, operand, code, target, 0, va)

        add(0x100, 0x300, 8)
        add(0x200, 0x300, -4)
        add(0x250, 0x400, 0, external=False)
        self.assertEqual(uses["slot"][0x300], ["0x100+0x0", "0x200+0x0"])
        self.assertFalse(check_data_refs.unit_conflicts("externals", uses))
        add(0x280, 0x400, 8)
        conflicts = check_data_refs.unit_conflicts("externals", uses)
        self.assertEqual(len(conflicts), 1)
        self.assertEqual(conflicts[0]["symbol"], "slot")
        self.assertEqual(set(conflicts[0]["bases"]), {"0x300", "0x400"})

    def test_literal_targeting_writable_data(self):
        source = (vm.ROOT / "src/game/client/c_script_bindings_4.cpp").read_text()
        self.assertIn("&g_ZeroAngles_167215070", source)
        self.path.write_text(source.replace("&g_ZeroAngles_167215070",
                                            'reinterpret_cast<const Vector*>("cmd")'))
        self.assertEqual(self.tool("verify_match.py", "--check-only").returncode, 0)
        run = self.tool("audit_relocs.py", "--compile", "--strict")
        self.assertNotEqual(run.returncode, 0)
        self.assertIn("PE@0x167215070", run.stdout)

    def test_runtime_call_identity(self):
        cases = [
            ("engine/playlist_variables_large.cpp", 'strcmp(inherit, "defaults")',
             '_stricmp(inherit, "defaults")', "0x1411c3a50"),
            ("particles/particle_ops.cpp", "strncpy(g_KeyBuf_16A3038F0, input, keyLen)",
             "memcpy(g_KeyBuf_16A3038F0, input, keyLen)", "0x1411bd6d0"),
        ]
        for file, original, replacement, address in cases:
            with self.subTest(file=file):
                source = (vm.ROOT / "src" / file).read_text(encoding="utf-8")
                self.assertIn(original, source)
                self.path.write_text(source.replace(original, replacement), encoding="utf-8")
                # The call displacement is relocated, so the independent audit must catch it.
                self.assertEqual(self.tool("verify_match.py", "--check-only").returncode, 0)
                run = self.tool("audit_relocs.py", "--compile", "--strict")
                self.assertNotEqual(run.returncode, 0)
                self.assertIn("PE dst " + address, run.stdout)

    def test_permuter_stops_after_verified_batch(self):
        source = vm.ROOT / "src/game/client/rui_set_float.cpp"
        self.path.write_bytes(source.read_bytes())
        run = self.tool("auto_perm.py", "--flags-only", "--jobs", "2")
        self.assertEqual(run.returncode, 0, run.stderr)
        self.assertIn("Tested 2 unique variants", run.stdout)
        self.assertIn("EXACT!", run.stdout)

    def test_mixed_variant(self):
        self.path.write_text("""// @decomp va=0x1402702d0 symbol=Sum
struct Lump { unsigned reserved[2], size, tail[3]; };
extern "C" unsigned count;
extern "C" Lump lumps[];
extern "C" unsigned Sum()
{
    const unsigned n = count;
    unsigned total = 0;
    for (unsigned i = 0; i < n; ++i)
        total += lumps[i].size;
    return total;
}
// @decomp symbol=Other va=0x1408cee50
extern "C" int Other() { return 1; }
""")
        run = self.tool("auto_perm.py", "--flags-only", "--va", "0x1402702d0")
        self.assertEqual(run.returncode, 0, run.stderr)
        self.assertIn("Target only", run.stdout)
        self.assertNotIn("EXACT!", run.stdout)


if __name__ == "__main__":
    unittest.main()
