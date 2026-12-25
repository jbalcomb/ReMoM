#!/usr/bin/env python3
"""
marker_scan.py - inventory the TODO / DEDU / BUG / BUGBUG / WASBUG / WTF / WIP / STUB markers in ReMoM's C sources.

Every tracked *.c / *.h / *.cpp is scanned (ext/, out/, IDE/, frozen/ excluded).  Markers are whole upper-case words, so the BUG inside OGBUG, REBUG and
DEBUG does not count, while `; BUG:`, BUGBUG and the `__WIP` / `__STUB` name suffixes do.  Each hit is attributed to the function it sits in.

It also cross-checks doc/@TODO/stub_wip_todo.md against the code: open entries that are real, renamed-but-unticked, or name no function at all.

The plan this measures is doc/@AI_Plans/PLAN-Marker-Cleanup.md; how to run it is doc/@Devel/Marker-Scan.md.

Usage (from the repo root):
  python3 tools/marker_scan.py [--out DIR]

Writes to DIR (default out/marker_scan/):
  marker_hits.tsv        every hit: category, file, line, marker, function, text
  marker_functions.tsv   per-function counts
  suffix_defined.tsv     functions still defined with a __WIP / __STUB suffix
  suffix_stale.tsv       __WIP / __STUB names still referenced but no longer defined
  todo_status.tsv        each open stub_wip_todo.md entry: open / renamed-unticked / not-found
and prints a summary.
"""
import argparse
import collections
import os
import re
import subprocess
import sys

SKIP_PREFIXES = ("ext/", "out/", "IDE/", "frozen/", "autom4te.cache/")
TOKENS = ["TODO", "DEDU", "BUG", "BUGBUG", "WASBUG", "WTF", "WIP", "STUB"]
MARK = re.compile(r"(?<![A-Za-z0-9])(?<!non-)(TODO|DEDU|BUGBUG|WASBUG|BUG|WTF|WIP|STUB)(?![A-Za-z0-9])")
SUFFIX_NAME = re.compile(r"\b[A-Za-z_]\w*?__(?:WIP|STUB)\b")
FUNC_HEAD = re.compile(r"^(?!typedef\b|struct\b|union\b|enum\b|extern\b|return\b|if\b|else\b|while\b|for\b|switch\b|#)[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;]*$")
ASM_OP = re.compile(r"TODO\s+(mov|push|pop|call|cmp|jmp|lea|les|add|sub|inc|dec|xor|or|and|test|\[)\b", re.I)
CALL = re.compile(r"TODO:?\s+(?:[\w\[\]\.\->]+\s*=\s*(?:\([^)]*\)\s*)?)?&?[A-Za-z_]\w*\s*\(")


def tracked_sources(repo):
    # --others --exclude-standard picks up new (untracked) files; the exists() check drops files deleted or renamed in the working tree
    out = subprocess.run(["git", "-C", repo, "ls-files", "--cached", "--others", "--exclude-standard", "*.c", "*.h", "*.cpp"], capture_output=True, text=True, check=True).stdout.split()
    return sorted(set(f for f in out if not f.startswith(SKIP_PREFIXES) and os.path.isfile(os.path.join(repo, f))))


def read_lines(repo, rel):
    with open(os.path.join(repo, rel), encoding="latin-1") as fh:
        return [l.rstrip("\r") for l in fh.read().split("\n")]


def function_spans(lines):
    """Yield (name, first_line, last_line) for each definition whose `{` starts a later line at column 0 and whose body ends at a column-0 `}`."""
    i = 0
    while i < len(lines):
        m = FUNC_HEAD.match(lines[i])
        if m:
            j = i + 1
            while j < len(lines) and lines[j].strip() == "":
                j += 1
            if j < len(lines) and lines[j].startswith("{"):
                k = j + 1
                while k < len(lines) and not lines[k].startswith("}"):
                    k += 1
                yield m.group(1), i + 1, k + 1
                i = k
        i += 1


def area(path):
    parts = path.split("/")
    return "/".join(parts[:2]) if parts[0] in ("MoM", "MoX", "STU", "platform", "tools") else parts[0]


def near_tag(lines, ln, span=3):
    lo, hi = max(0, ln - 1 - span), min(len(lines), ln + span)
    return any(re.search(r"\b(OGBUG|REBUG)\b", lines[k]) for k in range(lo, hi))


def near_answer(lines, ln, span=3):
    """A CLAUDE note within `span` lines answers a BUG / DEDU / WTF question (Standard-Cleanup.md step 8)."""
    lo, hi = max(0, ln - 1 - span), min(len(lines), ln + span)
    return any(re.search(r"/\*\s*CLAUDE\s*\*/", lines[k]) for k in range(lo, hi))


