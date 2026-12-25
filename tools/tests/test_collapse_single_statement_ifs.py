#!/usr/bin/env python3
"""stdlib unittest tests for tools/collapse_single_statement_ifs.py.

Two kinds of test:
  * fixtures: each case's exact expected output, including every case the tool must leave alone;
  * proof on the whole tree: for every .c / .h under MoM/src, MoX/src, STU/src, src and platform, the tool's output has
    the same C token stream as the input (so it changed whitespace only), and running the tool a second time changes
    nothing (it is idempotent).

The token stream counts a newline as a token only where C gives it meaning: at the end of a `//` comment and at the end
of a preprocessor line.  A tool that joined `y; // note` and `}` onto one line would put the brace inside the comment;
that changes this stream, so the proof catches it.

Run from the repo root:
    python3 -m unittest tools/tests/test_collapse_single_statement_ifs.py
    python3 tools/tests/test_collapse_single_statement_ifs.py
"""

import glob
import os
import re
import sys
import unittest

TESTS_DIR = os.path.dirname(os.path.abspath(__file__))
TOOLS_DIR = os.path.dirname(TESTS_DIR)
REPO_DIR = os.path.dirname(TOOLS_DIR)
sys.path.insert(0, TOOLS_DIR)
import collapse_single_statement_ifs as tool  # noqa: E402

SOURCE_DIRS = ('MoM/src', 'MoX/src', 'STU/src', 'src', 'platform')

TOKEN_RE = re.compile(
    r'(?P<directive>^[ \t]*\#(?:[^\n]*\\\r?\n)*[^\n]*)'
    r'|(?P<line_comment>//[^\n]*)'
    r'|(?P<block_comment>/\*.*?\*/)'
    r'|(?P<string>"(?:\\.|[^"\\\n])*")'
    r'|(?P<char>\'(?:\\.|[^\'\\\n])*\')'
    r'|(?P<word>[A-Za-z_0-9.]+)'
    r'|(?P<space>\s+)'
    r'|(?P<other>.)',
    re.M | re.S,
)


def c_tokens(src):
    """The C token stream, with an end-of-line marker after each `//` comment and each preprocessor line."""
    src = src.replace('\r\n', '\n')
    tokens = []
    for m in TOKEN_RE.finditer(src):
        kind = m.lastgroup
        if kind == 'space':
            continue
        if kind == 'directive':
            tokens.append(m.group(0).strip())
            tokens.append('<EOL>')
        elif kind == 'line_comment':
            tokens.append(m.group(0).rstrip())
            tokens.append('<EOL>')
        else:
            tokens.append(m.group(0))
    return tokens


def run(src):
    out, _joined, _collapsed = tool.transform(src)
    return out


