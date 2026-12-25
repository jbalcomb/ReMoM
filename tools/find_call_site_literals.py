#!/usr/bin/env python3
"""
find_call_site_literals.py - list the original's strings that ReMoM still writes as literals at a call site.

AGENTS.md: every string the original uses is a char array, one per string per module, declared under its dseg address, and the code
passes the array.  This tool finds the literals that break that rule.

The asm export is the authority.  Each reconstructed function's id (`// WZD o050p03`) gives its proc in WIZARDS.lst / MAGIC.lst (the
segment, then the 1-based place of the proc in it, as tools/function_id_audit.py counts them).  A string the proc uses shows up as an
immediate dseg offset (`mov ax, 3050h` / `push 3050h`); the string is read from the dseg bytes of the listing at that offset.  A literal
in the function's C body is the original's string when one of those offsets holds exactly its text; it is reported with that address.

Every literal in MoM/src and MoX/src is given one status:
  og        in a function with an id, and the proc uses a dseg string with the same text: convert it to an array
  glue      in a function with an id, but the proc uses no dseg string with that text: ReMoM's own (may stay a literal)
  no-id     in a function with no id: ReMoM's own code, or a function whose id is missing (check by hand)
  table     in an initializer outside any function that is not a char array (a table of string pointers, a struct): check by hand
  array     the initializer of a char array, or of a local array of strings or structs (copied from dseg): already the rule's form
Literals in comments, #include / #error / #pragma lines, log / print / assert calls and #ifdef STU_DEBUG blocks are not listed.

For an `og` row the `array` column names an array already declared under the same `// WZD dseg:XXXX` / `// MGC dseg:XXXX` comment, if
there is one, so the call site can use it.  `MISMATCH:name` says the array there holds different text than the asm: fix the array first.

Usage (from the repo root):
  python3 tools/find_call_site_literals.py --asm-dir /j/STU_DASM/IDA55_MOM131 [--out FILE] [--all] [--check]

Writes a fixed-width worklist (default out/call_site_literals.fwv; only `og` rows unless --all) and prints a summary.
--check exits 1 while any `og` row is left.
"""
import argparse
import collections
import glob
import os
import re
import sys

SOURCE_DIRS = ("MoM/src", "MoX/src")
ID_RE = re.compile(r"^\s*//\s*(WZD|MGC)\s+([so])(\d+)p(\d+)\b")
DSEG_COMMENT_RE = re.compile(r"^\s*//\s*(WZD|MGC)\s+dseg:([0-9A-Fa-f]{4})\b")
LOCAL_AGGREGATE_RE = re.compile(r"^\s*(?:struct\s+\w+|char)\s+\w+\s*(?:\[[^\]]*\])+\s*=\s*\{")
ARRAY_DECL_RE = re.compile(r'^\s*(?:/\*\s*[A-Z]+\s*\*/\s*)*(?:static\s+)?char\s+(\w+)\s*\[\s*\w*\s*\]\s*=\s*("(?:[^"\\]|\\.)*")?')
DEF_RE = re.compile(r"^(?:static\s+)?[A-Za-z_][\w\s\*]*?\b(\w+)\s*\([^;]*$")
NOT_FUNCTIONS = ("if", "for", "while", "switch", "return", "sizeof", "else")
LOG_RE = re.compile(r"\b(dbg_prn|trc_prn|LOG_\w+|STU_LOG\w*|fprintf|printf|puts|assert\w*|STU_DEBUG_BREAK|CLOG\w*|Check_Game_State\w*|"
                    r"Integrity_Check\w*|STU_CHECKPOINT\w*)\s*\(")
DEBUG_IF_RE = re.compile(r"^\s*#\s*if(n?def)?\b.*\b(STU_DEBUG|STU_TRACE|_DEBUG|DEBUG)\b")
EXTERN_C_RE = re.compile(r'^\s*extern\s+"C"')  # the C++ linkage guard, not a string
STRING_RE = re.compile(r'"(?:[^"\\\n]|\\.)*"')
EXE = {"WZD": "WIZARDS", "MGC": "MAGIC"}
MIN_STRING_OFFSET = 256  # a dseg string offset is an immediate in hex; the small values below this are counts and sizes, not strings


# ---------------------------------------------------------------- asm side

