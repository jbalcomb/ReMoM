/*
    WIZARDS.EXE
    ovr057
    ovr058
    ovr061
    ovr062
    ovr063
    ovr064
    ovr095
    ovr097

¿ MoO2  Module: SHIPSTK ?

*/

#include "../../STU/src/STU_DBG.h"    /* DBG_debug_flag, DBG_TST_* */
#include "../../STU/src/STU_LOG.h"

#include "../../MoX/src/MOM_DEF.h"
#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/capture.h"  /* CLAUDE: Check_Release_Version() */
#include "../../MoX/src/random.h"  /* CLAUDE: Random() */
#include "Integrity_Check.h"  /* CLAUDE: Integrity_Checkpoint() */
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/Input.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/LOADSAVE.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_SET.h"  /* magic_set */
#include "../../MoX/src/SOUND.h"
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/special.h"
#include "../../MoX/src/Util.h"  /* Set_Bit_Field() */

#include "COMBINIT.h"
#include "Outpost.h"
#include "RACETYPE.h"  /* rt_Nature .. rt_Death */
#include "TerrType.h"
#include "Terrain.h"
#include "UNITTYPE.h"
#include "AdvsrScr.h"
#include "LOADER.h"
#include "MOM_SCR.h"
#include "MainScr_Maps.h"
#include "NEXTTURN.h"
#include "SCastScr.h"  /* Get_Square_Draw_Coords() */
#include "SETTLE.h"
#include "Spellbook.h"
#include "UNITSTK.h"
#include "UnitList.h"
#include "UnitMove.h"
#include "UnitStat.h"
#include "UnitView.h"
#include "WZD_o059.h"
#include "WZD_o143.h"
#include "WZD_o108.h"  /* CLAUDE: o108p03_empty_function() */
#include "WZD_o146.h"  /* CLAUDE: o146p04_empty_function() */
#include "CITYCALC.h"
#include "CityScr.h"
#include "City_ovr55.h"
#include "Combat.h"
#include "Explore.h"
#include "Lair.h"

#include "../../ext/stu_compat.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../../platform/include/Platform.h"
#include "../../platform/include/Platform_Perf.h"  /* CLAUDE: Perf_Live_Get_Display_Lines() -- FR10 on-screen readout */

#include "../../STU/src/STU_GARB.h"  /* Stack_Garbage(), Stack_Garbage_Range() */  /* CLAUDE */

#include "MainScr.h"



// dseg:2E10                                                 BEGIN: Main Screen

// WZD dseg:2E10
// int16_t CRP_DBG_Alt_K_State = ST_FALSE;
/* CLAUDE */  /* toggled by Main_Screen()'s Alt-K debug hot-key; nothing in WIZARDS reads it */
int16_t DBG_Alt_K_State = ST_FALSE;
// WZD dseg:2E12
int16_t DBG_Alt_A_State = ST_FALSE;
// WZD dseg:2E14
int16_t _given_chance_to_rename_home_city = ST_FALSE;
// WZD dseg:2E16
// hotkey_MainScrn_X db 'X'

// WZD dseg:2E16                                                 the 4 above maybe are DBG ?
// WZD dseg:2E16                                                 below here, maybe compiler added as encountered?

// WZD dseg:2E17
char empty_string__ovr057[] = "";
// WZD dseg:2E18
/* CLAUDE */ char cnst_HOTKEY_S1[] = "!";
// WZD dseg:2E1A
/* CLAUDE */ char cnst_HOTKEY_S2[] = "@";
// WZD dseg:2E1C
/* CLAUDE */ char cnst_HOTKEY_S3[] = "#";
// WZD dseg:2E1E
/* CLAUDE */ char cnst_HOTKEY_C_2[] = "C";
// WZD dseg:2E20
/* CLAUDE */ char cnst_HOTKEY_T[] = "T";
// WZD dseg:2E22
char hotkey_NextTurn[] = "N";
// WZD dseg:2E24
char hotkey_PlaneButton[] = "P";
// WZD dseg:2E26
/* CLAUDE */ char cnst_HOTKEY_Q[] = "Q";
// WZD dseg:2E28
/* CLAUDE */ char cnst_HOTKEY_U[] = "U";
/* CLAUDE */ char str_hotkey_X__ovr057[] = "X";
/* CLAUDE */ char str_hotkey_K__ovr057[] = "K";
/* CLAUDE */ char str_hotkey_D__ovr057[] = "D";
/* CLAUDE */ char str_hotkey_W__ovr057[] = "W";
/* CLAUDE */ char str_hotkey_B__ovr057[] = "B";
/* CLAUDE */ char str_status_G__MainScr[] = "G";
/* CLAUDE */ char str_A_space__MainScr[] = "A ";
/* CLAUDE */ char str_prevents_entering_city__MainScr[] = " prevents your troops from entering the city.";
/* CLAUDE */ char str_half__MainScr[] = ".5";

// WZD dseg:2E2A
// cnst_HOTKEY_Home dw KP_Home
// enum Key_Press  KP_Home  = 1Ah
char cnst_HOTKEY_Home[] = { ST_KEY_LEFTUP, 0 };
// WZD dseg:2E2C
// cnst_HOTKEY_Up dw KP_Up
// enum Key_Press  KP_Up  = 3
char cnst_HOTKEY_Up[] = { ST_KEY_UP, 0 };
// WZD dseg:2E2E
// cnst_HOTKEY_PgUp dw KP_PgUp
// enum Key_Press  KP_PgUp  = 19h
char cnst_HOTKEY_PgUp[] = { ST_KEY_RIGHTUP, 0 };
// WZD dseg:2E30
// cnst_HOTKEY_Left dw KP_Left
// enum Key_Press  KP_Left  = 1
char cnst_HOTKEY_Left[] = { ST_KEY_LEFT, 0 };
// WZD dseg:2E32
// cnst_HOTKEY_Right dw KP_Right
// enum Key_Press  KP_Right  = 2
char cnst_HOTKEY_Right[] = { ST_KEY_RIGHT, 0 };
// WZD dseg:2E34
// cnst_HOTKEY_End dw KP_End
// enum Key_Press  KP_End  = 1Ch
char cnst_HOTKEY_End[] = { ST_KEY_LEFTDOWN, 0 };
// WZD dseg:2E36
// cnst_HOTKEY_Down dw KP_Down
// enum Key_Press  KP_Down  = 4
char cnst_HOTKEY_Down[] = { ST_KEY_DOWN, 0 };
// WZD dseg:2E38
// cnst_HOTKEY_PgDn dw KP_PgDn
// enum Key_Press  KP_PgDn  = 1Dh
char cnst_HOTKEY_PgDn[] = { ST_KEY_RIGHTDOWN, 0 };

// WZD dseg:2E3A
// cnst_HOTKEY_F10 dw KP_F10
char cnst_HOTKEY_F10[] = { ST_KEY_F10, 0 };
// WZD dseg:2E3C
// cnst_HOTKEY_F1 dw KP_F1
char cnst_HOTKEY_F1[] = { ST_KEY_F1, 0 };
// WZD dseg:2E3E
// cnst_HOTKEY_F2 dw KP_F2
char cnst_HOTKEY_F2[] = { ST_KEY_F2, 0 };
// WZD dseg:2E40
// cnst_HOTKEY_F3 dw KP_F3
char cnst_HOTKEY_F3[] = { ST_KEY_F3, 0 };
// WZD dseg:2E42
// cnst_HOTKEY_F4 dw KP_F4
char cnst_HOTKEY_F4[] = { ST_KEY_F4, 0 };
// WZD dseg:2E44
// cnst_HOTKEY_F5 dw KP_F5
char cnst_HOTKEY_F5[] = { ST_KEY_F5, 0 };
// WZD dseg:2E46
// cnst_HOTKEY_F6 dw KP_F6
char cnst_HOTKEY_F6[] = { ST_KEY_F6, 0 };
// WZD dseg:2E48
// cnst_HOTKEY_F7 dw KP_F7
char cnst_HOTKEY_F7[] = { ST_KEY_F7, 0 };
// WZD dseg:2E4A
// cnst_HOTKEY_F8 dw KP_F8
char cnst_HOTKEY_F8[] = { ST_KEY_F8, 0 };
// WZD dseg:2E4C
// cnst_HOTKEY_F9 dw KP_F9
char cnst_HOTKEY_F9[] = { ST_KEY_F9, 0 };
// WZD dseg:2E4E
// cnst_HOTKEY_K db 'K',0
// WZD dseg:2E50
char hotkey_ArmiesButton[] = "A";
// WZD dseg:2E52
char aYouMayNotThrowAnySp[] = "You may not throw any spells while you are banished.  There are at least ";
// WZD dseg:2E9C
char aTurnsRemainingUntil[] = " turns remaining until you may return.";
// WZD dseg:2EC3
char _msg_not_enough_food_units_will_die[] = "Some units do not have enough food and will die unless you allocate more farmers in a city.  Do you wish to allow them to die?";
// WZD dseg:2F42
char cstrWarnNoPlaneMove[] = "The selected units cannot move on this plane.";
// WZD dseg:2F70
// aTurn_1 db 'turn',0
/* CLAUDE */  /* WIZARDS.lst: cstr_Turn_DBG db 'turn',0 - the label for Main_Screen()'s Alt-A PSTRM() turn readout */
char cstr_Turn_DBG[] = "turn";

/* CLAUDE */  /* WZD dseg:9920 (MOM_DAT range); toggled by Main_Screen()'s Alt-T debug hot-key; nothing in WIZARDS reads it */
// int16_t DBG_Alt_T_State = ST_FALSE;
/* CLAUDE */  /* moved to MOM_DAT.c */

// WZD dseg:2F75 cnst_HOTKEY_D db 'D',0
// WZD dseg:2F77 cnst_HOTKEY_W db 'W',0
// WZD dseg:2F79 cnst_HOTKEY_B_2 db 'B',0
// WZD dseg:2F7B 
char hotkey_GameButton[] = "G";
// WZD dseg:2F7D 
char hotkey_SpellsButton[] = "S";
// WZD dseg:2F7F 
char hotkey_MagicButton[] = "M";
// WZD dseg:2F81 
char hotkey_InfoButton[] = "I";






// WZD dseg:2F84                                                 BEGIN:  ovr058 - Initialized Data

// WZD dseg:2F84
int16_t m_background_music_ctr = 0;

// WZD dseg:2F86
char music_lbx_file__ovr058[] = "MUSIC";

// WZD dseg:2F86                                                 END:  ovr058 - Initialized Data












// WZD dseg:305B  align 2

// WZD dseg:305C                                                 ? BEGIN: Draw Unit Window ?

// WZD dseg:305C 
// XREF: Draw_Unit_Window(); Draw_Unit_Attributes();
int16_t unit_weapon_type_animation_count;
// WZD dseg:305E
// XREF:: UNIT_Draw_UE_Outline(); Cycle_Unit_Enchantment_Animation(); LBX_IMG_UE_Outline();
int16_t unit_enchantment_animation_count;
// WZD dseg:3060
int16_t unit_enchantment_animation_flag;  


// WZD  dseg:31AE
char cnst_Moves[] = "Moves:";





// WZD dseg:C03E                                                 ¿ BEGIN:  ovr057 - Uninitialized Data  (Main_Screen) ?

// WZD dseg:C03E
/* OGBUG */  /* write-only: Main_Screen() sets it to 0 and nothing in WIZARDS reads it */
int16_t niu_overland_var_2;
// WZD dseg:C040
/* OGBUG */  /* never set TRUE; its only use is Main_Screen()'s if(!= ST_TRUE) { = ST_FALSE; } */
int16_t niu_overland_flag_4;
// WZD dseg:C042
/* set TRUE by Main_Screen(), Next_Idle_Stack() and Set_Stack_Action(); Move_Stack() consumes it and clears _move_stack_hook_called */
int16_t _stack_selection_changed;
// WZD dseg:C044
/* Move_Stack() calls o058p03_empty_function() while this is FALSE; nothing in WIZARDS ever sets it TRUE, so the hook runs on every move */
int16_t _move_stack_hook_called;
/* OGBUG */  /* niu_map_screen_field_1..4 (CRP_OVL_UU_Control_1..4 in the listing) are write-only: Add_Main_Map_Fields(), Add_Road_Build_Fields() and Add_Spell_Casting_Fields() set them to INVALID_FIELD and nothing in WIZARDS reads them */
// WZD dseg:C046
int16_t niu_map_screen_field_1;
// WZD dseg:C048
int16_t niu_map_screen_field_2;
// WZD dseg:C04A
int16_t niu_map_screen_field_3;
// WZD dseg:C04C
int16_t niu_map_screen_field_4;

// WZD dseg:C04E
/*
; set to indicate any extra action possible for the
; selected stack
;   -1: no extra action possible
;    0: road building possible
;    1: settling possible
;    2: purifying possible
;    9: melding possible
*/
int16_t special_action_flag;

// WZD dseg:C050
int16_t _next_turn_button;
// WZD dseg:C052
int16_t g_unit_window_fields[MAX_STACK];
// WZD dseg:C064
/* OGBUG */  /* Next_Idle_Stack() sets it TRUE when the next unit is on a GOTO; its only read is Main_Screen()'s if(!= ST_TRUE) { = ST_FALSE; } */
int16_t niu_next_stack_has_goto;

// WZD dseg:C066
int16_t _active_stack_path_length;
// MoM_Data  // WZD dseg:C068 
// MoM_Data  /*
// MoM_Data  ; set to 0 after display-sorting the active stack
// MoM_Data  ; set to 1 if road-building, but the unit is not on any of the plotted line squares (before returning)
// MoM_Data  ; set to 1 if road-building, and squares left to do
// MoM_Data  ; set to 1 if moving with path left to go
// MoM_Data  */
// MoM_Data  int16_t _active_stack_has_path;



// WZD dseg:C06A
int16_t _done_button;
// WZD dseg:C06C
int16_t _wait_button;
// WZD dseg:C06E
int16_t _patrol_button;
// WZD dseg:C070
int16_t _special_button;
// WZD dseg:C072
int16_t _plane_button;
// WZD dseg:C074
int16_t _info_button;
// WZD dseg:C076
int16_t _magic_button;
// WZD dseg:C078
int16_t _cities_button;
// WZD dseg:C07A
int16_t _armies_button;
// WZD dseg:C07C
int16_t _spells_button;
// WZD dseg:C07E
int16_t _game_button;

// WZD dseg:C080 dw 0
// WZD dseg:C082 _unit_window_start_y dw 0
// WZD dseg:C084 _unit_window_start_x dw 0
// WZD dseg:C086 _reduced_map_seg dw 0
// WZD dseg:C088 
/* OGBUG: dead store -- write-only: Main_Screen() and Reset_Main_Map_Screen() set it to 1 and nothing in WIZARDS reads it */
int16_t main_screen_flag;

// WZD dseg:C08A
/*
; the current power-based background music track index
*/
int16_t m_background_music_num;

// WZD dseg:C08C word_42B2C dw 0


// WZD dseg:C08E
/*
    movement_points_to_use
    set by
        WZD o063p12 Active_Stack_Moves()
        WZD o063p13 Stack_Moves()
        WZD o097p04 Army_Moves2()
*/
int16_t stack_moves;
    // XREF  Active_Stack_Moves+D3      mov     ax, [stack_moves]                
    // XREF  Active_Stack_Moves:@@Done  mov     [stack_moves], _SI_MovementPoints
    // XREF  Army_Moves2+A3        mov     ax, [stack_moves]                
    // XREF  Army_Moves2:loc_7E717 mov     [stack_moves], si                
    // XREF  Stack_Moves+132              mov     [stack_moves], ax                
    // XREF  Stack_Moves+135              mov     ax, [stack_moves]                


int16_t main_screen_loaded = ST_FALSE;





