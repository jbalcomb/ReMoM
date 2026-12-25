/*
    MAGIC.EXE
        ovr057
    WIZARDS.EXE
        ovr152
*/

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/EMS/EMS.h"  /* Open_EMM_Handle() */
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/random.h"   /* g_random_call_count for CALL_TRACE */

#include "../../STU/src/STU_LOG.h"  /* CALL_TRACE */

#include "../../ext/stu_compat.h"  /* CLAUDE 2026-06-24: snprintf in the [connectivity_grids] byte-dump (via transitive <stdio.h>) */

#include "Combat.h"

#include <stdio.h>
#include <stdlib.h> /* malloc() */
#include <string.h> /* memset() */  /* CLAUDE: Clear_World_Maps_Overrun() */



// WZD dseg:7056                                                 BEGIN:  ovr152 - Initialized Data

// WZD dseg:7056
char EmmHndlNm_FIGUREX[] = "FIGUREX";
// WZD dseg:705E
char EmmHndlNm_TILEXXX[] = "TILEXXX";
// WZD dseg:7066
char EmmHndlNm_CONTXXX[] = "CONTXXX";

// WZD dseg:7066                                                 END:  ovr152 - Initialized Data



// MGC o057p01
// WZD o152p01
/*
    MoO2  Module: allocate
*/
// Allocate_Data_Space()
void Allocate_Data_Space(int16_t gfx_buff_nparas)
{
    TRACE_ENTER();

    EmmHndl_FIGUREX = Open_EMM_Handle(28, EmmHndlNm_FIGUREX, 1);
    EmmHndl_TILEXXX = Open_EMM_Handle(3, EmmHndlNm_TILEXXX, 1);

    // MGC: 6100
    // WZD: 4600
    // 4600 * 16 = 73600 bytes
    //  515 * 16 = 8240 bytes
    // 73600 + 8240 = 81840 bytes
    tmp_World_Data_Paras = 3519;

    _screen_seg = Allocate_Space(gfx_buff_nparas + 515);

    // lair_confirm_pict: 41 x 43 = 1763
    // 150 PR  2400 B  ~ 48 x 48 = 2304 B w/ 6 headers ... 50 x 48 = 2400
    scratch_bitmap_seg = malloc(150 * 16);

// World_Data
// ¿ everything from a SAVE_GAM ? also, COMBAT.TMP ? 

    // 635 PR, 10160 B  / 198 = 51.3131 bytes per STATFIG pict?

    g_graphics_cache_seg = Allocate_Space(65535);
    /*
        1024 * 1024 = 1048576
        1048576 / 16 = 65536
        Min EMS is 2700 KB
    */
    // used to load all 198 StatFigs from UNIT1.LBX and UNITS2.LBX 
    // ~ 198 * (18 * 16) = 198 * 288 = 57024 B
    /// lots of XREFs from City, Cmb, SplBk, ...

    // 3519 paragraphs = 16 * 3519 = 56,304 bytes
    World_Data = Allocate_Space(tmp_World_Data_Paras);

    // also used for COMBAT.TMP
    // TODO figure out if/how there is a relationship between this and the check for file size 57764 in Load_Game()

    // should be 100 * 114 = 11400 but, it aint.
    _CITIES = (struct s_CITY*)Allocate_First_Block(World_Data, 714);  // 714 PR, 11424 B

    /*
        ...make a better note somewhere...
        WORLD_OVERFLOW is for where OG-MoM does some bad math on the buffer and crashes - OOB AVRL/AVWL
            e.g.,   Set_Edge_Terrain_Types()

    */
    /* CLAUDE Phase 5a: retired the WORLD_OVERFLOW padding; the static pool makes the OG-faithful OOB read (Set_Edge_Terrain_Types p_world_map[1][40][x]) safe, so size to the exact valid extent - the OOB now lands in the neighbouring pool arena. */
    // _world_maps = (uint8_t *)Allocate_Next_Block(World_Data, ( ((((NUM_PLANES * WORLD_SIZE) + WORLD_OVERFLOW) * sizeof(int16_t)) / SZ_PARAGRAPH_B) + 2) );  // padded (retired)
    _world_maps = (uint8_t *)Allocate_Next_Block(World_Data, ( (((NUM_PLANES * WORLD_SIZE) * sizeof(int16_t)) / SZ_PARAGRAPH_B) + 2) );  // 602 PR, 9632 B
    p_world_map = (int16_t (*)[WORLD_HEIGHT][WORLD_WIDTH])_world_maps;

    connectivity_grid_land = (int8_t *)Allocate_Next_Block(World_Data, 14);  // 14 PR, 224 B
    connectivity_grid_sea = (int8_t *)Allocate_Next_Block(World_Data, 14);  // 14 PR, 224 B
    /* CLAUDE 2026-06-24: trace connectivity_grid_land/2 lifecycle (allocate / calc / load).
       The bytes here immediately follow _world_maps in this allocation arena,
       so they're also the memory Set_Edge_Terrain_Types's OG-faithful OOB south-edge
       reads land on at wp=1 wy=39 → wy+1=40.  Whatever's here at allocate
       determines what those OOB reads return until the calc pass overwrites it.
       Paired with companion logs at MAPGEN.c (after Build_Connectivity_Graphs)
       and LOADSAVE.c (after stu_fread). */
    {
        char row[96 * 5];
        int plane, i, q;
        const unsigned char * tbls[2] = { (const unsigned char *)connectivity_grid_land, (const unsigned char *)connectivity_grid_sea };
        const char *         names[2] = { "connectivity_grid_land", "connectivity_grid_sea" };
        int t;
        LOG_INFO(LOG_CAT_GENERAL,
            "[connectivity_grids] event=allocate  connectivity_grid_land=%p connectivity_grid_sea=%p  size_used=%d bytes each (224 allocated)",
            (void *)connectivity_grid_land, (void *)connectivity_grid_sea, NUM_PLANES * 96);
        for (t = 0; t < 2; t++)
        {
            for (plane = 0; plane < NUM_PLANES; plane++)
            {
                q = 0;
                for (i = 0; i < 96; i++)
                {
                    q += snprintf(row + q, sizeof(row) - q, i ? ",%d" : "%d", (int)tbls[t][(plane * 96) + i]);
                }
                LOG_TRACE(LOG_CAT_GENERAL, "[connectivity_grids] event=allocate table=%s plane=%d bytes=%s", names[t], plane, row);
            }
        }
    }

    _landmasses    = (uint8_t *)Allocate_Next_Block(World_Data, 302);  // 302 PR, 4832 B  ((2 * 60 * 40) / 16)

    /*
        OGBUG: same OOB AVRL/AVWL issue as _world_maps
        Generate_Terrain_Specials() goes as far out as wx=63,wy=45,p=1,offset = 5163; 2400 + 2400 + 363; 363 / 16 = 22.6875
    */
    /* CLAUDE Phase 5a: retired the WORLD_OVERFLOW padding (Generate_Terrain_Specials OOB is now pool-safe). */
    // _map_square_terrain_specials = (uint8_t *)Allocate_Next_Block(World_Data, ((((NUM_PLANES * WORLD_SIZE) + WORLD_OVERFLOW) * sizeof(uint8_t)) / SZ_PARAGRAPH_B) + 2);   // padded (retired)
    _map_square_terrain_specials = (uint8_t *)Allocate_Next_Block(World_Data, (((NUM_PLANES * WORLD_SIZE) * sizeof(uint8_t)) / SZ_PARAGRAPH_B) + 2);   // 302 PR, 4832 B

    /*
        OGBUG: same OOB AVRL/AVWL issue as _world_maps
        Generate_Roads () ... (60, 40)
    */
    /* CLAUDE Phase 5a: retired the +60+1 over-allocation padding (Generate_Roads wp=1 OOB is now pool-safe). */
    // _map_square_flags = (uint8_t *)Allocate_Next_Block(World_Data, ((((NUM_PLANES * WORLD_SIZE) + 60 + 1) * sizeof(uint8_t)) / SZ_PARAGRAPH_B) + 2);   // padded (retired)
    _map_square_flags = (uint8_t *)Allocate_Next_Block(World_Data, (((NUM_PLANES * WORLD_SIZE) * sizeof(uint8_t)) / SZ_PARAGRAPH_B) + 2);   // 302 PR, 4832 B

    _square_explored  = (uint8_t *)Allocate_Next_Block(World_Data, (((NUM_PLANES * WORLD_SIZE) * sizeof(uint8_t)) / SZ_PARAGRAPH_B) + 2);   // 302 PR, 4832 B


    square_scouted_p0 = (uint8_t *)Allocate_Next_Block(World_Data, 19);    // 19 PR, 304 B  ¿ (((2400 / 8) + 1) + 1) / 16) ?
    square_scouted_p1 = (uint8_t *)Allocate_Next_Block(World_Data, 19);    // 19 PR, 304 B

    World_Data_Extra = Allocate_Next_Block(World_Data, Get_Remaining_Block_Space(World_Data) - 1);

/*
929 = (3519 - 714 - 602 - 14 - 14 - 302 - 302 - 302 - 302 - 19 - 19)
2590 = 714 + 602 + 14+14 + 302+302+302+302 + 19+19
929 = (3519 - 2590)

1174 - 929 = 245
     1  Allocate_First_Block()
    10  Allocate_Next_Block()

SA_GET_SIZE(SAMB_head): 3519
SA_GET_USED(SAMB_head): 2345
3519 - 2345 = 1174

BEGIN: Allocate_First_Block( SAMB_head = 000001B4252A35EC, size = 714 )
SA_GET_SIZE(SAMB_head): 3519
SA_GET_USED(SAMB_head): 716

BEGIN: Allocate_Next_Block( SAMB_head = 000001B4252A35EC, size = 602 )
SA_GET_USED(SAMB_head): 716
SA_GET_USED(SAMB_head): 1063

BEGIN: Allocate_Next_Block( SAMB_head = 000001B4252A35EC, size = 14 )
SA_GET_USED(SAMB_head): 1063
SA_GET_USED(SAMB_head): 1078

BEGIN: Allocate_Next_Block( SAMB_head = 000001B4252A35EC, size = 14 )
SA_GET_USED(SAMB_head): 1078
SA_GET_USED(SAMB_head): 1093

BEGIN: Allocate_Next_Block( SAMB_head = 000001B4252A35EC, size = 302 )
SA_GET_USED(SAMB_head): 1093
SA_GET_USED(SAMB_head): 1396

BEGIN: Allocate_Next_Block( SAMB_head = 000001B4252A35EC, size = 302 )
SA_GET_USED(SAMB_head): 1396
SA_GET_USED(SAMB_head): 1699

BEGIN: Allocate_Next_Block( SAMB_head = 000001B4252A35EC, size = 302 )
SA_GET_USED(SAMB_head): 1699
SA_GET_USED(SAMB_head): 2258

BEGIN: Allocate_Next_Block( SAMB_head = 000001B4252A35EC, size = 302 )
SA_GET_USED(SAMB_head): 2258
SA_GET_USED(SAMB_head): 2305

BEGIN: Allocate_Next_Block( SAMB_head = 000001B4252A35EC, size = 19 )
SA_GET_USED(SAMB_head): 2305
SA_GET_USED(SAMB_head): 2325

BEGIN: Allocate_Next_Block( SAMB_head = 000001B4252A35EC, size = 19 )
SA_GET_USED(SAMB_head): 2325
SA_GET_USED(SAMB_head): 2345

BEGIN: Allocate_Next_Block( SAMB_head = 000001B4252A35EC, size = 1174 )
SA_GET_USED(SAMB_head): 2345

*/


/*

only usage of Allocate_First_EMM_Data_Block() / Allocate_Next_EMM_Data_Block()

632 + 1802 + 301 + 301 + 1033 = 4069 * 16 = 65,104  (65536 - 65104 = 432 / 16 = 27)

movepath_cost_map        = Segment_To_Far_Pointer( Allocate_First_EMM_Data_Block( 632 ) );  //  632 PR  10112 B
movement_mode_cost_maps  = Segment_To_Far_Pointer( Allocate_Next_EMM_Data_Block( 1802 ) );  // 1802 PR  28832 B
city_area_shared_bits    = Segment_To_Far_Pointer( Allocate_Next_EMM_Data_Block(  301 ) );  //  301 PR   4816 B
city_area_bits           = Segment_To_Far_Pointer( Allocate_Next_EMM_Data_Block(  301 ) );  //  301 PR   4816 B
_ai_move_path_table      = Segment_To_Far_Pointer( Allocate_Next_EMM_Data_Block( 1033 ) );  // 1033 PR  16528 B

city_area_bits & city_area_shared_bits
¿ ~== _square_explored or square_scouted_p0/p1 ?
301 * 16 = 4816  ¿ 301 would be the byte count needed for one worlds worth of bits, +1 to cover the paragraph boundary, like with square_scouted_p0/p1 ?
60 * 40 = 2400 / 16 = 150 * 2 = 300

in Reset_City_Area_Bitfields()
it loops over 300 for city_area_bits and city_area_shared_bits
so, 300 PRs, + 1 for the SAMB header

*/

    movepath_cost_map = (struct s_MOVE_PATH *)Allocate_Space(632);
    movement_mode_cost_maps = (struct s_MOVE_MODE_COST_MAPS *)Allocate_Space(1802);  // 1802 PR; 28832 B; ~ 2 * 14400; 28800 / 16 = 1800 + 1 + 1

    city_area_shared_bits = (uint8_t *)Allocate_Space(WORLD_MAP_BITFIELD_SIZE + 1);
    city_area_bits = (uint8_t *)Allocate_Space(WORLD_MAP_BITFIELD_SIZE + 1);

    _ai_move_path_table = (struct s_AI_MOVE_PATH *)Allocate_Space(1033);  // 1033 * 16 = 16528 B


    /*
    
    */

    _HEROES2[0] = (struct s_HEROES *)Allocate_Space(28);  // 28 PR, 448 B
    _HEROES2[1] = (struct s_HEROES *)Allocate_Space(27);  // 27 PR, 432 B
    _HEROES2[2] = (struct s_HEROES *)Allocate_Space(27);  // 27 PR, 432 B
    _HEROES2[3] = (struct s_HEROES *)Allocate_Space(27);  // 27 PR, 432 B
    _HEROES2[4] = (struct s_HEROES *)Allocate_Space(27);  // 27 PR, 432 B
    _HEROES2[5] = (struct s_HEROES *)Allocate_Space(27);  // 27 PR, 432 B


    _UNITS = (struct s_UNIT *)Allocate_Space(2028);  // 2028 PR, 32448 B  32 B each, 1014 units max in a save game, but 2028 PR
    // NUM_UNITS 1009  32 * 1009 = 32288 B;  2028 PR would be 32448 B, so maybe the extra 14 units worth of PR is for COMBAT.TMP?
    // / 16 = 2018 PR, + 1 for the SAMB header, + 9 for COMBAT.TMP?

    global_battle_unit = (struct s_BATTLE_UNIT *)Allocate_Space(8);  // 8 PR, 128 B

    _NODES = (struct s_NODE *)Allocate_Space(92);  // 92 PR = 1472 B;  actual: 30 * sizeof(struct s_NODE) = 30 * 48 = 1440 B

    _FORTRESSES = (struct s_FORTRESS *)Allocate_Space(3);

    _TOWERS = (struct s_TOWER *)Allocate_Space(3);  // 3 PR, 48 B

    _LAIRS = (struct s_LAIR *)Allocate_Space(351);  // 351 PR, 5616 B

    events_table = (struct s_EVENT_DATA *)Allocate_Space(7);  // 7 PR, 112 B

    hero_names_table = (struct s_INACTV_HERO *)Allocate_Space(37);  // 37 PR, 592 B  ... ~ (36) 16-byte structs

    _ITEMS = (struct s_ITEM *)Allocate_Space(433);  // 433 PR, 6928 B;  SAVE.GAM: 138 * 50 = 6900  ... 1 + ((138 * 50) + (SZ_PARAGRAPH - 1))

    _prefab_item_table = Allocate_Space(17);  // 17 PR, 272 B
    
    spell_data_table = (struct s_SPELL_DATA *)Allocate_Space(485);  // 485 PR, 7760 B; actual: 215 * 36 = 7740

    UnitDraw_WorkArea = Allocate_Space(60);  // 60 PR, 960 B
    
    SND_Music_Segment = Allocate_Space(350);  // 350 PR, 5600 B

    /* OGBUG  (quirk) the 14 AI per-plane tables below are pointed into the neutral player's spells_list (_players[NEUTRAL_PLAYER_IDX] + 0x264, 240 bytes): they are written to and read from SAVEn.GAM with the 6 wizard records (Save_Game writes 6 x 1224 bytes of _players), and anything that reads _players[NEUTRAL_PLAYER_IDX].spells_list reads AI table bytes */
    _ai_landmass_war_targets[0]               = (
 (int16_t *) ( (uint8_t *) ( (void *) (&_players[5].spells_list[0]) ) + (0x17E8 - 0x17E8) ) );  // 12 bytes  (+0x00 bytes; uint8* base so the int16* cast doesn't double the offset)
    _ai_landmass_war_targets[1]               = ( (int16_t *) ( (uint8_t *) ( (void *) (&_players[5].spells_list[0]) ) + (0x17F4 - 0x17E8) ) );  // 12 bytes  (+0x0C bytes)
    _ai_reevaluate_continents_countdown       = ( (int16_t *) ( (uint8_t *) ( (void *) (&_players[5].spells_list[0]) ) + (0x1800 - 0x17E8) ) );  // 16 bytes  (+0x18 bytes)
    Wiz5_Spell_28h                            = ( (uint8_t *) (               (void *) (&_players[5].spells_list[0]) ) + (0x1810 - 0x17E8)   );  // 20 bytes
    Wiz5_Spell_3Ch                            = ( (uint8_t *) (               (void *) (&_players[5].spells_list[0]) ) + (0x1824 - 0x17E8)   );  // 20 bytes
    Wiz5_Spell_50h                            = ( (uint8_t *) (               (void *) (&_players[5].spells_list[0]) ) + (0x1838 - 0x17E8)   );  // 20 bytes
    Wiz5_Spell_64h                            = ( (uint8_t *) (               (void *) (&_players[5].spells_list[0]) ) + (0x184C - 0x17E8)   );  // 20 bytes
    _ai_landmass_settler_targets[0]           = ( (int16_t *) ( (uint8_t *) ( (void *) (&_players[5].spells_list[0]) ) + (0x1860 - 0x17E8) ) );  // 20 bytes  (uint8* base so the int16* cast doesn't double the offset)
    _ai_landmass_settler_targets[1]           = ( (int16_t *) ( (uint8_t *) ( (void *) (&_players[5].spells_list[0]) ) + (0x1874 - 0x17E8) ) );  // 20 bytes  (uint8* base so the int16* cast doesn't double the offset)
    _ai_landmass_settler_targets_wx_array[0]  = ( (int16_t *) ( (uint8_t *) ( (void *) (&_players[5].spells_list[0]) ) + (0x1888 - 0x17E8) ) );  // 20 bytes  (uint8* base so the int16* cast doesn't double the offset)
    _ai_landmass_settler_targets_wx_array[1]  = ( (int16_t *) ( (uint8_t *) ( (void *) (&_players[5].spells_list[0]) ) + (0x189C - 0x17E8) ) );  // 20 bytes  (uint8* base so the int16* cast doesn't double the offset)
    _ai_landmass_settler_targets_wy_array[0]  = ( (int16_t *) ( (uint8_t *) ( (void *) (&_players[5].spells_list[0]) ) + (0x18B0 - 0x17E8) ) );  // 12 bytes  (uint8* base so the int16* cast doesn't double the offset)
    _ai_landmass_settler_targets_wy_array[1]  = ( (int16_t *) ( (uint8_t *) ( (void *) (&_players[5].spells_list[0]) ) + (0x18BC - 0x17E8) ) );  // 12 bytes  (uint8* base so the int16* cast doesn't double the offset)
    _ai_reevaluate_summoning_circle_countdown = ( (int16_t *) ( (uint8_t *) ( (void *) (&_players[5].spells_list[0]) ) + (0x18C8 - 0x17E8) ) );  // 16 bytes  (+0xE0 = &spells_list[224] = _players[5]+0x344 OG)

    EmmHndl_CONTXXX = Open_EMM_Handle(4, EmmHndlNm_CONTXXX, 1);   //  4 * 16384 EMM Page Size = 65536 B / 16 = 4096 PR

    TRACE_EXIT();
}


