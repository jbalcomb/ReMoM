# Plan — TODO / DEDU / BUG / WIP / STUB marker cleanup

Scope: every `*.c`, `*.h` and `*.cpp` in the working tree, excluding `ext/`, `out/`, `IDE/` and `frozen/`. Each marker is matched as a whole uppercase word, so the `BUG` inside
`OGBUG`, `REBUG` and `DEBUG` doesn't count; `; BUG:`, `BUGBUG` and the `__WIP` / `__STUB` suffixes do. The scanner is `tools/marker_scan.py` (see
[Re-running the scan](#re-running-the-scan)).

## Status — complete (2026-12-06)

The first scan (2026-11-25) found 1,428 hits: 934 comment markers and 484 `__WIP` / `__STUB` identifiers, with 46 functions still defined with a suffix and 164 open entries in
[stub_wip_todo.md](../@TODO/stub_wip_todo.md). The scan on 2026-12-06 finds 846 hits, and every one in game code is closed:

- no `__WIP` / `__STUB` function definitions; [stub_wip_todo.md](../@TODO/stub_wip_todo.md) has 0 open entries (443 ticked);
- every `BUG` / `BUGBUG` and drake178 `; BUG:` note in MoM/src and MoX/src is tagged `OGBUG` / `REBUG` or answered by a `CLAUDE` note;
- every `DEDU` and `WTF` in game code has a `CLAUDE` answer beside it;
- every `TODO` in game code is answered by a `CLAUDE` note, is a commented-out original with its port (`REBUG`) below, or is marked as an open platform, style or
  organisation task.

Left on purpose (the scan still lists them):

- 9 `__WIP` / `__STUB` names in commented-out originals above `REBUG` replacements, which the REBUG rule keeps: CITYSCAP.c, DIPLOMAC.c (4), REPORT.c, Spellbook.c, Init.c,
  UnitList.c;
- 2 asm file paths that contain `__STUB` (DIPLOMAC.c, Spellbook.c);
- `struct s_WTF` in [FLIC_Draw.h](../../MoX/src/FLIC_Draw.h#L41), a dummy struct for a `#pragma pack` problem;
- the "(WIP)" text in [CMBTAI.c:1083](../../MoM/src/CMBTAI.c#L1083), which already carries a "not WIP" note.

The non-game areas (`STU/src`, `MoX/tests`, `MoM/tests`, `demo`, `src`) were not part of the done criteria; their markers are counted under "tests" and "non-game".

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

  Three of the Draw entries were written too: Draw_Bitmap_Rotated, Draw_Bitmap_Animation_Block and Get_Rotated_Pixels. Only 12 Draw routines are truly unwritten, and they
  were never part of D3: seven `UU_` routines the original doesn't use, and five EMS draw/map paths.

- **List C, done 2026-12-02:** all 57 functions. Reconstruction errors fixed (`REBUG`), with the commented-out originals kept:
  - AI_Landmass_Values_And_Strengths: the city values were assigned, not summed; the enemy stack value was divided signed, not unsigned.
  - AITP_EarthToMud: the own-unit block is a second `if`, not an `else`.
  - Combat_Next_Turn: the `winner` local restored. Battle_Unit_Curse_Effects: each test returns at once (no `effect` local).
  - Update_Scouted_And_Contacted: `curr_wp` is set once before the plane loop and passed to Clear_Square_Scouted_Flags.
  - Create_Unit: the fortress guard was inverted (a wizard could empty his fortress city by building Settlers), and the Chaos Channels global is DOOM_MASTERY, not CHAOS_SURGE.
  - AI_Execute_Orders: the empty `us_Purify` case. Build_Spellbook: the research-income bonus is a 32-bit multiply. Gray_Scale_Bitmap: the pixel count is unsigned.
  - UU_LBX_IMG_GetIntensity, a `// TODO` stub, reconstructed as Get_Picture_Color_Intensities.
  - The 12 Combat AI functions reviewed in August (Combat-Spell_Cast_AI_*.md) kept that review; five were spot-checked again and matched. Spell_Casting_Screen and Build_Connectivity_Graph were cleaned up but not re-traced line by line.

- **List D, done 2026-12-02**; City_Screen, Newgame_Screen_0 and Cast_Attack_Spell_On_Enemy_Unit done 2026-12-03.
  Reconstruction errors fixed (`REBUG`), with the commented-out originals kept; the ones that change what the game does:
  - USW_Build_Effect_List: Legendary and the five super-ability bonuses (Constitution, Might, Arcane Power, Prayermaster, Agility) had the wrong formula; Sage / Super Sage printed " +N"
    twice; the hero caster tested the wrong Level; Forester and Mountaineer were swapped; the scouting rank was never printed; Attribs_2 came from the unit type, not the battle unit;
    the special ranged attacks took their help from the wrong table.
  - Set_Square_Explored_Flags_Fix: the row clamp was WORLD_HEIGHT (one row past the plane), not WORLD_YMAX; Match_Array[32].Mark_Adj was 14, not 15.
  - Magic_Screen_Draw: the three staff-overflow lines were `=`, not `+=`.
  - Unit_Action_Special_Meld: the Spirit / node tests ran inside the troop loop, and any melder counted as a Guardian Spirit.
  - Player_Fame: the Legendary / Super Legendary fame was never ported.
  - Combat_Spellbook_Compose: the mana / multiplier quotient is 32-bit with only the low word kept.
  - ArmyList_Screen_Draw: summoned units print their realm name ("Arcane" .. "Death"), and the race test is < 15.
  - Help entries ported: Outpost_Screen_Draw, Main_Screen_Draw_Unit_Action_Buttons, Enemy_City_Screen_Draw, Unit_List_Window_Draw, CityList_Screen, ArmyList_Screen_Draw;
    Draw_Fields' field-box and help-box outlines (debug overlays).
  - Structure only: Production_Screen_Draw_, Cast_Change_Terrain, Square_Food2_NewGame, Summon_Animation_Load, CityList_Screen, the Arrow / Bullet and stasis tests.
  The scan learned three things: a CLAUDE note within three lines answers a BUG / DEDU / WTF (one line for a TODO), a commented-out `// TODO` original counts as ported when a REBUG
  below it names the same identifier, and a `// ... TODO` run headed by a CLAUDE note is answered.
  Draw_Fields' switch body and the long screen functions were checked around their markers, not re-traced line by line.

- **After List D, 2026-12-03:** work outside the four lists.
  - Reconstructed from the asm: Path (s23p04); the s26/s27 page-flip transitions in [Video.c](../../MoX/src/Video.c) (Slow_Dissolve, Interleave, Cross_Slide, Split_Out, Push_Left /
    Right, Slices, Squares, Copy_Off_Page_Square_Outline, Copy_Planar_Screen_To_Draw_Page, Copy_Back_To_Off_Shifted); the picture effects in [FLIC_Draw.c](../../MoX/src/FLIC_Draw.c)
    (Shift_Color_Rect, Replace_Color_Rect, Clear_Picture_Outside_Rect, the three Gray_Scale_Picture variants, Draw_Box_On_Picture); the EMS draw paths (Clipped_Draw_EMM,
    Clipped_Remap_Draw_Frame_EMM, Add_Picture_To_Bitmap_EMM and their Map_Next_Pages variants, Picture_EMM_Handle) on the EMS emulation; Mouse_Usable, Restore_Mouse_Back_Page,
    Clear_Bit_Field_Near, Square_Terrain_Cost; the SPATH group in [MAPGEN.c](../../MoM/src/MAPGEN.c) (Find_Path_By_Segments, Find_Shortest_Path_15x15, Find_Segment_Route,
    Segment_Border_Squares), whose shortest-path arrays now share one block laid out like the OG dseg so the original out-of-bounds reads stay inside it; AI_Fortress_Defense_Square.
  - `REBUG`s: Clipped_Draw now calls Clipped_Remap_Draw_Frame and the EMS path; Draw_Picture_To_Bitmap's EMS branch; Copy_Back_To_Off_Shifted_Clear_Edges' Fill calls; Legacy_Startup's
    DBG_Open_ERROR_LOG; City_Building_Can_Be_Sold; Combat_City_Capture; Vanish_Bitmap_Dither_Seed's dead store.
  - Renamed to ReMoM style (old drake178 / IDA names out of code, headers and docs): the Input / Fields / Graphics / Fonts / Terrain / Lair / AISPELL / DIPLOMAC / CITYCALC groups, among them
    Print_*_To_Bitmap_Far, Is_*_Suppressed, Load_Diplomacy_Pictures and Units_On_Same_Square.
  - The 10 DOS.c / EXIT.c functions that cannot be reconstructed for a modern OS got a note saying so.
  - GEMINI attempts replaced or deleted (an AI attempt is not a `REBUG`): Next_Idle_Stack, AI_Stack_Set_Destination, AI_Stack_Can_Mobilize, NPC_Get_Off_My_Lawn, the AISPELL and Random
    copies, the Combat.c union sketch, Screen_Flic_Capture's file names; the angle.c tables were checked and their tags removed.
- **Map-gen lair check, 2026-12-04:** Generate_Lairs, Generate_Home_Cities and the population gate re-checked against the asm, and the OG Stage-0 world matched byte for byte.
  Generate_Towers' `tries` is seeded with OG's leftover 13173 in every build again (`HACK`); see [MAPGEN-Generate_Home_Cities.md](../NewGame/MAPGEN-Generate_Home_Cities.md#measured-placement-behaviour).
- **Scan, 2026-12-04:** no `__WIP` / `__STUB` definitions and no open stub_wip_todo.md entries. 458 markers in game code are still open: 150 free-text `TODO`, 84 `DEDU`, 96 untagged
  `BUG` notes (30 plain, 28 questioned, 37 drake178 `; BUG`, 1 `WASBUG`), 37 commented-out calls, 30 `WTF`, 26 bare `TODO`, 30 VGA / EMS / sound / untranslated-asm `TODO`s and 3 help-list
  `TODO`s. Next: one standard-cleanup pass per file, busiest first — Fields.c (24), MainScr_Maps.c (22), MainScr.c (18), then Combat.c, SCastScr.c and Fonts.c (16 each).
- **Fields.c, done 2026-12-04:** 0 open. `REBUG`s: Draw_Field's grid case now clamps the grid square to the last column / row and to 0, as the asm does; Draw_Fields draws an
  ft_Button with its own inline copy of the up-state draw instead of calling Draw_Field, and has no ft_Grid case (its jump table ends at 11). The other markers were answered against
  the asm. Follow-up, same day: Draw_Fields' and Draw_Field's cases for ft_RadioButton, ft_LockedButton and ft_MultiButton were empty and are now reconstructed
  (`REBUG`; only NIU code creates those field types, so no test runs them). Also `REBUG`s: Draw_Fields skips the field box for a field drawn pressed, ft_Input and
  ft_ContinuousStringInput fill from x1 - 1, ft_Scroll clamps with two separate tests, the cursor search stops at max_characters - 1, the shadow choice is a switch; in both
  functions ft_StringList's Gradient_Fill top is y1 - half_vertical_spacing + 1 and its text prints at y1 + 1.
- **MainScr_Maps.c, done 2026-12-04:** 0 open. `REBUG`s: Draw_Map_Terrain's debug square info (CONTXXX_Map, two Set_Font_Style and two Print_Integer calls) was commented
  out and is back; Draw_Map_Minerals reads the explored flag through the asm's square_explored_ptr row pointer; Create_Reduced_Map_Picture (reviewed in full) sets
  terrain_type_idx_base with an if/else, computes y before x, and reads a city's explored flag through explore_data_ptr; the unused COL_City_Banner_7x5 copy (wrong last
  two rows) is commented out. Draw_Map_Lairs' type switch is marked `HACK`: the asm indexes the seven IMG_OVL_EZ_* words as one array. The other markers were answered
  against the asm: outposts are cities with population 0, drawn as frame 0; the City Screen's wide Set_Window is covered by the background drawn right after.
  Follow-up: o67p03 (a do-nothing function, OGBUG dead code) reconstructed as Copy_Argument_To_Local; every `// AKA` old-name line removed here and in Fields.c / .h.
- **MainScr.c, done 2026-12-04:** 0 open. Missing functions reconstructed (`REBUG`): o62p07 (o062p07_empty_function, called again from Select_Unit_Stack),
  o97p02 (Other_Player_City_At_Square) and o97p07 (Spell_Ward_Message, the "A ... Ward prevents your troops from entering the city." warning, called again from
  Move_Units). Other `REBUG`s: Draw_Unit_Picture is a switch on flag and draws no background for an unowned unit; Draw_Unit_StatFig has both flag branches and marks
  us_Unknown_7 with "C" like us_Casting; Print_Moves_String prints only for flag 0 or 1. New constants: MOVEMENT_MODE_FLAG_COUNT, UNIT_WINDOW_COLUMNS / CELL_WIDTH /
  CELL_HEIGHT. AKA lines removed. o64p01 reconstructed as Reallocate_Reduced_Map (same body as o64p02); the 81 ReMoM call sites outside Main_Screen, Main_Screen_Reset and Next_Idle_Stack (the only j_Allocate_Reduced_Map__2 callers) re-pointed to it as REBUGs, across 20 files; collapse tool run on the 14 of them that needed it.
- **Combat.c, done 2026-12-04:** 0 open (16 answered). Notes only, no code changes: _human_handle_immobile is the 'all units are immobilized' hold; the Next_Battle_Unit
  loop runs once (OGBUG redundant); 99 in the action map is a city-wall square; the can-cast test is inline three times in the asm; 30 = sizeof(s_COMBAT_ENCHANTMENTS);
  the -5 per damage type marks a shot that can't be made (why -5 and not 0 stays open); Spec_Att_Attrib comes from Load_Battle_Unit()'s memcpy; the AI passes 0, 0
  to Battle_Unit_Attack(); the nature-node line in Build_Battlefield is OGBUG redundant. No AKA lines; every o090-o124 function has a definition.
- **SCastScr.c, done 2026-12-04:** 0 open. o70p07 (UU_IDK_Entirely_On_Map, a commented-out sketch) reconstructed as Move_Map_Square_Off_Window_Edge (`REBUG`;
  OGBUG unused: no asm caller). 12 `// drake178:` old-name lines removed. All 15 ovr070 functions defined.
- **Fonts.c, done 2026-12-04:** 0 open. `REBUG`s: Set_Palette_Changes / Clear_Palette_Changes include end_color (asm `jle`); Load_Palette's copy flags each changed
  color like the asm; Create_Remap_Palette_ stores only for flagged colors; UU_DAC_Save_Seg restored as saved_palette and allocated in Load_Font_File. Missing functions
  reconstructed (all OGBUG dead code, no asm caller; MoO2 names where palette.c / fonts.c has one): s17p10 Set_Font_Highlight_Colors, s20p07-s20p10 Clear_Palette_Colors / Save_Palette / Restore_Palette /
  Set_Palette_Colors, s20p14 Set_Palette_Gradient. PALETTE_COLOR_COUNT / PALETTE_FLAGS_OFFSET added for Apply_Palette. 86 AKA / drake178 alias lines removed.
- **Missing seg019 function (for paragrph.c's pass):** s19p14 VGA_TextDraw_Init (called from Load_Font_File; the call is still commented out there).
- **UnitStat.c, done 2026-12-04:** 0 open (16 answered). drake178's three Thing_View_Draw BUGs checked: the movement icon one is real (OGBUG added in Moves_Type_Icon:
  MV_CAVALRY / MV_SAILING tested before MV_FLYING), the Allows one points at Building_Allows_List's terrain branch, the item one is item index 0 (existing OGBUG).
  Thing_View_Draw's CalledFromFlag renamed view_type and View_Type renamed thing_type; Gold_* / Grey_* documented; 7 drake178 alias lines removed. All ovr072 functions defined.
- **AIMOVE.c, done 2026-12-05:** 0 open (25 answered or tagged). 26 ovr162 functions with no reconstruction (24 bare `// drake178: sub_` tags, 2 empty stubs) rebuilt from the asm
  (`REBUG`; all OGBUG dead code, no asm caller): the AI_Stack_Set_* order family (o162p01-p11, p13-p18), Nearest_Human_Unit_Distance, Nearest_Landmass_Square,
  Nearest_Unclaimed_Landmass_Square, Square_Defender_Strength, Landmass_Has_Enemy_Stack, AI_Meld_Target_City, City_Landmass_Has_Free_Node, Adjacent_Unclaimed_Land_Square,
  AI_Stack_Unit_Count, Units_Around_Square. dseg:8FB4 (16 bytes, read only by o162p24 / p29) declared as _ai_landmass_bit_field. New OGBUGs: settler-fallback 3x3 scan has no
  range check; o162p07's second pass, p15's stack loop bounded by _units, p24's moving bit-field pointer, p25's unit type passed as a unit index, p27's returned city, p29's clobbered wp.
  Purify DEDU answered: dst_wx = 20 is a progress head start (Next_Turn_Process_Purify), not a timer.
- **MAPGEN.c, done 2026-12-05:** 0 open (18 answered or tagged). `REBUG`s: Generate_Climate_Terrain_Types read the direction table at dseg:3350 (dir_chg_start_tbl_*),
  Make_Aura and Generate_River the one at dseg:3334 (dir_chg_step_tbl_*), checked against the asm's `[bx+3350h]` / `[bx+3334h]` reads; ReMoM's third pair dir_chg_tbl_*
  has no asm counterpart and is commented out (values identical, no behaviour change). Get_Useable_City_Area_NewGame wraps at `>= WORLD_WIDTH` (asm `cmp dx, 3Ch / jl`).
  Every ovr051 / ovr054 / ovr055 function is defined; 14 drake178 alias lines removed. The DeMoM_WorldGen_Golden test is disabled, so the wrap fix is not covered by a golden.
- **Lair.c, done 2026-12-05:** 0 open (14 answered or tagged). Lair_Clear's missing `// WZD o83p02` tag restored (a drake178 line stood in its place). Lair_Confirm's
  Label_Ctrl_Index / Box_Height renamed message_box_field / message_box_height, its UU_ parameters lose the prefix (OGBUG unused note), Do_Lair_Confirm's UU_temp_string
  is temp_string (OGBUG dead store). drake178's "exactly 1 gold or mana" BUG confirmed (already OGBUG). 9 register annotations, 3 alias lines removed.
- **DIPLOMAC.c, done 2026-12-05:** 0 open comment markers (the `__WIP` / `__STUB` identifier hits in comments are left for the identifier pass). o84p18 (5 bytes, empty)
  reconstructed as o084p18_empty_function; s88p04_empty_function renamed o088p04_empty_function; Army_Strength_Random_Difference / Population_Random_Difference lose `__NIU`.
  New OGBUGs: m_exchange_spell_values[] is one byte per spell value (research costs truncated); Diplomacy_Greeting's empty `>= DIPL_War` test; Find_Worst_Modifier's
  `== 3` branch can never run (word_3B6E4 has no writer) and would return 0, not -1000. Declare_War's suspected parameter-passing bug checked against the asm: none.
  31 register annotations, 6 alias lines removed. SimTex-Name-Change-List.md still lists s88p04_empty_function (generated table, not edited).
- **Outpost.c, done 2026-12-05:** 0 open comment markers. REBUG in Create_Outpost: the second set of stores and the calls after it (asm 66DA7..66E37) belong inside the
  Init_Outpost() success branch; ReMoM ran them on failure too, writing `_CITIES[0]` and returning ST_TRUE. The repeated stores are tagged `OGBUG: redundant`.
  drake178's "fails to draw the altered backgrounds" is half true: Outpost_Cityscape_Draw() draws all four, but the Gaia's Blessing / Flying Fortress pictures are 1x1
  placeholders (already OGBUG in CITYSCAP.c). 11 register annotations, 2 alias lines removed.
- **NewGame.c / NewGame.h, done 2026-12-05:** 0 open comment markers. The `m_right_column_rows` WTF answer moved to the `*/  /* CLAUDE */  /* ... */` form.
  Stale doc-comment notes fixed: Newgame_Screen_4 no longer handles the special-ability toggle twice; `wsa_ptr` is now `retorts_ptr` on `_players[HUMAN_PLAYER_IDX]`;
  Newgame_Screen_5_Draw's "still WIP" note is gone (its locals were renamed). 13 old-name `__WIP` lines (3 .c, 10 .h), 1 AKA, 7 alias lines, 28 register annotations
  removed. marker_scan.py no longer counts `non-WIP` as a WIP marker.
- **CITYCALC.c / CITYCALC.h, done 2026-12-05:** 0 open comment markers. Two REBUGs in Unit_Mana_Upkeep(): the Torin test was `(type & 0x22) == 0` (it charged
  mana upkeep to almost every unit), the asm is `type == ut_Chosen`; and the enchantment-bit shift sat inside `if(bit set)`, the asm shifts on every pass (so
  enchantments after a clear bit were never charged). These change AI behaviour: DeMoM_AI_Dead_Units' six seed-12345 characterization values were re-baselined (the
  probe_a.dead[3] checks are unchanged). drake178's Kill_Unit (Hero_Slot never cleared) and Generate_Mercenaries (gold test before charismatic) BUGs confirmed and
  tagged OGBUG. 19 register annotations, 38 alias lines removed.
- **Input.c (+ Mouse.c, Input.h), done 2026-12-05:** 0 open comment markers in Input.c / Input.h. The click recorder rebuilt from the asm (`REBUG`, all OGBUG dead code,
  no asm caller): s35p41-p48 in Mouse.c (Clear_Click_Buffer, Rewind_Click_Playback, Activate_Click_Buffer, End_Click_Buffer, Find_Click_Buffer_End, Click_Buffer_Active,
  Record_Click, Play_Click) and s36p02-p07 in Input.c (Start_Click_Recording, Start_Click_Playback, Stop_Click_Buffer, Allocate_Click_Buffer, Load_Click_File,
  Save_Click_File); no MoO2 counterparts, so descriptive names. dseg:8240-8248 / 8292 / 8294 declared in Fields.c. New OGBUG: End_Click_Buffer writes its end marker at
  half the record offset. REBUGs: Draw_Input_Box_Popup's I-beam colours are copied to and read from `ibeam_color_array[1]` (asm +1), Init_Mouse_Keyboard's
  `_global_esc = ST_FALSE` has no asm counterpart. s_HELP_FIELD renamed s_HELP_ENTRY (the asm's name; 80 refs, 5 files + Rasm-Accessor-Macros.md). Mouse.c: WTF and
  `_mouse_list_arrow` TODO answered, 12 alias lines removed. Mouse.c / Mouse.h: 0 open. Fields.h (4 open) not done yet.
- **UnitView.c / NEXTTURN.c, done 2026-12-05:** 0 open comment markers. REBUG in Kill_Unit() (CITYCALC.c): a hero killed normally gets `Level = -(Level + 1)` in its
  s_HERO record (asm: inc ax / neg ax), marking it dead with its level kept; ReMoM stored the plain level, the dismissed-hero value, so dead heroes looked hireable.
  This answers NEXTTURN's two hero-level DEDUs (negative = dead, -20 = taken or gone). New OGBUGs: the Endurance and Merging item texts name spells that do not exist;
  Determine_Offer tests gold before the charismatic half price. Checked faithful: scout_rank indexed by Sight; `unit_type > ut_Trireme` in AI_Kill_Lame_Units (harmless).
  Header BUGs pointed at their body OGBUGs (invisibility, building messages, UNIT_GetDependants). 67 register annotations, 38 alias lines removed, 26 `/* CLAUDE: ` fixed.
  DeMoM: 47/47 (one run had DeMoM_L61_Compare fail; it passed alone and in a full rerun on the same binary).
- **REPORT.c / ItemScrn.c, done 2026-12-05:** 0 open comment markers. drake178's "element size should be 14" (MSG_CityLost_Names) is wrong: 20-byte names, written and read
  at 20 (asm imul 20), 14 of them fit. ItemScrn: Move_Item's two can_equip paths differ (occupied slot also matches the held item's type); the slot test before
  Check_Wont_Drown is needed (placing vs swapping); the window field is a click sink by design (first-added field wins in Scan_Field()). The item-slot magic numbers
  in Item_Window_Picture_Coords stay an open style task. 21 register annotations, 1 alias line removed, 6 `/* CLAUDE: ` fixed.
- **MOM_DAT.c / MOM_DAT.h / MOX_DEF.h, done 2026-12-05:** 0 open comment markers. Answered: scratch_bitmap_seg is only ever a bitmap; `_unit` is the active unit;
  som_research_cost is per wizard and changes (-3000 for 11 books in a realm, minus half of each spell gained); the _ai_targets_* arrays are separate in the dseg;
  the AI-target WTF quoted an old test (the live one in AIMOVE.c gives us_Move only to free-roaming stacks). `sold_building` renamed `just_sold_building` (the TODO's
  own name; 14 refs, plus the gd_city_fields.h dump name, tests/golden_worldgen_seed12345.txt and STU-Debug-GameData.md; assets/SAVE9.txt left as a sample).
  Organisation / platform TODOs (MSG module, VGAFILEH, file_animation_header, spells_list shape) noted as open tasks. 108 alias lines removed.
- **HIRE.c / Terrain.c, done 2026-12-05:** 0 open comment markers. REBUG in Hire_Merc_Popup: the asm's Near_Allocate_Undo() after Release_Block() was a TODO; ported,
  with drake178's "undoes an allocation it never marks" and the stray _screen_seg argument tagged OGBUG. The prisoner-eviction BUG is only partly right (any hero not
  summoned lands on the fortress square). Square_Is_Sailable's "only checks tt_AnimOcean" was stale: sailable ranges listed. Still open, noted: what
  Square_Terrain_Cost's values measure (dead code) and terrain special 0x20 (unused in ReMoM). 17 register annotations, 24 alias lines removed.
- **LOADER.c / LoadScr.c / FLIC_Draw.c, done 2026-12-05:** 0 open comment markers. REBUG in Units_Upkeeps: the loop ran to NUM_UNIT_TYPES and rewrote the
  mana upkeep of 30 summoned types (e.g. type 164 from 30 to 18); the asm stops at spell 201's unit_type (154) and truncates (`cwd / idiv`). REBUG in
  Patch_Units_Upkeep_And_Sound: `((cost - 1) / 50) + 1` as in the asm (`dec ax / idiv / inc al`). OGBUG: the 485-paragraph spell_data_table block is lost to
  Load_SPELLDAT(). Load_Screen's quit path calls s001p16_empty_function (REBUG, was a TODO naming s01p15); IsPassableTower() is passed a third argument (OGBUG).
  Clear_Bitmap_Region REBUGs: `x2 >= 0` / `y2 >= 0`, and a region off the picture clears the whole picture (Clear_Memory_Far). Remap_Draw_Picture_ASM remaps
  from 232, not 233 (REBUG). 21 alias lines and 38 register annotations removed.
- **City_ovr55.c / CITYSCAP.c / Spells129.c / MainMenu.c / Init.c / LBX_Load.c, done 2026-12-05:** 0 open comment markers. REBUGs: LBX_Load_Library_Data's
  record-size and record-count checks call Error_Handler() as in the asm (they were empty TODOs); MainMenu's dseg:206C frame counter (main_menu_frame_count) is
  zeroed and counted as in the asm. OGBUGs: the outpost cityscape's four enchantment masks (CITYSCAP.LBX 86, 87, 88, 90) are 1x1 placeholders; Outpost_Cityscape's
  seed save/restore is redundant. Not bugs: Cast_Chaos_Channels' pick loop, City_Building_Can_Be_Sold's boolean, the population row's 9-wide fields (faithful).
  Answered: negative bldg_type_idx = "can no longer produce"; the `- 3` in Cityscape_Add_Bldg_To_Fields_Array is the three rectangles per building.
- **AdvsrScr.c / ArmyList.c / ItemMake.c / Spells133.c / UNITSTK.c / UnitMove.c / WZD_o059.c, done 2026-12-05:** 0 open comment markers. REBUGs (calls left as
  TODOs): TaxCollector_Window's Set_TaxCollector_Window_Help_List() and All_City_Calculations(); ArmyList_Screen's o062p01_empty_function() and its two
  dseg:C0CE / C0D0 stores (declared, OGBUG unused). OGBUGs: Wall_Rise marks the four centre wall sections; Build_RoadBuilder_Stack ignores Non-Corporeal;
  Init_MovePathMap fills 10080 bytes for a 2400-byte map (in bounds). Faithful: Status_Screen's auto function (stub076:62), the vortex step test (sum of
  abs), Next_Unit_Nearest_Available reselecting a waiting unit. Check_Stack_Plane_Shift's TODOs were in the old, commented-out copy; the live code has the calls.
