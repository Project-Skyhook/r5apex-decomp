import unittest

from classify_drafts import classify
import verify_match as vm


class DraftClassification(unittest.TestCase):
    def compare(self, left, right, mask=None):
        a, b = bytes.fromhex(left), bytes.fromhex(right)
        result = vm.compare_bytes(a, b, mask or bytes(len(b)))
        return classify(a, b, result)

    def test_two_branches_and_alignment_padding(self):
        group, changes = self.compare("74027300c3", "74007301c3cc")
        self.assertEqual(group, "branch-target")
        self.assertEqual([x["offset"] for x in changes], ["0x0", "0x2"])
        self.assertEqual(changes[0]["target"], "je 4")
        self.assertEqual(changes[0]["draft"], "je 2")

    def test_do_not_count_relocated_call_displacement(self):
        mask = bytes([0, 1, 1, 1, 1, 0, 0])
        group, changes = self.compare("e8010203047402", "e8000000007403", mask)
        self.assertEqual(group, "branch-target")
        self.assertEqual([x["offset"] for x in changes], ["0x5"])

    def test_different_jump_conditions_are_not_target_changes(self):
        self.assertEqual(self.compare("7400", "7500")[0], "opcode")
        self.assertEqual(self.compare("ffe0", "ffe1")[0], "operand")
        self.assertEqual(self.compare("7400ffe0", "7401ffe1")[0], "mixed")

    def test_instruction_boundaries_and_incomplete_results(self):
        self.assertEqual(self.compare("31c0", "90c3")[0], "layout")
        self.assertEqual(self.compare("90", "90c3")[0], "length")
        self.assertEqual(self.compare("7400" * 9, "7401" * 9)[0], "incomplete")
        self.assertEqual(self.compare("74000f", "740146")[0], "undecoded")

    def test_exact_bytes_are_only_a_review_candidate(self):
        self.assertEqual(self.compare("c3", "c3"), ("review", []))
        self.assertEqual(classify(b"", b"", {"exact": False, "const_mismatches": [1]}),
                         ("constant", []))


if __name__ == "__main__":
    unittest.main()
