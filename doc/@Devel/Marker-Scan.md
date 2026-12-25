# Marker Scan

`tools/marker_scan.py` takes stock of the open-work markers in ReMoM's C sources:

- the markers themselves: `TODO`, `DEDU`, `BUG`, `BUGBUG`, `WASBUG`, `WTF`, `WIP` and `STUB`;
- the `__WIP` / `__STUB` name suffixes;
- open entries in [stub_wip_todo.md](../@TODO/stub_wip_todo.md) that no longer match the code.

It measured progress on [PLAN-Marker-Cleanup.md](../@AI_Plans/PLAN-Marker-Cleanup.md), which is complete; run it after a function's [Standard-Cleanup.md](Standard-Cleanup.md) pass to check that no new open marker was left behind.

```bash
cd /c/STU/devel/ReMoM
python3 tools/marker_scan.py              # writes out/marker_scan/*.tsv, prints a summary
python3 tools/marker_scan.py --out DIR    # somewhere else
```

## What it matches

- **Scope:** every tracked `*.c`, `*.h` and `*.cpp`, except `ext/`, `out/`, `IDE/` and `frozen/`.
- **Whole upper-case words only.** The `BUG` in `OGBUG`, `REBUG` and `DEBUG` doesn't count; `; BUG:`, `BUGBUG` and the `__WIP` / `__STUB` suffixes do.
- **Each hit is given the function it sits in.** A function is found when its definition line is followed by a `{` at column 0, and it runs to the next `}` at column 0.
- **A `BUG` note counts as tagged** when an `OGBUG` or `REBUG` is within 3 lines of it.

## Output

| File | Contents |
|---|---|
| `marker_hits.tsv` | every hit: category, file, line, marker, kind (comment / code / ident), function, text |
| `marker_functions.tsv` | marker counts per function, busiest first |
| `suffix_defined.tsv` | functions still defined with `__WIP` / `__STUB` |
| `suffix_stale.tsv` | `__WIP` / `__STUB` names still referenced (comments, `XREF`s, asm quotes) but no longer defined, with the base name's definition when it exists |
| `todo_status.tsv` | each open `stub_wip_todo.md` entry, marked `open`, `renamed-unticked` or `not-found` |

The categories are heuristics: they sort the work, they don't do it. "Untagged BUG" means nobody has checked that note against the asm yet. It does not mean the original game has a bug there.

A marker counts as dealt with in these cases:
- a BUG / BUGBUG note with `OGBUG` or `REBUG` within three lines is "tagged";
- a BUG / DEDU / WTF note with a `/* CLAUDE */` note within three lines is "answered by CLAUDE note" (Standard-Cleanup.md step 8); for a TODO the CLAUDE note must be on the same or the next line;
- a commented-out `// TODO` original is "ported (REBUG below)" when a REBUG within 60 lines below it names an identifier from the TODO line;
- a run of commented-out `// ... TODO` lines headed by a `/* CLAUDE */` line is "commented-out scratch, answered by CLAUDE note above".