char cstr_1st5[] = " !\"$#";
char cstr_ABC[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
char cstr_WarGames[] = "WOULD YOU LIKE TO PLAY A GAME?";



// WZD dseg:3062

/*
    ¿ 2-D Array ?
    not just for enchentments
    more like 'magic realm outline'
    enchantment_outline_colors[magic_realm][animation_count]

array used for color outline for enchanted units and powered items

5 magic realms {Chaos, Death, Life, Nature, Sorcery}

8 animation stages

// ? 3 colors for each stages ?
// 5 * 8 * 3 = 120

*/
uint8_t enchantment_outline_colors[5][8][8] =
{
    {
        { 45, 44, 43, 42, 41, 42, 43, 44 },
        { 44, 43, 42, 41, 42, 43, 44, 45 },
        { 43, 42, 41, 42, 43, 44, 45, 44 },
        { 42, 41, 42, 43, 44, 45, 44, 43 },
        { 41, 42, 43, 44, 45, 44, 43, 42 },
        { 42, 43, 44, 45, 44, 43, 42, 41 },
        { 43, 44, 45, 44, 43, 42, 41, 42 },
        { 44, 45, 44, 43, 42, 41, 42, 43 }
    },
    {
        { 36, 35, 34, 33, 32, 33, 34, 35 },
        { 35, 34, 33, 32, 33, 34, 35, 36 },
        { 34, 33, 32, 33, 34, 35, 36, 35 },
        { 33, 32, 33, 34, 35, 36, 35, 34 },
        { 32, 33, 34, 35, 36, 35, 34, 33 },
        { 33, 34, 35, 36, 35, 34, 33, 32 },
        { 34, 35, 36, 35, 34, 33, 32, 33 },
        { 35, 36, 35, 34, 33, 32, 33, 34 }
    },
    {
        { 11, 12, 13, 14, 15, 14, 13, 12 },
        { 12, 13, 14, 15, 14, 13, 12, 11 },
        { 13, 14, 15, 14, 13, 12, 11, 12 },
        { 14, 15, 14, 13, 12, 11, 12, 13 },
        { 15, 14, 13, 12, 11, 12, 13, 14 },
        { 14, 13, 12, 11, 12, 13, 14, 15 },
        { 13, 12, 11, 12, 13, 14, 15, 14 },
        { 12, 11, 12, 13, 14, 15, 14, 13 }
    },
    {
        { 68, 67, 66, 65, 64, 65, 66, 67},
        { 67, 66, 65, 64, 65, 66, 67, 68},
        { 66, 65, 64, 65, 66, 67, 68, 67},
        { 65, 64, 65, 66, 67, 68, 67, 66},
        { 64, 65, 66, 67, 68, 67, 66, 65},
        { 65, 66, 67, 68, 67, 66, 65, 64},
        { 66, 67, 68, 67, 66, 65, 64, 65},
        { 67, 68, 67, 66, 65, 64, 65, 66}
    },
    {
        { 100, 99, 98, 97, 96, 97, 98, 99 },
        { 99, 98, 97, 96, 97, 98, 99, 100 },
        { 98, 97, 96, 97, 98, 99, 100, 99 },
        { 97, 96, 97, 98, 99, 100, 99, 98 },
        { 96, 97, 98, 99, 100, 99, 98, 97 },
        { 97, 98, 99, 100, 99, 98, 97, 96 },
        { 98, 99, 100, 99, 98, 97, 96, 97 },
        { 99, 100, 99, 98, 97, 96, 97, 98 }
    }
};



// WZD dseg:31A2
char cstr_GP[] = "GP";
// WZD dseg:31A5
char cstr_MP[] = "MP";

// WZD dseg:31A3 50 00                   UNIT_Purifying_Mark db 'P',0
// WZD dseg:31A8 42 00                   UNIT_Building_Mark db 'B',0
// WZD dseg:31AA 47 00                   UNIT_Going_Mark db 'G',0
// WZD dseg:31AC 43 00                   UNIT_Unk_C_Mark db 'C',0
// WZD dseg:31AE 4D 6F 76 65 73 3A 00    cnst_Moves db 'Moves:',0
// WZD dseg:31B5 00                      db    0
/*
    ? BEGIN: Draw_Summary_Window ?
*/
// WZD dseg:31B6
char cstr_Gold[] = "Gold";
// WZD dseg:31BB
char cstr_Food[] = "Food";
// WZD dseg:31C0
char cstr_Mana[] = "Mana";
// WZD dseg:31C5
char cstr_Conjunction[] = "Conjunction";
// WZD dseg:31D1
char cstr_Bad_Moon[] = "Bad Moon";
// WZD dseg:31DA
char cstr_Good_Moon[] = "Good Moon";
// WZD dseg:31E4
char cstr_Mana_Short[] = "Mana Short";
/*
    ? END: Draw_Summary_Window ?
*/
// WZD dseg:31EF 00                      db    0
// WZD dseg:31F0 00                      db    0



// How did I get to duplicating these here/Mox_Data?
// MoX_Data  // WZD dseg:BD86
// MoX_Data  int16_t map_plane;
// WZD dseg:BD88
int16_t map_y;
// WZD dseg:BD8A
int16_t map_x;
// WZD dseg:BD8C
int16_t player_idx;






// WZD dseg:942E
// MoM_Data  SAMB_ptr main_lilevent_icons[6];
// XREF: Load_Main_Screen_Pictures()
// MAIN.LBX,{59,60,61,62,63,64}  LILEVENT  {blue, red, grn, bad, good, short}


// WZD dseg:947E
int16_t mana_staff_lock_flag;
// WZD dseg:9480
int16_t research_staff_lock_flag;
// WZD dseg:9482
int16_t skill_staff_lock_flag;



// WZD dseg:9548  IMG_OVL_BuildBtn_BG  ; DATA XREF: Reload_Unit_View_Pictures() ; appended reserved EMM header in GFX_Swap_Seg
// WZD dseg:954A  IMG_WIZ_BookBinders dw 12h dup(0)  ; DATA XREF: sub_6343B()
// WZD dseg:956E
// MoM_Data  SAMB_ptr mirror_screen_background_seg;
// XREF: Load_Main_Screen_Pictures(); sub_62BBC()
// ; single-loaded image
// WZD dseg:9570 IMG_ArmyScrn_Ok  ; DATA XREF: Armies_Screen(); sub_58CD2(); sub_598F1(); 2 frame image (normal - clicked)


// WZD dseg:95F2
// MoM_Data  SAMB_ptr goto_booty_icon;
// MAIN.LBX,50  GOTO        goto booty



// WZD dseg:973E
int16_t _minimap_grid_field;
// WZD dseg:9740
int16_t _main_map_grid_field;
// WZD dseg:9742
// int16_t _minimap_grid_x;
int64_t _minimap_grid_x;
// WZD dseg:9744
// int16_t _minimap_grid_y;
int64_t _minimap_grid_y;

// WZD dseg:9746 map_window_pixel_y dw 0
// WZD dseg:9748 map_window_pixel_x dw 0
/* OGBUG: dead store -- the pixel position of the map window (_prev_world_x / _prev_world_y times SQUARE_WIDTH / SQUARE_HEIGHT); WIZARDS.EXE stores it in six functions (Init_Overland, Bring_Square_Into_View, Scroll_Map_If_Square_On_Edge, Draw_Maps, Center_Map, Center_City_Map) and only ever adds to or subtracts from it, never reads it */
// WZD dseg:9746
int16_t map_window_pixel_y;
// WZD dseg:9748
int16_t map_window_pixel_x;


// WZD dseg:974A
// MoM_Data  int16_t _prev_world_y;
// WZD dseg:974C
// MoM_Data  int16_t _prev_world_x;

// WZD dseg:974E
/*
TODO  explain why int64_t here  */  /* CLAUDE */  /* OG: a word; ReMoM: int64_t because Add_Grid_Field() takes int64_t * -- s_Field.Param3 / Param4 are int64_t so they can hold a 64-bit pointer, and Draw_Field() / Scan_Input() write the grid square through it */
// int16_t _main_map_grid_x;
int64_t _main_map_grid_x;
// WZD dseg:9750 
int64_t _main_map_grid_y;







// WZD dseg:998C 00 00                   GUI_SmallWork_IMG@ dw 0                 ; 96h LBX_Alloc_Space paragraphs
// WZD dseg:998E 00 00                   gsa_Sandbox dw 0                        ; 203h + 11F8h LBX_Alloc_Space paragraphs
// WZD dseg:9990 00 00                   _current_screen dw 0
// WZD dseg:9992 00 00                   GrowOutFrames dw 0
// WZD dseg:9994 00 00                   GrowOutTop dw 0
// WZD dseg:9996 00 00                   GrowOutLeft dw 0
// WZD dseg:9998 00 00 00 00             TBL_Events dd 0                         ; 7 LBX_Alloc_Space paragraphs (112 bytes)

// WZD dseg:999C
// uint16_t g_ActiveStack_UnitCount = 0;
// _unit_stack_count = 0;
// WZD dseg:999E
// struct STK_UNIT UNIT_Stack[9];



/*
                                        ¿ BEGIN: ovr052 Init_Terrain() ?
*/
// WZD dseg:CB5E                                                 ovr052

// WZD dseg:CB5E
// MAPBACK.LBX  93  WARPED  warped mask
SAMB_ptr node_warped_seg;                // ; reserved EMM header pointer for a single image

// WZD dseg:CB60
/* CLAUDE */  /* the DEDU: no -- also Draw_Map_Cities_In_Map_Window() and Draw_Map_Nodes() (MainScr_Maps.c); LOADER.c allocates it */
/*
DEDU  ¿ only used in Draw_Map_Cities() and Draw_Map_Towers() ?
*/
SAMB_ptr map_square_scratchpad_seg;               // alloc in Init_Terrain  // ; 70 * 16 = 1120 bytes

// WZD dseg:CB62
SAMB_ptr hunters_lodge_seg;                 // ; single-loaded image, called "hunter's lodge"

// WZD dseg:CB64
SAMB_ptr IMG_OVL_Nightshade;                // ; reserved EMM header pointer for a single image

// WZD dseg:CB66
SAMB_ptr IMG_OVL_WildGame;                  // ; reserved EMM header pointer for a single image

// WZD dseg:CB68
/* OGBUG: unused -- Init_Terrain() loads MAPBACK.LBX entry 87 ("mine") into it; nothing reads it */
SAMB_ptr mine_seg;

// WZD dseg:CB6A
SAMB_ptr IMG_OVL_Corruption;                // ; reserved EMM header pointer for a single image

// WZD dseg:CB6C
/* OGBUG: unused -- Init_Terrain() loads MAPBACK.LBX entry 76 into it; nothing reads it */
SAMB_ptr mud_seg;

// WZD dseg:CB6E
/*
    load in Init_Terrain()
    MAPBACK.LBX  78-86
    SITES - coal, iron, silver, gold, gems, mithril, adamantium, quork, crysx
*/
SAMB_ptr mineral_site_segs[10];  // ¿ loops from 1 to 10 ?


// WZD dseg:CB80 00                                              db    0
// WZD dseg:CB81 00                                              db    0

// WZD dseg:CB82 
SAMB_ptr node_auras_seg[5];               // ; array of 5 reserved EMM header pointers for  ; 6 frame animations

// WZD dseg:CB8C 00                                              db    0
// WZD dseg:CB8D 00                                              db    0
// WZD dseg:CB8E
/* OGBUG: unused -- Init_Terrain() loads MAPBACK.LBX entry 88 ("lumber camp") into it; nothing reads it */
SAMB_ptr lumber_camp_seg;

// WZD dseg:CB90
SAMB_ptr node_warp_scratchpad_seg;                // ; used to save and manipulate the square graphics to ; display the warp node effect


// WZD dseg:CB92
SAMB_ptr _unit_colored_backgrounds_seg[6];  // load in Init_Terrain() ovr052

// WZD dseg:CB92                                                                                         ; DATA XREF: Init_Terrain
// WZD dseg:CB92                                                                                         ; array of 6 reserved EMM header pointers
// WZD dseg:CB92                                                                                         ; (1 per banner color)
// WZD dseg:CB9E 00                                              db    0
// WZD dseg:CB9F 00                                              db    0

// WZD dseg:CBA0
SAMB_ptr eroads_seg[8];                     // ; array of 8 reserved EMM header pointers  ; for 6 frame animations  ; clockwise 1-connection e.roads starting up
// WZD dseg:CBB0
SAMB_ptr eroad_lone_seg;                    // ; reserved EMM header pointer for a 6 frame animation  ; no connection enchanted road
// WZD dseg:CBB0
SAMB_ptr roads_seg[8];                      // ; reserved EMM header pointer for a 6 frame animation  ; no connection enchanted road
// WZD dseg:CBB2
SAMB_ptr road_lone_seg;                     // ; array of 8 reserved EMM header pointers  ; clockwise 1-connection roads starting up

// WZD dseg:CBC4
SAMB_ptr IMG_OVL_EZ_Cave;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBC6
SAMB_ptr IMG_OVL_EZ_Dung;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBC8
SAMB_ptr IMG_OVL_EZ_ATmpl;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBCA
SAMB_ptr IMG_OVL_EZ_AKeep;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBCC
SAMB_ptr IMG_OVL_EZ_MLair;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBCE
SAMB_ptr IMG_OVL_EZ_Ruins;                   // ; reserved EMM header pointer for a single image
// WZD dseg:CBD0
SAMB_ptr IMG_OVL_EZ_FTmpl;                   // ; reserved EMM header pointer for a single image

// WZD dseg:CBD2 00 00                                           word_43672 dw 0

// WZD dseg:CBD4
SAMB_ptr tower_unowned_seg;                 // ; reserved EMM header pointer for a single image

// WZD dseg:CBD6
SAMB_ptr tower_owned_seg;                   // ; reserved EMM header pointer for a single image

// WZD dseg:CBD8
SAMB_ptr IMG_OVL_Walled_City;               // ; reserved EMM header pointer for a 5 frame image

// WZD dseg:CBDA
SAMB_ptr IMG_OVL_NoWall_City;               // ; reserved EMM header pointer for a 5 frame image

// WZD dseg:CBDC 00                                              db    0
// WZD dseg:CBDD 00                                              db    0
// WZD dseg:CBDE 00                                              db    0
// WZD dseg:CBDF 00                                              db    0
// WZD dseg:CBE0 00                                              db    0
// WZD dseg:CBE1 00                                              db    0
// WZD dseg:CBE2 00                                              db    0
// WZD dseg:CBE3 00                                              db    0
// WZD dseg:CBE4 00                                              db    0
// WZD dseg:CBE5 00                                              db    0
// WZD dseg:CBE6 00                                              db    0
// WZD dseg:CBE7 00                                              db    0
// WZD dseg:CBE8 00                                              unk_43688 db    0
// WZD dseg:CBE9 00                                              db    0
// WZD dseg:CBEA 00                                              db    0
// WZD dseg:CBEB 00                                              db    0
// WZD dseg:CBEC 00                                              unk_4368C db    0
// WZD dseg:CBED 00                                              db    0
// WZD dseg:CBEE 00                                              db    0
// WZD dseg:CBEF 00                                              db    0
// WZD dseg:CBF0 00                                              db    0
// WZD dseg:CBF1 00                                              db    0
// WZD dseg:CBF2 00                                              db    0
// WZD dseg:CBF3 00                                              db    0
// WZD dseg:CBF4 00                                              db    0
// WZD dseg:CBF5 00                                              db    0
// WZD dseg:CBF6 00                                              db    0
// WZD dseg:CBF7 00                                              db    0
// WZD dseg:CBF8 00                                              db    0
// WZD dseg:CBF9 00                                              db    0
// WZD dseg:CBFA 00                                              db    0
// WZD dseg:CBFB 00                                              db    0
// WZD dseg:CBFC 00                                              db    0
// WZD dseg:CBFD 00                                              db    0
// WZD dseg:CBFE 00                                              db    0
// WZD dseg:CBFF 00                                              db    0
// WZD dseg:CC00 00                                              db    0
// WZD dseg:CC01 00                                              db    0

// WZD dseg:CC02
/* index 1..14 = the square's explored flag; [0] is never loaded (Init_Terrain() loads MAPBACK.LBX 0..13 into [1]..[14]) */
SAMB_ptr unexplored_mask_seg[15];

// WZD dseg:CC1E 00                                              db    0
// WZD dseg:CC1F 00                                              db    0
// WZD dseg:CC20 00                                              db    0
// WZD dseg:CC21 00                                              db    0
// WZD dseg:CC22 00 00 00 00                                     terrain_lbx_001 dd 0                    ; DATA XREF: Init_Terrain
// WZD dseg:CC26 00 00                                           terrain_001_1 dw 0                      ; DATA XREF: Draw_Map_Terrain
// WZD dseg:CC28 00 00                                           g_EmmHndl_TERRAIN dw 0                  ; DATA XREF: Init_Terrain
// WZD dseg:CC28                                                                                         ; EMM_Load_LBX handle
// WZD dseg:CC2A 00                                              db    0
// WZD dseg:CC2B 00                                              db    0
// WZD dseg:CC2C 00                                              db    0
// WZD dseg:CC2D 00                                              db    0
/*
                                        ¿ END: ovr052 Init_Terrain() ?
*/



/*
    WIZARDS.EXE  ovr057

  Name, Start,  End, R, W, X, D, L, Align, Base,   Type,   Class, AD,   es,   ss,   ds,  fs,  gs
ovr057,  0000, 1C77, ?, ?, ?, ., L,  para, 4FB6, public, OVERLAY, 16, FFFF, FFFF, 36AA, N/A, N/A

0x0000
0x1C77

0x4FB6

0x36AA


; Segment type: Pure code
segment ovr057 para public 'OVERLAY' use16
assume cs:ovr057
assume es:nothing, ss:nothing, ds:dseg, fs:nothing, gs:nothing
; Attributes: bp-based frame
proc Main_Screen far
? 00042F20                 "Current offset in the input file"
? 0004FB60: Main_Screen    "Current location"


o57p01  Main_Screen()
o57p02  Add_Main_Map_Fields()
o57p03  Add_Unit_Action_Fields()
o57p04  Draw_Unit_Action_Buttons()
o57p05  Add_Game_Button_Fields()
o57p06  Draw_Game_Buttons()
o57p07  Add_Unit_Window_Fields()
o57p08  Draw_Main_Screen()
o57p09  Reset_Main_Map_Screen()
o57p10  ? Move_Active_Stack_By_Key() ? 
*/


// WZD o057p01
void Main_Screen(void)
{
    int16_t hotkey_idx_Alt_P = 0;
    int16_t hotkey_idx_U = 0;
    char temp_string[LEN_TEMP_BUFFER] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t hotkey_idx_F9 = 0;
    int16_t hotkey_idx_F8 = 0;
    int16_t hotkey_idx_F7 = 0;
    int16_t hotkey_idx_F6 = 0;
    int16_t hotkey_idx_F5 = 0;
    int16_t hotkey_idx_F4 = 0;
    int16_t hotkey_idx_F3 = 0;
    int16_t hotkey_idx_F2 = 0;
    int16_t hotkey_idx_F1 = 0;
    int16_t end_of_turn_declined = 0;  /* set when the player declines to let units starve; blocks the automatic end of turn until Next Turn is clicked */
    int16_t dbg_alt_a_idle_loop_count = 0;
    int16_t hotkey_idx_Alt_A = 0;
    int16_t hotkey_idx_RightDown = 0;
    int16_t hotkey_idx_Down = 0;
    int16_t hotkey_idx_LeftDown = 0;
    int16_t hotkey_idx_Right = 0;
    int16_t hotkey_idx_Left = 0;
    int16_t hotkey_idx_RightUp = 0;
    int16_t hotkey_idx_LeftUp = 0;
    int16_t hotkey_idx_Up = 0;
    int16_t eot_gold = 0;  /* OGBUG: dead store -- Player_Resource_Income_Total() fills it for 'Next Turn', and nothing reads it */
    int16_t eot_food = 0;  // only used for 'Next Turn'; set by Player_Resource_Income_Total()
    int16_t eot_mana = 0;  /* OGBUG: dead store -- Player_Resource_Income_Total() fills it for 'Next Turn', and nothing reads it */
    int16_t hotkey_idx_Alt_N = 0;
    int16_t hotkey_idx_Shift_3 = 0;
    int16_t hotkey_idx_Alt_K = 0;
    int16_t hotkey_idx_F10 = 0;
    int16_t hotkey_idx_Alt_T = 0;
    int16_t unit_stack_hmoves = 0;
    int16_t unit_stack_world_y = 0;
    int16_t unit_stack_world_x = 0;
    int16_t unit_stack_in_view = 0;
    int16_t entity_idx = 0;
    int16_t hotkey_idx_Q = 0;
    int16_t hotkey_idx_C = 0;
    int16_t hotkey_idx_Shift_2 = 0;
    int16_t hotkey_idx_Shift_1 = 0;
    int16_t button_field_idx = 0;
    int16_t hotkey_idx_X = 0;
    int16_t selected_unit_wy = 0;
    int16_t selected_unit_wx = 0;
    int16_t usw_y2 = 0;
    int16_t usw_x2 = 0;
    int16_t target_world_y = 0;  // doubles as usw_y1
    int16_t target_world_x = 0;  // doubles as usw_x1
    int16_t reduced_map_window_wy = 0;  // world y of the reduced map's top-left square
    int16_t reduced_map_window_wx = 0;  // world x of the reduced map's top-left square
    int16_t unit_idx = 0;
    int16_t allow_units_to_die = 0;
    int16_t itr_stack_left_click = 0;  /* itr for _unit_stack / g_unit_window_fields[], Left-Click Unit Window */
    int16_t itr_stack = 0;
    int16_t itr_players = 0;  /* itr for _num_players, Alt-P debug random personalities */
    int16_t turns_til_return = 0;  // only used for 'Spells Button'; turn count to complete 'Spell of Return'
    int16_t leave_screen_flag = 0;
    int16_t screen_changed = 0;
    int16_t input_field_idx = 0;
    int16_t mouse_x = 0;
    int16_t mouse_y = 0;
    int16_t itr_units = 0;
    /* DNE in Dasm; ReMoM Debugging and Testing */
#ifdef STU_DEBUG  /* CLAUDE: debug hot-keys, compiled out of Release */
    int16_t hotkey_idx_Z = 0;  // debug_hotkey
    int16_t hotkey_idx_T = 0;  // test_hotkey
#endif


    TRACE_ENTER();


#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu MAIN loading pictures\n", (unsigned long long)Platform_Get_Millies());
#endif
    // WZD main() |-> WZD_Load_Init_MainGame() |-> Load_Main_Screen_Pictures()
    if(main_screen_loaded == ST_FALSE)
    {
        Load_Main_Screen_Pictures();
        main_screen_loaded = ST_TRUE;
    }
#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu MAIN pictures loaded\n", (unsigned long long)Platform_Get_Millies());
#endif



#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu MAIN map setup\n", (unsigned long long)Platform_Get_Millies());
#endif
    Reset_Window();
    Clear_Fields();

    main_screen_flag = 1;

    Allocate_Reduced_Map();
    Reset_Draw_Active_Stack();
    Set_Outline_Color(ST_TRANSPARENT);
    Set_Unit_Draw_Priority();
    Reset_Stack_Draw_Priority();

    Deactivate_Auto_Function();
    Assign_Auto_Function(Draw_Main_Screen, 1);

    _unit_window_start_x = 247;
    _unit_window_start_y = 79;

    m_citylist_first_item = 0;

    niu_overland_var_2 = 0;
    _move_stack_hook_called = ST_FALSE;
    _stack_selection_changed = ST_TRUE;

    Reset_Map_Draw();
    Update_Reduced_Map_Picture();
    Build_Map_Entities(_map_x, _map_y, _map_plane);

    Set_Mouse_List_Default();

    Set_Special_Action_Flag();

    if(niu_next_stack_has_goto != ST_TRUE) { niu_next_stack_has_goto = ST_FALSE; }
    if(niu_overland_flag_4 != ST_TRUE) { niu_overland_flag_4 = ST_FALSE; }

    screen_changed = ST_FALSE;

    end_of_turn_declined = ST_FALSE;

    Set_Input_Delay(1);

    Reset_Cycle_Palette_Color();

    Deactivate_Help_List();
    Set_Main_Screen_Help_List();

    dbg_alt_a_idle_loop_count = ST_UNDEFINED;
    
    Draw_Main_Screen();

    Toggle_Pages_Effect();

    /*
        BEGIN: Screen-Loop
    */

#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu MAIN entering loop\n", (unsigned long long)Platform_Get_Millies());
#endif
    leave_screen_flag = ST_FALSE;
    while(leave_screen_flag == ST_FALSE)
    {

        Mark_Time();

        /*
            BEGIN: Add Fields
        */
        Clear_Fields();

        Add_Main_Map_Fields();

        /* BEGIN:   CLAUDE */
        // hotkey_idx_X = Add_Hot_Key("X");
        hotkey_idx_X = Add_Hot_Key(str_hotkey_X__ovr057);
        button_field_idx = INVALID_FIELD;  /* OGBUG: dead store -- nothing reads it */
        // niu_hotkey_idx_Shift_1 = Add_Hot_Key("!");  /* OGBUG  write-only: the field is added, but its index is never tested */
        // niu_hotkey_idx_Shift_2 = Add_Hot_Key("@");  /* OGBUG  write-only: the field is added, but its index is never tested */
        // hotkey_idx_Shift_3 = Add_Hot_Key("#");
        // hotkey_idx_C = Add_Hot_Key("C");
        // hotkey_idx_Alt_T = Add_Multi_Hot_Key_Field("T");
        hotkey_idx_Shift_1 = Add_Hot_Key(cnst_HOTKEY_S1);  /* OGBUG: dead store -- the field is added, but its index is never tested */
        hotkey_idx_Shift_2 = Add_Hot_Key(cnst_HOTKEY_S2);  /* OGBUG: dead store -- the field is added, but its index is never tested */
        hotkey_idx_Shift_3 = Add_Hot_Key(cnst_HOTKEY_S3);
        hotkey_idx_C = Add_Hot_Key(cnst_HOTKEY_C_2);
        hotkey_idx_Alt_T = Add_Multi_Hot_Key_Field(cnst_HOTKEY_T);
        hotkey_idx_Alt_N = Add_Multi_Hot_Key_Field(hotkey_NextTurn);
        hotkey_idx_Alt_P = Add_Multi_Hot_Key_Field(hotkey_PlaneButton);
        // hotkey_idx_Q = Add_Hot_Key("Q");
        // hotkey_idx_U = Add_Hot_Key("U");
        hotkey_idx_Q = Add_Hot_Key(cnst_HOTKEY_Q);
        hotkey_idx_U = Add_Hot_Key(cnst_HOTKEY_U);
        /* END:     CLAUDE */

        /*
            {UpLeft, Up, UpRight, Left, Right, DownLeft, Down, DownRight}
            Read_Key()  {}
            the manual says "by hitting the keys on the numeric keypad"

        */
        hotkey_idx_LeftUp     = Add_Hot_Key(cnst_HOTKEY_Home);  // cnst_HOTKEY_Home
        hotkey_idx_Up         = Add_Hot_Key(cnst_HOTKEY_Up);
        hotkey_idx_RightUp    = Add_Hot_Key(cnst_HOTKEY_PgUp);
        hotkey_idx_Left       = Add_Hot_Key(cnst_HOTKEY_Left);
        hotkey_idx_Right      = Add_Hot_Key(cnst_HOTKEY_Right);
        hotkey_idx_LeftDown   = Add_Hot_Key(cnst_HOTKEY_End);
        hotkey_idx_Down       = Add_Hot_Key(cnst_HOTKEY_Down);
        hotkey_idx_RightDown  = Add_Hot_Key(cnst_HOTKEY_PgDn);

        hotkey_idx_F10 = Add_Hot_Key(cnst_HOTKEY_F10);
        hotkey_idx_F1 = Add_Hot_Key(cnst_HOTKEY_F1);
        hotkey_idx_F2 = Add_Hot_Key(cnst_HOTKEY_F2);
        hotkey_idx_F3 = Add_Hot_Key(cnst_HOTKEY_F3);
        hotkey_idx_F4 = Add_Hot_Key(cnst_HOTKEY_F4);
        hotkey_idx_F5 = Add_Hot_Key(cnst_HOTKEY_F5);
        hotkey_idx_F6 = Add_Hot_Key(cnst_HOTKEY_F6);
        hotkey_idx_F7 = Add_Hot_Key(cnst_HOTKEY_F7);
        hotkey_idx_F8 = Add_Hot_Key(cnst_HOTKEY_F8);
        hotkey_idx_F9 = Add_Hot_Key(cnst_HOTKEY_F9);
        // hotkey_idx_Alt_K = Add_Multi_Hot_Key_Field("K");
        /* CLAUDE */ hotkey_idx_Alt_K = Add_Multi_Hot_Key_Field(str_hotkey_K__ovr057);
        /* CLAUDE */ hotkey_idx_Alt_A = Add_Multi_Hot_Key_Field(hotkey_ArmiesButton);

#ifdef STU_DEBUG  /* CLAUDE: debug hot-keys, compiled out of Release */
        /* CLAUDE */  /* ReMoM-only: Z and T are the ReMoM project's ongoing debug / testing hot-keys; no asm counterpart, kept on purpose (user, 2026-11-15) */
        hotkey_idx_Z = Add_Hot_Key("Z");  // debug_hotkey  ...  Derp. 'D' is already used for the "Done" button.
        hotkey_idx_T = Add_Hot_Key("T");  // test_hotkey
#endif

        /*
            END: Add Fields
        */

#if STU_CLOG
g_clog_fields_trace = 1;
        /*
            BEGIN: Main_Screen - Field Catalog Dump (one-shot)
            Emits a FIELDSNAPSHOT block to TRACE.LOG listing every field registered for the Main Screen.
            Feeds the static+runtime field catalog used by Record & Replay and the AI input simulator.
        */
        {
            static int16_t s_main_screen_fields_dumped = 0;
            if(s_main_screen_fields_dumped == 0)
            {
                Dump_Fields_CSV("Main_Screen");
                s_main_screen_fields_dumped = 1;
            }
        }
        /*
            END: Main_Screen - Field Catalog Dump (one-shot)
        */
#endif

        input_field_idx = Get_Input();

#ifdef MOUSE_DEBUG
        if(input_field_idx != ST_FALSE) { MOUSE_LOG("SCR t=%llu MAIN field=%d\n", (unsigned long long)Platform_Get_Millies(), input_field_idx); }
#endif

        if(quit_game_flag == ST_TRUE)
        {
            current_screen = scr_Quit_To_DOS;
            leave_screen_flag = ST_TRUE;
        }
        else  /* CLAUDE */ /* ReMoM-only, no asm counterpart: quit_game_flag is set when the platform layer gets WM_QUIT or the Automation Driver quits */
        {




/*
    BEGIN: Check Input against Fields
*/



        /*
            BEGIN:  Advisor - Hot-Key
        */
        {
            // Advisor - Surveyor
            if(input_field_idx == hotkey_idx_F1)
            {
                Advisor_Screen(0);
                Assign_Auto_Function(Draw_Main_Screen, 1);
                Reset_Main_Map_Screen();
            }
            // Advisor - Cartographer
            if(input_field_idx == hotkey_idx_F2)
            {
                Advisor_Screen(1);
                Assign_Auto_Function(Draw_Main_Screen, 1);
                Reset_Main_Map_Screen();
            }
            // Advisor - Apprentice
            if(input_field_idx == hotkey_idx_F3)
            {
                Advisor_Screen(2);
                Assign_Auto_Function(Draw_Main_Screen, 1);
                Reset_Main_Map_Screen();
            }
            // Advisor - Historian
            if(input_field_idx == hotkey_idx_F4)
            {
                Advisor_Screen(3);
                Assign_Auto_Function(Draw_Main_Screen, 1);
                Reset_Main_Map_Screen();
            }
            // Advisor - Astrologer
            if(input_field_idx == hotkey_idx_F5)
            {
                Advisor_Screen(4);
                Assign_Auto_Function(Draw_Main_Screen, 1);
                Reset_Main_Map_Screen();
            }
            // Advisor - Chancellor
            if(input_field_idx == hotkey_idx_F6)
            {
                Advisor_Screen(5);
                Assign_Auto_Function(Draw_Main_Screen, 1);
                Reset_Main_Map_Screen();
            }
            // Advisor - Tax Collector
            if(input_field_idx == hotkey_idx_F7)
            {
                Advisor_Screen(6);
                Assign_Auto_Function(Draw_Main_Screen, 1);
                Reset_Main_Map_Screen();
            }
            // Advisor - Grand Vizier
            if(input_field_idx == hotkey_idx_F8)
            {
                Advisor_Screen(7);
                Assign_Auto_Function(Draw_Main_Screen, 1);
                Reset_Main_Map_Screen();
            }
            // Advisor - Mirror
            if(input_field_idx == hotkey_idx_F9)
            {
                Advisor_Screen(8);
                Assign_Auto_Function(Draw_Main_Screen, 1);
                Reset_Main_Map_Screen();
            }
        }
        /*
            END:  Advisor - Hot-Key
        */

        /* Alt-A: toggle the auto-turn debug mode */
        if(input_field_idx == hotkey_idx_Alt_A)
        {
            if(Check_Release_Version() == ST_FALSE) { DBG_Alt_A_State = (1 - DBG_Alt_A_State); }
        }
        /* Alt-P: random AI personalities - the only one of the six without a Check_Release_Version() test */
        if(input_field_idx == hotkey_idx_Alt_P)
        {
            for(itr_players = 1; itr_players < _num_players; itr_players++)
            {
                _players[itr_players].Personality = (Random(6) - 1);
            }
        }
        /* Alt-K: toggle 'Strategic Combat Only' */
        if(input_field_idx == hotkey_idx_Alt_K)
        {
            if(Check_Release_Version() == ST_FALSE)
            {
                magic_set.strategic_combat_only = (1 - magic_set.strategic_combat_only);
                DBG_Alt_K_State = (1 - DBG_Alt_K_State);  /* OGBUG: dead store -- nothing reads DBG_Alt_K_State */
            }
        }
        /* Shift-3 '#' */
        if(input_field_idx == hotkey_idx_Shift_3)
        {
            /* OGBUG: redundant -- Check_Release_Version() is called and tested, but neither outcome does anything */
            if(Check_Release_Version() == ST_FALSE)
            {

            }
        }
        /* Alt-T */
        if(input_field_idx == hotkey_idx_Alt_T)
        {
            if(Check_Release_Version() == ST_FALSE) { DBG_Alt_T_State = (1 - DBG_Alt_T_State);  /* OGBUG: dead store -- nothing reads DBG_Alt_T_State */ }
        }
        /* Alt-N: toggle the map square info readout */
        if(input_field_idx == hotkey_idx_Alt_N)
        {
            if(Check_Release_Version() == ST_FALSE) { dbg_show_square_info = (1 - dbg_show_square_info); }
        }

        /*
            BEGIN:  STU_DEBUG Hot-Keys
        */
#ifdef STU_DEBUG
        if(input_field_idx == hotkey_idx_Z)  /* Debug Hot-Key */
        {
            DBG_debug_flag = !DBG_debug_flag;  // ~== `^= 1`
            if(DBG_debug_flag)
            {

            }
        }
        if(input_field_idx == hotkey_idx_T)  /* Test Hot-Key */
        {
            // // city in last column / on right edge Center_Map(&_map_x, &_map_y, 8+6, 10+5, 0);
            // // TST?  Center_Map(&_map_x, &_map_y, 8+6, 10+5, 0);
            // // Center_Map(&_map_x, &_map_y, 18+6, 11+5, 0);  // TST: Validate_Entities_On_Movement_Map()
            // // // ¿ Req'd ? Update_Reduced_Map_Picture();
            // // // ¿ Req'd ? Set_Mouse_List(1, mouse_list_default);
            // // // ¿ Req'd ? Reset_Map_Draw();
            // // _prev_world_x = 18 + (_main_map_grid_x - (MAP_WIDTH  / 2));
            // // _prev_world_y = 11 + (_main_map_grid_y - (MAP_HEIGHT / 2));
            // // IDK_CheckSet_MapDisplay_XY(); // translates _prev_world_x,y coordinates
            // _prev_world_x = 18;
            // _prev_world_y = 11;
            // DBG_TST_Made_Map_Move = 1;
            // LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: DBG_TST_Made_Map_Move: %d", __FILE__, __LINE__, DBG_TST_Made_Map_Move);
            // /*
            //     DBG_TST
            //         Right-Click Movement Map Grid Field
            //         Entity - Unit - Human Player
            // */
            // // _unit = entity_idx;
            // // unit_idx = _unit;
            // // selected_unit_wx = _UNITS[unit_idx].wx;
            // // selected_unit_wy = _UNITS[unit_idx].wy;
            // // OVL_Map_CenterX = _UNITS[unit_idx].wx;
            // // OVL_Map_CenterY = _UNITS[unit_idx].wy;
            // // Select_Unit_Stack(_current_player_idx, &_map_x, &_map_y, _map_plane, selected_unit_wx, selected_unit_wy);
        }
#endif
        /*
            END:    STU_DEBUG Hot-Keys
        */

        // Quick-Save
        if(input_field_idx == hotkey_idx_F10) { Save_Game(8); }

        /* OGBUG: redundant -- the X hot-key is added and tested, but does nothing */
        if(input_field_idx == hotkey_idx_X)
        {
            
        }

        // Center Map
        if(input_field_idx == hotkey_idx_C)
        {
            if(_unit_stack_count > 0)
            {
                unit_idx = _unit_stack[0].unit_idx;
                _map_plane = _UNITS[unit_idx].wp;
                Center_Map(&_map_x, &_map_y, _UNITS[unit_idx].wx, _UNITS[unit_idx].wy, _UNITS[unit_idx].wp);
                Update_Reduced_Map_Picture();
                Set_Mouse_List_Default();
                Reset_Map_Draw();
            }
        }
        
        // Q / U: deselect the active stack
        if((input_field_idx == hotkey_idx_Q) || (input_field_idx == hotkey_idx_U) )
        {
            _unit_stack_count = 0;
            Set_Draw_Active_Stack_Always();
            Set_Unit_Draw_Priority();
            Reset_Stack_Draw_Priority();
            Build_Map_Entities(_map_x, _map_y,_map_plane);
            Reset_Map_Draw();
            screen_changed = ST_TRUE;
#ifdef STU_DEBUG
            DBG_TST_Selected_Stack = 0;
#endif
        }

        /*
            BEGIN: Mouse Click
        */

        /*
            BEGIN: Game Buttons - Info Button
        */
        if(input_field_idx == _info_button)
        {
            Play_Left_Click();
            current_screen = scr_Advisor_Screen;
            leave_screen_flag = ST_TRUE;
        }

        /*
            BEGIN: Game Buttons - Game Button
        */
        if(input_field_idx == _game_button)
        {
            Play_Left_Click();
            leave_screen_flag = ST_TRUE;
            current_screen = scr_Load_Screen;
        }
        /*
            BEGIN: Game Buttons - Cities Button
        */
        if(input_field_idx == _cities_button)
        {
            Play_Left_Click();
            leave_screen_flag = ST_TRUE;
            current_screen = scr_Cities_Screen;
        }
        /*
            BEGIN: Game Buttons - Magic Button
        */
        if(input_field_idx == _magic_button)
        {
            Play_Left_Click();
            leave_screen_flag = ST_TRUE;
            current_screen = scr_Magic_Screen;
        }
        /*
            BEGIN: Game Buttons - Armies Button
        */
        if(input_field_idx == _armies_button)
        {
            Play_Left_Click();
            leave_screen_flag = ST_TRUE;
            current_screen = scr_Armies_Screen;
        }

        /*
            BEGIN:  Game Buttons - Spells Button
                    Left-Click Spells Button
        */
        if(input_field_idx == _spells_button)
        {
            Play_Left_Click();
            if(_players[_current_player_idx].casting_spell_idx == spl_Spell_Of_Return)
            {
                turns_til_return = (_players[_current_player_idx].casting_cost_remaining / _players[_current_player_idx].Nominal_Skill);
                stu_itoa(turns_til_return, temp_string, 10);
                stu_strcpy(GUI_NearMsgString, aYouMayNotThrowAnySp);  // "You may not throw any spells while you are banished.  There are at least "
                stu_strcat(GUI_NearMsgString, temp_string);
                stu_strcat(GUI_NearMsgString, aTurnsRemainingUntil);  // " turns remaining until you may return."
                Warning_Box0(GUI_NearMsgString);
                Assign_Auto_Function(Draw_Main_Screen, 1);
            }
            else
            {
                Set_Draw_Active_Stack_Always();
                Set_Unit_Draw_Priority();
                Build_Map_Entities(_map_x, _map_y, _map_plane);
                leave_screen_flag = ST_TRUE;
                current_screen = scr_Spellbook_Screen;
            }
        }

        if(input_field_idx == _patrol_button)
        {
            Play_Left_Click();
            Reset_Draw_Active_Stack();
            Set_Stack_Action(_current_player_idx, &_map_x, &_map_y, &_map_plane, us_Patrol, 0, 0);  /* Action 1: 'Patrol' */
            Next_Idle_Stack(_current_player_idx, &_map_x, &_map_y, &_map_plane);
            Reset_Main_Map_Screen();
            if(all_units_moved == ST_TRUE)
            {
                Set_Unit_Draw_Priority();
                Build_Map_Entities(_map_x, _map_y, _map_plane);
                screen_changed = ST_TRUE;
            }
        }

        if(input_field_idx == _special_button)
        {
            Play_Left_Click();
            /*
                -1: no extra action possible
                 0: road building possible
                 1: settling possible
                 2: purifying possible
                 9: melding
            */
            switch(special_action_flag)
            {
                case 9:  /* Meld */
                {
                    Meld_Active_Stack();
                    o062p01_empty_function(_current_player_idx);
                    /* OGBUG  same stale (selected_unit_wx, selected_unit_wy) re-select as after Settle (case 1) */
                    Select_Unit_Stack(_current_player_idx, &_map_x, &_map_y, _map_plane, selected_unit_wx, selected_unit_wy);
                    Next_Idle_Stack(_current_player_idx, &_map_x, &_map_y, &_map_plane);
                    Reset_Main_Map_Screen();
                } break;
                case 2:  /* Purify */
                {
                    /* unlike Patrol, Done and Wait, Purify does not call Reset_Draw_Active_Stack(), and when all units have moved it does not rebuild the map entities */
                    Set_Stack_Action(_current_player_idx, &_map_x, &_map_y, &_map_plane, us_Purify, 0, 0);  /* Action 8: 'Purify' */
                    Next_Idle_Stack(_current_player_idx, &_map_x, &_map_y, &_map_plane);
                    Reset_Main_Map_Screen();
                    if(all_units_moved == ST_TRUE)
                    {
                        screen_changed = ST_TRUE;
                    }

                } break;
                case 0:  /* Road Building */
                {
                    leave_screen_flag = ST_UNDEFINED;
                    current_screen = scr_Road_Build;
                } break;
                case 1:  /* Settle */
                {
                    // o100p04
                    if(Settle_Active_Stack() == ST_TRUE)
                    {
                        o062p01_empty_function(_current_player_idx);
                        /* OGBUG  re-selects at (selected_unit_wx, selected_unit_wy), which only a right-click on an own unit sets: after a Next-Unit pick they are the last right-clicked square (whose waiting units get woken) or never set on this visit to the screen - stack garbage in the OG, 0 here */
                        Select_Unit_Stack(_current_player_idx, &_map_x, &_map_y, _map_plane, selected_unit_wx, selected_unit_wy);
                        Next_Idle_Stack(_current_player_idx, &_map_x, &_map_y, &_map_plane);
                        Reset_Main_Map_Screen();
                        screen_changed = ST_TRUE;
                    }
                    Assign_Auto_Function(Draw_Main_Screen, 1);
                } break;
                case 3:
                {
                } break;
                case 4:
                {
                } break;
                case 5:
                {
                } break;
                case 6:
                {
                } break;
                case 7:
                {
                } break;
                case 8:
                {
                } break;
            }
        }

        if(input_field_idx == _done_button)
        {
            Play_Left_Click();
            Reset_Draw_Active_Stack();
            Set_Stack_Action(_current_player_idx, &_map_x, &_map_y, &_map_plane, us_ReachedDest, 0, 0);  /* Action 4: 'Done' */
            Next_Idle_Stack(_current_player_idx, &_map_x, &_map_y, &_map_plane);
            Reset_Main_Map_Screen();
            if(all_units_moved == ST_TRUE)
            {
                screen_changed = ST_TRUE;
                Set_Unit_Draw_Priority();
                Build_Map_Entities(_map_x, _map_y, _map_plane);
            }
        }

        if(input_field_idx == _wait_button)
        {
            Play_Left_Click();
            Reset_Draw_Active_Stack();
            Set_Stack_Action(_current_player_idx, &_map_x, &_map_y, &_map_plane, us_Wait, 0, 0);  /* Action 5: 'Wait' */
            Next_Idle_Stack(_current_player_idx, &_map_x, &_map_y, &_map_plane);
            Reset_Main_Map_Screen();
            if(all_units_moved == ST_TRUE)
            {
                Set_Unit_Draw_Priority();
                Build_Map_Entities(_map_x, _map_y, _map_plane);
                screen_changed = ST_TRUE;
            }
        }

        /*
            BEGIN: Game Buttons - Plane Button
        */
        if(input_field_idx == _plane_button)
        {
            Play_Left_Click();
            Do_Plane_Button(_current_player_idx, &_map_x, &_map_y, &_map_plane);
            Reset_Main_Map_Screen();
            Reset_Map_Draw();
            Update_Reduced_Map_Picture();
            Deactivate_Auto_Function();
            Assign_Auto_Function(Draw_Main_Screen, 1);
            Set_Mouse_List_Default();
        }
        /*
            END: Game Button - Plane Button
        */



        /*
            BEGIN: Left-Click Unit Window Grid Field
        */
        // g_unit_window_fields[] holds one field per unit-window picture; the City Screen fills it too
        // Custom Color: 255, 192, 128 ~light orange  DESC:"input field select relation - secondary/ignoreable/background noise"
        // Node Group Name: Left-Click on Unit/Stack
        // Left-Click Unit Window Grid Field
        // Left-Click Unit Window
        // ovr057:097B
        // Main_Screen+097B
        for(itr_stack_left_click = 0; itr_stack_left_click < _unit_stack_count; itr_stack_left_click++)
        {
            if(g_unit_window_fields[itr_stack_left_click] == input_field_idx)
            {
                Play_Left_Click2();
                // the loop index is the clicked picture's place in the stack
                Update_Stack_Selection(itr_stack_left_click);
                Build_Map_Entities(_map_x, _map_y, _map_plane);
                main_screen_flag = ST_TRUE;
                break;
            }
        }
        /*
            END: Left-Click Unit Window Grid Field
        */
        
        /*
            BEGIN: Right-Click Unit Window Grid Field
        */
        {
            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {
                if(g_unit_window_fields[itr_stack] == -(input_field_idx))
                {
                    Set_Draw_Active_Stack_Always();
                    Set_Unit_Draw_Priority();
                    Build_Map_Entities(_map_x, _map_y, _map_plane);
                    Draw_Main_Screen();
                    Toggle_Pages_Effect();

                    Get_Unit_Window_Picture_XY(itr_stack, &target_world_x, &target_world_y, &usw_x2, &usw_y2);

                    // the picture's corners are where the statistics popup grows out from

                    Map_Unit_Statistics_Popup(_unit_stack[itr_stack].unit_idx, target_world_x, target_world_y, (target_world_x + 18), (target_world_y + 18));

                    Assign_Auto_Function(Draw_Main_Screen, 1);
                    Allocate_Reduced_Map();
                    Set_Mouse_List_Default();
                    Reset_Draw_Active_Stack();
                    Set_Unit_Draw_Priority();
                    Reset_Stack_Draw_Priority();
                    Build_Map_Entities(_map_x, _map_y, _map_plane);
                    Reset_Map_Draw();
                    Update_Reduced_Map_Picture();
                    screen_changed = ST_TRUE;
                    Deactivate_Help_List();
                    Set_Main_Screen_Help_List();
                    break;
                }
            }
        }
        /*
            END: Right-Click Unit Window Grid Field
        */



        /*
            BEGIN: Next Turn
        */

        // Next Turn: the button, a Time Stop cast by another player, or the automatic end of turn once all units have moved
        // IDA: Main_Screen+AB0
        // @@Check_Input_NextTurnButton

        if(
            (input_field_idx == _next_turn_button) ||
            ((g_timestop_player_num > 0) && ((_current_player_idx + 1) != g_timestop_player_num)) ||
            ((all_units_moved == ST_TRUE) && (end_of_turn_declined == ST_FALSE) && (magic_set.end_of_turn_wait == ST_FALSE) && (Player_Has_Idle_Units() == ST_TRUE))
        )
        {

            Play_Left_Click();

            Player_Resource_Income_Total(_current_player_idx, &eot_gold, &eot_food, &eot_mana);

            screen_changed = ST_TRUE;

            if(eot_food < 0)
            {
                if( (input_field_idx == _next_turn_button) || (end_of_turn_declined == ST_FALSE) )
                {
                    if( (g_timestop_player_num > 0) && ((_current_player_idx + 1) != g_timestop_player_num) )
                    {
                        allow_units_to_die = ST_TRUE;
                    }
                    else
                    {
                        if(eot_food < 0)
                        {
                            // "Some units do not have enough food and will die unless you allocate more farmers in a city.  Do you wish to allow them to die?"
                            //   [YES]  [NO]
                            // ; loads and displays the provided message in a
                            // ; confirmation dialog box, providing "Yes" and "No"
                            // ; option buttons, and halting all other screen
                            // ; animation until a result is selected
                            // ; returns 1 if "Yes" is selected, or 0 otherwise
                            allow_units_to_die = Confirmation_Box(_msg_not_enough_food_units_will_die);
                        }
                    }

                    if(allow_units_to_die == ST_TRUE)
                    {
                        leave_screen_flag = ST_UNDEFINED;
                        current_screen = ST_UNDEFINED;
                        Draw_Main_Screen();
                        Clear_Fields();
                        Toggle_Pages_Effect();
                        current_screen = scr_NextTurn;
                        end_of_turn_declined = ST_FALSE;
                    }
                    else
                    {
                        end_of_turn_declined = ST_TRUE;
                    }
                }
                else
                {
                    end_of_turn_declined = ST_TRUE;
                }
            }
            else  /* (eot_food >= 0) */
            {
                current_screen = ST_UNDEFINED;
                Draw_Main_Screen();
                Clear_Fields();
                Toggle_Pages_Effect();
                current_screen = scr_NextTurn;
                end_of_turn_declined = ST_FALSE;
                leave_screen_flag = ST_UNDEFINED;
            }

            Assign_Auto_Function(Draw_Main_Screen, 1);
        }

        /*
            END: Next Turn
        */



        /*
            BEGIN: Direction Keys
        */

        // @@BEGIN_DirectionKeys
        // Main_Screen+BC2

        // hotkey_idx_Up    NumPad 8    ↑
        // hotkey_idx_Home  NumPad 7    ↖
        // hotkey_idx_PgUp  NumPad 9    ↗
        // hotkey_idx_Left  NumPad 4    ←
        // hotkey_idx_Right NumPad 6    →
        // hotkey_idx_End   NumPad 1    ↙
        // hotkey_idx_Down  NumPad 2    ↓
        // hotkey_idx_PgDn  NumPad 3    ↘
        if(input_field_idx == hotkey_idx_Up)         { Move_Active_Stack_By_Key(8); screen_changed = ST_TRUE; }
        if(input_field_idx == hotkey_idx_LeftUp)     { Move_Active_Stack_By_Key(7); screen_changed = ST_TRUE; }
        if(input_field_idx == hotkey_idx_RightUp)    { Move_Active_Stack_By_Key(9); screen_changed = ST_TRUE; }
        if(input_field_idx == hotkey_idx_Left)       { Move_Active_Stack_By_Key(4); screen_changed = ST_TRUE; }
        if(input_field_idx == hotkey_idx_Right)      { Move_Active_Stack_By_Key(6); screen_changed = ST_TRUE; }
        if(input_field_idx == hotkey_idx_LeftDown)   { Move_Active_Stack_By_Key(1); screen_changed = ST_TRUE; }
        if(input_field_idx == hotkey_idx_Down)       { Move_Active_Stack_By_Key(2); screen_changed = ST_TRUE; }
        if(input_field_idx == hotkey_idx_RightDown)  { Move_Active_Stack_By_Key(3); screen_changed = ST_TRUE; }

        /*
            END: Direction Keys
        */



        /*
            Movement Map Grid Field
                Left-Click
                Right-Click
        */

        /*
            Left-Click Movement Map Grid Field
                In IDA, color #42 (~Gold)
            
            Do Nothing
            Set Path
            Move Stack  (if stack active)
        */
        if((input_field_idx == _main_map_grid_field) && (_unit_stack_count != 0))
        {
            unit_stack_hmoves = Active_Stack_Moves();  // stack movement points to use for move stack
            if(unit_stack_hmoves < 1)
            {
                Set_Stack_Action(_current_player_idx, &_map_x, &_map_y, &_map_plane, us_GOTO, ((_map_x + _main_map_grid_x) % WORLD_WIDTH), ((_map_y + _main_map_grid_y) % WORLD_HEIGHT));
                unit_idx = _unit_stack[0].unit_idx;
                Set_Active_Stack_Movement_Path(unit_idx);
                if(_active_stack_path_length < 1)
                {
                    Set_Stack_Action(_current_player_idx, &_map_x, &_map_y, &_map_plane, us_Ready, ((_map_x + _main_map_grid_x) % WORLD_WIDTH), ((_map_y + _main_map_grid_y) % WORLD_HEIGHT));
                }
                Set_Mouse_List_Default();
                Reset_Map_Draw();
                main_screen_flag = ST_TRUE;
            }

            if(_active_stack_has_path == ST_TRUE)
            {
                main_screen_flag = ST_TRUE;

                unit_idx = _unit_stack[0].unit_idx;

                if(_UNITS[unit_idx].wp == _map_plane)
                {
                    unit_stack_world_y = _UNITS[unit_idx].wy;

                    if(unit_stack_world_y >= _map_y && unit_stack_world_y < (_map_y + MAP_HEIGHT))
                    {
                        unit_stack_in_view = ST_FALSE;

                        unit_stack_world_x = _UNITS[unit_idx].wx;
                        if(unit_stack_world_x >= _map_x)
                        {
                            unit_stack_world_x -= _map_x;
                            unit_stack_in_view = ST_TRUE;
                        }
                        else
                        {
                            unit_stack_world_x += WORLD_WIDTH;
                            if((unit_stack_world_x >= _map_x) && ((_map_x + MAP_WIDTH) > unit_stack_world_x))
                            {
                                unit_stack_world_x -= _map_x;
                                unit_stack_in_view = ST_TRUE;
                            }
                        }

                        if(
                            (unit_stack_in_view == ST_TRUE)
                            &&
                            (_main_map_grid_x == unit_stack_world_x)
                            &&
                            ((unit_stack_world_y - _map_y) == _main_map_grid_y)
                        )
                        {
                            Set_Stack_Action(_current_player_idx, &_map_x, &_map_y, &_map_plane, us_Ready, 0, 0);
                            niu_next_stack_has_goto = 0;
                            _active_stack_has_path = ST_FALSE;
                        }
                    }
                }
            }
            else
            {
/*
    BEGIN:  Left-Click Move Stack
*/
                main_screen_flag = ST_TRUE;
                if(all_units_moved == ST_FALSE)
                {
                    target_world_x = (int16_t)((_map_x + _main_map_grid_x) % WORLD_WIDTH);
                    target_world_y =  (int16_t)(_map_y + _main_map_grid_y);
                    if(Teleport_Through_Earth_Gate(target_world_x, target_world_y, _map_plane) == ST_FALSE)
                    {
                        if(Stack_Has_Planar_Travel() == ST_FALSE)
                        {
                            if((_UNITS[_unit_stack[0].unit_idx].wp == _map_plane) || (_UNITS[_unit_stack[0].unit_idx].in_tower == ST_TRUE))
                            {

                                Move_Stack(target_world_x, target_world_y, _current_player_idx, &_map_x, &_map_y, &_map_plane);
                            }
                            else
                            {
                                Warning_Box0(cstrWarnNoPlaneMove);  // "The selected units cannot move on this plane."
                            }
                        }
                        else
                        {
                            if((_UNITS[_unit_stack[0].unit_idx].wp == _map_plane) || (_UNITS[_unit_stack[0].unit_idx].in_tower == ST_TRUE))
                            {

                                Move_Stack(target_world_x, target_world_y, _current_player_idx, &_map_x, &_map_y, &_map_plane);
                            }
                            else
                            {
                                Warning_Box0(cstrWarnNoPlaneMove);  // "The selected units cannot move on this plane."
                            }
                        }
                    }
                    Reset_Main_Map_Screen();
                    screen_changed = ST_TRUE;
                }
/*
    END:  Left-Click Move Stack
*/
            }
        }



        /*
            Right-Click Movement Map Grid Field
                In IDA, color #45 (~SeaFoamGreen)
            
            Scroll Map
            Select Entity
                Unit
                    Own - Active Stack
                    Other - Unit List Window
                City
                    Own
                        Size
                            0 - Outpost Screen
                            1+ - City Screen
                    Other - Enemy City Window

        */
       if(-input_field_idx == _main_map_grid_field)
       {
            entity_idx = entities_on_movement_map[( (_main_map_grid_y * MAP_WIDTH) + _main_map_grid_x )];

            if(entity_idx == ST_UNDEFINED)
            {
                _prev_world_x += (int16_t)(_main_map_grid_x - (MAP_WIDTH  / 2));
                _prev_world_y += (int16_t)(_main_map_grid_y - (MAP_HEIGHT / 2));
                Legalize_Map_XY();
            }
            else
            {
                Play_Left_Click2();

                entity_idx = abs(entity_idx);
                // entity_idx = entity_idx > 0 ? entity_idx : entity_idx*-1;

                if(entity_idx < MAX_UNIT_COUNT)
                {
                    /* #### Section 9.2.2      Right-Click Movement Map - Stack */
                    if(_UNITS[entity_idx].owner_idx == _current_player_idx)
                    {
                        /* #### Section 9.2.2.1      Right-Click Movement Map - Stack - Own */
                        { int16_t _prev_unit_dbg = _unit; _unit = entity_idx;
                          LOG_INFO(LOG_CAT_GENERAL, "[_unit ASSIGN] %d -> %d", _prev_unit_dbg, _unit); }
                        unit_idx = _unit;
                        selected_unit_wx = _UNITS[unit_idx].wx;
                        selected_unit_wy = _UNITS[unit_idx].wy;
                        _active_world_x = _UNITS[unit_idx].wx;
                        _active_world_y = _UNITS[unit_idx].wy;
                        Select_Unit_Stack(_current_player_idx, &_map_x, &_map_y, _map_plane, selected_unit_wx, selected_unit_wy);
                        if(all_units_moved == ST_TRUE) { all_units_moved = ST_FALSE; }
                        Reset_Draw_Active_Stack();
                        draw_active_stack_flag = 0;
                        Set_Unit_Draw_Priority();
                        Reset_Stack_Draw_Priority();
                        Build_Map_Entities(_map_x, _map_y, _map_plane);
                        Set_Mouse_List_Default();
                        Reset_Map_Draw();
                    }
                    else
                    {
                        /* #### Section 9.2.2.2      Right-Click Movement Map - Stack - Other */
                        target_world_x = (int16_t)(_main_map_grid_x * SQUARE_WIDTH);
                        target_world_y = (int16_t)(MAP_SCREEN_Y + (_main_map_grid_y * SQUARE_HEIGHT));
                        Deactivate_Help_List();
                        Unit_List_Window(entity_idx, 0, target_world_x, target_world_y);
                        Assign_Auto_Function(Draw_Main_Screen, 1);
                        Allocate_Reduced_Map();
                        Set_Mouse_List_Default();
                        Reset_Map_Draw();
                        Update_Reduced_Map_Picture();
                        Deactivate_Help_List();
                        Set_Main_Screen_Help_List();
                    }

                    screen_changed = ST_TRUE;
                    main_screen_flag = ST_TRUE;
                }
                else if(entity_idx < (MAX_UNIT_COUNT + MAX_CITY_COUNT))
                {
                    _city_idx = (entity_idx - MAX_UNIT_COUNT);
                    if(_CITIES[_city_idx].owner_idx == _current_player_idx)
                    {
                        if(_CITIES[_city_idx].size == 0)
                        {
                            /* #### Section 9.2.3.1.1      Right-Click Movement Map - City - Own - Outpost */
                            _page_flip_effect = pfe_GrowOut;
                            _page_flip_grow_out_x = (int16_t)(_main_map_grid_x * SQUARE_WIDTH);
                            _page_flip_grow_out_y = (int16_t)(MAP_SCREEN_Y + (_main_map_grid_y * SQUARE_HEIGHT));
                            _page_flip_grow_out_frames = 8;
                            Deactivate_Help_List();
                            target_world_x = (int16_t)(_main_map_grid_x * SQUARE_WIDTH);
                            target_world_y = (int16_t)(MAP_SCREEN_Y + (_main_map_grid_y * SQUARE_HEIGHT));
                            Outpost_Screen(ST_FALSE);  /* OGBUG: dead store -- the OG passes target_world_x,y as two extra arguments to the one-parameter Outpost_Screen(), so the values computed above are never read */
                            Assign_Auto_Function(Draw_Main_Screen, 1);
                            Allocate_Reduced_Map();
                            Set_Mouse_List_Default();
                            Reset_Map_Draw();
                            Update_Reduced_Map_Picture();
                            screen_changed = ST_TRUE;
                            Deactivate_Help_List();
                            Set_Main_Screen_Help_List();
                            main_screen_flag = ST_TRUE;





                        }
                        else  /* (_CITIES[_city_idx].size != 0) */
                        {
                            _page_flip_effect = pfe_GrowOut;
                            _page_flip_grow_out_x = (int16_t)(_main_map_grid_x * SQUARE_WIDTH);
                            _page_flip_grow_out_y = (int16_t)(MAP_SCREEN_Y + (_main_map_grid_y * SQUARE_HEIGHT));
                            _page_flip_grow_out_frames = 8;
                            current_screen = scr_City_Screen;
                            leave_screen_flag = ST_TRUE;

                        }
                    }
                    else  /* (_CITIES[_city_idx].owner_idx != _current_player_idx) */
                    {
                        Deactivate_Help_List();
                        Enemy_City_Screen();
                        Assign_Auto_Function(Draw_Main_Screen, 1);
                        Allocate_Reduced_Map();
                        Set_Mouse_List_Default();
                        Reset_Map_Draw();
                        Update_Reduced_Map_Picture();
                        screen_changed = ST_TRUE;
                        Deactivate_Help_List();
                        Set_Main_Screen_Help_List();
                        main_screen_flag = ST_TRUE;
                    }

                }

            }

       }



        /*
            BEGIN: Reduced Map Grid Field
                In IDA, custom color #1 (~MoM's Lightest Purpleish (154,117,190))
        */
        // Left-Click Reduced Map Grid Field
        // Right-Click Reduced Map Grid Field

        if(abs(input_field_idx) == _minimap_grid_field)
        {
            Play_Left_Click();
            // the reduced map's top-left square, from the main map's center square
            Get_Reduced_Map_Coords(&reduced_map_window_wx, &reduced_map_window_wy, ((_map_x + (MAP_WIDTH / 2)) % WORLD_WIDTH), (_map_y + (MAP_HEIGHT / 2)), REDUCED_MAP_WIDTH, REDUCED_MAP_HEIGHT);
            _prev_world_x = (int16_t)(_minimap_grid_x + reduced_map_window_wx);
            _prev_world_y = (int16_t)(_minimap_grid_y + reduced_map_window_wy);
            _map_x = _prev_world_x;
            _map_y = _prev_world_y;
            Center_Map(&_map_x, &_map_y, _prev_world_x, _prev_world_y, _map_plane);
            Update_Reduced_Map_Picture();
            Set_Mouse_List_Default();
            Reset_Map_Draw();
            screen_changed = ST_TRUE;
            // Hot-Key 'C'
                // unit_idx = _unit_stack[0].unit_idx;
                // _map_plane = _UNITS[unit_idx].wp;
                // Center_Map(&_map_x, &_map_y, _UNITS[unit_idx].wx, _UNITS[unit_idx].wy, _UNITS[unit_idx].wp);
                // Update_Reduced_Map_Picture();
                // Set_Mouse_List(1, mouse_list_default);
                // Reset_Map_Draw();
        }

        /*
            END: Reduced Map Grid Field
        */

        if((DBG_Alt_A_State == ST_TRUE) && (input_field_idx == 0))
        {
            if(dbg_alt_a_idle_loop_count > 5)
            {
                leave_screen_flag = ST_UNDEFINED;
                current_screen = scr_NextTurn;
                dbg_alt_a_idle_loop_count = ST_UNDEFINED;
                input_field_idx = 0;  /* OGBUG: dead store -- input_field_idx is already 0 here, and is not read again before Get_Input() */
            }
            else
            {
                dbg_alt_a_idle_loop_count++;
            }
            PSTRM(25, 0, _turn, cstr_Turn_DBG);
        }



        /*
            END: Mouse Click
        */

/*
    END: Check Input against Fields
*/

        }

        /* EOG_HACK */  if(magic_master_idx != ST_UNDEFINED)
        /* EOG_HACK */  {
        /* EOG_HACK */      current_screen  = scr_Main_Menu_Screen;
        /* EOG_HACK */      leave_screen_flag = ST_TRUE;
        /* EOG_HACK */  }

        if((leave_screen_flag == ST_FALSE) && (screen_changed == ST_FALSE))
        {

            Draw_Main_Screen();

            if(_turn == 0)
            {

                if(_given_chance_to_rename_home_city == ST_FALSE)
                {

                    Change_Home_City_Name_Popup(0);

                    Assign_Auto_Function(Draw_Main_Screen, 1);

                    _given_chance_to_rename_home_city = ST_TRUE;

                }

            }
            else
            {

                _given_chance_to_rename_home_city = ST_TRUE;

            }

            o146p04_empty_function();
            o108p03_empty_function();

            Toggle_Pages_Effect();

            Release_Time(1);

        }
        
        screen_changed = ST_FALSE;

    }  /* while(leave_screen_flag == ST_FALSE) */

    Deactivate_Auto_Function();
    Deactivate_Help_List();
    Reset_Window();

    TRACE_EXIT();

}


// WZD o057p02
void Add_Main_Map_Fields(void)
{
    int16_t itr_unit_stack = 0;
    niu_map_screen_field_4 = INVALID_FIELD;
    niu_map_screen_field_3 = INVALID_FIELD;
    niu_map_screen_field_2 = INVALID_FIELD;
    niu_map_screen_field_1 = INVALID_FIELD;
    _main_map_grid_field = INVALID_FIELD;
    _minimap_grid_field = INVALID_FIELD;
    _next_turn_button = INVALID_FIELD;
    _special_button = INVALID_FIELD;
    _patrol_button = INVALID_FIELD;
    _wait_button = INVALID_FIELD;
    _done_button = INVALID_FIELD;
    _game_button = INVALID_FIELD;
    _spells_button = INVALID_FIELD;
    _armies_button = INVALID_FIELD;
    _cities_button = INVALID_FIELD;
    _magic_button = INVALID_FIELD;
    _info_button = INVALID_FIELD;
    _plane_button = INVALID_FIELD;
    for(itr_unit_stack = 0; itr_unit_stack < MAX_STACK; itr_unit_stack++)
    {
        g_unit_window_fields[itr_unit_stack] = INVALID_FIELD;
    }
    if(_unit_stack_count > 0) { Add_Unit_Window_Fields(); }
    else if(all_units_moved == ST_TRUE)
    {
        _next_turn_button = Add_Hidden_Field(248, 175, 313, 199, hotkey_NextTurn, ST_UNDEFINED);
    }
    if((_map_x == _prev_world_x) && (_map_y == _prev_world_y))
    {
        _main_map_grid_field = Add_Grid_Field(MAP_SCREEN_X, MAP_SCREEN_Y, SQUARE_WIDTH, SQUARE_HEIGHT, MAP_WIDTH, MAP_HEIGHT, &_main_map_grid_x, &_main_map_grid_y, ST_UNDEFINED);
    }
    if((_map_x == _prev_world_x) && (_map_y == _prev_world_y))
    {
        _minimap_grid_field = Add_Grid_Field(REDUCED_MAP_SCREEN_X, REDUCED_MAP_SCREEN_Y, REDUCED_MAP_SQUARE_WIDTH, REDUCED_MAP_SQUARE_HEIGHT, REDUCED_MAP_WIDTH, REDUCED_MAP_HEIGHT, &_minimap_grid_x, &_minimap_grid_y, ST_UNDEFINED);
    }
    Add_Game_Button_Fields();
    Add_Unit_Action_Fields();
}


// WZD o057p03
void Add_Unit_Action_Fields(void)
{
    if(_unit_stack_count > 0)
    {
        _done_button   = Add_Button_Field(246, 176, empty_string__ovr057, main_done_button, str_hotkey_D__ovr057, ST_UNDEFINED);
        _patrol_button = Add_Button_Field(280, 176, empty_string__ovr057, main_patrol_button, empty_string__ovr057, ST_UNDEFINED);
        _wait_button   = Add_Button_Field(246, 186, empty_string__ovr057, main_wait_button, str_hotkey_W__ovr057, ST_UNDEFINED);
        _special_button = INVALID_FIELD;
        if(special_action_flag != ST_UNDEFINED)
        {
            switch(special_action_flag)
            {
                case 2: { _special_button = Add_Button_Field(280, 186, empty_string__ovr057, main_purify_button, empty_string__ovr057, ST_UNDEFINED); } break;
                case 9: { _special_button = Add_Button_Field(280, 186, empty_string__ovr057, main_meld_button, empty_string__ovr057, ST_UNDEFINED); } break;
                default: { _special_button = Add_Button_Field(280, 186, empty_string__ovr057, main_build_button, str_hotkey_B__ovr057, ST_UNDEFINED); } break;
            }
        }
    }
    if(_unit_stack_count < 1)
    {
        _done_button = INVALID_FIELD;
        _patrol_button = INVALID_FIELD;
        _wait_button = INVALID_FIELD;
        _special_button = INVALID_FIELD;
        if(all_units_moved == ST_FALSE) { _wait_button = Add_Button_Field(246, 186, empty_string__ovr057, main_wait_button, str_hotkey_W__ovr057, ST_UNDEFINED); }
    }
}


// WZD o057p04
void Draw_Unit_Action_Buttons(void)
{
    if(_unit_stack_count > 0)
    {
        Set_Animation_Frame(main_done_button, 0);
        Draw(246, 176, main_done_button);
        _help_entries[7].help_idx = HLP_DONE;
        Set_Animation_Frame(main_patrol_button, 0);
        Draw(280, 176, main_patrol_button);
        _help_entries[8].help_idx = HLP_PATROL;
        Set_Animation_Frame(main_wait_button, 0);
        Draw(246, 186, main_wait_button);
        _help_entries[9].help_idx = HLP_WAIT;
        if(special_action_flag != ST_UNDEFINED)
        {
            switch(special_action_flag)
            {
                case 2:
                {
                    Set_Animation_Frame(main_purify_button, 0);
                    Draw(280, 186, main_purify_button);
                    _help_entries[10].help_idx = HLP_PURIFY;
                } break;
                case 9:
                {
                    Set_Animation_Frame(main_meld_button, 0);
                    Draw(280, 186, main_meld_button);
                    _help_entries[10].help_idx = HLP_MELD;
                } break;
                default:
                {
                    Set_Animation_Frame(main_build_button, 0);
                    Draw(280, 186, main_build_button);
                    _help_entries[10].help_idx = HLP_BUILD;
                } break;
            }
        }
        else
        {
            Set_Animation_Frame(main_lock_build_button, 0);
            Draw(280, 186, main_lock_build_button);
            _help_entries[10].help_idx = ST_UNDEFINED;
        }
    }
    else
    {
        Set_Animation_Frame(main_lock_done_button, 0);
        Draw(246, 176, main_lock_done_button);
        _help_entries[7].help_idx = ST_UNDEFINED;
        Set_Animation_Frame(main_lock_patrol_button, 0);
        Draw(280, 176, main_lock_patrol_button);
        _help_entries[8].help_idx = ST_UNDEFINED;
        Set_Animation_Frame(main_lock_build_button, 0);
        Draw(280, 186, main_lock_build_button);
        _help_entries[10].help_idx = ST_UNDEFINED;
        /* OGBUG: the asm draws main_wait_button here (push [main_wait_button]), not main_lock_wait_button, so Wait never shows locked */
        Set_Animation_Frame(main_wait_button, 0);
        Draw(246, 186, main_wait_button);
        _help_entries[9].help_idx = ST_UNDEFINED;
    }
}


// WZD o057p05
void Add_Game_Button_Fields(void)
{
    _game_button    = Add_Button_Field(  7, 4, empty_string__ovr057, main_game_button,   hotkey_GameButton, ST_UNDEFINED);
    _spells_button  = Add_Button_Field( 47, 4, empty_string__ovr057, main_spells_button, hotkey_SpellsButton, ST_UNDEFINED);
    _armies_button  = Add_Button_Field( 89, 4, empty_string__ovr057, main_armies_button, hotkey_ArmiesButton, ST_UNDEFINED);
    _cities_button  = Add_Button_Field(140, 4, empty_string__ovr057, main_cities_button, empty_string__ovr057, ST_UNDEFINED);
    _magic_button   = Add_Button_Field(184, 4, empty_string__ovr057, main_magic_button,  hotkey_MagicButton, ST_UNDEFINED);
    _info_button    = Add_Button_Field(226, 4, empty_string__ovr057, main_info_button,   hotkey_InfoButton, ST_UNDEFINED);
    _plane_button   = Add_Button_Field(270, 4, empty_string__ovr057, main_plane_button,  hotkey_PlaneButton, ST_UNDEFINED);
}


// WZD o057p06
void Draw_Game_Buttons(void)
{
    Set_Animation_Frame(main_game_button, 0);
    Draw((7 + (40 * 0)), 4, main_game_button);
    Set_Animation_Frame(main_spells_button, 0);
    Draw(47, 4, main_spells_button);
    Set_Animation_Frame(main_armies_button, 0);
    Draw(89, 4, main_armies_button);
    Set_Animation_Frame(main_cities_button, 0);
    Draw(140, 4, main_cities_button);
    Set_Animation_Frame(main_magic_button, 0);
    Draw(184, 4, main_magic_button);
    Set_Animation_Frame(main_info_button, 0);
    Draw(226, 4, main_info_button);
    Set_Animation_Frame(main_plane_button, 0);
    Draw(270, 4, main_plane_button);
}


// WZD o057p07
void Add_Unit_Window_Fields(void)
{
    int16_t itr_stack = 0;
    int16_t x1 = 0;
    int16_t y1 = 0;
    int16_t x2 = 0;
    int16_t y2 = 0;
    for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
    {
        Get_Unit_Window_Picture_XY(itr_stack, &x1, &y1, &x2, &y2);
        /* CLAUDE */ g_unit_window_fields[itr_stack] = Add_Hidden_Field((x1 - 1), (y1 - 1), (x2 - 2), (y2 - 2), empty_string__ovr057, ST_UNDEFINED);
    }
}


// WZD o057p08
void Draw_Main_Screen(void)
{
    Reset_Window();
    Set_Page_Off();
    Integrity_Checkpoint("Draw_Main_Screen");  /* CLAUDE: runtime integrity checkpoint -- every main-screen draw passes here, so bad map focus is logged before the map layers index with it; see Integrity_Check.h */
    Draw_Main_Map_Windows(&_map_x, &_map_y, _map_plane, _prev_world_x, _prev_world_y, _current_player_idx);
}


// WZD o057p09
void Reset_Main_Map_Screen(void)
{
    Allocate_Reduced_Map();
    Deactivate_Auto_Function();
    Clear_Fields();
    Reset_Draw_Active_Stack();
    Set_Unit_Draw_Priority();
    Reset_Stack_Draw_Priority();
    Build_Map_Entities(_map_x, _map_y, _map_plane);
    Set_Mouse_List_Default();
    Update_Reduced_Map_Picture();
    Assign_Auto_Function(Draw_Main_Screen, 1);
    Reset_Map_Draw();
    Deactivate_Help_List();
    Set_Main_Screen_Help_List();
    main_screen_flag = ST_TRUE;
}


// WZD o057p10
void Move_Active_Stack_By_Key(int16_t movement_direction)
{
    int16_t movement_points = 0;
    int16_t move_x = 0;
    int16_t move_y = 0;
    LOG_DEBUG(LOG_CAT_GENERAL, "Move_Active_Stack_By_Key: direction=%d stack_count=%d", (int)movement_direction, (int)_unit_stack_count);
    if(_unit_stack_count == 0)
    {
        LOG_DEBUG(LOG_CAT_GENERAL, "Move_Active_Stack_By_Key: no stack selected -- nothing moves");
        return;
    }
    if((movement_points = Active_Stack_Moves()) <= 0)
    {
        LOG_DEBUG(LOG_CAT_GENERAL, "Move_Active_Stack_By_Key: unit %d at %d,%d plane %d has movement_points=%d -- nothing moves", (int)_unit_stack[0].unit_idx, (int)_UNITS[_unit_stack[0].unit_idx].wx, (int)_UNITS[_unit_stack[0].unit_idx].wy, (int)_UNITS[_unit_stack[0].unit_idx].wp, (int)movement_points);
        return;
    }
    LOG_DEBUG(LOG_CAT_GENERAL, "Move_Active_Stack_By_Key: unit %d at %d,%d plane %d, movement_points=%d, all_units_moved=%d, map plane %d", (int)_unit_stack[0].unit_idx, (int)_UNITS[_unit_stack[0].unit_idx].wx, (int)_UNITS[_unit_stack[0].unit_idx].wy, (int)_UNITS[_unit_stack[0].unit_idx].wp, (int)movement_points, (int)all_units_moved, (int)_map_plane);
    if(all_units_moved == ST_FALSE)
    {
        /* OGBUG  (wx - 1) % WORLD_WIDTH is a signed idiv: -1 at wx = 0, and Make_Move_Path() indexes the target as y * WORLD_WIDTH + x, i.e. square (59, y - 1) - West at column 0 moves north-west, North-West aims two rows up, South-West moves due west; the mouse path is correct */
        switch(movement_direction)
        {
            case 1:  /* LeftDown  -x,+y */
            {
                move_x = ((_UNITS[_unit_stack[0].unit_idx].wx - 1) % WORLD_WIDTH);
                move_y = (_UNITS[_unit_stack[0].unit_idx].wy + 1);
            } break;
            case 2:  /* Down  +y */
            {
                move_x = (_UNITS[_unit_stack[0].unit_idx].wx);
                move_y = (_UNITS[_unit_stack[0].unit_idx].wy + 1);
            } break;
            case 3:  /* RightDown  +x,+y */
            {
                move_x = ((_UNITS[_unit_stack[0].unit_idx].wx + 1) % WORLD_WIDTH);
                move_y = (_UNITS[_unit_stack[0].unit_idx].wy + 1);
            } break;
            case 4:  /* Left  -x */
            {
                move_x = ((_UNITS[_unit_stack[0].unit_idx].wx - 1) % WORLD_WIDTH);
                move_y = (_UNITS[_unit_stack[0].unit_idx].wy);
            } break;
            case 5:  /* DNE */
            {
                /* OGBUG  asm: sw_MoveDir[4] is dir_04_default - direction 5 sets neither DI (move_x) nor SI (move_y), so Move_Stack() gets whatever the caller left in those registers (y is clamped to 0..39 below, x is not); no caller passes 5 */
                /* HACK */  /* CLAUDE */  /* stand-ins for the unassigned registers (ReMoM's 0 initialisers would make it square (0, 0)) */
                move_x = Stack_Garbage_Range(0, (WORLD_WIDTH - 1));
                move_y = Stack_Garbage();
            } break;
            case 6:  /* Right  +x */
            {
                move_x = ((_UNITS[_unit_stack[0].unit_idx].wx + 1) % WORLD_WIDTH);
                move_y = (_UNITS[_unit_stack[0].unit_idx].wy);
            } break;
            case 7:  /* LeftUp  -x,-y */
            {
                move_x = ((_UNITS[_unit_stack[0].unit_idx].wx - 1) % WORLD_WIDTH);
                move_y = (_UNITS[_unit_stack[0].unit_idx].wy - 1);
            } break;
            case 8:  /* Up  -y */
            {
                move_x = (_UNITS[_unit_stack[0].unit_idx].wx);
                move_y = (_UNITS[_unit_stack[0].unit_idx].wy - 1);
            } break;
            case 9:  /* RightUp  +x,-y */
            {
                move_x = ((_UNITS[_unit_stack[0].unit_idx].wx + 1) % WORLD_WIDTH);
                move_y = (_UNITS[_unit_stack[0].unit_idx].wy - 1);
            } break;
            default:
            {
                /* OGBUG  as direction 5: DI / SI unassigned */
                /* HACK */  /* CLAUDE */  /* stand-ins for the unassigned registers */
                move_x = Stack_Garbage_Range(0, (WORLD_WIDTH - 1));
                move_y = Stack_Garbage();
            } break;
        }
        SETMIN(move_y, WORLD_YMIN);
        if(move_y >= WORLD_HEIGHT) { move_y = WORLD_YMAX; }
        LOG_DEBUG(LOG_CAT_GENERAL, "Move_Active_Stack_By_Key: target %d,%d", (int)move_x, (int)move_y);
        /* OGBUG  a stack without Planar Travel skips the plane test the mouse path makes: Move_Stack() plans the move on _map_plane, so with the other plane in view the unit walks by the other plane's map */
        if(Stack_Has_Planar_Travel() == ST_FALSE)
        {
            Move_Stack(move_x, move_y, _current_player_idx, &_map_x, &_map_y, &_map_plane);
        }
        else
        {
            if( (_UNITS[_unit_stack[0].unit_idx].wp == _map_plane) || (_UNITS[_unit_stack[0].unit_idx].in_tower == ST_TRUE) )
            {
                assert(_map_x >= WORLD_XMIN && _map_x <= WORLD_XMAX);  /*  0 & 59 */
                assert(_map_y >= WORLD_YMIN && _map_y <= WORLD_YMAX);  /*  0 & 39 */
                Move_Stack(move_x, move_y, _current_player_idx, &_map_x, &_map_y, &_map_plane);
            }
            else
            {
                Warning_Box0(cstrWarnNoPlaneMove);
            }
        }
        Reset_Main_Map_Screen();
        LOG_DEBUG(LOG_CAT_GENERAL, "Move_Active_Stack_By_Key: after the move, unit %d is at %d,%d plane %d", (int)_unit_stack[0].unit_idx, (int)_UNITS[_unit_stack[0].unit_idx].wx, (int)_UNITS[_unit_stack[0].unit_idx].wy, (int)_UNITS[_unit_stack[0].unit_idx].wp);
    }
    else { LOG_DEBUG(LOG_CAT_GENERAL, "Move_Active_Stack_By_Key: all_units_moved is set -- nothing moves"); }
}



/*
    WIZARDS.EXE  ovr058
*/

// WZD o058p01
void Draw_Unit_Window(int16_t start_x, int16_t start_y)
{
    int16_t itr_stack;
    int16_t unit_idx;
    int16_t x1;
    int16_t y1;
    int16_t x2;
    int16_t y2;

    x1 = 0;
    y1 = 0;
    x2 = 0;
    y2 = 0;

    if(_unit == ST_UNDEFINED || _unit_stack_count == 0) { return; }

    for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
    {
        unit_idx = _unit_stack[itr_stack].unit_idx;

        Get_Unit_Window_Picture_XY(itr_stack, &x1, &y1, &x2, &y2);
        Draw(x1-1, y1-1, unit_backgrounds[itr_stack]);
        Draw_Unit_Picture(x1, y1, unit_idx, _unit_stack[itr_stack].active);
        Draw_Unit_Attributes(x1, y1, unit_idx);
    }

    Cycle_Unit_Enchantment_Animation();

    unit_weapon_type_animation_count++;
    if(unit_weapon_type_animation_count > 3) { unit_weapon_type_animation_count = 0; }

}


// WZD o058p02
void Set_Mouse_List_Default(void)
{
    Set_Mouse_List(1, mouse_list_default);
}


// WZD o058p03
/*
OON XREF: 
Move_Stack() |-> j_o058p03_empty_function() |-> o058p03_empty_function()
called when _move_stack_hook_called == ST_FALSE
*/
void o058p03_empty_function(void)
{
// push    bp
// mov     bp, sp
// pop     bp
// retf
}

// WZD o058p04
/*
NOT IN USE
¿ would control whether o058p03_empty_function() gets called from Move_Stack() ?
Move_Stack()
cmp     [CRP_OVL_Obstacle_Var1], e_ST_FALSE
jnz     short loc_533C1
call    j_o058p03_empty_function
XREF:
    Clear_Move_Stack_Hook_Called()
        NX_j_Clear_Move_Stack_Hook_Called()
XREF _move_stack_hook_called:
    Main_Screen+66                  mov     [CRP_OVL_Obstacle_Var1], e_ST_FALSE
    Falsify_CRP_OVL_Obstacle_Var1+3 mov     [CRP_OVL_Obstacle_Var1], e_ST_FALSE
    Move_Stack+43                   mov     [CRP_OVL_Obstacle_Var1], e_ST_FALSE
    Move_Stack:loc_533B5            cmp     [CRP_OVL_Obstacle_Var1], e_ST_FALSE
    Set_Stack_Action+13                 mov     [CRP_OVL_Obstacle_Var1], e_ST_FALSE
    Move_Units+4FE                  mov     [CRP_OVL_Obstacle_Var1], e_ST_FALSE
*/
void Clear_Move_Stack_Hook_Called(void)
{
    _move_stack_hook_called = ST_FALSE;
}

// WZD o058p05
void Update_Background_Music(void)
{
    int16_t background_music_num;
    if(m_background_music_ctr > 3)
    {
        m_background_music_ctr = 0;
        background_music_num = Get_Background_Music();
        if(background_music_num != m_background_music_num) { Play_Background_Music(); }
    }
    else
    {
        m_background_music_ctr++;
    }
}


// WZD o058p06
int16_t Get_Background_Music(void)
{
    int16_t Highest_Power;
    int16_t background_music_num;
    int16_t itr_players;
    int16_t IDK;
    int16_t wizards_power;
    background_music_num = MUSIC_Bkgrnd_Neutral;
    if(_turn < 288) { IDK = (_turn - 1); }
    else { IDK = 287; }
    SETMIN(IDK, 0);
    Highest_Power = 0;
    wizards_power = 255;
    for(itr_players = 1; itr_players < _num_players; itr_players++)
    {
        if(_players[itr_players].history[IDK] > Highest_Power) { Highest_Power = _players[itr_players].history[IDK]; }
        if(_players[itr_players].history[IDK] < wizards_power) { wizards_power = _players[itr_players].history[IDK]; }
    }
    if(wizards_power == 255) { wizards_power = 0; }
    if((_players[_current_player_idx].history[IDK] + (Highest_Power / 10)) >= Highest_Power) { background_music_num = MUSIC_Bkgrnd_Good; }
    if(wizards_power > 0)
    {
        if((_players[_current_player_idx].history[IDK] - (wizards_power / 10)) <= wizards_power) { background_music_num = MUSIC_Bkgrnd_Negative; }
    }
    return background_music_num;
}


// WZD o058p07
void Play_Background_Music(void)
{
    SAMB_ptr sound_seg = NULL;
    int16_t background_music_num = 0;
    if(magic_set.background_music == ST_TRUE)
    {
        Stop_All_Sounds();
        background_music_num = Get_Background_Music();
        m_background_music_num = background_music_num;
        sound_seg = Far_Reload(music_lbx_file__ovr058, background_music_num, SND_Music_Segment);
        Play_Sound(sound_seg);
    }
    else
    {
        Stop_All_Sounds();
    }
}


// WZD o058p08
/*
same as one below, just unit wx,wy,wp vs. summon wx,wy,wp
XREF:
    j_IDK_HumanPlayer_SelectStack_UnitLocation()
    Cast_SummonHero()
    Cast_Incarnation()
    Cast_Resurrection()
    Cast_Spell_Overland()
        ¿ scc_Summoning, but not 'Floating Island' ?
*/
void Select_Stack_At_Unit(int16_t unit_idx)
{
    o062p01_empty_function(_current_player_idx);
    Select_Unit_Stack(_current_player_idx, &_map_x, &_map_y, _UNITS[unit_idx].wp, _UNITS[unit_idx].wx, _UNITS[unit_idx].wy);
    Set_Unit_Draw_Priority();
    Reset_Stack_Draw_Priority();
    all_units_moved = ST_FALSE;
    Reset_Draw_Active_Stack();
    Build_Map_Entities(_map_x, _map_y, _map_plane);
}


// WZD o058p09
/*
same as one above, just summon wx,wy,wp vs. unit wx,wy,wp
XREF:
    Do_Remove_Unit_Enchantment()
*/
void Select_Stack_At_Summon(void)
{
    o062p01_empty_function(_current_player_idx);
    Select_Unit_Stack(_current_player_idx, &_map_x, &_map_y, _players[_current_player_idx].summon_wp, _players[_current_player_idx].summon_wx, _players[_current_player_idx].summon_wy);
    Set_Unit_Draw_Priority();
    Reset_Stack_Draw_Priority();
    all_units_moved = ST_FALSE;
    Reset_Draw_Active_Stack();
    Build_Map_Entities(_map_x, _map_y, _map_plane);
}



/*
    WIZARDS.EXE  ovr062
*/

// WZD o062p01
/*
XREF:
    Init_Overland+107             call    j_o062p01_empty_function
    Main_Screen+743               call    j_o062p01_empty_function
    Main_Screen+7ED               call    j_o062p01_empty_function
    Select_Stack_At_Unit+B        call    j_o062p01_empty_function
    Select_Stack_At_Summon+7      call    j_o062p01_empty_function
    Next_Turn+60        call    j_o062p01_empty_function
    Next_Turn+2A0       call    j_o062p01_empty_function
    Move_Stack+BF                 call    j_o062p01_empty_function
    Move_Stack+D0                 call    j_o062p01_empty_function
    Make_Stack_Move_To+2FC             call    j_o062p01_empty_function
    Next_Idle_Stack+23          call    j_o062p01_empty_function
    Army_List_Screen+265           call    j_o062p01_empty_function
    Unit_Statistics_Popup+73B     call    j_o062p01_empty_function
    Select_Human_Player_Next_Stack:loc_82D44 call    j_o062p01_empty_function
    Check_For_Offers+30A           call    j_o062p01_empty_function
*/
int16_t o062p01_empty_function(int16_t player_idx)
{
// proc o062p01_empty_function far
// player_idx= word ptr  6
// push    bp
// mov     bp, sp
// xor     ax, ax
// jmp     short $+2
// pop     bp
// retf
// endp o062p01_empty_function
    return 0;
}


// WZD o062p02
/*
Build_Unit_Stack() sets _unit_stack_count
then, short-circuits if(_unit_stack_count == 0)
calls Build_Unit_Stack() & Sort_Units_In_Stack(); Sort_Units_In_Stack() updates `_unit`
*/
void Select_Unit_Stack(int16_t player_idx, int16_t * map_x, int16_t * map_y, int16_t map_plane, int16_t unit_wx, int16_t unit_wy)
{
    int16_t goto_unit_idx = 0;
    int16_t itr_stack = 0;
    int16_t unit_idx = 0;
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t troop_count = 0;

    reset_active_stack = ST_TRUE;

    Build_Unit_Stack(player_idx, map_plane, unit_wx, unit_wy);  // sets _unit_stack_count

    if(_unit_stack_count == 0)
    {

        return;

    }

    Sort_Units_In_Stack();

    _active_stack_has_path = ST_FALSE;

    goto_unit_idx = ST_UNDEFINED;

    if(player_idx == _current_player_idx)
    {

        for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
        {

            unit_idx = _unit_stack[itr_stack].unit_idx;

            if(_UNITS[unit_idx].Status == us_GOTO)
            {

                goto_unit_idx = unit_idx;

            }
            else
            {

                goto_unit_idx = ST_UNDEFINED;

                break;

            }

        }

    }

    if(goto_unit_idx != ST_UNDEFINED)
    {

        Set_Active_Stack_Movement_Path(goto_unit_idx);

    }

    unit_idx = _unit;
    unit_wx = _UNITS[unit_idx].wx;
    unit_wy = _UNITS[unit_idx].wy;

    Bring_Square_Into_View(map_x, map_y, unit_wx, unit_wy, map_plane);
        
    Set_Special_Action_Flag();
        
    Build_Active_Stack(&troop_count, &troops[0]);

    o062p07_dead_function(troop_count, &troops[0]);

    Set_Stack_In_Tower(troop_count, &troops[0], map_plane);

    if(_unit_stack_count < 1)
    {

        _active_stack_has_path = ST_FALSE;

    }

}

// WZD o062p03
/*
OON XREF: Select_Unit_Stack()
*/
void Sort_Units_In_Stack(void)
{
    int16_t itr_stack_outer = 0;
    int16_t itr_stack_inner = 0;
    int16_t itr_stack = 0;
    int16_t unit_idx_1 = 0;
    int16_t unit_idx_2 = 0;
    int16_t unit_1_priority = 0;
    int16_t unit_2_priority = 0;

    for(itr_stack_outer = 0; itr_stack_outer < _unit_stack_count; itr_stack_outer++)
    {

        for(itr_stack_inner = 0; itr_stack_inner < (_unit_stack_count - 1); itr_stack_inner++)
        {

            unit_idx_1 = _unit_stack[itr_stack_inner].unit_idx;

            unit_idx_2 = _unit_stack[itr_stack_inner + 1].unit_idx;

            // ¿ Melee Attack Strength + Ranged Attack Strength ?
            // ...index into the _unit_type_table[] based on the _UNITS[].type

            unit_1_priority = (_unit_type_table[_UNITS[unit_idx_1].type].Melee + _unit_type_table[_UNITS[unit_idx_1].type].Ranged);

            unit_2_priority = (_unit_type_table[_UNITS[unit_idx_2].type].Melee + _unit_type_table[_UNITS[unit_idx_2].type].Ranged);

            if(_unit_type_table[_UNITS[unit_idx_1].type].Transport > 0)
            {

                unit_1_priority = 50;  // ¿ Maximum Stack Sort Priority ?

            }

            if(_unit_type_table[_UNITS[unit_idx_2].type].Transport > 0)
            {

                unit_2_priority = 50;  // ¿ Maximum Stack Sort Priority ?

            }

            if(unit_1_priority < unit_2_priority)
            {

                Swap_Char((uint8_t *)&_unit_stack[itr_stack_inner], (uint8_t *)&_unit_stack[(itr_stack_inner + 1)], STACK_RECORD_SIZE);

            }

        }

    }

    { int16_t _prev_unit_dbg = _unit; _unit = _unit_stack[0].unit_idx;
      LOG_INFO(LOG_CAT_GENERAL, "[_unit ASSIGN] %d -> %d", _prev_unit_dbg, _unit); }

    for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
    {

        if(_unit_stack[itr_stack].active == ST_TRUE)
        {

            { int16_t _prev_unit_dbg = _unit; _unit = _unit_stack[itr_stack].unit_idx;
              LOG_INFO(LOG_CAT_GENERAL, "[_unit ASSIGN] %d -> %d", _prev_unit_dbg, _unit); }

            break;

        }

    }

}

// WZD o062p04
/*
sets _unit_stack_count
populates _unit_stack[]
OON XREF:  Select_Unit_Stack()

if us_Wait then us_Ready
if us_Purify then active = ST_FALSE
*/
void Build_Unit_Stack(int16_t player_idx, int16_t wp, int16_t wx, int16_t wy)
{
    int16_t unit_stack_idx;
    int16_t itr_units;
    int16_t unit_idx;
    int16_t itr;

    unit_stack_idx = 0;

    for(itr = 0; itr < MAX_STACK; itr++)
    {

        _unit_stack[itr].active = ST_FALSE;

    }

    for(itr_units = 0; itr_units < _units; itr_units++)
    {

        unit_idx = itr_units;

        // ¿ if NOT then continue ?
        if(
            (_UNITS[unit_idx].owner_idx == player_idx)
            &&
            (_UNITS[unit_idx].wx == wx)
            &&
            (_UNITS[unit_idx].wy == wy)
            &&
            (_UNITS[unit_idx].owner_idx != ST_UNDEFINED)
            &&
            (
                (_UNITS[unit_idx].wp == wp)
                ||
                (_UNITS[unit_idx].in_tower == ST_TRUE)
            )
        )
        {
            _unit_stack[unit_stack_idx].unit_idx = unit_idx;

            if((_UNITS[unit_idx].moves2 > 0) && (_UNITS[unit_idx].Finished == ST_FALSE))
            {

                _unit_stack[unit_stack_idx].active = ST_TRUE;

                if(_UNITS[unit_idx].Status == us_Wait)
                {

                    _UNITS[unit_idx].Status = us_Ready;
                }

            }

            if(_UNITS[unit_idx].Status == us_Purify)
            {

                _unit_stack[unit_stack_idx].active = ST_FALSE;

            }

            unit_stack_idx++;

            assert(unit_stack_idx <= MAX_STACK);

        }

    }

    _unit_stack_count = unit_stack_idx;

}

// WZD o062p05
// Select_Unit_Stack(... *map_x, *map_y, map_plane ...) |-> Bring_Square_Into_View(*map_x, *map_y, unit_x, unit_y, map_plane);
/*
    If square (wx, wy) is not in the main map window at (*map_x, *map_y), centers the window on it (clamped to the world's top and bottom; x wraps);
    if it is, lets Scroll_Map_If_Square_On_Edge() scroll the window when the square is at its edge. Then resets the draw priorities and the entities on the map window.
*/
void Bring_Square_Into_View(int16_t * map_x, int16_t * map_y, int16_t wx, int16_t wy, int16_t wp)
{
    int16_t in_view = 0;
    int16_t l_wy = 0;
    int16_t l_wx = 0;

    l_wy = wy;

    in_view = ST_FALSE;

    if((*map_y <= l_wy) && ((*map_y + MAP_HEIGHT) > l_wy))
    {
        l_wx = wx;
        if((*map_x <= l_wx) && ((*map_x + MAP_WIDTH) > l_wx))
        {
            l_wx -= *map_x;  // the square's x in the map window
            in_view = ST_TRUE;
        }
        else
        {
            l_wx += WORLD_WIDTH;
            if((*map_x <= l_wx) && ((*map_x + MAP_WIDTH) > l_wx))
            {
                l_wx -= *map_x;
                in_view = ST_TRUE;
            }
        }
    }

    if(in_view == ST_FALSE)
    {
        // ¿ same logic as Center_Map() ?
        l_wx = wx - (MAP_WIDTH / 2);  // the map window's wx when centered on the square
        if(l_wx > 0) { *map_x = l_wx; }
        else { *map_x = ((l_wx + WORLD_WIDTH) % WORLD_WIDTH); }
        l_wy = wy - (MAP_HEIGHT / 2);  // the map window's wy when centered on the square
        if(l_wy > 0) { *map_y = l_wy; }
        else { *map_y = 0; }
        if(*map_y + MAP_HEIGHT >= WORLD_HEIGHT)
        {
            *map_y = (WORLD_HEIGHT - MAP_HEIGHT);  // (40 - 10) = 30
        }

        _prev_world_x = *map_x;
        _prev_world_y = *map_y;

        map_window_pixel_x = (_prev_world_x * SQUARE_WIDTH);
        map_window_pixel_y = (_prev_world_y * SQUARE_HEIGHT);

    }
    else
    {
        // HERE: map_x, map_y, wx, wy are as they were passed in
        Scroll_Map_If_Square_On_Edge(map_x, map_y, wx, wy, MAP_WIDTH, MAP_HEIGHT);
    }

    Set_Unit_Draw_Priority();
    Reset_Stack_Draw_Priority();

    Build_Map_Entities(*map_x, *map_y, wp);

}



// WZD o062p06
/*
    tests if Stack is in First or Last Column and Last or First Row
    prev_world_x,y to scroll Movement Map 1 world-sqaure right, left, down, or up
*/
int16_t Scroll_Map_If_Square_On_Edge(int16_t *map_x, int16_t *map_y, int16_t unit_x, int16_t unit_y, int16_t map_width, int16_t map_height)
{
    // int16_t l_map_x;
    // int16_t l_map_y;
    int16_t off_map_flag;

    // l_map_x = map_x;
    // l_map_y = map_y;

    off_map_flag = ST_FALSE;

    // ¿ Stack is in Fst Column of Movement Map ?
    if(*map_x == unit_x)
    {
        // ¿ map_x == 0 ?
        *map_x = *map_x - 1;  // move Map left 1 world-square
        if(*map_x < 0)
        {
            *map_x = *map_x + WORLD_WIDTH;  // move Map right 1 world-square
        }
        off_map_flag = ST_TRUE;  // set flag - map x,y changed
    }

    // ¿ Stack is in Lst Column of Movement Map ?
    if(((*map_x + map_width - 1) % WORLD_WIDTH) == unit_x)
    {
        *map_x = ((*map_x + 1) % WORLD_WIDTH);
        off_map_flag = ST_TRUE;  // set flag - map x,y changed
    }

    // ¿ Stack is in Lst Row of Movement Map ?
    if((*map_y + map_height - 1) == unit_y)
    {
        // ¿ Movement Map is not already at the botton edge of the World  i.e., the map is able to be moved down ?
        if((*map_y + map_height + 1) < WORLD_HEIGHT)
        {
            *map_y = *map_y + 1;  // move Map down 1 world-square
            off_map_flag = ST_TRUE;  // set flag - map x,y changed
        }
    }

    // ¿ Stack is in Fst Row of Movement Map ?
    if(*map_y == unit_y)
    {
        // ¿ Movement Map is not already at the top edge of the World  i.e., the map is able to be moved up ?
        if(*map_y != 0)
        {
            *map_y = *map_y - 1;  // move Map up 1 world-square
            off_map_flag = ST_TRUE;  // set flag - map x,y changed
        }
    }

    if(off_map_flag == ST_TRUE)
    {
        _prev_world_x = *map_x;
        _prev_world_y = *map_y;

        map_window_pixel_x = (_prev_world_x * SQUARE_WIDTH);
        map_window_pixel_y = (_prev_world_y * SQUARE_HEIGHT);
    }

    return off_map_flag;
}


// WZD o062p07
int16_t o062p07_dead_function(int16_t troop_count, int16_t troops[])
{

    if(troop_count >= 1) { }  /* OGBUG: dead code -- both paths return 0 */

    return ST_FALSE;

}


// WZD o062p08
/*
    Handle 'Unit Action' buttons/hotkeys

    no action 2, 6, 7
    action 1 sets status to action and sets inactive and unavailable
    destination_x, destination_y only used for Go-To, action 3

    Unit Action Patrol  calls with action 1
    Unit Action Done    calls with action 4
    Unit Action Wait    calls with action 5
    ¿ Special Unit Actions ? ¿ Settle, Meld, Build Road(s) ?

    action 0:  set Ready / Doing Nothing and available/unavailable; if unavailable, status is Reached Destination / Completed Action
    action 1:  if available, set status = action and set unavailable
    action 2:  DNE
    action 3:  Go-To
    action 4:  Reached Destination / Completed Action
    action 5:  Wait  if active and available, set status and inactive  (¿ unsets destination x,y ?)
    action 6:  DNE
    action 7:  DNE
    action 8:  Purify 

*/
void Set_Stack_Action(int16_t player_idx, int16_t * map_x, int16_t * map_y, int16_t * map_p, int16_t action, int16_t destination_x, int16_t destination_y)
{
    int16_t unit_type;
    int16_t case_1_count;
    int16_t itr_stack;
    int16_t unit_idx;

    case_1_count = 0;

    _stack_selection_changed = ST_TRUE;
    _move_stack_hook_called = ST_FALSE;

    switch(action)
    {
        case 0:  /* Ready */
        {
            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {
                unit_idx = _unit_stack[itr_stack].unit_idx;
                _UNITS[unit_idx].Status = 0;  /* us_Ready */
                _UNITS[unit_idx].Rd_Constr_Left = ST_UNDEFINED;
                if(_UNITS[unit_idx].moves2 > 0)
                {
                    _unit_stack[itr_stack].active = ST_TRUE;
                    _UNITS[unit_idx].Finished = ST_FALSE;
                }
                else
                {
                    _UNITS[unit_idx].Status = 4;  /* "DONE"  us_ReachedDest */
                    _UNITS[unit_idx].Finished = ST_TRUE;
                }
                _UNITS[unit_idx].dst_wx = 0;
                _UNITS[unit_idx].dst_wy = 0;
            }
        } break;
        case 1:
        case 2:
        {
            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {
                unit_idx = _unit_stack[itr_stack].unit_idx;
                if((_unit_stack[itr_stack].active != ST_FALSE) && (_UNITS[unit_idx].moves2 > 0) && (_UNITS[unit_idx].Finished == ST_FALSE))
                {
                    _UNITS[unit_idx].Status = (int8_t)action;
                    _UNITS[unit_idx].Finished = ST_TRUE;
                    _unit_stack[itr_stack].active = ST_FALSE;
                    _UNITS[unit_idx].dst_wx = 0;
                    _UNITS[unit_idx].dst_wy = 0;
                    case_1_count++;
                }

            }
        } break;
        case 3:  /* Go-To */
        {
            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {
                unit_idx = _unit_stack[itr_stack].unit_idx;
                /* OGBUG  no _unit_stack[].active test: the Go-To order and destination go to EVERY unit on the square that is Done, Go-To or Ready - including units the player deselected in the stack panel - and GoTo_Build_Group() then moves all units with that destination together */
                if((_UNITS[unit_idx].Status == us_ReachedDest) || (_UNITS[unit_idx].Status == us_GOTO) || (_UNITS[unit_idx].Status == us_Ready))
                {
                    _UNITS[unit_idx].Status = 3;  /* "GOTO"  us_GOTO */
                    _UNITS[unit_idx].dst_wx = (int8_t)destination_x;
                    _UNITS[unit_idx].dst_wy = (int8_t)destination_y;
                    /* CLAUDE */  /* asm: mov [es:bx+s_UNIT.Rd_Constr_Left], ST_UNDEFINED_DB */
                    _UNITS[unit_idx].Rd_Constr_Left = ST_UNDEFINED;
                }
            }
        } break;
        case 4:  /* "DONE"  ¿ completed on-going action (move path, pave path, purify) ? */
        {
            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {
                if(
                    (_unit_stack[itr_stack].active == ST_TRUE)
                    &&
                    (_UNITS[_unit_stack[itr_stack].unit_idx].Status != us_GOTO)
                    &&
                    (_UNITS[_unit_stack[itr_stack].unit_idx].Status != us_Purify)
                )
                {
                    unit_idx = _unit_stack[itr_stack].unit_idx;
                    _unit_stack[itr_stack].active = ST_FALSE;
                    _UNITS[unit_idx].Finished = ST_TRUE;
                    _UNITS[unit_idx].Status = us_ReachedDest;
                    _UNITS[unit_idx].Rd_Constr_Left = ST_UNDEFINED;
                    _UNITS[unit_idx].moves2 = 0;
                    _UNITS[unit_idx].dst_wx = 0;
                    _UNITS[unit_idx].dst_wy = 0;
                }
            }
        } break;
        case 5:  /* Wait */
        {
            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {
                unit_idx = _unit_stack[itr_stack].unit_idx;
                if((_unit_stack[itr_stack].active != ST_FALSE) && (_UNITS[unit_idx].moves2 > 0) && (_UNITS[unit_idx].Finished == ST_FALSE))
                {
                    _UNITS[unit_idx].Status = 5;  /* "WAIT"  us_Wait */
                    _unit_stack[itr_stack].active = ST_FALSE;
                    _UNITS[unit_idx].dst_wx = 0;
                    _UNITS[unit_idx].dst_wy = 0;
                }
            }
        } break;
        case 6:
        {

        } break;
        case 7:
        {

        } break;
        case 8:  /* Purify */
        {
            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {
                if(_unit_stack[itr_stack].active == ST_TRUE)
                {
                    unit_idx = _unit_stack[itr_stack].unit_idx;
                    unit_type = _UNITS[unit_idx].type;
                    if((_unit_type_table[unit_type].Abilities & UA_PURIFY) != 0)
                    {
                        _unit_stack[itr_stack].active = ST_FALSE;
                        _UNITS[unit_idx].Finished = ST_TRUE;
                        _UNITS[unit_idx].Status = us_Purify;
                        _UNITS[unit_idx].moves2 = 0;
                        _UNITS[unit_idx].dst_wx = 0;
                        _UNITS[unit_idx].dst_wy = 0;
                        _UNITS[unit_idx].Rd_Constr_Left = ST_UNDEFINED;
                    }
                }
            }
        } break;

    }

    Reset_Draw_Active_Stack();

    Set_Unit_Draw_Priority();

    Reset_Stack_Draw_Priority();

    Build_Map_Entities(*map_x, *map_y, *map_p);

}


// WZD o062p09
int16_t Teleport_Through_Earth_Gate(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t unit_array[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t moveable_units_count = 0;
    int16_t unit_count = 0;
    int16_t scout_range = 0;
    int16_t player_idx = 0;
    int16_t dst_city_idx = 0;
    int16_t did_earthgate = 0;
    int16_t src_city_idx = 0;
    int16_t unit_idx = 0;
    int16_t itr = 0;

    if(_unit_stack_count < 1) { return ST_FALSE; }

    dst_city_idx = Square_Has_City_2(wx, wy, wp);

    if(dst_city_idx == ST_UNDEFINED) { return ST_FALSE; }

    Player_Army_At_Square(wx, wy, wp, _current_player_idx, &unit_count, &unit_array[0]);

    if(unit_count >= 9) { return ST_FALSE; }

    moveable_units_count = 0;

    did_earthgate = ST_FALSE;

    unit_idx = _unit_stack[0].unit_idx;

    src_city_idx = Square_Has_City_2(_UNITS[unit_idx].wx, _UNITS[unit_idx].wy, _UNITS[unit_idx].wp);

    if(
        (src_city_idx != ST_UNDEFINED)
        &&
        (_CITIES[src_city_idx].wp == _CITIES[dst_city_idx].wp)
        &&
        (_CITIES[src_city_idx].owner_idx == _CITIES[dst_city_idx].owner_idx)
        &&
        (_CITIES[src_city_idx].enchantments[EARTH_GATE] == ST_TRUE)
        &&
        (_CITIES[dst_city_idx].enchantments[EARTH_GATE] == ST_TRUE)
    )
    {
        for(itr = 0; itr < _unit_stack_count; itr++)
        {
            unit_idx = _unit_stack[itr].unit_idx;
            if((_UNITS[unit_idx].Finished == ST_FALSE) && (_unit_stack[itr].active == ST_TRUE) && (_UNITS[unit_idx].moves2 > 0))
            {
                moveable_units_count++;
            }
        }

        if((moveable_units_count + unit_count) <= MAX_STACK)
        {
            for(itr = 0; itr < _unit_stack_count; itr++)
            {
                unit_idx = _unit_stack[itr].unit_idx;
                if((_UNITS[unit_idx].Finished == ST_FALSE) && (_unit_stack[itr].active == ST_TRUE) && (_UNITS[unit_idx].moves2 > 0))
                {
                    _UNITS[unit_idx].wx = _CITIES[dst_city_idx].wx;
                    _UNITS[unit_idx].wy = _CITIES[dst_city_idx].wy;
                    _UNITS[unit_idx].moves2 -= 2;
                    if(_UNITS[unit_idx].moves2 < 1) { _UNITS[unit_idx].Finished = ST_TRUE; }
                }
            }

            player_idx = _CITIES[src_city_idx].owner_idx;
            scout_range = Max_Scout_Range_At_Square(player_idx, wx, wy, wp);
            Contact_Players_In_Scouting_Range(player_idx, wx, wy, wp, scout_range);
            Set_Square_Explored_Flags_Range(wx, wy, wp, scout_range);
            _active_world_x = _CITIES[dst_city_idx].wx;
            _active_world_y = _CITIES[dst_city_idx].wy;
            Next_Idle_Stack(player_idx, &_map_x, &_map_y, &wp);
            did_earthgate = ST_TRUE;
            Update_Scouted_And_Contacted();
        }
    }

    return did_earthgate;
}


// WZD o062p10
void Map_Unit_Statistics_Popup(int16_t unit_idx, int16_t x1, int16_t y1, int16_t x2, int16_t y2)
{
    Set_Mouse_List(1, mouse_list_default);
    Load_Combat_Unit(unit_idx, global_battle_unit);
    Overland_Unit_Statistics_Popup(31, 6, x1, y1, x2, y2, uvt_Stat, unit_idx);
}



/*
    WIZARDS.EXE  ovr063
*/

// WZD o063p01
/*
    draws Gold Reserve and Mana Reserve
*/
void Draw_Reserves_Window(void)
{

    Set_Outline_Color(ST_TRANSPARENT);

    if(_players[player_idx].gold_reserve > 9999 || _players[player_idx].mana_reserve > 9999)
    {

        Set_Font_Style_Shadow_Down(0, 0, 0, 0);  // ¿ narrow ?

    }
    else
    {

        Set_Font_Style_Shadow_Down(1, 0, 0, 0);  // ¿ default / regular / normal ?

    }

    Set_Alias_Color(ST_GRAY);

    Print_Integer_Right(265, 68, _players[_current_player_idx].gold_reserve);
    Print_Integer_Right(303, 68, _players[_current_player_idx].mana_reserve);

    Set_Font_Style_Shadow_Down(0, 0, 0, 0);

    Print(268, 68, cstr_GP);
    Print(306, 68, cstr_MP);

    Set_Outline_Color(0);

}

// WZD o063p02
void Draw_Main_Map_Windows(int16_t * map_x, int16_t * map_y, int16_t map_plane, int16_t x_pos, int16_t y_pos, int16_t player_idx)
{
    Reset_Map_Draw();
    Set_Reduced_Map_Size(REDUCED_MAP_W, REDUCED_MAP_H);
    Draw_Maps(MAP_SCREEN_X, MAP_SCREEN_Y, MAP_WIDTH, MAP_HEIGHT, map_x, map_y, map_plane, x_pos, y_pos, player_idx);
    Draw(0, 0, main_background_seg);
    Draw_Reduced_Map_Window(REDUCED_MAP_X, REDUCED_MAP_Y, REDUCED_MAP_W, REDUCED_MAP_H);
    _help_entries[11].help_idx = ST_UNDEFINED;  // ¿ 'Next Turn' ?
    _help_entries[15].help_idx = ST_UNDEFINED;  // 'Gold Income'
    _help_entries[16].help_idx = ST_UNDEFINED;  // 'Food Reserve'
    _help_entries[24].help_idx = ST_UNDEFINED;  // 'Mana Income'
    if(_unit_stack_count > 0)
    {
        Draw_Unit_Window(_unit_window_start_x, _unit_window_start_y);
        Draw_Unit_Action_Buttons();
    }
    else
    {
        Draw_Summary_Window();
        Draw_Locked_Unit_Action_Buttons();
        Draw_Next_Turn_Button();
    }
    Draw_Reserves_Window();
    if(_active_stack_has_path == ST_TRUE) { Draw_Active_Stack_Movement_Path(_active_stack_path_length, &movepath_x_array[2], &movepath_y_array[2]); }
    Draw_Game_Buttons();
    Draw_Movement_Bar();
#ifdef STU_DEBUG  /* CLAUDE: debug hot-keys, compiled out of Release */
    if(DBG_debug_flag) { Main_Screen_Draw_Debug_Information(); }
#endif
}


// WZD o063p03
/*

¿¿¿
MoO2
_draw_ship_bitmap
_ship_bitmap
_combat_bitmap
???

SEE ALSO:  Set_Combat_Enchantment_Outline(); Draw_Combat_Enchantment_Outline();
*/
void Draw_Unit_Enchantment_Outline(int16_t unit_idx)
{
    int16_t enchantment_magic_realm = 0;
    uint32_t unit_enchantments = 0;

    unit_enchantments = _UNITS[unit_idx].enchantments;

    enchantment_magic_realm = ST_UNDEFINED;

    if(Unit_Has_Invisibility(unit_idx) == ST_TRUE) { unit_enchantments = 0; }

    if(unit_enchantments != 0)
    {

        if((unit_enchantments & UE_REGENERATION) != 0) { enchantment_magic_realm = mr_Nature; }
        else if((unit_enchantments & UE_RESIST_MAGIC) != 0) { enchantment_magic_realm = mr_Sorcery; }
        else if((unit_enchantments & UE_RIGHTEOUSNESS) != 0) { enchantment_magic_realm = mr_Life; }
        else if((unit_enchantments & UE_PLANAR_TRAVEL) != 0) { enchantment_magic_realm = mr_Life; }
        else if((unit_enchantments & UE_BLACK_CHANNELS) != 0) { enchantment_magic_realm = mr_Death; }
        else if((unit_enchantments & UE_LION_HEART) != 0) { enchantment_magic_realm = mr_Life; }
        else if((unit_enchantments & UE_IRON_SKIN) != 0) { enchantment_magic_realm = mr_Nature; }
        else if((unit_enchantments & UE_MAGIC_IMMUNITY) != 0) { enchantment_magic_realm = mr_Sorcery; }
        else if((unit_enchantments & UE_WIND_WALKING) != 0) { enchantment_magic_realm = mr_Sorcery; }
        else if((unit_enchantments & UE_ELEMENTAL_ARMOR) != 0) { enchantment_magic_realm = mr_Nature; }
        else if((unit_enchantments & UE_TRUE_SIGHT) != 0) { enchantment_magic_realm = mr_Life; }
        else if((unit_enchantments & UE_INVULNERABILITY) != 0) { enchantment_magic_realm = mr_Life; }
        else if((unit_enchantments & UE_PATH_FINDING) != 0) { enchantment_magic_realm = mr_Nature; }
        else if((unit_enchantments & UE_FLIGHT) != 0) { enchantment_magic_realm = mr_Sorcery; }
        else if((unit_enchantments & UE_ELDRITCH_WEAPON) != 0) { enchantment_magic_realm = mr_Chaos; }
        else if((unit_enchantments & UE_WRAITH_FORM) != 0) { enchantment_magic_realm = mr_Death; }
        else if((unit_enchantments & UE_GIANT_STRENGTH) != 0) { enchantment_magic_realm = mr_Nature; }
        else if((unit_enchantments & UE_IMMOLATION) != 0) { enchantment_magic_realm = mr_Chaos; }
        else if((unit_enchantments & UE_GUARDIAN_WIND ) != 0) { enchantment_magic_realm = mr_Sorcery; }
        else if((unit_enchantments & UE_SPELL_LOCK) != 0) { enchantment_magic_realm = mr_Sorcery; }
        else if((unit_enchantments & UE_HEROISM) != 0) { enchantment_magic_realm = mr_Life; }
        else if((unit_enchantments & UE_BERSERK) != 0) { enchantment_magic_realm = mr_Death; }
        else if((unit_enchantments & UE_HOLY_ARMOR) != 0) { enchantment_magic_realm = mr_Life; }
        else if((unit_enchantments & UE_WATER_WALKING) != 0) { enchantment_magic_realm = mr_Nature; }
        else if((unit_enchantments & UE_ENDURANCE) != 0) { enchantment_magic_realm = mr_Life; }
        else if((unit_enchantments & UE_CLOAK_OF_FEAR) != 0) { enchantment_magic_realm = mr_Death; }
        else if((unit_enchantments & UE_STONE_SKIN) != 0) { enchantment_magic_realm = mr_Nature; }
        else if((unit_enchantments & UE_FLAME_BLADE) != 0) { enchantment_magic_realm = mr_Chaos; }
        else if((unit_enchantments & UE_BLESS) != 0) { enchantment_magic_realm = mr_Life; }
        else if((unit_enchantments & UE_HOLY_WEAPON) != 0) { enchantment_magic_realm = mr_Life; }
        else if((unit_enchantments & UE_RESIST_ELEMENTS) != 0) { enchantment_magic_realm = mr_Nature; }
    }

    if(enchantment_magic_realm != ST_UNDEFINED)
    {
        Outline_Bitmap_Pixels_No_Glass(UnitDraw_WorkArea, 255);
        Bitmap_Aura_Pixels(UnitDraw_WorkArea, 255, &enchantment_outline_colors[enchantment_magic_realm][unit_enchantment_animation_count][0]);
    }

}


// WZD o063p04
void Cycle_Unit_Enchantment_Animation(void)
{
    unit_enchantment_animation_flag += 1;
    if(unit_enchantment_animation_flag > 1) { unit_enchantment_animation_flag = 0; }
    if(unit_enchantment_animation_flag < 1)
    {
        unit_enchantment_animation_count += 1;
        if(unit_enchantment_animation_count > 7) { unit_enchantment_animation_count = 0; }
    }
}


// WZD o063p05
void Draw_Unit_Picture(int16_t x, int16_t y, int16_t unit_idx, int16_t flag)
{
    int16_t unit_owner_idx = 0;
    int16_t unit_colored_backgrounds_idx = 0;
    switch(flag)
    {
        case 0: { } break;
        case 1:
        default:
        {
            unit_owner_idx = _UNITS[unit_idx].owner_idx;
            if(unit_owner_idx > ST_UNDEFINED)
            {
                if(unit_owner_idx == NEUTRAL_PLAYER_IDX)
                {
                    unit_colored_backgrounds_idx = NEUTRAL_PLAYER_IDX;
                    _players[unit_owner_idx].banner_id = NEUTRAL_PLAYER_IDX;
                }
                else
                {
                    unit_colored_backgrounds_idx = _players[unit_owner_idx].banner_id;
                }
                Draw(x, y, _unit_colored_backgrounds_seg[unit_colored_backgrounds_idx]);
            }
        } break;
    }
    Draw_Unit_Status_Figure(x, y, unit_idx, flag);
}


// WZD o063p06
/*
draws the unit's figure, in its owner's banner colors, at (x + 1, y + 1)
flag 0 to 3 also draws an invisible unit as a silhouette, a patrolling unit of the current player in gray, and the unit's enchantment outline
flag 0 and 1 also print the status letter of a unit of the current player: B building a road, G going somewhere (B when it is also building a road), C casting, P purifying
callers: Draw_Unit_Picture() (the map, flag 2), Draw_Outpost_Screen(), Army_List_Screen and the city screen's garrison (flag 1)
*/
void Draw_Unit_Status_Figure(int16_t x, int16_t y, int16_t unit_idx, int16_t flag)
{
    int16_t unit_type_idx = 0;
    int16_t unit_owner_idx = 0;
    int16_t banner_idx = 0;
    int16_t itr_color_remap = 0;
    uint8_t color_array[2] = { 0, 0 };
    uint8_t * vbb_ptr = 0;
    int16_t itr_width = 0;
    int16_t itr_height = 0;

    unit_type_idx = _UNITS[unit_idx].type;

    Set_Animation_Frame(_unit_type_table[unit_type_idx].pict_seg, 0);

    switch(flag)
    {
        case 0:
        {
            Set_Animation_Frame(_unit_type_table[unit_type_idx].pict_seg, 1);
            Draw_Picture_To_Bitmap(_unit_type_table[unit_type_idx].pict_seg, UnitDraw_WorkArea);
            unit_owner_idx = (int16_t)_UNITS[unit_idx].owner_idx;
            if(unit_owner_idx == NEUTRAL_PLAYER_IDX) { banner_idx = NEUTRAL_PLAYER_BANNER_COLOR_IDX; }
            else { banner_idx = (int16_t)_players[unit_owner_idx].banner_id; }
            for(itr_color_remap = 0; itr_color_remap < NUM_BANNER_REMAP_COLORS; itr_color_remap++)
            {
                Replace_Color(UnitDraw_WorkArea, BANNER_REMAP_COLOR_BASE + itr_color_remap, banner_remap_colors[((banner_idx * NUM_BANNER_REMAP_COLORS) + itr_color_remap)]);
            }
        } break;
        case 1:
        default:
        {
            Set_Animation_Frame(_unit_type_table[unit_type_idx].pict_seg, 1);
            unit_owner_idx = (int16_t)_UNITS[unit_idx].owner_idx;
            if(unit_owner_idx == NEUTRAL_PLAYER_IDX) { banner_idx = NEUTRAL_PLAYER_BANNER_COLOR_IDX; }
            else { banner_idx = (int16_t)_players[unit_owner_idx].banner_id; }
            Draw_Picture_To_Bitmap(_unit_type_table[unit_type_idx].pict_seg, UnitDraw_WorkArea);
            for(itr_color_remap = 0; itr_color_remap < NUM_BANNER_REMAP_COLORS; itr_color_remap++)
            {
                Replace_Color(UnitDraw_WorkArea, BANNER_REMAP_COLOR_BASE + itr_color_remap, banner_remap_colors[((banner_idx * NUM_BANNER_REMAP_COLORS) + itr_color_remap)]);
            }
        } break;
    }
    if((flag == 1) || (flag == 0) || (flag == 2) || (flag == 3))
    {

        if(Unit_Has_Invisibility(unit_idx) == ST_TRUE)
        {
            Replace_Color_All(UnitDraw_WorkArea, 233); // sets every non-transparent pixel; 233 means use remap colors - (233-232=1) remap color block 1
            Outline_Bitmap_Pixels(UnitDraw_WorkArea, ST_BLACK);
        }

        if((flag != 3) && 
            (_UNITS[unit_idx].Status == us_Patrol) && 
            (Unit_Has_Invisibility(unit_idx) == ST_FALSE)  && 
            (unit_owner_idx == _current_player_idx)
        )
        {
            Gray_Scale_Bitmap(UnitDraw_WorkArea, 1);  /* 1 is the first palette index of the gray ramp: each color's luminance / 16 (0-15) + 1, so the unit is redrawn in palette 1-16 */
        }
    
        Draw_Unit_Enchantment_Outline(unit_idx);
    }

    Set_Picture_Glassed(UnitDraw_WorkArea);  // sets for/enables remap colors
    Draw_Bitmap_Sprite(x+1, y+1, UnitDraw_WorkArea);

    /*
        BEGIN: Unit Status - Icon/Text
    */
    if((unit_owner_idx == _current_player_idx) && ((flag == 1) || (flag == 0)))
    {
        color_array[0] = 10;  // palette index 10
        color_array[1] = 15;  // palette index 15
        Set_Remap_Font_Style(0, &color_array[0]); // set font style num 0; set font colors block 15
        Set_Outline_Color(4);
        Set_Font_Style_Shadow_Down(0, 15, 0, 0); // set font style num 0; set normal,highlight,special colors - blocks 15,0,0; set shadow bottom right

        switch(_UNITS[unit_idx].Status)
        {
            case us_BuildRoad:
            {
                Print(x+2, y+2, str_hotkey_B__ovr057);
            } break;
            case us_GOTO:
            {
                if(_UNITS[unit_idx].Rd_Constr_Left == ST_UNDEFINED) { Print(x+2, y+2, str_status_G__MainScr); }
                else { Print(x+2, y+2, str_hotkey_B__ovr057); }
            } break;
            case us_Casting:
            case us_Unknown_7:
            {
                Print(x+4, y+5, cnst_HOTKEY_C_2);  // 'MoM Demo' "Casting"
            } break;
            case us_Purify:
            {
                Print(x+2, y+2, hotkey_PlaneButton);
            } break;
        }
    }
    /*
        END: Unit Status - Icon/Text
    */

}


// WZD o063p07
void Draw_Unit_Attributes(int16_t x, int16_t y, int16_t unit_idx)
{
    int8_t Weapon_Quality = 0;
    int16_t Relative_Zero_Level = 0;
    int16_t icon_ctr = 0;
    int16_t bar_length = 0;
    int16_t current_hits = 0;
    int16_t max_hits = 0;
    int16_t wpn_y_start = 0;
    int16_t wpn_x_start = 0;
    int16_t ep_y_start = 0;
    int16_t ep_x_start = 0;
    int16_t level_ctr = 0;
    uint8_t unit_type = 0;
    uint8_t bar_color = 0;
    SAMB_ptr experience_level_icon_seg = 0;
    SAMB_ptr weapon_type_icon_seg = 0;

    unit_type = _UNITS[unit_idx].type;

    /*
        BEGIN: Draw Unit Damage Bar
    */
    max_hits = Unit_Hit_Points(unit_idx) * _unit_type_table[unit_type].Figures;

    current_hits = max_hits - _UNITS[unit_idx].Damage;

    // cmp  current_hits, max_hits; jz ... So, != OR just <
    if((current_hits != max_hits) && (current_hits > 0) )
    {
        // NOTE: `CWD; IDIV;` is 'divide', 'not 'modulus'
        bar_length = (((current_hits * 10) / max_hits) - 1);  // `- 1`, because Line() will draw one pixel, then this length

        if(bar_length >= 6) { bar_color = DAMAGE_BAR_GREEN; }
        else if(bar_length >= 3) { bar_color = DAMAGE_BAR_YELLOW; }
        else { bar_color = DAMAGE_BAR_RED; }

        Line(x + 5, y + 19, x + bar_length + 5, y + 19, bar_color);

    }
    /*
        END: Draw Unit Damage Bar
    */

    /*
        BEGIN: Experience Level - "Circle"/"Ring"/"Medal"/"Icon"
    */
    if(_UNITS[unit_idx].Level > 0)
    {
        if(_UNITS[unit_idx].Level > 6)  /* ¿ Only Hero - Super Hero - Ring Symbol - {1 Red, 2 Red} */
        {
            experience_level_icon_seg = main_red_medal_icon;
            Relative_Zero_Level = 6;
        }
        else if(_UNITS[unit_idx].Level > 6)
        {
            experience_level_icon_seg = main_gold_medal_icon;
            Relative_Zero_Level = 3;
        }
        else
        {
            experience_level_icon_seg = main_white_medal_icon;
            Relative_Zero_Level = 0;
        }
        icon_ctr = 0;
        level_ctr = Relative_Zero_Level;
        while(_UNITS[unit_idx].Level > level_ctr)
        {
            ep_x_start = 2 + x + (icon_ctr * 4);
            ep_y_start = y + 21;
            Draw(ep_x_start, ep_y_start, experience_level_icon_seg);
            icon_ctr++;
            level_ctr++;
        }
    }
    /*
        END: Experience Level - "Circle"/"Ring"/"Medal"/"Icon"
    */

    /*
        BEGIN: Weapon - "magic", "mithril", "adamantium"
    */
        Weapon_Quality = (_UNITS[unit_idx].mutations & 0x03);  /* mask-off bits besides weapon quality;  bit set - 1st and/or 2nd  OR  2^2 values {0,1,2,3} */
        if(Weapon_Quality > 0)
        {
            wpn_x_start = x + 13;
            wpn_y_start = y + 19;

            switch(Weapon_Quality)
            {
                case 1:
                {
                    /* WQ_Magic */
                    weapon_type_icon_seg = main_magic_weapon_icon;
                } break;
                case 2:
                {
                    /* WQ_Mithril */
                    weapon_type_icon_seg = main_mithril_weapon_icon;
                } break;
                case 3:
                {
                    /* WQ_Adamantium */
                    weapon_type_icon_seg = main_adamantium_weapon_icon;
                } break;
            }
            Set_Animation_Frame(weapon_type_icon_seg, unit_weapon_type_animation_count);
            Draw(wpn_x_start, wpn_y_start, weapon_type_icon_seg);
        }
    /*
        END: Weapon - "Circle"/"Ring"/"Medal"/"Icon"
    */

}


// WZD o063p08
void Draw_Movement_Bar(void)
{
    uint16_t movement_points;

    // _help_entries+0AAh = ST_UNDEFINED

    if(_unit_stack_count > 0)
    {
        movement_points = Active_Stack_Moves();
        // movement_points = 17;
        if(movement_points != 0)
        {
            // _help_entries+0AAh = HLP_MOVES
            Set_Font_Style_Shadow_Down(1,1,0,0);
            Set_Outline_Color(0);
            Set_Alias_Color(0);
            Print(246, 167, cnst_Moves);
            Print_Moves_String(275, 167, movement_points, ST_FALSE);

            Set_Font_Style(1,1,0,0);
            Set_Outline_Color(0);
            Set_Alias_Color(0);
            Print(246, 168, cnst_Moves);
            Print_Moves_String(275, 168, movement_points, ST_FALSE);

            Set_Font_Style(1,0,0,0);
            Set_Alias_Color(0);
            Print(246, 167, cnst_Moves);
            Print_Moves_String(275, 167, movement_points, ST_FALSE);

            Draw_Movement_Mode_Icons(286, 167, ST_UNDEFINED);
        }
    }

}


// WZD o063p09
/*
    if called with unit_idx = -1, _unit_stack_count MUST BE >= 1
    Draw_Movement_Bar() calls with unit_idx = ST_UNDEFINED
*/
void Draw_Movement_Mode_Icons(int16_t x, int16_t y, int16_t unit_idx)
{
    int16_t movement_icons[MOVEMENT_MODE_FLAG_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t movement_mode_flags[MOVEMENT_MODE_FLAG_COUNT] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t stack = 0;
    int16_t x_start = 0;
    int itr = 0;
    int movement_mode_icon_count = 0;

    /* CLAUDE */  /* asm: cmp _unit_stack_count, 1 / jge, cmp unit_idx, -1 / jnz, else @@Return_FALSE - nothing is drawn */
    if((_unit_stack_count < 1) && (unit_idx == ST_UNDEFINED)) { return; }

    // if(_unit_stack_count >= 1 || unit_idx != ST_UNDEFINED)
    {

        /* OGBUG  (no effect) all 9 words of s_Movement_Modes are cleared here, and mm_PlanarTravel keeps its 0 unless Stack_Has_Planar_Travel() succeeds below - it relies on this clear */
        for(itr = 0; itr < MOVEMENT_MODE_FLAG_COUNT; itr++)
        {
            movement_mode_flags[itr] = ST_FALSE;
        }

        if(unit_idx == ST_UNDEFINED)
        {
            Get_Active_Stack_Movement_Modes(&movement_mode_flags[0]);
        }
        else
        {
            stack = unit_idx;
            Get_Army_Movement_Modes(&movement_mode_flags[0], &stack, 1);
        }

    }

    /* Stack_Has_Planar_Travel() tests the active stack, not unit_idx, so a call for one unit would show the stack's Planar Travel; it never shows, because the
       only caller, Draw_Movement_Bar(), passes ST_UNDEFINED */
    if(Stack_Has_Planar_Travel() == ST_TRUE)
    {
        // movement_mode_flags.mm_PlanarTravel = ST_TRUE;
        movement_mode_flags[OFS_PLANARTRAVEL] = ST_TRUE;
    }

    movement_mode_icon_count = 0;
    // if(movement_mode_flags.mm_PlanarTravel == ST_TRUE)
    if(movement_mode_flags[OFS_PLANARTRAVEL] == ST_TRUE)
    {
        movement_icons[movement_mode_icon_count] = 6;  /* M_PShift_Icon */
        movement_mode_icon_count++;
    }

    // if(movement_mode_flags.mm_Flying == ST_TRUE)
    if(movement_mode_flags[OFS_FLYING] == ST_TRUE)
    {
        movement_icons[movement_mode_icon_count] = 4;  /* M_Fly_Icon */
        movement_mode_icon_count++;
    }
    else if(movement_mode_flags[OFS_SAILING] == ST_TRUE)
    {
        movement_icons[movement_mode_icon_count] = 0;  /* M_Sail_Icon */
        movement_mode_icon_count++;
    }
    else
    {

        if( (movement_mode_flags[OFS_FORESTER] == ST_TRUE) && (movement_mode_flags[OFS_MOUNTAINEER] == ST_TRUE) )
        {
            movement_icons[movement_mode_icon_count] = 5;  /* M_Pathf_Icon */
            movement_mode_icon_count++;
        }
        else
        {
            // if(movement_mode_flags.mm_Forester == ST_TRUE)
            if(movement_mode_flags[OFS_FORESTER] == ST_TRUE)
            {
                movement_icons[movement_mode_icon_count] = 3;  /* M_Forest_Icon */
                movement_mode_icon_count++;

            }
                if(movement_mode_flags[OFS_MOUNTAINEER] == ST_TRUE)
                {
                    movement_icons[movement_mode_icon_count] = 2;  /* M_Mntn_Icon */
                    movement_mode_icon_count++;

                }
        }

        if(movement_mode_flags[OFS_SWIMMING] == ST_TRUE)
        {
            movement_icons[movement_mode_icon_count] = 1;  /* M_Swim_Icon */
            movement_mode_icon_count++;
        }
    }

    if(movement_mode_icon_count == 0)
    {
        movement_icons[movement_mode_icon_count] = 8;  /* M_Grnd_Icon */
        movement_mode_icon_count++;
    }

    x += ((3 - movement_mode_icon_count) * 10);

    for(itr = 0; itr < movement_mode_icon_count; itr++)
    {
        x_start = x + (itr * 10);
        Draw(x_start, y, movement_mode_icons[movement_icons[itr]]);
    }

}


// WZD o063p10
int16_t Stack_Has_Planar_Travel(void)
{
    int16_t itr;
    int16_t stack_has_no_active_units;
    int16_t has_planartravel;
    int16_t stack_on_astral_gate;
    int16_t unit_idx;

    stack_has_no_active_units = ST_TRUE;

    for(itr = 0; (itr < _unit_stack_count) && (stack_has_no_active_units == ST_TRUE); itr++)
    {
        if(_unit_stack[itr].active != ST_FALSE) { stack_has_no_active_units = ST_FALSE; }
    }

    if(stack_has_no_active_units == ST_TRUE)
    {
        for(itr = 0; itr < _unit_stack_count; itr++)
        {
            _unit_stack[itr].active = ST_TRUE;
        }
    }

    has_planartravel = ST_FALSE;

    stack_on_astral_gate = Stack_Is_On_Astral_Gate();

    // Unused_Local = 0

    for(itr = 0; itr < _unit_stack_count; itr++)
    {
        unit_idx = _unit_stack[itr].unit_idx;
        if(_unit_stack[itr].active == ST_TRUE)
        {
            if(
                ((_UNITS[unit_idx].enchantments & UE_PLANAR_TRAVEL) != 0)
                ||
                ((_unit_type_table[_UNITS[unit_idx].type].Abilities & UA_PLANARTRAVEL) != 0)
                ||
                (Unit_Has_Planar_Travel_Item(unit_idx) == ST_TRUE)
            )
            {
                has_planartravel = ST_TRUE;
            }
            else
            {
                has_planartravel = ST_FALSE;
            }
        }
    }

    if(stack_has_no_active_units == ST_TRUE)
    {
        for(itr = 0; itr < _unit_stack_count; itr++)
        {
            _unit_stack[itr].active = ST_FALSE;
        }
    }

    return has_planartravel;
}


// WZD o063p11
/*
OON XREF: Stack_Has_Planar_Travel()
*/
int16_t Stack_Is_On_Astral_Gate(void)
{
    int16_t astral_gate;
    int16_t city_idx;
    int16_t unit_idx;

    astral_gate = ST_FALSE;

    unit_idx = _unit_stack[0].unit_idx;

    city_idx = Square_Has_City_2(UNITX(), UNITY(), 0);

    if(city_idx == ST_UNDEFINED) { city_idx = Square_Has_City_2(UNITX(), UNITY(), 1); }

    if((city_idx != ST_UNDEFINED) && (_CITIES[city_idx].enchantments[ASTRAL_GATE] == ST_TRUE)) { astral_gate = ST_TRUE; }

    return astral_gate;
}


// WZD o063p12
// OVL_GetStackHMoves
// OVL_GetStackHMoves_1
/*
    movement points to be used for 'move stack'
    ¿ just here to avoid loading the overlay for 'Move Stack' ?
        ...which would mean being in ovr063 is meaingful?
        ...and ovr097 is differently meaningful?
            ...and, cause called by ovr095?

*/
int16_t Active_Stack_Moves(void)
{
/*
    XREFs
        j_Active_Stack_Moves()
        Active_Stack_Moves()

    j_Active_Stack_Moves()
        Main_Screen()
        Move_Active_Stack_By_Key
        Update_Stack_Selection


        loops through current stack
            checks for active
            checks if the unit type is/has/does transport/carries units
                breaks and assigns units current moves2
            checks for wind walking - ability or enchantment
                does not break, but assigns units current moves2
        Scenarios/Use-Cases:
            stack does not have a 'carries units' and does not have a 'has wind walking'
            stack does have a 'carries units' but does not have a 'has wind walking'
            stack does not have a 'carries units' but does have a 'has wind walking'

            if stack does have a 'carries units', that is that and its are the movement points
            ...
            ? nay 'carries units', nay 'has wind walking' ?
                returns lowest moves2 of 'active' units

    NOTE: you can have multiple transport units in a stack

    almost the same code as in WZD ovr097 Army_Moves2()
    Army_Moves2() breaks after Unit_Has_Wind_Walking(); does not have stack_has_windwalker or windwalker_unit_idx
    OON XREF STK_Move() WZD o095p01

    */
    int16_t stack_has_windwalker;
    int16_t windwalker_unit_idx;
    int16_t movement_points;
    int16_t tmp_unit_idx;
    int16_t itr_stack;
    int8_t tmp_unit_type;  // DNE in Dasm

    movement_points = 1000;

    stack_has_windwalker = ST_FALSE;

    for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
    {
        tmp_unit_idx = _unit_stack[itr_stack].unit_idx;
        if(_unit_stack[itr_stack].active == ST_TRUE)
        {
            if(_UNITS[tmp_unit_idx].moves2 < movement_points) { movement_points = _UNITS[tmp_unit_idx].moves2; }

            tmp_unit_type = _UNITS[tmp_unit_idx].type;
            if(_unit_type_table[tmp_unit_type].Transport > 0)
            {
                movement_points = _UNITS[tmp_unit_idx].moves2;
                break;
            }

            /* OGBUG  unlike the transport case (and Army_Moves2(), the mover) there is no break: the Wind Walker's moves are taken, then the minimum over the active units after it is taken again - a Wind Walking stack whose later unit is out of moves shows 0 moves, and a map click sets a Go-To instead of moving */
            if(Unit_Has_Wind_Walking(tmp_unit_idx) == ST_TRUE)
            {
                stack_has_windwalker = ST_TRUE;
                windwalker_unit_idx = tmp_unit_idx;
                movement_points = _UNITS[tmp_unit_idx].moves2;
            }
        }
    }

    if(movement_points == 1000) { movement_points = 0; }

    stack_moves = movement_points;

    return stack_moves;
}


// WZD o063p13
/*
    does not test for 'active'
        ... vs. WZD o063p12 Active_Stack_Moves()
*/
int16_t Stack_Moves(void)
{
    int16_t windwalker_unit_idx = 0;
    int16_t stack_has_windwalker = 0;
    int16_t movement_points = 0;
    int16_t itr_stack = 0;
    int16_t unit_idx = 0;

    movement_points = 1000;

    stack_has_windwalker = ST_FALSE;

    for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
    {
        unit_idx = _unit_stack[itr_stack].unit_idx;
        if(_UNITS[unit_idx].moves2 < movement_points) { movement_points = _UNITS[unit_idx].moves2; }
        if(_unit_type_table[_UNITS[unit_idx].type].Transport > 0)
        {
            movement_points = _UNITS[unit_idx].moves2;
            break;
        }
        /* OGBUG  no break, as in Active_Stack_Moves(): the minimum is overwritten with the Wind Walker's moves on meeting one, then the minimum over the units after it is taken again, so the result depends on unit order */
        if(Unit_Has_Wind_Walking(unit_idx) == ST_TRUE)
        {
            stack_has_windwalker = ST_TRUE;
            movement_points = _UNITS[unit_idx].moves2;
            windwalker_unit_idx = unit_idx;
        }
    }

    if(stack_has_windwalker == ST_TRUE)
    {
        if(_UNITS[windwalker_unit_idx].moves2 > 0)
        {
            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {
                unit_idx = _unit_stack[itr_stack].unit_idx;

                if( (_UNITS[unit_idx].moves2 < 1) && (Unit_Has_Wind_Walking(unit_idx) != ST_TRUE) )
                {
                    _UNITS[unit_idx].moves2 = 1;
                    _UNITS[unit_idx].Finished = ST_FALSE;
                }
            }
        }
    }

    if(movement_points == 1000) { movement_points = 0; }

    stack_moves = movement_points;

    return stack_moves;
}


// WZD o063p14
/*
Square_Has_City_2() === Square_Has_City()
...different order of checking the three parameters
*/
int16_t Square_Has_City_2(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t has_city = 0;
    int16_t itr = 0;
    has_city = ST_UNDEFINED;
    for(itr = 0; ((itr < _cities) && (has_city == ST_UNDEFINED)); itr++)
    {
        if((_CITIES[itr].wx == wx) && (_CITIES[itr].wy == wy) && (_CITIES[itr].wp == wp)) { has_city = itr; }
    }
    return has_city;
}


// WZD o063p15
/*
    returns {F,T} - any player has 'Planar Seal'
*/
int16_t Planar_Seal_Is_Active(void)
{
    int16_t itr_players = 0;
    int16_t planar_seal = 0;

    planar_seal = ST_FALSE;

    for(itr_players = 0; ((itr_players < _num_players) && (planar_seal == ST_FALSE)); itr_players++)
    {
        if(_players[itr_players].Globals[PLANAR_SEAL] > 0) { planar_seal = ST_TRUE; }
    }

    return planar_seal;
}



/* 
    WIZARDS.EXE  ovr064
*/

// WZD o064p01
void Allocate_Reduced_Map_2(void)
{
    _reduced_map_seg = Allocate_First_Block(_screen_seg, 303);  // 303 * 16 = 4848 bytes
}


// WZD o064p02
/*
called from GAME_Overland_Init()  <-|  WZD_Startup_MainGame()  <-|  _main()
*/
void Allocate_Reduced_Map(void)
{
    _reduced_map_seg = Allocate_First_Block(_screen_seg, 303);  // 303 * 16 = 4848 bytes
}


// WZD o064p03
// ¿ subset of Draw_Maps() ?
/*

*/
void Update_Reduced_Map_Picture(void)
{
    int16_t reduced_map_window_wx = 0;
    int16_t reduced_map_window_wy = 0;
    int16_t reduced_map_width = 0;
    int16_t reduced_map_height = 0;

    reduced_map_width = REDUCED_MAP_W;
    reduced_map_height = REDUCED_MAP_H;

    Set_Reduced_Map_Size(reduced_map_width, reduced_map_height);

    Get_Reduced_Map_Coords(&reduced_map_window_wx, &reduced_map_window_wy, ((_map_x + (MAP_WIDTH / 2)) % WORLD_WIDTH), (_map_y + (MAP_HEIGHT / 2)), reduced_map_width, reduced_map_height);

    Create_Reduced_Map_Picture(reduced_map_window_wx, reduced_map_window_wy, _map_plane, _reduced_map_seg, reduced_map_width, reduced_map_height, 0, 0, 0);
}

// WZD o064p04
void Draw_Summary_Window(void)
{
    int16_t uu_array[6] = { 0, 0, 0, 0, 0, 0 };
    uint8_t colors[4] = { 0, 0, 0, 0 };
    int16_t mana = 0;
    int16_t food = 0;
    int16_t gold = 0;
    int16_t active_event_id = 0;
    int16_t itr = 0;
    uint8_t color_index = 0;

    gold = 0;  // DNE in Dasm
    food = 0;  // DNE in Dasm
    mana = 0;  // DNE in Dasm

    _help_entries[15].help_idx = ST_UNDEFINED;
    _help_entries[16].help_idx = ST_UNDEFINED;
    _help_entries[24].help_idx = ST_UNDEFINED;

    if(_unit_stack_count >= 1) { return; }

    _help_entries[7].help_idx = ST_UNDEFINED;
    _help_entries[8].help_idx = ST_UNDEFINED;
    _help_entries[9].help_idx = ST_UNDEFINED;
    _help_entries[10].help_idx = ST_UNDEFINED;

    _help_entries[15].help_idx = HLP_GOLD_INCOME;
    _help_entries[16].help_idx = HLP_FOOD_RESERVE;
    _help_entries[24].help_idx = HLP_MANA_INCOME;
    
    Draw(240, 76, deselect_background);

    Player_Resource_Income_Total(_current_player_idx, &gold, &food, &mana);

    colors[0] = 198;
    colors[1] = 198;
    colors[2] = 198;

    Set_Remap_Font_Style(0, colors);

    Set_Outline_Color(ST_BLACK);

    if(gold < 0)
    {
        if(cycle_incomes > ST_UNDEFINED) { Set_Font_Style_Outline(0, 15, 0, 0); }
        else { Set_Font_Style_Outline(0, 2, 0, 0); }
        Set_Alias_Color(ST_TRANSPARENT);
    }
    else
    {
        Set_Font_Style_Outline(0, 4, 0, 0);
        Set_Alias_Color(184);  // 184d  B8h  ~"dark gold"
    }
    Print_Integer_Right(273, 101, gold);
    Print(278, 101, cstr_Gold);

    if(food < 0)
    {
        if(cycle_incomes > ST_UNDEFINED) { Set_Font_Style_Outline(0, 15, 0, 0); }
        else { Set_Font_Style_Outline(0, 2, 0, 0); }
        Set_Alias_Color(ST_TRANSPARENT);
    }
    else
    {
        Set_Font_Style_Outline(0, 4, 0, 0);
        Set_Alias_Color(184);
    }
    Print_Integer_Right(273, 133, food);
    Print(278, 133, cstr_Food);


    if(mana < 0)
    {
        if(cycle_incomes > ST_UNDEFINED) { Set_Font_Style_Outline(0, 15, 0, 0); }
        else { Set_Font_Style_Outline(0, 2, 0, 0); }
        Set_Alias_Color(ST_TRANSPARENT);
    }
    else
    {
        Set_Font_Style_Outline(0, 4, 0, 0);
        Set_Alias_Color(184);
    }
    Print_Integer_Right(273, 165, mana);
    Print(278, 165, cstr_Mana);

    Set_Font_Spacing_Width(1);

    active_event_id = 0;

    for(itr = 0; itr < 6; itr++)
    {
        uu_array[itr] = ST_UNDEFINED;
    }

    _help_entries[18].help_idx = ST_UNDEFINED;
    _help_entries[19].help_idx = ST_UNDEFINED;
    _help_entries[20].help_idx = ST_UNDEFINED;
    _help_entries[21].help_idx = ST_UNDEFINED;
    _help_entries[22].help_idx = ST_UNDEFINED;
    _help_entries[23].help_idx = ST_UNDEFINED;

    active_event_id = ST_UNDEFINED;

    /*
        BEGIN: Conjunction - Sorcery, Chaos, Nature
    */
    if(events_table->Conjunction_Sorcery_Status == 2)
    {
        colors[0] = 0;
        colors[1] = 172;
        Set_Remap_Font_Style(0, colors);
        Set_Outline_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Print_Centered(280, 157, cstr_Conjunction);
        active_event_id = 0;
    }

    if(events_table->Conjunction_Chaos_Status == 2)
    {
        colors[0] = 0;
        colors[1] = 201;
        Set_Remap_Font_Style(0, colors);
        Set_Outline_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Print_Centered(280, 158, cstr_Conjunction);
        active_event_id = 1;
    }

    if(events_table->Conjunction_Nature_Status == 2)
    {
        colors[0] = 0;
        colors[1] = 217;
        Set_Remap_Font_Style(0, colors);
        Set_Outline_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Print_Centered(280, 158, cstr_Conjunction);
        active_event_id = 2;
    }
    /*
        END: Conjunction - Sorcery, Chaos, Nature
    */

    if(events_table->Bad_Moon_Status == 2)
    {
        colors[0] = 0;
        colors[1] = 9;
        Set_Remap_Font_Style(0, colors);
        Set_Outline_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Print_Centered(280, 158, cstr_Bad_Moon);
        active_event_id = 3;
    }

    if(events_table->Good_Moon_Status == 2)
    {
        colors[0] = 0;
        colors[1] = 15;
        Set_Remap_Font_Style(0, colors);
        Set_Outline_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Print_Centered(280, 158, cstr_Good_Moon);
        active_event_id = 4;
    }

    if(events_table->Mana_Short_Status == 2)
    {
        colors[0] = 0;
        colors[1] = 123;
        Set_Remap_Font_Style(0, colors);
        Set_Outline_Color(0);
        Set_Font_Style_Outline(0, 15, 0, 0);
        Print_Centered(280, 158, cstr_Mana_Short);
        active_event_id = 5;
    }

    if(active_event_id > ST_UNDEFINED)
    {
        _help_entries[(18 + active_event_id)].help_idx = (HLP_BLUE_CONJUNCTION + active_event_id);
        _help_entries[(18 + active_event_id)].x1 = 260;
        _help_entries[(18 + active_event_id)].y1 = 157;
        _help_entries[(18 + active_event_id)].x2 = 300;
        _help_entries[(18 + active_event_id)].y2 = 163;
    }

    // cycles reds for negative values
    if(cycle_incomes > ST_UNDEFINED) { Cycle_Palette_Color(198, 40, 0, 0, 63, 0, 0, 3); }

}


// WZD o064p05
void Draw_Next_Turn_Button(void)
{

    // _help_entries.Entry_Index+6Eh = ST_UNDEFINED;

    if(all_units_moved == ST_TRUE)
    {
        // _help_entries.Entry_Index+6Eh = HLP_NEXT_TURN

        Draw(240, 173, next_turn_background_seg);

        Set_Draw_Active_Stack_Never();

        if(current_screen == ST_UNDEFINED) { Draw(246, 178, next_turn_button_seg); }
        else { Cycle_Unit_Enchantment_Animation(); }
    }

}


// WZD o064p06
void Disable_Income_Warning(void)
{
    cycle_incomes = -1;
}


// WZD o064p07
void Enable_Income_Warning(void)
{
    cycle_incomes = 0;
}


// WZD o064p08
void Draw_Locked_Unit_Action_Buttons(void)
{

    Set_Animation_Frame(main_lock_done_button, 0);
    Draw(246, 176, main_lock_done_button);

    Set_Animation_Frame(main_lock_patrol_button, 0);
    Draw(280, 176, main_lock_patrol_button);

    Set_Animation_Frame(main_lock_wait_button, 0);
    Draw(246, 186, main_lock_wait_button);

    if(special_action_flag == ST_UNDEFINED)
    {
        Set_Animation_Frame(main_lock_build_button, 0);
        Draw(280, 186, main_lock_build_button);
    }
    else
    {
        Set_Animation_Frame(main_lock_purify_button, 0);
        Draw(280, 186, main_lock_purify_button);
    }

}


// WZD o064p09
void Get_Unit_Window_Picture_XY(int16_t stack_idx, int16_t * x1, int16_t * y1, int16_t * x2, int16_t * y2)
{

    /* CLAUDE */  /* done: UNIT_WINDOW_COLUMNS, UNIT_WINDOW_CELL_WIDTH, UNIT_WINDOW_CELL_HEIGHT (MOM_DEF.h); x2 / y2 are the last pixel of the cell */
    // TODO(JimBalcomb,20230616): add module-scoped (manifest) contstants for the magic-numbers used here-in
    // 3 for figures width, 3 for figures height
    // ¿ 23 for figures background width, 29 for figures background height ?
    // ¿ 22 for figrues width, 28 for figures height ?
    *x1 = _unit_window_start_x + ((stack_idx % UNIT_WINDOW_COLUMNS) * UNIT_WINDOW_CELL_WIDTH);
    *y1 = _unit_window_start_y + ((stack_idx / UNIT_WINDOW_COLUMNS) * UNIT_WINDOW_CELL_HEIGHT);
    *x2 = *x1 + (UNIT_WINDOW_CELL_WIDTH - 1);
    *y2 = *y1 + (UNIT_WINDOW_CELL_HEIGHT - 1);

}

// WZD o064p10
void Set_Active_Stack_Movement_Path(int16_t unit_idx)
{
    int16_t boatriders[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t movement_mode_flags[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t movepath_idx = 0;
    int16_t road_src_wy = 0;
    int16_t road_src_wx = 0;
    int16_t owner_idx = 0;
    int16_t troop_count = 0;
    int16_t boatrider_count = 0;
    int16_t unit_goto_wy = 0;
    int16_t unit_goto_wx = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t goto_units_count = 0;
    int16_t l_unit_idx = 0;
    int16_t unit_stack_idx = 0;
    int16_t itr_troops = 0;
    int16_t itr = 0;

    unit_wx = _UNITS[unit_idx].wx;
    unit_wy = _UNITS[unit_idx].wy;
    unit_goto_wx = _UNITS[unit_idx].dst_wx;
    unit_goto_wy = _UNITS[unit_idx].dst_wy;
    owner_idx = _UNITS[unit_idx].owner_idx;

    troop_count = _unit_stack_count;

    goto_units_count = 0;

    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        troops[itr_troops] = _unit_stack[itr_troops].unit_idx;
        if(_UNITS[troops[itr_troops]].Status == us_GOTO) { goto_units_count++; }
    }

    if(goto_units_count < 1) { return; }

    Get_Army_Movement_Modes(&movement_mode_flags[0], &troops[0], troop_count);

    boatrider_count = Get_Boat_Riders(troop_count, &troops[0], &boatriders[0]);

    if(_UNITS[unit_idx].Rd_Constr_Left != ST_UNDEFINED)
    {
        road_src_wx = _UNITS[unit_idx].Rd_From_X;
        road_src_wy = _UNITS[unit_idx].Rd_From_Y;

        _active_stack_path_length = Path_Wrap(road_src_wx, road_src_wy, unit_goto_wx, unit_goto_wy, &movepath_x_array[2], &movepath_y_array[2], WORLD_WIDTH);

        movepath_idx = ST_UNDEFINED;

        for(itr = 0; itr < _active_stack_path_length; itr++)
        {
            if((movepath_x_array[(2 + itr)] == unit_wx) && (movepath_y_array[(2 + itr)] == unit_wy)) { movepath_idx = itr; }
        }

        if(movepath_idx != ST_UNDEFINED) { _active_stack_path_length -= (movepath_idx - 1); }

        for(itr = 0; itr < _active_stack_path_length; itr++)
        {
            movepath_x_array[(2 + itr)] = movepath_x_array[(3 + itr)];
            movepath_y_array[(2 + itr)] = movepath_y_array[(3 + itr)];
        }

    }
    else
    {
        _active_stack_path_length = Make_Move_Path(
            movement_mode_flags[0],
            movement_mode_flags[1],
            movement_mode_flags[2],
            movement_mode_flags[3],
            movement_mode_flags[4],
            movement_mode_flags[5],
            unit_wx,
            unit_wy,
            unit_goto_wx,
            unit_goto_wy,
            _map_plane,
            &movepath_x_array[2],
            &movepath_y_array[2],
            &movepath_cost_array[0],
            1,
            30,
            boatrider_count,
            troop_count,
            player_idx
        );
    }

    if(_active_stack_path_length > 0) { _active_stack_has_path = ST_TRUE; }

}


// WZD o064p11
void Draw_Active_Stack_Movement_Path(int16_t path_length, int8_t movepath_x_array[], int8_t movepath_y_array[])
{
    int16_t movepath_y;
    int16_t movepath_x;
    int16_t itr_path_length;

    for(itr_path_length = 0; itr_path_length < path_length; itr_path_length++)
    {
        movepath_x = movepath_x_array[itr_path_length];
        movepath_y = movepath_y_array[itr_path_length];

        if(Get_Square_Draw_Coords(_map_x, _map_y, &movepath_x, &movepath_y) == ST_TRUE) { Draw((8 + movepath_x), (6 + movepath_y), goto_booty_icon); }
    }
}



/*
    WIZARDS.EXE  ovr095
*/

// WZD o095p01
/*
path_type: 2 is a road-building move (Make_Stack_Move_To() passes it when every unit of the group is building a road); 0 and 3 make a normal move path. The callers pass only 0 and 2.
*/
int16_t Move_Units(int16_t player_idx, int16_t destination_x, int16_t destination_y, int16_t path_type, int16_t * map_x, int16_t * map_y, int16_t map_p, int16_t troop_count, int16_t troops[])
{
    int16_t boat_rider_array[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t movement_mode_flags[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };  /* OGBUG: dead store -- only [0..5] are read; the clear loop below also zeroes [6] and [7], and [8] is never used */
    int16_t construction_points = 0;
    int16_t road_builder_unit_idx = 0;  /* OGBUG: dead store -- written in the Construction loop, never read */
    int16_t boatrider_count = 0;
    int16_t forced_combat_flag = 0;
    int16_t unit_wp = 0;  /* OGBUG: dead store -- set from troops[0], never read */
    int16_t total_move_cost = 0;
    int16_t out_of_moves = 0;
    int16_t movement_points = 0;
    int16_t defender_idx = 0;
    int16_t attack_flag = 0;
    int16_t current_step = 0;
    int16_t road_from_wy = 0;
    int16_t road_from_wx = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t path_length = 0;
    int16_t first_unit_idx = 0;

    int16_t unit_idx = 0;
    int16_t return_value = 0;
    int16_t itr_movement_modes = 0;
    int16_t itr_path_length = 0;
    int16_t itr_units = 0;

    int16_t lair_combat_result = 0;
    int16_t combat_result = 0;
    int16_t itr_troops = 0;
    int16_t itr_path = 0;

    assert(*map_x >= WORLD_XMIN && *map_x <= WORLD_XMAX);  /*  0 & 59 */
    assert(*map_y >= WORLD_YMIN && *map_y <= WORLD_YMAX);  /*  0 & 39 */

    unit_idx = troops[0];
    unit_wx = _UNITS[unit_idx].wx;
    unit_wy = _UNITS[unit_idx].wy;
    unit_wp = _UNITS[unit_idx].wp;

    forced_combat_flag = ST_FALSE;

    Set_Draw_Active_Stack_Always();
    Reset_Map_Draw();

    movement_points = Army_Moves2(troops, troop_count);

    if(movement_points < 1) { goto Done_Return_FALSE; }

    for(itr_movement_modes = 0; itr_movement_modes < 8; itr_movement_modes++)  /* OGBUG: redundant -- Get_Army_Movement_Modes() clears its six flags itself */
    {
        movement_mode_flags[itr_movement_modes] = 0;
    }
    Get_Army_Movement_Modes(&movement_mode_flags[0], troops, troop_count);
    boatrider_count = Get_Boat_Riders(troop_count, troops, &boat_rider_array[0]);

    switch(path_type)
    {
        case 0:  { goto Prep_Move_Path; } break;
        case 2:  { goto Prep_Road_Path; } break;
        case 3:  { goto Prep_Move_Path; } break;
        default: { goto Start_Path;     } break;
    }

Prep_Road_Path:
{

    road_from_wx = _UNITS[unit_idx].Rd_From_X;
    road_from_wy = _UNITS[unit_idx].Rd_From_Y;


    /* OGBUG  the human branch takes Path_Wrap()'s straight Bresenham line, which tests no squares, so the human's road path is a straight line whatever lies on it; only the AI branch uses Get_Road_Path() */
    if(player_idx == _current_player_idx)
    {
        path_length = Path_Wrap(road_from_wx, road_from_wy, destination_x, destination_y, &movepath_x_array[2], &movepath_y_array[2], WORLD_WIDTH);
    }
    else
    {
        path_length = Get_Road_Path(road_from_wx, road_from_wy, destination_x, destination_y, map_p, &movepath_x_array[2], &movepath_y_array[2]);
    }

    current_step = -1;

    for(itr_path = 0; itr_path < path_length; itr_path++)
    {
        if((movepath_x_array[(2 + itr_path)] == unit_wx) && (movepath_y_array[(2 + itr_path)] == unit_wy))
        {
                current_step = itr_path;
                break;
        }
    }

    if(current_step != -1)
    {
        path_length = ((path_length - current_step) - 1);
        for(itr_path = 0; itr_path < path_length; itr_path++)
        {
            movepath_x_array[(2 + itr_path)] = movepath_x_array[(3 + (current_step + itr_path))];
            movepath_y_array[(2 + itr_path)] = movepath_y_array[(3 + (current_step + itr_path))];
        }
    }

    /* the same Construction sum (with +1 for Endurance) as Road_Build_Screen()'s over _unit_stack[], here over troops[] */
    /* OGBUG  sums Construction over every unit of the moving group with no road-order (us_BuildRoad) test */
    construction_points = 0;
    // @@Loop_Troops__AccumulateConstruction
    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        unit_idx = troops[itr_troops];
        if(_unit_type_table[_UNITS[unit_idx].type].Construction > 0)
        {
            construction_points += _unit_type_table[_UNITS[unit_idx].type].Construction;

            road_builder_unit_idx = unit_idx;
            if(Unit_Has_Endurance(unit_idx) == ST_TRUE)
            {
                road_builder_unit_idx = unit_idx;
                construction_points += 1;
            }
        }
    }
    // @@Next_Troop__AccumulateConstruction

    for(itr_path = 0; itr_path < path_length; itr_path++)
    {
        movepath_cost_array[itr_path] = (int8_t)Turns_To_Build_Road(movepath_x_array[(2 + itr_path)], movepath_y_array[(2 + itr_path)], map_p);
        if(construction_points > 0) { movepath_cost_array[itr_path] /= construction_points; }
        if(movepath_cost_array[itr_path] == 0) { movepath_cost_array[itr_path] = 1; }
    }

    current_step = 1;

    /* OGBUG  path_length is set inside the per-unit loop from that unit's road counter (1 when it starts a road, 0 when it is still building or has finished), so the last unit in troops[] decides whether the whole group walks; latent in 1.31, where GoTo_Build_Group() groups only engineers with the lead's counter */
    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {

        if(_UNITS[troops[itr_troops]].Rd_Constr_Left > 0)
        {

            current_step = 0;

            _UNITS[troops[itr_troops]].Finished = ST_TRUE;
            _UNITS[troops[itr_troops]].Rd_Constr_Left -= 1;

        }
        else
        {

            if(path_length == 0)
            {

                current_step = 0;

                _UNITS[troops[itr_troops]].Rd_Constr_Left = ST_UNDEFINED;
                _UNITS[troops[itr_troops]].Status = us_Ready;

                Make_Road(_UNITS[troops[itr_troops]].wx, _UNITS[troops[itr_troops]].wy, map_p);
                Reset_Landmass_Road_Connection_Bitfields(_UNITS[troops[itr_troops]].wx, _UNITS[troops[itr_troops]].wy, map_p);

            }
            else
            {

                _UNITS[troops[itr_troops]].Rd_Constr_Left = movepath_cost_array[0];

                current_step = 1;

            }

        }

        if(current_step == 1) { path_length = 1; }
        else { path_length = 0; }

    }

    // @@END_ROAD_BUILD:

    goto Start_Path;
}

Prep_Move_Path:
{

    path_length = Make_Move_Path(
        movement_mode_flags[0],
        movement_mode_flags[1],
        movement_mode_flags[2],
        movement_mode_flags[3],
        movement_mode_flags[4],
        movement_mode_flags[5],
        unit_wx,
        unit_wy,
        destination_x,
        destination_y,
        map_p,
        &movepath_x_array[2],
        &movepath_y_array[2],
        &movepath_cost_array[0],
        1,
        movement_points,
        boatrider_count,
        troop_count,
        player_idx
    );

    goto Start_Path;

}

Start_Path:
{

    if(path_length < 1) { goto Done_Return_FALSE; }

    out_of_moves = ST_FALSE;
    attack_flag = ST_FALSE;
    OVL_SWardTriggered = ST_FALSE;


    Evaluate_Move_Path(
        player_idx,
        &movepath_x_array[2],
        &movepath_y_array[2],
        map_p,
        &movepath_cost_array[0],
        movement_points,
        &defender_idx,
        &attack_flag,
        &path_length,
        &out_of_moves,
        troops,
        troop_count
    );


    total_move_cost = 0;
    for(itr_path_length = 0; itr_path_length < path_length; itr_path_length++)
    {
        total_move_cost += movepath_cost_array[itr_path_length];
    }

    if(path_length > 1)
    {
        _combat_attacker_wx = movepath_x_array[path_length];
        _combat_attacker_wy = movepath_y_array[path_length];
    }
    else
    {
        _combat_attacker_wx = unit_wx;
        _combat_attacker_wy = unit_wy;
    }

    if(path_length > 0)
    {
        Draw_Unit_Movement(player_idx, map_p, path_length, map_x, map_y, troops, troop_count);
    }
    else
    {
        total_move_cost = 0;
        out_of_moves = ST_FALSE;
    }

    /* A stack that is turned back by a Spell Ward cannot also go into combat, though the two tests below don't say so: in Evaluate_Move_Path(), every square that sets
       attack_flag also ends the path, so the warded city is the last square checked and attack_flag is still the ST_FALSE it started as. */
    if( (OVL_SWardTriggered == ST_TRUE) && (player_idx == _current_player_idx) ) { Show_Spell_Ward_Message(); }

    if((attack_flag == ST_TRUE) || (forced_combat_flag == ST_TRUE)) { goto Combat_Handlers; }  /* OGBUG: dead code -- forced_combat_flag is set only to ST_FALSE, so its half of the test is never true */

    goto End_Of_Moving;

}

Combat_Handlers:
{
    // loc_7BD7B:
    first_unit_idx = unit_idx;  /* troops[0], or troops[troop_count - 1] after the road branch's Construction loop has run */
    _move_stack_hook_called = ST_FALSE;  // cmp'd in Move_Stack(), if FALSE, calls empty function pointer; set to FALSE if _stack_selection_changed is TRUE, right before call to Move_Units()
    niu_move_attacker_unit_idx = first_unit_idx;  // OON XREF
    niu_move_defender_idx = defender_idx;  // OON XREF;  defender_idx = Obstacle_Value = dst_troops[0] || s_CITY.owner_idx || NEUTRAL_PLAYER;  set in Evaluate_Move_Path()

    // set in Evaluate_Move_Path()
    // {0: Enemy Stack, 1: Enemy City, 5: Lair}
    if(_combat_environ == cnv_Lair)
    {

        lair_combat_result = Lair_Combat(_combat_environ_idx, player_idx);

        if(lair_combat_result == 0)  // ~ Winner == False / Combat - Lose
        {
            for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
            {
                if((_UNITS[troops[itr_troops]].wx == _combat_wx) && (_UNITS[troops[itr_troops]].wy == _combat_wy))
                {
                    _UNITS[troops[itr_troops]].wx = (int8_t)_combat_attacker_wx;
                    _UNITS[troops[itr_troops]].wy = (int8_t)_combat_attacker_wy;
                }
            }
        }
        else if(lair_combat_result == 1)  // ~ Winner == True / Combat - Win
        {
            Player_Army_At_Square(_combat_wx, _combat_wy, _combat_wp, player_idx, &troop_count, troops);

        }
        else if(lair_combat_result == 99)  // ~ Combat - Cancel
        {

            for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
            {
                _UNITS[troops[itr_troops]].wx = (int8_t)_combat_attacker_wx;
                _UNITS[troops[itr_troops]].wy = (int8_t)_combat_attacker_wy;
            }

        }

    }
    else
    {

combat_result = Combat(player_idx, defender_idx, troop_count, &troops[0]);
/* EOG_HACK */  magic_master_idx = Get_Winner();
// ...units gets moved if they win

        if(combat_result == ST_TRUE)  /* Winner == Attacker */
        {

            Player_Army_At_Square(_combat_wx, _combat_wy, _combat_wp, player_idx, &troop_count, troops);

        }

    }

}


End_Of_Moving:
{

    _combat_wx = ST_UNDEFINED;
    _combat_wy = ST_UNDEFINED;

    Set_Stack_In_Tower(troop_count, troops, map_p);

    for(itr_units = 0; itr_units < troop_count; itr_units++)
    {

        unit_idx = troops[itr_units];

        if(_UNITS[unit_idx].Rd_Constr_Left == 99)
        {

            _UNITS[unit_idx].Rd_Constr_Left = ST_UNDEFINED;

        }

        if((_UNITS[unit_idx].Finished == ST_FALSE) && (_UNITS[unit_idx].Status != us_Patrol))
        {

            _UNITS[unit_idx].moves2 -= total_move_cost;

            if(_UNITS[unit_idx].moves2 < 1)
            {

                _UNITS[unit_idx].Finished = ST_TRUE; 
                _UNITS[unit_idx].moves2 = 0;

            }

            if((_UNITS[unit_idx].Status == us_GOTO) && (attack_flag == ST_TRUE) && (_UNITS[unit_idx].owner_idx == _current_player_idx))
            {

                UNITS_STATUS(unit_idx, us_Ready);
                _UNITS[unit_idx].dst_wx = 0;
                _UNITS[unit_idx].dst_wy = 0;
                out_of_moves = ST_FALSE;

            }
            
            /* OGBUG  a walk cut short (out_of_moves) turns every moving unit into a finished Go-To EXCEPT the AI's us_Move (0x10) units, and only us_GOTO units are marked finished below: after the slowest unit limits the step, faster us_Move units keep moves and no 'finished' mark, so the AI's unit loop moves them again and the stack splits into speed groups */
            if((out_of_moves == ST_TRUE) && (_UNITS[unit_idx].Status != us_Move))
            {

                _UNITS[unit_idx].Status = us_GOTO;
                _UNITS[unit_idx].dst_wx = (int8_t)destination_x;
                _UNITS[unit_idx].dst_wy = (int8_t)destination_y;
                _UNITS[unit_idx].Finished = ST_TRUE;

            }

            if(
                (_UNITS[unit_idx].Status == us_GOTO)
                &&
                (_UNITS[unit_idx].wx == _UNITS[unit_idx].dst_wx)
                &&
                (_UNITS[unit_idx].wy == _UNITS[unit_idx].dst_wy)
            )
            {

                if(_UNITS[unit_idx].Rd_Constr_Left == -1)
                {

                    _UNITS[unit_idx].Status = us_Ready;
                    _UNITS[unit_idx].dst_wx = 0;
                    _UNITS[unit_idx].dst_wy = 0;

                    if(_UNITS[unit_idx].moves2 > 0)
                    {

                        _UNITS[unit_idx].Finished = ST_FALSE;

                    }

                }

                out_of_moves = ST_FALSE;

            }

            if(_UNITS[unit_idx].Status == us_GOTO)
            {

                _UNITS[unit_idx].Finished = ST_TRUE;

            }

        }

    }

    Fix_Patrol_On_Boats(troop_count, troops);
    
    Reset_Draw_Active_Stack();

    if(player_idx == _current_player_idx) { Update_Scouted_And_Contacted(); }

    goto Done_Return_TRUE;

}


    goto Done;


Done_Return_FALSE:
    Reset_Draw_Active_Stack();
    return_value = ST_FALSE;
    goto Done;


Done_Return_TRUE:
    return_value = ST_TRUE;
    goto Done;


Done:

    return return_value;
}

// WZD o095p02
/*
OON XREF
Move_Units()
    Draw_Unit_Movement(player_idx, map_p, path_length, map_x, map_y, troops, troop_count);
*/
/**
 * @brief Renders overland movement animation for a moving stack and updates visual exploration state.
 *
 * @details
 * This routine is the draw/animation companion for movement processing in `Move_Units()`.
 * It computes movement visibility, determines a representative unit sprite for the stack,
 * animates each path segment on the map window, and refreshes map/minimap state as units move.
 *
 * High-level behavior:
 * - Decides whether movement should be shown (`display_moves`) based on ownership,
 *   enemy move settings, scouted path visibility, and invisibility composition.
 * - Centers view if needed and rebuilds map entities/draw state before animation.
 * - Computes effective scouting range from unit sight and specific movement abilities.
 * - Selects highest draw-priority unit as the animated stack representative.
 * - Moves every unit of the stack to the path's destination square (the stack's wx / wy are set here, before the animation).
 * - For a road-building stack, makes the road on the starting square only (Make_Road() + Reset_Landmass_Road_Connection_Bitfields()).
 * - For each move-path step:
 *   - computes per-axis sprite shift and stage count,
 *   - handles wrap-around edge movement,
 *   - redraws map section/window and animated unit frame,
 *   - updates explored squares and reduced map image for human player movement.
 * - Resets map/window draw state before returning.
 *
 * Important globals/couplings:
 * - Reads movement arrays `movepath_x_array[]` / `movepath_y_array[]`.
 * - Uses and updates global map window coordinates `_map_x`, `_map_y` for human moves.
 * - Relies on `_UNITS[]`, player ownership settings, and map draw subsystem calls.
 *
 * @param player_idx Index of the moving player.
 * @param map_p World plane index for movement.
 * @param movepath_length Number of movement path segments to animate.
 * @param map_x In/out pointer to current map window X origin.
 * @param map_y In/out pointer to current map window Y origin.
 * @param unit_array Array of unit indices composing the moving stack.
 * @param unit_array_count Number of entries in @p unit_array.
 *
 * @return void
 * No return value. Performs rendering side effects and updates map exploration visuals.
 *
 * @note Contact_Players_In_Scouting_Range() runs after every path step, whether or not the move is displayed.
 * @warning The function has extensive side effects on global draw/map state; callers must
 *          ensure map draw context and movement path globals are valid before invocation.
 */
void Draw_Unit_Movement(int16_t player_idx, int16_t map_p, int16_t movepath_length, int16_t * map_x, int16_t * map_y, int16_t unit_array[], int16_t unit_array_count)
{
    int16_t display_moves = 0;
    int16_t highest_priority = 0;
    int16_t curr_src_wy = 0;
    int16_t curr_src_wx = 0;
    int16_t move_stages = 0;
    int16_t curr_dst_sy = 0;
    int16_t curr_dst_sx = 0;
    int16_t curr_src_sy = 0;
    int16_t curr_src_sx = 0;
    int16_t scout_range = 0;
    int16_t build_road = 0;
    int16_t curr_dst_wy = 0;
    int16_t curr_dst_wx = 0;
    int16_t unit_pict_sy = 0;
    int16_t unit_pict_sx = 0;
    int16_t unit_y = 0;
    int16_t unit_x = 0;
    int16_t highest_priority_array_idx = 0;
    int16_t destination_y = 0;
    int16_t destination_x = 0;  // In the Dasm, doubles as `invisibility_unit_count`
    int16_t unit_pict_shift_sy = 0;
    int16_t unit_pict_shift_sx = 0;
    int16_t unit_idx = 0;
    int16_t itr_path_length = 0;
    int16_t itr_unit_array_count = 0;
    int16_t invisibility_unit_count = 0;
    int16_t itr_move_stages = 0;
    int16_t itr_units = 0;

    assert(*map_x >= WORLD_XMIN && *map_x <= WORLD_XMAX);  /*  0 & 59 */
    assert(*map_y >= WORLD_YMIN && *map_y <= WORLD_YMAX);  /*  0 & 39 */

    unit_idx = unit_array[0];

    /*
        BEGIN: display_moves
    */
    display_moves = ST_FALSE;

    if(player_idx == _current_player_idx)
    {

        display_moves = ST_TRUE;

    }

    if((player_idx != _current_player_idx) && (magic_set.enemy_moves == ST_TRUE))
    {

        for(itr_path_length = 0; ((itr_path_length < movepath_length) && (display_moves == ST_FALSE)); itr_path_length++)
        {

            if(Square_Is_Scouted(movepath_x_array[(2 + itr_path_length)], movepath_y_array[(2 + itr_path_length)], map_p) == ST_TRUE)
            {

                display_moves = ST_TRUE;

            }

        }

        if(display_moves == ST_TRUE)
        {

            invisibility_unit_count = 0;

            for(itr_unit_array_count = 0; itr_unit_array_count < unit_array_count; itr_unit_array_count++)
            {

                if(Unit_Has_Invisibility(unit_array[itr_unit_array_count]) == ST_TRUE)
                {

                    invisibility_unit_count++;

                }

            }
            if(invisibility_unit_count == unit_array_count)
            {

                display_moves = ST_FALSE;

            }

        }

    }
    /*
        END: display_moves
    */

    if(display_moves == ST_TRUE)
    {
        Bring_Square_Into_View(map_x, map_y, _UNITS[unit_idx].wx, _UNITS[unit_idx].wy, map_p);
        _map_x = *map_x;
        _map_y = *map_y;
        Set_Unit_Draw_Priority();
        Build_Map_Entities(*map_x, *map_y, map_p);
        Reset_Map_Draw();
        Update_Reduced_Map_Picture();
        Draw_Main_Map_Windows(map_x, map_y, map_p, *map_x, *map_y, player_idx);
        Toggle_Pages_Effect();
        Copy_On_To_Off();
        Reset_Map_Draw();
    }

    /*
        BEGIN: scout_range
    */
    scout_range = 1;
    for(itr_unit_array_count = 0; itr_unit_array_count < unit_array_count; itr_unit_array_count++)
    {
        if(_UNITS[unit_array[itr_unit_array_count]].Sight_Range > scout_range) { scout_range = _UNITS[unit_array[itr_unit_array_count]].Sight_Range; }
    }
    if(scout_range < 2)
    {
        for(itr_unit_array_count = 0; itr_unit_array_count < unit_array_count; itr_unit_array_count++)
        {
            if(
                (Unit_Has_Air_Travel(unit_array[itr_unit_array_count]) == ST_TRUE)
                ||
                (Unit_Has_Wind_Walking(unit_array[itr_unit_array_count]) == ST_TRUE)
                ||
                (Unit_Has_Wind_Walking_Item(unit_array[itr_unit_array_count]) == ST_TRUE)
                ||
                (Unit_Has_Air_Travel_Item(unit_array[itr_unit_array_count]) == ST_TRUE)
            )
            {
                scout_range = 2;
                break;
            }
        }
    }
    /*
        END: scout_range
    */

    highest_priority = _UNITS[unit_array[0]].Draw_Priority;
    highest_priority_array_idx = 0;
    _UNITS[unit_array[0]].Draw_Priority = 0;

    for(itr_unit_array_count = 1; itr_unit_array_count < unit_array_count; itr_unit_array_count++)
    {
        if(_UNITS[unit_array[itr_unit_array_count]].Draw_Priority > highest_priority)
        {
            highest_priority = _UNITS[unit_array[itr_unit_array_count]].Draw_Priority;
            highest_priority_array_idx = itr_unit_array_count;
        }
        _UNITS[unit_array[itr_unit_array_count]].Draw_Priority = 0;
    }
    unit_idx = unit_array[highest_priority_array_idx];
    unit_x = _UNITS[unit_idx].wx;
    unit_y = _UNITS[unit_idx].wy;

    destination_x = movepath_x_array[(1 + movepath_length)];
    destination_y = movepath_y_array[(1 + movepath_length)];

    for(itr_units = 0; itr_units < unit_array_count; itr_units++)
    {
        _UNITS[unit_array[itr_units]].wx = destination_x;
        _UNITS[unit_array[itr_units]].wy = destination_y;
    }


    build_road = ST_FALSE;
    if(_UNITS[unit_idx].Rd_Constr_Left != ST_UNDEFINED)
    {
        if(_UNITS[unit_idx].Rd_Constr_Left == 99)  /* 99: as in Move_Units(); no named constant */
        {
            _UNITS[unit_idx].Rd_Constr_Left = ST_UNDEFINED;
        }
        build_road = ST_TRUE;
    }


    Reset_Window();
    Set_Page_Off();

    if(display_moves == ST_TRUE)
    {
        Set_Draw_Active_Stack_Never();
        Build_Map_Entities(*map_x, *map_y, map_p);
    }

    curr_src_wx = unit_x;
    curr_src_wy = unit_y;


    if(build_road == ST_TRUE)
    {
        Make_Road(unit_x, unit_y, map_p);
        Reset_Landmass_Road_Connection_Bitfields(unit_x, unit_y, map_p);
    }


    for(itr_path_length = 0; itr_path_length < movepath_length; itr_path_length++)
    {
        curr_dst_wx = movepath_x_array[(2 + itr_path_length)];
        curr_dst_wy = movepath_y_array[(2 + itr_path_length)];

        unit_pict_shift_sx = 0;
        if(curr_dst_wx > unit_x)  /* ¿ moving to the right ? */
        {
            if((unit_x == 0) && (curr_dst_wx == WORLD_XMAX))
            {
                unit_pict_shift_sx = -4;  // MAP_WIDTH / 3
                unit_x -= 1;
                if(unit_x < 0) { unit_x = WORLD_XMAX; }
            }
            else
            {
                unit_pict_shift_sx = 4;  // MAP_WIDTH / 3
                unit_x += 1;
                if(unit_x >= WORLD_WIDTH) { unit_x = 0; }
            }
        }
        else if(curr_dst_wx < unit_x)  /* ¿ moving to the left ? */
        {
            if((unit_x == WORLD_XMAX) && (curr_dst_wx == 0))
            {
                unit_pict_shift_sx = 4;  // MAP_WIDTH / 3
                unit_x += 1;
                if(unit_x >= WORLD_WIDTH) { unit_x = 0; }
            }
            else
            {
                unit_pict_shift_sx = -4;  // MAP_WIDTH / 3
                unit_x -= 1;
                if(unit_x < 0) { unit_x = WORLD_XMAX; }
            }
        }

        unit_pict_shift_sy = 0;
        if(curr_dst_wy > unit_y)  /* ¿ moving down ? */
        {
            unit_pict_shift_sy = 3;  // MAP_HEIGHT / 3
            unit_y += 1;
        }
        else if(curr_dst_wy < unit_y)  /* ¿ moving up ? */
        {
            unit_pict_shift_sy = -3;  // MAP_HEIGHT / 3
            unit_y -= 1;
        }


        move_stages = 0;
        if(unit_pict_shift_sx == 0)
        {
            move_stages = 6;  // MAP_WIDTH / 2
        }
        if(unit_pict_shift_sy == 0)
        {
            move_stages = 5;  // MAP_HEIGHT / 2
        }

        if(move_stages == 0)
        {
            if(unit_pict_shift_sy > 0)
            {
                unit_pict_shift_sy = 9;  // MAP_HEIGHT - 1
            }
            else
            {
                unit_pict_shift_sy = -9;  // MAP_HEIGHT - 1
            }
            if(unit_pict_shift_sx > 0)
            {
                unit_pict_shift_sx = 10;  // MAP_WIDTH - 2
            }
            else
            {
                unit_pict_shift_sx = -10;  // MAP_WIDTH - 2
            }
            move_stages = 2;
        }


        if(display_moves == ST_TRUE)
        {
            if(Scroll_Map_If_Square_On_Edge(map_x, map_y, unit_x, unit_y, MAP_WIDTH, MAP_HEIGHT) == ST_TRUE)
            {
                Reset_Map_Draw();

                if(player_idx != _current_player_idx)
                {
                    _map_x = *map_x;
                    _map_y = *map_y;
                }

                Build_Map_Entities(*map_x, *map_y, map_p);

                unit_pict_sx = curr_src_wx;  // HERE: curr_src_wx = unit_x || MovePath_X[itr_path_length]
                unit_pict_sy = curr_src_wy;
                Get_Square_Draw_Coords(*map_x, *map_y, &unit_pict_sx, &unit_pict_sy);

                if(player_idx == _current_player_idx)
                {
                    // ; the same call with the same parameters is repeated below, except it more appropriately also updates the minimap after the call
                    // ; explores map squares in the specified radius, usually referred to as the scouting range
                    Set_Square_Explored_Flags_Range(unit_x, unit_y, map_p, scout_range);
                }

            }
            else
            {
                unit_pict_sx = curr_src_wx;  // HERE: curr_src_wx = unit_x || MovePath_X[itr_path_length]
                unit_pict_sy = curr_src_wy;
                Get_Square_Draw_Coords(*map_x, *map_y, &unit_pict_sx, &unit_pict_sy);
            }

            curr_src_sx = curr_src_wx;  // HERE: curr_src_wx = unit_x || MovePath_X[itr_path_length]
            curr_src_sy = curr_src_wy;
            Get_Square_Draw_Coords(*map_x, *map_y, &curr_src_sx, &curr_src_sy);

            curr_dst_sx = curr_dst_wx;  // HERE: curr_dst_wx = MovePath_X[itr_path_length]
            curr_dst_sy = curr_dst_wy;
            Get_Square_Draw_Coords(*map_x, *map_y, &curr_dst_sx, &curr_dst_sy);

            Set_Window(MAP_SCREEN_X1, MAP_SCREEN_Y1, MAP_SCREEN_X2, MAP_SCREEN_Y2);


            // @@Loop_MoveStages
            for(itr_move_stages = 0; itr_move_stages < move_stages; itr_move_stages++)
            {
                Set_Page_Off();

                unit_pict_sx = unit_pict_sx + unit_pict_shift_sx;
                unit_pict_sy = unit_pict_sy + unit_pict_shift_sy;

                if( (itr_move_stages == 1) && (player_idx == _current_player_idx) )
                {
                    Reset_Map_Draw();
                    Set_Square_Explored_Flags_Range(unit_x, unit_y, map_p, scout_range);
                    Update_Reduced_Map_Picture();
                }

                Set_Window(MAP_SCREEN_X1, MAP_SCREEN_Y1, MAP_SCREEN_X2, MAP_SCREEN_Y2);
                Draw_Maps(MAP_SCREEN_X, MAP_SCREEN_Y, MAP_WIDTH, MAP_HEIGHT, map_x, map_y, map_p, *map_x, *map_y, player_idx);

                Set_Window(MAP_SCREEN_X1, MAP_SCREEN_Y1, MAP_SCREEN_X2, MAP_SCREEN_Y2);
                Draw_Map_Squares_Around_Screen_Point(curr_src_sx, curr_src_sy, map_p, *map_x, *map_y);
                Draw_Map_Squares_Around_Screen_Point(curr_dst_sx, curr_dst_sy, map_p, *map_x, *map_y);

                /* OGBUG  redraws every city over the whole map window after the two sections above, so a city's picture (6 pixels larger than its square on each side) is drawn over the units around it for the length of the move */
                Draw_Map_Cities_In_Map_Window(MAP_SCREEN_X, MAP_SCREEN_Y, MAP_WIDTH, MAP_HEIGHT, *map_x, *map_y, map_p);

                Set_Window(MAP_SCREEN_X1, MAP_SCREEN_Y1, MAP_SCREEN_X2, MAP_SCREEN_Y2);
                Draw_Unit_Picture(unit_pict_sx, unit_pict_sy, unit_idx, 2);  /* 2: as Draw_Map_Units(); no named constant for Draw_Unit_Picture()'s flag */

                Set_Window(MAP_SCREEN_X1, MAP_SCREEN_Y1, MAP_SCREEN_X2, MAP_SCREEN_Y2);
                Redraw_Map_Unexplored_Area(MAP_SCREEN_X, MAP_SCREEN_Y, MAP_WIDTH, MAP_HEIGHT, *map_x, *map_y, map_p);

                Toggle_Pages_Effect();

            }

        }

        Contact_Players_In_Scouting_Range(player_idx, unit_x, unit_y, map_p, scout_range);

        curr_src_wx = movepath_x_array[(2 + itr_path_length)];
        curr_src_wy = movepath_y_array[(2 + itr_path_length)];

    }  /* for(itr_path_length = 0; itr_path_length < path_length; itr_path_length++) */


    Reset_Window();
    Reset_Map_Draw();

}


// WZD o095p03
int16_t Contact_Players_In_Scouting_Range(int16_t player_idx, int16_t wx, int16_t wy, int16_t wp, int16_t scout_range)
{
    int16_t distance = 0;
    int16_t contacted_unit_idx = 0;
    int16_t scouting_range = 0;
    int16_t itr = 0;

    scouting_range = scout_range;

    if(scouting_range == 0) { return 0; }

    contacted_unit_idx = ST_UNDEFINED;

    for(itr = 0; itr < _units; itr++)
    {
        if(_UNITS[itr].owner_idx == player_idx) { continue; }
        if(_UNITS[itr].owner_idx == ST_UNDEFINED) { continue; }
        if(_UNITS[itr].owner_idx == NEUTRAL_PLAYER_IDX) { continue; }
        if((_UNITS[itr].wp != wp) && (_UNITS[itr].in_tower != ST_TRUE)) { continue; }

        distance = Delta_XY_With_Wrap(wx, wy, _UNITS[itr].wx, _UNITS[itr].wy, WORLD_WIDTH);

        if(distance <= scouting_range)
        {
            if((player_idx != _current_player_idx) && (_UNITS[itr].owner_idx != _current_player_idx))
            {
                _players[player_idx].Dipl.Contacted[_UNITS[itr].owner_idx] = ST_TRUE;
                _players[_UNITS[itr].owner_idx].Dipl.Contacted[player_idx] = ST_TRUE;
            }
            contacted_unit_idx = itr;
        }
    }

    for(itr = 0; itr < _cities; itr++)
    {
        if(_CITIES[itr].owner_idx == player_idx) { continue; }
        if(_CITIES[itr].owner_idx == NEUTRAL_PLAYER_IDX) { continue; }
        if(
            (_CITIES[itr].wp != wp)
            &&
            (_CITIES[itr].wp != 2)  /* asm: cmp [es:bx+s_CITY.wp], 2 */  /* OGBUG  a city's wp is only ever 0 or 1, so this test never passes and the condition reduces to _CITIES[itr].wp != wp */
        )
        {
            continue;
        }

        distance = Delta_XY_With_Wrap(wx, wy, _CITIES[itr].wx, _CITIES[itr].wy, WORLD_WIDTH);

        if((distance <= scouting_range) || (distance <= 3))
        {
            Set_Bit_Field(player_idx, &_CITIES[itr].contacts);
            if((player_idx != _current_player_idx) && (_CITIES[itr].owner_idx != _current_player_idx))
            {
                _players[player_idx].Dipl.Contacted[_CITIES[itr].owner_idx] = ST_TRUE;
                _players[_CITIES[itr].owner_idx].Dipl.Contacted[player_idx] = ST_TRUE;
            }
        }
    }

    return contacted_unit_idx;
}


// WZD o095p04
/*
    Update Move-Map for Pathing Finding Algorithm
    allows pathed to, but disallows pathed through

; processes overland obstacles on the passed movement
; map array, marking squares as impassable if they can't
; be pathed through
;
; enemy armies are passable if visible relations are
; below -60 and their stack size is equal or smaller
;
; contains some weird transport-related square enablers,
*/
void Update_Move_Path_Map(int8_t * ptr_movepath_cost_map_moves2, int16_t boatrider_count, int16_t troop_count, int16_t wp, int16_t player_idx, int16_t dst_wx, int16_t dst_wy, int16_t src_wx, int16_t src_wy)
{
    int16_t dst_troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t checked_troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t checked_troops_boatriders_count = 0;
    int16_t dst_troop_count = 0;
    int16_t checked_troop_count = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t dst_troops_carry_capacity = 0;
    int16_t itr_troops = 0;
    int16_t itr_units = 0;
    int16_t itr_lairs = 0;
    int16_t itr_cities = 0;

    for(itr_units = 0; itr_units < _units; itr_units++)
    {

        /* OGBUG  a unit counts only when its wp equals the path's plane - no in_tower exception: a unit standing in a Tower of Wizardry registered on the other plane is not marked as an obstacle, and Make_Move_Path() routes through its square */
        if((_UNITS[itr_units].wp != wp) || (_UNITS[itr_units].owner_idx == ST_UNDEFINED)) { continue; }

        unit_wx = _UNITS[itr_units].wx;
        unit_wy = _UNITS[itr_units].wy;

        if(_UNITS[itr_units].owner_idx == NEUTRAL_PLAYER_IDX)
        {
            if(player_idx == NEUTRAL_PLAYER_IDX)
            {
                if((_UNITS[itr_units].wx != src_wx) || (_UNITS[itr_units].wy != src_wy))
                {
                    ptr_movepath_cost_map_moves2[((unit_wy * WORLD_WIDTH) + unit_wx)] = (int8_t)INF;  // CLAUDE (int8_t)INF == -1; neutral player can't merge stacks
                }
            }
            else
            {
                if((unit_wx != dst_wx) || (unit_wy != dst_wy))
                {
                    ptr_movepath_cost_map_moves2[((unit_wy * WORLD_WIDTH) + unit_wx)] = (int8_t)INF;  // CLAUDE (int8_t)INF == -1; ~== Lairs, Cities - only allow dst in path finding
                }
            }

            continue;
        }

        if(_UNITS[itr_units].owner_idx != player_idx)
        {
            if((unit_wx != dst_wx) || (unit_wy != dst_wy))
            {
                if(ptr_movepath_cost_map_moves2[((unit_wy * WORLD_WIDTH) + unit_wx)] != -1)
                {
                    if(((_players[_UNITS[itr_units].owner_idx].Dipl.Visible_Rel[player_idx] + 100) / 20) <= 2)
                    {
                        Player_Army_At_Square(unit_wx, unit_wy, wp, _UNITS[itr_units].owner_idx, &checked_troop_count, &checked_troops[0]);
                        if(checked_troop_count > troop_count)
                        {
                            ptr_movepath_cost_map_moves2[((unit_wy * WORLD_WIDTH) + unit_wx)] = (int8_t)INF;  // CLAUDE == -1
                        }
                    }
                    else
                    {
                        ptr_movepath_cost_map_moves2[((unit_wy * WORLD_WIDTH) + unit_wx)] = (int8_t)INF;  // CLAUDE == -1
                    }
                }
            }

            continue;
        }

        /*
            Nay Neutral Player, Yay Owner is Player
        */

        // Unit is Trooper & Destination is Ocean
        if(
            (_UNITS[itr_units].wx == src_wx) &&
            (_UNITS[itr_units].wy == src_wy) &&
            (_landmasses[((wp * WORLD_SIZE) + (dst_wy * WORLD_WIDTH) + dst_wx)] == tt_Ocean))
        {
            dst_troops_carry_capacity = 0;
            Player_Army_At_Square(dst_wx, dst_wy, wp, player_idx, &dst_troop_count, &dst_troops[0]);
            for(itr_troops = 0; itr_troops < dst_troop_count; itr_troops++)
            {
                dst_troops_carry_capacity += _unit_type_table[_UNITS[dst_troops[itr_troops]].type].Transport;
            }
            if(dst_troops_carry_capacity > 0)
            {
                Player_Army_At_Square(unit_wx, unit_wy, wp, player_idx, &checked_troop_count, &checked_troops[0]);
                checked_troops_boatriders_count = checked_troop_count;
                for(itr_troops = 0; itr_troops < checked_troop_count; itr_troops++)
                {
                    if(
                        (_UNITS[checked_troops[itr_troops]].type <= ut_Chosen) ||
                        (Unit_Has_Air_Travel_Item(checked_troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Water_Travel_Item(checked_troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Swimming(checked_troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Wind_Walking(checked_troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Air_Travel(checked_troops[itr_troops]) == ST_TRUE))
                    {
                        checked_troops_boatriders_count--;
                    }
                }
                /*OGBUG  should be `(checked_troops_boatriders_count <= dst_troops_carry_capacity)`, not `((checked_troops_boatriders_count - 1) <= dst_troops_carry_capacity)` */
                if(
                    ((checked_troops_boatriders_count - 1) <= dst_troops_carry_capacity) &&
                    (checked_troops_boatriders_count <= MAX_STACK))
                {
                    ptr_movepath_cost_map_moves2[((unit_wy * WORLD_WIDTH) + unit_wx)] = 2;
                }
            }

            continue;
        }

        if((unit_wx == src_wx) && (unit_wy == src_wy)) { checked_troop_count = 0; }
        else { Player_Army_At_Square(unit_wx, unit_wy, wp, player_idx, &checked_troop_count, &checked_troops[0]); }

        if((checked_troop_count + troop_count) > MAX_STACK)
        {
            ptr_movepath_cost_map_moves2[((unit_wy * WORLD_WIDTH) + unit_wx)] = (int8_t)INF;  // CLAUDE == -1
        }
        else
        {
            /* OGBUG  asks 'is this square water and can the own transports here carry the units here?' but reads the landmass and the army of the DESTINATION, not of the square being marked: with a sea destination holding an own ship, every square of own units with fewer boat riders than its capacity gets cost 2 - water squares held by own swimmers or flyers, and costlier land squares, too */
            if(_landmasses[((wp * WORLD_SIZE) + (dst_wy * WORLD_WIDTH) + dst_wx)] == tt_Ocean)
            {
                dst_troops_carry_capacity = 0;
                Player_Army_At_Square(dst_wx, dst_wy, wp, player_idx, &dst_troop_count, &dst_troops[0]);
                for(itr_troops = 0; itr_troops < dst_troop_count; itr_troops++)
                {
                    dst_troops_carry_capacity += _unit_type_table[_UNITS[dst_troops[itr_troops]].type].Transport;
                }
                if(dst_troops_carry_capacity > 0)
                {
                    checked_troops_boatriders_count = checked_troop_count;
                    for(itr_troops = 0; itr_troops < checked_troop_count; itr_troops++)
                    {
                        if(
                            (_UNITS[checked_troops[itr_troops]].type <= ut_Chosen) ||
                            (Unit_Has_Air_Travel_Item(checked_troops[itr_troops]) == ST_TRUE) ||
                            (Unit_Has_Water_Travel_Item(checked_troops[itr_troops]) == ST_TRUE) ||
                            (Unit_Has_Swimming(checked_troops[itr_troops]) == ST_TRUE) ||
                            (Unit_Has_Wind_Walking(checked_troops[itr_troops]) == ST_TRUE) ||
                            (Unit_Has_Air_Travel(checked_troops[itr_troops]) == ST_TRUE))
                        {
                            checked_troops_boatriders_count--;
                        }
                    }
                    /*OGBUG  should be `(checked_troops_boatriders_count <= dst_troops_carry_capacity)`, not `((checked_troops_boatriders_count - 1) <= dst_troops_carry_capacity)` */
                    if(
                        ((checked_troops_boatriders_count - 1) <= dst_troops_carry_capacity) &&
                        (checked_troops_boatriders_count <= MAX_STACK))
                    {
                        ptr_movepath_cost_map_moves2[((unit_wy * WORLD_WIDTH) + unit_wx)] = 2;
                    }
                }
            }
        }

    }


    for(itr_lairs = 0; itr_lairs < NUM_LAIRS; itr_lairs++)
    {
        if(
            (_LAIRS[itr_lairs].wp == wp)
            &&
            (_LAIRS[itr_lairs].intact == ST_TRUE)
            &&
            ((_LAIRS[itr_lairs].wx != dst_wx) || (_LAIRS[itr_lairs].wy != dst_wy))
        )
        {
            ptr_movepath_cost_map_moves2[((_LAIRS[itr_lairs].wy * WORLD_WIDTH) + _LAIRS[itr_lairs].wx)] = -1;
        }
    }


    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
    {
        if(
            (_CITIES[itr_cities].wp == wp)
            &&
            (_CITIES[itr_cities].owner_idx != player_idx)
            &&
            ((_CITIES[itr_cities].wx != dst_wx) || (_CITIES[itr_cities].wy != dst_wy))
        )
        {
            ptr_movepath_cost_map_moves2[((_CITIES[itr_cities].wy * WORLD_WIDTH) + _CITIES[itr_cities].wx)] = -1;
        }
    }
 
}


// WZD o095p05
/*
array and count of units that require a seat on a boat

XREF:
    Move_Units()
    j_Get_Boat_Riders()
        Build_Moveable_Stack()
        Build_Goto_Stack()
        Set_Active_Stack_Movement_Path()

*/
int16_t Get_Boat_Riders(int16_t troop_count, int16_t troops[], int16_t boatriders[])
{
    int16_t boatrider_count = 0;
    int16_t itr_troops = 0;

    boatrider_count = 0;

    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
    {
        if((Unit_Has_Wind_Walking(troops[itr_troops]) == ST_TRUE) || (Unit_Has_Wind_Walking_Item(troops[itr_troops]) == ST_TRUE)) { return 0; }

        if(
            (Unit_Has_Air_Travel(troops[itr_troops]) != ST_TRUE)
            &&
            (Unit_Has_Water_Travel(troops[itr_troops]) != ST_TRUE)
            &&
            (Unit_Has_Air_Travel_Item(troops[itr_troops]) != ST_TRUE)
            &&
            (Unit_Has_Water_Travel_Item(troops[itr_troops]) != ST_TRUE)
        )
        {
            boatriders[boatrider_count] = troops[itr_troops];
            boatrider_count++;
        }
    }

    return boatrider_count;
}

// WZD o095p06
/*
OON XREF:  Move_Units()
(re-)sets units on boats to patrol status
if the stack has a boat that still has movement points
¿ because the boat will get selected again before the 'Next Turn' process does its own thing ?
NOTE(JimBalcomb,20250723):  don't remember or understand why I had this DEMO'd out
*/
void Fix_Patrol_On_Boats(int16_t troop_count, int16_t troops[])
{
    int16_t Stack_Units[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t unit_owner_idx = 0;
    int16_t unit_wp = 0;
    int16_t unit_wy = 0;
    int16_t unit_wx = 0;
    int16_t Stack_Count = 0;
    int16_t Carry_Stack = 0;
    int16_t itr_troops = 0;

    unit_wx = _UNITS[troops[0]].wx;
    unit_wy = _UNITS[troops[0]].wy;
    unit_wp = _UNITS[troops[0]].wp;

    /* OGBUG  the owner search runs while itr <= troop_count: when every listed troop is dead (owner -1) it reads troops[troop_count], one entry past the moved list - a stale entry of the caller's array, or the next word on its stack when the list is full */
    for(itr_troops = 0, unit_owner_idx = ST_UNDEFINED; (unit_owner_idx == ST_UNDEFINED); itr_troops++)
    {
        if(itr_troops > troop_count) { break; }
        if(
            (itr_troops < troop_count)
            ||
            (troop_count < MAX_STACK)  /* HACK */  /* troops[] comes through Move_Units() from Move_Stack()'s unit_array[MAX_STACK] or Make_Stack_Move_To()'s troops[MAX_STACK]: troops[troop_count] is their stale entry */
        )
        {
            unit_owner_idx = _UNITS[troops[itr_troops]].owner_idx;
        }
        else
        {
            unit_owner_idx = ST_UNDEFINED;  /* HACK */  /* troops[MAX_STACK] is past the caller's array; the OG reads the next word on its stack */
        }
    }

    if(unit_owner_idx == ST_UNDEFINED) { return; }


    Player_Army_At_Square(unit_wx, unit_wy, unit_wp, unit_owner_idx, &Stack_Count, &Stack_Units[0]);

    Carry_Stack = ST_FALSE;

    /* OGBUG  no water test: any move that ends on a square where one of the owner's transports still has moves - a port city too - puts EVERY non-transport unit of his there on Patrol and finished */
    for(itr_troops = 0; itr_troops < Stack_Count; itr_troops++)
    {
        if((_unit_type_table[_UNITS[Stack_Units[itr_troops]].type].Transport > 0) && (_UNITS[Stack_Units[itr_troops]].moves2 > 0))
        {
            Carry_Stack = ST_TRUE;
        }
    }

    if(Carry_Stack == ST_TRUE)
    {
        for(itr_troops = 0; itr_troops < Stack_Count; itr_troops++)
        {
            if(_unit_type_table[_UNITS[Stack_Units[itr_troops]].type].Transport < 1)
            {
                UNITS_STATUS(Stack_Units[itr_troops], us_Patrol);
                UNITS_FINISHED(Stack_Units[itr_troops], ST_TRUE);
            }
        }
    }
    else
    {
        for(itr_troops = 0; itr_troops < Stack_Count; itr_troops++)
        {
            if(_UNITS[Stack_Units[itr_troops]].Status != us_Patrol)
            {
                // jnz     short $+2
            }
        }
    }

}



/*
    WIZARDS.EXE  ovr097
*/

// WZD o097p01
// STK_EvaluatePath()
void Evaluate_Move_Path(int16_t player_idx, int8_t mvpth_x[], int8_t mvpth_y[], int16_t wp, int8_t mvpth_c[], int16_t moves2, int16_t * atackee_idx, int16_t * attack_flag, int16_t * path_length, int16_t * Cmplt, int16_t troops[], int16_t troop_count)
{
    int16_t dst_troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t src_boatriders_count = 0;
    int16_t dst_boatriders_count = 0;
    int16_t transport_capacity = 0;
    int16_t cant_enter = 0;
    int16_t path_length_copy = 0;
    int16_t stop_short = 0;
    int16_t used_all_moves2_points = 0;
    int16_t total_move_path_cost = 0;
    int16_t lair_idx = 0;
    int16_t encounter = 0;   // boolean flag for movement blocked by Lair  /* OGBUG: dead store -- set, never read */
    int16_t city = 0;        // boolean flag for movement blocked by City - spellwarded or enemy  /* OGBUG: dead store -- set, never read */
    int16_t enemy_unit = 0;   // boolean flag for movement blocked by Enemy Army  /* OGBUG: dead store -- set, never read */
    // ¿ no flag for movement blocked by own army, in city or not  /* CLAUDE: right, the asm has none; the blocked-by-own-army cases only set move_interrupted and l_path_length */
    int16_t city_idx = 0;
    int16_t dst_troop_count = 0;
    int16_t unit_idx = 0;
    int16_t move_interrupted = 0;
    int16_t l_path_length = 0;
    int16_t l_attack_flag = 0;
    int16_t obstacle_value = 0;
    int16_t itr_path = 0;
    int16_t itr_troops = 0;

    obstacle_value = -1;
    l_attack_flag = *attack_flag;
    l_path_length = *path_length;
    used_all_moves2_points = *Cmplt;
    path_length_copy = *path_length;

    /* OGBUG: redundant -- the four stores below repeat the four above (asm: both sets are there) */
    obstacle_value = -1;
    l_attack_flag = *attack_flag;
    used_all_moves2_points = *Cmplt;
    l_path_length = path_length_copy;

    total_move_path_cost = 0;
    move_interrupted = ST_FALSE;
    for(itr_path = 0; ((itr_path < l_path_length) && (move_interrupted == ST_FALSE)); itr_path++)
    {
        total_move_path_cost += mvpth_c[itr_path];
        
        if(total_move_path_cost >= moves2)
        {
            l_path_length = (itr_path + 1);
            used_all_moves2_points = ST_TRUE;
            l_attack_flag = ST_FALSE;
            move_interrupted = ST_TRUE;
        }


        lair_idx = Square_Has_Lair(mvpth_x[itr_path], mvpth_y[itr_path], wp);

        if(lair_idx != ST_UNDEFINED)
        {
            move_interrupted = ST_TRUE;
            encounter = 1;
            used_all_moves2_points = ST_FALSE;
            l_path_length = itr_path;  /* OGBUG: dead store -- overwritten on the next line */
            l_path_length = itr_path + 1;
            l_attack_flag = ST_TRUE;
            _combat_environ = cnv_Lair;
            _combat_environ_idx = lair_idx;
            obstacle_value = 5;
            used_all_moves2_points = ST_FALSE;

            continue;
        }


        city_idx = Square_Has_City(mvpth_x[itr_path], mvpth_y[itr_path], wp);

        if(city_idx != ST_UNDEFINED)
        {
            cant_enter = Stack_Blocked_By_Spell_Ward(city_idx, &troop_count, &troops[0]);
            if(cant_enter == ST_TRUE)
            {
                move_interrupted = ST_TRUE;
                l_path_length = itr_path;
                city = 1;
                used_all_moves2_points = ST_FALSE;
            }
            else
            {

                if(_CITIES[city_idx].owner_idx != player_idx)
                {
                    move_interrupted = ST_TRUE;
                    l_path_length = itr_path;  /* OGBUG: dead store -- overwritten below */
                    city = 1;
                    used_all_moves2_points = ST_FALSE;
                    l_path_length = (itr_path + 1);
                    l_attack_flag = ST_TRUE;
                    obstacle_value = _CITIES[city_idx].owner_idx;
                    _combat_environ_idx = city_idx;
                    _combat_environ = cnv_Enemy_City;
                    used_all_moves2_points = ST_FALSE;  /* OGBUG: redundant -- already ST_FALSE */
                }
                else
                {
                    Player_Army_At_Square(mvpth_x[itr_path], mvpth_y[itr_path], wp, player_idx, &dst_troop_count, &dst_troops[0]);

                    if((troop_count + dst_troop_count) > MAX_STACK)
                    {
                        move_interrupted = ST_TRUE;
                        l_path_length = itr_path;
                        used_all_moves2_points = ST_FALSE;
                    }

                }

            }

            continue;
        }

        Enemy_Army_At_Square(mvpth_x[itr_path], mvpth_y[itr_path], wp, player_idx, &dst_troop_count, &dst_troops[0]);

        if(dst_troop_count > 0)
        {
            move_interrupted = ST_TRUE;
            enemy_unit = 1;
            used_all_moves2_points = ST_FALSE;
            l_path_length = itr_path;  /* OGBUG: dead store -- overwritten on the next line */
            l_path_length = (itr_path + 1);
            used_all_moves2_points = ST_FALSE;
            l_attack_flag = ST_TRUE;
            obstacle_value = dst_troops[0];
            _combat_environ = cnv_Enemy_Stack;

            continue;
        }

        Player_Army_At_Square(mvpth_x[itr_path], mvpth_y[itr_path], wp, player_idx, &dst_troop_count, &dst_troops[0]);

        if((troop_count + dst_troop_count) > MAX_STACK)
        {
            move_interrupted = ST_TRUE;
            l_path_length = itr_path;
            used_all_moves2_points = ST_FALSE;

            continue;
        }

        if(dst_troop_count > 0)
        {
            transport_capacity = 0;

            for(itr_troops = 0; itr_troops < dst_troop_count; itr_troops++)
            {
                if(_unit_type_table[_UNITS[dst_troops[itr_troops]].type].Transport > 0)
                {
                    transport_capacity += _unit_type_table[_UNITS[dst_troops[itr_troops]].type].Transport;
                    move_interrupted = ST_TRUE;
                    l_path_length = (itr_path + 1);
                    used_all_moves2_points = ST_FALSE;
                }
            }

            for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
            {
                if(_unit_type_table[_UNITS[troops[itr_troops]].type].Transport > 0)
                {
                    transport_capacity += _unit_type_table[_UNITS[troops[itr_troops]].type].Transport;
                    move_interrupted = ST_TRUE;
                    l_path_length = (itr_path + 1);
                    used_all_moves2_points = ST_FALSE;
                }
            }

            if((move_interrupted == ST_TRUE) && (transport_capacity > 0))
            {
                dst_boatriders_count = dst_troop_count;
                for(itr_troops = 0; itr_troops < dst_troop_count; itr_troops++)
                {
                    if(
                        (_UNITS[dst_troops[itr_troops]].type <= ut_Chosen) ||
                        (Unit_Has_Air_Travel_Item(dst_troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Water_Travel_Item(dst_troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Swimming(dst_troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Wind_Walking(dst_troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Air_Travel(dst_troops[itr_troops]) == ST_TRUE))
                    {
                        dst_boatriders_count--;
                    }
                }
                src_boatriders_count = troop_count;
                for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
                {
                    if(
                        (_UNITS[troops[itr_troops]].type <= ut_Chosen) ||
                        (Unit_Has_Air_Travel_Item(troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Water_Travel_Item(troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Swimming(troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Wind_Walking(troops[itr_troops]) == ST_TRUE) ||
                        (Unit_Has_Air_Travel(troops[itr_troops]) == ST_TRUE))
                    {
                        src_boatriders_count--;
                    }
                }

                /* OGBUG: should subtract one for each boat */
                if((dst_boatriders_count + src_boatriders_count - 1) > transport_capacity)
                {
                    l_path_length = itr_path;
                }
                else
                {
                    for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
                    {
                        if(_unit_type_table[_UNITS[troops[itr_troops]].type].Transport < 1)
                        {
                            // the asm has no body (jge $+2), so whatever was here compiled to nothing */
                        }
                    }
                }
            }


        }

    }

    /*
        Cancel 'Go-To'
    */
    if((used_all_moves2_points == ST_FALSE) && (move_interrupted == ST_TRUE))
    {
        stop_short = ST_FALSE;
        for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
        {
            unit_idx = troops[itr_troops];
            if((_UNITS[unit_idx].Status == us_GOTO) && (player_idx == _current_player_idx))
            {
                if(l_attack_flag == ST_TRUE)
                {
                    l_attack_flag = ST_FALSE;
                    stop_short = ST_TRUE;
                }
                _UNITS[unit_idx].Status = us_Ready;
                _UNITS[unit_idx].dst_wx = 0;
                _UNITS[unit_idx].dst_wy = 0;
            }
        }
        if(stop_short == ST_TRUE) { l_path_length--; }
    }


    *atackee_idx = obstacle_value;
    *attack_flag = l_attack_flag;
    *path_length = l_path_length;
    *Cmplt = used_all_moves2_points;
}


// WZD o097p02
/*
    OGBUG: dead code -- no caller (only the j_ jump stub in stub097 points at it)
*/
int16_t Other_Player_City_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx)
{
    int16_t city_idx = 0;
    int16_t itr_cities = 0;

    city_idx = ST_UNDEFINED;

    for(itr_cities = 0; ((itr_cities < _cities) && (city_idx == ST_UNDEFINED)); itr_cities++)
    {
        if((_CITIES[itr_cities].owner_idx != player_idx) && (_CITIES[itr_cities].wp == wp) && (_CITIES[itr_cities].wx == wx) && (_CITIES[itr_cities].wy == wy))
        {
            city_idx = itr_cities;
        }
    }

    return city_idx;

}


// WZD o097p03
/*
Square_Has_City() === Square_Has_City_2()
...different order of checking the three parameters
*/
int16_t Square_Has_City(int16_t wx, int16_t wy, int16_t wp)
{
    int16_t square_has_city = 0;
    int16_t itr_cities = 0;
    square_has_city = ST_UNDEFINED;
    for(itr_cities = 0; (itr_cities < _cities) && (square_has_city == ST_UNDEFINED); itr_cities++)
    {
        if((_CITIES[itr_cities].wp == wp) && (_CITIES[itr_cities].wx == wx) && (_CITIES[itr_cities].wy == wy)) { square_has_city = itr_cities; }
    }
    return square_has_city;
}


// WZD o097p04
// ¿ vs. WZD o063p12  Active_Stack_Moves(void) ?
// ¿ vs. WZD o063p13  Stack_Moves(void) ?
/*
    Army_Moves2()
        DOES NOT have windwalker_unit_idx or stack_has_windwalker
        DOES NOT test 'active'
*/
int16_t Army_Moves2(int16_t troops[], int16_t troops_count)
{
    int16_t itr_troops;
    int16_t movement_points;
    int16_t unit_idx;

    movement_points = 1000;

    for(itr_troops = 0; itr_troops < troops_count; itr_troops++)
    {
        unit_idx = troops[itr_troops];
        
        if(_UNITS[unit_idx].moves2 < movement_points) { movement_points = _UNITS[unit_idx].moves2; }

        if((_unit_type_table[_UNITS[unit_idx].type].Transport > 0) || (Unit_Has_Wind_Walking(unit_idx) == ST_TRUE))
        {
            movement_points = _UNITS[unit_idx].moves2;
            break;
        }

    }

    if(movement_points == 1000) { movement_points = 0; }

    stack_moves = movement_points;

    return stack_moves;
}


// WZD o097p05
/*
*/
/*
    determines if Stack is prohibited from entering the City due to Spell Ward
    returns {ST_FALSE,ST_TRUE}

Spell Ward:
    "...magically prohibits creatures (whether friendly or enemy) summoned from the warded realm from entering the town."
*/
int16_t Stack_Blocked_By_Spell_Ward(int16_t city_idx, int16_t * troop_count, int16_t * troops)
{
    int16_t niu_troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t cant_enter = 0;
    int16_t retn_value = 0;
    int16_t unused_local = 0;
    int16_t niu_troop_count = 0;
    int16_t local_troop_count = 0;
    int16_t niu_troops_owner_idx = 0;
    int16_t city_has_spellward = 0;
    int16_t * l_troop_count = 0;
    int16_t * l_troops = 0;

    l_troop_count = troop_count;

    l_troops = troops;

    city_has_spellward = ST_FALSE;

    /* OGBUG: dead store -- niu_troops_owner_idx is never read */
    niu_troops_owner_idx = _UNITS[l_troops[0]].owner_idx;

    local_troop_count = *l_troop_count;

    cant_enter = City_Spell_Ward_Check(city_idx, &local_troop_count, l_troops, &niu_troop_count, &niu_troops[0]);

    if(cant_enter == ST_TRUE)
    {

        OVL_SWardTriggered = ST_TRUE;

        city_has_spellward = ST_TRUE;

    }
 
    return city_has_spellward;

}


// WZD o097p06
/*
does a Spell Ward on city_idx stop any of troops[] (troop_count entries; ST_UNDEFINED entries are skipped)?
    a unit of the warded realm (race_type rt_Nature .. rt_Death) is stopped;
    the Chaos Ward also stops Chaos Channels units (CC_ARMOR / CC_FLIGHT / CC_BREATH), the Death Ward also stops undead (UM_UNDEAD)
sets spell_ward_stack_realms[sbr_*] for each ward that stopped something (read by OVL_SpellWardError())
returns ST_TRUE if any unit is stopped
niu_troop_count / niu_troops: the caller passes 5 arguments; these two are never read
*/
int16_t City_Spell_Ward_Check(int16_t city_idx, int16_t * troop_count, int16_t troops[], int16_t * niu_troop_count, int16_t niu_troops[])
{
    int16_t local_troop_count = 0;
    int16_t cant_enter = 0;
    int16_t mutations = 0;
    int16_t itr = 0;
    int16_t * l_troops = NULL;

    l_troops = troops;

    for(itr = 0; itr < NUM_MAGIC_TYPES; itr++)
    {

        spell_ward_stack_realms[itr] = ST_FALSE;

    }

    local_troop_count = *troop_count;

    cant_enter = ST_FALSE;

    if(_CITIES[city_idx].enchantments[NATURE_WARD] > ST_FALSE)
    {

        for(itr = 0; itr < local_troop_count; itr++)
        {

            if((l_troops[itr] != ST_UNDEFINED) && (_unit_type_table[_UNITS[l_troops[itr]].type].race_type == rt_Nature))
            {

                spell_ward_stack_realms[sbr_Nature] = ST_TRUE;

                cant_enter = ST_TRUE;

            }

        }

    }

    if(_CITIES[city_idx].enchantments[SORCERY_WARD] > ST_FALSE)
    {

        for(itr = 0; itr < local_troop_count; itr++)
        {

            if((l_troops[itr] != ST_UNDEFINED) && (_unit_type_table[_UNITS[l_troops[itr]].type].race_type == rt_Sorcery))
            {

                spell_ward_stack_realms[sbr_Sorcery] = ST_TRUE;

                cant_enter = ST_TRUE;

            }

        }

    }

    if(_CITIES[city_idx].enchantments[CHAOS_WARD] > ST_FALSE)
    {

        for(itr = 0; itr < local_troop_count; itr++)
        {

            if(l_troops[itr] != ST_UNDEFINED)
            {

                if(_unit_type_table[_UNITS[l_troops[itr]].type].race_type == rt_Chaos)
                {

                    /* OGBUG  the Chaos and Death wards write ST_UNDEFINED into the caller's troops[] (asm: mov [word ptr bx+_DI_l_troops], e_ST_UNDEFINED): the moving stack's own list loses the unit, so the callers after this work on _UNITS[-1], the unit's GOTO is never cleared, and the move is retried every click - the Spell Ward lock-up */
                    l_troops[itr] = ST_UNDEFINED;

                    spell_ward_stack_realms[sbr_Chaos] = ST_TRUE;

                    cant_enter = ST_TRUE;

                }
                else
                {

                    mutations = _UNITS[l_troops[itr]].mutations;

                    if((mutations & (CC_ARMOR | CC_FLIGHT | CC_BREATH)) != 0)
                    {

                        spell_ward_stack_realms[sbr_Chaos] = ST_TRUE;

                        cant_enter = ST_TRUE;

                    }

                }

            }

        }

    }

    if(_CITIES[city_idx].enchantments[LIFE_WARD] > ST_FALSE)
    {

        for(itr = 0; itr < local_troop_count; itr++)
        {

            if((l_troops[itr] != ST_UNDEFINED) && (_unit_type_table[_UNITS[l_troops[itr]].type].race_type == rt_Life))
            {

                spell_ward_stack_realms[sbr_Life] = ST_TRUE;

                cant_enter = ST_TRUE;

            }

        }

    }

    if(_CITIES[city_idx].enchantments[DEATH_WARD] > ST_FALSE)
    {

        for(itr = 0; itr < local_troop_count; itr++)
        {

            if(l_troops[itr] != ST_UNDEFINED)
            {

                if(_unit_type_table[_UNITS[l_troops[itr]].type].race_type == rt_Death)
                {

                    /* OGBUG  as the Chaos Ward above: the unit is blanked out of the caller's troops[] */
                    l_troops[itr] = ST_UNDEFINED;

                    spell_ward_stack_realms[sbr_Death] = ST_TRUE;

                    cant_enter = ST_TRUE;

                }
                else
                {

                    mutations = _UNITS[l_troops[itr]].mutations;

                    if((mutations & UM_UNDEAD) != 0)
                    {

                        spell_ward_stack_realms[sbr_Death] = ST_TRUE;

                        cant_enter = ST_TRUE;

                    }

                }

            }

        }

    }

    return cant_enter;

}


// WZD o097p07
void Show_Spell_Ward_Message(void)
{
    int16_t list_size = 0;
    int16_t ward_count = 0;
    int16_t itr = 0;
    ward_count = 0;
    for(itr = 0; itr < NUM_MAGIC_TYPES; itr++)
    {
        if(spell_ward_stack_realms[itr] != 0) { ward_count++; }
    }
    // stu_strcpy(GUI_NearMsgString, "A ");
    /* CLAUDE */ stu_strcpy(GUI_NearMsgString, str_A_space__MainScr);
    list_size = 0;
    for(itr = 0; itr < NUM_MAGIC_TYPES; itr++)
    {
        if(spell_ward_stack_realms[itr] != 0)
        {
            Add_Comma_Or_And(&list_size, ward_count, GUI_NearMsgString);
            stu_strcat(GUI_NearMsgString, _city_enchantment_names[(NATURE_WARD + itr)]);  /* asm: push [(_city_enchantment_names+12h)+bx] -- entries 9-13, Nature Ward .. Death Ward */
        }
    }
    // stu_strcat(GUI_NearMsgString, " prevents your troops from entering the city.");
    /* CLAUDE */ stu_strcat(GUI_NearMsgString, str_prevents_entering_city__MainScr);
    Warning_Box0(GUI_NearMsgString);
}


// WZD o097p08
/*
prints half_moves (movement in half points) as whole moves plus ".5", left aligned at x_start, or right aligned when right_align_flag is 1
*/
void Print_Moves_String(int16_t x_start, int16_t y_start, int16_t half_moves, int16_t right_align_flag)
{
    char number_string[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    char moves_string[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t moves = 0;
    if(half_moves < 0) { moves = 0; }
    else { moves = half_moves / 2; }
    // stu_strcpy(string, "");
    /* CLAUDE */ stu_strcpy(moves_string, empty_string__ovr057);
    if(moves > 0)
    {
        stu_itoa(moves, number_string, 10);
        stu_strcat(moves_string, number_string);
    }
    // if((moves2 % 2) != 0) { stu_strcat(string, ".5"); }
    /* CLAUDE */ if((half_moves % 2) != 0) { stu_strcat(moves_string, str_half__MainScr); }
    switch(right_align_flag)
    {
        case 0: { Print(x_start, y_start, moves_string); } break;
        case 1: { Print_Right(x_start, y_start, moves_string); } break;
    }
}


/*
Debug Only:  draws various coordinate information to the screen for debugging purposes

_map_x,y
_main_map_grid_x,y
mouse_x,y
screen_x,y
field_x,y
grid_x,y
world_x,y
*/
#ifdef STU_DEBUG  /* CLAUDE: debug draw, only reached from the Debug-only Z hot-key */
void Main_Screen_Draw_Debug_Information(void)
{
    int16_t mouse_x = 0;
    int16_t mouse_y = 0;
    int16_t screen_x = 0;
    int16_t screen_y = 0;
    int16_t field_x = 0;
    int16_t field_y = 0;
    int16_t grid_x = 0;
    int16_t grid_y = 0;
    int16_t world_x = 0;
    int16_t world_y = 0;
    int16_t pos = 0;
    // COPILOT+GPT54  int16_t scanned_field = 0;
    int16_t entity_idx = 0;

    Set_Outline_Color(0);
    // Set_Font_Style_Shadow_Down(0, 0, 0, 0);
    Set_Font_Style_Shadow_Down(1, 0, 0, 0);
    Set_Alias_Color(8);

    pos = 0;

    //   M   a   p       X   ,   Y
    // ~ 6 + 5 + 5 + 4 + 6 + 3 + 6 = 35 + ? 10
    Print(2, (22+(8*pos)), "Map X,Y");
    Print_Integer(45, (22+(8*pos)), _map_x);
    Print_Integer(57, (22+(8*pos)), _map_y);
    pos++;

    //   G   r   i   d       X   ,   Y
    // ~ 5 + 5 + 2 + 5 + 4 + 6 + 3 + 6 = 36 + ? 9
    Print(2, (22+(8*pos)), "Grid X,Y");
    Print_Integer(45, (22+(8*pos)), (int16_t)_main_map_grid_x);
    Print_Integer(57, (22+(8*pos)), (int16_t)_main_map_grid_y);
    pos++;

    mouse_x = Pointer_X();
    mouse_y = Pointer_Y();
    screen_x = mouse_x;
    screen_y = mouse_y;
    // ~ translate screen coordinates to field coordinates
    field_x = screen_x -  0;  // always  0
    field_y = screen_y - 20;  // always 20
    // ~ translate field coordinates to grid coordinates  (from pixels to squares)
    grid_x = field_x / SQUARE_WIDTH;
    grid_y = field_y / SQUARE_HEIGHT;
    // ~ translate field coordinates to world coordinates  (from pixels to squares)
    world_x = field_x / WORLD_WIDTH;
    world_y = field_y / WORLD_HEIGHT;

    //   M   D       X   ,   Y
    // ~ 6 + 6 + 4 + 6 + 3 + 6 = 31 + ? 
    Print(2, (22+(2*8)), "MD X,Y");
    Print_Integer(40, (22+(8*pos)), mouse_x);
    Print_Integer(56, (22+(8*pos)), mouse_y);
    pos++;

    //   M   D       M   X   ,   M   Y
    // ~ 6 + 6 + 4 + 6 + 6 + 3 + 6 + 6 = 43 + ? 
    Print(2, (22+(3*8)), "MD MX,MY");
    Print_Integer(52, (22+(8*pos)), grid_x);
    Print_Integer(64, (22+(8*pos)), grid_y);
    pos++;

    //   M   D       W   X   ,   W   Y
    // ~ 6 + 6 + 4 + 6 + 6 + 3 + 6 + 6 = 43 + ? 
    Print(2, (22+(4*8)), "MD WX,WY");
    Print_Integer(52, (22+(8*pos)), world_x);
    Print_Integer(64, (22+(8*pos)), world_y);
    pos++;

    if(_unit_stack_count > 0)
    {
        //   U   N   I   T       I   D   X
        // ~ ? + ? + ? + ? + 4 + ? + 6 + 6 = 
        Print(2, (22+(8*pos)), "UNIT IDX");
        Print_Integer(46, (22+(8*pos)), _unit_stack[0].unit_idx);
        pos++;
        // UNIT WX
        Print(2, (22+(8*pos)), "UNIT WX");
        Print_Integer(46, (22+(8*pos)), _UNITS[_unit_stack[0].unit_idx].wx);
        pos++;
        // UNIT WY
        Print(2, (22+(8*pos)), "UNIT WY");
        Print_Integer(46, (22+(8*pos)), _UNITS[_unit_stack[0].unit_idx].wy);
        pos++;
    }

    // COPILOT+GPT54  // scanned_field = Scan_Field();
    // COPILOT+GPT54  // if(scanned_field)
    // COPILOT+GPT54  if(screen_x >= MAP_SCREEN_X && screen_x < MAP_SCREEN_X + MAP_WIDTH * SQUARE_WIDTH &&
    // COPILOT+GPT54  screen_y >= MAP_SCREEN_Y && screen_y < MAP_SCREEN_Y + MAP_HEIGHT * SQUARE_HEIGHT)
    // COPILOT+GPT54  {
    // COPILOT+GPT54      int entity_idx = GET_MAP_ENTITY(grid_x, grid_y);
    // COPILOT+GPT54      if(entity_idx >= 0 && entity_idx < MAX_UNIT_COUNT && entity_idx < _units)
    // COPILOT+GPT54      {
    // COPILOT+GPT54          Print_Integer(46, 22 + (8 * pos), _UNITS[entity_idx].wx);
    // COPILOT+GPT54      }
    // COPILOT+GPT54  }
    // ...
    // if(
    //     (grid_x >= 0) && (grid_x < MAP_WIDTH)
    //     &&
    //     (grid_y >= 0) && (grid_y < MAP_HEIGHT)
    // )
    // If the goal is to avoid game logic, use a pixel-rectangle check in addition to your grid check:
    // Are we really, safely on the main movement map?
    if(
        (screen_x >= MAP_SCREEN_X) && (screen_x < (MAP_SCREEN_X + (MAP_WIDTH  * SQUARE_WIDTH ))) &&
        (screen_y >= MAP_SCREEN_Y) && (screen_y < (MAP_SCREEN_Y + (MAP_HEIGHT * SQUARE_HEIGHT))) &&
        (grid_x >= 0) && (grid_x < MAP_WIDTH ) &&
        (grid_y >= 0) && (grid_y < MAP_HEIGHT)
    )
    {
        // ~== entity_idx = GET_MAP_ENTITY(grid_x, grid_y);
        entity_idx = entities_on_movement_map[((grid_y * MAP_WIDTH) + grid_x)];
        // Is the entity a unit?
        if(entity_idx >= 0 && entity_idx < MAX_UNIT_COUNT && entity_idx < _units)
        {
            //   U   N   I   T       I   D   X
            // ~ ? + ? + ? + ? + 4 + ? + 6 + 6 = 
            Print(2, (22+(8*pos)), "UNIT IDX");
            Print_Integer(46, (22+(8*pos)), entity_idx);
            pos++;
            // UNIT WX
            Print(2, (22+(8*pos)), "UNIT WX");
            Print_Integer(46, (22+(8*pos)), _UNITS[entity_idx].wx);
            pos++;
            // UNIT WY
            Print(2, (22+(8*pos)), "UNIT WY");
            Print_Integer(46, (22+(8*pos)), _UNITS[entity_idx].wy);
            pos++;
            // UNIT SR
            Print(2, (22+(8*pos)), "UNIT SR");
            Print_Integer(46, (22+(8*pos)), _UNITS[entity_idx].Sight_Range);
            pos++;
        }
        else if(entity_idx >= MAX_UNIT_COUNT && entity_idx < (MAX_UNIT_COUNT + MAX_CITY_COUNT) && entity_idx < _cities)
        {
            Print(2, (22+(8*pos)), "CITY IDX");
            Print_Integer(46, (22+(8*pos)), entity_idx);
            pos++;
        }
    }

/* CLAUDE: live performance readout (PRD FR10, doc/@AI_Plans/SPEC-Perf-Debug-Screen-Readout.md).
 * Continues the `pos` row sequence above, so it can never collide with the rows already drawn.
 * The three lines are pre-formatted once per second by the perf layer -- this function runs EVERY
 * frame, so formatting or computing percentiles here would inflate the very frame time it reports.
 * Prints nothing until the first rollover has produced lines.  The (char *) casts are because
 * Fonts.h's Print() predates const-correctness and takes char *. */
    {
        const char * perf_line1 = NULL;
        const char * perf_line2 = NULL;
        const char * perf_line3 = NULL;

        if(Perf_Live_Get_Display_Lines(&perf_line1, &perf_line2, &perf_line3))
        {
            Print(2, (22+(8*pos)), (char *)perf_line1);
            pos++;
            Print(2, (22+(8*pos)), (char *)perf_line2);
            pos++;
            Print(2, (22+(8*pos)), (char *)perf_line3);
            pos++;
        }
    }

    Set_Font_Style_Shadow_Down(0, 0, 0, 0);
    Set_Outline_Color(0);
    // TODO  ¿ Set_Alias_Color(8); ?
    /* CLAUDE */  /* no: this is ReMoM's own debug display (STU_DEBUG), not OG code, and Set_Outline_Color(0) above already restores the state it changed */

}
#endif
