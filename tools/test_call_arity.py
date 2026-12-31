"""Regression checks for argument-count review of direct calls."""

import unittest

from audit_call_arity import conflicts, scan


class CallArityTests(unittest.TestCase):
    def test_forwarded_parameters(self):
        sources = [
            ("view.cpp", "void f() { MatrixIdentity_1404323E0(&m); }"),
            ("light.cpp", "void g() { ViewMatrix_1404323e0(m, origin, angles); }"),
        ]
        group, = conflicts(sources, {"view.cpp"})
        self.assertEqual(group["va"], "0x1404323e0")
        self.assertEqual([r["count"] for r in group["sites"]], [1, 3])
        self.assertEqual(list(conflicts(sources, {"other.cpp"})), [])
        sources[0] = ("view.cpp", "void f() { ViewMatrix_1404323E0(&m, origin, angles); }")
        self.assertEqual(list(conflicts(sources)), [])

    def test_literals_and_nested_calls(self):
        text = '''// Do_140123456();
        /* Do_140123456(1, 2); */
        return Do_140123456(A{1,2}, B(1,2), "x,y", x->p[2], ')');
        '''
        (_, item), = scan("f", text)
        self.assertEqual((item["line"], item["count"], item["kind"]), (3, 5, "call"))

    def test_address_only_and_variable_arity(self):
        text = '''extern "C" void Callback_140123456();
        extern "C" void Format_140123480(const char*, ...);
        extern int Default_140123490(int value = 0);
        void f() {
            Fn_140123456(p);
            Format_140123480("a"); Format_140123480("b", 2);
            Default_140123490(); Default_140123490(3);
        }'''
        self.assertEqual(list(conflicts([("a", text)])), [])

    def test_definition_and_unparseable_input(self):
        text = '''extern "C" int Fn_140123456(int a, int b) { return a + b; }
        int f() { return Alias_140123456(3); }
        Bad_140123456(a[1), b);
        Bad_140123456(A<int, int>());
        '''
        group, = conflicts([("x", text)])
        self.assertEqual([r["kind"] for r in group["sites"]], ["definition", "call"])
        self.assertEqual([r["count"] for r in group["sites"]], [2, 1])
