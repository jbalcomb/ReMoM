# Plan — TODO / DEDU / BUG / WIP / STUB marker cleanup

Scan date 2026-11-25, `main` working tree. This covers every tracked `*.c`, `*.h` and `*.cpp`, excluding `ext/`, `out/`, `IDE/` and `frozen/`. Each marker is matched as a whole
uppercase word, so the `BUG` inside `OGBUG`, `REBUG` and `DEBUG` doesn't count. It still matches `; BUG:`, `BUGBUG` and the `__WIP` / `__STUB` suffixes. The scanner is
`tools/marker_scan.py` (see [Re-running the scan](#re-running-the-scan)).

## What the scan found

1,428 hits.

| Area | TODO | DEDU | BUG | BUGBUG | WASBUG | WTF | WIP | STUB | Total |
|---|---|---|---|---|---|---|---|---|---|
| MoM/src | 361 | 87 | 126 | 86 | 2 | 31 | 4 | 0 | 697 |
| MoX/src | 164 | 13 | 2 | 5 | 0 | 7 | 0 | 0 | 191 |
| MoX/tests | 3 | 0 | 0 | 0 | 0 | 15 | 0 | 5 | 23 |
| STU/src | 10 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 10 |
| MoM/tests | 0 | 0 | 8 | 0 | 0 | 0 | 0 | 0 | 8 |
| platform/sdl2, platform/sdl3 | 8 | 0 | 2 | 0 | 0 | 0 | 0 | 0 | 10 |
| demo, src | 2 | 0 | 0 | 3 | 0 | 0 | 0 | 0 | 5 |

The table counts comment markers only. The other 484 hits are `__WIP` / `__STUB` suffixes inside identifiers:

- **46 functions** are still defined with the suffix. Every one is an open entry in [stub_wip_todo.md](../@TODO/stub_wip_todo.md).
- **About 58 more suffixed names** are still referenced, but no longer exist as functions: they were renamed and the old name lingers in comments, `XREF`s or asm quotes. Examples are `CMB_DrawMap__WIP` (12 references) and `IDK_Npc_Counteroffer__STUB` (5).

### By kind (game code, MoM/src and MoX/src)

| Kind | Count | Work |
|---|---|---|
| `BUG` / `BUGBUG` notes, no `OGBUG`/`REBUG` within 3 lines | 136 (69 phrased as a question, `¿ ... ?`) | Check against the asm; then tag `OGBUG`, fix as `REBUG`, or add a `CLAUDE` note that it is not a bug |
| drake178 `; BUG:` notes, untagged | 65 (7 questioned) | Same. [BUGS_AND_QUIRKS](../@CodeReview/Bugs-And-Quirks-Triage.md) is fully ticked (491 of 491), so none of these is waiting on that ledger |
| `BUG` notes already tagged nearby | 18 | Confirm during the function's cleanup; no separate pass |
| `DEDU` | 100 | Answer from the asm (cleanup step 8) |
| `WTF` | 38 | Answer, or turn into `OGBUG` / `REBUG` |
| `TODO`, free-text note | 254 | Answer, or turn into a marker |
| `TODO`, help-list setup not ported (`_help_entries`, `HLP_`) | 85 | Port; 9 functions hold 79 of them (see Phase 3) |
| `TODO`, commented-out call site | 76 | Port the call, or tag `HACK` / `PLATFORM` with the reason |
| `TODO`, bare (no text) | 37 | Read the line and say what it is for, or remove the marker if nothing is left to do |
| `TODO`, debug scaffolding (`// TODO  DLOG(...)` and similar) | 35 | **Decision needed** (D1) |
| `TODO`, VGA/palette, EMS/EMM, sound, untranslated asm | 38 | Port, or tag `PLATFORM` |
| `WASBUG` | 2 | Read: a fixed bug that left a note behind |
| `WIP` comments | 4 | Resolve with their function |

## Problems in stub_wip_todo.md itself

It has 164 open entries. Checked against the code:

- **104 are real and open.** That's the 46 suffixed functions plus 57 functions that never had a suffix. One of the 57 is listed twice.
- **9 were renamed but never ticked.** Each needs a done-done check, then a tick:
  - [Resource_Breakdown](../../MoM/src/City_ovr55.c#L2508) and [Resource_Breakdown_Draw](../../MoM/src/City_ovr55.c#L2822)
  - [Vanish_Bitmap](../../MoX/src/FLIC_Draw.c#L4404)
  - [Process_Direction_Key](../../MoX/src/Input.c#L2781)
  - [Building_Allows_List](../../MoM/src/ProdScr.c#L714), listed twice: under ProdScr and UnitStat
  - [Apprentice_Screen](../../MoM/src/Spellbook.c#L2626), [BigBook_Compose](../../MoM/src/Spellbook.c#L2756) and [SmlBook_Compose](../../MoM/src/Spellbook.c#L944)
- **54 name a function that no longer exists.** Most were renamed to new names, not just suffix-dropped. `git log -S` shows the commit that removed each old name:

| Old name in the todo | Now | Removed by |
|---|---|---|
| AI_BU_SelectAction__WIP | [Choose_Target_And_Action](../../MoM/src/CMBTAI.c#L1332) | 2b84e9d4 |
| AI_CMB_PlayTurn__WIP | [Auto_Cast_Spell_And_Do_Combat_Turn](../../MoM/src/Combat.c#L3816) (WZD o98p04) | 003dee54 |
| AI_Magic_Strategy__WIP | AI_Evaluate_Magic_Power_Strategy | cd60a653 "done-done AI_Evaluate_Magic_Power_Strategy()" |
| BU_GetInstaMoveType__WIP | Battle_Unit_Instant_Movement_Mode | afe5296b |
| BU_MoveConfused__WIP | [Move_Confused](../../MoM/src/Combat.c#L6773) (WZD o103p11) | 003dee54 |
| CMB_CE_Refresh__WIP | [Update_Combat_Enchantments_Icon_And_Help](../../MoM/src/Combat.c#L3712) (WZD o98p01) | 003dee54 |
| CMB_ComposeBookBG__WIP, CmbBook_Compose__WIP, CmbBook_Draw__WIP | Combat_Compose_Spellbook_Background, Combat_Spellbook_Compose, Combat_Spellbook_Draw | a2579146 |
| CONTX_CreateChains__WIP, CONTX_CreateLChains__WIP | Build_Land_Linked_List, Build_Dock_Linked_List | 9104fa80 "done-done Landmass Land/Dock Linked Lists" |
| EVNT_FindNewMineral__STUB, EVNT_TargetDepletion__STUB, TILE_GenerateOre__STUB, TILE_ReplaceMinerals__STUB, VGA_SlideColors__STUB | New_Mineral_Event, Depletion_Event, Generate_Ore, Replace_Minerals, Rotate_Palette_Colors | f4e8a23d |
| Generate_Home_City__WIP | Generate_Home_City | 65815ed4 |
| IDK_Get_Global_Enchant_Index__STUB | Overland_Enchantment_Spell_Index | 963ce29c "done-done AITP_Disjunction()" |
| RNG_GFX_Random__WIP | Vanish_Bitmap_Dither_Seed | 58a8ee41 |
| SBK_DrawSpellDecode__STUB | Learn_Spell_Animation_Decode_Draw | f1787ccd |
| TILE_AI_FindEmptyLnd__WIP | folded into AI_Stacks_Do_Settle (check) | a33953c5 "done-done AI_Stacks_Do_Settle()" |
| WIZ_GetLastRangedStr__WIP | Total_Ranged_Attack_Strength | 5839f177 |
| WIZ_Get_Astr_ArmyStr/Power/Resrch__STUB, WIZ_Get_Nation_Size__STUB | Astrologer_Strength, Astrologer_Power, Astrologer_Research, Empire_Population_Points | d0a14448 |
| sdl2_Play_Background_Music__WIP | Play_Background_Music | dd5635fe |
| NEWG_FinalizeTables__WIP | [Init_Runtime](../../MoM/src/INITGAME.c#L190) (MGC o56p2) | 5038f979 |

  Rows marked "check" are inferred from the commit and still need confirming. The rest have no definition anywhere, under either name:

  - AI_MoveBattleUnits__WIP, RdBd_UNIT_MoveStack and TILE_NextFreeLand. The candidates from their commits are, in order, Auto_Do_Combat_Turn, AI_MoveUnits and Adjacent_Free_Square; none is confirmed.
  - CTY_CheckSpellWard__STUB, RP_CTY_CheckSpellWard__STUB, IDK_Npc_Counteroffer__STUB, IDK_Npc_Target_Player__STUB, STK_CaptureCity__WIP and AI_Research_Picker__STUB. Each is referenced only in comments: the stub was never written.
  - 16 FLIC_Draw entries (`UU_LBX_IMG_*`, `VGA_WndDraw*`, `VGA_*EmsImg*`, `EMM_MapNextIMGPages*`, `Add_Picture_To_Bitmap_EMM`). These are unused or EMS-only drawing routines that exist only as comment headers.

## Plan

**Phase 0 — make the scan repeatable.** Move the scratchpad scripts into one `tools/marker_scan.py`. It writes the hit list, the per-function counts and the todo cross-check as
`.tsv` files, so every later phase can measure progress and nothing depends on this document's numbers staying true. Add a short `doc/@Devel/` page next to
[Standard-Cleanup.md](../@Devel/Standard-Cleanup.md) that says how to run it.

**Phase 1 — fix the bookkeeping (no code changes).** Correct [stub_wip_todo.md](../@TODO/stub_wip_todo.md):
- rename the 54 entries above to their current names;
- move the never-written stubs to a "not reconstructed" section;
- remove the duplicate `Building_Allows_List`;
- re-check that every open entry maps to exactly one definition.

The 9 renamed-but-unticked functions, and the renamed ones whose done-done was never recorded, join the cleanup list (List B) rather than being ticked blind.

**Phase 2 — standard cleanup, one function at a time.** Work through the [ToDo list](#todo-list-standard-cleanup) below, using every step in
[Standard-Cleanup.md](../@Devel/Standard-Cleanup.md). That step list already handles each function's own `TODO` / `DEDU` / `BUG` / `WTF` markers (step 8), its OGBUG kinds (step 9),
the rename and the tick (step 2), and the build (step 11). Order:
1. **List A, the 46 suffixed functions.** Do one module at a time, so each rename touches one header: the SOUND.c group, then DIPLOMAC.c, CITYSCAP.c, REPORT.c, NEXTTURN.c, SPLMASTR.c and the rest.
2. **List B, the renamed-but-unticked functions.**
3. **List C, the open functions with no suffix.**
4. **List D, the hotspots.**

**Phase 3 — help-list porting.** 79 of the 85 help-list `TODO`s are in 9 screen functions:
- [Production_Screen_Draw_](../../MoM/src/ProdScr.c#L573) has 28;
- Main_Screen_Draw_Unit_Action_Buttons, Enemy_City_Screen_Draw, Unit_List_Window_Draw, CityList_Screen, ArmyList_Screen_Draw, Production_Screen_Add_Fields, Outpost_Screen_Draw and UV_Set_Specials_Help_Fields have the rest.

Each is a run of asm `mov [_help_entries+N], X` lines. Port them screen by screen, during that function's cleanup (they are all in List D), and check the help in game with an Automation Driver `rclick` scenario.

**Phase 4 — the leftovers no function cleanup reaches.**
- Markers at file scope: 35 in [SCastScr.c](../../MoM/src/SCastScr.c), plus MOM_DAT.c/.h, MOX_DEF.h and Fonts.c.
- The stale suffixed names in comments, after decision D2.
- The non-game areas: `STU/src`, `platform/`, `MoX/tests` (15 `WTF` in `test_Util.cpp`), `MoM/tests`, `demo`, `src`. These are not original game code, so the hard rule doesn't cover them: each marker is answered and removed, or turned into an issue.

**Done when:** `tools/marker_scan.py` reports:
- no `__WIP` / `__STUB` definitions;
- no untagged `BUG` / `BUGBUG` in MoM/src or MoX/src;
- no `DEDU` / `WTF` left in game code without a `CLAUDE` answer beside it;
- every `TODO` left in game code is a tagged `HACK` / `PLATFORM` stand-in with its reason.

## Progress

- **Phase 0, done 2026-11-26:** [tools/marker_scan.py](../../tools/marker_scan.py), documented in [Marker-Scan.md](../@Devel/Marker-Scan.md).
- **Phase 1, done 2026-11-26:** 49 stale entries in [stub_wip_todo.md](../@TODO/stub_wip_todo.md) now name their current function; their old names are kept as "was ...". Three entries are
  ticked: Build_Land_Linked_List, Build_Dock_Linked_List and AI_Evaluate_Magic_Power_Strategy, whose done-done is in the commit log. The two duplicates are gone. The scan now finds 150 open
  entries, each with a definition, plus the 12 marked "not reconstructed".
  - The four renames listed earlier as unconfirmed are now confirmed by their asm ids: AI_MoveBattleUnits__WIP → Auto_Do_Combat_Turn (o114p05), RdBd_UNIT_MoveStack → Stack_Move_To
    (o61p03), TILE_NextFreeLand → Adjacent_Free_Square (o162p32) and BU_SetCityMovement__WIP → Update_Move_Map_City_Area_Restrictions (o124p02). TILE_AI_FindEmptyLnd__WIP is
    Adjacent_Land_Square.
- **D2, done 2026-11-26:** 64 stale names in comments, across 30 files, now use the current name. That covers asm quotes, `XREF`s, IDA `DATA XREF` quotes and prose.
  The 28 that remain are kept on purpose:
  - history notes ("was ...", "formerly ...", "AKA ...", a name label above a definition) and commented-out old code;
  - `j_` thunks of functions that are still `__WIP`. These change when the function is cleaned up.
- **D3, nothing to reconstruct:** all six "never written" stubs were written under new names:
  - CTY_CheckSpellWard__STUB → City_Spell_Ward_Check;
  - RP_CTY_CheckSpellWard__STUB → Stack_Blocked_By_Spell_Ward;
  - IDK_Npc_Counteroffer__STUB → Diplomacy_Ask_For_Sweetener;
  - IDK_Npc_Target_Player__STUB → Diplomacy_Choose_Other_Wizard;
  - STK_CaptureCity__WIP → Combat_City_Capture;
  - AI_Research_Picker__STUB → AI_Spell_Research_Select (`Player_Research_Spells.asm` calls `j_AI_Spell_Research_Select`).

  Three of the FLIC_Draw entries were written too: Draw_Bitmap_Rotated, Draw_Bitmap_Animation_Block and Get_Rotated_Pixels. Only 12 FLIC_Draw routines are truly unwritten, and they
  were never part of D3: seven `UU_` routines the original doesn't use, and five EMS draw/map paths.

## Decisions (2026-11-26)

- **D1 — debug scaffolding: done by the user.** The extra `// TODO  DLOG(...)` lines are gone; 11 are left, in Do_Plane_Button__WIP, Outline_Bitmap_Pixels_No_Glass,
  Init_Video_Drivers and Main_Menu_Screen.
- **D2 — old names: update them.** ReMoM's names are used everywhere, asm-quote comments included; the IDA database is updated from ReMoM's names. drake178 alias lines
  (`// drake178: Old_Name()`) are not renamed, because they record his name on purpose.
- **D3 — never-written stubs: reconstruct them.** On checking, all six already exist under new names, so there is nothing to reconstruct (see [Progress](#progress)).

## ToDo list (standard cleanup)

Each item is one run of [Standard-Cleanup.md](../@Devel/Standard-Cleanup.md). The counts after each name are the function's untagged markers from this scan.

### List A — functions still named `__WIP` / `__STUB` (46)

- [ ] [Cityscape_Window__WIP](../../MoM/src/CITYSCAP.c#L159) — 133 lines
- [ ] [Cityscape_Roads_1__WIP](../../MoM/src/CITYSCAP.c#L301) — 388 lines; BUG untagged 1
- [ ] [Cityscape_Roads_2__WIP](../../MoM/src/CITYSCAP.c#L697) — 417 lines; BUG untagged 1
- [ ] [Cityscape_Roads_3__WIP](../../MoM/src/CITYSCAP.c#L1122) — 45 lines
- [ ] [Cityscape_Roads_4__WIP](../../MoM/src/CITYSCAP.c#L1176) — 45 lines
- [ ] [Cityscape_Roads_5__WIP](../../MoM/src/CITYSCAP.c#L1230) — 91 lines
- [ ] [City_Screen_Draw2__WIP](../../MoM/src/CityScr.c#L1201) — 228 lines; TODO 2
- [ ] [City_Screen_Add_Fields__WIP](../../MoM/src/CityScr.c#L1438) — 45 lines; BUG untagged 1
- [ ] [Diplomacy_Screen__WIP](../../MoM/src/DIPLOMAC.c#L598) — 183 lines
- [ ] [Diplomacy_Screen_Draw__WIP](../../MoM/src/DIPLOMAC.c#L786) — 40 lines
- [ ] [Diplomacy_Propose_Treaty__WIP](../../MoM/src/DIPLOMAC.c#L1069) — 393 lines
- [ ] [Diplomacy_Screen_Load__WIP](../../MoM/src/DIPLOMAC.c#L2472) — 96 lines
- [ ] [Npc_Proposal__WIP](../../MoM/src/DIPLOMAC.c#L3140) — 80 lines; BUG untagged 1, DEDU 1
- [ ] [Diplomacy_Exchange_Spell__WIP](../../MoM/src/DIPLOMAC.c#L4502) — 205 lines
- [ ] [DIPL_sub_72DB6__STUB](../../MoM/src/DIPLOMAC.c#L5342) — 88 lines
- [ ] [Lair_Combat__WIP](../../MoM/src/Lair.c#L277) — 213 lines; DEDU 3
- [ ] [EarthGateTeleport__WIP](../../MoM/src/MainScr.c#L3698) — 114 lines; TODO 4
- [ ] [Eval_Move_Path__WIP](../../MoM/src/MainScr.c#L7015) — 267 lines
- [ ] [Players_Apply_Upkeeps__WIP](../../MoM/src/NEXTTURN.c#L2736) — 96 lines
- [ ] [WIZ_MatchFoodUpkeep__WIP](../../MoM/src/NEXTTURN.c#L2852) — 67 lines
- [ ] [WIZ_MatchManaUpkeep__WIP](../../MoM/src/NEXTTURN.c#L2994) — 50 lines; TODO 3
- [ ] [GAME_WizardsLaunch__WIP](../../MoM/src/NewGame.c#L1615) — 10 lines
- [ ] [Chancellor_Screen__WIP](../../MoM/src/REPORT.c#L205) — 377 lines; BUG untagged 1, TODO 6
- [ ] [Chancellor_Screen_Scroll_Draw__WIP](../../MoM/src/REPORT.c#L586) — 473 lines; BUG untagged 1
- [ ] [Spell_Animation_Load_Sound_Effect__WIP](../../MoM/src/SBookScr.c#L1257) — 18 lines
- [ ] [Spell_Animation_Screen__WIP](../../MoM/src/SBookScr.c#L1290) — 66 lines
- [ ] [Global_Enchantment_Bind__WIP](../../MoM/src/SPLMASTR.c#L1351) — 144 lines
- [ ] [Global_Enchantment_Disjunct__WIP](../../MoM/src/SPLMASTR.c#L1503) — 109 lines
- [ ] [UU_IDK_turn_to_cast__STUB](../../MoM/src/Spellbook.c#L699) — 4 lines
- [ ] [WIZ_AddSpellRank__WIP](../../MoM/src/Spells128.c#L1037) — 120 lines; BUG untagged 3, DEDU 1
- [ ] [City_Enchantment_Anim_1__WIP](../../MoM/src/Spells137.c#L643) — 90 lines; TODO 1
- [ ] [City_Enchantment_Anim_2__WIP](../../MoM/src/Spells137.c#L739) — 58 lines
- [ ] [Thing_View_Draw__WIP](../../MoM/src/UnitStat.c#L781) — 135 lines
- [ ] [UNIT_GetDependants__WIP](../../MoM/src/UnitView.c#L3200) — 95 lines
- [ ] [Do_Plane_Button__WIP](../../MoM/src/WZD_o059.c#L638) — 166 lines; TODO 10
- [ ] [EMM_ReleaseAll__STUB](../../MoX/src/EMS/EMS.c#L430) — 10 lines
- [ ] [DBG_Open_ERROR_LOG__STUB](../../MoX/src/EXIT.c#L337) — 48 lines
- [ ] [DBG_Close_ERROR_LOG__STUB](../../MoX/src/EXIT.c#L403) — 50 lines
- [ ] [DOS_PrintString__STUB](../../MoX/src/Graphics.c#L711) — 8 lines
- [ ] [Audio_Init__WIP](../../MoX/src/SOUND.c#L297) — 423 lines; TODO 1
- [ ] [Set_Music_Volume__STUB](../../MoX/src/SOUND.c#L929) — 4 lines
- [ ] [Get_Music_Volume__STUB](../../MoX/src/SOUND.c#L946) — 10 lines
- [ ] [Stop_All_Sounds__STUB](../../MoX/src/SOUND.c#L963) — 33 lines
- [ ] [Stop_Music__STUB](../../MoX/src/SOUND.c#L1030) — 46 lines; TODO 11
- [ ] [Audio_Uninit__STUB](../../MoX/src/SOUND.c#L1086) — 19 lines; TODO 1
- [ ] [Audio_Error__STUB](../../MoX/src/SOUND.c#L1225) — 84 lines

### List B — renamed, but the todo entry was never ticked (done-done check, then tick)

- [ ] [Resource_Breakdown](../../MoM/src/City_ovr55.c#L2508) — was Resource_Breakdown__STUB
- [ ] [Resource_Breakdown_Draw](../../MoM/src/City_ovr55.c#L2822) — was Resource_Breakdown_Draw__STUB
- [ ] [Vanish_Bitmap](../../MoX/src/FLIC_Draw.c#L4404) — was Vanish_Bitmap__WIP
- [ ] [Process_Direction_Key](../../MoX/src/Input.c#L2781) — was Process_Direction_Key__STUB
- [ ] [Building_Allows_List](../../MoM/src/ProdScr.c#L714) — was Building_Allows_List__WIP (listed twice)
- [ ] [Apprentice_Screen](../../MoM/src/Spellbook.c#L2626) — was Apprentice_Screen__WIP
- [ ] [BigBook_Compose](../../MoM/src/Spellbook.c#L2756) — was BigBook_Compose__WIP
- [ ] [SmlBook_Compose](../../MoM/src/Spellbook.c#L944) — was SmlBook_Compose__WIP
- [ ] [Choose_Target_And_Action](../../MoM/src/CMBTAI.c#L1332) — was AI_BU_SelectAction__WIP (the todo's own note says "needs done-done review")
- [ ] [Auto_Cast_Spell_And_Do_Combat_Turn](../../MoM/src/Combat.c#L3816) — was AI_CMB_PlayTurn__WIP (same note)
- [ ] [Move_Confused](../../MoM/src/Combat.c#L6773) — was BU_MoveConfused__WIP
- [ ] [Update_Combat_Enchantments_Icon_And_Help](../../MoM/src/Combat.c#L3712) — was CMB_CE_Refresh__WIP
- [ ] [Init_Runtime](../../MoM/src/INITGAME.c#L190) — was NEWG_FinalizeTables__WIP

The other renames in the Phase 1 table were committed as "done-done" (cd60a653, 9104fa80, 963ce29c, a33953c5). Tick those during Phase 1 rather than cleaning them up again.

### List C — open in stub_wip_todo.md, no suffix (57)

- [ ] [AI_Next_Turn](../../MoM/src/AIDUDES.c#L165) — 224 lines
- [ ] [AI_Landmass_Values_And_Strengths](../../MoM/src/AIDUDES.c#L432) — 120 lines; DEDU 1
- [ ] [CONTXXX_Map](../../MoM/src/AIDUDES.c#L2038) — 36 lines
- [ ] [AI_Set_Unit_Orders](../../MoM/src/AIMOVE.c#L232) — 131 lines
- [ ] [Next_Nearest_Ferry_Square](../../MoM/src/AIMOVE.c#L5981) — 59 lines
- [ ] [AITP_Change_Terrain](../../MoM/src/AISPELL.c#L3335) — 71 lines
- [ ] [AITP_Spell_Ward](../../MoM/src/AISPELL.c#L4277) — 100 lines
- [ ] [AITP_City_Enchantment](../../MoM/src/AISPELL.c#L4599) — 215 lines; BUG untagged 1
- [ ] [AITP_Unit_Enchantment](../../MoM/src/AISPELL.c#L4858) — 53 lines
- [ ] [AITP_Disjunction](../../MoM/src/AISPELL.c#L5183) — 470 lines
- [ ] [AITP_Attack_Wizard](../../MoM/src/AISPELL.c#L6583) — 42 lines
- [ ] [AITP_EarthToMud](../../MoM/src/CMBMAGIC.c#L1882) — 102 lines
- [ ] [AITP_Disrupt](../../MoM/src/CMBMAGIC.c#L1989) — 42 lines
- [ ] [AITP_CracksCall](../../MoM/src/CMBMAGIC.c#L2036) — 96 lines
- [ ] [AITP_RecallHero](../../MoM/src/CMBMAGIC.c#L2180) — 44 lines
- [ ] [AI_Execute_Unit_Action](../../MoM/src/CMBTAI.c#L252) — 248 lines
- [ ] [AI_Set_Unit_Action_Mode](../../MoM/src/CMBTAI.c#L1151) — 176 lines; TODO 1
- [ ] [Battle_Unit_Has_Spell_Ability](../../MoM/src/Combat.c#L3766) — 27 lines
- [ ] [Combat_Next_Turn](../../MoM/src/Combat.c#L3836) — 26 lines
- [ ] [Battle_Unit_Curse_Effects](../../MoM/src/Combat.c#L7479) — 27 lines
- [ ] [AITP_DarknessLight](../../MoM/src/Combat.c#L9858) — 29 lines
- [ ] [AITP_Healing](../../MoM/src/Combat.c#L9892) — 30 lines
- [ ] [AITP_WarpWood](../../MoM/src/Combat.c#L9927) — 35 lines
- [ ] [AITP_WarpCreature](../../MoM/src/Combat.c#L9967) — 36 lines
- [ ] [AITP_Disintegrate](../../MoM/src/Combat.c#L10008) — 45 lines
- [ ] [AITP_DispelMagic](../../MoM/src/Combat.c#L10064) — 277 lines
- [ ] [AITP_HolyWord](../../MoM/src/Combat.c#L11058) — 48 lines
- [ ] [AI_Select_Combat_Spell](../../MoM/src/Combat.c#L18736) — 38 lines
- [ ] [AI_Score_Combat_Spell](../../MoM/src/Combat.c#L18786) — 1393 lines
- [ ] [AI_Prepare_Combat_Realm_Threats](../../MoM/src/Combat.c#L20215) — 54 lines
- [ ] [AI_Build_Unit_Realm_Threat_Percentages](../../MoM/src/Combat.c#L20274) — 81 lines
- [ ] [AI_Build_Castable_Combat_Spell_List](../../MoM/src/Combat.c#L20360) — 75 lines
- [ ] [Combat_Compose_Background](../../MoM/src/Combat.c#L24607) — 91 lines
- [ ] [Change_Relations](../../MoM/src/DIPLOMAC.c#L3709) — 270 lines
- [ ] [NPC_To_NPC_Treaty_Negotiations](../../MoM/src/DIPLOMAC.c#L5154) — 179 lines
- [ ] [NPC_To_Human_Diplomacy](../../MoM/src/DIPLOMAC.c#L5862) — 123 lines
- [ ] [Update_Scouted_And_Contacted](../../MoM/src/Explore.c#L292) — 144 lines; BUG untagged 3
- [ ] [Spellbook_Load_Small_Pictures](../../MoM/src/LOADER.c#L1691) — 34 lines
- [ ] [Generate_Neutral_Cities](../../MoM/src/MAPGEN.c#L4949) — 440 lines; BUG untagged 1, WTF 1
- [ ] [Build_Connectivity_Graphs](../../MoM/src/MAPGEN.c#L5632) — 6 lines
- [ ] [Build_Connectivity_Graph](../../MoM/src/MAPGEN.c#L7529) — 321 lines
- [ ] [Create_Unit](../../MoM/src/NEXTTURN.c#L1084) — 153 lines
- [ ] [Diplomacy_Growth_For_Enchantments](../../MoM/src/NEXTTURN.c#L4652) — 98 lines
- [ ] [Dissolve_Main_Screen](../../MoM/src/SBookScr.c#L791) — 5 lines
- [ ] [Spell_Casting_Screen](../../MoM/src/SCastScr.c#L158) — 464 lines
- [ ] [AI_Execute_Orders](../../MoM/src/SETTLE.c#L122) — 117 lines
- [ ] [AI_Unit_Army_Do_Move](../../MoM/src/SETTLE.c#L411) — 49 lines; DEDU 1, WTF 1
- [ ] [AI_Unit_Army_Do_Ferry](../../MoM/src/SETTLE.c#L748) — 40 lines
- [ ] [AI_Unit_Army_Do_Road](../../MoM/src/SETTLE.c#L793) — 72 lines
- [ ] [Build_Spellbook](../../MoM/src/Spellbook.c#L590) — 102 lines
- [ ] [BigBook_Load_Spell_Descriptions](../../MoM/src/Spellbook.c#L2555) — 66 lines
- [ ] [UU_VGA_WndDrawTransform](../../MoX/src/FLIC_Draw.c#L2033) — 44 lines
- [ ] [UU_LBX_IMG_GetIntensity](../../MoX/src/FLIC_Draw.c#L4180) — 2 lines; TODO 1
- [ ] [Gray_Scale_Bitmap](../../MoX/src/FLIC_Draw.c#L4430) — 58 lines
- [ ] [UU_DBG_SetSelectSetting](../../MoX/src/Util.c#L783) — 7 lines
- [ ] [UU_DBG_SelectDialog](../../MoX/src/Util.c#L795) — 93 lines
- [ ] [PageFlip_Dissolve](../../MoX/src/Video.c#L341) — 58 lines

### List D — hotspots not in the todo file (51)

These are functions with no todo entry and a heavy load of open markers. The score is 3 per untagged BUG, 2 per DEDU or WTF, and 1 per TODO; every function scoring 6 or more is listed. Each link
goes to the function's **first marker**, not to its definition.

- [ ] [USW_Build_Effect_List](../../MoM/src/UnitView.c#L1721) — BUG untagged 14, TODO 1
- [ ] [Production_Screen_Draw_](../../MoM/src/ProdScr.c#L605) — TODO 28
- [ ] [Draw_Fields](../../MoX/src/Fields.c#L3383) — TODO 27
- [ ] [Cast_Change_Terrain](../../MoM/src/Spells130.c#L900) — BUG untagged 8
- [ ] [Draw_Map_Units](../../MoM/src/MainScr_Maps.c#L3344) — TODO 24
- [ ] [Main_Screen](../../MoM/src/MainScr.c#L1210) — WTF 1, TODO 18
- [ ] [Set_Square_Explored_Flags_Fix](../../MoM/src/MainScr_Maps.c#L1947) — BUG untagged 6
- [ ] [Outpost_Screen_Draw](../../MoM/src/Outpost.c#L469) — TODO 15
- [ ] [Main_Screen_Draw_Unit_Action_Buttons](../../MoM/src/MainScr.c#L2409) — BUG untagged 1, TODO 11
- [ ] [Tint_Palette](../../MoX/src/Fonts.c#L3695) — TODO 14
- [ ] [Enemy_City_Screen_Draw](../../MoM/src/City_ovr55.c#L527) — BUG untagged 1, TODO 10
- [ ] [Square_Food2_NewGame](../../MoM/src/MAPGEN.c#L6889) — BUG untagged 4
- [ ] [UV_Remove_Unit_Enchantment](../../MoM/src/UnitView.c#L2886) — BUG untagged 4
- [ ] [Summon_Animation_Load](../../MoM/src/Spells137.c#L262) — DEDU 3, WTF 3
- [ ] [Create_Unit_NewGame](../../MoM/src/MAPGEN.c#L6345) — WTF 6
- [ ] [City_Screen](../../MoM/src/CityScr.c#L768) — BUG untagged 3, TODO 2
- [ ] [Magic_Screen_Draw](../../MoM/src/MagicScr.c#L1276) — BUG untagged 1, DEDU 2, TODO 4
- [ ] [Interpret_Mouse_Input](../../MoX/src/Input.c#L493) — BUG untagged 1, TODO 8
- [ ] [Unit_List_Window_Draw](../../MoM/src/UnitList.c#L567) — DEDU 1, TODO 9
- [ ] [CityList_Screen_Draw](../../MoM/src/CityList.c#L565) — BUG untagged 2, TODO 3
- [ ] [Hire_Hero_Load](../../MoM/src/HIRE.c#L347) — BUG untagged 3
- [ ] [Move_Units](../../MoM/src/MainScr.c#L5426) — BUG untagged 3
- [ ] [Army_Movement_Modes](../../MoM/src/UnitMove.c#L245) — BUG untagged 3
- [ ] [Outpost_Cityscape_Draw](../../MoM/src/CITYSCAP.c#L3074) — BUG untagged 3
- [ ] [Player_Fame](../../MoM/src/CITYCALC.c#L1156) — TODO 9
- [ ] [ArmyList_Screen_Draw](../../MoM/src/ArmyList.c#L708) — TODO 8
- [ ] [Draw_Map_Towers](../../MoM/src/MainScr_Maps.c#L2700) — BUG untagged 2, TODO 2
- [ ] [Interpret_Keyboard_Input](../../MoX/src/Keyboard.c#L784) — TODO 8
- [ ] [AI_Reevaluate_Continent](../../MoM/src/AIMOVE.c#L5715) — BUG untagged 1, DEDU 2
- [ ] [Do_All_Units_XP_Check](../../MoM/src/NEXTTURN.c#L4897) — BUG untagged 2, TODO 1
- [ ] [AI_Choose_War_Landmass](../../MoM/src/AIMOVE.c#L7584) — BUG untagged 1, DEDU 2
- [ ] [CityList_Screen](../../MoM/src/CityList.c#L321) — TODO 7
- [ ] [Move_Units_Draw](../../MoM/src/MainScr.c#L6467) — BUG untagged 1, TODO 4
- [ ] [Build_Army_List](../../MoM/src/ArmyList.c#L992) — BUG untagged 2
- [ ] [City_Screen_Add_Fields_Resource_Window](../../MoM/src/City_ovr55.c#L1603) — BUG untagged 2
- [ ] [City_Screen_Draw_Resource_Icons](../../MoM/src/City_ovr55.c#L1741) — BUG untagged 2
- [ ] [Npc_Diplomacy_Screen](../../MoM/src/DIPLOMAC.c#L4828) — BUG untagged 2
- [ ] [City_Rebel_Count](../../MoM/src/CITYCALC.c#L3735) — BUG untagged 2
- [ ] [Break_Treaties](../../MoM/src/DIPLOMAC.c#L4119) — BUG untagged 2
- [ ] [Item_Make_Screen](../../MoM/src/ItemMake.c#L1239) — BUG untagged 2
- [ ] [Newgame_Screen_0](../../MoM/src/NewGame.c#L1683) — BUG untagged 2
- [ ] [Get_Differential_Spell_List](../../MoM/src/Spells128.c#L545) — BUG untagged 2
- [ ] [Reset_City_Road_Connection_Bitfields](../../MoM/src/WZD_o143.c#L947) — BUG untagged 2
- [ ] [Cast_Raise_Dead](../../MoM/src/Spells131.c#L1227) — BUG untagged 2
- [ ] [AI_Evaluate_Continents](../../MoM/src/AIMOVE.c#L6561) — DEDU 3
- [ ] [Screen_Control](../../MoM/src/MOM_SCR.c#L213) — TODO 6
- [ ] [Unit_Action_Special_Meld](../../MoM/src/UNITSTK.c#L1539) — TODO 6
- [ ] [Init_Computer_Players_Spell_Library](../../MoM/src/INITGAME.c#L1485) — WTF 3
- [ ] [Map_Square_Troops_Can_Plane_Shift](../../MoM/src/SETTLE.c#L958) — BUG untagged 2
- [ ] [Combat_Spellbook_Compose](../../MoM/src/Spellbook.c#L1221) — BUG untagged 2
- [ ] [Cast_Attack_Spell_On_Enemy_Unit](../../MoM/src/Spells129.c#L272) — BUG untagged 2

## Re-running the scan

```bash
cd /c/STU/devel/ReMoM
python3 tools/marker_scan.py
```

See [Marker-Scan.md](../@Devel/Marker-Scan.md) for what it writes.