def read_listing(path):
    """Return (procs by id, dseg base, dseg bytes).  procs: id -> (name, [immediate values])."""
    lines = open(path, encoding="latin-1").read().split("\n")
    procs = {}
    segment = None
    count = 0
    current = None
    dseg_start = dseg_end = None
    for i, line in enumerate(lines):
        m = re.match(r"^[0-9A-F]{8} segment (seg|ovr)(\d+)\s", line)
        if m:
            segment = ("s" if m.group(1) == "seg" else "o", int(m.group(2)))
            count = 0
            continue
        if re.match(r"^[0-9A-F]{8} segment dseg\s", line):
            dseg_start = i
            segment = None
            continue
        if dseg_start is not None and dseg_end is None and re.match(r"^[0-9A-F]{8} (ends dseg|segment )", line):
            dseg_end = i
        if re.match(r"^[0-9A-F]{8} ends ", line):
            segment = None
            current = None
            continue
        m = re.match(r"^[0-9A-F]{8} proc (\S+)", line)
        if m and segment:
            count += 1
            current = []
            procs["%s%03dp%02d" % (segment[0], segment[1], count)] = (m.group(1), current)
            continue
        if re.match(r"^[0-9A-F]{8} endp ", line):
            current = None
            continue
        if current is not None:
            body = line[9:].split(";")[0]
            body = re.sub(r"\[[^\]]*\]", "", body)  # a [reg+XXXXh] operand addresses data, it doesn't pass a string
            for v in re.findall(r"\b([0-9A-F]+)h\b", body):
                if int(v, 16) >= MIN_STRING_OFFSET:
                    current.append(int(v, 16))
    base, data = dseg_bytes(lines[dseg_start:dseg_end])
    return procs, base, data


def dseg_bytes(lines):
    mem = {}
    for line in lines:
        m = re.match(r"^([0-9A-F]{8})\s+(?:[\w@$?]+\s+)?(db|dw|dd)\s+(.*)$", line)
        if not m:
            continue
        addr = int(m.group(1), 16)
        width = {"db": 1, "dw": 2, "dd": 4}[m.group(2)]
        out = []
        for tok in re.findall(r"'(?:[^']|'')*'|[^,]+", m.group(3).split(";")[0].strip()):
            tok = tok.strip()
            if not tok:
                continue
            dup = re.match(r"^(\w+)\s+dup\((.*)\)$", tok)
            if dup:
                n = number(dup.group(1))
                v = number(dup.group(2).strip())
                out += list(((v if v is not None else 0) & ((1 << (8 * width)) - 1)).to_bytes(width, "little")) * (n or 0)
            elif tok.startswith("'"):
                out += list(tok[1:-1].replace("''", "'").encode("latin-1"))
            else:
                v = number(tok)
                out += list((v & ((1 << (8 * width)) - 1)).to_bytes(width, "little")) if v is not None else [255] * width
        for k, b in enumerate(out):
            mem[addr + k] = b
    base = min(mem)
    return base, bytes(mem.get(a, 255) for a in range(base, max(mem) + 1))


def number(tok):
    try:
        return int(tok[:-1], 16) if tok.lower().endswith("h") else int(tok)
    except ValueError:
        return None


def string_at(data, offset):
    if offset < 0 or offset >= len(data):
        return None
    end = data.find(b"\0", offset)
    if end < 0:
        return None
    return data[offset:end].decode("latin-1")


# ---------------------------------------------------------------- C side

def strip_comments(text):
    """Blank out comments, keep strings and every newline."""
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


def unescape(literal):
    def repl(m):
        e = m.group(1)
        if e[0] == "x":
            return chr(int(e[1:], 16))
        if e[0] in "01234567":
            return chr(int(e, 8))
        return {"n": "\n", "t": "\t", "r": "\r", "a": "\a", "b": "\b", "f": "\f", "v": "\v"}.get(e, e)
    return re.sub(r"\\(x[0-9A-Fa-f]{1,2}|[0-7]{1,3}|.)", repl, literal[1:-1])


def scan_file(path):
    """Yield (line_no, literal, function id or None, function name or None, in_function)."""
    raw = open(path, encoding="latin-1").read()
    raw_lines = raw.split("\n")
    lines = strip_comments(raw).split("\n")
    pending_id = None
    func_id = None
    func_name = None
    depth = 0
    in_function = False
    debug_stack = []
    for n, line in enumerate(lines, 1):
        idm = ID_RE.match(raw_lines[n - 1])
        if idm and depth == 0:
            pending_id = "%s %s%s%sp%s" % (idm.group(1), idm.group(2), idm.group(3).zfill(3), "", idm.group(4).zfill(2))
        stripped = line.strip()
        if re.match(r"#\s*if", stripped):
            debug_stack.append(bool(DEBUG_IF_RE.match(line)) or bool(re.match(r"#\s*if\s+0\b", stripped)))
            continue
        if re.match(r"#\s*endif", stripped):
            if debug_stack:
                debug_stack.pop()
            continue
        if re.match(r"#\s*el", stripped):
            if debug_stack:
                debug_stack[-1] = False
            continue
        if depth == 0:
            m = DEF_RE.match(line.lstrip())  # a definition behind a blanked-out comment (`/* HACK */  int16_t F(void)`) starts indented
            if m and m.group(1) not in NOT_FUNCTIONS and not stripped.startswith("#") and "=" not in line.split("(")[0]:
                func_name = m.group(1)
                func_id = pending_id
                pending_id = None
            elif stripped.endswith(";") or "=" in stripped:
                func_name = None
        if not any(debug_stack) and not stripped.startswith("#") and not EXTERN_C_RE.match(line):
            for lit in STRING_RE.findall(line):
                if LOG_RE.search(line):
                    continue
                inside = in_function and depth > 0
                yield n, lit, func_id if inside else None, func_name if inside else None, inside, line
        if depth == 0 and "{" in line:
            in_function = func_name is not None
        depth += line.count("{") - line.count("}")
        if depth <= 0:
            depth = 0
            if "}" in line:
                func_name = None
                func_id = None
                in_function = False


