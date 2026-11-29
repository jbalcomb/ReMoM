# Experiment: put the VGA retrace waits back in Page_Flip and Apply_Palette

Status: **parked.** Not in `main`. GitHub issue #33 is fixed by a narrow stand-in instead (see *What main does instead*).

The code is on the branch `experiment-wait-for-vsync` (worktree `/c/STU/wt-i33-vsync`, from main 18ba7b62).

## What the change is

The original paces drawing with the VGA vertical retrace in three places:

- `Page_Flip` (WZD s28p04): writes the new start address to the CRTC, then `call Wait_For_Vsync_`.
- `Wait_For_Vsync_` (WZD s02p05): `in al, dx / and al, 8 / jnz` on port 3DAh (wait while the retrace is in progress), then `in al, dx / and al, 8 / jz`
  (wait for the next one to start).
- `Apply_Palette` (WZD s21p01): the same two loops inline. `cx` starts at 0, so it waits once before it looks at any color flag, and again after every
  128 changed colors (`dec cx`). Then it clears the 256 change flags (`mov cx, 128 / mov ax, 0 / rep stosw`).

So every `PageFlip_FX` with `pfe_Default` (`Apply_Palette`, then `Toggle_Pages` |-> `Page_Flip`) lasts at least two 70.086 Hz retraces, about 28.5 ms.
That caps the screen at about 35 frames a second.

ReMoM has none of it: `Page_Flip` has `// VGA_WaitSync();` commented out ([Video.c](../../MoX/src/Video.c)), and `Apply_Palette` has no wait and
doesn't clear the flags ([Fonts.c](../../MoX/src/Fonts.c)). The only pacing left is the host's: `SDL_RenderPresent` with vsync on SDL2 and SDL3, and
nothing on Win32 GDI or windowless.

The experiment branch puts all of it back:

| File | Change |
|------|--------|
| `MoX/src/Timer.c`, `Timer.h` | `Wait_For_Vsync()` (WZD s02p05): waits for the next boundary of a 14268 µs (70.086 Hz) clock, from `Platform_Get_Micros`. It sleeps only while a sleep can't overshoot the boundary and spins for the rest. |
| `MoX/src/Video.c` | `Page_Flip` calls `Wait_For_Vsync()` where the asm calls `Wait_For_Vsync_`. |
| `MoX/src/Fonts.c` | `Apply_Palette`: the wait before the first color and after every 128 changed ones, and the flag clear. The old loop is kept, commented out. Marked `REBUG`. |
| `MoX/tests/test_Wait_For_Vsync.cpp` | 3 timing tests: back-to-back waits are one retrace apart; 45 × {`Apply_Palette`; `Page_Flip`} takes 90 retraces; a full 256-color change waits twice and clears the flags. |

## Why it is parked

- **It is far too broad for the bug.** Issue #33 is two animations (the new-spell decode and the page turn) running too fast. This change re-paces every
  screen in the game, on every backend.
- **It was tried before and caused other problems.** That's the user's recollection. No commit records it (a `git log --grep` for vsync, WaitSync and
  retrace finds nothing), so what went wrong is unknown. The first job of the experiment is to find out.
- **What it changes outside #33, measured or expected:**
  - Every `pfe_Default` flip is at least 28.5 ms. On SDL2 the host present (16.7 ms at 60 Hz) comes on top, and since the retrace clock and the
    monitor's refresh aren't in step, a frame will be 2 or 3 retraces. That hasn't been measured.
  - Windowless DeMoM slows down: `DeMoM_AI_Dead_Units_Run` went from 3.1 s to 14.2 s. Every other DeMoM test stayed within about 1 s.
  - Clearing the palette flags changes what `Cycle_Palette` and `Tint_Palette` see after an `Apply_Palette`. That matches the original, but anything in
    ReMoM that relied on the flags staying set would now behave differently.
  - Input: a screen loop that calls `Get_Input` once a frame polls less often. Mouse and keyboard feel could change.

## How to prove it has no other consequences

The game logic doesn't depend on wall-clock time, so these are the effects to rule out or measure, each with the tool that settles it:

1. **Game state is unchanged.** Run all of `ctest --preset MSVC-debug -R "DeMoM_"` on the branch and on main. Every `assert_*.txt` golden must still
   pass. (It did: 41 of 41, with L61 flaky under load on both.) If a golden changes, the change isn't only about timing.
2. **Random numbers are unchanged.** DeMoM with `--seed1 N`: the RNG call log must match main's byte for byte. A difference means a code path now runs
   a different number of times per frame.
3. **Frame times are what the asm implies, and no slower.** `REMOM_INPUT_METRICS=1` gives `dt_ms` percentiles per screen. Record main and the branch on
   the main map, a city screen, combat, the spellbook and the new-spell animation. Expect a p50 of about 28.6 ms (2 retraces) on every `pfe_Default`
   screen. Anything above 43 ms (3 retraces) is the present and the retrace clock fighting, and that needs looking at.
4. **Input isn't lost.** An Automation Driver scenario that clicks and types quickly on a paced screen (main map, city screen) must end in the same
   state on main and on the branch.
5. **The palette flag clear is safe.** Grep every reader of the flags at `current_palette + 768`, and for each one check the asm agrees that it runs
   after an `Apply_Palette` that cleared them.
6. **Against the original.** Time the same sequence (research complete, new spell, page turn) in STU-DOSBox at a fixed cycle count, with the same
   save and seed, and compare it with the branch.

Until items 1 to 4 pass and the problems from the earlier attempt are identified, the change stays off `main`.

## What main does instead

Only the two loops from issue #33 are paced, and the display path is left alone:

- `Mark_Retrace_Time()` / `Release_Retrace_Time(retraces)` in [Timer.c](../../MoX/src/Timer.c). These are `HACK` stand-ins and don't exist in the asm.
  `Release_Retrace_Time(2)` holds until 2 × 14268 µs after the mark. A frame that already took longer isn't held at all, so the host's present is
  absorbed instead of added on top.
- `Learn_Spell_Animation` (WZD o118p06), the 45-stage decode loop, and `BigBook_PageTurn` (WZD o118p11), its 4 stages, call `Mark_Retrace_Time()` at
  the top of each frame and `Release_Retrace_Time(2)` after its `PageFlip_FX()` ([Spellbook.c](../../MoM/src/Spellbook.c)). Both lines are marked
  `/* HACK */`.
- `MoX/tests/test_Release_Retrace_Time.cpp`: an empty frame lasts two retraces, 45 frames take about 1.28 s, and a slow frame isn't held any longer.

If the experiment lands, those four `HACK` lines and the two functions come out, because `PageFlip_FX` paces the loops by itself.
