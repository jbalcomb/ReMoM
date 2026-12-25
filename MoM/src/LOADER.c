
#pragma warning(disable: 4068)

#include "LOADER.h"

#include "CityScr.h"
#include "Combat.h"
#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/EMS/EMS.h"  /* Load_LBX_Into_EMM() */
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/MOX_SND.h"

#include "CITYSCAP.h"
#include "MGC_DATA.h"
#include "MainMenu.h"
#include "MainScr.h"
#include "MainScr_Maps.h"
#include "Settings.h"
#include "Spellbook.h"
#include "UNITTYPE.h"
#include "../../STU/src/STU_LOG.h"
#include "../../MoX/src/random.h"  /* g_random_call_count for CALL_TRACE */



// MGC 31D1:27FF                                                 BEGIN: seg001 - Initialized Data  (main)

// MGC 31D1:27FF 43 4F 4E 46 49 47 2E 4D 4F 4D 00                str_CONFIG_MOM db 'CONFIG.MOM',0        ; DATA XREF: main+12o ...
// MGC 31D1:280A 52 75 6E 20 49 4E 53 54 41 4C 4C 20 74 6F 20 63+str_CONFIG_MOM_ERROR db 'Run INSTALL to configure MASTER OF MAGIC.',0Ah
// MGC 31D1:280A 6F 6E 66 69 67 75 72 65 20 4D 41 53 54 45 52 20+                                        ; DATA XREF: main+21o ...
// MGC 31D1:280A 4F 46 20 4D 41 47 49 43 2E 0A 0A 00             db 0Ah,0
// MGC 31D1:2836 72 62 00                                        str_RB db 'rb',0                        ; DATA XREF: main:@@Found_ConfigMomo ...
// MGC 31D1:2836                                                                                         ; "read binary" open mode constant
// MGC 31D1:2839 49 6E 69 74 69 61 6C 69 7A 69 6E 67 20 52 6F 6C+cnst_MIDI_Init db 'Initializing Roland Drivers...$',0
// MGC 31D1:2839 61 6E 64 20 44 72 69 76 65 72 73 2E 2E 2E 24 00                                         ; DATA XREF: main:@@WaitRolandDrvInito
// MGC 31D1:2859 53 41 56 45 00                                  SAVE_NAME db 'SAVE',0                   ; DATA XREF: main+1D9o ...
// MGC 31D1:285E 2E 47 41 4D 00                                  SAVE_EXT db '.GAM',0                    ; DATA XREF: main+1F7o ...
// MGC 31D1:2863 4D 41 47 49 43 2E 53 45 54 00                   str_MAGIC_SET db 'MAGIC.SET',0          ; DATA XREF: main+241o
// MGC 31D1:286D 77 62 00                                        str_WB db 'wb',0                        ; DATA XREF: main+23Do
// MGC 31D1:286D                                                                                         ; "write binary" open mode constant
// MGC 31D1:2870 46 4F 4E 54 53 2E 4C 42 58 00                   fonts_lbx_file__main db 'FONTS.LBX',0   ; DATA XREF: main+2AFo
// MGC 31D1:287A 6D 75 73 69 63 00                               music_lbx__main db 'music',0            ; DATA XREF: main+385o
// MGC 31D1:2880 54 68 61 6E 6B 20 79 6F 75 20 66 6F 72 20 70 6C+str_quit_message__main db 'Thank you for playing Master of Magic!',0
// MGC 31D1:2880 61 79 69 6E 67 20 4D 61 73 74 65 72 20 6F 66 20+                                        ; DATA XREF: Main_Menu_Screen_Control+D1o
// MGC 31D1:28A7                                                 BEGIN: Load_Magic_Pictures()
// MGC 31D1:28A7
char mainscr_lbx_file__MGC_s001[] = "MAINSCRN";
// MGC 31D1:28AE 4E 00                                           hotkey_N db 'N',0                       ; DATA XREF: Main_Menu_Screen+344o
// MGC 31D1:28AE                                                                                         ; part of "MAINSCRN", just compiler saving a byte
// MGC 31D1:28B0
char vortex_lbx_file__MGC_s001[] = "VORTEX";
// MGC 31D1:28B7
char wizards_lbx_file__MGC_s001[] = "WIZARDS";
// MGC 31D1:28B7                                                                                         ; DATA XREF: Load_Magic_Pictures+8Bo ...
// MGC 31D1:28BF 53 50 45 4C 4C 44 41 54 00                      spelldat_lbx_file__MGC_s001 db 'SPELLDAT',0
// MGC 31D1:28BF                                                                                         ; DATA XREF: Load_Magic_Pictures+B3o ...
// MGC 31D1:28BF                                                 END: Load_Magic_Pictures()
// MGC 31D1:28C8 43 00                                           hotkey_C db 'C',0                       ; DATA XREF: Main_Menu_Screen+30Bo
// MGC 31D1:28CA 4C 00                                           hotkey_L db 'L',0                       ; DATA XREF: Main_Menu_Screen+32Bo
// MGC 31D1:28CC 48 00                                           hotkey_H db 'H',0                       ; DATA XREF: Main_Menu_Screen+356o
// MGC 31D1:28CE 51 00                                           hotkey_Q db 'Q',0                       ; DATA XREF: Main_Menu_Screen+368o
// MGC 31D1:28D0 1B 00                                           hotkey_ESC db 1Bh,0                     ; DATA XREF: Main_Menu_Screen+37Ao
// MGC 31D1:28D2 54 45 52 52 53 54 41 54 00                      terrstat_lbx_file db 'TERRSTAT',0       ; DATA XREF: Load_Terrain_Stats+11o
// MGC 31D1:28DB                                                 ; char cnst_HLPENTRY_File[]
// MGC 31D1:28DB 68 6C 70 65 6E 74 72 79 00                      cnst_HLPENTRY_File db 'hlpentry',0      ; DATA XREF: Set_Main_Menu_Screen_Help_List+16o

// MGC 31D1:28DB                                                 END:  seg001 - Initialized Data




// WZD dseg:291E                            BEGIN: ovr052

// WZD dseg:291E                            Load/Init Main Game

// WZD dseg:291E
char rsc01_MAIN_LBX[] = "MAIN.LBX";
// WZD dseg:2927
char rsc02_BACKGRND_LBX[] = "BACKGRND.LBX";
// WZD dseg:2934
char rsc03_UNITS1_LBX[] = "UNITS1.LBX";
// WZD dseg:293F
char rsc04_UNITS2_LBX[] = "UNITS2.LBX";
// WZD dseg:294A
char rsc05_UNITVIEW_LBX[] = "UNITVIEW.LBX";
// WZD dseg:2957
char rsc06_SPECIAL_LBX[] = "SPECIAL.LBX";
// WZD dseg:2963
char rsc07_SPECIAL2_LBX[] = "SPECIAL2.LBX";
// WZD dseg:2970
char rsc08_ITEMS_LBX[] = "ITEMS.LBX";
// WZD dseg:297A
char rsc09_CHRIVER_LBX[] = "CHRIVER.LBX";
// WZD dseg:2986
char rsc0A_ITEMISC_LBX[] = "ITEMISC.LBX";
// WZD dseg:2992
char rsc0B_CITYSCAP_LBX[] = "CITYSCAP.LBX";
// WZD dseg:299F
char rsc0C_MAPBACK_LBX[] = "MAPBACK.LBX";
// WZD dseg:29AB
char rsc0D_CMBMAGIC_LBX[] = "CMBMAGIC.LBX";
// WZD dseg:29B8
char rsc0E_CMBTCITY_LBX[] = "CMBTCITY.LBX";
// WZD dseg:29C5
char rsc0F_CITYWALL_LBX[] = "CITYWALL.LBX";

// dseg:29D2                                Init_Terrain()

// WZD dseg:29D2
char terrain_lbx_file[] = "TERRAIN.LBX";

// WZD dseg:29DE
// MGC dseg:28D2 54 45 52 52 53 54 41 54 00                      g_LbxNm_TERRSTAT db 'TERRSTAT',0        ; DATA XREF: Load_Terrain_Stats+11^o
// 31D1:28D2 54 45 52 52 53 54 41 54 00                      terrstat_lbx_file db 'TERRSTAT',0       ; DATA XREF: Load_Terrain_Stats+11o
//  Load_Terrain_Stats+11 mov     ax, offset g_LbxNm_TERRSTAT     ; "TERRSTAT"
char terrstat_lbx_file[] = "TERRSTAT";

// 31D1:28DB 68 6C 70 65 6E 74 72 79 00                      cnst_HLPENTRY_File db 'hlpentry',0      ; DATA XREF: Set_Main_Menu_Screen_Help_List+16o

// WZD dseg:29E7
char mapback_lbx_file[] = "MAPBACK";

// WZD dseg:29EF                            Menu_Screen_Load_Pictures()

// WZD dseg:29EF
char main_lbx_file[] = "MAIN";

// WZD dseg:29F4
char backgrnd_lbx_file[] = "BACKGRND";

// WZD dseg:29FD
char soundfx_lbx_file__ovr052[] = "SOUNDFX";

// WZD dseg:2A05
// MGC dseg:28BF 53 50 45 4C 4C 44 41 54 00                      g_LbxNm_SPELLDAT db 'SPELLDAT',0        ; DATA XREF: Load_Magic_Pictures+B3^o ...
//  Load_Magic_Pictures+B3 mov     ax, offset g_LbxNm_SPELLDAT     ; "SPELLDAT"
//  Load_Spell_Data+11      mov     ax, offset g_LbxNm_SPELLDAT     ; "SPELLDAT"
char spelldat_lbx_file[] = "SPELLDAT.LBX";

// WZD dseg:2A12
char builddat_lbx_file[] = "BUILDDAT.LBX";

// WZD dseg:2A1F
char units1_lbx_file[] = "UNITS1";

// WZD dseg:2A26
char units2_lbx_file[] = "UNITS2";

// WZD dseg:2A2D
char cmbmagic_lbx_file__ovr052[] = "CMBMAGIC";

// WZD dseg:2A36
char cmbtcity_lbx_file__ovr052[] = "CMBTCITY";

// WZD dseg:2A3F
char chriver_lbx_file__ovr052[] = "CHRIVER";

// WZD dseg:2A47
char citywall_lbx_file__ovr052[] = "CITYWALL";

// WZD dseg:2A50
char cityscap_lbx_file[] = "CITYSCAP";

// WZD dseg:2A59
char unitview_lbx_file[] = "UNITVIEW";

// WZD dseg:2A62
char special_lbx_file[] = "SPECIAL";

// WZD dseg:2A6A
char special2_lbx_file[] = "SPECIAL2";

// WZD dseg:2A73
char items_lbx_file[] = "ITEMS";

// WZD dseg:2A79
char itemisc_lbx_file[] = "ITEMISC";

// WZD dseg:2A81
char spellbook_small__lbx_file[] = "special2";

// WZD dseg:2A81                            END: ovr052



