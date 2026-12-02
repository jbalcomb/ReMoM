#!/usr/bin/env python3
"""
Extract every `MoO2 Module:` header comment in MoM/src and MoX/src into doc/@SimTex_Style/SimTex-MoO2-Counterparts.fwv,
keyed by the ReMoM procedure id (`WZD o140p03`, `MGC s30p01`).

A header comment is one that sits, at file scope, between a procedure-id marker line (`// WZD o140p03`, `// WZD ovr140p03`,
`// MGC s30p01`) and the definition (`{`) or prototype (`;`) that follows it.  One row per comment line, so a procedure with
two MoO2 lines gets two rows, and a comment in both the .c and the .h gets a row for each.  A procedure with no ReMoM
definition (commented out, DNE) gets `-` as its function.  A `//` MoO2 line with no id above it whose next code line
declares or defines a function (a DNE-in-MoM function such as Get_Winner) gets `-` as its id.

Columns (fixed width, sliced at the header names' start positions; `comment` is last and runs to end of line):
  id           ReMoM procedure id, no zero padding: "WZD o140p03"
  function     the ReMoM function defined or declared under that id, or "-"
  moo2_module  the word after "Module:", as written
  moo2_name    the first `Name(` after the module, without the "()"; "-" if none
  remom_file   repo-relative path of the file the comment is in
  line         line number of the comment in that file (at extraction time)
  block        "y" when the line sits inside a /* */ note (often a list of candidates, or a quoted older header), else "-"
  comment      the comment line, stripped, verbatim (keeps "~", "¿ ... ?", "|->" second names, etc.)

Every other `MoO2 ... Mod` line (inside a function body, file-header overlay lists, data notes, no id above it) is not a
header comment; those are listed with a reason in the --excluded file so nothing is dropped unseen.

Usage:
  python3 tools/simtex_style/simtex_moo2_counterparts.py [--out PATH] [--excluded PATH]
"""

import argparse
import glob
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT_PATH = os.path.join(REPO, 'doc', '@SimTex_Style', 'SimTex-MoO2-Counterparts.fwv')
COLUMNS = ['id', 'function', 'moo2_module', 'moo2_name', 'remom_file', 'line', 'block', 'comment']

PROC_MARKER = re.compile(r'^\s*//\s*(WZD|MGC)\s+(ovr|o|s)(\d+)p(\d+)\b')
DATA_MARKER = re.compile(r'^\s*//\s*(WZD|MGC)\s+dseg:')
MOO2_LINE = re.compile(r'MoO2\W+Mod')
MODULE = re.compile(r'Module\b:?\s*([A-Za-z0-9_\-\.]+)')
EXTERN_C = re.compile(r'\bextern\s*\{')   # `extern "C" {` once the string literal is blanked
CALLNAME = re.compile(r'([A-Za-z_]\w*)\s*\((?!\s*\*)')   # `void (*fn)(...)` is a pointer, not a function
WATCOM_KIND = re.compile(r'\s*(code|function|data)\s*\(\d+ bytes\)')   # copied from the Watcom debug-info dump
NOT_FUNCTIONS ={'if', 'while', 'for', 'switch', 'return', 'sizeof', 'defined'}


def norm_id(exe, letter, seg, proc):
    """Same normalisation as Piethawn's function mesh: "WZD s030p01" and "WZD s30p01" are one id; "ovr" is "o"."""
    return f"{exe} {'o' if letter == 'ovr' else letter}{int(seg)}p{int(proc):02d}"


def read_lines(path):
    with open(path, 'rb') as f:
        data = f.read()
    try:
        text = data.decode('utf-8')
    except UnicodeDecodeError:
        text = data.decode('latin-1')
    return text.split('\n')


class CodeStripper:
    """Removes comments and string/char literals line by line, carrying /* */ state across lines."""

    def __init__(self):
        self.in_block = False

    def strip(self, line):
        out = []
        i, n = 0, len(line)
        while i < n:
            if self.in_block:
                j = line.find('*/', i)
                if j < 0:
                    return ''.join(out)
                self.in_block = False
                i = j + 2
                continue
            c = line[i]
            if line.startswith('//', i):
                break
            if line.startswith('/*', i):
                self.in_block = True
                i += 2
                continue
            if c in '"\'':
                j = i + 1
                while j < n and line[j] != c:
                    j += 2 if line[j] == '\\' else 1
                i = j + 1
                out.append(' ')
                continue
            out.append(c)
            i += 1
        return ''.join(out)


def parse_comment(text):
    m = MODULE.search(text)
    if not m:
        return '-', '-'
    if text[m.end():].startswith('('):   # "Module:   Name()": no module given ("Module: MAINMENU  ()" is a module)
        return '-', m.group(1)
    module = m.group(1).rstrip('.')
    rest = text[m.end():]
    dump = WATCOM_KIND.match(rest)   # "function (0 bytes) Play_Sound  Address: ...": the name follows, often with no "()"
    if dump:
        n = re.match(r'\s*([A-Za-z_]\w*)', rest[dump.end():])
        return module, (n.group(1) if n else '-')
    n = CALLNAME.search(rest)
    return module, (n.group(1) if n else '-')


