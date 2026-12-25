# Static Pool — Test Catalog

Tests covering the static-pool-backed SimTex Space Alloc
(`doc/@AI_Plans/PLAN-Static-Pool-Allocator.md`). All are CTest-discovered and
run under a plain `ctest`.

| Target / test | Layer | What it covers |
|---|---|---|
| `test_Allocate_Pool` (`AllocatePoolTest.*`, `AllocatePoolZeroFillTest.*`, `AllocatePoolGuardTest.*`) | Pool module, isolated | `Pool_Init` fill: 0 by default (`Init_Fills_Entire_Pool_With_Zero`), `POOL_SENTINEL_BYTE` in poison mode (the other tests set it with `Pool_Init_Modes(0, 1)`); `Pool_Carve` adjacency, exact advance, determinism (`Reinit_Produces_Identical_Carve_Sequence`); leading-guard offset; fatal-on-exhaustion; trailing margin never handed out. Compiles `Allocate_Pool.c` standalone with a stubbed `Allocation_Error` — no MOX/MoM dependency. |
| `MOX_tests` → `AllocateTest.*` (26 tests) | `Allocate.c` over the pool | Pool-backed `Allocate_Space` writes a valid SAMB header (`MEMSIG1/2`, `SIZE`, `USED`; the `_AAAA` / `_BBBB` / `_CCCC` fills in poison mode only, which `AllocateTest` turns on and `AllocateZeroFillTest` leaves off); `Allocate_First_Block` / `Allocate_Next_Block` carve correctly inside a pool arena; `Mark`/`Release`/`Reset`/`Get_Free_Blocks`; **`Allocate_Space_Is_Pool_Backed`** (cursor advances by `(size+1)*16`); **`Sentinel_Slack_In_Sub_Block_Data_Stays_0xCC`** (unwritten sub-block data keeps the sentinel). Near-buffer allocator too. |
| `DeMoM_OOB_Autotiling` | End-to-end (DeMoM) | The OG-faithful OOB read at `p_world_map[1][40][x]` is crash-free and deterministic. Pins the plane-1 last-row tiles. See `doc/DeMoM-OOB-Autotiling-Harness.md`. |
| `DeMoM_Pool_Poison_NewGame_*`, `DeMoM_OG_Continue_*`, `DeMoM_Pool_Poison_Continue_*` | End-to-end (DeMoM) | Poison mode (`REMOM_POOL_POISON=1`). Each pair runs a scenario with poison mode off and on; `check_dump_differences` fails unless the fields that differ are exactly the listed ones (`tests/poison_diffs_*.txt`), so a new read of never-written memory shows up. New Game (Stage 0) and WIZARDS only (Continue from OG's Stage 0 save, one Next Turn). PLAN-Static-Pool-Allocator.md, Phase 7. |
| `DeMoM_WorldGen_Run` / `_Validate` / `_Fields` | End-to-end (DeMoM) | Pre-existing world-gen regression gate (byte-parity of curated save fields) — exercises the pool-backed allocator through full world generation. |

## Running

```
# Everything pool-related, from the CTest build dir:
ctest -R "AllocatePool|AllocateTest|AllocateZeroFillTest|DeMoM_(WorldGen|OOB|OG_|Pool_Poison)" -C <Debug|Release> --output-on-failure

# Or the module + integration units on their own binaries:
./bin/<cfg>/test_Allocate_Pool
./bin/<cfg>/MOX_tests --gtest_filter="AllocateTest.*:AllocatePoolTest.*"
```

## Notes on what these do and don't prove

- **Determinism** is covered at two layers: `Reinit_Produces_Identical_Carve_Sequence`
  (pool cursor) and the verified byte-identical `DeMoM_WorldGen`/`OOB` output
  (full `Allocate_Data_Space` call order).
- **Sizing** — `POOL_ARENA_CAPACITY` is a measured value (~4.58 MiB peak → 16 MiB);
  a C90 negative-array assert enforces the floor at compile time. `Pool_Bytes_Peak()`
  is logged at DeMoM shutdown for re-measurement.
- **Deferred** (tracked in the plan, not yet built): running the suite under an
  ASan build; a DeMoM ↔ ReMoM pool-layout parity test (needs a ReMoM
  harness); a compile-failure test that the capacity assert fires when
  deliberately undersized.
