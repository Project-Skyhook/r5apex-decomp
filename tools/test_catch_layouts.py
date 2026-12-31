import struct
import unittest

import audit_catch_layouts as audit


class CatchLayouts(unittest.TestCase):
    def setUp(self):
        self.directory = {0x10: (0x20, 0x100), 0x500: (0x520, 0x600)}
        self.raw = {
            0x100: bytes((0x19, 0, 3, 0)),
            0x10c: struct.pack("<II", 0x700, 0x200),
            0x200: struct.pack("<5I", 0x19930522, 0, 0, 1, 0x300),
            0x300: struct.pack("<5I", 0, 0, 1, 1, 0x400),
            0x400: struct.pack("<5I", 0, 0, 0, 0x500, 0),
        }
        self.index = object.__new__(audit.HandlerIndex)
        self.index.base = 0x140000000
        self.index.entries = self.directory
        self.index.pe = self

    def get_data(self, addr, length):
        return self.raw[addr][:length]

    def inspect(self, symbol="Example", prologue="Example$catch$4", length=19):
        sections = {
            prologue: {"bytes": bytes(13)},
            "__catch$" + symbol + "$0": {"bytes": bytes(length)},
        }
        return audit.inspect_function(self.index, dict(va="0x140000010", symbol=symbol), sections)

    def test_odd_unwind_count_and_block_number(self):
        result = self.inspect()
        self.assertEqual(result["handler"], "0x140000500")
        self.assertEqual(result["status"], "same_length")

    def test_extra_load(self):
        result = self.inspect(length=23)
        self.assertEqual(result["status"], "different_length")
        self.assertEqual((result["compiled"], result["target"]), (36, 32))

    def test_cpp_label(self):
        symbol = "?Example@@YAXXZ"
        self.assertEqual(self.inspect(symbol, "?catch$0@?0?" + symbol + "@4HA")["status"],
                         "same_length")

    def test_incomplete_pair(self):
        self.assertEqual(self.inspect(prologue="Other$catch$4")["status"], "unsupported")

    def test_chained_and_multiple_handlers(self):
        self.raw[0x100] = bytes((0x21, 0, 3, 0))
        self.assertEqual(self.inspect()["status"], "unsupported")
        self.raw[0x100] = bytes((0x19, 0, 3, 0))
        self.raw[0x300] = struct.pack("<5I", 0, 0, 1, 2, 0x400)
        self.assertEqual(self.inspect()["status"], "unsupported")