def scan_file(path, rel, rows, excluded):
    lines = read_lines(path)
    stripper = CodeStripper()
    depth = 0            # nesting of real blocks; `extern "C" {` does not count
    braces = []          # 'extern' / 'block' per open brace
    cur_id = None       # procedure id whose header region is open
    pending = []         # header comment rows waiting for the region's function name
    candidate = None     # first `name(` seen in code since the marker
    closed_id = None     # id of the region most recently closed (for the "after definition" reason)
    unkeyed = False      # region opened by a `//` MoO2 line with no id: kept only if the next code line names a function

    def drop(reason):
        nonlocal cur_id, pending, candidate, unkeyed
        for r in pending:
            excluded.append({'reason': reason, 'remom_file': r['remom_file'], 'line': r['line'], 'comment': r['comment']})
        cur_id, pending, candidate, unkeyed = None, [], None, False

    def close(function):
        nonlocal cur_id, pending, candidate, closed_id
        for r in pending:
            r['function'] = function
            rows.append(r)
        closed_id = cur_id
        cur_id, pending, candidate = None, [], None

    for i, raw in enumerate(lines):
        line_no = i + 1
        in_block_comment = stripper.in_block   # a marker quoted inside a /* */ note is not a marker
        code = stripper.strip(raw)
        at_file_scope = depth == 0

        if at_file_scope and not in_block_comment:
            pm = PROC_MARKER.match(raw)
            if pm or DATA_MARKER.match(raw):
                if unkeyed:
                    drop('no procedure id above it')
                elif cur_id is not None:
                    close('-')
                cur_id = norm_id(*pm.groups()) if pm else None
                closed_id = None

        if MOO2_LINE.search(raw):
            text = raw.strip()
            if at_file_scope and cur_id is None and not in_block_comment and text.startswith('//'):
                cur_id, unkeyed, unkeyed_reason = '-', True, (f'after the definition of {closed_id}' if closed_id else 'no procedure id above it')
            if at_file_scope and cur_id is not None:
                module, name = parse_comment(text)
                pending.append({'id': cur_id, 'function': None, 'moo2_module': module, 'moo2_name': name,
                                'remom_file': rel, 'line': str(line_no), 'block': 'y' if in_block_comment or text.startswith('/*') else '-',
                                'comment': text})
            else:
                if not at_file_scope:
                    reason = 'inside a body'
                elif closed_id is not None:
                    reason = f'after the definition of {closed_id}'
                else:
                    reason = 'no procedure id above it'
                excluded.append({'reason': reason, 'remom_file': rel, 'line': str(line_no), 'comment': text})

        stripped = code.strip()
        if unkeyed and stripped and stripped.startswith('#'):
            drop(unkeyed_reason)
        if at_file_scope and cur_id is not None and stripped and not stripped.startswith('#'):
            if candidate is None:
                for m in CALLNAME.finditer(code):
                    if m.group(1) not in NOT_FUNCTIONS:
                        candidate = m.group(1)
                        break
            if candidate is None and unkeyed:
                drop(unkeyed_reason)   # data or other code follows: a note, not a header
            elif candidate is not None and '{' not in code and stripped.endswith(';'):
                unkeyed = False
                close(candidate)   # prototype

        extern_c = EXTERN_C.search(code) is not None
        for c in code:
            if c == '{':
                if extern_c:
                    braces.append('extern')   # `extern "C" {` keeps file scope
                    extern_c = False
                    continue
                if depth == 0 and cur_id is not None and candidate is not None:
                    unkeyed = False
                    close(candidate)   # definition
                braces.append('block')
                depth += 1
            elif c == '}':
                if braces and braces.pop() == 'block':
                    depth -= 1

    if unkeyed:
        drop(unkeyed_reason)
    elif cur_id is not None:
        close('-')


def write_fwv(path, columns, rows):
    widths = {c: max([len(c)] + [len(r[c]) for r in rows]) + 2 for c in columns[:-1]}
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(''.join(c.ljust(widths[c]) for c in columns[:-1]) + columns[-1] + '\n')
        for r in rows:
            f.write(''.join(r[c].ljust(widths[c]) for c in columns[:-1]) + r[columns[-1]] + '\n')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=OUT_PATH)
    ap.add_argument('--excluded', help='also write the non-header MoO2 lines, with a reason, to this .fwv')
    args = ap.parse_args()

    rows, excluded = [], []
    for sub in ('MoM/src', 'MoX/src'):
        paths = glob.glob(os.path.join(REPO, sub, '**', '*.c'), recursive=True) + glob.glob(os.path.join(REPO, sub, '**', '*.h'), recursive=True)
        for path in sorted(paths):
            rel = os.path.relpath(path, REPO).replace('\\', '/')
            scan_file(path, rel, rows, excluded)

    write_fwv(args.out, COLUMNS, rows)
    print(f'wrote {args.out}: {len(rows)} rows, {len({r["id"] for r in rows})} ids, {sum(1 for r in rows if r["function"] == "-")} rows with no ReMoM definition')
    if args.excluded:
        write_fwv(args.excluded, ['reason', 'remom_file', 'line', 'comment'], excluded)
        print(f'wrote {args.excluded}: {len(excluded)} non-header lines')
    by_reason = {}
    for e in excluded:
        key = 'after a definition' if e['reason'].startswith('after') else e['reason']
        by_reason[key] = by_reason.get(key, 0) + 1
    print(f'non-header MoO2 lines: {len(excluded)} {by_reason}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
