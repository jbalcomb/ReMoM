# DeMoM OOB Autotiling Harness

*Phase 3 of the Static-Pool-Backed SimTex Space Alloc (see `doc/@AI_Plans/PLAN-Static-Pool-Allocator.md`).*

## What it proves

`Simtex_Autotiling` computes each square's autotile subtype from its eight
neighbours. For the south neighbours it reads `p_world_map[wp][wy + 1][wx]`
guarded only by the always-true `(wy < WORLD_HEIGHT)`
([MAPGEN.c:3986/3998/4011](../MoM/src/MAPGEN.c#L3986)). At the last row
`wy = 39` this reads `p_world_map[wp][40][wx]` — one row **past** the
`[2][40][60]` world-map array (`WORLD_HEIGHT = 40`). For plane 1 (Myrror) that
address is `_world_maps + 4800` — one row past the array: an OG-faithful
out-of-bounds read.

Under the old per-arena `malloc`, that read could fault under ASan or
page-protection. With the static pool it lands in addressable pool memory (the
neighbouring arena / trailing margin; 0 there, as in the OG, or `0xCC` with
`REMOM_POOL_POISON=1`), so it no longer crashes
and is deterministic run-to-run — which is what makes the generated world
reproducible. (Phase 5a retired the earlier `WORLD_OVERFLOW` padding and the
`gd_ci_inject_world_overrun` CI hook; the pool alone backs the read now.)

## What it asserts

`tests/assert_oob_autotiling.txt` pins the 60 plane-1 last-row tiles
(`world_map[1][40*wx + 39]`, `wx = 0..59`) of the seed-pinned generated world to
their known-good values, checked by `check_save_fields` against the
`DeMoM_WorldGen` fixture's `SAVE9.txt`. These are the squares physically
adjacent to — and, during autotiling, computed from — the OOB read location. A
pool regression (a crash, non-deterministic slack, or a changed pool layout)
perturbs the OOB read and therefore these values, failing the test.

Scope note: the wy=40 slack itself is never written to the save, so this harness
proves the read is **crash-free and deterministic end-to-end** (the pool makes
the OOB land on stable pool memory) rather than diffing raw slack
bytes. It does not assert OG-*value* fidelity at the OOB site. Phase 5a dropped
that; since 2026-12-23 `Clear_World_Maps_Overrun()` (ALLOC.c) writes what a
fresh OG process has there (0, except the next block's header) at the start of
every New Game, and `DeMoM_OG_Stage0_Fields` checks the resulting world against
OG-MoM's own save (PLAN-Static-Pool-Allocator.md, Phase 6).

## Running it standalone

```
# Build (Release or Debug), then from the CTest build dir:
ctest -R "DeMoM_(WorldGen_Run|OOB_Autotiling)" -C Release --output-on-failure
```

`DeMoM_OOB_Autotiling` requires the `DeMoM_WorldGen` fixture (it reuses that
run's `SAVE9.txt`), so CTest runs `DeMoM_WorldGen_Run` first automatically.

To regenerate the baseline after an intentional world-gen change: run
`DeMoM_WorldGen_Run`, then extract the `world_map[1][sq]` lines with `sq % 40 == 39`
from `SAVE9.txt` into `tests/assert_oob_autotiling.txt`.
