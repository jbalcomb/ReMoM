MAPGEN-Generate_River.md

C:\STU\devel\STU-Extras\Piethawn\Piethawn\out\MAGIC\ovr051\Generate_River.asm
C:\STU\devel\STU-Extras\Piethawn\Piethawn\out\MAGIC\ovr051\Generate_River.c

Init_New_Game()
    |-> for(tries<2000 && Generate_River(ARCANUS) == ST_FALSE) { }   [MAPGEN.c:382]
    |-> for(tries<2000 && Generate_River(MYRROR)  == ST_FALSE) { }   [MAPGEN.c:383]

---

# `Generate_River` — Walkthrough

| Function | Location | Role |
|---|---|---|
| `Generate_River` | [MAPGEN.c:4152-4279](../../MoM/src/MAPGEN.c#L4152-L4279) | Tries to grow one river: pick a valid inland start, random-walk "downstream" toward an outflow (ocean or an existing river), and on success stamp the tiles as river. Returns `ST_TRUE` if it placed one (caller retries), `ST_FALSE` if this attempt failed. |
| `Generate_River__GEMINI` | [MAPGEN.c:4282-4426](../../MoM/src/MAPGEN.c#L4282-L4426) (inside `#if 0`) | Reference IDA→C translation (= Piethawn `*.c`). Matches the asm; kept for cross-reference. |

Verified faithful to the disassembly `Generate_River.asm` (structure and `Random()` sequence 1:1), carrying preserved OG dead code (the `niu_*` arrays/vars) — see below.

## Purpose

Called in a retry loop by `Init_New_Game` — `for(tries=0; tries < 2000 && Generate_River(plane) != 0; tries++)` per plane. Each call is one placement attempt:

1. Roll an inland start point; reject if it has a terrain special, touches Ocean (3×3), or is Mountain/Hills/Node/River.
2. Random-walk: each step usually continues `downstream` (50%) or, after the first step, picks a non-reverse direction; reject-and-retry steps onto special/Mountain/Hills/Node/Desert tiles; stop (`Have_Outflow`) on reaching an existing river or Ocean.
3. Bail if the walk takes >30 attempts or exceeds 28 tiles, or the finished path is <4 tiles, or the outflow tile is invalid; otherwise stamp every path tile as river (value `1000`).

## How it's reached

| Caller | Site | Notes |
|---|---|---|
| `Init_New_Game` / MAPGEN | [MAPGEN.c:382-383](../../MoM/src/MAPGEN.c#L382-L383) | Up to 2000 attempts per plane; loop stops when `Generate_River` returns `ST_FALSE`. |

## Code walk

Line refs are production [MAPGEN.c](../../MoM/src/MAPGEN.c); cross-checked against `Generate_River.asm` (the authority). `Random(n)` returns `1..n` ([random.c:262](../../MoX/src/random.c#L262)).

### Start selection ([4174-4199](../../MoM/src/MAPGEN.c#L4174-L4199))

`base_wx = 4 + Random(WORLD_WIDTH-8)` (= `4 + Random(52)`), `base_wy = 4 + Random(WORLD_HEIGHT-8)` (= `4 + Random(32)`) — matches the asm's `Random(52)/Random(32)`. Reject if the start has a terrain special, if any of the 3×3 neighbors is Ocean, or if it's Mountain/Hills/Node/River. Seed `wx_array[0]/wy_array[0]`, `length=1`, `Have_Outflow=FALSE`, `downstream = Random(4)-1`, `same_dir = ST_UNDEFINED`. **Faithful.**

### Walk loop ([4201-4258](../../MoM/src/MAPGEN.c#L4201-L4258))

`while(Have_Outflow == ST_FALSE)`:
- **Direction** ([4204-4218](../../MoM/src/MAPGEN.c#L4204-L4218)): if `Random(2) > 1` (50%) **or** `same_dir == ST_UNDEFINED` (first step) → `direction = downstream`; else `do { direction = Random(4)-1; } while(upstream[downstream] == direction)` (any direction except the reverse of downstream). Matches the asm gate exactly (`cmp ax,1; jg`, then the `same_dir==UNDEFINED` test, then the `upstream[]` do-while).
- Step to `next = curr + dir_chg_tbl_wx/wy[direction]` ([4223-4224](../../MoM/src/MAPGEN.c#L4223-L4224)); `attemps++`, bail if `> 30` ([4228-4233](../../MoM/src/MAPGEN.c#L4228-L4233)).
- Reject-and-`continue` (re-roll, no append) on special/Mountain/Hills/Node/Desert ([4235-4239](../../MoM/src/MAPGEN.c#L4235-L4239)); set `Have_Outflow` on hitting a river ([4241](../../MoM/src/MAPGEN.c#L4241)); append the tile; set `Have_Outflow` if any of the 5 N/W/C/E/S neighbors is Ocean ([4248-4252](../../MoM/src/MAPGEN.c#L4248-L4252)); bail if `length > 28` ([4254](../../MoM/src/MAPGEN.c#L4254)). **Faithful.**

### Finish ([4260-4278](../../MoM/src/MAPGEN.c#L4260-L4278))

`if(length < 4) return ST_FALSE`; reject if any of the 5 outflow-tile neighbors is an invalid outflow (`Square_Is_Bad_River_Mouth`; drake178's "some shore types are wrongly excluded" query is OG behavior, preserved); else stamp `p_world_map[wp][wy][wx] = 1000` for every path tile and `return ST_TRUE`. **Faithful.**

## OG quirks preserved

- **`niu_directions_array[30]`** ([4154](../../MoM/src/MAPGEN.c#L4154)) — written at `[0]` and each `[length]` but **never read**. Dead, but the asm writes it too (`loc_48E66`), so the writes are faithful. (`BUGBUG  as coded, completely useless`.)
- **`niu_prev_dir`** ([4159](../../MoM/src/MAPGEN.c#L4159)) — assigned `direction` each step, never read. Faithful dead write.
- **`same_dir`** ([4166](../../MoM/src/MAPGEN.c#L4166)) — only its `== ST_UNDEFINED` state matters (it's effectively a "first step" flag); it's assigned `direction` **twice** per iteration ([4221](../../MoM/src/MAPGEN.c#L4221) and [4256](../../MoM/src/MAPGEN.c#L4256)), a copy-paste artifact from `Generate_Landmasses`'s `new_direction`. The asm has both assignments (`loc_48E66`, `loc_49007`) — faithful.

These are RNG-neutral (plain memory writes); preserve them.

## Notes vs `__GEMINI`

GEMINI matches the asm and production behaviorally; the only difference is cosmetic — GEMINI names the step table `dir_chg_tbl_wx__1` where production uses the merged `dir_chg_tbl_wx` (identical values). GEMINI's header comment `WORLD_WIDTH 80 / WORLD_SIZE 4800` is wrong (it's 60/2400); production uses the correct constants, and the `Random(52)/Random(32)` args match the asm regardless.

## Sub-functions / external calls

- **`Random`** ([random.c:262](../../MoX/src/random.c#L262)) — returns `1..n`.
- **`Square_Is_Ocean_NewGame` / `_Mountain_` / `_Hills_` / `_Node_` / `_River_` / `_Desert_NewGame`** — start/step tile-type tests.
- **`Square_Is_Bad_River_Mouth(wx, wy, wp)`** — rejects unsuitable outflow shore tiles.
- **`dir_chg_tbl_wx/wy`** (`{0,-1,0,1,0}`/`{1,0,-1,0,0}`), **`upstream[4] = {2,3,0,1}`** ([MAPGEN.c:109](../../MoM/src/MAPGEN.c#L109)) — direction step + reverse-direction tables.
- **`_map_square_terrain_specials`**, **`p_world_map`** — globals read/written.

## Related references

- `C:\STU\devel\STU-Extras\Piethawn\Piethawn\out\MAGIC\ovr051\Generate_River.asm` — IDA Pro 5.5 disassembly (the authority; `loc_4900D` = loop cond, `loc_49016` = the `length<4` check).
- [MAPGEN.c:4282-4426](../../MoM/src/MAPGEN.c#L4282-L4426) — `__GEMINI` reference translation (`#if 0`).
- [MAPGEN.c:382-383](../../MoM/src/MAPGEN.c#L382-L383) — the retry-loop call sites.
- `MOM_DEF.h` — `WORLD_WIDTH`/`WORLD_HEIGHT` (60/40), `WORLD_SIZE` (2400).
