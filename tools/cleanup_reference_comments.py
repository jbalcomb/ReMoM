#!/usr/bin/env python3
"""Temporary (remove once every branch has been converted): remove the reference comments from the reconstructed game code and
write the function-id comments in the decided format.

    python3 tools/cleanup_reference_comments.py --maps DIR [--apply] [--worklist FILE]

Scope: MoM/src/**/*.[ch] and MoX/src/**/*.[ch]. Only whole comment lines and whole comment blocks are touched:

  ids       `// WZD o87p1` -> `// WZD o087p01`: `s` / `o`, segment zero-padded to 3 (the largest segment is WIZARDS ovr164),
            `p`, procedure zero-padded to 2 (only the C runtime seg000 and the AIL driver segment go past 99, and no ReMoM id is in
            either; a procedure past 99 keeps its 3 digits). Only id lines with nothing after the id; when the
            release map (--maps, Piethawn `<EXE>.by-release.tsv`) puts the function that follows somewhere else, its id is used.
  drake178  `// drake178: Name()`, `// drake178: Label@`, `// drake178:`: his names (recoverable from his own IDBs).
  MoO2/1oom whole `//` lines starting with MoO2 or 1oom (names, modules, symbols, guesses): the names live in Piethawn's function mesh.
  MoO2 declaration blocks: `/*` + `MoO2` ... `*/` blocks whose every line is debug-symbol output (Module, Address, Num params,
            Return type, typed parameters and locals, IDA stack variables).

Left for a person, written to --worklist: id lines with text after the id, drake178 notes that are not just a name (their
substance goes into the OGBUG comment), and MoO2 blocks that hold anything else (asm, code, notes).

Without --apply nothing is written. With --apply every changed file is checked: with comments and preprocessor lines blanked
(the same stripper as tools/version_dispatch.py) and blank lines dropped, it must equal the original, and its preprocessor
lines must be unchanged; a file that fails is not written.
"""

import argparse
import collections
import csv
import glob
import os
import re
import sys



def strip_c(text):
    """Same length and lines as `text`, with comments, strings, character literals and preprocessor lines blanked
    (the same stripper as tools/version_dispatch.py on branch remom-versions)."""
    out = list(text)
    i = 0
    n = len(text)
    at_line_start = True
    while i < n:
        c = text[i]
        if c == "\n":
            at_line_start = True
            i += 1
            continue
        if at_line_start and c in " \t\r":
            i += 1
            continue
        if at_line_start and c == "#":
            while i < n:
                if text[i] == "\n":
                    j = i - 1
                    if j >= 0 and text[j] == "\r":
                        j -= 1
                    if j >= 0 and text[j] == "\\":
                        i += 1
                        continue
                    break
                if text[i] != "\r":
                    out[i] = " "
                i += 1
            continue
        at_line_start = False
        if c == "/" and i + 1 < n and text[i + 1] == "/":
            while i < n and text[i] not in "\r\n":
                out[i] = " "
                i += 1
            continue
        if c == "/" and i + 1 < n and text[i + 1] == "*":
            out[i] = out[i + 1] = " "
            i += 2
            while i < n and not (text[i] == "*" and i + 1 < n and text[i + 1] == "/"):
                if text[i] not in "\r\n":
                    out[i] = " "
                i += 1
            if i < n:
                out[i] = out[i + 1] = " "
                i += 2
            continue
        if c in "\"'":
            quote = c
            out[i] = " "
            i += 1
            while i < n and text[i] != quote and text[i] != "\n":
                if text[i] == "\\" and i + 1 < n:
                    out[i] = " "
                    i += 1
                out[i] = " "
                i += 1
            if i < n and text[i] == quote:
                out[i] = " "
                i += 1
            continue
        i += 1
    return "".join(out)


