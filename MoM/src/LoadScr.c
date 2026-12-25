/*
    WIZARDS.EXE
        ovr101
        ovr160
    MAGIC.EXE
        ovr050

WZD
    Load_Screen
    Draw_Load_Screen
    Set_Load_Screen_Help_List
    Update_Loaded_Game
MGC
    Load_Screen
    Draw_Load_Screen

MoO2  Module: LOADSAVE

*/

#include "../../ext/stu_compat.h"

#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_LOG.h"
#include "../../STU/src/STU_GD_MoM.h"  /* STU_GD_ONCE(), STU_GD_DO(), STU_GD_Dump_*() */  /* CLAUDE */
#include "../../STU/src/STU_GRAF.h"  /* STU_GRAF_User_DIR -- save-game scan resolves to user-data */
#include "../../STU/src/STU_TST.h"
#include "../../STU/src/STU_VLD.h"

#include "../../MoX/src/DOS.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/LOADSAVE.h"
#include "../../MoX/src/MOX_BASE.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/MOX_SET.h"  /* magic_set */
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/capture.h"
#include "../../MoX/src/random.h"
#include "../../MoX/src/MOX2.h"  /* CLAUDE */  /* _cmd_line_seed for the MoO2 Pre_Init_Overland pattern */

#include "AIDUDES.h"
#include "CITYCALC.h"
#include "Combat.h"
#include "Explore.h"
#include "INITGAME.h"  /* Player_Base_Casting_Skill() */
#include "LOADER.h"
#include "MainScr.h"
#include "MainScr_Maps.h"
#include "WZD_o108.h"  /* o108p02_empty_function() */
#include "MOM_SCR.h"
#include "NEXTTURN.h"
#include "Settings.h"
#include "Spellbook.h"
#include "Spells128.h"
#include "UnitMove.h"
#include "UNITSTK.h"
#include "WZD_o143.h"

#include <stdlib.h>
#include <string.h>


#include "../../platform/include/Platform.h"  /* CLAUDE */  /* MOUSE_LOG for load screen timestamps */

#include "LoadScr.h"



/*
    Settings.C
*/
// WZD dseg:60D4
extern struct s_mouse_list mouse_list_loadsave[1];
// WZD dseg:60E0
extern int16_t loadsave_settings_flag;
// WZD dseg:C9B0
extern int16_t loadsave_ok_button;
// WZD dseg:C9B8
extern int16_t load_screen_fade_in_flag;



// WZD dseg:712C                                                 BEGIN:  ovr160 - Strings  (LOADSAVE)

// WZD dseg:712C
char load_lbx_file__ovr160[] = "LOAD.LBX";

// WZD dseg:7134
char str_empty_string__ovr160[] = "";
// WZD dseg:7135
char cnst_SAVE3[] = "SAVE";
// WZD dseg:713A
char cnst_SAVE_ext3[] = ".GAM";
// WZD dseg:713F
char cnst_HOTKEY_Esc22[] = "\x1B";

// WZD dseg:7141 4D 41 47 49 43 2E 45 58 45 00                   cnst_MAGIC_EXE_File3 db 'MAGIC.EXE',0   ; DATA XREF: Load_Screen+3D1vo
// WZD dseg:714B 4A 45 4E 4E 59 00                               cnst_MAGICEXE_arg0_3 db 'JENNY',0       ; DATA XREF: Load_Screen+3CDvo

// WZD dseg:7151
char load_screen_copyright[] = "Copyright  Simtex Software, 1995   V1.31";

// WZD dseg:717A
char hlpentry_lbx_file__ovr160[] = "hlpentry.lbx";

// WZD dseg:7187 00                                              align 2

// WZD dseg:7187                                                 END:  ovr160 - Strings  (LOADSAVE)



/*
                                            ¿ BEGIN: Settings / Load Screen - Uninitialized Data ?
*/

// WZD dseg:C980
int16_t loadsave_settings_button;

// WZD dseg:C982 00                                              db    0
// WZD dseg:C983 00                                              db    0
// WZD dseg:C984 00                                              db    0
// WZD dseg:C985 00                                              db    0
// WZD dseg:C986 00 00 00 00                                     RP_IMG_GUI_ChkBoxDn@ dw 2 dup(     0)   ; DATA XREF: Settings_Screen+B6vw
// WZD dseg:C986                                                                                         ; array of 2 unused images appended into the sandbox
// WZD dseg:C98A 00                                              db    0
// WZD dseg:C98B 00                                              db    0
// WZD dseg:C98C 00 00 00 00 00 00                               IMG_GUI_ChkBoxNo@ dw 3 dup(     0)      ; DATA XREF: Settings_Screen+8Evw ...
// WZD dseg:C98C                                                                                         ; array of 3 images appended into the sandbox
// WZD dseg:C992                                                 ; unsigned int IMG_GUI_ChkBoxYes
// WZD dseg:C992 00 00 00 00 00 00                               IMG_GUI_ChkBoxYes@ dw 3 dup(     0)     ; DATA XREF: Settings_Screen+66vw ...
// WZD dseg:C992                                                                                         ; array of 3 images appended into the sandbox
// WZD dseg:C998 00 00                                           magic_set_ptr dw 0                ; DATA XREF: Settings_Screen:loc_A90CCvw ...

