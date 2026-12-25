---
applyTo: "**"
---

Ignore the Register annotations. (e.g., `_DI_`, `_SI_`, `_CX_`, etc.) They are just for reference when disassembling in IDA Pro 5.5.

# Project general coding standards

## Editing Original Game Code — 100% fidelity to the disassembly is the target (hard rule)
- **The target is 100% fidelity to the disassembly.** The asm is ground truth. "Original code" means the reconstruction that is *faithful to the asm*.
- **NEVER delete code that is faithful to the asm** (anything with an asm counterpart) — not a line, a declaration, a comment, commented-out scratch, or whitespace. There is no "it's dead / unused / stale / scratch / cleaner" excuse. If faithful code must change, **comment out the original and add the replacement below it**, and mark changes `/* CLAUDE */`.
- **`REBUG` marks a reconstruction error that was fixed** — the counterpart of `OGBUG`. When ReMoM's reconstruction differed from the asm and is corrected to match it, the replacement line reads `/* CLAUDE */  /* REBUG */  /* asm: <the instructions it now matches> */`, with the commented-out original directly above showing what it was. Removing code the reconstruction added that the asm does not have is also a `REBUG` (`/* CLAUDE */  /* REBUG */  /* asm: <what the asm does instead> */` beside the commented-out lines). Asserts are ReMoM's own checks, not a reconstruction of the asm, so they are never a `REBUG`: keep them. Plain `/* CLAUDE */` (no `REBUG`) is for every other change: adding `/* HACK */` stand-ins, non-asm glue, names and style. Do not use `DNE` for any of this: `DNE` is a DEDU note about the original (see the Glossary), not a removal tag. `OGBUG` = the original game is wrong (kept); `REBUG` = our reconstruction was wrong (fixed).
- **Where the markers go** (so clang-format leaves them alone, and they sit at the start of a line where the eye finds them):
  - a changed **block** gets marker lines around it — `/* BEGIN:   REBUG */` / `/* BEGIN:   CLAUDE */` above, `/* END:     CLAUDE */` / `/* END:     REBUG */` below — and the code between is formatted normally;
  - a changed **single line** gets a leading marker with one space: `/* CLAUDE */ /* REBUG */ x = 2;  /* asm: ... */`, `/* HACK */ x = 2;`;
  - do **not** prefix every line of a block with `/* CLAUDE */` (`/* CLAUDE */      x = ...;`): clang-format re-indents and mangles it. One space between markers is fine; the two-space gaps in the examples above are not required.
