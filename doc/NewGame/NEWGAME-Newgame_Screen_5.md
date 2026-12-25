NEWGAME-Newgame_Screen_5.md

C:\STU\devel\STU-Extras\Piethawn\Piethawn\out\MAGIC\ovr050\Newgame_Screen_5.asm
C:\STU\devel\STU-Extras\Piethawn\Piethawn\out\MAGIC\ovr050\Newgame_Screen_5.c

New_Game (state machine)
|-> newgame_state = Newgame_Screen_5();        [NewGame.c:1510]
    |-> Newgame_Screen_5_Spell_Fields()        [NewGame.c:4882]
    |-> Newgame_Screen_5_Draw()                [NewGame.c:5138]

---

# `Newgame_Screen_5` — Walkthrough

| Function | Location | Role |
|---|---|---|
| `Newgame_Screen_5` | [NewGame.c:4764-5156](../../MoM/src/NewGame.c#L4764-L5156) | The custom-wizard **"Select Spells"** screen. For each of the 5 magic realms (in `TBL_Realm_Order`) where the human has >1 book, pre-fills the realm's default starting spells and runs an input loop letting the player toggle common/uncommon/rare picks until the profile is complete. Returns `ngscr_Creation` (ESC) or `ngscr_Race`. |

Verified faithful to the disassembly `Newgame_Screen_5.asm` throughout — structure and field handling 1:1 — carrying two preserved OG quirks (B1/B2). No `Random()` calls (this is a UI screen; RNG-neutral).

## Purpose

One screen in the new-game state machine, reached only for a **custom** wizard who chose to pick spells manually. It writes the human player's hand-picked starting spells into `_player_start_spells[0]`. The outer loop runs once per realm (5 screens back-to-back); realms with ≤1 book are skipped (no spells to choose) and the screen advances immediately.

## How it's reached

| Caller | Site | Notes |
|---|---|---|
| `New_Game` | [NewGame.c:1510](../../MoM/src/NewGame.c#L1510) | `newgame_state = Newgame_Screen_5();` — one node in the new-game screen dispatch. |

## Structure

```mermaid
flowchart TD
    Entry(["Newgame_Screen_5()"])
    Load["copy TBL_Realm_Order; LBX_Reload backgrounds/books/buttons;<br/>zero _player_start_spells[0] (5 realms × 13); load help"]
    RealmLoop["for itr2 in 0..4  (realm = Realm_Order_Array[itr2])"]
    Fields["Clear_Fields; add ESC + OK; invalidate 30 field slots"]
    HasBooks{"spellranks[realm] > 1?"}
    Prefill["Spell_Fields(); set p_start/p_default/Selection_Realm;<br/>prefill common/uncommon/rare from _default_spells"]
    InputLoop["while !leave_screen: Mark_Time; Get_Input"]
    Esc{"ESC?"}
    Ok{"OK && ProfileComplete?"}
    Clicks["common / uncommon / rare label clicks:<br/>toggle off, else add to first free slot, else PickError=2"]
    Err["if PickError: strcpy msg; Warn0; clear PickError"]
    Draw["Draw(); Apply_Palette; Toggle_Pages; first-frame Copy_On_To_Off; Release_Time(2)"]
    Done(["Deactivate_Auto_Function; return ngscr_Race"])

    Entry --> Load --> RealmLoop --> Fields --> HasBooks
    HasBooks -->|no| InputLoop
    HasBooks -->|yes| Prefill --> InputLoop
    InputLoop --> Esc
    Esc -->|yes| ReturnCreation(["return ngscr_Creation"])
    Esc -->|no| Ok
    Ok -->|yes| RealmLoop
    Ok -->|no| Clicks --> Err --> Draw --> InputLoop
    RealmLoop -->|itr2 done| Done
```

## Code walk

Line refs are production [NewGame.c](../../MoM/src/NewGame.c); cross-checked against `Newgame_Screen_5.asm` (the authority). Stack-var name map (asm → production): `Common_Spells` → `spellrank_cnt`, `LabelBox_Index` → `section_idx`, `Error_Message` → `message`; global `NEWG_SpellSel_Realm` → `m_select_spells_realm`; tables `TBL_SpellsPerBook_C/U/R` → `m_select_count_common/uncommon/rare`.

### Asset load + reset ([4784-4839](../../MoM/src/NewGame.c#L4784-L4839))

`memcpy(Realm_Order_Array, TBL_Realm_Order, 10)` (= asm `SCOPY@`, 10 bytes = 5 `int16_t`); `LBX_Reload`/`LBX_Reload_Next` for the background, the right overlay (47), the 3 dark regions (48-50) + picks-back (51), OK buttons (42/43), the 15 book images (24-38), warning-box halves (44/45), and the check marker (52); `spellpicks_count = 0`; `NEWG_PickError = 0`; `Assign_Auto_Function(Newgame_Screen_5_Draw, 1)`. **Faithful.**

### Zero start-spells + help ([4841-4851](../../MoM/src/NewGame.c#L4841-L4851))

`for itr in 0..12` zero `_player_start_spells[0].realms[sbr_Nature/Sorcery/Chaos/Life/Death].spells[itr]` — all 5 realm blocks (asm zeroes the same byte offsets `+0/+1Ah/+34h/+4Eh/+68h`). Then `LBX_Load_Data_Static` for the "Select Spells" help entry (36). **Faithful.** The realm-index convention is **identity/`sbr` order** — realm `sbr` → `realms[sbr]` (asm offsets `+0/+1Ah/+34h/+4Eh/+68h` = slots 0/1/2/3/4); `Init_Computer_Players_Spell_Library` reads the array in the same order.

### Per-realm setup ([4853-4931](../../MoM/src/NewGame.c#L4853-L4931))

`for itr2 in 0..4`: `leave_screen = TRUE`; `m_select_spells_realm = Realm_Order_Array[itr2]`; `NEWG_ProfileComplete = FALSE`; `Clear_Fields`; add ESC hot-key (`_quit_button`) and the hidden OK field at `(251,181,282,196)` (`_ok_button`); invalidate all 30 `m_newgame_fields`. If `spellranks[realm] > 1`:
- `Newgame_Screen_5_Spell_Fields()`; `leave_screen = FALSE`; `First_Draw_Done = FALSE`.
- The 5 `if(m_select_spells_realm == sbr_*)` blocks point `p_start_spells`/`p_default_spells` at that realm's block and set `Selection_Realm` (asm `loc_41CB9`-`loc_41D11`, same offsets). **Faithful.**
- `spellrank_cnt = spellranks[realm] - 1`; `spellrank_idx = spellrank_cnt - 1` (asm `Common_Spells`/`spellrank_idx`).
- **Prefill** ([4918-4929](../../MoM/src/NewGame.c#L4918-L4929)): copy `m_select_count_common[spellrank_idx]` defaults into `p_start_spells[itr]`, `m_select_count_uncommon[...]` into `p_start_spells[10+itr]`, `m_select_count_rare[...]` into `p_start_spells[12+itr]` (realm block is 13 words: common at 0, uncommon at 10, rare at 12). **Faithful.**

### Input loop ([4933-5147](../../MoM/src/NewGame.c#L4933-L5147))

`while(leave_screen == FALSE)`: `Mark_Time`; `input_field_idx = Get_Input`.
- **ESC** → `return ngscr_Creation` ([4939](../../MoM/src/NewGame.c#L4939); asm `mov ax,4`). **OK** → leave only if `NEWG_ProfileComplete != FALSE` ([4941-4947](../../MoM/src/NewGame.c#L4941-L4947)). **Faithful.**
- **Click handling**, gated by `spellrank_cnt > 0 && First_Draw_Done && input_field_idx != 0` ([4948-4952](../../MoM/src/NewGame.c#L4948-L4952)). Three near-identical sections — **common** (gated `0 < count < 10`, [4956-5008](../../MoM/src/NewGame.c#L4956-L5008)), **uncommon** (`count > 0`, [5012-5060](../../MoM/src/NewGame.c#L5012-L5060)), **rare** (`count > 0`, [5067-5115](../../MoM/src/NewGame.c#L5067-L5115)) — each laid out as a 2×5 label grid. For the clicked field: first pass removes the spell if already picked (`p_start_spells[...] = spl_NONE`); else second pass adds it to the first free slot; else `NEWG_PickError = 2`. `section_idx` (asm `LabelBox_Index`) advances once per emitted section, so uncommon/rare field indices are offset by `section_idx*10`. **Faithful**, including the OG quirk in the add-pass condition (see [B1](#og-quirks-preserved)).
- **Error display** ([5125-5136](../../MoM/src/NewGame.c#L5125-L5136)): if `NEWG_PickError > 0`, the `switch` copies the message (`cnst_Pick_Error_0` / `cnst_Pick_Error_6`) into `message`, then `Deactivate_Auto_Function()`, `Warn0(message)`, `Assign_Auto_Function(Newgame_Screen_5_Draw, 1)`, `NEWG_PickError = 0`. Matches asm `loc_4215B`. **Faithful.**
- **Render** ([5134-5145](../../MoM/src/NewGame.c#L5134-L5145)): when `leave_screen == FALSE`, `Newgame_Screen_5_Draw`; `Apply_Palette`; `Toggle_Pages`; on the first frame set `First_Draw_Done` and `Copy_On_To_Off_Page`; `Release_Time(2)`. **Faithful.**

### Exit ([5151-5154](../../MoM/src/NewGame.c#L5151-L5154))

`Deactivate_Auto_Function`; `return ngscr_Race` (asm `mov ax,6`). **Faithful** — the unconditional `ngscr_Race` is a preserved OG quirk (see [B2](#og-quirks-preserved)).

## OG quirks preserved

| # | Line | What |
|---|---|---|
| B1 | [4992](../../MoM/src/NewGame.c#L4992) / [5044](../../MoM/src/NewGame.c#L5044) / [5099](../../MoM/src/NewGame.c#L5099) | The add-pass condition `… || (m_select_count_X[spellrank_idx] == ST_TRUE)` compares a **count** to `ST_TRUE` (==1). It's faithful to the asm (`cmp TBL_SpellsPerBook_X[spellrank_idx], e_ST_TRUE; jnz`). Since the count table is `{1,2,…}`, this branch fires only when the realm has exactly one slot of that rarity (`spellrank_idx == 0`), making a click in a single-slot section always overwrite. Odd but OG. |
| B2 | [5154](../../MoM/src/NewGame.c#L5154) | `return ngscr_Race` is unconditional. drake178's note: this prevents moving backwards when a realm has no spells to select. OG behavior — preserved. |

## Sub-functions / external calls

- **`Newgame_Screen_5_Spell_Fields`** ([NewGame.c:5191](../../MoM/src/NewGame.c#L5191)) — builds the clickable spell-label fields for the current realm.
- **`Newgame_Screen_5_Draw`** ([NewGame.c:5342](../../MoM/src/NewGame.c#L5342)) — per-frame render; registered as the auto-function.
- **`LBX_Reload` / `LBX_Reload_Next` / `LBX_Load_Data_Static`** — asset loaders.
- **`Add_Hot_Key` / `Add_Hidden_Field` / `Clear_Fields` / `Get_Input`** — GUI field plumbing.
- **`Warn0`** ([GENDRAW.c:492](../../MoX/src/GENDRAW.c#L492)) — modal warning box shown on a pick error.
- **`Mark_Time` / `Release_Time` / `Apply_Palette` / `Toggle_Pages` / `Copy_On_To_Off_Page` / `Assign_Auto_Function` / `Deactivate_Auto_Function`** — frame/timing/page plumbing.
- Globals: **`_player_start_spells`**, **`_default_spells`**, **`_players`**, **`m_select_spells_realm`** (`NEWG_SpellSel_Realm`), **`NEWG_ProfileComplete`**, **`NEWG_PickError`**, **`spellpicks_count`**, **`m_newgame_fields`**, **`m_select_count_common/uncommon/rare`**, **`TBL_Realm_Order`** (`{Life, Death, Chaos, Nature, Sorcery}`).

## Related references

- `C:\STU\devel\STU-Extras\Piethawn\Piethawn\out\MAGIC\ovr050\Newgame_Screen_5.asm` — IDA Pro 5.5 disassembly (the authority; ESC `mov ax,4`, end `mov ax,6`, error block at `loc_4215B`).
- [NewGame.c:1510](../../MoM/src/NewGame.c#L1510) — the state-machine call site.
- [INITGAME-Init_Computer_Players_Spell_Library.md](INITGAME-Init_Computer_Players_Spell_Library.md) — consumes `_player_start_spells` (same identity/`sbr` realm ordering).
- `NewGame.h` — `ngscr_*` (`ngscr_Creation`=4, `ngscr_Race`=6); `MOM_DAT.h` — `sbr_*`, `s_Init_Base_Realms` layout.
