#!/usr/bin/env python3
"""Put short `if` conditions and single-statement `if` / `else if` / `else` bodies on one line (AGENTS.md, Style Guide).

Pass 1 joins a vertical condition that fits on one line:

    if(                            if((a == 1) && (b == 2))
        (a == 1) &&         ->
        (b == 2)
    )

Pass 2 collapses a one-statement body:

    if(x > 4)                      if(x > 4) { x = 4; }
    {                       ->
        x = 4;
    }

Either change is made only when the resulting line, indent included, is at most 150 characters (half the screen in a
50:50 VS Code split).  Left alone: a condition or body line holding a `//` comment (joining it would comment out the
code after it), preprocessor lines, commented-out code, a body that starts with a comment or marker, and a body of
more than one statement.  The tool changes whitespace only: the C token stream of a file is identical before and
after (tools/tests/test_collapse_single_statement_ifs.py proves it on fixtures and on the whole tree).
clang-format keeps these one-liners but never creates them, which is why this tool exists.

Usage:
    python3 tools/collapse_single_statement_ifs.py FILE...           rewrite the files in place
    python3 tools/collapse_single_statement_ifs.py --check FILE...   list what would change; exit 1 if anything would

stdlib only.  Line endings and bytes are preserved (latin-1 round trip).
"""

import argparse
import re
import sys

LIMIT = 150

IF_OPEN_RE = re.compile(r'^(?P<indent>[ \t]*)(?P<head>(?:\}[ \t]*)?(?:else[ \t]+)?if)\([ \t]*$')
CLOSE_PAREN_RE = re.compile(r'^[ \t]*\)[ \t]*$')

BLOCK_RE = re.compile(
    r'^(?P<indent>[ \t]*)(?P<head>(?:\}[ \t]*)?(?:else[ \t]+)?if\(.*\)|(?:\}[ \t]*)?else)[ \t]*\r?\n'
    r'[ \t]*\{[ \t]*\r?\n'
    r'[ \t]*(?P<stmt>[^\s{}/#][^{}\r\n]*;[^{}\r\n]*?)[ \t]*\r?\n'
    r'[ \t]*\}[ \t]*(?=\r?\n)',
    re.M,
)


SKIP_RE = re.compile(r'/\*.*?\*/' r'|//[^\n]*' r'|"(?:\\.|[^"\\\n])*"' r"|'(?:\\.|[^'\\\n])*'", re.S)


def skip_spans(src):
    """(start, end) of every comment and string / character literal: text the tool must never rewrite."""
    return [(m.start(), m.end()) for m in SKIP_RE.finditer(src)]


def inside_skip(spans, start, end):
    """True if [start, end) is inside, or partly inside, a comment or literal (e.g. code in a /* ... */ block).
    A comment or literal wholly inside the range (a string argument, a trailing /* asm: */ note) does not count."""
    for s_start, s_end in spans:
        if s_start < end and start < s_end and (s_start < start or s_end > end):
            return True
    return False


def emit(text):
    """Print a report line byte for byte: source lines are latin-1 and a Windows console's code page can't print every byte."""
    sys.stdout.flush()
    sys.stdout.buffer.write((text + '\n').encode('latin-1', 'replace'))
    sys.stdout.buffer.flush()


def balanced(text):
    return text.count('(') == text.count(')')


def fits(line):
    return len(line.expandtabs(4)) <= LIMIT


def line_ending(line):
    if line.endswith('\r\n'):
        return '\r\n'
    if line.endswith('\n'):
        return '\n'
    return ''