REPO =os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
INV = r"(?:\xc2?\xbf\s*)?"  # an optional leading `¿` (UTF-8 bytes read as latin-1)
ID_ANY = re.compile(r"^(\s*)//\s*(WZD|MGC)\s+(ovr|o|seg|s)(\d+)p(\d+)\b(.*)$")
DRAKE_NAME = re.compile(r"^\s*//\s*" + INV + r"drake178\s*:?\s*([\w@$.]+\s*(\(\s*\))?\s*;?)?\s*(\?)?\s*$")
MOO2_1OOM_LINE = re.compile(r"^\s*//\s*" + INV + r"(MoO2|1oom)\b")
BLOCK_OPEN = re.compile(r"^\s*/\*\s*$")
BLOCK_MOO2 = re.compile(r"^\s*MoO2\s*$")
TYPE = r"(?:(?:signed|unsigned)\s+)?(?:integer|pointer|char|float|void|structure|array|enum\w*|\w+)"
DECLARATION_LINE = re.compile("|".join([
    r"^$", r"^\*/$", r"^MoO2$",
    r"^Module:\s*[\w\-.]+(\s+[\w]+\(\))?$",
    r"^[A-Za-z_]\w*(\(\))?(\s+Address:\s*\d\d:[0-9A-F]{8})?$",
    r"^Address:\s*\d\d:[0-9A-F]{8}$",
    r"^Num params:\s*\d+$",
    r"^Return type:\s*" + TYPE + r"(\s+\w+)*\s*\(\d+ bytes\)$",
    r"^" + TYPE + r"(\s+\w+)*\s*\(\d+ bytes\)(\s+\w+)?$",
    r"^Locals:$",
    r"^Num elements:\s*\d+,\s*Type:\s*" + TYPE + r"(\s+\w+)*\s*\(\d+ bytes\)$",
    r"^\w+=\s*(byte|word|dword|qword)\s+ptr\s+-?[0-9A-F]+h?$",
    r"^\|->(\s+\w+\(\))?$",
]))
EXE = {"WZD": "WIZARDS", "MGC": "MAGIC"}
NAME = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
SKIP = {"if", "for", "while", "switch", "return", "sizeof", "do", "else", "case", "defined"}


def load_places(maps_dir):
    """{('WZD', name): [('o', 87, 1)]}: each function's segment and 1-based place in it, in 1.31."""
    out = collections.defaultdict(list)
    for tag, exe in EXE.items():
        with open(os.path.join(maps_dir, exe + ".by-release.tsv"), encoding="utf-8", newline="") as f:
            rows = list(csv.DictReader(f, delimiter="\t", quoting=csv.QUOTE_NONE))
        by_segment = collections.defaultdict(list)
        for r in sorted(rows, key=lambda r: int(r["start_131"], 16)):
            by_segment[r["segment"]].append(r["name"])
        for segment, names in by_segment.items():
            m = re.fullmatch(r"(seg|ovr)(\d+)", segment)
            if m:
                for i, name in enumerate(names, 1):
                    out[(tag, name)].append(("s" if m.group(1) == "seg" else "o", int(m.group(2)), i))
    return out


def function_after(lines, stripped, i):
    for j in range(i + 1, len(lines)):
        if ID_ANY.match(lines[j].rstrip("\r")):
            return None
        t = stripped[j].strip()
        if not t:
            continue
        m = NAME.search(t)
        return m.group(1) if m and m.group(1) not in SKIP else None
    return None


NOT_PROSE = {"dne", "niu", "xref", "no", "but", "aka", "or", "and", "seg", "src", "c", "h", "game", "ui", "data", "bytes", "address", "struct", "int",
             "char", "void", "unsigned", "signed", "integer", "pointer", "uint", "static", "const"}


def reads_like_a_note(line):
    """A whole-line `// MoO2 ...` / `// 1oom ...` comment with three or more ordinary words (not identifiers) is a note, not a name:
    `// MoO2: copies normal_colors into current_colors - 8 words`. Those stay; a person decides."""
    body = re.sub(r"^\s*//\s*" + INV + r"(MoO2|1oom)[:\s]*", "", line)
    if "Module:" in body:
        return False
    words = re.findall(r"[A-Za-z']+", re.sub(r"\b\w*_\w*\b|\b\w+\(\)", "", body))
    return len([w for w in words if w.lower() not in NOT_PROSE]) >= 3


ID_INLINE = re.compile(r"\b(WZD|MGC)([ :]+)(ovr|o|seg|s)(\d+)p(\d+)\b")