/*
    MAGIC.EXE   seg001
*/
// MGC s001p04
/*
    cache MAINSCRN.LBX
    ~ MainMenu_Screen_Load_Pictures()
    cache WIZARDS.LBX
    ~ Load Wizard Portraits - Magic Screen / New Game Screen
    cache SPELLDAT.LBX
*/
void Load_Magic_Pictures(void)
{
    int16_t itr = 0;
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Load_Magic_Pictures()", __FILE__, __LINE__);
    Load_LBX_Into_Reserved_EMM(mainscr_lbx_file__MGC_s001);
    mainmenu_top = Farload(mainscr_lbx_file__MGC_s001, 0);
    mainmenu_c   = Farload(vortex_lbx_file__MGC_s001, 1);
    mainmenu_h   = Farload(vortex_lbx_file__MGC_s001, 2);
    mainmenu_l   = Farload(vortex_lbx_file__MGC_s001, 5);
    mainmenu_n   = Farload(vortex_lbx_file__MGC_s001, 4);
    mainmenu_q   = Farload(vortex_lbx_file__MGC_s001, 3);
    mainmenu_bot = Farload(mainscr_lbx_file__MGC_s001, 5);
    Load_LBX_Into_Reserved_EMM(wizards_lbx_file__MGC_s001);
    for(itr = 0; itr < 14; itr++)
    {
        wizard_portrait_segs[itr] = Farload(wizards_lbx_file__MGC_s001, itr);
    }
    Load_LBX_Into_Reserved_EMM(spelldat_lbx_file);
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Load_Magic_Pictures()", __FILE__, __LINE__);
}



/*
    WIZARDS.EXE ovr052
*/

// WZD o052p01
void Load_Pictures(void)
{
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Load_Pictures()", __FILE__, __LINE__);
    Load_Game_Settings();
    Load_LBX_Into_Reserved_EMM(rsc01_MAIN_LBX);
    Load_LBX_Into_Reserved_EMM(rsc02_BACKGRND_LBX);
    Load_LBX_Into_Reserved_EMM(rsc03_UNITS1_LBX);
    Load_LBX_Into_Reserved_EMM(rsc04_UNITS2_LBX);
    Load_LBX_Into_Reserved_EMM(rsc05_UNITVIEW_LBX);
    Load_LBX_Into_Reserved_EMM(rsc06_SPECIAL_LBX);
    Load_LBX_Into_Reserved_EMM(rsc07_SPECIAL2_LBX);
    Load_LBX_Into_Reserved_EMM(rsc08_ITEMS_LBX);
    Load_LBX_Into_Reserved_EMM(rsc09_CHRIVER_LBX);
    Load_LBX_Into_Reserved_EMM(rsc0A_ITEMISC_LBX);
    Load_LBX_Into_Reserved_EMM(rsc0B_CITYSCAP_LBX);
    Load_LBX_Into_Reserved_EMM(rsc0C_MAPBACK_LBX);
    Load_LBX_Into_Reserved_EMM(rsc0D_CMBMAGIC_LBX);
    Load_LBX_Into_Reserved_EMM(rsc0E_CMBTCITY_LBX);
    Load_LBX_Into_Reserved_EMM(rsc0F_CITYWALL_LBX);
    Init_Terrain();
    o052p04_empty_function();
    Load_Main_Screen_Pictures();
    o052p08_empty_function();
    o052p10_empty_function();
    o052p07_empty_function();
    o052p11_empty_function();
    Load_Combat_Background_Bottom();
    o052p12_empty_function();
    o052p14_empty_function();
    o052p15_empty_function();  /* asm: call o052p15_empty_function, WIZARDS.EXE's empty copy of Load_Terrain_Stats() */
    Load_Spell_Data();  /* OGBUG: Allocate_Data_Space() gives spell_data_table 485 paragraphs, and Load_Spell_Data() replaces the pointer with Farload_Data()'s own block, so the 7760 bytes are never used */
    Load_Building_Data();
    o052p18_empty_function();
    Load_Button_Sounds();
    Init_Unit_Upkeeps();
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Load_Pictures()", __FILE__, __LINE__);
}


/* CLAUDE  L57: the pool never frees; WIZARDS.EXE loaded these once per launch, ReMoM reaches this on every Continue/Load */
int16_t g_wzd_resources_loaded = ST_FALSE;

void Load_WZD_Resources_Once(void)
{
    int16_t itr = 0;

    if(g_wzd_resources_loaded == ST_FALSE)
    {
        /* HACK */  /* the WIZARDS.EXE launch: its _main sets EMM_Pages_Reserved to 158, and its Init_EMS() takes the handles MAGIC.EXE left open over as not reserved */
        EMM_Pages_Reserved = 158;
        for(itr = 0; itr < EMM_Open_Handles; itr++) { EMM_Table[itr].reserved = 0; }
        Load_Pictures();
        g_wzd_resources_loaded = ST_TRUE;
    }
}


// WZD o052p02
/*
    UNIT_Upkeep_Reset()
    XREF:
        NX_j_UNIT_Upkeep_Reset()
        Load_Pictures()

*/
void Init_Unit_Upkeeps(void)
{
    int16_t itr = 0;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Init_Unit_Upkeeps()", __FILE__, __LINE__);

    for(itr = 0; itr < spell_data_table[spl_Magic_Spirit].unit_type; itr++)
    {
        if(itr < ut_Trireme) { _unit_type_table[itr].Upkeep = (_unit_type_table[itr].cost / 100); }
        else { _unit_type_table[itr].Upkeep = (_unit_type_table[itr].cost / 50); }
    }

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Init_Unit_Upkeeps()", __FILE__, __LINE__);

}

// WZD o052p03
/*
    All (Movement) Map
        TERRAIN.LBX   Entry 1,2
        TERRSTAT.LBX  Entry 1, Records 1x196
        MAPBACK.LBX   Entries 0-21, 45-93

    Allocate_Space()
        map_square_scratchpad_seg
        node_warp_scratchpad_seg

... Allocate / Load / Init ...
... Terrain / Map Data ...
... Movement / World ...
*/
void Init_Terrain(void)
{
    SAMB_ptr tmp_sa_TBL_Unrest = 0;
    int16_t itr = 0;

    m_terrain_lbx_001 = (uint16_t *)Farload(terrain_lbx_file, 1);

    map_square_scratchpad_seg = Allocate_Space(70);  // 70 PR, 1120 B

    terrain_minimap_colors = Farload(terrain_lbx_file, 2);

    EmmHndl_TERRAIN = Load_LBX_Into_EMM(terrain_lbx_file, ST_TRUE);

    tmp_sa_TBL_Unrest = Farload_Data(terrstat_lbx_file, 1, 0, 1, 196);
    TBL_Unrest[0] = (int8_t *)tmp_sa_TBL_Unrest;
    for(itr = 1; itr < NUM_RACES; itr++)
    {
        TBL_Unrest[itr] = ((int8_t *)TBL_Unrest[(itr - 1)]) + NUM_RACES;
    }

    // MAPBACK.LBX 0 to 13:  "MASK", ..., "MASK"
    for(itr = 1; itr < 15; itr++)
    {
        unexplored_mask_seg[itr] = Farload(rsc0C_MAPBACK_LBX, (itr - 1));
    }

    // MAPBACK.LBX 14 to 19:
    for(itr = 0; itr < 6; itr++)
    {
        _unit_colored_backgrounds_seg[itr] = Farload(mapback_lbx_file, 14 + itr);
    }

    IMG_OVL_Walled_City = Farload(mapback_lbx_file, 20);  // 5 frames
    IMG_OVL_NoWall_City = Farload(mapback_lbx_file, 21);  // 5 frames

    tower_unowned_seg = Farload(mapback_lbx_file, 69);
    tower_owned_seg   = Farload(mapback_lbx_file, 70);

    // MAPBACK.LBX, 071     SITES    mound
    // MAPBACK.LBX, 074     SITES    ruins
    // MAPBACK.LBX, 072     SITES    temple
    // MAPBACK.LBX, 073     SITES    keep
    // MAPBACK.LBX, 071     SITES    mound
    // MAPBACK.LBX, 074     SITES    ruins
    // MAPBACK.LBX, 075     SITES    fallen temple

    IMG_OVL_EZ_Cave  = Farload(mapback_lbx_file, 71);  // ~ lt_Cave
    IMG_OVL_EZ_Dung  = Farload(mapback_lbx_file, 74);  // ~ lt_Dungeon
    IMG_OVL_EZ_ATmpl = Farload(mapback_lbx_file, 72);  // ~ lt_Ancient_Temple
    IMG_OVL_EZ_AKeep = Farload(mapback_lbx_file, 73);  // ~ lt_Keep
    IMG_OVL_EZ_MLair = Farload(mapback_lbx_file, 71);  // ~ lt_Monster_Lair
    IMG_OVL_EZ_Ruins = Farload(mapback_lbx_file, 74);  // ~ lt_Ruins
    IMG_OVL_EZ_FTmpl = Farload(mapback_lbx_file, 75);  // ~ lt_Fallen_Temple

    // MAPBACK.LBX, 078     SITES   coal
    // MAPBACK.LBX, 079     SITES   iron
    // MAPBACK.LBX, 080     SITES   silver
    // MAPBACK.LBX, 081     SITES   gold
    // MAPBACK.LBX, 082     SITES   gems
    // MAPBACK.LBX, 083     SITES   mithril
    // MAPBACK.LBX, 084     SITES   adamantium
    // MAPBACK.LBX, 085     SITES   quork
    // MAPBACK.LBX, 086     SITES   crysx

    for(itr = 1; itr < 10; itr++)
    {
        mineral_site_segs[itr] = Farload(mapback_lbx_file, 77 + itr);
    }

    mud_seg = Farload(mapback_lbx_file, 76);

    IMG_OVL_Corruption = Farload(mapback_lbx_file, 77);

    mine_seg = Farload(mapback_lbx_file, 87);

    lumber_camp_seg = Farload(mapback_lbx_file, 88);

    road_lone_seg = Farload(mapback_lbx_file, 45);  // no connection normal road

    // MAPBACK.LBX 46 to 53:
    for(itr = 0; itr < 8; itr++)
    {
        roads_seg[itr] = Farload(mapback_lbx_file, 46 + itr);  // clockwise 1-connection roads starting up
    }

    eroad_lone_seg = Farload(mapback_lbx_file, 54);  // 6 frames; no connection enchanted road

    // MAPBACK.LBX 55 to 62:
    for(itr = 0; itr < 8; itr++)
    {
        eroads_seg[itr] = Farload(mapback_lbx_file, 55 + itr);  // 6 frames; clockwise 1-connection enchanted roads starting up
    }

    node_warp_scratchpad_seg = Allocate_Space(24);  // saves and manipulates the square graphics for the warp node effect

    // MAPBACK.LBX 63 to 67:
    for(itr = 0; itr < 5; itr++)
    {
        node_auras_seg[itr] = Farload(mapback_lbx_file, 63 + itr);  // 6 frames
    }

    city_work_area_seg = Farload(mapback_lbx_file, 89);

    hunters_lodge_seg = Farload(mapback_lbx_file, 90);

    IMG_OVL_Nightshade = Farload(mapback_lbx_file, 91);
    IMG_OVL_WildGame = Farload(mapback_lbx_file, 92);

    node_warped_seg = Farload(mapback_lbx_file, 93);

}


