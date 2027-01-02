import unittest

from audit_relocs import named_function_address


class MemberAddresses(unittest.TestCase):
    def test_public_member_returning_struct(self):
        method = "?Find_140480190@SymbolTable@PhysicsNames@@QEAA?AUSymbol@2@PEBD@Z"
        self.assertEqual(named_function_address(method), 0x140480190)
        for invalid in (method.replace("QEAA", "W7EAA"), method + "+4",
                        method.replace("@SymbolTable@PhysicsNames@", "@"),
                        "?Find@SymbolTable@@QEAA?AUSymbol_140480190@@PEBD@Z"):
            with self.subTest(symbol=invalid):
                self.assertIsNone(named_function_address(invalid))
