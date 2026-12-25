#!/usr/bin/env python3
"""stdlib unittest tests for tools/check_function_names.py.

Two kinds of test:
  * fixtures: what the scanner finds (and must skip) in small C snippets, and the verdict for each kind of name;
  * proof on the game code: every function body at file scope in MoM/src and MoX/src (a `{` at depth 0 right after a `)`)
    is reported as a definition, so a name the scanner cannot see cannot slip past the check.

Run from the repo root:
    python3 -m unittest tools/tests/test_check_function_names.py
    python3 tools/tests/test_check_function_names.py
"""

import os
import re
import sys
import unittest

TESTS_DIR = os.path.dirname(os.path.abspath(__file__))
TOOLS_DIR = os.path.dirname(TESTS_DIR)
sys.path.insert(0, TOOLS_DIR)
import check_function_names as tool  # noqa: E402


def names(text):
    return [(name, kind) for _line, name, kind in tool.functions_in(text)]


class ScannerTests(unittest.TestCase):

    def test_definition_and_declaration(self):
        text = "int16_t Get_Thing(int16_t a);\nvoid Do_Thing(void)\n{\n    Get_Thing(1);\n}\n"
        self.assertEqual(names(text), [("Get_Thing", "decl"), ("Do_Thing", "def")])

    def test_line_numbers(self):
        text = "\n\nvoid Do_Thing(void)\n{\n}\n"
        self.assertEqual(tool.functions_in(text), [(3, "Do_Thing", "def")])

    def test_multi_line_parameters_and_pointer_return(self):
        text = "SAMB_ptr * Allocate_It(\n    int16_t a,\n    int16_t b)\n{\n    return 0;\n}\n"
        self.assertEqual(names(text), [("Allocate_It", "def")])

    def test_calls_inside_bodies_are_not_functions(self):
        text = "void A_B(void)\n{\n    if(x) { C_D(1); }\n    while(E_F()) { }\n}\n"
        self.assertEqual(names(text), [("A_B", "def")])

    def test_function_pointer_and_typedef_are_skipped(self):
        text = "void (*draw_fn)(int16_t x);\ntypedef void (*Fn_Type)(void);\nstruct s { void (*cb)(void); };\n"
        self.assertEqual(names(text), [])

    def test_initializer_call_is_skipped(self):
        text = "int16_t x = Compute_It(3);\nSAMB_ptr p = (SAMB_ptr)Get_It(2);\n"
        self.assertEqual(names(text), [])

    def test_comments_strings_and_preprocessor_are_blanked(self):
        text = ('// void bad_comment(void);\n/* void bad_block(void) { } */\n#define bad_macro(x) ((x) + 1)\n'
                'char * s = "void bad_string(void) {";\nvoid Good_One(void);\n')
        self.assertEqual(names(text), [("Good_One", "decl")])

    def test_extern_c_block_counts_as_file_scope(self):
        text = '#ifdef __cplusplus\nextern "C" {\n#endif\nvoid In_Extern_C(void);\n#ifdef __cplusplus\n}\n#endif\nvoid After_It(void);\n'
        self.assertEqual(names(text), [("In_Extern_C", "decl"), ("After_It", "decl")])

    def test_comma_separated_declarations(self):
        self.assertEqual(names("void First_One(void), Second_One(int16_t a);\n"), [("First_One", "decl")])