def join_conditions(src, path, report):
    """Pass 1: `if(` / condition lines / `)` -> `if(condition)` when it fits."""
    lines = src.splitlines(keepends=True)
    offsets = [0]
    for line in lines:
        offsets.append(offsets[-1] + len(line))
    spans = skip_spans(src)
    out = []
    count = 0
    i = 0
    while i < len(lines):
        m = IF_OPEN_RE.match(lines[i].rstrip('\r\n'))
        if m and inside_skip(spans, offsets[i], offsets[i + 1]):
            m = None
        if m:
            # find the `)` line that closes `if(`: nested groups may put their own `)` alone on a line first
            depth = 1
            j = i + 1
            while j < len(lines) and j - i <= 40:
                text = lines[j].rstrip('\r\n')
                if CLOSE_PAREN_RE.match(text) and depth == 1:
                    break
                depth += text.count('(') - text.count(')')
                j += 1
            if j < len(lines) and CLOSE_PAREN_RE.match(lines[j].rstrip('\r\n')) and j > i + 1:
                parts = [line.strip() for line in lines[i + 1:j]]
                condition = ''
                for part in (part for part in parts if part):
                    if condition and not condition.endswith('(') and not part.startswith(')'):
                        condition += ' '
                    condition += part
                ok = (
                    all(('//' not in part) and (not part.startswith('#')) for part in parts) and
                    balanced(condition) and
                    condition != '' and
                    not inside_skip(spans, offsets[i], offsets[j + 1])
                )
                joined = '{}{}({})'.format(m.group('indent'), m.group('head'), condition)
                if ok and fits(joined):
                    count += 1
                    if report:
                        emit('{}:{}: {}'.format(path, i + 1, joined.strip()))
                    out.append(joined + line_ending(lines[j]))
                    i = j + 1
                    continue
        out.append(lines[i])
        i += 1
    return ''.join(out), count


ELSE_HEAD_RE = re.compile(r'(?:\}[ \t]*)?else\b')
NEXT_IS_ELSE_RE = re.compile(r'\r?\n[ \t]*else\b')


def collapse_bodies(src, path, report):
    """Pass 2: `if(...)` / `{` / one statement / `}` -> `if(...) { statement }` when it fits.

    An `if` / `else if` / `else` chain is collapsed whole or not at all: one branch that can't be collapsed (more than one
    statement, too long, a comment) keeps every branch of the chain a braced block."""
    spans = skip_spans(src)

    # every branch that could be collapsed on its own, with its one-line form
    candidates = []
    for m in BLOCK_RE.finditer(src):
        head = m.group('head')
        stmt = m.group('stmt')
        line = '{}{} {{ {} }}'.format(m.group('indent'), head, stmt)
        ok = (
            not inside_skip(spans, m.start(), m.end()) and
            balanced(head) and balanced(stmt) and
            '//' not in head and '//' not in stmt and
            fits(line)
        )
        candidates.append((m, line, ok))

    # group the branches into chains: an `else ...` branch joins the chain of the branch whose `}` is on the line above it
    chains = []
    for m, line, ok in candidates:
        is_else = ELSE_HEAD_RE.match(m.group('head')) is not None
        if is_else and chains and re.fullmatch(r'\r?\n', src[chains[-1][-1][0].end():m.start()]):
            chains[-1].append((m, line, ok))
        else:
            chains.append([(m, line, ok)])

    out = []
    count = 0
    pos = 0
    for chain in chains:
        first = chain[0][0]
        last = chain[-1][0]
        whole = (
            all(ok for _, _, ok in chain) and
            ELSE_HEAD_RE.match(first.group('head')) is None and   # the branch above is a block: not collapsible
            NEXT_IS_ELSE_RE.match(src, last.end()) is None        # the branch below is a block: not collapsible
        )
        if not whole:
            continue
        for m, line, _ in chain:
            out.append(src[pos:m.start()])
            out.append(line)
            pos = m.end()
            count += 1
            if report:
                line_no = src.count('\n', 0, m.start()) + 1
                emit('{}:{}: {}'.format(path, line_no, line.strip()))
    out.append(src[pos:])
    return ''.join(out), count


def transform(src, path='<src>', report=False):
    src, joined = join_conditions(src, path, report)
    src, collapsed = collapse_bodies(src, path, report)
    return src, joined, collapsed


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--check', action='store_true', help='report only; exit 1 if anything would change')
    ap.add_argument('files', nargs='+')
    args = ap.parse_args()
    total = 0
    for path in args.files:
        try:
            with open(path, 'rb') as f:
                src = f.read().decode('latin-1')
        except OSError as e:
            print('collapse_single_statement_ifs: cannot read {}: {}'.format(path, e), file=sys.stderr)
            return 2
        out, joined, collapsed = transform(src, path, args.check)
        total += joined + collapsed
        if not args.check and (joined or collapsed):
            with open(path, 'wb') as f:
                f.write(out.encode('latin-1'))
            print('{}: {} condition(s) joined, {} body(ies) collapsed'.format(path, joined, collapsed))
    if args.check:
        print('{} change(s) would be made'.format(total))
        return 1 if total else 0
    return 0


if __name__ == '__main__':
    sys.exit(main())
