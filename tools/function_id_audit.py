#!/usr/bin/env python3
"""
function_id_audit.py - list every 1.31 function that ReMoM has not reconstructed, by function id.

The asm export is the authority for what exists: every `proc` in WIZARDS.asm and MAGIC.asm gets its id from its segment (`seg`/`ovr`) and
its 1-based place in that segment (`WZD o128p10`).  ReMoM's side is the `// WZD oNNNpMM` / `// MGC sNNNpMM` comments in the *.c / *.cpp
sources.  An id counts as reconstructed when a function definition follows its comment, before any other code.  Id comments stacked on
consecutive lines (`// MGC o061p01` / `// WZD o106p01`) share the definition below them.

Every id that is not reconstructed is reported with one status:
  header-only   the id comment is there, but no definition follows it (a commented-out prototype or name, or nothing)
  no-id         no *.c file carries the id at all
  other         the id comment is followed by code that is not a function definition (data, or a layout the scan cannot read)
and, when a function with the asm's name is defined somewhere, `name-defined` (the function may exist under a missing or misplaced id).

Not reported: the C runtime, the AIL driver and the overlay manager (WZD s000 s037 s039 s040, MGC s000 s035 s037), and MAGIC.EXE's
library segments (MGC sNNN), which ReMoM carries once, under the WIZARDS.EXE ids.

Usage (from the repo root):
  python3 tools/function_id_audit.py --asm-dir /j/STU_DASM/IDA55_MOM131 [--out FILE] [--all]

--all also reports the excluded segments.  Writes a TSV (default out/function_id_audit.tsv) and prints a summary.
The work list built from it is doc/@TODO/Unreconstructed-Functions.md.
"""
import argparse
import collections
import glob
import os
import re
import sys

EXCLUDED_SEGMENTS = {"WZD s000", "WZD s037", "WZD s039", "WZD s040", "MGC s000", "MGC s035", "MGC s037"}
SOURCE_DIRS = ("MoM/src", "MoX/src", "src", "platform", "STU/src")
ID_RE = re.compile(r"^\s*//\s*(WZD|MGC)\s+([so])(\d+)p(\d+)\b")
SIGNATURE_RE = re.compile(r"^(?:static\s+)?[A-Za-z_][\w\s\*]*?\b(\w+)\s*\(")
NOT_FUNCTIONS = ("if", "for", "while", "switch", "return", "sizeof")


def asm_ids(asm_dir, exe, tag):
    ids = {}
    segment = None
    count = 0
    path = os.path.join(asm_dir, exe + ".asm")
    for line in open(path, encoding="latin-1"):
        m = re.match(r"^segment (seg|ovr)(\d+)\s", line)
        if m:
            segment = ("s" if m.group(1) == "seg" else "o", int(m.group(2)))
            count = 0
            continue
        if line.startswith("ends "):
            segment = None
            continue
        m = re.match(r"^proc (\S+)", line)
        if m and segment:
            count += 1
            ids["%s %s%03dp%02d" % (tag, segment[0], segment[1], count)] = m.group(1)
    return ids


def strip_comments(text):
    """Blank out comments, keeping every newline so line numbers still match."""
    out = []
    i = 0
    n = len(text)
    while i < n:
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            out.append(" " * (j - i))
            i = j
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append("".join("\n" if c == "\n" else " " for c in text[i:j]))
            i = j
        elif text[i] in "\"'":
            quote = text[i]
            j = i + 1
            while j < n and text[j] != quote and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            out.append(text[i:j + 1])
            i = j + 1
        else:
            out.append(text[i])
            i += 1
    return "".join(out)


def remom_ids(repo):
    files = []
    for d in SOURCE_DIRS:
        for ext in ("*.c", "*.cpp"):
            files += glob.glob(os.path.join(repo, d, "**", ext), recursive=True)
    found = collections.defaultdict(list)
    defined_names = set()
    for path in files:
        raw = open(path, encoding="latin-1").read()
        raw_lines = raw.split("\n")
        code_lines = strip_comments(raw).split("\n")
        defined_names.update(re.findall(r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\([^;{]*\)\s*\n?\s*\{", strip_comments(raw), re.M))
        id_lines = [i for i, line in enumerate(raw_lines) if ID_RE.match(line)]
        for idx, i in enumerate(id_lines):
            m = ID_RE.match(raw_lines[i])
            key = "%s %s%03dp%02d" % (m.group(1), m.group(2), int(m.group(3)), int(m.group(4)))
            nxt = idx + 1
            while nxt < len(id_lines) and id_lines[nxt] == id_lines[nxt - 1] + 1:
                nxt += 1
            stop = id_lines[nxt] if nxt < len(id_lines) else len(code_lines)
            kind = "header-only"
            for j in range(i + 1, stop):
                s = code_lines[j].strip()
                if not s or s.startswith("#") or ID_RE.match(raw_lines[j]):
                    continue
                sig = SIGNATURE_RE.match(s)
                if sig and sig.group(1) not in NOT_FUNCTIONS and re.match(r"[^;{]*\)\s*\{", " ".join(x.strip() for x in code_lines[j:j + 40])):
                    kind = "defined"
                else:
                    kind = "other"
                break
            found[key].append((os.path.relpath(path, repo).replace("\\", "/"), i + 1, kind))
    return found, defined_names


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--asm-dir", required=True, help="directory holding WIZARDS.asm and MAGIC.asm (the 1.31 IDA export)")
    ap.add_argument("--out", default=os.path.join("out", "function_id_audit.tsv"))
    ap.add_argument("--all", action="store_true", help="also report the runtime and MAGIC.EXE library segments")
    args = ap.parse_args()
    if not os.path.isdir("MoM/src"):
        sys.exit("function_id_audit.py: run it from the repo root (MoM/src not found)")
    asm = {}
    asm.update(asm_ids(args.asm_dir, "WIZARDS", "WZD"))
    asm.update(asm_ids(args.asm_dir, "MAGIC", "MGC"))
    found, defined_names = remom_ids(".")
    rows = []
    for key in sorted(asm):
        segment = key[:8]
        if not args.all and (segment in EXCLUDED_SEGMENTS or key.startswith("MGC s")):
            continue
        occurrences = found.get(key, [])
        if any(o[2] == "defined" for o in occurrences):
            continue
        if not occurrences:
            status = "no-id"
        elif all(o[2] == "header-only" for o in occurrences):
            status = "header-only"
        else:
            status = "other"
        where = "; ".join("%s:%d" % (o[0], o[1]) for o in occurrences)
        rows.append((key, asm[key], status, where, "name-defined" if asm[key] in defined_names else ""))
    os.makedirs(os.path.dirname(args.out) or ".", exist_ok=True)
    with open(args.out, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("id\tasm_name\tstatus\twhere\tnote\n")
        for row in rows:
            fh.write("\t".join(row) + "\n")
    counts = collections.Counter(r[2] for r in rows)
    print("asm functions: %d   not reconstructed: %d   (%s)" % (len(asm), len(rows), ", ".join("%s %d" % kv for kv in sorted(counts.items()))))
    print("name-defined (the function may exist under a missing or misplaced id): %d" % sum(1 for r in rows if r[4]))
    print("written: %s" % args.out)


if __name__ == "__main__":
    main()
