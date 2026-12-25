#!/usr/bin/env python3
"""Check that every function defined or declared in the C sources is named in Proper_Snake_Case (AGENTS.md, Naming Conventions).

    python3 tools/check_function_names.py                 # game code (MoM/src, MoX/src); exit 1 if any name breaks the rule
    python3 tools/check_function_names.py PATH...         # only these files / directories
    python3 tools/check_function_names.py --list-allowed  # also list the names accepted by an exception, and why

The rule: split the name at `_`; every piece starts with an upper-case letter or a digit.  Capitals inside a piece are fine
(`EMM_MapnWrite`, `PageFlip_Dissolve`, `VGA_DAC_Write`), so acronyms and SimTex's own run-together words pass.

A name that breaks the rule is still accepted when:
  moo2      it is a MoO2 ORION2.EXE debug-symbol name (the `moo2_name` column of STU-Extras/SimTex_Styles/doc/SimTex-MoO2-Counterparts.fwv):
            the naming rules take a MoO2 name verbatim when one exists, whatever its case;
  empty     it is an `sNNNpMM_empty_function` / `oNNNpMM_empty_function` (the named exception for SimTex's empty functions), its id written
            as in the function-id comments: a 3-digit segment and a 2-digit procedure (`s001p16`, `o058p03`),
            with an `MGC_` prefix for MAGIC.EXE's copy when WIZARDS.EXE has the same id (`MGC_s001p11_empty_function`);
  variant   it is a Proper_Snake_Case name with one `_` appended (`Draw_Mouse_On_Page_`): the second variant of a routine;
  extern    it belongs to someone else's API: `main`, `WinMain`, Miles `AIL_*` and the two functions taken from the AIL example code
            (`load_global_timbre`, `board_ID`), and C library names ReMoM supplies (EXTERNAL).

The default scope is the game code.  STU/src, src and platform follow their own conventions (backend prefixes `sdl2_` / `sdl3_` /
`win_`, file-local helpers such as `ini_` / `graf_`, `dbg_prn` / `trc_prn`); pass their paths to check them against the same rule.

Reported, one line each, as `path:line  name  why`:
  case      a piece starts with a lower-case letter (`get_Thing`, `drawMap`, `main_loop`)
  marker    a status marker the standard cleanup removes: `__WIP`, `__STUB`, `__NIU`, `__GEMINI`, ... or a `UU_` / `NIU_` prefix
  leading_  starts with `_` (reserved for the implementation in C)
  empty_    has an empty piece inside the name (`A__B`) that is not one of the markers above

Found by scanning each file with comments, strings and preprocessor lines blanked: at brace depth 0 (an `extern "C" {` block
counts as depth 0), `name(` with a type before it and `{` (definition) or `;` / `,` (declaration) after the matching `)`.
Function pointers (`(*name)(`), macro bodies and calls inside initializers are not functions and are skipped.

stdlib only.
"""

import argparse
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEFAULT_DIRS = ("MoM/src", "MoX/src")
# The table lives in STU-Extras/SimTex_Styles (sibling checkout of ReMoM); SIMTEX_STYLES_DIR overrides where that folder is.
SIMTEX_STYLES = os.environ.get("SIMTEX_STYLES_DIR") or os.path.join(os.path.dirname(REPO), "STU-Extras", "SimTex_Styles")
COUNTERPARTS = os.path.join(SIMTEX_STYLES, "doc", "SimTex-MoO2-Counterparts.fwv")

STATUS_SUFFIX = re.compile(r"__(WIP|NIU|STUB|SUTB|GEMINI|COPILOT|NOP|DUPE|MSDOS|ALWAYS_FALSE|\d+)$")
STATUS_PREFIX = re.compile(r"^(UU|NIU)_")
EMPTY_FUNCTION = re.compile(r"^(MGC_)?[so]\d{3}p\d{2}_empty_function$")
# Not ours to name: entry points, Miles Sound System, and C library / compiler names ReMoM defines or declares itself.
EXTERNAL_PREFIX = ("AIL_",)
EXTERNAL = {"main", "WinMain", "wWinMain", "DllMain", "strcasecmp", "strncasecmp", "stricmp", "strnicmp", "strlwr", "strupr",
            "load_global_timbre", "board_ID"}   # AIL example code: XPLAY.C / MIXDEMO.C and BLASTER.C

NOT_FUNCTIONS = {"if", "while", "for", "switch", "return", "sizeof", "defined", "__declspec", "__attribute__", "alignas",
                 "_Alignas", "_Static_assert", "static_assert", "__pragma", "_Pragma", "decltype", "typeof", "__typeof__"}
IDENT = re.compile(r"[A-Za-z_]\w*")


def strip_c(text):
    """Same length as `text`: comments, strings, character literals and preprocessor lines (with their continuations) blanked."""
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
                if text[i] not in "\r\n":
                    out[i] = " "
                i += 1
            if i < n and text[i] == quote:
                out[i] = " "
                i += 1
            continue
        i += 1
    return "".join(out)


def matching_paren(s, i):
    """Index just past the `)` that closes the `(` at s[i], or -1."""
    depth = 0
    n = len(s)
    while i < n:
        if s[i] == "(":
            depth += 1
        elif s[i] == ")":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return -1


