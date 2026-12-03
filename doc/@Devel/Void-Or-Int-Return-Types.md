# Void or int? Return types the asm cannot show

Several reconstructed functions were given an `int16_t` return type because their asm has an early exit of `xor ax, ax` / `jmp @@Done` and a normal path that falls into `@@Done` without
setting AX. The reasoning was "`xor ax, ax` is `return 0;`, so the function returns a value". The first half holds. The second half does not: Borland C++ 3.1 compiles `return 0;` in a
**`void`** function to the same bytes. It only warns.

This page has the compiler tests that show it, the rules that follow, and every function in ReMoM where the question comes up, with its counterparts in the
[mom131-source-map](../../../mom131-source-map/) rebuild, the MoO1 v1.3 rebuild and 1oom. The general compiler-test procedure is in [Devel-Borland-Codegen-Test.md](Devel-Borland-Codegen-Test.md).

## Contents

- [The compiler tests](#the-compiler-tests)
- [What the tests settle](#what-the-tests-settle)
- [Interpolate_Line in four code bases](#interpolate_line-in-four-code-bases)
- [The functions](#the-functions)
- [How the list was made](#how-the-list-was-made)

## The compiler tests

All tests were run on 2026-12-02 with Borland C++ 3.1 (`/c/STU/devel/mom131-source-map/tools/BORLANDC/`), `bcc -mm -a -d -S`, one DOSBox session per compile, as described in
[Devel-Borland-Codegen-Test.md](Devel-Borland-Codegen-Test.md#procedure). Every `OUT.TXT` started with the banner `Borland C++  Version 3.1 Copyright (c) 1992 Borland International`.

### Test 1: the whole of Interpolate_Line, written ten ways

The body is the same in every candidate; only the declaration, the prototypes and the early `return` change. The `int` candidate was compared with the OG asm
(`WIZARDS/seg023/UU_VGA_GetPointInDir.asm`) instruction by instruction, with IDA's names mapped to their `bp` offsets: **106 of 106 instructions match**, with the same `bp`
offsets and `x` / `y` in SI / DI. Each other candidate was then compared with the `int` one.

```c
/* the body; EARLY is replaced per candidate */
{
    int delta_x;
    int delta_y;
    int angle;

    if((step_size <= 0) || ((*x == end_x) && (*y == end_y)))
    {
        return EARLY;
    }
    delta_x = (end_x - *x);
    delta_y = (end_y - *y);
    if((abs(delta_x) > 255) || (abs(delta_y) > 255))
    {
        angle = Get_Angle((delta_x / 2), (delta_y / 2));
    }
    else
    {
        angle = Get_Angle(delta_x, delta_y);
    }
    if(*x < end_x)
    {
        *x += Cos(angle, step_size);
        if(*x > end_x) { *x = end_x; }
    }
    else
    {
        *x += Cos(angle, step_size);
        if(*x < end_x) { *x = end_x; }
    }
    if(*y < end_y)
    {
        *y += Sin(angle, step_size);
        if(*y > end_y) { *y = end_y; }
    }
    else
    {
        *y += Sin(angle, step_size);
        if(*y < end_y) { *y = end_y; }
    }
}
```

The prototypes block, where a candidate has one:

```c
int abs(int);
int Get_Angle(int x_dist, int y_dist);
int Cos(int angle, int radius);
int Sin(int angle, int radius);
```

| # | Candidate | Declaration line | Early exit | BCC 3.1 warnings | Code vs the `int` candidate |
|---|---|---|---|---|---|
| 1 | `int` | `int IL(int *x, int *y, int end_x, int end_y, int step_size)` + own prototype | `return 0;` | Function should return a value | — (matches the OG asm) |
| 2 | no return type | `IL(int *x, ...)` (implicit `int`) | `return 0;` | Function should return a value | identical |
| 3 | K&R, no prototypes at all | `IL(x, y, end_x, end_y, step_size)` / `int *x; int *y; int end_x; int end_y; int step_size;` | `return 0;` | Call to function '...' with no prototype (x8); Function should return a value | identical |
| 4 | **`void`** | `void IL(int *x, ...)` + own prototype | `return 0;` | **Void functions may not return a value; Both return and return with a value used** | **identical** |
| 5 | `void` | `void IL(int *x, ...)` | `return;` | none | differs: no `xor ax, ax` |
| 6 | `int`, no prototypes for the callees | `int IL(int *x, ...)` | `return 0;` | Call to function '...' with no prototype (x8); Function should return a value | identical |
| 7 | `char` | `char IL(int *x, ...)` | `return 0;` | Function should return a value | differs: `mov al, 0` |
| 8 | `unsigned` | `unsigned IL(int *x, ...)` | `return 0;` | Function should return a value | identical |
| 9 | `long` | `long IL(int *x, ...)` | `return 0;` | Function should return a value | differs: adds `xor dx, dx` |
| 10 | macro spelling | `int IL(int *x, ...)` + `#define FALSE 0` | `return FALSE;` | Function should return a value | identical |

### Test 2: other returned values, and callers

```c
/* VOID1 / INT1: a non-zero constant */
int g_flag; int g_val;
void F(int x)                 /* INT1: int F(int x) */
{
    if(g_flag == 0) { return 1; }
    g_val = x;
}

/* VOIDX / INTX: a variable */
void F(int x)                 /* INTX: int F(int x) */
{
    if(g_flag == 0) { return x; }
    g_val = x;
}

/* CALLV: a caller that uses the result of a function declared void */
void F(int x);
void G(void)
{
    g_val = F(3);
}

/* CALLN: the same caller with no declaration of F in scope */
void G(void)
{
    g_val = F(3);
}
```

| Test | BCC 3.1 output | Code |
|---|---|---|
| VOID1 | Void functions may not return a value; Both return and return with a value used | `mov ax, 1` / `jmp` — identical to INT1 |
| INT1 | Function should return a value | `mov ax, 1` / `jmp` |
| VOIDX | Void functions may not return a value; Both return and return with a value used | `mov ax, dx` / `jmp` — identical to INTX |
| INTX | Function should return a value | `mov ax, dx` / `jmp` |
| CALLV | **Error: Not an allowed type** | none (does not compile) |
| CALLN | Call to function 'F' with no prototype | `call far ptr _F` / `pop cx` / `mov word ptr DGROUP:_g_val, ax` |

### Running the tests again

The two generator scripts write one folder per candidate, each with `T.C` and `RUN.BAT`. Save the Test 1 body and prototypes above into the generator, then run:

```bash
B=/path/to/scratch/bcc_ret     # a folder outside the repo
for c in INT0 NOTYP KR VOID0 VOIDB NOPRO CHAR0 UNS0 LONG0 FALSE VOID1 INT1 VOIDX INTX CALLV CALLN; do
  T=$B/$c
  (cd "$T" && rm -f T.ASM OUT.TXT && /c/STU/WD/DOSBox/DOSBox.exe -noconsole \
     -c "mount c \"$(cygpath -w "$T")\"" \
     -c "mount d \"C:\\STU\\devel\\mom131-source-map\\tools\\BORLANDC\"" \
     -c "c:" -c "call run.bat" -c "exit" >/dev/null 2>&1)
  echo "== $c"; tr -d '\r' < "$T/OUT.TXT"
done
```

`RUN.BAT` in each folder is `@echo off` / `set PATH=D:\BIN` / `bcc -mm -a -d -S -ID:\INCLUDE T.C > OUT.TXT`. Compare two candidates by stripping the `T.ASM` files to the
procedure (`grep -v '^\s*;\|^\s*$\|?debug'`, then the lines between `proc` and `endp`) and diffing them with the `@N@NNN` labels normalised.

## What the tests settle

1. **`xor ax, ax` / `jmp @@Done` is a `return` of the constant 0.** `mov ax, 1` / `jmp` is `return 1;`, and so on. That part of the old reading was right.
2. **The declared return type is not in the function's own bytes.** For any returned value, `void`, `int`, `unsigned` and no return type at all compile the same; so do a K&R definition
   and a module with no prototypes. Only `char` (`mov al, ...`) and `long` (`dx` too) show. A bare `return;` never touches AX, so a function with *no* value-setting exit says nothing either.
3. **A caller that reads AX proves something about the caller, not the definition.** BCC rejects using the result of a function declared `void` ("Not an allowed type"). So when a
   caller stores, tests or pushes AX after the call, that caller's module saw the function as non-void: declared `int`, or not declared at all (implicit `int`). The definition in its own
   module could still be `void`; the linker does not check.
4. **Outside evidence decides; without it, nothing does.** In order:
   - a caller that reads AX: the function was non-void where it was called;
   - a MoO2 debug-info declaration of the same function (`doc/@MoO2/dump.txt`): the type SimTex gave it in MoO2, a later code base, so it is evidence, not proof;
   - otherwise the bytes cannot choose. ReMoM's default for a new reconstruction is `int16_t` ([Devel-Borland-Codegen-Test.md](Devel-Borland-Codegen-Test.md#worked-example-does-xor-ax-ax-on-an-early-exit-mean-return-0));
     an existing `void` with the same asm is not wrong.
5. **MSVC accepts neither OG spelling unchanged.** A `void` function with `return 0;` is rejected; an `int` function with no final return fails `/WX` (C4715). The stand-ins are:
   - `void`: the early `// return 0;` stays commented out with `/* HACK */ return;` below it ([Interpolate_Line](../../MoX/src/special.c#L61));
   - `int16_t`: `/* HACK */ return 0;` at the end ([Generate_Ore](../../MoM/src/WZD_o143.c#L613)).

## Interpolate_Line in four code bases

The function that started this (WZD s23p01, drake178 `UU_VGA_GetPointInDir`). No MoM code calls it.

| Code base | Name | Declared | Early exit | End | Link |
|---|---|---|---|---|---|
| OG MoM 1.31 asm | `UU_VGA_GetPointInDir` | not in the bytes | `xor ax, ax` / `jmp` | falls off | `STU-Extras/Piethawn/Piethawn/out/WIZARDS/seg023/UU_VGA_GetPointInDir.asm` |
| MoO2 debug info | `Interpolate_Line` (module `special`) | **`void`** | — | — | [dump.txt:31207](../@MoO2/dump.txt#L31207) |
| ReMoM | `Interpolate_Line` | `void` (from MoO2) | `// return 0;` + `/* HACK */ return;` | falls off | [special.c:61](../../MoX/src/special.c#L61) |
| mom131-source-map (byte-identical MoM 1.31) | `Step_Toward` | `int` | `return 0;` | falls off | [LINEPATH.C:13](../../../mom131-source-map/src/wizards/LINEPATH.C#L13) |
| MoO1 v1.3 rebuild (byte-identical ORION / STARMAP) | `Step_Toward` | `int` | `return 0;` | falls off | `/c/STU/devel/moo1_130/src/engine/LINEPATH.C`, line 15 |
| 1oom (Tapani's MoO1 remake) | `util_math_go_line_dist` | `void` | `return;` | falls off | [gitlab 1oom src/util_math.c#L195](https://gitlab.com/Tapani_/1oom/-/blob/cc2b61c04c9bd11e17b06dc7b8d7c84760159842/src/util_math.c#L195) |

The two byte-identical rebuilds chose `int`; candidate 4 shows `void` builds the same bytes, so their choice is one of the matching spellings, not evidence of SimTex's. 1oom is a
rewrite that does not match bytes: it halves `dx` / `dy` in place and clamps on their sign. Its `void` is a reading of what the function does, which is all it needs.

mom131-source-map (MoM 1.31):

```c
/* (&x, &y, tx, ty, speed) moves the point speed pixels toward the target along the angle between them
   (Atan2 on half the distances when either exceeds 255), never past it; nothing for speed <= 0 or when
   there. No return value */
int Step_Toward(int *x, int *y, int tx, int ty, int speed)
{
    int dx;
    int dy;
    int angle;

    if (speed <= 0 || (*x == tx && *y == ty))
        return 0;
    dx = tx - *x;
    dy = ty - *y;
    if (abs(dx) > 255 || abs(dy) > 255)
        angle = Get_Angle(dx / 2, dy / 2);
    else
        angle = Get_Angle(dx, dy);
    if (*x < tx) {
        *x += Cos(angle, speed);
        if (*x > tx)
            *x = tx;
    } else {
        *x += Cos(angle, speed);
        if (*x < tx)
            *x = tx;
    }
    /* ... the same for *y with Sin() ... */
}
```

1oom:

```c
void util_math_go_line_dist(int *x0ptr, int *y0ptr, int x1, int y1, int dist)
{
    int x, y, dx, dy, angle;
    if (dist <= 0) {
        return;
    }
    x = *x0ptr;
    y = *y0ptr;
    if ((x == x1) && (y == y1)) {
        return;
    }
    dx = x1 - x;
    dy = y1 - y;
    if ((abs(dx) > 0xff) || (abs(dy) > 0xff)) {
        dx /= 2;
        dy /= 2;
    }
    angle = util_math_calc_angle(dx, dy);
    x += util_math_angle_dist_cos(angle, dist);
    if (dx >= 0) {
        if (x > x1) {
            x = x1;
        }
    } else {
        if (x < x1) {
            x = x1;
        }
    }
    /* ... the same for y ... */
    *x0ptr = x;
    *y0ptr = y;
}
```

## The functions

Each row was read from the OG asm: every exit into the epilogue, and every call site with the instruction after the call (and, where the call is followed by a label or a `jmp`,
the code at that target). "AX on exits" lists the value-setting exits; every function also has at least one exit that sets nothing, unless the row says otherwise.

Asm paths are under `STU-Extras/Piethawn/Piethawn/out/`. mom131-source-map links point at the local clone (commit `fac2622`, which renamed its functions from ReMoM and is not on
GitHub yet; `origin/main` still has the older names).

### A. A caller reads AX

The calling module saw these as non-void. Where a function has no value-setting exit, the caller reads whatever the last instruction left in AX.

| Function | ReMoM | OG asm | AX on exits | Callers (what they do with AX) | mom131-source-map |
|---|---|---|---|---|---|
| AITP_HolyWord | [`int16_t`](../../MoM/src/Combat.c#L11060) | `WIZARDS/ovr111/AITP_HolyWord.asm` | none | AITP_Combat_Spell (`mov [bp+Picked_Target], ax`) | [COMBCAST.C:1060](../../../mom131-source-map/src/wizards/COMBCAST.C#L1060) `int` |
| Battle_Unit_Pict_Open | [`int16_t`](../../MoM/src/Combat.c#L12963) | `WIZARDS/ovr113/Battle_Unit_Pict_Open.asm` | `mov ax, slot_idx` | Prepare_Battle_Unit (`mov [bp+figure_set_idx], ax`), Cast_Animate_Dead, Cast_Raise_Dead (`push ax`) | [COMBTARG.C:1205](../../../mom131-source-map/src/wizards/COMBTARG.C#L1205) `int` |
| Cast_Death_Wish | [`int16_t`](../../MoM/src/Spells130.c#L161) | `WIZARDS/ovr130/Cast_Death_Wish.asm` | none | Cast_Spell_Overland (`mov [bp+Cast_Successful], ax`) | [OVERSPL3.C:136](../../../mom131-source-map/src/wizards/OVERSPL3.C#L136) `int` |
| Cast_Great_Unsummoning | [`int16_t`](../../MoM/src/Spells130.c#L289) | `WIZARDS/ovr130/Cast_Great_Unsummoning.asm` | none | Cast_Spell_Overland (`mov [bp+Cast_Successful], ax`) | [OVERSPL3.C:192](../../../mom131-source-map/src/wizards/OVERSPL3.C#L192) `int` |
| Cast_Incarnation | [**`void`**](../../MoM/src/Spells132.c#L268) | `WIZARDS/ovr132/Cast_Incarnation.asm` | `xor ax, ax` | Cast_Spell_Overland (`mov [bp+Cast_Successful], ax`) | [OVERSPEL.C:175](../../../mom131-source-map/src/wizards/OVERSPEL.C#L175) `int` |
| Cast_Resurrection | [**`void`**](../../MoM/src/Spells132.c#L742) | `WIZARDS/ovr132/Cast_Resurrection.asm` | `xor ax, ax` | Cast_Spell_Overland (`mov [bp+Cast_Successful], ax`) | [OVERSPEL.C:405](../../../mom131-source-map/src/wizards/OVERSPEL.C#L405) `int` |
| Cast_Spell_Binding | [**`void`**](../../MoM/src/Spells130.c#L681) | `WIZARDS/ovr130/Cast_Spell_Binding.asm` | one exit right after `call Global_Enchantment_Screen` (passes its AX on) | Cast_Spell_Overland (`mov [bp+Cast_Successful], ax`) | [OVERSPL3.C:367](../../../mom131-source-map/src/wizards/OVERSPL3.C#L367) `int` |
| Cast_Summon_Hero | [**`void`**](../../MoM/src/Spells132.c#L102) | `WIZARDS/ovr132/Cast_Summon_Hero.asm` | `xor ax, ax` | Cast_Spell_Overland, twice (`mov [bp+Cast_Successful], ax`) | [OVERSPEL.C:114](../../../mom131-source-map/src/wizards/OVERSPEL.C#L114) `int` |
| EarthGateTeleport | [`int16_t`](../../MoM/src/MainScr.c#L3751) | `WIZARDS/ovr062/EarthGateTeleport__WIP.asm` | `xor ax, ax`; `mov ax, [bp+did_earthgate]` (every exit sets AX) | Main_Screen (`or ax, ax`) | [STACKSEL.C:365](../../../mom131-source-map/src/wizards/STACKSEL.C#L365) `int` |
| Get_Font_Vertical_Spacing | [`int16_t`](../../MoX/src/Fonts.c#L1735) | `WIZARDS/seg017/Get_Font_Vertical_Spacing.asm` | `mov ax, [bp+return_value]` (the only exit) | Draw_Field, Draw_Fields (`cwd`), Get_List_Field, Get_Scrolling_List_Field (`add dx, ax`); WIZARDS and MAGIC | [TEXT.C:863](../../../mom131-source-map/src/wizards/TEXT.C#L863) `int` |
| Global_Enchantment_Screen | [`int16_t`](../../MoM/src/SPLMASTR.c#L1123) | `WIZARDS/ovr136/Global_Enchantment_Screen.asm` | none | Cast_Spell_Overland (`mov [bp+Cast_Successful], ax`); Cast_Spell_Binding (`jmp @@Done`: returns it) | [CASTUI.C:530](../../../mom131-source-map/src/wizards/CASTUI.C#L530) `int` |
| Newgame_Screen_0 | [`int16_t`](../../MoM/src/NewGame.c#L1675) | `MAGIC/ovr050/Newgame_Screen_0.asm` | `mov ax, e_ST_UNDEFINED`; `mov ax, 1` | Newgame_Control (`mov _SI_newgame_state, ax`, after the label `@@NextNewGameScreen`) | [NEWGAME.C:472](../../../mom131-source-map/src/magic/NEWGAME.C#L472) `int` |
| Npc_Proposal | [`int16_t`](../../MoM/src/DIPLOMAC.c#L3284) | `WIZARDS/ovr085/Npc_Proposal__WIP.asm` | `mov ax, 1`; `xor ax, ax` | Npc_Diplomacy_Screen (`mov [bp+var_4], ax`) | [DIPLOACT.C:216](../../../mom131-source-map/src/wizards/DIPLOACT.C#L216) `int` |

The four **`void`** rows conflict with their caller: in ReMoM, Cast_Spell_Overland cannot read a `void` result, and [OverSpel.c](../../MoM/src/OverSpel.c#L1642) carries OGBUG
notes for it instead. Under rule 3 these four are `int16_t` in the OG's view of the call.

### B. Outside evidence: MoO2's declaration

| Function | MoO2 | ReMoM | OG asm | AX on exits | Callers read AX? | MoO1 v1.3 rebuild | mom131-source-map |
|---|---|---|---|---|---|---|---|
| Interpolate_Line | [`void`](../@MoO2/dump.txt#L31207) | [`void`](../../MoX/src/special.c#L61) | `WIZARDS/seg023/UU_VGA_GetPointInDir.asm` | `xor ax, ax` | no callers | `Step_Toward`, `int` | [LINEPATH.C:13](../../../mom131-source-map/src/wizards/LINEPATH.C#L13) `int` |
| Draw_Bitmap_Animation_Block | [`void`](../@MoO2/dump.txt#L30373) | [**`int16_t`**](../../MoX/src/FLIC_Draw.c#L1353) | `WIZARDS/seg030/Draw_Bitmap_Animation_Block.asm` | `xor ax, ax` | no (Draw_Bitmap_Rotated, UU_VGA_WndDrawTransform) | — | [PIC.C:739](../../../mom131-source-map/src/wizards/PIC.C#L739) `int` |
| Play_Sound | [`int`](../@MoO2/dump.txt#L23305) | [`int16_t`](../../MoX/src/SOUND.c#L527) | `WIZARDS/SOUND/Play_Sound.asm` | `mov ax, 1` | no, at all 79 call sites (Play_Left_Click, Play_Standard_Click and Play_Background_Music return it; not followed further) | `Sound_Play`, `int` (`src/engine/SOUND.C`, line 355) | [SOUND.C:354](../../../mom131-source-map/src/wizards/SOUND.C#L354) `int` |
| Get_Font_Vertical_Spacing | [`int`](../@MoO2/dump.txt#L26005) | [`int16_t`](../../MoX/src/Fonts.c#L1735) | (see A) | | yes (see A) | `Get_Text_Spacing`, `int` (`src/engine/TEXT.C`, line 768) | [TEXT.C:863](../../../mom131-source-map/src/wizards/TEXT.C#L863) `int` |

**Open:** Draw_Bitmap_Animation_Block is the one row where the evidence points away from ReMoM's type. By rule 4 it is `void` (MoO2), with its early `return 0;` handled like
Interpolate_Line's.

MoO2 is a 32-bit Watcom build, so its `int` is 4 bytes; that is the compiler's `int`, not a different type in the source.

### C. The bytes cannot choose

A value on at least one exit, no caller that reads AX, and no MoO2 declaration. Both `void` and `int` compile to the asm.

| Function | ReMoM | OG asm | AX on exits | Callers (instruction after the call) | mom131-source-map |
|---|---|---|---|---|---|
| City_Food_Breakdown | [`int16_t`](../../MoM/src/CITYCALC.c#L4482) | `WIZARDS/ovr142/City_Food_Breakdown.asm` | `xor ax, ax` | Resource_Breakdown (`xor itr, itr`) | [CITYCALC.C:1389](../../../mom131-source-map/src/wizards/CITYCALC.C#L1389) `int` |
| City_Gold_Breakdown | [`int16_t`](../../MoM/src/CITYCALC.c#L4694) | `WIZARDS/ovr142/City_Gold_Breakdown.asm` | `xor ax, ax` | Resource_Breakdown (`xor itr, itr`) | [CITYCALC.C:1456](../../../mom131-source-map/src/wizards/CITYCALC.C#L1456) `int` |
| City_Production_Breakdown | [`int16_t`](../../MoM/src/CITYCALC.c#L4927) | `WIZARDS/ovr142/City_Production_Breakdown.asm` | `xor ax, ax`; `mov ax, [bp+Base_Production]` | Resource_Breakdown (`xor itr, itr`) | [CITYCALC.C:1545](../../../mom131-source-map/src/wizards/CITYCALC.C#L1545) `int` |
| City_Research_Breakdown | [`int16_t`](../../MoM/src/CITYCALC.c#L5112) | `WIZARDS/ovr142/City_Research_Breakdown.asm` | `xor ax, ax` | Resource_Breakdown | [CITYCALC.C:1614](../../../mom131-source-map/src/wizards/CITYCALC.C#L1614) `int` |
| City_Power_Breakdown | [`int16_t`](../../MoM/src/CITYCALC.c#L5197) | `WIZARDS/ovr142/City_Power_Breakdown.asm` | `xor ax, ax` | Resource_Breakdown | [CITYCALC.C:1645](../../../mom131-source-map/src/wizards/CITYCALC.C#L1645) `int` |
| Conquest_Spells | [`int16_t`](../../MoM/src/Spells128.c#L1168) | `WIZARDS/ovr128/Conquest_Spells.asm` | `xor ax, ax` | Banish_Wizard (label, then `mov ax, [bp+Forfeit]`), Resolve_Wizard_Conquest (`cmp city_owner_idx, ...`) | [TREASURE.C:517](../../../mom131-source-map/src/wizards/TREASURE.C#L517) `int` |
| Chancellor_Screen | [`int16_t`](../../MoM/src/REPORT.c#L207) | `WIZARDS/ovr126/Chancellor_Screen__WIP.asm` | `mov ax, e_ST_TRUE` | Next_Turn_Proc (label, then `cmp [g_bldg_msg_ctr], 0`), Advisor_Screen (`jmp`, then `mov [_page_flip_effect], 3`) | [TURNRPT.C:93](../../../mom131-source-map/src/wizards/TURNRPT.C#L93) `int` |
| Diplomacy_Add_Incentive_To_Message | [`int16_t`](../../MoM/src/DIPLOMAC.c#L932) | `WIZARDS/ovr084/Diplomacy_Add_Incentive_To_Message.asm` | `xor ax, ax` | DIPL_sub_72DB6 | [DIPLOSCR.C:267](../../../mom131-source-map/src/wizards/DIPLOSCR.C#L267) `int` |
| Diplomacy_Screen | [`int16_t`](../../MoM/src/DIPLOMAC.c#L598) | `WIZARDS/ovr084/Diplomacy_Screen__WIP.asm` | `xor ax, ax` | Screen_Control (`jmp short $+2`, then the next case) | [DIPLOSCR.C:159](../../../mom131-source-map/src/wizards/DIPLOSCR.C#L159) `int` |
| Draw_Expanding_Box_Picture | [`int16_t`](../../MoX/src/GENDRAW.c#L1708) | `WIZARDS/ovr149/Draw_Expanding_Box_Picture.asm` | `xor ax, ax` | Draw_Expanding_Box (returns it; Draw_Expanding_Box is `void` in ReMoM), Unit_Statistics_Popup (label, then `xor ax, ax`) | [NOTIFY.C:900](../../../mom131-source-map/src/wizards/NOTIFY.C#L900) `int` |
| Redraw_Expanding_Box_Lines | [`int16_t`](../../MoX/src/GENDRAW.c#L1919) | `WIZARDS/ovr149/Redraw_Expanding_Box_Lines.asm` | `xor ax, ax` | Unit_List_Window_Draw, Unit_Statistics_Popup_Do_Draw, Mirror_Screen_Draw (none reads it) | [NOTIFY.C:997](../../../mom131-source-map/src/wizards/NOTIFY.C#L997) `int` |
| Generate_Ore | [`int16_t`](../../MoM/src/WZD_o143.c#L613) | `WIZARDS/ovr143/Generate_Ore.asm` | `xor ax, ax` | Set_Terrain_Type_Volcano_With_Owner (`pop _DI_wy`) | [TERRCHG.C:339](../../../mom131-source-map/src/wizards/TERRCHG.C#L339) `int` |
| Road_Build_Path | [`int16_t`](../../MoM/src/Roads.c#L517) | `WIZARDS/ovr069/Road_Build_Path.asm` | `xor ax, ax` | Road_Build_Screen (label, then `cmp _DI_input_field_idx, ...`) | [ROADSCR.C:359](../../../mom131-source-map/src/wizards/ROADSCR.C#L359) `int` |
| NPC_To_NPC_Treaty_Negotiations | [`int16_t`](../../MoM/src/DIPLOMAC.c#L5302) | `WIZARDS/ovr086/NPC_To_NPC_Treaty_Negotiations.asm` | `xor ax, ax` | Next_Turn_Calc | [DIPLOMSG.C:241](../../../mom131-source-map/src/wizards/DIPLOMSG.C#L241) `int` |
| Newgame_Control | [`int16_t`](../../MoM/src/NewGame.c#L1438) | `MAGIC/ovr050/Newgame_Control.asm` | `xor ax, ax` | Menu_Screen_Control (`jmp`, then `mov [IDK_previous_screen], e_ST_UNDEFINED`) | [NEWGAME.C:217](../../../mom131-source-map/src/magic/NEWGAME.C#L217) `int` |
| City_Enchantment_Anim_1 | [`int16_t`](../../MoM/src/Spells137.c#L650) | `WIZARDS/ovr137/City_Enchantment_Anim_1__WIP.asm` | `xor ax, ax` | 7 call sites in Cast_Earthquake, Cast_Move_Fortress, Cast_Spell_Ward, Cast_Spell_Of_Return, Cast_Wall_Of_Stone, Cast_Spell_Overland (each overwrites AX) | [CASTANIM.C:348](../../../mom131-source-map/src/wizards/CASTANIM.C#L348) `int` |
| UNIT_GetDependants | [`int16_t`](../../MoM/src/UnitView.c#L3263) | `WIZARDS/ovr089/UNIT_GetDependants__WIP.asm` | `xor ax, ax` | WIZ_DisbandSummons, WIZ_MatchFoodUpkeep, WIZ_MatchGoldUpkeep (`cmp [bp+troop_count], 0`: they read the out-parameter) | [UNITFIG.C:491](../../../mom131-source-map/src/wizards/UNITFIG.C#L491) `int` |
| Retreat_From_Combat | [`int16_t`](../../MoM/src/Combat.c#L3869) | `WIZARDS/ovr098/Retreat_From_Combat.asm` | `xor ax, ax` | End_Of_Combat (`mov [GUI_Multipurpose_Int], 0`) | [COMBTURN.C:247](../../../mom131-source-map/src/wizards/COMBTURN.C#L247) `int` |
| Unit_Action_Special_Purify | [`int16_t`](../../MoM/src/UNITSTK.c#L1466) | `WIZARDS/ovr061/Unit_Action_Special_Purify.asm` | `mov ax, e_ST_TRUE`; `xor ax, ax` (every exit sets AX) | Set_Unit_Action_Special (`lea ax, [bp+troops]`: overwritten) | [STACKCMD.C:684](../../../mom131-source-map/src/wizards/STACKCMD.C#L684) `int` |
| Unit_Action_Special_Meld | [`int16_t`](../../MoM/src/UNITSTK.c#L1510) | `WIZARDS/ovr061/Unit_Action_Special_Meld.asm` | `mov ax, e_ST_TRUE`; `xor ax, ax` (every exit sets AX) | Set_Unit_Action_Special (returns it; its callers not followed) | [STACKCMD.C:713](../../../mom131-source-map/src/wizards/STACKCMD.C#L713) `int` |
| Generate_Neutral_Cities | [`void`](../../MoM/src/MAPGEN.c#L4949) | `MAGIC/ovr051/Generate_Neutral_Cities.asm` | `xor ax, ax` | Init_New_Game, twice | [WORLDGEN.C:2669](../../../mom131-source-map/src/magic/WORLDGEN.C#L2669) `int` |
| Learn_Spell_Animation | [`void`](../../MoM/src/Spellbook.c#L2268) | `WIZARDS/ovr118/Learn_Spell_Animation.asm` | `xor ax, ax` | Player_Gets_Spell | [RESEARCH.C:288](../../../mom131-source-map/src/wizards/RESEARCH.C#L288) `int` |
| Cast_Spell_Overland | [`void`](../../MoM/src/OverSpel.c#L632) | `WIZARDS/ovr135/Cast_Spell_Overland.asm` | `xor ax, ax` | AI_Next_Turn, Cast_Spell_Overland_Do, Next_Turn_Proc (each overwrites AX) | [OVERCAST.C:348](../../../mom131-source-map/src/wizards/OVERCAST.C#L348) `int` |

Notes:
- Seven of these were changed from `void` to `int16_t` in the code as REBUGs on the early-exit reading alone: Retreat_From_Combat, Chancellor_Screen, Diplomacy_Screen,
  NPC_To_NPC_Treaty_Negotiations, Conquest_Spells, City_Enchantment_Anim_1 and UNIT_GetDependants. Generate_Ore and Road_Build_Path were changed the same way through the triage
  ([Bugs-And-Quirks-Triage.md](../@CodeReview/Bugs-And-Quirks-Triage.md) #24, #30). The bytes do not make the old `void` a reconstruction error; they fit either type.
- Unit_Action_Special_Purify and Meld set AX on every exit (`return ST_TRUE;` / `return ST_FALSE;`). A `void` function returning a value on every path compiles the same; the bytes
  still cannot choose.
- mom131-source-map declares every one of them `int`: the safe choice for a byte match, as candidate 4 shows, not a finding about the source.

### Not in question

These came up in the search but have no value-setting exit and no caller that reads AX, so `void` (ReMoM's type) is the only reading that needs no assumption:
Chancellor_Screen_Load, City_Remove_Road, Make_Road_Enchanted, Get_Diplomacy_Statement (its `mov ax, ...` before `jmp @@Done` is a store to a global, not a return),
Draw_Expanding_Box, Spell_Of_Mastery.

## How the list was made

1. **Candidates:** every ReMoM function with a `/* HACK */` final return, a C4715 note, a "no return value" / "falls off the end" note, or a CLAUDE / REBUG note citing
   `xor ax, ax` as a return; then the callees named in Cast_Spell_Overland's OGBUG notes; then a grep for `REBUG` lines that change a return type
   (Diplomacy_Screen and Chancellor_Screen, which the first search missed because a comment trails their definition line).
2. **Exits:** for each OG asm proc, the epilogue label and every label that is only a `jmp` to it (jump pads), and the two instructions before each `jmp` into them, plus the fall-through.
3. **Callers:** every `call` in the WIZARDS and MAGIC asm, with overlay thunks (`stubNNN/j_*.asm`, which keep old IDA names such as `j_CTY_Food_Breakdown`) followed to their targets.
   The instruction after the stack cleanup was read; where it was a label or a `jmp`, the code at the target was read. `cwd` reads AX; `lea ax, ...` and `mov ax, ...` overwrite it.

Steps 2 and 3 were done with throwaway scripts and the results read by hand. Tail calls (a caller that returns the callee's AX as its own) were not followed beyond one level; the
rows say where.