class Fixtures(unittest.TestCase):

    def check(self, before, after):
        self.assertEqual(run(before), after)
        self.assertEqual(c_tokens(before), c_tokens(after))
        self.assertEqual(run(after), after, 'second run must change nothing')

    def unchanged(self, src):
        self.check(src, src)

    def test_if_body(self):
        self.check('    if(x > 4)\n    {\n        x = 4;\n    }\n', '    if(x > 4) { x = 4; }\n')

    def test_else_if_and_else(self):
        self.check(
            'if(a == 1)\n{\n    b = 2;\n}\nelse if(a == 2)\n{\n    b = 3;\n}\nelse\n{\n    b = 4;\n}\n',
            'if(a == 1) { b = 2; }\nelse if(a == 2) { b = 3; }\nelse { b = 4; }\n',
        )

    def test_chain_with_a_block_if_stays_whole(self):
        self.unchanged('if(a == 1)\n{\n    x = 1;\n    y = 2;\n}\nelse\n{\n    b = 4;\n}\n')

    def test_chain_with_a_block_else_stays_whole(self):
        self.unchanged('if(a == 1)\n{\n    b = 2;\n}\nelse\n{\n    x = 1;\n    y = 2;\n}\n')

    def test_chain_with_a_block_middle_branch_stays_whole(self):
        self.unchanged('if(a == 1)\n{\n    b = 2;\n}\nelse if(a == 2)\n{\n    x = 1;\n    y = 2;\n}\nelse\n{\n    b = 4;\n}\n')

    def test_or_condition_on_one_line(self):
        self.check('if((a == 1) || (c == 2))\n{\n    return;\n}\n', 'if((a == 1) || (c == 2)) { return; }\n')

    def test_vertical_condition_joined_then_collapsed(self):
        self.check('    if(\n        (a == 1) &&\n        (c == 2)\n    )\n    {\n        return;\n    }\n', '    if((a == 1) && (c == 2)) { return; }\n')

    def test_old_vertical_style_operator_on_its_own_line(self):
        self.check('if(\n    (a == 1)\n    ||\n    (c == 2)\n)\n{\n    return 1;\n}\n', 'if((a == 1) || (c == 2)) { return 1; }\n')

    def test_nested_vertical_condition_joined(self):
        # found on SOUND.c's Audio_Uninit: an inner group's `)` alone on a line is not the end of the condition
        self.check(
            '    if(\n        (\n            (a != 0)\n            ||\n            (b != 0)\n        )\n        &&\n        (c != 0)\n    )\n    {\n        Shut_Down(NULL);\n    }\n',
            '    if(((a != 0) || (b != 0)) && (c != 0)) { Shut_Down(NULL); }\n',
        )

    def test_vertical_condition_joined_but_body_too_long_for_one_line(self):
        body = 'Do_Something(' + ', '.join(['argument_{}'.format(n) for n in range(12)]) + ');'
        self.check(
            'if(\n    (a == 1) &&\n    (c == 2)\n)\n{\n    ' + body + '\n}\n',
            'if((a == 1) && (c == 2))\n{\n    ' + body + '\n}\n',
        )

    def test_crlf_kept(self):
        self.check('if(x)\r\n{\r\n    y = 1;\r\n}\r\nz = 2;\r\n', 'if(x) { y = 1; }\r\nz = 2;\r\n')

    def test_150_characters_collapses_151_does_not(self):
        shell = '    if(a) {  }'
        at_limit = 'x' * (150 - len(shell) - 1) + ';'
        over = 'x' * (150 - len(shell)) + ';'
        self.check('    if(a)\n    {\n        ' + at_limit + '\n    }\n', '    if(a) { ' + at_limit + ' }\n')
        self.assertEqual(len('    if(a) { ' + at_limit + ' }'), 150)
        self.unchanged('    if(a)\n    {\n        ' + over + '\n    }\n')

    def test_vertical_condition_too_long_stays(self):
        condition_lines = ''.join('    (value_number_{} == {}) &&\n'.format(n, n) for n in range(8))
        self.unchanged('if(\n' + condition_lines + '    (last == 0)\n)\n{\n    x = 1;\n    y = 2;\n}\n')

    def test_two_statements_stay(self):
        self.unchanged('if(a == 1)\n{\n    x = 1;\n    y = 2;\n}\n')

    def test_line_comment_in_body_stays(self):
        self.unchanged('if(a == 1)\n{\n    x = 1;  // a note\n}\n')

    def test_line_comment_in_condition_stays(self):
        self.unchanged('if(\n    (a == 1) &&  // a note\n    (c == 2)\n)\n{\n    x = 1;\n    y = 2;\n}\n')

    def test_commented_out_body_stays(self):
        self.unchanged('if(a == 1)\n{\n    // x = 1;\n}\n')

    def test_marker_led_body_stays(self):
        self.unchanged('if(a == 1)\n{\n    /* CLAUDE */ x = 1;\n}\n')

    def test_preprocessor_in_condition_stays(self):
        self.unchanged('if(\n    (a == 1)\n#ifdef STU_DEBUG\n    && (c == 2)\n#endif\n)\n{\n    x = 1;\n    y = 2;\n}\n')

    def test_nested_block_body_stays(self):
        self.unchanged('if(a == 1)\n{\n    if(b == 2)\n    {\n        x = 1;\n        y = 2;\n    }\n}\n')

    def test_block_comment_inside_statement_is_kept(self):
        self.check('if(a)\n{\n    x = 1;  /* asm: mov x,1 */\n}\n', 'if(a) { x = 1;  /* asm: mov x,1 */ }\n')

    def test_code_inside_a_block_comment_stays(self):
        # found by the whole-tree proof (MoM/src/CMBTDEF.h): commented-out code in /* ... */ is text, not code
        self.unchanged('/*\nif(Left)\n{\n    Not_Moved_Yet = ST_TRUE;\n}\n*/\n')
        self.unchanged('/*\nif(\n    (a == 1) &&\n    (c == 2)\n)\n*/\n')

    def test_string_with_braces_stays(self):
        self.unchanged('x = "if(a)\\n{\\n";\n')

    def test_token_check_catches_a_swallowed_brace(self):
        # the failure the comment guard prevents: the proof must notice it
        self.assertNotEqual(c_tokens('if(a)\n{\n    x = 1;  // note\n}\n'), c_tokens('if(a) { x = 1;  // note }\n'))