// WZD dseg:C99A
SAMB_ptr save_inactive;

// WZD dseg:C99C
/* MAGIC.EXE has its own copy, save_game_slots in MainMenu.c; ReMoM links both programs into one binary, so WIZARDS.EXE's is named __ovr160 */
int16_t save_game_slots__ovr160[NUM_SAVE_SLOTS];

// WZD dseg:C9AC
int16_t loadsave_save_button;

// WZD dseg:C9AE
int16_t loadsave_quit_button;

// WZD dseg:C9B0
// Settings.C  int16_t loadsave_ok_button;

// MGC dseg:8E98
// WZD dseg:C9B2
/*
New Game Screen vs Load Screen
MGC vs WZD
MGC  ovr50   dseg:8E98 00 00                                           selected_load_game_slot_idx dw 0        ; DATA XREF: Load_Screen+2D8vw ...
WZD  ovr160  dseg:C9B2 00 00                                           selected_load_game_slot_idx dw 0        ; DATA XREF: Load_Screen+1E4vw ...

     w Load_Screen+2D8                mov     [selected_load_game_slot_idx], ST_UNDEFINED          
Down w Load_Screen+32F                mov     [selected_load_game_slot_idx], _SI_itr_save_slot_fields
Down r Load_Screen+367                cmp     [selected_load_game_slot_idx], 0                       
Down r Load_Screen+373                push    [selected_load_game_slot_idx]     ; save_gam_idx       
Down r Draw_Load_Screen+1BB           cmp     [selected_load_game_slot_idx], 0                       
Down r Draw_Load_Screen+CB            cmp     ax, [selected_load_game_slot_idx]                      
Down r Draw_Wizard_Creation_Screen+31D mov     ax, [selected_load_game_slot_idx]                      
Down w Draw_Wizard_Creation_Screen+344 mov     [selected_load_game_slot_idx], ax                      
Down w Wizard_Creation_Screen+161      mov     [selected_load_game_slot_idx], 0                       

Up   w Load_Screen+1E4      mov     [selected_load_game_slot_idx], ST_UNDEFINED   
     w Load_Screen+32D      mov     [selected_load_game_slot_idx], ST_UNDEFINED   
Down w Load_Screen+379      mov     [selected_load_game_slot_idx], ST_UNDEFINED   
Down w Load_Screen+391      mov     [selected_load_game_slot_idx], itr              
Down r Load_Screen+407      cmp     [selected_load_game_slot_idx], 0                
Down r Load_Screen+419      push    [selected_load_game_slot_idx]   ; SaveGame_Index
Down r Draw_Load_Screen+100 cmp     [selected_load_game_slot_idx], 0                

*/
int16_t selected_load_game_slot_idx;

// WZD dseg:C9B4
int16_t selected_save_game_slot_idx;

// WZD dseg:C9B6
int16_t loadsave_load_button;

// WZD dseg:C9B8
// Settings.C  int16_t load_screen_fade_in_flag;  // ; set to ST_FALSE on entering the settings screen

// WZD dseg:C9BA
SAMB_ptr load_inactive;

// WZD dseg:C9BC
SAMB_ptr selection_marker;

// WZD dseg:C9BE
/* MAGIC.EXE has its own copy, save_game_count in MainMenu.c; ReMoM links both programs into one binary, so WIZARDS.EXE's is named __ovr160 */
int16_t save_game_count__ovr160;

// WZD dseg:C9C0
SAMB_ptr settings_button;

// WZD dseg:C9C2
SAMB_ptr loadsave_text_fill_seg;

// WZD dseg:C9C4
SAMB_ptr ok_active;

// WZD dseg:C9C6
SAMB_ptr load_active;

// WZD dseg:C9C8
SAMB_ptr quit_active;

// WZD dseg:C9CA
// MGC dseg:52B8
SAMB_ptr loadsave_background;

/*
                                            ¿ END: ovr160 - Uninitialized Data  LOADSAVE ?
*/
// WZD dseg:C9CC 00 00                                           IMG_GUI_ScrollDnArr@ dw 0               ; DATA XREF: sub_A9A30+31vr ...



// dseg:D494 00 00                                           GUI_Help_NearAlloc dw 0                 ; DATA XREF: Draw_Help_Entry_+BBvw ...
// dseg:D494                                                                                         ; 1048 bytes of LBX_NearAlloc_First space

// dseg:D496
SAMB_ptr save_active;

// dseg:D498 00 00                                           LBX_NearBuf_Mark dw 0                   ; DATA XREF: LBX_NearAlloc_Mark:loc_150B1^w ...








/*
    WIZARDS.EXE ovr101
*/

// WZD o101p01  [1 of 1]
/*
    Called after a game loads: puts the unit window back at its place, clears the combat location, and selects the human player's next idle stack.
*/
void Select_Human_Player_Next_Stack(void)
{

    _unit_window_start_x = 247;
    _unit_window_start_y = 79;

    _combat_wx = ST_UNDEFINED;
    _combat_wy = ST_UNDEFINED;

    Update_Scouted_And_Contacted();

    o062p01_empty_function(_current_player_idx);

    Next_Idle_Stack(_current_player_idx, &_map_x, &_map_y, &_map_plane);

    Update_Scouted_And_Contacted();

}