class JudgeTests(unittest.TestCase):

    def verdict(self, name, moo2=()):
        return tool.judge(name, set(moo2))

    def test_proper_snake_case_passes(self):
        for name in ("Simulate_World_Map_Generation", "EMM_MapnWrite", "PageFlip_Dissolve", "VGA_DAC_Write", "PSTRM", "Draw", "Get_Map_2"):
            self.assertEqual(self.verdict(name), ("ok", ""), name)

    def test_lower_case_piece_is_case(self):
        for name in ("get_thing", "Square_Food_x2", "gfopen", "Random_at"):
            self.assertEqual(self.verdict(name), ("bad", "case"), name)

    def test_markers(self):
        for name in ("Move_Path_Build__NIU", "Thing__WIP", "EMM_ReleaseHandle__SUTB", "Surveyor_Font__1", "UU_EMM_Data_Mark", "NIU_Thing"):
            self.assertEqual(self.verdict(name), ("bad", "marker"), name)

    def test_leading_trailing_and_empty_pieces(self):
        self.assertEqual(self.verdict("_sub_6ED5D_Draw"), ("bad", "leading_"))
        self.assertEqual(self.verdict("Draw_Mouse_On_Page_"), ("allowed", "variant"))
        self.assertEqual(self.verdict("draw_Page_"), ("bad", "case"))
        self.assertEqual(self.verdict("Thing__WIP_"), ("bad", "marker"))
        self.assertEqual(self.verdict("BLASTER__board_ID"), ("bad", "empty_"))

    def test_exceptions(self):
        self.assertEqual(self.verdict("s001p11_empty_function"), ("allowed", "empty"))
        self.assertEqual(self.verdict("o058p13_empty_function"), ("allowed", "empty"))
        self.assertEqual(self.verdict("MGC_s001p11_empty_function"), ("allowed", "empty"))
        self.assertEqual(self.verdict("s01p11_empty_function"), ("bad", "case"))
        self.assertEqual(self.verdict("o108p1_empty_function"), ("bad", "case"))
        self.assertEqual(self.verdict("s001p11_empty_function_MGC"), ("bad", "case"))
        self.assertEqual(self.verdict("load_global_timbre"), ("allowed", "extern"))
        self.assertEqual(self.verdict("board_ID"), ("allowed", "extern"))
        self.assertEqual(self.verdict("AIL_play_sequence"), ("allowed", "extern"))
        self.assertEqual(self.verdict("main"), ("allowed", "extern"))
        self.assertEqual(self.verdict("strcasecmp"), ("allowed", "extern"))
        self.assertEqual(self.verdict("load_thing", moo2=["load_thing"]), ("allowed", "moo2"))
        self.assertEqual(self.verdict("Player_Colony_Autobuild_", moo2=["Player_Colony_Autobuild_"]), ("allowed", "moo2"))


class GameCodeProof(unittest.TestCase):

    def test_every_function_body_is_found(self):
        missed = []
        for rel in tool.source_files(["MoM/src", "MoX/src"]):
            if not rel.endswith(".c"):
                continue
            with open(os.path.join(tool.REPO, rel), "rb") as f:
                text = f.read().decode("latin-1")
            s = tool.strip_c(text)
            defs = {line for line, _name, kind in tool.functions_in(text) if kind == "def"}
            depth = 0
            extern_c = []
            start = 0
            for i, c in enumerate(s):
                if c == "{":
                    if re.search(r"\bextern\s*$", s[start:i]):
                        extern_c.append(depth)
                        start = i + 1
                        continue
                    if depth == 0:
                        j = i - 1
                        while j >= 0 and s[j] in " \t\r\n":
                            j -= 1
                        if j >= 0 and s[j] == ")":
                            k = j
                            level = 0
                            while k >= 0:
                                if s[k] == ")":
                                    level += 1
                                elif s[k] == "(":
                                    level -= 1
                                    if level == 0:
                                        break
                                k -= 1
                            line = s.count("\n", 0, k) + 1
                            if not any(abs(line - d) <= 2 for d in defs):
                                missed.append("%s:%d" % (rel, line))
                    depth += 1
                    start = i + 1
                elif c == "}":
                    if extern_c and extern_c[-1] == depth:
                        extern_c.pop()
                    else:
                        depth -= 1
                    start = i + 1
                elif c == ";":
                    start = i + 1
        self.assertEqual(missed, [])


if __name__ == "__main__":
    unittest.main()
