"""Integration checks for the matching and promotion tools. Run with Python from the repository root."""

import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

import verify_match as vm


class MatchingTools(unittest.TestCase):
    def setUp(self):
        work = vm.ROOT / "build" / "wip"
        work.mkdir(parents=True, exist_ok=True)
        tmp = tempfile.TemporaryDirectory(dir=work)
        self.addCleanup(tmp.cleanup)
        self.path = Path(tmp.name) / "check.cpp"

    def tool(self, script, *args):
        cmd = [sys.executable, str(vm.ROOT / "tools" / script), *args, str(self.path)]
        return subprocess.run(cmd, cwd=vm.ROOT, capture_output=True, text=True)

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