/*
    WIZARDS.EXE ovr160
*/

// WZD o160p01
void Load_Screen(void)
{
    char found_file[LEN_FILE_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char buffer2[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char match_string[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t save_slot_fields[NUM_SAVE_SLOTS] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t loaded_game_flag = 0;  // DNE in MGC
    int16_t first_draw_done_flag = 0;
    int16_t x_start = 0;
    int16_t input_field_idx = 0;
    int16_t hotkey_ESC = 0;
    int16_t itr_save_game_count = 0;
    int16_t leave_screen_flag = 0;
    int16_t itr_save_slot_fields = 0;
    int16_t y_start = 0;
    int16_t itr = 0;
    int16_t itr_save_slot_input_field_array = 0;

    LOG_DEBUG(LOG_CAT_LOADSCR, "DEBUG: [%s, %d]: BEGIN: Load_Screen()", __FILE__, __LINE__);
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Load_Screen()", __FILE__, __LINE__);
    LOG_TRACE(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Load_Screen()", __FILE__, __LINE__);

    loaded_game_flag = ST_FALSE;

    load_screen_fade_in_flag = ST_TRUE;  // set to 0 on entering the settings screen

#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu LOAD fade_out\n", (unsigned long long)Platform_Get_Millies());
#endif
    if(loadsave_settings_flag != 3)  /* 3 indicates returning from the settings screen */
    {
        Fade_Out();
        Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, 0);
        Set_Page_On();
        Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, 0);
        Set_Page_Off();
        Load_Palette(1, -1, 0);  // LOADSAVE - load save palette
    }
    else
    {
        if(loadsave_settings_flag != 3)
        {
            loadsave_settings_flag = ST_UNDEFINED;
        }
    }

    // LOAD.LBX, 000  LOADSAVE    Load & Save back
    // LOAD.LBX, 001  LOADSAVE    Load active
    // LOAD.LBX, 002  LOADSAVE    Quit active
    // LOAD.LBX, 003  LOADSAVE    Save active
    // LOAD.LBX, 004  LOADSAVE    Ok   active
    // LOAD.LBX, 005  LOAD_BUT    Load inactive
    // LOAD.LBX, 006  LOAD_BUT    Quit inactive
    // LOAD.LBX, 007  LOAD_BUT    Save inactive
    // LOAD.LBX, 008  LOAD_BUT    Ok   inactive
    // LOAD.LBX, 009  LOADSAVE    Text Fill
    // LOAD.LBX, 010  LOADBACK    selection marker
    // LOAD.LBX, 011  SETTING2    Settings Backgrnd
    // LOAD.LBX, 012  LOADSAVE    Settings button

#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu LOAD loading resources\n", (unsigned long long)Platform_Get_Millies());
#endif
    loadsave_background     = Far_Reload(     load_lbx_file__ovr160,  0, _screen_seg);
    quit_active             = Far_Reload_Next(load_lbx_file__ovr160,  2, _screen_seg);
    load_active             = Far_Reload_Next(load_lbx_file__ovr160,  1, _screen_seg);
    save_active             = Far_Reload_Next(load_lbx_file__ovr160,  3, _screen_seg);
    ok_active               = Far_Reload_Next(load_lbx_file__ovr160,  4, _screen_seg);
    // DNE  Quit inactive
    load_inactive           = Far_Reload_Next(load_lbx_file__ovr160,  6, _screen_seg);  // MGC uses entry 5 for load_inactive
    save_inactive           = Far_Reload_Next(load_lbx_file__ovr160,  7, _screen_seg);
    // DNE  Ok   inactive
    loadsave_text_fill_seg  = Far_Reload_Next(load_lbx_file__ovr160,  9, _screen_seg);
    selection_marker        = Far_Reload_Next(load_lbx_file__ovr160, 10, _screen_seg);
    settings_button         = Far_Reload_Next(load_lbx_file__ovr160, 12, _screen_seg);

#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu LOAD resources loaded\n", (unsigned long long)Platform_Get_Millies());
#endif

    save_game_count__ovr160 = 0;
    
    for(itr = 1; itr < NUM_SAVE_GAME_FILES; itr++)
    {
        stu_strcpy(match_string, cnst_SAVE3);
        stu_itoa(itr, buffer2, 10);
        stu_strcat(match_string, buffer2);
        stu_strcat(match_string, cnst_SAVE_ext3);
        if(STU_GRAF_User_DIR(match_string, found_file) == ST_FAILURE)  /* File Not Found */  /* CLAUDE */  /* save-scan -> user-data */
        {
            save_game_slots__ovr160[save_game_count__ovr160] = ST_UNDEFINED;
        }
        else
        {
            save_game_slots__ovr160[save_game_count__ovr160] = (itr - 1);
            save_game_count__ovr160++;
        }
    }


    leave_screen_flag = ST_FALSE;    // OGBUG: set below
    selected_load_game_slot_idx = ST_UNDEFINED;    // OGBUG: set below  // controls drawing of load_active : load_inactive
    selected_save_game_slot_idx = ST_UNDEFINED;  // controls drawing of save_active : save_inactive
    first_draw_done_flag = ST_FALSE;

    x_start = 43;   // ; start X for Quit, Load, Save buttons
    y_start = 171;  // ; start Y for Quit, Load, Save buttons

    Set_Mouse_List(1, mouse_list_loadsave);

    Clear_Fields();

    hotkey_ESC = Add_Hot_Key(cnst_HOTKEY_Esc22);

    loadsave_quit_button      = Add_Hidden_Field( x_start       , y_start, (x_start +  39), (y_start + 13), str_empty_string__ovr160, ST_UNDEFINED);
    loadsave_load_button      = Add_Hidden_Field((x_start +  40), y_start, (x_start +  78), (y_start + 13), str_empty_string__ovr160, ST_UNDEFINED);
    loadsave_save_button      = Add_Hidden_Field(     122       , y_start,      159       , (y_start + 13), str_empty_string__ovr160, ST_UNDEFINED);
    loadsave_ok_button        = Add_Hidden_Field(     231       , y_start,      270       , (y_start + 13), str_empty_string__ovr160, ST_UNDEFINED);
    loadsave_settings_button  = Add_Hidden_Field(     172       , y_start,      229       , (y_start + 13), str_empty_string__ovr160, ST_UNDEFINED);

    Set_Font_Style(3, 1, 3, ST_NULL);

    for(itr_save_slot_fields = 0; itr_save_slot_fields < NUM_SAVE_SLOTS; itr_save_slot_fields++)
    {
        /* OGBUG  the OG pushes 8 arguments (asm add sp, 10h): there is no shadow argument, so Add_Continuous_String_Input_Field() stores the next stack word - Load_Screen's saved DI, the caller's DI - as the field's shadow mode, which Draw_Visible_Fields() reads as -1 shadow down / 1 shadow up / anything else plain; ReMoM passes ST_NULL (plain) */
        save_slot_fields[itr_save_slot_fields] = Add_Continuous_String_Input_Field(x_start, (47 + (itr_save_slot_fields * 15)), 260, magic_set.Save_Names[itr_save_slot_fields], (LEN_SAVE_DESCRIPTION - 1), ST_TRANSPARENT, selection_marker, ST_UNDEFINED, ST_NULL);
    }

    selected_load_game_slot_idx = ST_UNDEFINED;  // OGBUG: set above

    leave_screen_flag = ST_FALSE;  // OGBUG: set above

    Assign_Auto_Function(Draw_Load_Screen, 1);

    Set_Load_Screen_Help_List();

#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu LOAD entering loop\n", (unsigned long long)Platform_Get_Millies());
#endif
    while(leave_screen_flag == ST_FALSE)
    {

        input_field_idx = Get_Input();

        Mark_Time();


        /*
            check each of all 8 game slot fields
                if matched, set flag to draw save button
                check that slot index against the indices of existing save games
                    if matched, set flag to draw load button
        */
        for(itr_save_slot_fields = 0; itr_save_slot_fields < NUM_SAVE_SLOTS; itr_save_slot_fields++)
        {
            if(save_slot_fields[itr_save_slot_fields] == input_field_idx)
            {
                selected_save_game_slot_idx = itr_save_slot_fields;
                selected_load_game_slot_idx = ST_UNDEFINED;
                for(itr_save_game_count = 0; itr_save_game_count < save_game_count__ovr160; itr_save_game_count++)
                {
                    if(save_game_slots__ovr160[itr_save_game_count] == itr_save_slot_fields) { selected_load_game_slot_idx = itr_save_slot_fields; }
                }
            }
        }


#ifdef MOUSE_DEBUG
        if(input_field_idx != ST_FALSE)
        {
            const char *field_name = "unknown";
            if(input_field_idx == loadsave_quit_button) field_name = "Quit";
            else if(input_field_idx == loadsave_load_button) field_name = "Load";
            else if(input_field_idx == loadsave_save_button) field_name = "Save";
            else if(input_field_idx == loadsave_ok_button || input_field_idx == hotkey_ESC) field_name = "OK";
            else if(input_field_idx == loadsave_settings_button) field_name = "Settings";
            else field_name = "Slot";
            MOUSE_LOG("SCR t=%llu LOAD field=%d name=%s\n", (unsigned long long)Platform_Get_Millies(), input_field_idx, field_name);
        }
#endif

        if(input_field_idx == loadsave_quit_button)
        {
            // ~== current_screen = scr_Main_Menu_Screen
            loadsave_settings_flag = ST_UNDEFINED;
            s001p16_empty_function();
            Save_Game(8);
            /* EOG_HACK */  // DONT  Execute_Program("MAGIC.EXE", "JENNY", str_empty_string__ovr160, str_empty_string__ovr160);
            current_screen = scr_Main_Menu_Screen;
            leave_screen_flag = ST_TRUE;
        }

        if( (input_field_idx == loadsave_ok_button) || (input_field_idx == hotkey_ESC) )
        {
            loadsave_settings_flag = ST_UNDEFINED;
            leave_screen_flag = ST_TRUE;
        }

        if( (input_field_idx == loadsave_load_button) && (selected_load_game_slot_idx >= 0) )
        {
            loadsave_settings_flag = ST_UNDEFINED;
            Deactivate_Help_List();
#ifdef MOUSE_DEBUG
            MOUSE_LOG("SCR t=%llu LOAD loading_savegame slot=%d\n", (unsigned long long)Platform_Get_Millies(), selected_load_game_slot_idx);
#endif
            Load_Game(selected_load_game_slot_idx);
#ifdef MOUSE_DEBUG
            MOUSE_LOG("SCR t=%llu LOAD savegame loaded\n", (unsigned long long)Platform_Get_Millies());
#endif
            loaded_game_flag = ST_TRUE;
            leave_screen_flag = ST_TRUE;
            /* HACK */ current_screen = scr_Main_Screen;
        }


        if( (input_field_idx == loadsave_save_button) && (selected_save_game_slot_idx >= 0) )
        {
            loadsave_settings_flag = ST_UNDEFINED;
            /* 400-series: snapshot every save-written array at the canonical
             * slot-1 save entry (selected_save_game_slot_idx 0 -> SAVE1.GAM),
             * mirroring the 300-series (load) set so save-time state diffs
             * against load-time.  Matches OG's stub050:j_Save_Game trigger
             * gated on save_gam_idx==0. */
            if(selected_save_game_slot_idx == 0)
            {
                STU_GD_DO(STU_GD_Dump_Heroes("401_Save_Heroes_H"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Players("402_Save_Players_P"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_World_Map("403_Save_World_Maps_W"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Landmasses("404_Save_Landmasses_L"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Nodes("405_Save_Nodes_N"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Fortresses("406_Save_Fortresses_F"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Towers("407_Save_Towers_T"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Lairs("408_Save_Lairs_L"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Items("409_Save_Items_I"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Cities("410_Save_Cities_C"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Units("411_Save_Units_U"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Terrain_Specials("412_Save_Terrain_Specials_T"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Map_Square_Flags("413_Save_Map_Flags_M"));  /* CLAUDE */
            }
            /* 900-series: same snapshot at Stage 2's slot-5 save
             * (selected_save_game_slot_idx 4 -> SAVE5.GAM) -- the post-Next-Turn
             * state.  Matches OG's stub050:j_Save_Game trigger gated on
             * save_gam_idx==4. */
            if(selected_save_game_slot_idx == 4)
            {
                STU_GD_DO(STU_GD_Dump_Heroes("901_Save_Heroes_H"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Players("902_Save_Players_P"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_World_Map("903_Save_World_Maps_W"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Landmasses("904_Save_Landmasses_L"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Nodes("905_Save_Nodes_N"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Fortresses("906_Save_Fortresses_F"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Towers("907_Save_Towers_T"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Lairs("908_Save_Lairs_L"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Items("909_Save_Items_I"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Cities("910_Save_Cities_C"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Units("911_Save_Units_U"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Terrain_Specials("912_Save_Terrain_Specials_T"));  /* CLAUDE */
                STU_GD_DO(STU_GD_Dump_Map_Square_Flags("913_Save_Map_Flags_M"));  /* CLAUDE */
            }
            Save_Game(selected_save_game_slot_idx);
            leave_screen_flag = ST_TRUE;
        }


        /*
            Settings Screen
        */
        if(input_field_idx == loadsave_settings_button)
        {
            loadsave_settings_flag = 2;
            Settings_Screen();
            leave_screen_flag = ST_TRUE;
        }


        if(leave_screen_flag == ST_FALSE)
        {
            Draw_Load_Screen();
            Toggle_Pages();
            if( (load_screen_fade_in_flag != ST_FALSE) && (first_draw_done_flag == ST_FALSE) )
            {
                Copy_On_To_Off();
                if(loadsave_settings_flag != 3)  /* ; 3 indicates returning from the settings screen */
                {
                    Fade_In();
                }
                first_draw_done_flag = ST_TRUE;
            }
            Release_Time(1);
        }
    }


// @@LeaveScreen

    Clear_Fields();
    Deactivate_Auto_Function();
    Deactivate_Help_List();

    // How did I get here?  ...Menu or Main?
    // But, what if I selected 'Quit'?
    if(current_screen != scr_Main_Menu_Screen)
    {
        if(loadsave_settings_flag == ST_UNDEFINED)
        {
            // TODO  WZD vs. MGC
            /* CLAUDE */  /* the HACK below is the answer: MGC and WZD Load_Screen() are one function in ReMoM, so quitting goes back to the screen it came from */
            // current_screen = scr_Main_Screen;
            // HACK: merge MGC Load_Screen() and WZD Load_Screen()
            current_screen = previous_screen;
        }
        if(loaded_game_flag == ST_TRUE) { current_screen = scr_Main_Screen; }
    }

    if(current_screen == scr_Main_Screen)
    {
        _page_flip_effect = pfe_TogglePagesFadeIn;
        Fade_Out();
        Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
        Set_Page_On();
        Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
        Set_Page_Off();
        // HERE: set the palette back to the /normal/ palette
        Load_Palette(0, ST_UNDEFINED, ST_NULL);  // EMPERATO - main game palette
        Set_Palette_Changes(0, 255);
        Update_Glass_Remap_Colors();
        Cycle_Palette_Color(198, 40, 0, 0, 63, 0, 0, 1);
    }

    if(loaded_game_flag == ST_TRUE) { Update_Loaded_Game(); }

    LOG_DEBUG(LOG_CAT_LOADSCR, "DEBUG: [%s, %d]: END: Load_Screen()", __FILE__, __LINE__);
    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Load_Screen()", __FILE__, __LINE__);
    LOG_TRACE(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Load_Screen()", __FILE__, __LINE__);

}

// WZD o160p02
void Draw_Load_Screen(void)
{
    /*
        MGC
            uint8_t color_array[12];
    */
    /*
        WZD
            uint8_t color_array[4];
            int16_t x_start;
    */
    uint8_t color_array[4] = { 0, 0, 0, 0 };
    int16_t x_start = 0;

    int16_t moused_field = 0;
    int16_t itr_save_gam = 0;

    /*
        MGC
            mov     ax, [word ptr COL_SaveLoad1+2]
            mov     dx, [word ptr COL_SaveLoad1]
            mov     [word ptr bp+var_4+2], ax
            mov     [word ptr bp+var_4], dx
            mov     ax, [word ptr COL_SaveLoad2+2]
            mov     dx, [word ptr COL_SaveLoad2]
            mov     [word ptr bp+var_8+2], ax
            mov     [word ptr bp+var_8], dx
    */
    /*
        WZD
            color_array[0] = 34;
            color_array[1] = 43;
    */
    color_array[0] = 34;
    color_array[1] = 43;

    /* MGC  current_menu_screen = Auto_Input(); */
    moused_field = Auto_Input();

    x_start = 43;

    color_array[2] = 171;

    Set_Page_Off();

    Fill(0, 0, SCREEN_XMAX, SCREEN_YMAX, 0);

    /* MGC  Draw(0, 0, _background_seg); */
    Draw(0, 0, loadsave_background);

    /* MGC  Fill( 42, 170, 123, 184, 0); */
    Fill( 42, 170, 160, 184, 0);

    Fill(171, 170, 271, 184, 0);


    for(itr_save_gam = 0; itr_save_gam < save_game_count__ovr160; itr_save_gam++)
    {
        Draw(x_start, (47 + (save_game_slots__ovr160[itr_save_gam] * 15)), loadsave_text_fill_seg);
    }


    if(moused_field == loadsave_quit_button)
    {
        // manually, draw in the down-state
        Draw(44, 172, quit_active);
    }
    else
    {
        Draw(43, 171, quit_active);
    }


    if(moused_field == loadsave_settings_button)
    {
        // manually, draw in the down-state
        Draw(173, 172, settings_button);
    }
    else
    {
        Draw(172, 171, settings_button);
    }


    if(selected_load_game_slot_idx >= 0)
    {
        if(moused_field == loadsave_load_button)
        {
            // manually, draw in the down-state
            Draw(84, 172, load_active);
        }
        else
        {
            Draw(83, 171, load_active);
        }
    }
    else
    {
        Draw(83, 171, load_inactive);
    }


    if(selected_save_game_slot_idx >= 0)
    {
        if(moused_field == loadsave_save_button)
        {
            // manually, draw in the down-state
            Draw(123, 172, save_active);
        }
        else
        {
            Draw(122, 171, save_active);
        }
    }
    else
    {
        Draw(122, 171, save_inactive);
    }


    if(moused_field == loadsave_ok_button)
    {
        // manually, draw in the down-state
        Draw(232, 172, ok_active);
    }
    else
    {
        Draw(231, 171, ok_active);
    }

    Set_Remap_Font_Style(0, &color_array[0]);
    Print_Centered(160, 193, load_screen_copyright);  // "Copyright  Simtex Software, 1995   V1.31"

}

// WZD o160p03
// HLPENTRY.LBX,  26  "Load Screen Help"
// HLPENTRY.LBX,  27  "Save Screen Help"
void Set_Load_Screen_Help_List(void)
{
    Farload_Data_Static(hlpentry_lbx_file__ovr160, 27, _help_entries, 0, 6, 10);
    /* OGBUG  27 is the HLPENTRY.LBX entry number, not the count: 6 entries are loaded, but Set_Help_List() is given 27, so help entries 6..26 keep whatever the previous screen left in _help_entries and stay active on the load / save screen */
    Set_Help_List((char *)&_help_entries[0], 27);
}

// WZD s001p06
/*
WIZARDS.EXE main()'s copy of Update_Loaded_Game(): it also clears destroy_combat_city and each player's average_unit_cost.
Called when the game starts on Continue; Load_Screen() calls the ovr160 copy, Update_Loaded_Game(), below.
*/
void Update_Loaded_Game2(void)
{
    int16_t itr_players = 0;

    destroy_combat_city = ST_FALSE;

    _current_player_idx = HUMAN_PLAYER_IDX;

    _page_flip_effect = pfe_Default;

    Reset_City_Area_Bitfields();

    Init_Overland();

    Init_Unit_Type_Upkeep_And_Sound();

    Update_Human_City_Areas();

    o142p19_dead_function();

    Do_City_Calculations();

    _unit_stack_count = 0;

    Play_Background_Music();

    Cache_Graphics_Overland();

    Reset_City_Road_Connection_Bitfields();

    Delete_Dead_Units();

    Init_AI_Units_For_Start_Of_Turn();

    for(itr_players = 1; itr_players < _num_players; itr_players++)
    {
        _players[itr_players].average_unit_cost = 0;
    }

    Select_Human_Player_Next_Stack();

    if(_difficulty == god_Intro) { magic_set.random_events = ST_FALSE; }

    // OGBUG: only clears 100 out of the 140 elements
    for(itr_players = 0; itr_players < 100; itr_players++)
    {
        _ai_move_path_table[itr_players].src_wx = ST_UNDEFINED;
    }

    _ai_move_path_idx = ST_UNDEFINED;

    Build_Land_Linked_List();

    Build_Dock_Linked_List();

    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {
        _ai_reevaluate_continents_countdown[itr_players] = 0;
    }

    g_timestop_player_num = ST_NONE;

    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {
        if(_players[itr_players].Globals[TIME_STOP] > 0) { g_timestop_player_num = (itr_players + 1); }
    }

/* BEGIN:   CLAUDE */
    /* the same STU Debug block as Update_Loaded_Game(): a --patch scenario is applied when the game starts on Continue too */
#ifdef STU_DEBUG
    if(Validate_All_Neutral_Cities() != ST_TRUE)
    {
        // Generate_Neutral_Cities();
    }
    if(Validate_All_Cities() != ST_TRUE)
    {
        // Generate_Home_Cities();
    }
#endif
    TST_Patch_Game_Data();  /* every build: --patch is inert unless asked for (STU_TST.h) */
/* END:     CLAUDE */

}


// WZD o160p04
/*
main_()
    |-> Update_Loaded_Game2()
Load_Screen()
    |-> Update_Loaded_Game()
*/
void Update_Loaded_Game(void)
{
    int16_t itr = 0;
    int16_t itr_players = 0;
    TRACE_ENTER();
    /* in seg001, not in ovr160 */  // destroy_combat_city = ST_FALSE;
    _current_player_idx = HUMAN_PLAYER_IDX;
    _page_flip_effect = pfe_Default;
    Reset_City_Area_Bitfields();
    Init_Overland();
    Init_Unit_Type_Upkeep_And_Sound();
    Update_Human_City_Areas();
    o142p19_dead_function();
    Do_City_Calculations();
    _unit_stack_count = 0;
    Play_Background_Music();
    Cache_Graphics_Overland();
    Reset_City_Road_Connection_Bitfields();
    Delete_Dead_Units();
    Init_AI_Units_For_Start_Of_Turn();
    /* in seg001, not in ovr160 */  for(itr = 1; itr < NUM_PLAYERS; itr++)
    /* in seg001, not in ovr160 */  {
    /* in seg001, not in ovr160 */      _players[itr].average_unit_cost = 0;
    /* in seg001, not in ovr160 */  }
    Select_Human_Player_Next_Stack();
    if(_difficulty == god_Intro) { magic_set.random_events = ST_FALSE; }
    /*
        BEGIN:  AI CONT / MOVE
    */
    // OGBUG: only clears 100 out of the 140 elements
    for(itr = 0; itr < 100; itr++)
    {
        _ai_move_path_table[itr].src_wx = ST_UNDEFINED;
    }
    _ai_move_path_idx = ST_UNDEFINED;
    /* BEGIN:   CONTX */
    Build_Land_Linked_List();
    Build_Dock_Linked_List(); /* OON XREF; shoreline data never changes */
    for(itr = 0; itr < _num_players; itr++) { _ai_reevaluate_continents_countdown[itr] = 0; }
    /* END:     CONTX */
    /*
        END:  AI CONT / MOVE
    */
    g_timestop_player_num = ST_NONE;
    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {
        if(_players[itr_players].Globals[TIME_STOP] > 0) { g_timestop_player_num = (itr_players + 1); }
    }
    /*
        BEGIN:  STU Debug
    */
#ifdef STU_DEBUG
        // TST_Validate_GameData();
        // if(Validate_All_Lairs() != ST_TRUE)
        // {
        //     Generate_Lairs();
        // }
        if(Validate_All_Neutral_Cities() != ST_TRUE)
        {
            // Generate_Neutral_Cities();
        }
        if(Validate_All_Cities() != ST_TRUE)
        {
            // Generate_Home_Cities();
        }
#endif
        TST_Patch_Game_Data();  /* every build: --patch is inert unless asked for (STU_TST.h) */
    /*
        END:  STU Debug
    */
    /* CLAUDE */  /* GD point 317 -- _ai_reevaluate_continents_countdown at
     * Update_Loaded_Game return (the AI_Evaluate_Continents throttle, initialized
     * at load).  ReMoM stores it as int16_t[]; the OG probe reads uint8_t[] @ 0x8FAA
     * -- the sign/width mismatch is a suspect for the throttle divergence.  Fire once. */
    STU_GD_ONCE("317_Loaded_Game_Update_Countdown", STU_GD_Dump_Csv("317_Loaded_Game_Update_Countdown", "_ai_reevaluate_continents_countdown", _ai_reevaluate_continents_countdown, GD_I16, NUM_PLAYERS));  /* CLAUDE */
    TRACE_EXIT();
}


// WZD o051p01
/*
OON XREF: Update_Loaded_Game()

_main()     |-> Update_Loaded_Game2()          |-> Init_Overland() |-> Pre_Init_Overland()
Load_Screen |-> [WZD ovr160] Update_Loaded_Game() |-> Init_Overland() |-> Pre_Init_Overland()

SEEALSO:  MoM-Init.md
*/
void Init_Overland(void)
{
    int16_t itr_cities = 0;
    int16_t itr_units = 0;

    TRACE_ENTER();


    Pre_Init_Overland();


    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
    {
        _CITIES[itr_cities].bldg_status[NONE] = bs_Replaced;
    }
    
    for(itr_units = 0; itr_units < _units; itr_units++)
    {

        if(_UNITS[itr_units].wp == 2) { _UNITS[itr_units].wp = 0; }

        // if(Square_Has_Passable_Tower(_UNITS[itr_units].wx, _UNITS[itr_units].wy, _UNITS[itr_units].wp) == ST_TRUE)
        /* CLAUDE */  /* not portable as written: C will not pass a third argument to the 2-parameter prototype; see the OGBUG */
        /* OGBUG  Square_Has_Passable_Tower() takes 2 parameters and is passed 3 (asm: push wp / push wy / push wx / call / add sp, 6); the plane is never read */
        if(Square_Has_Passable_Tower(_UNITS[itr_units].wx, _UNITS[itr_units].wy) == ST_TRUE)
        {
            _UNITS[itr_units].in_tower = ST_TRUE;
        }
        else
        {
            _UNITS[itr_units].in_tower = ST_FALSE;
        }

    }

    skill_staff_locked = 0;
    mana_staff_locked = 0;
    research_staff_locked = 0;
    _players[HUMAN_PLAYER_IDX].Nominal_Skill = Player_Base_Casting_Skill(HUMAN_PLAYER_IDX);

    map_window_pixel_x = 0;
    map_window_pixel_y = 0;
    _prev_world_x = 0;
    _prev_world_y = 0;
    _map_x = 0;
    _map_y = 0;

    o062p01_empty_function(_current_player_idx);

    _unit = 0;

    _active_world_x = _FORTRESSES[HUMAN_PLAYER_IDX].wx;
    _active_world_y = _FORTRESSES[HUMAN_PLAYER_IDX].wy;

    _unit_window_start_x = 247;
    _unit_window_start_y = 79;

    _map_plane = _FORTRESSES[HUMAN_PLAYER_IDX].wp;

    Compute_Contacts();

    Allocate_Reduced_Map_2();

    Center_Map(&_map_x, &_map_y, _FORTRESSES[HUMAN_PLAYER_IDX].wx, _FORTRESSES[HUMAN_PLAYER_IDX].wy, _map_plane);

    Set_Unit_Draw_Priority();

    Reset_Stack_Draw_Priority();

    Build_Map_Entities(_map_x, _map_y, _map_plane);

    Cache_Graphics_Overland();

    Next_Idle_Stack(_current_player_idx, &_map_x, &_map_y, &_map_plane);

    o108p02_empty_function();

    All_City_Calculations();

    if(Check_Release_Version() == ST_FALSE)
    {
        Set_Random_Seed(10039);
    }

    TRACE_EXIT();

}

// WZD o051p02
/*
OON XREF: Update_Loaded_Game() |-> Init_Overland()

Update_Loaded_Game()
    |-> Init_Overland()
        |-> Pre_Init_Overland()

SEEALSO:  MoM-Init.md
*/
void Pre_Init_Overland(void)
{
    uint32_t debug_random_seed = 0;
    int16_t itr_cities = 0;
    int16_t itr_players = 0;

    TRACE_ENTER();

    /*
        NOTE  not a bug: the OG re-seeds from the timer on every load (Randomize()),
        so reloading a save does not repeat the same rolls.  
        The fixed seed 1000 is set only when Check_Release_Version() is false, 
        and in ReMoM it never is -- ReMoM_Init_Engine() calls Release_Version().
    */
    /* matches MoO2's pattern (see disassembly comment above) -- honour
       a CLI-provided seed when non-zero, otherwise fall back to the original
       Randomize() behaviour.  This is the minimum-divergence way to make
       --continue runs deterministic when the test harness passes --seed1 / --seed2.
       Pre_Init_Overland is the SECOND reseed point: OG re-Randomize()s here off
       the system clock, producing a value independent of Init_Drivers' seed.
       So prefer _cmd_line_seed2 (--seed2, OG's captured second seed_set) here; fall back
       to _cmd_line_seed (--seed1), then Randomize().  See MOX2.h / OG seed_set #2.
    */
    Randomize();
    debug_random_seed = 1000;
    if(Check_Release_Version() == ST_FALSE) { Set_Random_Seed(debug_random_seed); }
    if(_cmd_line_seed2 != 0)
    {
        Set_Random_Seed((uint32_t)_cmd_line_seed2);
    }
    else if(_cmd_line_seed != 0)
    {
        Set_Random_Seed((uint32_t)_cmd_line_seed);
    }


    all_units_moved = ST_FALSE;
    reset_active_stack = ST_TRUE;
    Reset_Draw_Active_Stack();


    _map_plane = ARCANUS_PLANE;
    // === All_City_Calculations()
    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
    {
        City_Calculation(itr_cities);
    }


    Update_Players_Magic_Power();  /* first set of _players[].Power_Base */
    g_spellbook_last_left_page = 0;
    g_combat_spellbook_left_page = 0;
    g_first_research_page = 0;
    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {
        Update_Research_List(itr_players);
    }

    TRACE_EXIT();

}
