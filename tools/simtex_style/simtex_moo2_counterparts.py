#!/usr/bin/env python3
"""
Check, and optionally re-align, the hand-kept table doc/@SimTex_Style/SimTex-MoO2-Counterparts.fwv.

The table is the only record of which MoO2 routine(s) each ReMoM procedure corresponds to: the `// MoO2  Module:` header
comments it was extracted from were deleted from the source (ReMoM 73490e5e).  New counterparts are added as rows by hand.
This script never reads MoO2 comments from the source and never adds, drops or reorders rows.  (The one-time extractor
that built the table is in git history: c7391e2b.)

Columns (fixed width, sliced at the header names' start positions; `comment` is last and runs to end of line):
  id           ReMoM procedure id, no zero padding: "WZD o140p03"; "-" = a function with no id (DNE in MoM, e.g. Get_Winner)
  function     the ReMoM function defined or declared under that id in remom_file, or "-" if there is none
  moo2_module  MoO2 module name, or "-"
  moo2_name    MoO2 routine name, or "-"
  remom_file   repo-relative path of the file the row is about (.c or .h)
  line         line of the id marker in remom_file (for id "-": the function's line); informational, drifts as files change
  block        "y" = taken from a /* */ note (candidate lists, quoted old headers), "-" = taken from a header comment
  comment      the original MoO2 comment, verbatim

Checks (errors; exit status 1):
  - the header is exactly the columns above; every cell is non-empty, has no spaces (except `comment`) and does not
    overrun into the next column;
  - remom_file exists;
  - id is well formed and appears as a `// WZD ...` / `// MGC ...` marker in remom_file (outside /* */ notes);
  - function is the definition or prototype under that marker, or "-" when there is none; for id "-", function is
    defined or declared in remom_file;
  - no two rows share (id, moo2_name, remom_file).
A `line` that no longer matches the marker is reported as stale (a warning, not an error).

Usage:
  python3 tools/simtex_style/simtex_moo2_counterparts.py                  # check only
  python3 tools/simtex_style/simtex_moo2_counterparts.py --write          # check; if no errors, re-align the columns
  python3 tools/simtex_style/simtex_moo2_counterparts.py --write --update-lines   # also refresh stale `line` values
"""

import argparse
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TABLE_PATH = os.path.join(REPO, 'doc', '@SimTex_Style', 'SimTex-MoO2-Counterparts.fwv')
COLUMNS = ['id', 'function', 'moo2_module', 'moo2_name', 'remom_file', 'line', 'block', 'comment']

ID_FORMAT = re.compile(r'^(WZD|MGC) [os]\d+p\d{2,}$')
PROC_MARKER = re.compile(r'^\s*//\s*(WZD|MGC)\s+(ovr|o|s)(\d+)p(\d+)\b')
DATA_MARKER = re.compile(r'^\s*//\s*(WZD|MGC)\s+dseg:')
EXTERN_C = re.compile(r'\bextern\s*\{')   # `extern "C" {` once the string literal is blanked
CALLNAME = re.compile(r'([A-Za-z_]\w*)\s*\((?!\s*\*)')   # `void (*fn)(...)` is a pointer, not a function
NOT_FUNCTIONS = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'defined'}


def norm_id(exe, letter, seg, proc):
    """Same normalisation as Piethawn's function mesh: "WZD s030p01" and "WZD s30p01" are one id; "ovr" is "o"."""
    return f"{exe} {'o' if letter == 'ovr' else letter}{int(seg)}p{int(proc):02d}"


def read_text(path):
    with open(path, 'rb') as f:
        data = f.read()
    try:
        return data.decode('utf-8')
    except UnicodeDecodeError:
        return data.decode('latin-1')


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