// WZD o052p04
void o052p04_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}


// WZD o052p05
void Load_Main_Screen_Pictures(void)
{
    int16_t itr = 0;

    LOG_DEBUG(LOG_CAT_LOADER, "DEBUG: [%s, %d]: BEGIN: Load_Main_Screen_Pictures()", __FILE__, __LINE__);
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Load_Main_Screen_Pictures()", __FILE__, __LINE__);
    LOG_TRACE(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Load_Main_Screen_Pictures()", __FILE__, __LINE__);

    main_background_seg = Farload(main_lbx_file,  0);

    main_game_button   = Farload(main_lbx_file, 1);
    main_spells_button = Farload(main_lbx_file, 2);
    main_armies_button = Farload(main_lbx_file, 3);
    main_cities_button = Farload(main_lbx_file, 4);
    main_magic_button  = Farload(main_lbx_file, 5);
    main_info_button   = Farload(main_lbx_file, 6);
    main_plane_button  = Farload(main_lbx_file, 7);

    main_done_button   = Farload(main_lbx_file, 8);
    main_patrol_button = Farload(main_lbx_file, 9);
    main_wait_button   = Farload(main_lbx_file, 10);
    main_build_button  = Farload(main_lbx_file, 11);
    main_purify_button = Farload(main_lbx_file, 42);
    main_meld_button   = Farload(main_lbx_file, 49);

    main_lock_done_button   = Farload(main_lbx_file, 12);
    main_lock_patrol_button = Farload(main_lbx_file, 13);
    main_lock_wait_button   = Farload(main_lbx_file, 14);
    main_lock_build_button  = Farload(main_lbx_file, 15);
    main_lock_purify_button = Farload(main_lbx_file, 43);

    main_white_medal_icon       = Farload(main_lbx_file, 51);
    main_gold_medal_icon        = Farload(main_lbx_file, 52);
    main_red_medal_icon         = Farload(main_lbx_file, 53);
    main_magic_weapon_icon      = Farload(main_lbx_file, 54);
    main_mithril_weapon_icon    = Farload(main_lbx_file, 55);
    main_adamantium_weapon_icon = Farload(main_lbx_file, 56);

    move_sail_icon   = Farload(main_lbx_file, 18);
    move_swim_icon   = Farload(main_lbx_file, 19);
    move_mt_icon     = Farload(main_lbx_file, 20);
    move_forest_icon = Farload(main_lbx_file, 21);
    move_fly_icon    = Farload(main_lbx_file, 22);
    move_path_icon   = Farload(main_lbx_file, 23);
    move_astral_icon = Farload(main_lbx_file, 36);
    move_wind_icon   = Farload(main_lbx_file, 37);
    move_boot_icon   = Farload(main_lbx_file, 38);

    movement_mode_icons[0] = Farload(main_lbx_file, 18);
    movement_mode_icons[1] = Farload(main_lbx_file, 19);
    movement_mode_icons[2] = Farload(main_lbx_file, 20);
    movement_mode_icons[3] = Farload(main_lbx_file, 21);
    movement_mode_icons[4] = Farload(main_lbx_file, 22);
    movement_mode_icons[5] = Farload(main_lbx_file, 23);
    movement_mode_icons[6] = Farload(main_lbx_file, 36);
    movement_mode_icons[7] = Farload(main_lbx_file, 37);
    movement_mode_icons[8] = Farload(main_lbx_file, 38);

    for(itr = 0; itr < 9; itr++)
    {
        unit_backgrounds[itr] = Farload(main_lbx_file, 24 + itr);
    }

    // MAIN.LBX, 058    DESELECT    next turn button..
    // MAIN.LBX, 034    DESELECT    deselect backgrnd
    // MAIN.LBX, 035    DESELECT    next turn backgrnd
    next_turn_button_seg     = Farload(main_lbx_file, 58);
    deselect_background      = Farload(main_lbx_file, 34);
    next_turn_background_seg = Farload(main_lbx_file, 35);

    // MAIN.LBX, 040    MAINCAST    cast background
    // MAIN.LBX, 041    CASTCNCL    cast cancel button
    // MAIN.LBX, 047    C&RBORDR    cast button border
    cast_background    = Farload(main_lbx_file, 40);
    cast_cancel_button = Farload(main_lbx_file, 41);
    cast_button_border = Farload(main_lbx_file, 47);

    // MAIN.LBX, 044    DESELECT    button blockout
    deselect_button_blockout = Farload(main_lbx_file, 44);

    // MAIN.LBX, 045    MAINROAD    road background
    // MAIN.LBX, 046    CASTCNCL    road ok button
    // MAIN.LBX, 048    C&RBORDR    road button border
    road_background    = Farload(main_lbx_file, 45);
    road_ok_button     = Farload(main_lbx_file, 46);
    road_button_border = Farload(main_lbx_file, 48);

    // MAIN.LBX, 057    MAINSRVY    survey backgrnd
    survey_background = Farload(main_lbx_file, 57);

    // BACKGRND.LBX, 04  MAGEVIEW    wizardview backgrn
    mirror_screen_background_seg = Farload(backgrnd_lbx_file, 4);

    // MAIN.LBX, 050    GOTO        goto booty
    goto_booty_icon = Farload(main_lbx_file, 50);

    // MAIN.LBX, 059    LILEVENT    blue
    // MAIN.LBX, 060    LILEVENT    red
    // MAIN.LBX, 061    LILEVENT    grn
    // MAIN.LBX, 062    LILEVENT    bad
    // MAIN.LBX, 063    LILEVENT    good
    // MAIN.LBX, 064    LILEVENT    short
    for(itr = 0; itr < 6; itr++)
    {
        main_lilevent_icons[itr] = Farload(main_lbx_file, (59 + itr));
    }

    LOG_DEBUG(LOG_CAT_LOADER, "DEBUG: [%s, %d]: END: Load_Main_Screen_Pictures()", __FILE__, __LINE__);
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Load_Main_Screen_Pictures()", __FILE__, __LINE__);
    LOG_TRACE(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Load_Main_Screen_Pictures()", __FILE__, __LINE__);

}


// WZD o052p06
/*
    loads all pics for City Screen
    and houses for Outpost Screen
    and confirmation box for Lair
*/
void Reload_City_Screen_Pictures(void)
{
    int16_t itr;

    // BACKGRND.LBX,  6  CITYBACK  city backgrnd
    // BACKGRND.LBX,  7  CITYBUTT  city buy button
    // BACKGRND.LBX,  8  CITYBUTT  city change button
    // BACKGRND.LBX,  9  CITYBUTT  city ok button
    // BACKGRND.LBX, 10  BLDGRASS  newbuildnotifygras
    // BACKGRND.LBX, 11  CITYBLD   reqd city resource
    // BACKGRND.LBX, 12  CITYBLD   full city resource
    // BACKGRND.LBX, 13  CITYBITS  city block out
    // BACKGRND.LBX, 14  CITYBITS  lock city buy
    // BACKGRND.LBX, 15  CITYBUTT  city spell up arro
    // BACKGRND.LBX, 16  CITYBUTT  city spell dn arro

    city_background_seg              = Far_Reload_Next(backgrnd_lbx_file, 6, g_graphics_cache_seg);
    city_buy_button_seg              = Far_Reload_Next(backgrnd_lbx_file, 7, g_graphics_cache_seg);
    city_change_button_seg           = Far_Reload_Next(backgrnd_lbx_file, 8, g_graphics_cache_seg);
    city_ok_button_seg               = Far_Reload_Next(backgrnd_lbx_file, 9, g_graphics_cache_seg);
    city_new_build_notify_grass_seg  = Far_Reload_Next(backgrnd_lbx_file, 10, g_graphics_cache_seg);
    city_reqd_resource_seg           = Far_Reload_Next(backgrnd_lbx_file, 11, g_graphics_cache_seg);
    city_full_resource_seg           = Far_Reload_Next(backgrnd_lbx_file, 12, g_graphics_cache_seg);
    city_block_out_seg               = Far_Reload_Next(backgrnd_lbx_file, 13, g_graphics_cache_seg);
    city_lock_buy_button_seg         = Far_Reload_Next(backgrnd_lbx_file, 14, g_graphics_cache_seg);
    city_spell_up_arrow_button_seg   = Far_Reload_Next(backgrnd_lbx_file, 15, g_graphics_cache_seg);
    city_spell_dn_arrow_button_seg   = Far_Reload_Next(backgrnd_lbx_file, 16, g_graphics_cache_seg);

    // BACKGRND.LBX, 24  REDBUTT  red button
    red_button_seg = Far_Reload_Next(backgrnd_lbx_file, 24, g_graphics_cache_seg);

    // BACKGRND.LBX, 45  CITYICON  worker barbarian
    // BACKGRND.LBX, 46  CITYICON  worker beastman
    // BACKGRND.LBX, 47  CITYICON  worker darkelf
    // BACKGRND.LBX, 48  CITYICON  worker draconian
    // BACKGRND.LBX, 49  CITYICON  worker dwarf
    // BACKGRND.LBX, 50  CITYICON  worker gnoll
    // BACKGRND.LBX, 51  CITYICON  worker halfling
    // BACKGRND.LBX, 52  CITYICON  worker highelf
    // BACKGRND.LBX, 53  CITYICON  worker highmen
    // BACKGRND.LBX, 54  CITYICON  worker klackon
    // BACKGRND.LBX, 55  CITYICON  worker lizardman
    // BACKGRND.LBX, 56  CITYICON  worker nomad
    // BACKGRND.LBX, 57  CITYICON  worker orc
    // BACKGRND.LBX, 58  CITYICON  worker troll

    for(itr = 0; itr < 14; itr++)
    {
        city_worker_icon_seg[itr] = Far_Reload_Next(backgrnd_lbx_file, (45 + itr), g_graphics_cache_seg);
    }

    // BACKGRND.LBX, 59  CITYICON  farmer barbarian
    // BACKGRND.LBX, 60  CITYICON  farmer beastman
    // BACKGRND.LBX, 61  CITYICON  farmer darkelf
    // BACKGRND.LBX, 62  CITYICON  farmer draconian
    // BACKGRND.LBX, 63  CITYICON  farmer dwarf
    // BACKGRND.LBX, 64  CITYICON  farmer gnoll
    // BACKGRND.LBX, 65  CITYICON  farmer halfling
    // BACKGRND.LBX, 66  CITYICON  farmer highelf
    // BACKGRND.LBX, 67  CITYICON  farmer highmen
    // BACKGRND.LBX, 68  CITYICON  farmer klackon
    // BACKGRND.LBX, 69  CITYICON  farmer lizardman
    // BACKGRND.LBX, 70  CITYICON  farmer nomad
    // BACKGRND.LBX, 71  CITYICON  farmer orc
    // BACKGRND.LBX, 72  CITYICON  farmer troll

    for(itr = 0; itr < 14; itr++)
    {
        city_farmer_icon_seg[itr] = Far_Reload_Next(backgrnd_lbx_file, (59 + itr), g_graphics_cache_seg);
    }

    // BACKGRND.LBX, 74  CITYICON  barbarian rebel
    // BACKGRND.LBX, 75  CITYICON  beastmanrebel
    // BACKGRND.LBX, 76  CITYICON  darkelf rebel
    // BACKGRND.LBX, 77  CITYICON  draconian rebel
    // BACKGRND.LBX, 78  CITYICON  dwarf rebel
    // BACKGRND.LBX, 79  CITYICON  gnoll rebel
    // BACKGRND.LBX, 80  CITYICON  halfling rebel
    // BACKGRND.LBX, 81  CITYICON  highelf rebel
    // BACKGRND.LBX, 82  CITYICON  highmen rebel
    // BACKGRND.LBX, 83  CITYICON  klackon rebel
    // BACKGRND.LBX, 84  CITYICON  lizardman rebel
    // BACKGRND.LBX, 85  CITYICON  nomad rebel
    // BACKGRND.LBX, 86  CITYICON  orc rebel
    // BACKGRND.LBX, 87  CITYICON  troll rebel

    for(itr = 0; itr < 14; itr++)
    {
        city_rebel_icon_seg[itr] = Far_Reload_Next(backgrnd_lbx_file, (74 + itr), g_graphics_cache_seg);
    }

    // BACKGRND.LBX, 40  CITYICON  food icon
    // BACKGRND.LBX, 41  CITYICON  production icon
    // BACKGRND.LBX, 42  CITYICON  gold icon
    // BACKGRND.LBX, 43  CITYICON  power icon
    // BACKGRND.LBX, 44  CITYICON  research icon

    for(itr = 0; itr < 5; itr++)
    {
        city_lil_resource_icon_seg[itr] = Far_Reload_Next(backgrnd_lbx_file, (40 + itr), g_graphics_cache_seg);
    }

    // BACKGRND.LBX, 94  CITYICON  grey lil bread
    city_grey_lil_bread_icon_seg = Far_Reload_Next(backgrnd_lbx_file, 94, g_graphics_cache_seg);

    // BACKGRND.LBX, 88  CITYICO3  10 food
    // BACKGRND.LBX, 89  CITYICO3  10 prod
    // BACKGRND.LBX, 90  CITYICO3  10 gold
    // BACKGRND.LBX, 91  CITYICO3  10 power
    // BACKGRND.LBX, 92  CITYICO3  10 research
    // BACKGRND.LBX, 93  CITYICO3  10 black gold

    for(itr = 0; itr < 6; itr++)
    {
        city_big_resource_icon_seg[itr] = Far_Reload_Next(backgrnd_lbx_file, (88 + itr), g_graphics_cache_seg);
    }

    // BACKGRND.LBX, 95  CITYICO3  grey big bread
    city_grey_big_bread_icon_seg = Far_Reload_Next(backgrnd_lbx_file, 95, g_graphics_cache_seg);

    // BACKGRND.LBX, 32  OUTPOST  outpost background
    outpost_background_seg = Far_Reload_Next(backgrnd_lbx_file, 32, g_graphics_cache_seg);

    // BACKGRND.LBX, 33  OUTNAME  outpost name backg
    outpost_name_background_seg = Far_Reload_Next(backgrnd_lbx_file, 33, g_graphics_cache_seg);

    // BACKGRND.LBX, 34  OUTPOST  outpost brt house
    // BACKGRND.LBX, 35  OUTPOST  outpost brt tree
    // BACKGRND.LBX, 36  OUTPOST  outpost brt hut
    for(itr = 0; itr < 3; itr++)
    {
        outpost_bright_icon_seg[itr] = Far_Reload_Next(backgrnd_lbx_file, (34 + itr), g_graphics_cache_seg);
    }

    // BACKGRND.LBX, 37  OUTPOST  outpost drk house
    // BACKGRND.LBX, 38  OUTPOST  outpost drk tree
    // BACKGRND.LBX, 39  OUTPOST  outpost drk hut
    for(itr = 0; itr < 3; itr++)
    {
        outpost_dark_icon_seg[itr] = Far_Reload_Next(backgrnd_lbx_file, (37 + itr), g_graphics_cache_seg);
    }

    // BACKGRND.LBX, 25  LCONFIRM  lair confirm borde
    // BACKGRND.LBX, 26  LCONFIRM  lair bottom w/butt
    // BACKGRND.LBX, 27  LCONFIRM  lair bottom wo/but
    lair_confirm_border_seg = Far_Reload_Next(backgrnd_lbx_file, 25, g_graphics_cache_seg);
    lair_bottom_with_button_seg = Far_Reload_Next(backgrnd_lbx_file, 26, g_graphics_cache_seg);
    lair_bottom_without_button_seg = Far_Reload_Next(backgrnd_lbx_file, 27, g_graphics_cache_seg);

    // BACKGRND.LBX,  0  CITYHALF  1/2 for city scrn
    city_half_background_seg = Far_Reload_Next(backgrnd_lbx_file, 0, g_graphics_cache_seg);

}


// WZD o052p07
void o052p07_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}

// WZD o052p08
void o052p08_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}

