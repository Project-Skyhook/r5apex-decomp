import unittest
from unittest.mock import Mock

from find_easy_unmatched import count_callers


class CountCallersTests(unittest.TestCase):
    def test_count_distinct_live_callers_only(self):
        decoder = Mock()
        decoder.disasm_lite.side_effect = [
            [(0, 5, "call", "0x3000"), (5, 5, "call", "0x3000"),
             (10, 2, "jmp", "0x1002"), (12, 2, "call", "rax")],
            [(0, 5, "jmp", "0x3000"), (5, 2, "je", "0x4000")]]
        rows = [dict(va=hex(va), size=16) for va in (0x1000, 0x1010, 0x1020, 0x2000)]
        counts = count_callers(rows, {0x1000, 0x1010, 0x2000}, 0x1000, bytes(48), decoder)
        self.assertEqual(counts, {0x3000: 2})
        self.assertEqual(decoder.disasm_lite.call_count, 2)