def scan_source(path):
    """Returns (markers, functions):
      markers   {id: [(marker_line, function name or None), ...]}: each real marker and the definition / prototype that
                follows it at file scope before the next marker (None if there is none);
      functions {name: first line}: every function defined or declared at file scope."""
    markers, functions = {}, {}
    stripper = CodeStripper()
    depth, braces = 0, []
    cur = None          # [id, marker_line] of the open marker region
    candidate = None    # (name, line) of the first `name(` in code since the region / last statement

    def close(name):
        nonlocal cur
        if cur is not None:
            markers.setdefault(cur[0], []).append((cur[1], name))
        cur = None

    for i, raw in enumerate(read_text(path).split('\n')):
        line_no = i + 1
        in_block_comment = stripper.in_block   # a marker quoted inside a /* */ note is not a marker
        code = stripper.strip(raw)
        if depth == 0 and not in_block_comment:
            pm = PROC_MARKER.match(raw)
            if pm or DATA_MARKER.match(raw):
                close(None)
                cur = [norm_id(*pm.groups()), line_no] if pm else None
                candidate = None
        stripped = code.strip()
        if depth == 0 and stripped and not stripped.startswith('#'):
            if candidate is None:
                for m in CALLNAME.finditer(code):
                    if m.group(1) not in NOT_FUNCTIONS:
                        candidate = (m.group(1), line_no)
                        break
            if '{' not in code and stripped.endswith(';'):
                if candidate is not None:   # prototype
                    functions.setdefault(candidate[0], candidate[1])
                    if cur is not None:
                        close(candidate[0])
                candidate = None
        extern_c = EXTERN_C.search(code) is not None
        for c in code:
            if c == '{':
                if extern_c:
                    braces.append('extern')   # `extern "C" {` keeps file scope
                    extern_c = False
                    continue
                if depth == 0:
                    if candidate is not None:   # definition
                        functions.setdefault(candidate[0], candidate[1])
                        if cur is not None:
                            close(candidate[0])
                    candidate = None
                braces.append('block')
                depth += 1
            elif c == '}':
                if braces and braces.pop() == 'block':
                    depth -= 1
    close(None)
    return markers, functions


def read_table(path):
    """Returns (rows, errors).  Each row: {column: cell, '_n': table line number}."""
    errors = []
    lines = read_text(path).split('\n')
    if lines and lines[-1] == '':
        lines.pop()
    header = lines[0].rstrip('\r')
    names = header.split()
    if names != COLUMNS:
        return [], [f'header columns are {names}, expected {COLUMNS}']
    starts = [header.index(' ' + c) + 1 if k else 0 for k, c in enumerate(COLUMNS)]
    rows = []
    for n, raw in enumerate(lines[1:], start=2):
        line = raw.rstrip('\r')
        if not line.strip():
            errors.append(f'table line {n}: blank line')
            continue
        row = {'_n': n}
        for k, c in enumerate(COLUMNS):
            s = starts[k]
            e = starts[k + 1] if k + 1 < len(starts) else None
            if len(line) <= s:
                errors.append(f'table line {n}: row ends before column {c}')
                break
            if s > 0 and line[s - 1] != ' ':
                errors.append(f'table line {n}: column {COLUMNS[k - 1]} overruns into {c}')
                break
            cell = line[s:e]
            value = cell.strip()
            if not value:
                errors.append(f'table line {n}: column {c} is empty (use "-")')
                break
            if cell[0] == ' ':
                errors.append(f'table line {n}: column {c} does not start at its header position')
                break
            if c != 'comment' and c != 'id' and re.search(r'\s', value):
                errors.append(f'table line {n}: column {c} has a space in it: {value!r}')
                break
            row[c] = value if c != 'comment' else cell
        else:
            rows.append(row)
    return rows, errors