// WZD o052p09
/* OGBUG: dead code -- no caller */
void o052p09_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}

// WZD o052p10
void o052p10_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}

// WZD o052p11
void o052p11_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}

// WZD o052p12
void o052p12_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}

// WZD o052p13
/*
; loads the standard and left click sounds
*/
void Load_Button_Sounds(void)
{

    // SOUNDFX.LBX, 000    SLX19 VO    Standard Button click
    snd_standard_button_click = Farload(soundfx_lbx_file__ovr052, 0);

    // SOUNDFX.LBX, 002    OKBUTTN     left button click
    snd_left_button_click = Farload(soundfx_lbx_file__ovr052, 2);

}


// WZD o052p14
void o052p14_empty_function(void)
{
/*
proc fxn_o52p14 far
push bp
mov bp, sp
pop bp
retf
endp fxn_o52p14
*/
}


// WZD o052p15
/* WIZARDS.EXE's copy is empty: only MAGIC.EXE loads TERRSTAT.LBX (Load_Terrain_Stats(), MGC s001p07), for the new-game map's move costs */
void o052p15_empty_function(void)
{
/*
proc o052p15_empty_function far
push bp
mov bp, sp
pop bp
retf
endp o052p15_empty_function
*/
}


// MGC s001p07
void Load_Terrain_Stats(void)
{
    TRACE_ENTER();
    terrain_stats_table = Farload_Data(terrstat_lbx_file, 0, 0, 770, 6);
    TRACE_EXIT();
}


// MGC s001p08
// WZD o052p16
void Load_Spell_Data(void)
{
    TRACE_ENTER();
    spell_data_table = (struct s_SPELL_DATA *)Farload_Data(spelldat_lbx_file, 0, 0, 215, 36);
    TRACE_EXIT();
}


// WZD o052p17
void Load_Building_Data(void)
{
    bldg_data_table = (struct s_BLDG_DATA *)Farload_Data(builddat_lbx_file, 0, 0, 36, 52);
}


// WZD o052p18
void o052p18_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}


// WZD o052p19
void Load_Combat_Background_Bottom(void)
{
    combat_background_bottom = Farload(backgrnd_lbx_file, 3);
}


// WZD o052p20
void Reset_Graphics_Cache(void)
{
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Reset_Graphics_Cache()", __FILE__, __LINE__);
    Allocate_First_Block(g_graphics_cache_seg, 1);
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Reset_Graphics_Cache()", __FILE__, __LINE__);
}


// WZD o052p21
/* CLAUDE */
/* Resets World_Data_Extra to one free paragraph block (Allocate_First_Block(World_Data_Extra, 1)). */
/* OGBUG: dead code -- no caller */
void Reset_World_Data_Extra(void)
{
    Allocate_First_Block(World_Data_Extra, 1);
}


// WZD o052p22
void Reload_Unit_Figures(void)
{
    uint16_t itr;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Reload_Unit_Figures()", __FILE__, __LINE__);

    // UNITS1.LBX ... STATFIG1
    for(itr = 0; itr < 120; itr++)
    {
        _unit_type_table[itr].pict_seg = Far_Reload_Next(units1_lbx_file, itr, g_graphics_cache_seg);
    }

    // UNITS2.LBX ... STATFIG2
    for(itr = 120; itr < 198; itr++)
    {
        _unit_type_table[itr].pict_seg = Far_Reload_Next(units2_lbx_file, (itr - 120), g_graphics_cache_seg);
    }

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Reload_Unit_Figures()", __FILE__, __LINE__);

}