- **AIDUDES.c / ALLOC.c / CMBTAI.c / MagicScr.c / Roads.c / Settings.c / Spells128.c / WZD_o143.c / LOADSAVE.c / MOX_BASE.h / Timer.c, done 2026-12-05:** notes
  only, no code change. OGBUGs: the cancel-enchantment prompt ends in "." (WIZARDS.EXE bytes); the alchemy popup labels mana "PP"; Draw_Road_Building_Window's first
  font colours are never used. Answered: Do_Auto_Unit_Turn makes both moves after a stomp; the 1600-word land lists; the 26 / 14 / 14 name lengths; Roads' cur_x 29
  is the square before the seam. drake178's volcano BUGs are Generate_Ore's existing OGBUG.
- **AIBUILD.c / AIDATA.c / CMBMAGIC.c / CONQUEST.c / CityList.c / CityScr.c / EVENTS.c / Explore.c / INITGAME.c / INTRO.c / ItemView.c / LVLMAKE.c / ProdScr.c /
  SBookScr.c / SPLMASTR.c / Spellbook.c / Spells130.c / Spells131.c / Spells137.c / Surveyor.c / UnitList.c / UNITTYPE.h, done 2026-12-05:** REBUGs: Cast_Transmute
  had a spell_animations test the asm does not have and animated the wrong spell (asm: spl_Transmute); LVLMAKE's Stop_All_Sounds() call was left as a TODO. OGBUGs:
  the AI fortress plane test (AIDATA), Evil Omens (SPLMASTR), the redundant SBookScr work, ItemView's duplicate. The rest are notes answering or closing the markers.
  Standard cleanup also run on SETTLE.c and Spells130.c. Follow-up: REBUG in Hero_LevelUp_Popup (LVLMAKE.c), the `_help_entries[itr].help_idx` store was a TODO.