def functions_in(text):
    """[(line, name, 'def' | 'decl')] for every function defined or declared at file scope."""
    s = strip_c(text)
    found = []
    depth = 0
    extern_c_depths = []   # brace depths opened by `extern "C" {` (its string is blanked: `extern     {`)
    statement_start = 0    # index after the last `;`, `{` or `}` at file scope
    i = 0
    n = len(s)
    while i < n:
        c = s[i]
        if c == "{":
            if re.search(r"\bextern\s*$", s[statement_start:i]):
                extern_c_depths.append(depth)
            else:
                depth += 1
            statement_start = i + 1
            i += 1
            continue
        if c == "}":
            if extern_c_depths and extern_c_depths[-1] == depth:
                extern_c_depths.pop()
            else:
                depth -= 1
            statement_start = i + 1
            i += 1
            continue
        if c == ";":
            statement_start = i + 1
            i += 1
            continue
        if depth == 0 and (c.isalpha() or c == "_") and (i == 0 or not (s[i - 1].isalnum() or s[i - 1] == "_")):
            m = IDENT.match(s, i)
            name = m.group(0)
            j = m.end()
            while j < n and s[j] in " \t\r\n":
                j += 1
            if j < n and s[j] == "(" and name not in NOT_FUNCTIONS:
                before = s[statement_start:i]
                close = matching_paren(s, j)
                if close < 0:
                    break
                k = close
                while k < n and s[k] in " \t\r\n":
                    k += 1
                after = s[k] if k < n else ""
                # a type must come before the name (an identifier or `*`), and no `=` (an initializer's call) or `(` (a function pointer)
                head = before.rstrip()
                if head and (head[-1].isalnum() or head[-1] in "_*") and "=" not in before and "(" not in before and after in ("{", ";", ","):
                    found.append((s.count("\n", 0, i) + 1, name, "def" if after == "{" else "decl"))
                i = close
                continue
            i = m.end()
            continue
        i += 1
    return found


def load_moo2_names():
    names = set()
    if not os.path.exists(COUNTERPARTS):
        print(f"warning: {COUNTERPARTS} not found; MoO2 names are not accepted (set SIMTEX_STYLES_DIR)", file=sys.stderr)
        return names
    with open(COUNTERPARTS, encoding="utf-8") as f:
        header = f.readline()
        start = header.index("moo2_name")
        end = header.index("remom_file")
        for line in f:
            cell = line[start:end].strip()
            if cell and cell != "-":
                names.add(cell)
    return names


def judge(name, moo2_names):
    """(verdict, why): verdict is 'ok', 'allowed' or 'bad'."""
    if name in EXTERNAL or name.startswith(EXTERNAL_PREFIX):
        return "allowed", "extern"
    if EMPTY_FUNCTION.match(name):
        return "allowed", "empty"
    if STATUS_SUFFIX.search(name) or STATUS_PREFIX.match(name):
        return "bad", "marker"
    if name.startswith("_"):
        return ("allowed", "moo2") if name in moo2_names else ("bad", "leading_")
    if name.endswith("_") and not name.endswith("__"):
        if name in moo2_names:
            return "allowed", "moo2"
        verdict, why = judge(name[:-1], moo2_names)
        return ("allowed", "variant") if verdict == "ok" else (verdict, why)
    pieces = name.split("_")
    if any(p == "" for p in pieces):
        return ("allowed", "moo2") if name in moo2_names else ("bad", "empty_")
    if all(p[0].isupper() or p[0].isdigit() for p in pieces):
        return "ok", ""
    return ("allowed", "moo2") if name in moo2_names else ("bad", "case")


def source_files(paths):
    for p in paths:
        full = os.path.join(REPO, p)
        if os.path.isfile(full):
            yield p.replace("\\", "/")
            continue
        for root, dirs, files in os.walk(full):
            dirs[:] = sorted(d for d in dirs if d not in ("tests", "third_party", "external", "vendor"))
            for fn in sorted(files):
                if fn.endswith((".c", ".h")):
                    yield os.path.relpath(os.path.join(root, fn), REPO).replace("\\", "/")


def main(argv=None):
    ap = argparse.ArgumentParser(description="Check function names against Proper_Snake_Case (AGENTS.md).")
    ap.add_argument("paths", nargs="*", default=list(DEFAULT_DIRS), help="files or directories, relative to the repo root")
    ap.add_argument("--list-allowed", action="store_true", help="also list names accepted by an exception")
    args = ap.parse_args(argv)

    moo2_names = load_moo2_names()
    bad = []
    allowed = []
    seen = 0
    for rel in source_files(args.paths):
        with open(os.path.join(REPO, rel), "rb") as f:
            text = f.read().decode("latin-1")
        for line, name, kind in functions_in(text):
            seen += 1
            verdict, why = judge(name, moo2_names)
            if verdict == "bad":
                bad.append((rel, line, name, why))
            elif verdict == "allowed":
                allowed.append((rel, line, name, why))

    for rel, line, name, why in bad:
        print("%s:%d  %s  %s" % (rel, line, name, why))
    if args.list_allowed:
        for rel, line, name, why in allowed:
            print("%s:%d  %s  allowed (%s)" % (rel, line, name, why))
    names_bad = len({b[2] for b in bad})
    print("check_function_names: %d function definitions / declarations, %d break the rule (%d distinct names), %d allowed by an exception"
          % (seen, len(bad), names_bad, len(allowed)), file=sys.stderr)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