def dseg_arrays(paths):
    """(tag, offset) -> [array names] for arrays declared under a `// WZD dseg:XXXX` comment."""
    found = collections.defaultdict(list)
    for path in paths:
        lines = open(path, encoding="latin-1").read().split("\n")
        for i, line in enumerate(lines):
            m = DSEG_COMMENT_RE.match(line)
            if not m:
                continue
            for j in range(i + 1, min(i + 3, len(lines))):
                d = ARRAY_DECL_RE.match(lines[j])
                if d:
                    found[(m.group(1), int(m.group(2), 16))].append((d.group(1), unescape(d.group(2)) if d.group(2) else None))
                    break
                other = DSEG_COMMENT_RE.match(lines[j])
                if other and int(other.group(2), 16) != int(m.group(2), 16):
                    break
                if lines[j].strip() and not lines[j].strip().startswith("//"):
                    break
    return found


# ---------------------------------------------------------------- main

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--asm-dir", required=True, help="folder holding WIZARDS.lst and MAGIC.lst (1.31)")
    ap.add_argument("--out", default="out/call_site_literals.fwv")
    ap.add_argument("--all", action="store_true", help="also write the glue / no-id / static rows")
    ap.add_argument("--check", action="store_true", help="exit 1 while any og row is left")
    args = ap.parse_args()

    asm = {}
    for tag, exe in EXE.items():
        path = os.path.join(args.asm_dir, exe + ".lst")
        if not os.path.isfile(path):
            sys.exit("find_call_site_literals: %s not found (--asm-dir %s)" % (path, args.asm_dir))
        asm[tag] = read_listing(path)

    files = sorted(p.replace("\\", "/") for d in SOURCE_DIRS for p in glob.glob(os.path.join(d, "**", "*.c"), recursive=True))
    arrays = dseg_arrays(files)

    rows = []
    for path in files:
        for line_no, lit, fid, fname, in_function, line in scan_file(path):
            text = unescape(lit)
            status, where, array = None, "", ""
            if not in_function:
                status = "array" if ARRAY_DECL_RE.match(line) else "table"
            elif LOCAL_AGGREGATE_RE.match(line):
                status = "array"  # a local array (or array of structs) initialized from dseg: its strings are copied into it
            elif fid is None:
                status = "no-id"
            else:
                tag, pid = fid.split()
                procs, base, data = asm[tag]
                proc = procs.get(pid)
                if proc is None:
                    status = "no-id"
                else:
                    hits = sorted({v for v in proc[1] if string_at(data, v) == text})
                    if hits:
                        status = "og"
                        where = " ".join("%s dseg:%04X" % (tag, v) for v in hits)
                        names = [(nm if value == text else "MISMATCH:" + nm) for v in hits for nm, value in arrays.get((tag, v), [])]
                        array = ",".join(dict.fromkeys(names))
                    else:
                        status = "glue"
            rows.append((status, path, line_no, fid or "", fname or "", where, array, lit))

    counts = collections.Counter(r[0] for r in rows)
    og = [r for r in rows if r[0] == "og"]
    distinct = {(r[1], r[5], r[7]) for r in og}
    per_file = collections.Counter(r[1] for r in og)
    reuse = sum(1 for r in og if r[6] and "MISMATCH:" not in r[6])
    mismatch = sorted({r[6] for r in og if "MISMATCH:" in r[6]})

    out_rows = rows if args.all else og
    os.makedirs(os.path.dirname(args.out) or ".", exist_ok=True)
    header = ("status", "location", "id", "function", "dseg", "array", "literal")
    table = [header] + [(r[0], "%s:%d" % (r[1], r[2]), r[3], r[4], r[5], r[6], r[7]) for r in out_rows]
    widths = [max(len(t[i]) for t in table) for i in range(len(header) - 1)]
    with open(args.out, "w", encoding="latin-1", newline="\n") as f:
        for t in table:
            f.write("  ".join(t[i].ljust(widths[i]) for i in range(len(widths))) + "  " + t[-1] + "\n")

    print("find_call_site_literals: %d literals in %s" % (len(rows), ", ".join(SOURCE_DIRS)))
    for status in ("og", "glue", "no-id", "table", "array"):
        print("  %-7s %5d" % (status, counts.get(status, 0)))
    print("og: %d uses, %d distinct (file, address, text), in %d files; %d already have an array declared at their address" %
          (len(og), len(distinct), len(per_file), reuse))
    if mismatch:
        print("arrays declared at the address whose text differs from the asm's (a reconstruction error to fix first): %s" % ", ".join(m.replace("MISMATCH:", "") for m in mismatch))
    for path, n in per_file.most_common():
        print("  %4d  %s" % (n, path))
    print("worklist: %s" % args.out)
    if args.check and og:
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
