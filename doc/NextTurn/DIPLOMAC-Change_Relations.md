DIPLOMAC-Change_Relations.md

C:\STU\devel\STU-Extras\Piethawn\Piethawn\out\WIZARDS\ovr085\Change_Relations__WIP.asm   (ground truth — IDA Pro 5.5 disassembly)
C:\STU\devel\STU-Extras\Piethawn\Piethawn\out\WIZARDS\ovr085\Change_Relations__WIP.c     (Gemini translation of the .asm — second opinion)

Next_Turn_Proc()
    |-> Next_Turn_Calc()
        |-> Diplomacy_Growth()
            |-> Change_Relations()

---

# `Change_Relations` — Walkthrough

**Location:** [DIPLOMAC.c:3333-3604](../../MoM/src/DIPLOMAC.c#L3333-L3604) (~272 lines, ends [line 3615](../../MoM/src/DIPLOMAC.c#L3604)).
**WZD overlay:** ovr085, p12 (drake178 IDA label: `G_DIPL_Action`).
**On-disk OG name:** the disassembly/decompilation files retain `Change_Relations__WIP` — IDA naming decoupled from the renamed production symbol (the `__WIP` suffix was dropped this session).
**Called from:** [`Diplomacy_Growth`](../../MoM/src/DIPLOMAC.c#L2642) (Wave 10C), `End_Of_Combat`, overland spell casting (`Change_Relations_For_Enchantments`, etc.), and other diplomacy sites.

> Verified against the **`.asm`** (656 lines). The `.c` is a Gemini translation of that asm; the asm bytes decide. **Production is 1:1 with the asm — no divergences.** (R1 — a wrong symmetrize field — was fixed this session.)

## Purpose

The central applier for a change of `relation_value` diplomatic points from `attacker_idx` toward `defender_idx` (`type` = diplomatic-action id; `city_idx`/`spell_idx` = provenance). It reciprocation-scales the raw value by the current relationship, applies the defender's Personality and the attacker's Charismatic modifiers, special-cases war/overextension and late-game AI-vs-AI, then writes the result into `Visible_Rel` (clamped `[-100, 100]`) plus side modifiers (`treaty_/exchange_/peace_modifier`), the human-facing `DA_*` record, and `Hostility` / re-evaluation timers.

The `value` parameter is snapshotted into the working accumulator `relation_value` ([3337-3338](../../MoM/src/DIPLOMAC.c#L3337-L3338), `// DNE in Dasm`); `relation_value_pre_charisma` freezes it just before the Charisma step; `diminishing_returns_divisor` scales repeated same-direction actions down.

## Signature

```c
void Change_Relations(int16_t value, int16_t attacker_idx, int16_t defender_idx, int16_t type, int16_t city_idx, int16_t spell_idx)
```

## Code walk (nested-guard structure)

Line refs are production [DIPLOMAC.c](../../MoM/src/DIPLOMAC.c); cross-checked against `Change_Relations__WIP.asm`.

1. **Contacted guard** ([3339](../../MoM/src/DIPLOMAC.c#L3339), asm:21-30) — bail unless `attacker` has contacted `defender`.
2. **`AI_Dipl_Unset_0 == 3` special path** ([3341-3360](../../MoM/src/DIPLOMAC.c#L3341-L3360), asm:33-62) — AI→human negative action with `Random(100) <= abs(relation_value)/10` records a `DA_Strength = 100`, `Dipl_Action = 39` action.
3. **Else — main path** ([3361-3600](../../MoM/src/DIPLOMAC.c#L3361-L3600), asm:64-649), gated on `attacker,defender < MOO_MONSTER_PLAYER_IDX` ([3363-3367](../../MoM/src/DIPLOMAC.c#L3363-L3367)) and the six-way condition ([3369-3381](../../MoM/src/DIPLOMAC.c#L3369-L3381)):
   - **`relation_value == -10000` force-record** ([3383-3396](../../MoM/src/DIPLOMAC.c#L3383-L3396), asm:94-112) — human attacker, `type != dipact_AuraOfMajesty`: writes a `DA_Strength = 10000` action.
   - **Reciprocation scaling** ([3397-3438](../../MoM/src/DIPLOMAC.c#L3397-L3438), asm:114-208) — positive: double if disliked (cap +10), else `/ (Visible_Rel/25 + 1)` (`diminishing_returns_divisor`). Negative: mirror with `Visible_Rel/-25 + 1`.
   - **Personality** ([3440-3461](../../MoM/src/DIPLOMAC.c#L3440-L3461), asm:208-252) — Lawful ×2 neg; Maniacal ×3/2 neg, ×3/4 pos.
   - **`relation_value_pre_charisma = relation_value`** ([3463](../../MoM/src/DIPLOMAC.c#L3463), asm:253-254) — snapshot before Charisma.
   - **Charismatic** ([3465-3481](../../MoM/src/DIPLOMAC.c#L3465-L3481), asm:255-280) — attacker Charismatic: ×2 pos, ÷2 neg.
   - **War + overextension** ([3482-3510](../../MoM/src/DIPLOMAC.c#L3482-L3510), asm:280-329) — at war, `type <= dipact_Overextension`, negative: (human) shift `peace_modifier` by `value/4`, then zero the value.
   - **Late-game AI-vs-AI** ([3512-3538](../../MoM/src/DIPLOMAC.c#L3512-L3538), asm:330-361) — `_turn > 200`, both non-human: ×2 pos; neg ÷ `(_difficulty/2)+1`.
   - **Apply (`relation_value != 0`)** ([3539-3581](../../MoM/src/DIPLOMAC.c#L3539-L3581), asm:362-549) — `Visible_Rel += relation_value` (clamp `[-100,100]`); bump + mirror `treaty_/exchange_modifier`; adjust `peace_modifier` from `relation_value_pre_charisma`; `spl_Earth_Lore` + `Random(100) < 11` → `Declare_War` (**OGBUG, see below**); human records the largest `DA_Strength` action.
   - **Status clamps** ([3582-3589](../../MoM/src/DIPLOMAC.c#L3582-L3589), asm:549-590) — at war → cap `-25`; not allied → cap `65`.
   - **Symmetrize** ([3590](../../MoM/src/DIPLOMAC.c#L3590), asm:591-605) — `Visible_Rel[attacker][defender] = Visible_Rel[defender][attacker]` (both sides `Visible_Rel`, matching asm:597/605).
   - **Hostility + timer** ([3591-3599](../../MoM/src/DIPLOMAC.c#L3591-L3599), asm:606-649) — at war → `Hostility = 3`, allied → `Hostility = 0`; `reevaluate_hostility_countdown = 15 + Random(10)`.

## OG quirks preserved (faithful — do not "fix")

- **Earth Lore triggers Declare_War** ([3560](../../MoM/src/DIPLOMAC.c#L3560)) — the war roll gates on `spell_idx == spl_Earth_Lore`, matching asm:505. Per the call-graph in the header comment this "should be `spl_Spell_Of_Mastery`" (casting Spell of Mastery is what should provoke war) — a genuine OGBUG, preserved with the `/* OGBUG … */` note. Do not fix.
- **`type != dipact_AuraOfMajesty`** ([3388](../../MoM/src/DIPLOMAC.c#L3388), [3603-ish](../../MoM/src/DIPLOMAC.c#L3539)) — `dipact_AuraOfMajesty = 0` equals the asm's `do_None = 0`. Descriptive constant; faithful.
- **Reciprocation / Personality / Charisma scaling** ([3397-3481](../../MoM/src/DIPLOMAC.c#L3397-L3481)) — all `shl`/`imul`/`idiv` sequences match the asm. Faithful.
- **`peace_modifier` two-sided `/4` shift in both branches** ([3496-3501](../../MoM/src/DIPLOMAC.c#L3496-L3501) war path vs [3548-3553](../../MoM/src/DIPLOMAC.c#L3548-L3553) not-at-war path) — the same both-directions `±(x/4)` adjustment appears in the at-war block (Block A, using the charisma-adjusted `relation_value`, then zeroes it) and the ordinary apply block (Block B, using `relation_value_pre_charisma`). They're mutually exclusive (A zeroes the value → B's `!= 0` guard skips), so at war only A fires, not-at-war only B. drake178's `// double shift if not at war?` ([3550](../../MoM/src/DIPLOMAC.c#L3550)) questions whether Block B should apply this war-shaped shift outside war — a suspect *OG* behavior left as an open DEDU, both blocks matching the asm (A asm:301-326, B asm:466-491). Preserved.
- **Preserved drake178 BUG/DEDU notes** — the war-path `// the result is still negative` ([3496](../../MoM/src/DIPLOMAC.c#L3496)/[3498](../../MoM/src/DIPLOMAC.c#L3498)) and the `relation_value_pre_charisma` "with reciprocation+personality, without charisma" question. OG-faithful annotations.
- **`__WIP` dropped** — the suffix was removed this session; justified now that R1 is fixed and the body is 1:1 with the asm.

## Related references

- `…\ovr085\Change_Relations__WIP.asm` — IDA Pro 5.5 disassembly (ground truth, 656 lines). On-disk name retains `__WIP`.
- `…\ovr085\Change_Relations__WIP.c` — Gemini translation of the asm.
- [`DIPLOMAC-Diplomacy_Growth.md`](DIPLOMAC-Diplomacy_Growth.md) — the Wave-10C caller. Sibling appliers `Change_Relations_For_Enchantments`, `Change_Relations_For_Bad_City_Spell` (ovr128). `Declare_War` ([DIPLOMAC.c:3614](../../MoM/src/DIPLOMAC.c#L3614)) — callee.
- Fields: `_players[].Dipl.{Contacted, Dipl_Status, Visible_Rel, DA_Strength, Dipl_Action, DA_Spell, DA_City, peace_/treaty_/exchange_modifier}`, `_players[].{Personality, charismatic, Hostility, reevaluate_hostility_countdown}`.
- Constants: `HUMAN_PLAYER_IDX = 0`, `MOO_MONSTER_PLAYER_IDX`, `DIPL_War`, `DIPL_Alliance`, `DIPL_Crusade`, `PRS_Lawful`, `PRS_Maniacal`, `dipact_AuraOfMajesty = 0`, `dipact_Overextension = 14`, `spl_Earth_Lore`, `AI_Dipl_Unset_0`.
- Tracked as a downstream helper of Wave 10C in [`__TODO-NextTurn.md`](../__TODO-NextTurn.md).