def answered_run(lines, ln):
    """A run of commented-out `// ... TODO` lines whose first line is directly below a CLAUDE note."""
    k = ln - 1
    if not lines[k].lstrip().startswith("//"):
        return False
    while k > 0 and lines[k - 1].lstrip().startswith("//") and "TODO" in lines[k - 1]:
        k -= 1
    return k > 0 and re.search(r"/\*\s*CLAUDE\s*\*/", lines[k - 1]) is not None


def ported_below(lines, ln, span=60):
    """A commented-out `// TODO` original whose REBUG replacement follows within `span` lines.

    The REBUG must be about the same thing: the REBUG line or the 25 lines after it name at least one identifier
    (4+ characters, not an asm mnemonic or a marker word) that appears in the TODO line.
    """
    if not lines[ln - 1].lstrip().startswith("//"):
        return False
    stop = {"TODO", "word", "byte", "ptr", "offset", "help_idx", "entry_idx", "CLAUDE", "REBUG", "OGBUG", "HACK"}
    words = set(w for w in re.findall(r"[A-Za-z_]\w{3,}", lines[ln - 1]) if w not in stop and not re.fullmatch(r"(mov|push|call|cmp|imul|shl|add)\w*", w))
    if not words:
        return False
    hi = min(len(lines), ln + span)
    for k in range(ln, hi):
        if re.search(r"\bREBUG\b", lines[k]):
            window = " ".join(lines[k:min(len(lines), k + 26)])
            return any(re.search(r"\b" + re.escape(w) + r"\b", window) for w in words)
    return False