// WZD o052p23
/*

¿ all Far_Reload_Next() ?
    Yes.
    Therefore, "Reload_..."

*/
void Reload_Combat_Graphics_Cache(void)
{
    int16_t itr1 = 0;
    int16_t itr2 = 0;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Reload_Combat_Graphics_Cache()", __FILE__, __LINE__);

    // CMBMAGIC.LBX, 000  "LIGHTNIN"  ""
    // CMBMAGIC.LBX, 008  "ARROW"     ""
    // CMBMAGIC.LBX, 016  "FIREBALL"  ""
    // CMBMAGIC.LBX, 024  "ILLUSION"  ""
    // CMBMAGIC.LBX, 032  "ROCKS"     ""
    // CMBMAGIC.LBX, 040  "SLING"     ""
    // CMBMAGIC.LBX, 048  "DETHBOLT"  ""
    // CMBMAGIC.LBX, 056  "ICEBOLT"   ""
    // CMBMAGIC.LBX, 064  "SCATTER"   ""
    // CMBMAGIC.LBX, 072  "PRIEST"    ""
    // CMBMAGIC.LBX, 080  "DROW"      ""
    // CMBMAGIC.LBX, 088  "SHIMMER"   ""
    // CMBMAGIC.LBX, 096  "WEB"       ""
    // CMBMAGIC.LBX, 104  "GREEN"     ""
    // CMBMAGIC.LBX, 112  "CLOUD"     ""
    for(itr1 = 0; itr1 < 15; itr1++)
    {
        for(itr2 = 0; itr2 < 8; itr2++)
        {
            CMB_RangedAtx_GFX[itr1][itr2] = Far_Reload_Next(cmbmagic_lbx_file__ovr052, ((itr1 * 8) + itr2), g_graphics_cache_seg);
        }
    }

    // CMBMAGIC.LBX, 120  "VORTEX2"   ""
    magic_vortex_seg = Far_Reload_Next(cmbmagic_lbx_file__ovr052, 120, g_graphics_cache_seg);

    // CMBTCITY.LBX, 024    "BLOOD"     ""
    // CMBTCITY.LBX, 025    "BLOOD"     ""
    // CMBTCITY.LBX, 026    "BLOOD"     ""
    // CMBTCITY.LBX, 027    "BLOOD"     ""
    // CMBTCITY.LBX, 028    "BLOOD"     ""
    for(itr1 = 0; itr1 < 5; itr1++)
    {
        cmbtcity_blood_segs[itr1] = Far_Reload_Next(cmbtcity_lbx_file__ovr052, (24 + itr1), g_graphics_cache_seg);
    }

    // CMBTCITY.LBX, 119    "DAMAGE"    ""
    CMB_Damage_GFX = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 119, g_graphics_cache_seg);

    // CMBTCITY.LBX, 120    "CHASM"     ""
    cmbt_cell_effect_seg = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 120, g_graphics_cache_seg);

    // CMBTCITY.LBX, 002    "CITYBASE"  ""
    // CMBTCITY.LBX, 003    "CITYBASE"  ""
    // CMBTCITY.LBX, 004    "CITYBASE"  ""
    // CMBTCITY.LBX, 005    "CITYBASE"  ""
    // CMBTCITY.LBX, 006    "CITYBASE"  ""
    // CMBTCITY.LBX, 007    "CITYBASE"  ""
    // CMBTCITY.LBX, 008    "CITYBASE"  ""
    // CMBTCITY.LBX, 009    "CITYBASE"  ""
    // CMBTCITY.LBX, 010    "CITYBASE"  ""
    // CMBTCITY.LBX, 011    "CITYBASE"  ""
    // CMBTCITY.LBX, 012    "CITYBASE"  ""
    // CMBTCITY.LBX, 013    "CITYBASE"  ""
    // CMBTCITY.LBX, 014    "CITYBASE"  ""
    // CMBTCITY.LBX, 015    "CITYBASE"  ""
    // CMBTCITY.LBX, 016    "CITYBASE"  ""
    for(itr1 = 0; itr1 < 15; itr1++)
    {
        _combat_house_picts_segs[itr1] = Far_Reload_Next(cmbtcity_lbx_file__ovr052, (2 + itr1), g_graphics_cache_seg);
    }

    // CMBTCITY.LBX, 017    "CITYBASE"  ""
    // CMBTCITY.LBX, 018    "CITYBASE"  ""
    // CMBTCITY.LBX, 019    "CITYBASE"  ""
    // CMBTCITY.LBX, 020    "CITYBASE"  ""
    // CMBTCITY.LBX, 021    "CITYBASE"  ""
    // CMBTCITY.LBX, 022    "CITYBASE"  ""
    // CMBTCITY.LBX, 023    "CITYBASE"  ""
    IMG_CMB_Fortress = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 17, g_graphics_cache_seg);
    IMG_CMB_Outpost  = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 18, g_graphics_cache_seg);
    IMG_CMB_Cave     = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 19, g_graphics_cache_seg);
    IMG_CMB_Tower    = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 20, g_graphics_cache_seg);
    IMG_CMB_Dungeon  = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 21, g_graphics_cache_seg);
    IMG_CMB_Fort     = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 22, g_graphics_cache_seg);
    IMG_CMB_Temple   = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 23, g_graphics_cache_seg);

    // CMBTCITY, 000    "CITYBASE"  ""
    IMG_CMB_RoadGrid = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 0, g_graphics_cache_seg);

    // CMBTCITY, 001    "CITYBASE"  ""
    IMG_CMB_DirtTile = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 1, g_graphics_cache_seg);

    // CMBTCITY.LBX, 121   "CITYBASE"  ""
    IMG_CMB_Ruins = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 121, g_graphics_cache_seg);

    // CMBTCITY.LBX, 065    "GREENODE"  ""
    // CMBTCITY.LBX, 066    "CITYNODE"  ""
    // CMBTCITY.LBX, 067    "CITYNODE"  ""
    // CMBTCITY.LBX, 068    "CITYNODE"  ""
    IMG_CMB_NatNode   = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 65, g_graphics_cache_seg);
    IMG_CMB_SorcNode  = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 66, g_graphics_cache_seg);
    frame_scanned_seg = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 67, g_graphics_cache_seg);
    frame_active_seg  = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 68, g_graphics_cache_seg);

    // CMBTCITY.LBX, 118    "WATER1"    ""
    cmbtcity_mud_seg = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 118, g_graphics_cache_seg);

    // CMBTCITY.LBX, 117    "FLOTISLE"  ""
    cmbtcity_flotisle_seg = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 117, g_graphics_cache_seg);

    /* ¿ OGBUG: should load {113, 114, 115, 116} ? */
    // CMBTCITY.LBX, 113    "CMBCLOUD"  ""
    cmbtcity_cmbcloud_segs[0] = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 113, g_graphics_cache_seg);

    // CMBTCITY.LBX, 120    "CHASM"     ""
    cmbt_cell_effect_seg = Far_Reload_Next(cmbtcity_lbx_file__ovr052, 120, g_graphics_cache_seg);

    // CMBTCITY.LBX, 109    "WATER1"    ""
    // CMBTCITY.LBX, 110    "WATER1"    ""
    // CMBTCITY.LBX, 111    "WATER1"    ""
    // CMBTCITY.LBX, 112    "WATER1"    ""
    for(itr1 = 0; itr1 < 4; itr1++)
    {
        cmbtcity_ocean_segs[itr1] = Far_Reload_Next(cmbtcity_lbx_file__ovr052, (109 + itr1), g_graphics_cache_seg);
    }

    // CMBTCITY.LBX, 069    "ROADGRID"  ""
    // CMBTCITY.LBX, 070    "ROADGRID"  ""
    // CMBTCITY.LBX, 071    "ROADGRID"  ""
    // CMBTCITY.LBX, 072    "ROADGRID"  ""
    // CMBTCITY.LBX, 073    "ROADGRID"  ""
    // CMBTCITY.LBX, 074    "ROADGRID"  ""
    // CMBTCITY.LBX, 075    "ROADGRID"  ""
    // CMBTCITY.LBX, 076    "ROADGRID"  ""
    // CMBTCITY.LBX, 077    "ROADGRID"  ""
    // CMBTCITY.LBX, 078    "ROADGRID"  ""
    // CMBTCITY.LBX, 079    "ROADGRID"  ""
    // CMBTCITY.LBX, 080    "ROADGRID"  ""
    // CMBTCITY.LBX, 081    "ROADGRID"  ""
    // CMBTCITY.LBX, 082    "ROADGRID"  ""
    // CMBTCITY.LBX, 083    "ROADGRID"  ""
    // CMBTCITY.LBX, 084    "ROADGRID"  ""
    // CMBTCITY.LBX, 085    "ROADGRID"  ""
    // CMBTCITY.LBX, 086    "ROADGRID"  ""
    // CMBTCITY.LBX, 087    "ROADGRID"  ""
    // CMBTCITY.LBX, 088    "ROADGRID"  ""
    // CMBTCITY.LBX, 089    "ROADGRID"  ""
    // CMBTCITY.LBX, 090    "ROADGRID"  ""
    // CMBTCITY.LBX, 091    "ROADGRID"  ""
    // CMBTCITY.LBX, 092    "ROADGRID"  ""
    // CMBTCITY.LBX, 093    "ROADGRID"  ""
    // CMBTCITY.LBX, 094    "ROADGRID"  ""
    // CMBTCITY.LBX, 095    "ROADGRID"  ""
    // CMBTCITY.LBX, 096    "ROADGRID"  ""
    for(itr1 = 0; itr1 < 28; itr1++)
    {
        cmbtcity_roadgrid_segs[itr1] = Far_Reload_Next(cmbtcity_lbx_file__ovr052, (69 + itr1), g_graphics_cache_seg);
    }

    // CMBTCITY.LBX, 097    ""          ""
    // CMBTCITY.LBX, 098    ""          ""
    // CMBTCITY.LBX, 099    ""          ""
    // CMBTCITY.LBX, 100    ""          ""
    // CMBTCITY.LBX, 101    ""          ""
    // CMBTCITY.LBX, 102    ""          ""
    // CMBTCITY.LBX, 103    "WATER1"    ""
    // CMBTCITY.LBX, 104    "WATER1"    ""
    // CMBTCITY.LBX, 105    "WATER1"    ""
    // CMBTCITY.LBX, 106    "WATER1"    ""
    // CMBTCITY.LBX, 107    "WATER1"    ""
    // CMBTCITY.LBX, 108    "WATER1"    ""
    for(itr1 = 0; itr1 < 12; itr1++)
    {
        cmbtcity_river_segs[itr1] = Far_Reload_Next(cmbtcity_lbx_file__ovr052, (97 + itr1), g_graphics_cache_seg);
    }

    // CHRIVER.LBX, 000     ""          ""
    // CHRIVER.LBX, 001     ""          ""
    // CHRIVER.LBX, 002     ""          ""
    // CHRIVER.LBX, 003     ""          ""
    // CHRIVER.LBX, 004     ""          ""
    // CHRIVER.LBX, 005     ""          ""
    // CHRIVER.LBX, 006     ""          ""
    // CHRIVER.LBX, 007     ""          ""
    // CHRIVER.LBX, 008     ""          ""
    // CHRIVER.LBX, 009     ""          ""
    // CHRIVER.LBX, 010     ""          ""
    // CHRIVER.LBX, 011     ""          ""
    for(itr1 = 0; itr1 < 12; itr1++)
    {
        chriver_river_segs[itr1] = Far_Reload_Next(chriver_lbx_file__ovr052, (0 + itr1), g_graphics_cache_seg);
    }

    // CHRIVER.LBX, 012     "CHAOSWAT"  ""
    // CHRIVER.LBX, 013     "CHAOSWAT"  ""
    // CHRIVER.LBX, 014     "CHAOSWAT"  ""
    // CHRIVER.LBX, 015     "CHAOSWAT"  ""
    for(itr1 = 0; itr1 < 4; itr1++)
    {
        chriver_chaoswat_segs[itr1] = Far_Reload_Next(chriver_lbx_file__ovr052, (12 + itr1), g_graphics_cache_seg);
    }

    // CHRIVER.LBX, 024     "VOLCA01"   ""
    // CHRIVER.LBX, 025     "VOLCA02"   ""
    // CHRIVER.LBX, 026     "VOLCA03"   ""
    // CHRIVER.LBX, 027     "VOLCA04"   ""
    // CHRIVER.LBX, 028     "VOLCA05"   ""
    // CHRIVER.LBX, 029     "VOLCA06"   ""
    // CHRIVER.LBX, 030     "VOLCA07"   ""
    // CHRIVER.LBX, 031     "VOLCA08"   ""
    // CHRIVER.LBX, 032     "VOLCA09"   ""
    for(itr1 = 0; itr1 < 9; itr1++)
    {
        chriver_volca_segs[itr1] = Far_Reload_Next(chriver_lbx_file__ovr052, (24 + itr1), g_graphics_cache_seg);
    }

    for(itr1 = 0; itr1 < 14; itr1++)
    {
        IMG_CMB_FireWall[itr1] = Far_Reload_Next(citywall_lbx_file__ovr052, (36 + itr1), g_graphics_cache_seg);
    }

    for(itr1 = 0; itr1 < 14; itr1++)
    {
        IMG_CMB_DarkWall[itr1] = Far_Reload_Next(citywall_lbx_file__ovr052, (50 + itr1), g_graphics_cache_seg);
    }

    for(itr1 = 0; itr1 < 3; itr1++)
    {
        for(itr2 = 0; itr2 < 12; itr2++)
        {
            IMG_CMB_StoneWalls[itr1][itr2] = Far_Reload_Next(citywall_lbx_file__ovr052, ((itr1 * 12) + itr2), g_graphics_cache_seg);
        }
    }
    // CHRIVER.LBX, 016  "CURSES"    ""
    // CHRIVER.LBX, 017  "CURSES"    ""
    // CHRIVER.LBX, 018  "CURSES"    ""
    // CHRIVER.LBX, 019  "CURSES"    ""
    // CHRIVER.LBX, 020  "CURSES"    ""
    // CHRIVER.LBX, 021  "CURSES"    ""
    // CHRIVER.LBX, 022  "CURSES"    ""
    // CHRIVER.LBX, 023  "WEB"       ""
    for(itr1 = 0; itr1 < 8; itr1++)
    {
        combat_curse_entity_seg[itr1] = Far_Reload_Next(chriver_lbx_file__ovr052, (16 + itr1), g_graphics_cache_seg);
    }
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Reload_Combat_Graphics_Cache()", __FILE__, __LINE__);
}