/*
    HACK  The words past _world_maps, as a fresh OG process has them.  ReMoM only, no counterpart in the asm.
    Decided 2026-12-23; the decision and the evidence are in doc/@AI_Plans/PLAN-Static-Pool-Allocator.md, "Phase 6".

    Animate_Oceans() (its OGBUG `<=` loops) reads, and may write, the 61 int16 past the end of _world_maps, Myrror's row 40;
    Generate_Terrain_Specials() and Simtex_Autotiling() read some of them earlier in the New Game.  In the OG those 122 bytes are
    the last 32 bytes of _world_maps' own block, which nothing uses, then the 16-byte header of connectivity_grid_land's block,
    then the first 74 bytes of connectivity_grid_land.  ReMoM has the same layout and writes the same header words (the two
    memory signatures, the size and the used count).  In OG-MoM under DOSBox everything else there reads 0 when the New Game
    starts: it is memory MAGIC.EXE has not written yet, captured at allocation, Generate_Terrain_Specials(), Simtex_Autotiling()
    and Animate_Oceans() in four runs with three seeds.  Build_Connectivity_Graphs() then fills connectivity_grid_land, and ReMoM
    fills it with the same values.  ReMoM's unused words and header words 0, 1, 6 and 7 read 0xCCCC instead: the pool's sentinel
    fill, and Allocate_Next_Block()'s 0xCCCC fill of a new header (which the asm does not have).  0 is tte_Ocean, so the OG
    draws a Random(5) in Animate_Oceans() for each of those 20 words and ReMoM did not, and every random number after it
    differed (OG 1776 draws there, ReMoM 1755).  Since Phase 7 the pool and the headers hold 0 there by default too, and
    0xCCCC only with poison mode on (MoX/src/Allocate_Pool.h).

    This writes 0 to the 122 bytes, except the four header words that both write.  It does not copy OG's captured bytes:
    the connectivity grid at Animate_Oceans() is game state that ReMoM computes itself, and a copy of one seed's grid would
    be wrong for every other seed.  It runs at the start of every New Game, because the OG starts each game in a fresh process:
    Animate_Oceans() writes tte_OceanAnim into some of these words, and a second game in the same ReMoM process must not see
    the first game's.  It writes them in poison mode too: this read of never-written memory is known and matches the OG, so a
    poison-mode run keeps the OG result and the DeMoM_Pool_Poison_* tests report only the reads nobody has looked at.
*/
void Clear_World_Maps_Overrun(void)
{
    uint8_t * overrun = NULL;      /* the first byte past p_world_map[MYRROR_PLANE][WORLD_HEIGHT - 1][WORLD_WIDTH - 1] */
    uint8_t * next_header = NULL;  /* the header of connectivity_grid_land's block */
    int16_t overrun_bytes = 0;     /* Myrror's row 40, as Animate_Oceans() reads it: WORLD_WIDTH + 1 squares */

    overrun = (_world_maps + (NUM_PLANES * WORLD_SIZE * sizeof(int16_t)));
    next_header = ((uint8_t *)connectivity_grid_land - SZ_PARAGRAPH_B);
    overrun_bytes = ((WORLD_WIDTH + 1) * sizeof(int16_t));

    if(
        (next_header < overrun) ||
        ((next_header - overrun) > (overrun_bytes - SZ_PARAGRAPH_B)) ||
        (GET_2B_OFS(next_header, SAMB_MEMSIG1) != _SA_MEMSIG1) ||
        (GET_2B_OFS(next_header, SAMB_MEMSIG2) != _SA_MEMSIG2)
    )
    {
        LOG_WARN(LOG_CAT_GENERAL, "[Clear_World_Maps_Overrun] connectivity_grid_land's block does not follow _world_maps (_world_maps=%p, connectivity_grid_land=%p); nothing cleared, so Animate_Oceans() will not match the OG", (void *)_world_maps, (void *)connectivity_grid_land);
        return;
    }

    memset(overrun, 0, (size_t)(next_header - overrun));                                                   /* the unused end of _world_maps' block */
    memset(next_header, 0, SAMB_MEMSIG1);                                                                  /* header words 0 and 1 */
    memset((next_header + SAMB_USED + 2), 0, (size_t)(SZ_PARAGRAPH_B - (SAMB_USED + 2)));                  /* header words 6 and 7 */
    memset(connectivity_grid_land, 0, (size_t)((overrun + overrun_bytes) - (uint8_t *)connectivity_grid_land));  /* the part of connectivity_grid_land in row 40 */

    LOG_TRACE(LOG_CAT_GENERAL, "[Clear_World_Maps_Overrun] cleared the %d bytes past _world_maps, keeping connectivity_grid_land's header at +%d", (int)overrun_bytes, (int)(next_header - overrun));
}
