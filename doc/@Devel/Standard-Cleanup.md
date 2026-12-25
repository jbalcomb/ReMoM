# Standard Cleanup

"Do our standard cleanup on `<function>`" means every step below, for each function named. The asm is ground truth
throughout; the rules in [AGENTS.md](../../AGENTS.md) (never delete faithful code, `CLAUDE` / `REBUG` / `OGBUG` markers)
apply to every step.

1. **Check the function against the asm.** Read its disassembly (STU-Extras `Piethawn/out/WIZARDS/...` or `.../MAGIC/...`)
   statement by statement. Fix reconstruction errors as `REBUG` (commented-out original above the fix).
2. **Fix the names of functions and variables.**
   - Rename variables whose names don't follow the coding conventions or are generic or meaningless (`var_E`,
     `_variable`, `si`, `IDK`, `itr` for something that is not a loop counter): check what each one holds, then name it
     for that. Locals are `lower_snake_case`; functions are `Proper_Snake_Case`.
   - **Drop the `__WIP` / `__STUB` suffix** once the function matches the asm. Rename it everywhere it is
     referenced: definition, header, callers, `XREF` comments and docs. Generated files (e.g. the
     SimTex tables in `STU-Extras/SimTex_Styles/doc/`) are left to their tool.
   - **Drop the `UU_` / `NIU_` prefix from a function, and `niu_` from a variable**, the same way. The "unused" fact
     goes in an `OGBUG` comment instead (step 9): `OGBUG: dead code -- no caller` for a function, `OGBUG: dead store --`
     or `OGBUG: unused --` for a variable.
   - **Rename drake178's `RP_` ("repurposed") and `CRP_` ("can repurpose") names by purpose**, dropping the prefix;
     when the OG doesn't really use the thing, say so in an `OGBUG` comment as above.
   - **Delete the `// drake178: ...` alias line**, and add no MoO2 name line or debug-symbol dump. His names are in the map build from his IDA IDBs.
   - Tick its box in [doc/@TODO/stub_wip_todo.md](../@TODO/stub_wip_todo.md):
     `- [x] New_Name — was Old_Name__WIP; done-done YYYY-MM-DD (what was fixed)`.
3. **Replace magic numbers with their constants.** Use a constant for a literal only when one exists for that same
   quantity. An OG literal replaced by the ReMoM constant for the same quantity is naming, so it gets no `CLAUDE` tag.
4. **Initialise every local to zero in its declaration.** Write arrays out one `0` per element (`{ 0, 0, 0, 0 }`), never `{ 0 }`.
5. **Write "square", not "tile".**
6. **Check each cast**: keep it only if it is required.
7. **Check commented-out call sites, `TODO`s and `HACK`s.** Keep asserts: they are ReMoM's own checks, not a reconstruction of
   the asm, so they are never a `REBUG`.
8. **Settle every question / note marker, then let the answer replace it.** That covers `¿ ... ?`, `TODO`, `DEDU`, `IDK`,
   `IDGI`, `WTF`, `NOTE`, `BUG` / `BUGBUG`, `DNE` and `HERE`. These are working notes, not part of the reconstruction: once
   one is settled, the question is removed (git keeps it), never kept beside its answer. For each one:
   - if a better name or clearer code makes the answer obvious, make that change and remove the note;
   - if the answer is a fact a reader could not see from the code, replace the note with a short statement of it, in plain words;
   - if it points at a real error, fix it as a `REBUG` or tag it as an `OGBUG`, and remove the question;
   - if it no longer applies (the code it asked about has since changed), remove it;
   - if it cannot be settled, rewrite it as one precise `DEDU`: what is known, what is not, and what would settle it.
   An answer states what the code or the game does, in plain words. Never cite a few asm instructions as the answer or as proof of it.
9. **Tag useless code in the OG as `OGBUG`, and name its kind**, even when the output is still correct:
   - `OGBUG: dead store --` for a value that is written and never read;
   - `OGBUG: dead code --` for code that can never execute;
   - `OGBUG: unused --` for a variable that is declared and never written or read (the asm frame keeps its slot);
   - `OGBUG: redundant --` for work already done whose result is still valid (e.g. reloading what is already loaded).
10. **Point out any oddities or inaccuracies** in the reply.
11. **Build** (`cmake --build --preset MSVC-debug`, in your own worktree) and report the result.