def comment_mask(text):
    """[bool] per character: is it inside a // or /* */ comment (not a string or character literal)?"""
    mask = [False] * len(text)
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c == "/" and i + 1 < n and text[i + 1] == "/":
            while i < n and text[i] != "\n":
                mask[i] = True
                i += 1
            continue
        if c == "/" and i + 1 < n and text[i + 1] == "*":
            end = text.find("*/", i + 2)
            end = n if end < 0 else end + 2
            for k in range(i, end):
                mask[k] = True
            i = end
            continue
        if c in "\"'":
            quote = c
            i += 1
            while i < n and text[i] != quote and text[i] != "\n":
                i += 2 if text[i] == "\\" else 1
            i += 1
            continue
        i += 1
    return mask


def repad_inline_ids(text, counts):
    """Every remaining old-format id inside a comment, anywhere on its line: `~== WZD o64p9` -> `~== WZD o064p09`."""
    mask = comment_mask(text)
    out = []
    last = 0
    for m in ID_INLINE.finditer(text):
        new = "%s %s" % (m.group(1), fmt("o" if m.group(3) in ("o", "ovr") else "s", int(m.group(4)), int(m.group(5))))
        if m.group(0) == new or not all(mask[m.start():m.end()]):
            continue
        out.append(text[last:m.start()])
        out.append(new)
        last = m.end()
        counts["id rewritten (inside a note)"] += 1
    out.append(text[last:])
    return "".join(out)


def lines_inside_block_comment(text):
    """[bool] per line: does the line start inside a /* */ comment (strings and // comments respected)?"""
    inside = []
    in_block = False
    i = 0
    n = len(text)
    inside.append(False)
    while i < n:
        c = text[i]
        if c == "\n":
            inside.append(in_block)
            i += 1
            continue
        if in_block:
            if c == "*" and i + 1 < n and text[i + 1] == "/":
                in_block = False
                i += 2
                continue
            i += 1
            continue
        if c == "/" and i + 1 < n and text[i + 1] == "*":
            in_block = True
            i += 2
            continue
        if c == "/" and i + 1 < n and text[i + 1] == "/":
            while i < n and text[i] != "\n":
                i += 1
            continue
        if c in "\"'":
            quote = c
            i += 1
            while i < n and text[i] != quote and text[i] != "\n":
                i += 2 if text[i] == "\\" else 1
            i += 1
            continue
        i += 1
    return inside


def fmt(kind, segment, procedure):
    return "%s%03dp%02d" % (kind, segment, procedure)