// WZD o052p24
/* OGBUG: dead code -- no caller */
void o052p24_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}


// WZD o052p25
void Reload_Cityscape_Graphics_Cache(void)
{
    int16_t itr1;
    int16_t itr2;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Reload_Cityscape_Graphics_Cache()", __FILE__, __LINE__);

    // CITYSCAP.LBX,   0  BACKS      ground background
    cityscape_background_arcanus_ground_seg = Far_Reload_Next(cityscap_lbx_file, 0, g_graphics_cache_seg);

    // CITYSCAP.LBX,  87  CITYSPL1    flying fortress
    // CITYSCAP.LBX,  90  CITYSPL3    gaia
    cityscape_flyingfortress_mask_seg = Far_Reload_Next(cityscap_lbx_file, 87, g_graphics_cache_seg);
    cityscape_gaiasblessing_mask_seg = Far_Reload_Next(cityscap_lbx_file, 90, g_graphics_cache_seg);

    // CITYSCAP.LBX,  89  CITYSPL2    living lands
    // CITYSCAP.LBX,  86  CITYSPL1    cursed land mask
    cityscape_livinglands_mask_seg = Far_Reload_Next(cityscap_lbx_file, 89, g_graphics_cache_seg);
    cityscape_cursedland_mask_seg = Far_Reload_Next(cityscap_lbx_file, 86, g_graphics_cache_seg);

    // CITYSCAP.LBX,   3  CSWATER     river
    cityscape_background_arcanus_river_seg = Far_Reload_Next(cityscap_lbx_file, 3, g_graphics_cache_seg);

    // CITYSCAP.LBX,   4  CSWATER     ocean
    cityscape_background_arcanus_ocean_seg = Far_Reload_Next(cityscap_lbx_file, 4, g_graphics_cache_seg);

    // CITYSCAP.LBX,   1  FARBACKS    hills background
    cityscape_background_arcanus_hills_seg = Far_Reload_Next(cityscap_lbx_file, 1, g_graphics_cache_seg);

    // CITYSCAP.LBX,   2  FARBACKS    mountain backgrnd
    cityscape_background_arcanus_mountain_seg = Far_Reload_Next(cityscap_lbx_file, 2, g_graphics_cache_seg);

    // CITYSCAP.LBX,  91  FARBACKS    cloud of dark
    cityscape_background_arcanus_darkcloud_seg = Far_Reload_Next(cityscap_lbx_file, 91, g_graphics_cache_seg);

    // CITYSCAP.LBX,  93  FARBACKS    alkar
    cityscape_background_arcanus_alkar_seg = Far_Reload_Next(cityscap_lbx_file, 93, g_graphics_cache_seg);

    // CITYSCAP.LBX,  92  FARBACKS    chaos rift
    cityscape_background_arcanus_chaosrift_seg = Far_Reload_Next(cityscap_lbx_file, 92, g_graphics_cache_seg);

    // CITYSCAP.LBX,  88  CITYSPL2    famine
    cityscape_famine_mask_seg = Far_Reload_Next(cityscap_lbx_file, 88, g_graphics_cache_seg);

    // CITYSCAP.LBX, 007  "FARBACKS"  "plain background"
    cityscape_background_arcanus_plain_seg = Far_Reload_Next(cityscap_lbx_file, 7, g_graphics_cache_seg);

    // CITYSCAP.LBX,   8  KAOSCAPE    chaos ground
    cityscape_background_myrror_ground_seg = Far_Reload_Next(cityscap_lbx_file, 8, g_graphics_cache_seg);

    // CITYSCAP.LBX,   9  KAOBACKS    choas hills
    cityscape_background_myrror_mountain_seg = Far_Reload_Next(cityscap_lbx_file, 9, g_graphics_cache_seg);

    // CITYSCAP.LBX,  10  KAOBACKS    chaos mountain
    cityscape_background_myrror_hills_seg = Far_Reload_Next(cityscap_lbx_file, 10, g_graphics_cache_seg);

    // CITYSCAP.LBX, 011  "KAOBACKS"  "choas plains"
    cityscape_background_myrror_plain_seg = Far_Reload_Next(cityscap_lbx_file, 11, g_graphics_cache_seg);

    // CITYSCAP.LBX, 113  "KAOBACKS"  "chaos alkar "
    cityscape_background_myrror_alkar_seg = Far_Reload_Next(cityscap_lbx_file, 113, g_graphics_cache_seg);

    // CITYSCAP.LBX, 111  KAOBACKS    choas dark cloud
    cityscape_background_myrror_darkcloud_seg = Far_Reload_Next(cityscap_lbx_file, 111, g_graphics_cache_seg);

    // CITYSCAP.LBX, 112  KAOBACKS    choas chaos rift
     cityscape_background_myrror_chaosrift_seg = Far_Reload_Next(cityscap_lbx_file, 112, g_graphics_cache_seg);

    // CITYSCAP.LBX, 115  CHWATER     chaos river
    cityscape_background_myrror_river_seg = Far_Reload_Next(cityscap_lbx_file, 115, g_graphics_cache_seg);

    // CITYSCAP.LBX, 116  CHWATER     chaos ocean
    cityscape_background_myrror_ocean_seg = Far_Reload_Next(cityscap_lbx_file, 116, g_graphics_cache_seg);

    // CITYSCAP.LBX, 094  "CITYSPL4"  "black ward"
    cityscape_black_ward_seg = Far_Reload_Next(cityscap_lbx_file, 94, g_graphics_cache_seg);
    // CITYSCAP.LBX, 095  "CITYSPL4"  "red ward"
    cityscape_red_ward_seg = Far_Reload_Next(cityscap_lbx_file, 95, g_graphics_cache_seg);
    // CITYSCAP.LBX, 098  "CITYSPL4"  "green ward"
    cityscape_green_ward_seg = Far_Reload_Next(cityscap_lbx_file, 98, g_graphics_cache_seg);
    // CITYSCAP.LBX, 096  "CITYSPL4"  "white ward"
    cityscape_white_ward_seg = Far_Reload_Next(cityscap_lbx_file, 96, g_graphics_cache_seg);
    // CITYSCAP.LBX, 097  "CITYSPL4"  "blue ward"
    cityscape_blue_ward_seg = Far_Reload_Next(cityscap_lbx_file, 97, g_graphics_cache_seg);

    // CITYSCAP.LBX, 099  "CITYSPL4"  "nature's eye"
    cityscape_natureseye_seg = Far_Reload_Next(cityscap_lbx_file, 99, g_graphics_cache_seg);
    // CITYSCAP.LBX, 100  "CITYSPL4"  "inspirations"
    cityscape_inspirations_seg = Far_Reload_Next(cityscap_lbx_file, 100, g_graphics_cache_seg);
    // CITYSCAP.LBX, 101  "CITYSPL4"  "prosperity"
    cityscape_prosperity_seg = Far_Reload_Next(cityscap_lbx_file, 101, g_graphics_cache_seg);
    // CITYSCAP.LBX, 102  "CITYSPL4"  "consecration"
    cityscape_consecration_seg = Far_Reload_Next(cityscap_lbx_file, 101, g_graphics_cache_seg);

    // CITYSCAP.LBX, 077  "CSWALLS"   "wall of fire"
    cityscape_wall_of_fire_seg = Far_Reload_Next(cityscap_lbx_file, 77, g_graphics_cache_seg);

    // CITYSCAP.LBX, 080  "CSWALLS"   "wall of stine"
    cityscape_wall_of_stine_seg = Far_Reload_Next(cityscap_lbx_file, 80, g_graphics_cache_seg);  // DNE in Dasm

    // CITYSCAP.LBX, 079  "CSWALLS"   "wall of air"
    cityscape_wall_of_air_seg = Far_Reload_Next(cityscap_lbx_file, 79, g_graphics_cache_seg);
    
    /*
        loads building picts in of bldg idx
            bldg_picts_seg[{3, ..., 30}]
            bldg_picts_seg[31]
            bldg_picts_seg[{32,33}]
        the array skips elements {0,1,2} for None, Housing, and TradeGoods
    */
    // CITYSCAP.LBX,  45  ANIBUILD    barracks
    // ...
    // CITYSCAP.LBX,  71  BUILDS3     granary
    // CITYSCAP.LBX,  72  BUILDS3     farmer's market
    for(itr1 = 3; itr1 <= 30; itr1++)
    {
        bldg_picts_seg[itr1] = Far_Reload_Next(cityscap_lbx_file, (42 + itr1), g_graphics_cache_seg);
    }

    // CITYSCAP.LBX,  78  BUILDS2     forester's guild
    bldg_picts_seg[31] = Far_Reload_Next(cityscap_lbx_file, 78, g_graphics_cache_seg);
    // 34th element  bt_ForestersGuild     = 31

    // CITYSCAP.LBX,  73  BUILDS2     builder's hall
    // CITYSCAP.LBX,  74  BUILDS2     mechanician's guil
    // CITYSCAP.LBX,  75  BUILDS2     miner's guild
    for(itr1 = 32; itr1 <= 34; itr1++)
    {
        bldg_picts_seg[itr1] = Far_Reload_Next(cityscap_lbx_file, (41 + itr1), g_graphics_cache_seg);
    }

    // CITYSCAP.LBX,  5  BACKS       roads
    cityscape_roads_seg = Far_Reload_Next(cityscap_lbx_file, 5, g_graphics_cache_seg);

    // {{25,26,27,28,29},{30,31,32,33,34},{35,36,37,38,39}}
    // CITYSCAP.LBX,  25  HOUSES      house1
    // ...
    // CITYSCAP.LBX,  30  HOUSES      tree house1
    // ...
    // CITYSCAP.LBX,  35  HOUSES      mound1

    for(itr1 = 0; itr1 < 3; itr1++)
    {
        for(itr2 = 0; itr2 < 5; itr2++)
        {
            cityscape_houses_seg[((itr1 * 5) + itr2)] = Far_Reload_Next(cityscap_lbx_file, (25 + (itr1 * 5) + itr2), g_graphics_cache_seg);
        }
    }

    // CITYSCAP.LBX, 19  HOUSES      tree1
    // CITYSCAP.LBX, 20  HOUSES      tree2
    // CITYSCAP.LBX, 21  HOUSES      tree3
    for(itr1 = 0; itr1 < 3; itr1++)
    {
        cityscape_trees_seg[itr1] = Far_Reload_Next(cityscap_lbx_file, (19 + itr1), g_graphics_cache_seg);
    }

    // CITYSCAP.LBX, 22  HOUSES      rocks1
    // CITYSCAP.LBX, 23  HOUSES      rocks2
    // CITYSCAP.LBX, 24  HOUSES      rocks3
    for(itr1 = 0; itr1 < 3; itr1++)
    {
        cityscape_rocks_seg[itr1] = Far_Reload_Next(cityscap_lbx_file, (22 + itr1), g_graphics_cache_seg);
    }

    // CITYSCAP.LBX,  6  BUILDS4     summon circle
    cityscape_summon_circle_seg = Far_Reload_Next(cityscap_lbx_file, 6, g_graphics_cache_seg);

    // CITYSCAP.LBX, 083  "GATES"     "earth gate"
    cityscape_earthgate_seg = Far_Reload_Next(cityscap_lbx_file, 83, g_graphics_cache_seg);

    // CITYSCAP.LBX, 084  "ANIBUILD"  "stream of life"
    cityscape_streamoflife_seg = Far_Reload_Next(cityscap_lbx_file, 84, g_graphics_cache_seg);

    // CITYSCAP.LBX, 085  "GATES"     "astral gate"
    cityscape_astralgate_seg = Far_Reload_Next(cityscap_lbx_file, 85, g_graphics_cache_seg);

    // CITYSCAP.LBX, 012  "ALTAROFB"  "altar"
    cityscape_altarofbattle_seg = Far_Reload_Next(cityscap_lbx_file, 12, g_graphics_cache_seg);

    // CITYSCAP.LBX, 081  "ANIBUILD"  "dark rituals"
    cityscape_darkrituals_seg = Far_Reload_Next(cityscap_lbx_file, 81, g_graphics_cache_seg);

    // CITYSCAP.LBX, 082  "BUILDS4"   "evil presence"
    cityscape_evilpresence_seg = Far_Reload_Next(cityscap_lbx_file, 82, g_graphics_cache_seg);

    // CITYSCAP.LBX,  76  CSWALLS     city walls
    cityscape_city_walls_seg = Far_Reload_Next(cityscap_lbx_file, 76, g_graphics_cache_seg);

    // CITYSCAP.LBX,  40  ANIBUILD    fortress
    cityscape_fortress_seg = Far_Reload_Next(cityscap_lbx_file, 40, g_graphics_cache_seg);

    // CITYSCAP.LBX,  41  BUILDS1     trade goods
    building_trade_goods_seg = Far_Reload_Next(cityscap_lbx_file, 41, g_graphics_cache_seg);

    // CITYSCAP.LBX,  42  BUILDS1     stnd housing
    bldg_housing_seg[0] = Far_Reload_Next(cityscap_lbx_file, 42, g_graphics_cache_seg);

    // CITYSCAP.LBX,  43  BUILDS1     tree housing
    bldg_housing_seg[1] = Far_Reload_Next(cityscap_lbx_file, 43, g_graphics_cache_seg);

    // CITYSCAP.LBX,  44  BUILDS1     mound housing
    bldg_housing_seg[2] = Far_Reload_Next(cityscap_lbx_file, 44, g_graphics_cache_seg);

    // UNITVIEW.LBX,  
    unit_water_diamond_seg = Far_Reload_Next(unitview_lbx_file, 34, g_graphics_cache_seg);

    // CITYSCAP.LBX,  103  BUILDS4     untit base
    unit_grass_diamond_seg = Far_Reload_Next(cityscap_lbx_file, 103, g_graphics_cache_seg);

    // CITYSCAP.LBX, 104  CITYSPL4    city walls build
    cityscape_city_walls_build_seg = Far_Reload_Next(cityscap_lbx_file, 104, g_graphics_cache_seg);

    // CITYSCAP.LBX, 105  "BUILDS7"   "rubble 2x2"
    // CITYSCAP.LBX, 106  "BUILDS7"   "rubble 2x3"
    // CITYSCAP.LBX, 107  "BUILDS7"   "rubble 3x2"
    // CITYSCAP.LBX, 108  "BUILDS7"   "rubble 3x3"
    for(itr1 = 0; itr1 < 4; itr1++)
    {
        cityscape_rubble_seg[itr1] = Far_Reload_Next(cityscap_lbx_file, (105 + itr1), g_graphics_cache_seg);
    }

    // CITYSCAP.LBX,  109  BUILDS1     horizontal mask
    cityscape_roads_horizontal_mask_seg = Far_Reload_Next(cityscap_lbx_file, 109, g_graphics_cache_seg);

    // CITYSCAP.LBX,  110  BUILDS1     vertical mask
    cityscape_roads_vertical_mask_seg = Far_Reload_Next(cityscap_lbx_file, 110, g_graphics_cache_seg);

    // CITYSCAP.LBX,  114  BUILDS4     big city wall
    cityscape_big_city_wall_seg = Far_Reload_Next(cityscap_lbx_file, 114, g_graphics_cache_seg);

    // BACKGRND.LBX,  73  CITYICON    black gold
    black_gold1_icon_seg = Far_Reload_Next(backgrnd_lbx_file, 73, g_graphics_cache_seg);

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Reload_Cityscape_Graphics_Cache()", __FILE__, __LINE__);

}