- **MoX: GENDRAW.c / Allocate.c / EXIT.c / GFILE.c / Graphics.c / Help.c / Keyboard.c / MOM_DEF.h / MOX_BITS.h / MOX_SET.h / MOX_TYPE.h / Util.c / Video.c /
  Video2.c / angle.c, done 2026-12-05:** REBUG in Selection_Box: the up / down arrow buttons of a multi-page list were never ported (only the asm was there as
  comments), so a long list could not scroll. drake178's BUG on them confirmed as an OGBUG: their pictures sit in `_screen_seg`, which Restore_ScreenSeg()
  overwrites before the return, while the fields live on until the caller's Clear_Fields(). angle.c: MoM's Get_Base_Angle compares with 603 (`cmp bx, 603`). The
  rest are notes (open platform / style tasks, Copy_On_To_Off_NM is the no-mouse half of the YM / NM pair).
- **paragrph.c / Fields.h / identifier pass, done 2026-12-06:** s19p14 reconstructed as Allocate_Paragraph_Lines() (`REBUG`): it sets `paragraph_lines_allocated`
  (dseg:7840, OGBUG dead store, written once and never read) and allocates the four `paragraph_line_*` tables, 8 paragraphs each; ReMoM had them as static
  `int16_t[64]`, the asm keeps far pointers. Load_Font_File's call to it ported. Fields.h: the inline drake178 aliases on `e_Field_Type` removed; `fill_color` stays a
  word (asm stores it whole); `auto_function_delay` stays public (Input.c reads it). Stale `__WIP` / `__STUB` names renamed in asm quotes, XREFs and the
  commented-out DIPLOMAC.h prototypes (o85p10 is Declare_Peace, o86p03 Diplomacy_Proposal_Response); "was X" old-name lines dropped. Four map tests renamed after the
  function they test: test_Init_Landmasses, test_Translate_Heightmap_To_Base_Terrain_Types, test_Extend_Islands, test_Build_Landmass. tools/marker_scan.py now
  reads untracked files and skips deleted ones. Left on purpose: commented-out originals above REBUGs, two asm file paths, `struct s_WTF`, CMBTAI's "(WIP)" comment.

## Decisions (2026-11-26)

- **D1 — debug scaffolding: done by the user.** The extra `// TODO  DLOG(...)` lines are gone; none is left in game code (2026-12-06).
- **D2 — old names: update them.** ReMoM's names are used everywhere, asm-quote comments included; the IDA database is updated from ReMoM's names. drake178 alias lines
  (`// drake178: Old_Name()`) are removed, not renamed (decided 2026-11-29): his names can be recovered from his IDA databases, and the cross-game names live in Piethawn's function
  mesh. They are no longer in the code: the reference-comment cleanup (`tools/cleanup_reference_comments.py` plus a hand pass) removed them on main on 2026-12-06 (AGENTS.md,
  *Reference comments are not kept in the code*).
- **D3 — never-written stubs: reconstruct them.** On checking, all six already exist under new names, so there is nothing to reconstruct (see [Progress](#progress)).

## Re-running the scan

```bash
cd /c/STU/devel/ReMoM
python3 tools/marker_scan.py
```

See [Marker-Scan.md](../@Devel/Marker-Scan.md) for what it writes.
