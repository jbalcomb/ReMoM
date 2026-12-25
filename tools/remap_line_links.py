#!/usr/bin/env python3
"""Temporary (goes with tools/cleanup_reference_comments.py): move the `#L` line links in the repo's markdown docs to where their
lines are now, after a change that only deleted or replaced source lines.

    python3 tools/remap_line_links.py --base COMMIT [--apply]

For every source file changed since COMMIT, `git diff -U0 COMMIT -- file` gives the exact line mapping: a line outside every hunk moves
by the lines removed above it; a hunk that replaces as many lines as it removes maps them one to one; a removed line maps to the next
line that is still there (reported). Links into any other file, and links past the end of the old file, are left alone. The link text
`File.c:123` (or `File.c:123-130`, or just `123`) right before a rewritten anchor is updated with it.

Run it ONCE per change, with every doc still as it was at COMMIT: it maps COMMIT's line numbers, so a second run moves every link again.
"""
import argparse
import os
import re
import subprocess
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HUNK = re.compile(r"^@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@")
LINK = re.compile(r"(\[([^\[\]]*)\])\(([^)\s#]+)#L(\d+)(?:-L(\d+))?\)")  # the label holds no `[`, so an earlier unmatched `[` on the line is not taken in


def git(args):
    return subprocess.run(["git", "-C", REPO] + args, capture_output=True, check=True).stdout.decode("utf-8", "replace")


def line_map(base, path):
    """old line (1-based) -> (new line, was_removed)"""
    old_count = git(["show", "%s:%s" % (base, path)]).count("\n") + 1
    hunks = []
    for line in git(["diff", "-U0", base, "--", path]).splitlines():
        m = HUNK.match(line)
        if m:
            a, b, c, d = int(m.group(1)), int(m.group(2) or "1"), int(m.group(3)), int(m.group(4) or "1")
            hunks.append((a, b, c, d))
    mapping = {}
    delta = 0
    old = 1
    for a, b, c, d in hunks:
        start = a if b > 0 else a + 1  # `-a,0` inserts after old line a
        while old < start:
            mapping[old] = (old + delta, False)
            old += 1
        for k in range(b):
            if b == d:
                mapping[old] = (c + k, False)
            elif d == 0:
                mapping[old] = (c + 1, True)
            else:
                mapping[old] = (c + min(k, d - 1), k >= d)
            old += 1
        delta += d - b
    while old <= old_count:
        mapping[old] = (old + delta, False)
        old += 1
    return mapping


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    p.add_argument("--base", required=True)
    p.add_argument("--apply", action="store_true")
    a = p.parse_args(argv)
    changed = [f for f in git(["diff", "--name-only", a.base]).split() if f.endswith((".c", ".h", ".cpp"))]
    maps = {f: line_map(a.base, f) for f in changed}
    docs = [f for f in git(["ls-files", "-z", "*.md"]).split(chr(0)) if f and not f.startswith("out/")]
    total = removed_targets = 0
    for doc in docs:
        path = os.path.join(REPO, doc)
        with open(path, encoding="utf-8", errors="surrogateescape", newline="") as f:
            text = f.read()
        here = os.path.dirname(doc)

        def fix(m):
            nonlocal total, removed_targets
            target = os.path.normpath(os.path.join(here, m.group(3))).replace(os.sep, "/")
            if target not in maps:
                target = os.path.normpath(m.group(3)).replace(os.sep, "/")
                if target not in maps:
                    return m.group(0)
            mp = maps[target]
            first, last = int(m.group(4)), (int(m.group(5)) if m.group(5) else None)
            if first not in mp or (last is not None and last not in mp):
                return m.group(0)
            nf, gone_f = mp[first]
            nl, gone_l = mp[last] if last is not None else (None, False)
            if nf == first and (last is None or nl == last):
                return m.group(0)
            total += 1
            if gone_f or gone_l:
                removed_targets += 1
                print("%s: %s pointed at a removed line; now %d" % (doc, m.group(0)[:100], nf))
            label = m.group(1)
            name = os.path.basename(target)
            new_numbers = "%d%s" % (nf, "-%d" % nl if last is not None else "")
            old_numbers = r"%d(?:-%s)?" % (first, last if last is not None else r"\d+")
            label = re.sub(re.escape(name) + ":" + old_numbers + r"\b", lambda _: "%s:%s" % (name, new_numbers), label)
            if re.fullmatch(r"\[" + old_numbers + r"\]", label):  # a label that is just the line number(s)
                label = "[%s]" % new_numbers
            elif re.search(r":" + old_numbers + r"\]$", label):  # `[Some_Function:4907-4909]`
                label = re.sub(r":" + old_numbers + r"\]$", ":%s]" % new_numbers, label)
            anchor = "#L%d" % nf + ("-L%d" % nl if last is not None else "")
            return "%s(%s%s)" % (label, m.group(3), anchor)

        new = LINK.sub(fix, text)
        if new != text and a.apply:
            with open(path, "w", encoding="utf-8", errors="surrogateescape", newline="") as f:
                f.write(new)
    print("remap_line_links: %d link(s) %s, %d into removed lines" % (total, "rewritten" if a.apply else "would be rewritten", removed_targets))


if __name__ == "__main__":
    sys.exit(main())