// WZD o052p26
static void o052p26_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}


// WZD o052p27
void Reload_Unit_View_Pictures(void)
{
    int16_t itr;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Reload_Unit_View_Pictures()", __FILE__, __LINE__);

    // load [111of111] from SPECIAL.LBX
    // { UNICON1, UNICON2, UNICON3, NEWICON, UNICON3, UNICON4, UNICON5 }
    // includes unit/hero level medal icons  {102, ..., 110}
    for(itr = 0; itr < 111; itr++)
    {
        // IMG_USW_Abilities.Teleporting@
        special_seg[itr] = Far_Reload_Next(special_lbx_file, itr, g_graphics_cache_seg);
    }

    // load [(0to33)of44] from SPECIAL2.LBX
    // { UNICON6, UNICON7 }
    /* OGBUG  (harmless) 34 SPECIAL2.LBX entries go to special_seg[111..144], but the OG's special_seg holds 144 handles (dseg:97F8..9917): the 34th lands on diplomacy_mirror_seg (dseg:9918); every screen that draws the mirror reloads it first, and nothing reads special_seg[144]. ReMoM's special_seg is widened to 145, so the write stays in the array */
    for(itr = 0; itr < 34; itr++)
    {
        // IMG_USW_Abilities.Confusion@
        special_seg[(111 + itr)] = Far_Reload_Next(special2_lbx_file, itr, g_graphics_cache_seg);
    }

    // load {0,1,2,3,4} from UNITVIEW.LBX

    // UNITBACK small unit backgrn
    unitview_small_background_seg = Far_Reload_Next(unitview_lbx_file, 0, g_graphics_cache_seg);
    // FULLUNIT large unit backgrn
    unitview_large_background_seg = Far_Reload_Next(unitview_lbx_file, 1, g_graphics_cache_seg);
    // BLDBUTBK button background
    unitview_button_background_seg = Far_Reload_Next(unitview_lbx_file, 2, g_graphics_cache_seg);
    // UNITBUTT up arrow
    unitview_up_arrow_seg = Far_Reload_Next(unitview_lbx_file, 3, g_graphics_cache_seg);
    // UNITBUTT down arrow
    unitview_down_arrow_seg = Far_Reload_Next(unitview_lbx_file, 4, g_graphics_cache_seg);

    // load [5,12] from UNITVIEW.LBX
    /*
        UNITDARK dark special borde
        UNITDARK dark special borde
        UNITDARK dark special borde
        UNITDARK dark special borde
        UNITDARK dark special borde
        UNITDARK dark special borde
        UNITDARK dark special borde
        UNITDARK dark special borde
    */
    for(itr = 0; itr < 8; itr++)
    {
        unitview_specials_borders_seg[itr] = Far_Reload_Next(unitview_lbx_file, (5 + itr), g_graphics_cache_seg);
    }

    // load [13,27] from UNITVIEW.LBX
    /*
        SMALICON    sword
        SMALICON    fireball
        SMALICON    mithril sword
        SMALICON    magic sword
        SMALICON    adamantium sword
        SMALICON    bow
        SMALICON    rock
        SMALICON    flame breath
        SMALICON    thrown axe
        SMALICON    defense
        SMALICON    hits
        SMALICON    walking
        SMALICON    fly
        SMALICON    swim
        SMALICON    resistance
    */
    for(itr = 0; itr < 15; itr++)
    {
        unitview_stat_icons_seg[itr] = Far_Reload_Next(unitview_lbx_file, (13 + itr), g_graphics_cache_seg);
    }

    // load [35,49] from UNITVIEW.LBX
    /*
        SMALICON    sword
        SMALICON    fireball
        SMALICON    mithril
        SMALICON    magic sword
        SMALICON    adam
        SMALICON    bow
        SMALICON    rock
        SMALICON    breath
        SMALICON    axe
        SMALICON    shield
        SMALICON    hits
        SMALICON    blank
        SMALICON    blank
        SMALICON    blank
        SMALICON    resist
    */
    for(itr = 0; itr < 15; itr++)
    {
        unitview_stat_gold_icons_seg[itr] = Far_Reload_Next(unitview_lbx_file, (35 + itr), g_graphics_cache_seg);
    }

    _unitlist_background_seg = Far_Reload_Next(unitview_lbx_file, 28, g_graphics_cache_seg);
    _unitlist_bottom_seg = Far_Reload_Next(unitview_lbx_file, 29, g_graphics_cache_seg);

    // UNITVIEW.LBX,  30  BLDBUTB2    bld button backgrn
    IMG_OVL_BuildBtn_BG = Far_Reload_Next(unitview_lbx_file, 30, g_graphics_cache_seg);

    red_button_seg = Far_Reload_Next(backgrnd_lbx_file, 24, g_graphics_cache_seg);

    black_gold1_icon_seg = Far_Reload_Next(backgrnd_lbx_file, 73, g_graphics_cache_seg);
    gold1_icon_seg = Far_Reload_Next(backgrnd_lbx_file, 42, g_graphics_cache_seg);

    // UNITVIEW.LBX,  31  BUILDTAB    left city bld tab
    IMG_CTY_LeftBldTab = Far_Reload_Next(unitview_lbx_file, 31, g_graphics_cache_seg);

    // UNITVIEW.LBX,  32  BUILDTAB    right city bld tab
    IMG_CTY_RightBldTab = Far_Reload_Next(unitview_lbx_file, 32, g_graphics_cache_seg);

    // UNITVIEW.LBX,  33  PORTBORD    portrait border
    IMG_USW_Portrt_Brdr = Far_Reload_Next(unitview_lbx_file, 33, g_graphics_cache_seg);

    // UNITVIEW.LBX,  34  WATERDIA    unit water diamond
    unit_water_diamond_seg = Far_Reload_Next(unitview_lbx_file, 34, g_graphics_cache_seg);

    // CITYSCAP.LBX, 103  BUILDS4     untit base
    unit_grass_diamond_seg = Far_Reload_Next(cityscap_lbx_file, 103, g_graphics_cache_seg);

    /*
        40  CITYICON    food icon
        41  CITYICON    production icon
        42  CITYICON    gold icon
        43  CITYICON    power icon
        44  CITYICON    research icon
    */
    for(itr = 0; itr < 5; itr++)
    {
        city_lil_resource_icon_seg[itr] = Far_Reload_Next(backgrnd_lbx_file, (40 + itr), g_graphics_cache_seg);
    }

    /*
        94  CITYICON    grey lil bread
    */
    city_grey_lil_bread_icon_seg = Far_Reload_Next(backgrnd_lbx_file, 94, g_graphics_cache_seg);

    /*
        88  CITYICO3    10 food
        89  CITYICO3    10 prod
        90  CITYICO3    10 gold
        91  CITYICO3    10 power
        92  CITYICO3    10 research
        93  CITYICO3    10 black gold
    */
    for(itr = 0; itr < 6; itr++)
    {
        city_big_resource_icon_seg[itr] = Far_Reload_Next(backgrnd_lbx_file, (88 + itr), g_graphics_cache_seg);
    }

    /*
        95  CITYICO3    grey big bread
    */
    city_grey_big_bread_icon_seg = Far_Reload_Next(backgrnd_lbx_file, 95, g_graphics_cache_seg);

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Reload_Unit_View_Pictures()", __FILE__, __LINE__);

}