def check(rows):
    """Returns (errors, stale) where stale is [(row, expected_line)]."""
    errors, stale = [], []
    scans = {}
    seen = {}
    for r in rows:
        where = f"table line {r['_n']} ({r['id']} {r['function']})"
        if r['id'] != '-' and not ID_FORMAT.match(r['id']):
            errors.append(f'{where}: id is not of the form "WZD o140p03"')
            continue
        if r['block'] not in ('y', '-'):
            errors.append(f'{where}: block must be "y" or "-", not {r["block"]!r}')
        if not r['line'].isdigit():
            errors.append(f'{where}: line is not a number: {r["line"]!r}')
        key = (r['id'], r['moo2_name'], r['remom_file'])
        if key in seen:
            errors.append(f'{where}: duplicate of table line {seen[key]} (same id, moo2_name, remom_file)')
        else:
            seen[key] = r['_n']
        path = os.path.join(REPO, r['remom_file'])
        if not os.path.isfile(path):
            errors.append(f'{where}: remom_file {r["remom_file"]} does not exist')
            continue
        if r['remom_file'] not in scans:
            scans[r['remom_file']] = scan_source(path)
        markers, functions = scans[r['remom_file']]

        if r['id'] == '-':
            if r['function'] not in functions:
                errors.append(f'{where}: {r["function"]} is not defined or declared in {r["remom_file"]}')
                continue
            expected = functions[r['function']]
        else:
            found = markers.get(r['id'])
            if not found:
                elsewhere = sorted(f for f, (m, _) in scans.items() if r['id'] in m)
                hint = f' (found in {", ".join(elsewhere)})' if elsewhere else ''
                errors.append(f'{where}: no "// {r["id"]}" marker in {r["remom_file"]}{hint}')
                continue
            defined = [fn for _, fn in found if fn is not None]
            if r['function'] == '-':
                if defined:
                    errors.append(f'{where}: function is "-" but {r["remom_file"]} has {", ".join(sorted(set(defined)))} under that marker')
                    continue
                expected = found[0][0]
            else:
                match = [ln for ln, fn in found if fn == r['function']]
                if not match:
                    got = ', '.join(sorted(set(defined))) or 'nothing'
                    errors.append(f'{where}: under that marker {r["remom_file"]} has {got}, not {r["function"]}')
                    continue
                expected = match[0]
        if r['line'].isdigit() and int(r['line']) != expected:
            stale.append((r, expected))
    return errors, stale


def write_table(path, rows):
    widths = {c: max([len(c)] + [len(r[c]) for r in rows]) + 2 for c in COLUMNS[:-1]}
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(''.join(c.ljust(widths[c]) for c in COLUMNS[:-1]) + COLUMNS[-1] + '\n')
        for r in rows:
            f.write(''.join(r[c].ljust(widths[c]) for c in COLUMNS[:-1]) + r['comment'] + '\n')


def main():
    ap = argparse.ArgumentParser(description='Check (and optionally re-align) SimTex-MoO2-Counterparts.fwv.')
    ap.add_argument('--table', default=TABLE_PATH)
    ap.add_argument('--write', action='store_true', help='re-align the columns in place, only if there are no errors')
    ap.add_argument('--update-lines', action='store_true', help='with --write: set each stale `line` to the marker line')
    args = ap.parse_args()
    if args.update_lines and not args.write:
        ap.error('--update-lines needs --write')

    rows, errors = read_table(args.table)
    if not errors:
        errors, stale = check(rows)
    else:
        stale = []
    for e in errors:
        print(f'ERROR  {e}')
    for r, expected in stale:
        print(f"stale  table line {r['_n']} ({r['id']} {r['function']}): line {r['line']}, marker is at {r['remom_file']}:{expected}")
    print(f'{args.table}: {len(rows)} rows, {len(errors)} errors, {len(stale)} stale lines')
    if errors:
        if args.write:
            print('not written: fix the errors first')
        return 1
    if args.write:
        if args.update_lines:
            for r, expected in stale:
                r['line'] = str(expected)
        write_table(args.table, rows)
        print(f'wrote {args.table}' + (f' ({len(stale)} lines updated)' if args.update_lines else ''))
    return 0


if __name__ == '__main__':
    sys.exit(main())
