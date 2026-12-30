"""Check that a permuter batch shares inputs and keeps each draft isolated."""

from pathlib import Path
import tempfile
import unittest
from unittest.mock import Mock, patch

import auto_perm as ap


class SearchContextTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.context = ap.SearchContext.__new__(ap.SearchContext)
        context = self.context
        context.sizes = {0x1004: 2, 0x1007: 4}
        context.base = 0x1000
        context.raw = b"0123456789abcdef"
        context.image = Mock()
        context.image.get_data.side_effect = lambda start, n: context.raw[start:start+n]
        context.cl, context.env = "cl", {"test": "value"}
        context.sections, context.includes, context.flags = {}, [self.root], ["/O2"]

    def draft(self, name, address):
        path = self.root / (name + ".cpp")
        path.write_text(f"// @decomp va={address:#x} symbol={name}\nvoid {name}() {{}}\n")
        return path

    def test_independent_drafts(self):
        with patch.object(ap, "SearchContext", side_effect=AssertionError("Unexpected reload")):
            a = ap.Search(self.draft("A", 0x1004), "0x1004", context=self.context)
            a.env.clear()
            a.flags.clear()
            a.includes.clear()
            b = ap.Search(self.draft("B", 0x1007), None, context=self.context)
        self.assertIs(a.raw, b.raw)
        self.assertEqual(a.targets, {0x1004: b"45"})
        self.assertEqual(b.targets, {0x1007: b"789a"})
        self.assertEqual(b.env, {"test": "value"})
        self.assertEqual(b.flags, ["/O2"])
        self.assertEqual(b.includes, [self.root])
        self.assertEqual(b.directives[0]["symbol"], "B")
        self.assertIsNone(b.focus)

    def test_missing_address_stops_before_extraction(self):
        path = self.draft("Bad", 0x1010)
        with self.assertRaisesRegex(ValueError, "absent from function catalog.*0x1010"):
            ap.Search(path, None, context=self.context)
        self.context.image.get_data.assert_not_called()

    def test_default_loads_its_own_context(self):
        with patch.object(ap, "SearchContext", return_value=self.context) as load:
            single = ap.Search(self.draft("Single", 0x1004), None)
        load.assert_called_once_with()
        self.assertEqual(single.targets, {0x1004: b"45"})


if __name__ == "__main__":
    unittest.main()