class CommandLine(unittest.TestCase):

    def test_check_reports_a_non_ascii_line_and_exits_1(self):
        # found by running --check on the tree: a Windows console code page can't print every latin-1 byte
        import subprocess
        import tempfile
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, 'sample.c')
            with open(path, 'wb') as f:
                f.write(b'if(a)\r\n{\r\n    x = 1;  /* \xbf IDK ? */\r\n}\r\n')
            result = subprocess.run([sys.executable, os.path.join(TOOLS_DIR, 'collapse_single_statement_ifs.py'), '--check', path], capture_output=True)
            self.assertEqual(result.returncode, 1, result.stderr.decode('latin-1'))
            self.assertIn(b'\xbf IDK', result.stdout)
            with open(path, 'rb') as f:
                self.assertEqual(f.read(), b'if(a)\r\n{\r\n    x = 1;  /* \xbf IDK ? */\r\n}\r\n', '--check must not write')


class WholeTree(unittest.TestCase):

    def test_whitespace_only_and_idempotent_on_every_source_file(self):
        paths = []
        for directory in SOURCE_DIRS:
            for pattern in ('**/*.c', '**/*.h'):
                paths.extend(glob.glob(os.path.join(REPO_DIR, directory, pattern), recursive=True))
        self.assertGreater(len(paths), 100, 'expected the source tree')
        changed_files = 0
        changes = 0
        for path in sorted(paths):
            with open(path, 'rb') as f:
                src = f.read().decode('latin-1')
            out, joined, collapsed = tool.transform(src)
            if out == src:
                continue
            changed_files += 1
            changes += joined + collapsed
            rel = os.path.relpath(path, REPO_DIR)
            self.assertEqual(c_tokens(src), c_tokens(out), '{}: token stream changed'.format(rel))
            self.assertEqual(tool.transform(out)[0], out, '{}: second run changed it again'.format(rel))
        print('\nwhole tree: {} files scanned, {} would change, {} change(s), all whitespace-only and idempotent'.format(len(paths), changed_files, changes))


@unittest.skipUnless(os.environ.get('REMOM_IR_PROOF') == '1', 'compiler proof is opt-in (minutes, needs clang): set REMOM_IR_PROOF=1')
class CompilerProof(unittest.TestCase):
    """Compile every .c file the tool would change, before and after, to LLVM IR (-O0, no debug info) and require identical IR.

    __LINE__ is pinned to 0 for both compiles: joining lines changes the line numbers that log macros embed, which is not a code
    change.  Each file is fed on stdin from its own directory, so its "..." includes resolve as in the real build.  Files clang
    cannot compile here (Windows SDK headers it can't parse, SDL headers) are counted, not failed: the token proof covers them."""

    def test_identical_ir_before_and_after(self):
        import shutil
        import subprocess
        if shutil.which('clang') is None:
            self.skipTest('clang not found')
        flags = ['-x', 'c', '-S', '-emit-llvm', '-g0', '-O0', '-w', '-D__LINE__=0', '-Wno-builtin-macro-redefined', '-Wno-error=implicit-function-declaration', '-Wno-error=int-conversion', '-Wno-error=incompatible-pointer-types']
        for directory in ('MoM/src', 'MoX/src', 'STU/src', 'platform/include', 'platform', 'ext', 'src', 'ail/include'):
            flags += ['-I', os.path.join(REPO_DIR, directory)]
        for pattern in ('C:/devellib/SDL2-*/include', 'C:/devellib/SDL3-*/include'):
            for directory in glob.glob(pattern):
                flags += ['-I', directory]

        def ir(src, cwd):
            result = subprocess.run(['clang'] + flags + ['-', '-o', '-'], input=src.encode('latin-1'), capture_output=True, cwd=cwd)
            if result.returncode:
                return None
            return [line for line in result.stdout.decode('latin-1').splitlines() if not line.startswith(('; ModuleID', 'source_filename'))]

        identical = 0
        not_compiled = []
        for directory in SOURCE_DIRS:
            for path in sorted(glob.glob(os.path.join(REPO_DIR, directory, '**/*.c'), recursive=True)):
                with open(path, 'rb') as f:
                    src = f.read().decode('latin-1')
                out = tool.transform(src)[0]
                if out == src:
                    continue
                rel = os.path.relpath(path, REPO_DIR)
                before = ir(src, os.path.dirname(path))
                after = ir(out, os.path.dirname(path))
                if before is None or after is None:
                    not_compiled.append(rel)
                    continue
                self.assertEqual(before, after, '{}: IR changed'.format(rel))
                identical += 1
        self.assertGreater(identical, 100)
        print('\ncompiler proof: {} files identical IR, {} not compilable with clang here: {}'.format(identical, len(not_compiled), ', '.join(not_compiled)))


if __name__ == '__main__':
    unittest.main()