def clean(text, places, rel, counts, worklist):
    lines = text.split("\n")
    stripped = strip_c(text).split("\n")
    in_block = lines_inside_block_comment(text)
    out = []
    i = 0
    while i < len(lines):
        raw = lines[i]
        line = raw.rstrip("\r")
        cr = raw[len(line):]
        if BLOCK_OPEN.match(line) and i + 1 < len(lines) and BLOCK_MOO2.match(lines[i + 1].rstrip("\r")):
            j = i + 1
            while j < len(lines) and "*/" not in lines[j]:
                j += 1
            body = [l.rstrip("\r").strip() for l in lines[i + 1:j + 1]]
            if j < len(lines) and all(DECLARATION_LINE.match(b) for b in body):
                counts["MoO2 declaration block removed"] += 1
                counts["  lines in them"] += j - i + 1
                i = j + 1
                continue
            worklist.append((rel, i + 1, "MoO2 block with more than declarations", line.strip() + " ... " + " | ".join(b for b in body if b and not DECLARATION_LINE.match(b))[:160]))
        if in_block[i]:
            # inside a /* */ note: only repad an id; quoted MoO2/1oom lines stay; drake178 text goes to a person
            m = ID_ANY.match(line)
            if m:
                # a note quoting an id keeps its words: `// WZD o161p24  Terrain.c  Square_Is_Sailable()` -> `// WZD o161p024  Terrain.c  ...`
                kind = "o" if m.group(3) in ("o", "ovr") else "s"
                out.append("%s// %s %s%s%s" % (m.group(1), m.group(2), fmt(kind, int(m.group(4)), int(m.group(5))), m.group(6).rstrip(), cr))
                counts["id rewritten (inside a block comment)"] += 1
            else:
                if "drake178" in line:
                    worklist.append((rel, i + 1, "drake178 note", line.strip()))
                out.append(raw)
            i += 1
            continue
        m = ID_ANY.match(line)
        if m:
            indent, tag, kind, segment, procedure, rest = m.group(1), m.group(2), "o" if m.group(3) in ("o", "ovr") else "s", int(m.group(4)), int(m.group(5)), m.group(6)
            if rest.strip():
                worklist.append((rel, i + 1, "id line with more after the id", line.strip()))
                out.append(raw)
            else:
                new_id = fmt(kind, segment, procedure)
                name = function_after(lines, stripped, i)
                truth = places.get((tag, name), []) if name else []
                if len(truth) == 1 and truth[0] != (kind, segment, procedure):
                    new_id = fmt(*truth[0])
                    counts["id corrected to 1.31's place"] += 1
                    worklist.append((rel, i + 1, "id corrected (check)", "%s -> %s %s  (%s)" % (line.strip(), tag, new_id, name)))
                out.append("%s// %s %s%s" % (indent, tag, new_id, cr))
                counts["id rewritten"] += 1
            i += 1
            continue
        if DRAKE_NAME.match(line):
            counts["drake178 name line removed"] += 1
            i += 1
            continue
        if MOO2_1OOM_LINE.match(line):
            if reads_like_a_note(line):
                worklist.append((rel, i + 1, "MoO2/1oom line that reads like a note", line.strip()))
                out.append(raw)
                i += 1
                continue
            counts["%s line removed" % MOO2_1OOM_LINE.match(line).group(1)] += 1
            i += 1
            continue
        if "drake178" in line:
            worklist.append((rel, i + 1, "drake178 note", line.strip()))
        out.append(raw)
        i += 1
    return repad_inline_ids("\n".join(out), counts)


def code_only(text):
    return [l.strip() for l in strip_c(text).split("\n") if l.strip()]


def preprocessor(text):
    return [l.strip() for l in text.split("\n") if l.strip().startswith("#")]


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    p.add_argument("--repo", default=REPO)
    p.add_argument("--maps", required=True)
    p.add_argument("--apply", action="store_true")
    p.add_argument("--worklist")
    a = p.parse_args(argv)
    places = load_places(a.maps)
    counts = collections.Counter()
    worklist = []
    changed = failed = 0
    for d in ("MoM/src", "MoX/src"):
        for path in sorted(glob.glob(os.path.join(a.repo, d, "**", "*.[ch]"), recursive=True)):
            rel = os.path.relpath(path, a.repo).replace(os.sep, "/")
            with open(path, encoding="latin-1", newline="") as f:
                text = f.read()
            new = clean(text, places, rel, counts, worklist)
            if new == text:
                continue
            if code_only(new) != code_only(text) or preprocessor(new) != preprocessor(text):
                print("cleanup: %s: the code would change; not written" % rel, file=sys.stderr)
                failed += 1
                continue
            changed += 1
            if a.apply:
                with open(path, "w", encoding="latin-1", newline="") as f:
                    f.write(new)
    for k in sorted(counts):
        print("%6d  %s" % (counts[k], k))
    kinds = collections.Counter(w[2] for w in worklist)
    for k in sorted(kinds):
        print("%6d  left for a person: %s" % (kinds[k], k))
    print("%d file(s) %s, %d refused" % (changed, "written" if a.apply else "would change", failed))
    if a.worklist:
        with open(a.worklist, "w", encoding="utf-8", newline="\n") as f:
            f.write("# Reference-comment cleanup: left for a person\n\n")
            for kind in sorted(kinds):
                f.write("## %s (%d)\n\n" % (kind, kinds[kind]))
                for rel, line, k, what in worklist:
                    if k == kind:
                        f.write("- [%s:%d](../../%s#L%d)  `%s`\n" % (rel, line, rel, line, what.replace("`", "'")))
                f.write("\n")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