// WZD o052p28
/*
    Loads
        ITEMS.LBX
        ITEMISC.LBX
        not
            ITEMDATA.LBX
            ITEMPOW.LBX

Usage:
    Item Screen / Item View
    Unit View / Unit Statistics Window

*/
void Reload_Item_Pictures(void)
{
    int16_t itr;

    // load all of ITEMS.LBX
    for(itr = 0; itr < 116; itr++)
    {
        item_icons_seg[itr] = Far_Reload_Next(items_lbx_file, itr, g_graphics_cache_seg);
    }

    /*
        ITEMISC.LBX, {0, ..., 36}
        FLICs: ITEMPOWR, ITEMSLOT, ITEMVIEW, ITEMTILE, 
    */

    // ITEMISC.LBX, 000  ITEMPOWR  item pro magic
    // ITEMISC.LBX, 001  ITEMPOWR  item regenerate
    // ITEMISC.LBX, 002  ITEMPOWR  item haste
    // ITEMISC.LBX, 003  ITEMPOWR  item true sight
    // ITEMISC.LBX, 004  ITEMPOWR  item path finding
    // ITEMISC.LBX, 005  ITEMPOWR  item water walking
    // ITEMISC.LBX, 006  ITEMPOWR  item pro evil
    // ITEMISC.LBX, 007  ITEMPOWR  item lion heart
    // ITEMISC.LBX, 008  ITEMPOWR  item invis
    // ITEMISC.LBX, 009  ITEMPOWR  item astral proj
    // ITEMISC.LBX, 010  ITEMPOWR  item endurance
    // ITEMISC.LBX, 011  ITEMPOWR  item rightousness
    // ITEMISC.LBX, 012  ITEMPOWR  item invulnerabil
    // ITEMISC.LBX, 013  ITEMPOWR  item resist elem
    // ITEMISC.LBX, 014  ITEMPOWR  item pro elements
    // ITEMISC.LBX, 015  ITEMPOWR  item cloak of fear
    // ITEMISC.LBX, 016  ITEMPOWR  item flight
    // ITEMISC.LBX, 017  ITEMPOWR  item resist magic
    // ITEMISC.LBX, 018  ITEMPOWR  item merging
    for(itr = 0; itr < 19; itr++)
    {
        item_power_icons_seg[itr] = Far_Reload_Next(itemisc_lbx_file, itr, g_graphics_cache_seg);
    }

    // ITEMISC.LBX, 033  ITEMPOWR  item dispel evil
    // ITEMISC.LBX, 034  ITEMPOWR  item giant str
    // ITEMISC.LBX, 035  ITEMPOWR  item guardian wind
    item_power_icons_seg[19] = Far_Reload_Next(itemisc_lbx_file, 33, g_graphics_cache_seg);
    item_power_icons_seg[20] = Far_Reload_Next(itemisc_lbx_file, 34, g_graphics_cache_seg);
    item_power_icons_seg[21] = Far_Reload_Next(itemisc_lbx_file, 35, g_graphics_cache_seg);

    // ITEMISC.LBX, 019  ITEMSLOT  sword
    // ITEMISC.LBX, 020  ITEMSLOT  bow
    // ITEMISC.LBX, 021  ITEMSLOT  weapon/staff
    // ITEMISC.LBX, 022  ITEMSLOT  wand
    // ITEMISC.LBX, 023  ITEMSLOT  misc
    // ITEMISC.LBX, 024  ITEMSLOT  armor
    item_slot_icons_seg[0] = Far_Reload_Next(itemisc_lbx_file, 19, g_graphics_cache_seg);
    item_slot_icons_seg[1] = Far_Reload_Next(itemisc_lbx_file, 20, g_graphics_cache_seg);
    item_slot_icons_seg[2] = Far_Reload_Next(itemisc_lbx_file, 21, g_graphics_cache_seg);
    item_slot_icons_seg[3] = Far_Reload_Next(itemisc_lbx_file, 22, g_graphics_cache_seg);
    item_slot_icons_seg[4] = Far_Reload_Next(itemisc_lbx_file, 24, g_graphics_cache_seg);
    item_slot_icons_seg[5] = Far_Reload_Next(itemisc_lbx_file, 23, g_graphics_cache_seg);

    // ITEMISC.LBX, 025  ITEMVIEW  item view backgrnd
    // ITEMISC.LBX, 026  ITEMVIEW  item view bullet
    item_view_background_seg = Far_Reload_Next(itemisc_lbx_file, 25, g_graphics_cache_seg);
    item_view_bullet_seg = Far_Reload_Next(itemisc_lbx_file, 26, g_graphics_cache_seg);

    // ITEMISC.LBX, 027  ITEMTILE  sword (unit view)
    // ITEMISC.LBX, 028  ITEMTILE  bow   (unit view)
    // ITEMISC.LBX, 029  ITEMTILE  weapon/staff (uv)
    // ITEMISC.LBX, 030  ITEMTILE  wand  (unit view)
    // ITEMISC.LBX, 031  ITEMTILE  misc  (unit view)
    // ITEMISC.LBX, 032  ITEMTILE  armor (unit view)
    itemtile_icons_seg[0] = Far_Reload_Next(itemisc_lbx_file, 27, g_graphics_cache_seg);
    itemtile_icons_seg[1] = Far_Reload_Next(itemisc_lbx_file, 28, g_graphics_cache_seg);
    itemtile_icons_seg[2] = Far_Reload_Next(itemisc_lbx_file, 29, g_graphics_cache_seg);
    itemtile_icons_seg[3] = Far_Reload_Next(itemisc_lbx_file, 30, g_graphics_cache_seg);
    itemtile_icons_seg[4] = Far_Reload_Next(itemisc_lbx_file, 32, g_graphics_cache_seg);
    itemtile_icons_seg[5] = Far_Reload_Next(itemisc_lbx_file, 31, g_graphics_cache_seg);

}

// WZD o052p29
void Reload_Small_Spellbook_Pictures(void)
{
    int16_t itr = 0;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Reload_Small_Spellbook_Pictures()", __FILE__, __LINE__);

    // SPECIAL2.LBX, 034  SMLBOOK
    // SPECIAL2.LBX, 035  BCORNERS
    // SPECIAL2.LBX, 036  BCORNERS

    _spellbook_small_seg              = Far_Reload_Next(special2_lbx_file, 34, g_graphics_cache_seg);
    _spellbook_small_left_corner_seg  = Far_Reload_Next(special2_lbx_file, 35, g_graphics_cache_seg);
    _spellbook_small_right_corner_seg = Far_Reload_Next(special2_lbx_file, 36, g_graphics_cache_seg);

    // SPECIAL2.LBX, 037  BOOKSYMB
    // SPECIAL2.LBX, 038  BOOKSYMB
    // SPECIAL2.LBX, 039  BOOKSYMB
    // SPECIAL2.LBX, 040  BOOKSYMB
    // SPECIAL2.LBX, 041  BOOKSYMB
    // SPECIAL2.LBX, 042  BOOKSYMB

    for(itr = 0; itr <= 5; itr++)
    {
        _spellbook_small_symbols[itr] = Far_Reload_Next(special2_lbx_file, (37 + itr), g_graphics_cache_seg);
    }

    // SPECIAL2.LBX, 043  SMALTEXT

    _spellbook_small_text = Far_Reload_Next(special2_lbx_file, 43, g_graphics_cache_seg);

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Reload_Small_Spellbook_Pictures()", __FILE__, __LINE__);

}


// WZD o052p30
void Cache_Graphics_Overland(void)
{
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Cache_Graphics_Overland()", __FILE__, __LINE__);
    Reset_Graphics_Cache();
    Reload_Unit_Figures();  // Far_Reload_Next(); UNITS_.LBX, _unit_type_table, GFX_Swap_Seg
    Reload_Item_Pictures();
    Reload_Cityscape_Graphics_Cache();
    Reload_City_Screen_Pictures();
    Reload_Small_Spellbook_Pictures();
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Cache_Graphics_Overland()", __FILE__, __LINE__);
}

// WZD o052p31
void Cache_Graphics_Things(void)
{
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Cache_Graphics_Things()", __FILE__, __LINE__);
    Reset_Graphics_Cache();
    Reload_Unit_View_Pictures();
    Reload_Item_Pictures();
    Reload_Cityscape_Graphics_Cache();
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Cache_Graphics_Things()", __FILE__, __LINE__);
}

// WZD o052p32
/*
Load graphics for 'Unit List Window'
    ...resets GFX_Swap_Seg

XREF:
    j_U_GFX_Swap_Units()
        Unit_List_Window()
*/
void Cache_Graphics_Unit_List_Window(void)
{
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Cache_Graphics_Unit_List_Window()", __FILE__, __LINE__);
    Reset_Graphics_Cache();
    Reload_Unit_Figures();
    Reload_Unit_View_Pictures();
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Cache_Graphics_Unit_List_Window()", __FILE__, __LINE__);
}


// WZD o052p33
/*
; resets the GFX_Swap_Seg allocation, then calls an
; empty loader function
; (data likely moved during development)
; Attributes: bp-based frame*/
/*

XREF:
    j_U_GFX_Swap_Empty()
        Load_Diplomacy_Screen()
*/
void Cache_Graphics_Diplomacy(void)
{
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Cache_Graphics_Diplomacy()", __FILE__, __LINE__);
    Reset_Graphics_Cache();
    o052p26_empty_function();
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Cache_Graphics_Diplomacy()", __FILE__, __LINE__);
}


// WZD o052p34
void Cache_Graphics_Combat(void)
{
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Cache_Graphics_Combat()", __FILE__, __LINE__);
    Reset_Graphics_Cache();
    Reload_Combat_Graphics_Cache();
    Reload_Small_Spellbook_Pictures();
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Cache_Graphics_Combat()", __FILE__, __LINE__);
}



/*
    WIZARDS.EXE ovr053 holds only these two empty functions
*/

// WZD o053p01
/* OGBUG: dead code -- no caller */
void o053p01_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}


// WZD o053p02
/* OGBUG: dead code -- no caller */
void o053p02_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}
