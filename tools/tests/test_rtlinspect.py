"""Run with python3 -m unittest discover -s tools/tests. No game files needed."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import rtlinspect

DUMP = """;; Function void AVlad::Unk7F0F0EF8()
(insn 1 0 2 (set (reg:SI 3 r3) (const_int 0)))
;; Function void AVlad::Set(int)
(insn 1 0 2 (set (reg:SI 3 r3) (const_int 1)))
;; Function void AVlad::Set(float)
(insn 1 0 2 (set (reg:SI 3 r3) (const_int 2)))
"""


class FunctionLookupTests(unittest.TestCase):
    def test_readable_name(self):
        cases = {
            "Unk7F0F0EF8__5AVlad": "AVlad::Unk7F0F0EF8(",
            "Get__CQ23Foo3Bari": "Foo::Bar::Get(",
            "__12TUnk7F21B410P14ANTWorldEntityPCc": "TUnk7F21B410::TUnk7F21B410(",
            "_._Q23Foo3Bar": "Foo::Bar::~Bar(",
            "Foo__Fi": None,  # a free function: its plain name already matches
            "AVlad::Set": None,
            "fn_7F065CCC": None,
        }
        for mangled, readable in cases.items():
            self.assertEqual(rtlinspect.readable_name(mangled), readable, mangled)

    def test_mangled_name_finds_the_function(self):
        self.assertIn("const_int 0", rtlinspect.extract_function(DUMP, "Unk7F0F0EF8__5AVlad"))

    def test_mangled_name_of_an_overload_is_not_guessed(self):
        with self.assertRaises(SystemExit) as e:
            rtlinspect.extract_function(DUMP, "Set__5AVladi")
        self.assertIn("2 overloads", str(e.exception))
        self.assertIn("const_int 2", rtlinspect.extract_function(DUMP, "Set(float"))

    def test_query_that_is_not_a_regex(self):
        with self.assertRaises(SystemExit) as e:
            rtlinspect.extract_function(DUMP, "Nope(int")
        self.assertIn("no function matching", str(e.exception))


if __name__ == "__main__":
    unittest.main()