def classify(rel, tok, kind, text, lines, ln):
    if kind == "ident":
        return "ident: __WIP/__STUB name"
    if "/tests/" in rel or rel.startswith("tests/"):
        return "tests"
    if not rel.startswith(("MoM/", "MoX/")):
        return "non-game (" + rel.split("/")[0] + ")"
    if tok in ("BUG", "BUGBUG", "WASBUG"):
        tagged = near_tag(lines, ln)
        if not tagged and near_answer(lines, ln):
            return "BUG/BUGBUG note - answered by CLAUDE note"
        questioned = ("¿" in text) or ("?" in text)
        base = "drake178 ; BUG" if re.search(r";\s*BUG", text) else ("WASBUG" if tok == "WASBUG" else "BUG/BUGBUG note")
        return "%s - %s%s" % (base, "tagged OGBUG/REBUG nearby" if tagged else "UNTAGGED", " (questioned)" if (questioned and not tagged) else "")
    if tok in ("DEDU", "WTF") and near_answer(lines, ln):
        return tok + " - answered by CLAUDE note"
    if tok == "DEDU":
        return "DEDU"
    if tok == "WTF":
        return "WTF"
    if tok == "TODO" and ported_below(lines, ln):
        return "TODO: commented-out original, ported (REBUG below)"
    if tok == "TODO" and answered_run(lines, ln):
        return "TODO: commented-out scratch, answered by CLAUDE note above"
    if tok == "TODO" and near_answer(lines, ln, span=1):
        return "TODO - answered by CLAUDE note"
    if tok in ("WIP", "STUB"):
        return "WIP/STUB comment"
    if "_help_entries" in text or "help_idx" in text or re.search(r"\bHLP_", text):
        return "TODO: help-list setup not ported"
    if re.search(r"\b(DLOG|dbg_prn|trc_prn|printf|STU_DEBUG|DBG)\b", text):
        return "TODO: debug-logging scaffolding"
    if re.search(r"\bEMM_|\bEMS", text):
        return "TODO: EMS/EMM call replaced"
    if re.search(r"\b(Play_Sound|Stop_|Audio_|SND_|Music|sound|MIDI|music)", text):
        return "TODO: sound/music call"
    if re.search(r"VGA_|Palette|Cycle_|Slide", text):
        return "TODO: VGA/palette call"
    if ASM_OP.search(text):
        return "TODO: asm line not translated"
    if CALL.search(text):
        return "TODO: commented-out call"
    if re.search(r"TODO\s*(\*/)?\s*$", text):
        return "TODO: bare (no text)"
    return "TODO: free-text note"


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--out", default=os.path.join("out", "marker_scan"))
    ap.add_argument("--repo", default=".")
    args = ap.parse_args()
    repo = args.repo
    os.makedirs(args.out, exist_ok=True)

    hits = []
    defs = {}  # name -> (file, line, body_lines)
    refs = collections.Counter()
    for rel in tracked_sources(repo):
        lines = read_lines(repo, rel)
        owner = [""] * (len(lines) + 2)
        for name, first, last in function_spans(lines):
            defs.setdefault(name, (rel, first, last - first))
            for k in range(first, last + 1):
                owner[k] = name
        for ln, line in enumerate(lines, 1):
            for sm in SUFFIX_NAME.finditer(line):
                refs[sm.group(0)] += 1
            stripped = line.strip()
            for mm in MARK.finditer(line):
                pre = line[:mm.start()]
                if pre.endswith("_"):
                    kind = "ident"
                elif ("//" in pre) or ("/*" in pre) or stripped.startswith(("*", "/*", ";")):
                    kind = "comment"
                else:
                    kind = "code"
                cat = classify(rel, mm.group(1), kind, stripped, lines, ln)
                hits.append((cat, rel, ln, mm.group(1), kind, owner[ln], stripped[:200]))

    def write_tsv(name, header, rows):
        with open(os.path.join(args.out, name), "w", encoding="utf-8") as fh:
            fh.write("\t".join(header) + "\n")
            for r in rows:
                fh.write("\t".join(str(x).replace("\t", " ") for x in r) + "\n")

    write_tsv("marker_hits.tsv", ["category", "file", "line", "marker", "kind", "function", "text"], hits)

    per_func = collections.defaultdict(collections.Counter)
    for cat, rel, ln, tok, kind, func, text in hits:
        if kind != "ident":
            per_func[(rel, func)][tok] += 1
    write_tsv("marker_functions.tsv", ["file", "function"] + TOKENS + ["total"],
              [[rel, func or "(file scope)"] + [c[t] for t in TOKENS] + [sum(c.values())] for (rel, func), c in sorted(per_func.items(), key=lambda kv: -sum(kv[1].values()))])

    suffixed = {n: d for n, d in defs.items() if re.search(r"__(WIP|STUB)$", n)}
    write_tsv("suffix_defined.tsv", ["function", "file", "line", "body_lines"], [[n, f, ln, sz] for n, (f, ln, sz) in sorted(suffixed.items(), key=lambda kv: kv[1][:2])])
    stale = []
    for n, count in sorted(refs.items()):
        if n in defs:
            continue
        base = re.sub(r"__(WIP|STUB)$", "", n)
        while re.search(r"__(WIP|STUB)$", base):
            base = re.sub(r"__(WIP|STUB)$", "", base)
        stale.append([n, count, base, "%s:%d" % defs[base][:2] if base in defs else ""])
    write_tsv("suffix_stale.tsv", ["name", "references", "base_name", "base_defined_at"], stale)

    # stub_wip_todo.md cross-check
    todo_rows = []
    todo_path = os.path.join(repo, "doc", "@TODO", "stub_wip_todo.md")
    section = ""
    with open(todo_path, encoding="utf-8") as fh:
        for line in fh:
            h = re.match(r"##\s+(.*)", line)
            if h:
                section = h.group(1).strip()
            m = re.match(r"\s*- \[ \]\s+(\w+)(.*)", line)
            if not m:
                continue
            name = m.group(1)
            base = re.sub(r"__(WIP|STUB)$", "", name)
            if name in defs:
                status, where = "open", defs[name]
            elif base != name and base in defs:
                status, where = "renamed-unticked", defs[base]
            else:
                status, where = "not-found", None
            todo_rows.append([status, section, name, "%s:%d" % where[:2] if where else "", m.group(2).strip()])
    write_tsv("todo_status.tsv", ["status", "section", "name", "defined_at", "note"], todo_rows)

    # summary
    by_area = collections.defaultdict(collections.Counter)
    cats = collections.Counter()
    for cat, rel, ln, tok, kind, func, text in hits:
        cats[cat] += 1
        if kind != "ident":
            by_area[area(rel)][tok] += 1
    print("area\t" + "\t".join(TOKENS) + "\ttotal")
    for a in sorted(by_area, key=lambda a: -sum(by_area[a].values())):
        c = by_area[a]
        print(a + "\t" + "\t".join(str(c[t]) for t in TOKENS) + "\t" + str(sum(c.values())))
    print()
    for c, n in sorted(cats.items(), key=lambda kv: -kv[1]):
        print("%5d  %s" % (n, c))
    print()
    print("hits: %d   __WIP/__STUB defined: %d   stale __WIP/__STUB names: %d" % (len(hits), len(suffixed), len(stale)))
    print("stub_wip_todo.md open entries:", dict(collections.Counter(r[0] for r in todo_rows)))
    print("output:", os.path.abspath(args.out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