- **VERIFY against the asm before classifying anything as phantom.** Faithful-but-ugly code and `; `-style asm-derived comments are NOT phantom — preserve them. When you cannot verify no-asm-counterpart, do NOT delete — ask.
- **Questions and working notes are not faithful code.** `¿ ... ?`, `TODO`, `DEDU`, `IDK`, `IDGI` and the like are the reconstruction's own notes, not part of what the asm says. Once one is settled, its answer replaces it: a better name, a short statement of the fact, a `REBUG` fix or an `OGBUG` note. The question itself is removed, and git keeps it. Do not keep an answered question beside its answer. See `doc/@Devel/Standard-Cleanup.md`, step 8.
- **Deleting and style-matching are two COMPLETELY DIFFERENT concerns.** Style conformance (renaming a reconstructed local to `lower_snake_case`, whitespace/formatting) removes nothing — allowed. Deleting faithful code is forbidden.
- **Reference comments are not kept in the code.** They were the reconstruction's working notes and are kept elsewhere: drake178's names and notes (his original IDBs), MoO2 names, modules and debug-symbol declarations, MoO2 asm/C/data copies, and 1oom names and code copies (Piethawn's function mesh in STU-Extras maps the names across the games). Do not add them back. What stays: an `OGBUG` comment that states a bug drake178 found (in our words, without his name), our own notes that reason about MoO2 or 1oom, and the attribution of code borrowed from 1oom (`BEGIN: 1oom` / `END: 1oom`, its source paths).
- **Function ids** head each reconstructed function: `// WZD o087p01` — `WZD` (WIZARDS.EXE) or `MGC` (MAGIC.EXE), `s` (segment) or `o` (overlay) and its number, `p` and the procedure's 1-based place in that segment in 1.31; the segment is zero-padded to 3 digits (the largest is ovr164), the procedure to 2 (only the C runtime and the AIL sound driver segments go past 99, and ReMoM has no ids in them). In a list of ids that don't head their functions, the id is followed by the function's name: `// WZD s022p05  Set_Random_Seed()`.
- **Strings are `char` arrays, never literals at the call site.** Every string the original uses is a `char` array, one per address, declared under its address (`// WZD dseg:82D6`, `// MGC dseg:3050`), and the code passes the array: `char str_wb__ovr050[] = "wb";` ... `STU_GRAF_Open_User(file_name, str_wb__ovr050)`. The same text at two addresses is two arrays, since the asm has two copies. The name is `str_` and the text, with each `.` or space written `_` and a leading `.` dropped (`str_MAGIC_SET`, `str_YO_MOMA`, `str_GAM` for `".GAM"`), and `str_empty` for `""`; a second copy of the same text in a module adds `_2` (`str_YO_MOMA_2`). A WIZARDS.EXE array adds its module (`__ovr050`, `__seg038`) only when another WIZARDS.EXE module has the same string, and then each of them adds it (`str_rb__ovr050`, `str_rb__seg038`); a MAGIC.EXE array always adds `__MGC_` and its module (`__MGC_ovr050`). SimTex wrote literals, but Borland C++ 3.1 kept them in writable DGROUP and `-d` gave each module one shared copy, so a function that writes into the string it is given (every LBX loader and `Load_LBX_Into_EMM()` through `Strip_File_Extension()`, the paragraph functions and `Confirmation_Box()` through `Mark_Paragraph()` / `Remove_Paragraph_Marks()`, `Trim()`, and `String_To_Upper()` / `String_To_Lower()`) changed it at every call site. MSVC Release, GCC and Clang put literals in read-only memory, where that write crashes; an array is writable and shared the way the original's literal was. This holds for the whole code base: a literal at a call site in game code is converted (`/* CLAUDE */`). ReMoM's own glue that is not in the asm (log text, checkpoint names, ReMoM-only messages) may stay literal. A table of string pointers that the original has as a table (`credit_strings`, the original's `TBL_Credits_Texts`) stays a table of literals: its shape is the asm's, nothing writes into its strings, and `-d` shares its repeats (every `""` in it is one string) the way the original's are.

### Exception: branches `remom-mods` and `remom-warlord` only
- **Scope:** this exception applies only when the checked-out branch is `remom-mods` or `remom-warlord` (check with `git branch --show-current`). On every other branch, `main` included, the hard rule above applies with no exception. The exception lives in `main`'s copy of this file only so that both branches see it; it does not apply on `main`. Merging this text into another branch does not carry the exception with it: when `remom-mods` becomes `main`, the rule for `main` is rewritten on purpose, not inherited. The plan is in `doc/@AI_Plans/PRD-Bug-Triage-For-Mods.md`.
- **The reference is the frozen base branch.** That branch is the faithful 1.31 reconstruction running on modern systems. Until it exists, the reference is `main` at the commit where the branch left it. On these branches the game code may be restructured into a mod host, as long as the behaviour can still be checked against that reference.
- **What may change:**
  - Game code may be split at a rule or decision so that a mod supplies it, through a hook, a Lua rule, a data table, or a named C fix a mod switches on.
  - The 1.31 behaviour of everything moved this way is supplied by the v1.31 mod. The engine does not keep a second copy of it behind an `#if` or a runtime switch.
  - Code moved out of a function does not have to stay behind commented out. The frozen base branch holds the original.
- **What does not change:**
  - **The v1.31 mod must reproduce the reference.** The checks are the DeMoM goldens from the frozen base branch and OG-MoM's results in DOSBox with the same seed. Where the original reads memory ReMoM can't reproduce (`ub` rows in the bug ledger), DOSBox's values are recorded and injected. A restructuring isn't done until those checks pass with the v1.31 mod loaded.
  - **Notes go with the code they describe.** Moved code keeps its `OGBUG`, `REBUG`, `; ` asm and drake178 comments word for word. It also keeps its 1.31 id comment (`// WZD o143p01`), so it can be found on the base branch.
  - **Original-game bugs are never fixed in the engine.** A fix changes behaviour only when a mod asks for it: a bug-fix mod, a patch mod, or another mod.
  - **Reconstruction errors are still fixed against the asm (`REBUG`)**, and the fix goes to `main` first, before the freeze, so the base branch gets it too.
  - **Markers:**
    - every change is marked `/* CLAUDE */`, as above;
    - a call into the mod layer from game code is also marked `/* MOD */`, so every hook point can be found with `grep`.
  - **Code that isn't being made moddable stays under the hard rule above.** That covers the platform layer, the MoX engine code, and any function a change doesn't need to touch.

## Style Guide
- Use Allman style braces
- An `if`, `else if` or `else` whose body is one statement may go on one line when the whole line, indent included, is 150 characters or less (half the screen in a 50:50 VS Code split): `if(x > 4) { x = 4; }`, `if((a == 0) || (b == 0)) { return 1; }`, `else { y = 2; }`. Longer ones stay a braced block, and a condition too long for one line keeps the vertical layout. clang-format keeps one-liners but never creates them; `python3 tools/collapse_single_statement_ifs.py FILE` (or `--check`) does, when one is wanted.
- No register annotations (`// _SI_`, `// _DI_`) on reconstructed locals.
- A `struct` / `union` / `enum` body's declarator goes on the closing-brace line: `} GTL_hdr;`, `} s_THING;`, never on the line below. `.clang-format` enforces it (clang-format 20 joins the name onto the brace line).
- Wrap block comments at 180 characters
- Use "square", not "tile"

## Naming Conventions
- Use lower_snake_case for variable names  (e.g., )
- Use Proper_Snake_Case for function names  (e.g., Simulate_World_Map_Generation)
- Use UPPER_SNAKE_CASE for manifest constants and macro names
- Name shared modules by what they do, not by which target first uses them. A file/symbol prefix that names one consumer (e.g., `DeMoM_*` on code that is also linked into ReMoM) reads as a layering violation and misleads readers. Reserve target-specific naming for code that genuinely cannot be linked into another target (e.g., main entry points, target-specific glue).

## Filenames
- One period per filename, reserved for the extension. Use underscores to separate stem components — `demom_seed12345_stderr.log`, not `demom.seed12345.stderr.log` or `demom_seed12345.stderr.log`. Multiple dots confuse tools (shell glob behaviour, IDE syntax detection, archive extractors) and obscure which suffix is actually the extension.
- Use real, recognized extensions (`.log`, `.txt`, `.csv`, `.json`). Do not use words like `raw`, `trace`, `out`, or `dump` as extensions — they aren't recognized by editors/tools and trigger "unknown file type" handling. If you need to distinguish kinds of output, encode that in the stem (`*_stderr.log`, `*_rng.log`), not the extension.

## Presenting answers in chat (all agents)
- **Every reference to a file, function, line, or symbol is a clickable markdown link.** `[Combat.c:15086](MoM/src/Combat.c#L15086)` — never a bare `Combat.c:15086`, never a backticked path, never a plain path. Ranges are `#L15086-L15090`; folders are `[MoM/src/](MoM/src/)`. Paths are workspace-relative from the repo root. (Docs under `doc/@CodeReview/` sit one level down and use `../../MoM/src/...`.)
- **No exceptions, and brevity is never one.** "Just give me a short list", a one-line status answer, a findings table, a correction, a summary — all get links. A line number that cannot be clicked is worth *less* than none, because it still has to be hunted for by hand.
- **Check before sending.** Scan the outgoing message for `Filename.ext:NNNN` or bare paths and convert every one.
- **Commands are Bash, prose is not a command.** See *Shell and scripting* below — when a command belongs in the answer, give the command, not a description of it.

## Shell and scripting (all agents)
- **Commands given to the user are Bash (Git Bash on Windows).** Use `/c/STU/devel/ReMoM/...` paths, real Unix tools, and `./ReMoM.exe`. Never hand over `C:\...` paths, PowerShell/cmd forms, or a prose description where a command belongs. This holds regardless of what an agent harness reports as the "primary" shell.
- **All scripting defaults to Python, invoked as `python3`.** Not bare `python`, not `py`, not a sed/awk one-liner, not PowerShell.
- **If `python3` cannot be found, STOP** — halt and ask. Do not fall back to `python`, `py`, or a shell equivalent. On this project's Windows boxes `python` is Python **2.7** while `python3` is **3.x**, so a silent fallback runs the wrong interpreter and produces confidently wrong results (a Python 2 run of a Python 3 script reports zero matches rather than failing, which reads as a data problem and wastes the time it takes to chase one). The Python 2 tell in output: `print("a:", x)` renders as `('a:', x)` — if you see that, fix the interpreter, don't rewrite the script.

## Error Handling
- Always log errors with contextual information

## Verification — prefer deterministic tools over guessing
- When a question can be answered deterministically by running a tool, run the tool. Do not read source and claim "this should work" without verification.
- Compiler/linker is the authority for: will it compile, will it link, are types right, are includes correct. Build the affected target with the project's CMake preset (`cmake --build --preset MSVC-debug`) — never use ad-hoc build directories or bare `cmake -S . -B build`.
- `git log --diff-filter=A --format='%h %ai %an %s' -- <path>` and `git blame -L start,end <path>` are the authority for who introduced a piece of code and when. Do not assume.
- Word-boundary `grep` over the appropriate file types is near-canonical for C symbol cross-references. IDE "Find All References" without a clean compile_commands.json is also just text search — be honest about the limitation.
- Static analysis: MSVC compiler warnings are first-class — treat them like errors.
- Existing valgrind suppressions live in `valgrind-suppressions-all.supp`.
- The action loop is: change → run the smallest validating tool → read the output → fix and repeat → only then summarize. If a build wasn't run, say so explicitly ("unverified — please build to confirm") rather than implying validation that didn't happen.

## Pre-push gate (optional but recommended)
A repo-tracked `pre-push` Git hook lives at `tools/git-hooks/pre-push`. It mirrors the VS Code `check: safe-to-push` task: builds Debug, builds Release (catches unguarded `dbg_prn` / `trc_prn` and other Debug-only-symbol leakage), then runs the test suite. Short-circuits on first failure.

The hook only runs when at least one ref being pushed targets `refs/heads/main`. Pushes to feature branches skip the gate so iterative work doesn't pay the full build+test cost. Run the VS Code `check: safe-to-push` task manually on a feature branch when you want to verify locally before opening a merge.

One-time setup per clone:
```
git config core.hooksPath tools/git-hooks
```

Bypass for emergencies (only meaningful on a main-bound push, since other pushes already skip the gate):
```
git push --no-verify
```

The same gate is also wired up as the VS Code task `check: safe-to-push` (`Tasks: Run Task...`) for on-demand IDE-side runs. See `doc/@AI_Plans/PRD-Git-Hook-Pre-Push-Release-Check.md` and `doc/@AI_Plans/PRD-VSCode-Task-Safe-To-Push.md`.

## PRDs and Plans
- Product requirements documents (`PRD-*.md`) and implementation plans live in `doc/@AI_Plans/`.

## Glossary of Terms
- Dasm stands for Disassembly  (the disassembley of the Borland C++ 3.1 code from IDA Pro 5.5)
- DBG stands for Debug
- DEDU stands for Deduce  (like a to-do list item where some code or logic needs figured out or validated and then documented)
- DNE stands for Does Not Exist  (usually mean it seems like it should based on some similar code elsewhere or a bug or SimTex's coding style)
- IDK stands for I don't know
- IDGI stands for I don't get it
- NIU stands for Not In Use
- PFL stands for Platform
- OGBUG stands for Original Game Bug  (do not try to fix these in the base-line ReMoM code-base)
- src stands for Source
- dst stands for Destination
- sgmt stands for Segment
- ofst stands for Offset
- OG-MoM stand for Original Master of Magic (1994)
- DeMoM — Driven Master of Magic: the windowless game (`src/DeMoM.c`), driven by an Automation Driver scenario, an `.RMR` replay, or (planned) an RL agent; used for tests, CI and replay. Formerly HeMoM
- Automation Driver — scripted user input: reads a `.hms` scenario and injects clicks, typing and keys through the real input path (`src/Automation_Driver.c`; `--scenario FILE.hms`; doc `doc/@Devel/HMS-Scripting.md`). Works in DeMoM and ReMoM. Formerly "Artificial Human Player" (AHP) and, before that, `HeMoM_Player`; renamed in the code too (2026-11-17) — its scenario save names are `AD-YYYYMMDDHHMM`
- windowless — runs with no window and no audio (DeMoM, the `platform/windowless/` backend, `Platform_Windowless`), but still takes input from an Automation Driver scenario or an `.RMR` replay. Avoid the old word "head-less" (written without the hyphen): it reads as "no input at all". Renamed in the code too (2026-11-18); ReMoM's offscreen-SDL flag is `--offscreen`, with the old flag name kept as an alias

## Vetting third-party dependencies (all agents)
Before recommending, installing, or adding ANY external binary, library, package, or tool — including
anything from winget/choco/vcpkg/`FetchContent`, and any DLL committed to the repo — follow
`doc/@Devel/Dependency-Vetting.md`. Run `python3 tools/vet_dependency.py --repo OWNER/NAME
[--upstream OWNER/NAME --author "Exact Name"] [--tier A|B|C]` for the checkable facts.

Two rules that are easy to break:
- **Never produce a trust score** (no 0-100, no letter grade, no low/medium/high). Report verified
  facts, flags, and the questions you could not answer. An unchecked item is a gap, never a pass.
- **Classify blast-radius tier first** (A ships to users / B builds the product / C dev-only scratch).
  Scrutiny must be proportional. Do not write a rigorous analysis of a dev tool while binaries that
  ship to users go unexamined.

Note that these checks would all have passed xz-utils (CVE-2024-3094); only build transparency would
have caught it. Read the policy doc rather than trusting the checklist.
