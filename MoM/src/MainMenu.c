
#include "../../ext/stu_compat.h"

#ifdef STU_DEBUG
#include "../../STU/src/STU_DBG.h"
#endif


#include "../../MoX/src/Mouse.h"
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/Video.h"
#include "../../MoX/src/DOS.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_BASE.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/MOX_TYPE.h"

#include "MOM_SCR.h"
#include "Settings.h"
#include "CREDITS.h"
#include "../../MoX/src/Help.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../platform/include/Platform.h"
#include "../../platform/include/Platform_Replay.h"

#include "MainMenu.h"
#include "NewGame.h"  /* main_menu_forced_selection */  /* CLAUDE */
#include "../../STU/src/STU_LOG.h"
#include "../../STU/src/STU_GRAF.h"  /* STU_GRAF_User_DIR -- save-game scan resolves to user-data */



char mainscrn_lbx_file[] = "MAINSCRN";          // MGC  dseg:28A7
char vortex_lbx_file[] = "VORTEX";              // MGC  dseg:28B0
/* CLAUDE */ char str_CONFIG_MOM__MainMenu[] = "CONFIG.MOM";
/* CLAUDE */ char str_SAVE__MainMenu[] = "SAVE";
/* CLAUDE */ char str_GAM__MainMenu[] = ".GAM";
/* CLAUDE */ char str_empty_string__MainMenu[] = "";
/* CLAUDE */ char str_hotkey_C__MainMenu[] = "C";
/* CLAUDE */ char str_hotkey_L__MainMenu[] = "L";
/* CLAUDE */ char str_hotkey_N__MainMenu[] = "N";
/* CLAUDE */ char str_hotkey_H__MainMenu[] = "H";
/* CLAUDE */ char str_hotkey_Q__MainMenu[] = "Q";
/* CLAUDE */ char str_hotkey_ESC__MainMenu[] = "\033";

SAMB_ptr mainmenu_top;
SAMB_ptr mainmenu_bot;
SAMB_ptr mainmenu_c;
SAMB_ptr mainmenu_l;
SAMB_ptr mainmenu_n;
SAMB_ptr mainmenu_h;
SAMB_ptr mainmenu_q;

int16_t _continue_hotkey;
int16_t _load_hotkey;
int16_t _new_hotkey;
int16_t _hof_hotkey;
int16_t _quit_hotkey;
int16_t _esc_hotkey;


int16_t main_menu_screen_loaded = ST_FALSE;



// DNE in WZD
// MGC dseg:64AE
int16_t screen_change;


/*
    BEGIN: Main Menu Screen - Initialized Data
*/

// MGC dseg:205E
struct s_mouse_list mouse_list_mainmenu[1] = {
    {1, 0, 0, 0, 319, 199}
};
// MGC dseg:206A
int16_t main_menu_frame_count = 0;

/*
    END: Main Menu Screen - Initialized Data
*/

/*
    BEGIN: Main Menu Screen - Uninitialized Data
*/
// MGC dseg:52B2 _bdata_start

// MGC dseg:52B2 g_temp_string2 dw 0
// MGC dseg:52B4 g_temp_string1 dw 0
// MGC dseg:52B6
int16_t _load_button;
// MGC dseg:52B8 _background_seg dw 0
// MGC dseg:52BA gsa_VORTEX_3_MenuQuitToDOS dw 0
// MGC dseg:52BC
int16_t _hof_button;
// MGC dseg:52BE gsa_VORTEX_2_MenuHallOfFame dw 0
// MGC dseg:52C0
int16_t _quit_button;
// MGC dseg:52C2 gsa_VORTEX_5_MenuLoadGame dw 0
// MGC dseg:52C4
int16_t current_menu_screen;
// MGC dseg:52C6
// MGC dseg:52C6 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00+wizard_portrait_segs dw 14 dup(    0)   ; array of 14 single-loaded images
// MGC dseg:52E2 IMG_NewG_BtnBorder@ dw 0
// MGC dseg:52E4
int16_t load_flag;
// MGC dseg:52E6 NEWG_HaveLastProfile dw 0
// MGC dseg:52E8 sa_MAINSCRN_000 dw 0
// MGC dseg:52EA
int16_t _new_button;
// MGC dseg:52EC gsa_VORTEX_4_MenuNewGame dw 0
// MGC dseg:52EE
int16_t _continue_button;
// MGC dseg:52F0 gsa_VORTEX_1_MenuContinue dw 0
// MGC dseg:52F2
int16_t cont_flag;
// MGC dseg:52F4 sa_MAINSCRN_005 dw 0
// MGC dseg:52F6 NEWG_Screen0_Frame dw 0
// MGC dseg:52F8 _load_inactive_seg dw 0
// MGC dseg:52FA NEWG_LastRetorts@ dw 0
// MGC dseg:52FC g_GUI_MainScreenJump dw 0
// MGC dseg:52FE
/* WIZARDS.EXE has its own copy, save_game_count__ovr160 in LoadScr.c; ReMoM links both programs into one binary */
int16_t save_game_count;
// MGC dseg:5300
/* WIZARDS.EXE has its own copy, save_game_slots__ovr160 in LoadScr.c; ReMoM links both programs into one binary */
int16_t save_game_slots[8];

/*
    END: Main Menu Screen - Uninitialized Data
*/


// MGC s001p03
void Main_Menu_Screen_Control(void)
{
    char Read_Buffer[LEN_DESCRIPTION];
    // file
    int16_t quit_flag;
    int16_t main_menu_selection;
    
    // if(DIR("CONFIG.MOM", Read_Buffer) == ST_FAILURE)  // offset CONFIG_MOM  MGC dseg:27FF CONFIG_MOM db 'CONFIG.MOM',0
    /* CLAUDE */ if(DIR(str_CONFIG_MOM__MainMenu, Read_Buffer) == ST_FAILURE)
    {
        // dseg:280A cnst_ConfigErr db 'Run INSTALL to configure MASTER OF MAGIC.',0Ah,0Ah,0
        // Exit_With_Message(cnst_ConfigErr);
    }               

    // file = stu_fopen_ci(CONFIG_MOM, "RB");
    // fread(&config_mom, 18, 1, file);
    // fclose(file);

    quit_flag = ST_FALSE;

    // screen_change = ST_TRUE;
    // g_GUI_MainScreenJump = ST_UNDEFINED;
    // Set_Global_Escape();

    while(quit_flag == ST_FALSE)
    {
        // VGA_SetOutlineColor()
        // Deactivate_Help_List();
        main_menu_selection = Main_Menu_Screen();
        // Deactivate_Help_List();
        // screen_change = ST_FALSE;

/*
switch(current_screen)
0 case scr_Continue
1 case scr_LoadGame
2 case scr_NewGame
3 case scr_QuitToDos
4 case scr_HallOfFame
*/
        switch(main_menu_selection)
        {
            case 0:
            {
                // Stop_Music();
                // j_Run_Game_Program(8);
            } break;
            case 1:
            {
                // j_GAME_LoadSaveScreen();
            } break; 
            case 2:
            {
                // j_GAME_New_Create();
            } break;
            case 3:
            {
                quit_flag = ST_TRUE;
            } break;
            case 4:
            {
                // j_GAME_Hall_of_Fame();
                // j_Init_Credits();
            } break;
        }
        // IDK_previous_screen = ST_UNDEFINED;
    }

    // MGC dseg:2880 cnst_QUIT_Message db 'Thank you for playing Master of Magic!',0
    // Exit_With_Message(cnst_QUIT_Message);

}


// ~== MGC s001p04  Load_Magic_Pictures()
/* HACK */  void Main_Menu_Load_Pictures(void)
/* HACK */  {
/* HACK */  
/* HACK */      mainmenu_top = Farload(mainscrn_lbx_file, 0);
/* HACK */      mainmenu_bot = Farload(mainscrn_lbx_file, 5);
/* HACK */      mainmenu_c   = Farload(vortex_lbx_file, 1);
/* HACK */      mainmenu_h   = Farload(vortex_lbx_file, 2);
/* HACK */      mainmenu_q   = Farload(vortex_lbx_file, 3);
/* HACK */      mainmenu_n   = Farload(vortex_lbx_file, 4);
/* HACK */      mainmenu_l   = Farload(vortex_lbx_file, 5);
/* HACK */  
/* HACK */  }


// MGC ⊆ s001p05 Main_Menu_Screen()
void Main_Menu_Add_Fields(void)
{

    Clear_Fields();

    // _continue_button = Add_Hidden_Field(108, (138 + (12 * 0)), 211, (149 + (12 * 0)), 0, -1);
    // _load_button = Add_Hidden_Field(108, 150, 211, 161, 0, -1);
    // _new_button = Add_Hidden_Field(108, 162, 211, 173, 0, -1);
    // _hof_button = Add_Hidden_Field(108, 174, 211, 185, 0, -1);
    // _quit_button = Add_Hidden_Field(108, 186, 211, 199, 0, -1);

    /* BEGIN:   CLAUDE */
    // _continue_hotkey = Add_Hot_Key("C");
    // _load_hotkey = Add_Hot_Key("L");
    // _new_hotkey = Add_Hot_Key("N");
    // _hof_hotkey = Add_Hot_Key("H");
    // _quit_hotkey = Add_Hot_Key("Q");
    // _esc_hotkey = Add_Hot_Key("\x1B");
    _continue_hotkey = Add_Hot_Key(str_hotkey_C__MainMenu);
    _load_hotkey = Add_Hot_Key(str_hotkey_L__MainMenu);
    _new_hotkey = Add_Hot_Key(str_hotkey_N__MainMenu);
    _hof_hotkey = Add_Hot_Key(str_hotkey_H__MainMenu);
    _quit_hotkey = Add_Hot_Key(str_hotkey_Q__MainMenu);
    _esc_hotkey = Add_Hot_Key(str_hotkey_ESC__MainMenu);
    /* END:     CLAUDE */

}


// MGC s001p05
/*

    ¿ Oddities ?
        no call to Clear_Help()
        does not set input_field_idx to false/none
        DI is leave_screen_flag
        SI is input_field_idx
    
    Alterations:
        move adding button and hotkey fields to Main_Menu_Add_Fields()
            includes move the hotkey index variables out of Main_Menu_Screen()
            includes moving the call to Clear_Fields()
        move save game check loop to Check_For_Saved_Games()
        ? need to set current_screen here instead of passing a menu selection back to Screen_Control() ?
            ? add that code here or wrap this in another function ~ Main_Menu_Screen_Control() ?
            HACK:'d in current_screen

*/
int16_t Main_Menu_Screen(void)
{
    char Found_File_Name[LEN_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char Conversion_String[LEN_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char File_Name[LEN_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t first_draw_done_flag = 0;
    int16_t menu_shift = 0;
    int16_t itr_saves__retval = 0;
    int16_t leave_screen_flag = 0;
    int16_t input_field_idx = 0;
    int16_t mouse_x = 0;
    int16_t mouse_y = 0;
    
#ifdef STU_DEBUG  /* CLAUDE */  /* debug hot-keys, compiled out of Release */
    int16_t hotkey_idx_Z = 0;  // debug_hotkey
    int16_t hotkey_idx_T = 0;  // test_hotkey
#endif

#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu MENU loading pictures\n", (unsigned long long)Platform_Get_Millies());
#endif
    /* HACK */  if(!main_menu_screen_loaded)
    /* HACK */  {
    /* HACK */      Main_Menu_Load_Pictures();
    /* HACK */      main_menu_screen_loaded = ST_TRUE;
    /* HACK */  }
#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu MENU pictures loaded\n", (unsigned long long)Platform_Get_Millies());
#endif

    if(main_menu_forced_selection != ST_UNDEFINED)
    {
        itr_saves__retval = main_menu_forced_selection;
        main_menu_forced_selection = ST_UNDEFINED;
        /* HACK */ if(itr_saves__retval == 1) { current_menu_screen = 1; current_screen = scr_Load_Screen; }  /* ReMoM's menu picks the next screen itself; only Mainmenu_Load_Screen() sets a forced selection, and it is Load */
        return itr_saves__retval;
    }

    first_draw_done_flag = ST_FALSE;
    cont_flag = ST_FALSE;
    load_flag = ST_FALSE;
    main_menu_frame_count = 0;

    leave_screen_flag = ST_FALSE;

    screen_change = ST_TRUE;

    if(screen_change == ST_FALSE)
    {

        Fade_Out();

    }

    CLS();
    Set_Page_On();
    CLS();
    Set_Page_Off();

#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu MENU loading palette+settings\n", (unsigned long long)Platform_Get_Millies());
#endif
    Load_Palette(2, -1, 0); // ARCANUS - Magic Castle View

    Load_Game_Settings();
#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu MENU palette+settings loaded\n", (unsigned long long)Platform_Get_Millies());
#endif

    _help_entries[0].help_idx = ST_UNDEFINED;
    _help_entries[1].help_idx = ST_UNDEFINED;
    _help_entries[2].help_idx = ST_UNDEFINED;
    _help_entries[3].help_idx = ST_UNDEFINED;
    _help_entries[4].help_idx = ST_UNDEFINED;
    
    // ~ MoO2 Check_For_Saved_Games_()
    save_game_count = 0;
    for(itr_saves__retval = 1; itr_saves__retval < 10; itr_saves__retval++)
    {
        // stu_strcpy(File_Name, "SAVE");
        /* CLAUDE */ stu_strcpy(File_Name, str_SAVE__MainMenu);
#pragma warning(suppress : 4996)
        stu_itoa(itr_saves__retval, Conversion_String, 10);
        stu_strcat(File_Name, Conversion_String);
        // stu_strcat(File_Name, ".GAM");
        /* CLAUDE */ stu_strcat(File_Name, str_GAM__MainMenu);
        if(STU_GRAF_User_DIR(File_Name, Found_File_Name) != ST_FAILURE)  /* CLAUDE */  /* save-scan -> user-data */
        {
            if(itr_saves__retval < 9)
            {
                // ; save_gam[array idx] = file slot idx
                save_game_slots[save_game_count] = itr_saves__retval;
                save_game_count++;
            }
            else
            {
                cont_flag = ST_TRUE;
            }
        }
        else
        {
            save_game_slots[save_game_count] = ST_UNDEFINED;
        }

    }
    if(save_game_count > 0) { load_flag = ST_TRUE; }

    // TODO  with the ReMoM fronted-end, tidy this code up by adding a Main_Menu_Add_Fields();
    Clear_Fields();
    menu_shift = 0;
    if(load_flag == ST_FALSE)
    {
        _load_button = INVALID_FIELD;
        menu_shift = 1;
    }
    else
    {
        // _load_button = Add_Hidden_Field(108, 150, 211, 161, "", ST_UNDEFINED);
        /* CLAUDE */ _load_button = Add_Hidden_Field(108, 150, 211, 161, str_empty_string__MainMenu, ST_UNDEFINED);
        _help_entries[0].help_idx = HLP_LOAD;
        _help_entries[0].x1 = 108;
        _help_entries[0].y1 = 148;
        _help_entries[0].x2 = 211;
        _help_entries[0].y2 = 162;
    }

    if(cont_flag == ST_FALSE)
    {
        _continue_button = INVALID_FIELD;
    }
    else
    {
        // _continue_button = Add_Hidden_Field(108, (138 + (12 * menu_shift)), 211, (149 + (12 * menu_shift)), "", ST_UNDEFINED);
        /* CLAUDE */ _continue_button = Add_Hidden_Field(108, (138 + (12 * menu_shift)), 211, (149 + (12 * menu_shift)), str_empty_string__MainMenu, ST_UNDEFINED);
        _help_entries[1].help_idx = HLP_CONTINUE;
        _help_entries[1].x1 = 108;
        _help_entries[1].y1 = (138 + (12 * menu_shift));
        _help_entries[1].x2 = 211;
        _help_entries[1].y2 = (149 + (12 * menu_shift));
    }

    // _new_button = Add_Hidden_Field(108, 162, 211, 173, "", ST_UNDEFINED);
    /* CLAUDE */ _new_button = Add_Hidden_Field(108, 162, 211, 173, str_empty_string__MainMenu, ST_UNDEFINED);
    _help_entries[2].help_idx = HLP_NEW_GAME;
    _help_entries[2].x1 = 108;
    _help_entries[2].y1 = 162;
    _help_entries[2].x2 = 211;
    _help_entries[2].y2 = 173;

    // _hof_button = Add_Hidden_Field(108, 174, 211, 185, "", ST_UNDEFINED);
    /* CLAUDE */ _hof_button = Add_Hidden_Field(108, 174, 211, 185, str_empty_string__MainMenu, ST_UNDEFINED);
    _help_entries[3].help_idx = HLP_HALL_OF_FAME;
    _help_entries[3].x1 = 108;
    _help_entries[3].y1 = 174;
    _help_entries[3].x2 = 211;
    _help_entries[3].y2 = 185;

    // _quit_button = Add_Hidden_Field(108, 186, 211, 199, "", ST_UNDEFINED);
    /* CLAUDE */ _quit_button = Add_Hidden_Field(108, 186, 211, 199, str_empty_string__MainMenu, ST_UNDEFINED);
    _help_entries[4].help_idx = HLP_QUIT_TO_DOS;
    _help_entries[4].x1 = 108;
    _help_entries[4].y1 = 186;
    _help_entries[4].x2 = 211;
    _help_entries[4].y2 = 199;

    /* BEGIN:   CLAUDE */
    // if(cont_flag == ST_FALSE)
    //     _continue_hotkey = INVALID_FIELD;
    // else
    //     _continue_hotkey = Add_Hot_Key("C");
    // if(load_flag == ST_FALSE)
    //     _load_hotkey = INVALID_FIELD;
    // else
    //     _load_hotkey = Add_Hot_Key("L");
    // _new_hotkey = Add_Hot_Key("N");
    // _hof_hotkey = Add_Hot_Key("H");
    // _quit_hotkey = Add_Hot_Key("Q");
    // _esc_hotkey = Add_Hot_Key("\x1B"); // ? '\1B' = 322?
    if(cont_flag == ST_FALSE) { _continue_hotkey = INVALID_FIELD; }
    else { _continue_hotkey = Add_Hot_Key(str_hotkey_C__MainMenu); }
    if(load_flag == ST_FALSE) { _load_hotkey = INVALID_FIELD; }
    else { _load_hotkey = Add_Hot_Key(str_hotkey_L__MainMenu); }
    _new_hotkey = Add_Hot_Key(str_hotkey_N__MainMenu);
    _hof_hotkey = Add_Hot_Key(str_hotkey_H__MainMenu);
    _quit_hotkey = Add_Hot_Key(str_hotkey_Q__MainMenu);
    _esc_hotkey = Add_Hot_Key(str_hotkey_ESC__MainMenu);
    /* END:     CLAUDE */

#ifdef STU_DEBUG  /* CLAUDE */  /* debug hot-keys, compiled out of Release */
    hotkey_idx_Z = Add_Hot_Key("Z");  // debug_hotkey  ...  Derp. 'D' is already used for the "Done" button.
    hotkey_idx_T = Add_Hot_Key("T");  // test_hotkey
#endif

    Set_Mouse_List(1, mouse_list_mainmenu);

    Save_Mouse_On_Page(Pointer_X(), Pointer_Y());

    Move_Pointer_To_Field(_new_button);

    // ¿ being here breaks the animation frame cycling ?
    // FLIC_ResetFrame(mainmenu_top);
    
    current_menu_screen = ST_UNDEFINED;

    Assign_Auto_Function(Draw_Main_Menu_Screen, 2);

    Set_Help_List(_help_entries, 5);
    
    Set_Input_Delay(4);

    /* CLAUDE */  Platform_Demo_Reset_Idle_Timer();

#ifdef MOUSE_DEBUG
    MOUSE_LOG("SCR t=%llu MENU entering loop\n", (unsigned long long)Platform_Get_Millies());
#endif
    
    while(leave_screen_flag == ST_FALSE)
    {

        Mark_Time();

        /* CLAUDE */  /* Demo mode — if idle too long, start demo replay. */
        /* CLAUDE */  /* 30 seconds = 30000 ms.  When demo ends or is cancelled, */
        /* CLAUDE */  /* the replay system returns to live input and we reset the timer. */
        if(!Platform_Replay_Active() && Platform_Demo_Idle_Expired(30000))
        {
            if(Platform_Demo_Start() == 0) { LOG_INFO(LOG_CAT_MAINMENU, "DEMO: auto-started after idle timeout"); }
            Platform_Demo_Reset_Idle_Timer();
        }

        input_field_idx = Get_Input();

#ifdef STU_DEBUG
        if(input_field_idx != ST_FALSE)
        {
            LOG_TRACE(LOG_CAT_GENERAL, "[MENU] Get_Input() returned field=%d", input_field_idx);
            LOG_DEBUG(LOG_CAT_GENERAL, "[MENU] Get_Input() returned field=%d", input_field_idx);
        }
#endif

        /* CLAUDE */  /* Any real input resets the demo idle timer. */
        if(input_field_idx != ST_FALSE) { Platform_Demo_Reset_Idle_Timer(); }

#ifdef MOUSE_DEBUG
        if(input_field_idx != ST_FALSE)
        {
            const char *field_name = "unknown";
            if((input_field_idx == _continue_hotkey) || (input_field_idx == _continue_button)) field_name = "Continue";
            else if((input_field_idx == _load_hotkey) || (input_field_idx == _load_button)) field_name = "Load";
            else if((input_field_idx == _new_hotkey) || (input_field_idx == _new_button)) field_name = "New";
            else if((input_field_idx == _quit_hotkey) || (input_field_idx == _quit_button) || (input_field_idx == _esc_hotkey)) field_name = "Quit";
            else if((input_field_idx == _hof_hotkey) || (input_field_idx == _hof_button)) field_name = "HoF";
            MOUSE_LOG("SCR t=%llu MENU field=%d name=%s\n", (unsigned long long)Platform_Get_Millies(), input_field_idx, field_name);
        }
#endif

        // HACK?  NOTE(JimBalcomb,20250713): I don't recall this arrangement ... Need to quit if they close the platform window?
        if(quit_game_flag == ST_TRUE)
        {
            current_screen = scr_Quit_To_DOS;
            leave_screen_flag = ST_TRUE;
            current_menu_screen = 3;  // Quit To DOS
        }
        else
        {
            if(input_field_idx != ST_FALSE) { leave_screen_flag = ST_TRUE; }

            if((input_field_idx == _continue_hotkey) || (input_field_idx == _continue_button))
            {
                leave_screen_flag = ST_TRUE;
                current_menu_screen = 0;
                /* HACK */  current_screen = scr_Continue;
            }
            if((input_field_idx == _load_hotkey) || (input_field_idx == _load_button))
            {
                leave_screen_flag = ST_TRUE;
                current_menu_screen = 1;
                /* HACK */  current_screen = scr_Load_Screen;
            }
            if((input_field_idx == _new_hotkey) || (input_field_idx == _new_button))
            {
                leave_screen_flag = ST_TRUE;
                current_menu_screen = 2;
                /* HACK */  current_screen = scr_New_Game_Screen;
            }
            if((input_field_idx == _quit_hotkey) || (input_field_idx == _quit_button) || (input_field_idx == _esc_hotkey))
            {
                LOG_TRACE(LOG_CAT_GENERAL, "[MENU] Quit hit: field=%d _quit_hotkey=%d _quit_button=%d _esc_hotkey=%d", input_field_idx, _quit_hotkey, _quit_button, _esc_hotkey);
                LOG_DEBUG(LOG_CAT_GENERAL, "[MENU] Quit hit: field=%d _quit_hotkey=%d _quit_button=%d _esc_hotkey=%d", input_field_idx, _quit_hotkey, _quit_button, _esc_hotkey);
                leave_screen_flag = ST_TRUE;
                current_menu_screen = 3;
                /* HACK */  current_screen = scr_Quit_To_DOS;
            }
            if((input_field_idx == _hof_hotkey) || (input_field_idx == _hof_button))
            {
                leave_screen_flag = ST_TRUE;
                current_menu_screen = 4;
                /* HACK */  current_screen = scr_Hall_Of_Fame_Screen;
            }
        }

        // ST_DEBUG Hot-Keys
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

        }
#endif

        if(current_menu_screen == ST_UNDEFINED) { leave_screen_flag = ST_FALSE; }

        if(leave_screen_flag == ST_FALSE)
        {
#ifdef STU_DEBUG
            if(DBG_debug_flag)
            {
                Main_Menu_Screen_Draw_Debug();
            }
            else
#endif
            {
                Draw_Main_Menu_Screen();
            }
            Toggle_Pages();

            // do a full draw - initial or on-change
            if((screen_change != ST_FALSE) || (first_draw_done_flag == ST_FALSE))
            {
                Fade_In();
                Copy_On_To_Off();
                first_draw_done_flag = ST_TRUE;
                screen_change = ST_FALSE;
            }
            Release_Time(2);
        }

    }  /* while(leave_screen_flag == ST_FALSE) */

    Deactivate_Auto_Function();
    Deactivate_Help_List();

    return current_menu_screen;

}


// MGC s001p06
void Draw_Main_Menu_Screen(void)
{
    int16_t logo_frame_idx = 0;
    int16_t itr_logo = 0;
    uint16_t menu_x_start = 0;
    uint16_t menu_y_start = 0;
    uint8_t menu_shift = 0;
    int16_t scanned_field = 0;

    menu_x_start = 123;
    menu_y_start = 141;

    scanned_field = Scan_Input();

    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);

    /*
        draw the main menu logo, with animation, and the rest of the screen background
    */
    logo_frame_idx = Get_Animation_Frame(mainmenu_top);
    Set_Animation_Frame(mainmenu_top, 0);
    for(itr_logo = 0; itr_logo <= logo_frame_idx; itr_logo++)
    {
        Draw(0, 0, mainmenu_top);
    }
    Draw(0, 41, mainmenu_bot);


    if(screen_change == ST_FALSE) { Draw_Credits(); }


    /*
        Draw Buttons
            NOTE: uses VORTEX, not MAINSCRN
    */
    menu_shift = 0;

    if(load_flag != ST_FALSE)
    {
        if(scanned_field == _load_button)
            Reset_Animation_Frame(mainmenu_l);
        else
            Set_Animation_Frame(mainmenu_l, 1);
        Draw(menu_x_start, (menu_y_start + 12), mainmenu_l);
    }
    else
    {
        menu_shift = 1;
    }

    if(cont_flag != ST_FALSE)
    {
        if(scanned_field == _continue_button )
            Reset_Animation_Frame(mainmenu_c);
        else
            Set_Animation_Frame(mainmenu_c, 1);
        Draw(menu_x_start, (menu_y_start + (12 * menu_shift)), mainmenu_c);
    }

    if(scanned_field == _new_button)
        Reset_Animation_Frame(mainmenu_n);
    else
        Set_Animation_Frame(mainmenu_n, 1);
    Draw(menu_x_start, (menu_y_start + 24), mainmenu_n);

    if(scanned_field == _hof_button)
        Reset_Animation_Frame(mainmenu_h);
    else
        Set_Animation_Frame(mainmenu_h, 1);
    Draw(menu_x_start, (menu_y_start + 36), mainmenu_h);

    if(scanned_field == _quit_button)
        Reset_Animation_Frame(mainmenu_q);
    else
        Set_Animation_Frame(mainmenu_q, 1);
    Draw(menu_x_start, (menu_y_start + 48), mainmenu_q);

    main_menu_frame_count = ((main_menu_frame_count + 1) % 20);

}


/*
NOTE(JimBalcomb,20250302): added per a request from Blake, but can't won't work ... EMM_Open_Handles, str_Initializing_Roland_drivers ... already deing in win_Mom, MoM_Data
*/
#ifdef STU_DEBUG  /* CLAUDE */  /* debug draw, only reached from the Debug-only Z hot-key */
void Main_Menu_Screen_Draw_Debug()
{
    int16_t logo_frame_idx = 0;
    int16_t itr_logo = 0;
    uint16_t menu_x_start = 0;
    uint16_t menu_y_start = 0;
    uint8_t menu_shift = 0;
    int16_t scanned_field = 0;

    menu_x_start = 123;
    menu_y_start = 141;

    scanned_field = Scan_Input();

    Set_Page_Off();
    Fill(0, 0, 319, 199, ST_BLACK);

    /*
        draw the main menu logo, with animation, and the rest of the screen background
    */
    logo_frame_idx = Get_Animation_Frame(mainmenu_top);
    Set_Animation_Frame(mainmenu_top, 0);
    for(itr_logo = 0; itr_logo <= logo_frame_idx; itr_logo++)
    {
        Draw(0, 0, mainmenu_top);
    }
    Draw(0, 41, mainmenu_bot);

    if(screen_change == ST_FALSE) { /* Draw_Credits() */ }

    /*
        Draw Buttons
            NOTE: uses VORTEX, not MAINSCRN
    */
//     menu_shift = 0;
// 
//     
//     
//     if(load_flag != ST_FALSE)
//     {
//         if(scanned_field == _load_button)
//             Reset_Animation_Frame(mainmenu_l);
//         else
//             FLIC_Set_CurrentFrame(mainmenu_l, 1);
//         Draw(menu_x_start, (menu_y_start + 12), mainmenu_l);
//     }
//     else
//     {
//         menu_shift = 1;
//     }
// 
//     if(cont_flag != ST_FALSE)
//     {
//         if(scanned_field == _continue_button )
//             Reset_Animation_Frame(mainmenu_c);
//         else
//             FLIC_Set_CurrentFrame(mainmenu_c, 1);
//         Draw(menu_x_start, (menu_y_start + (12 * menu_shift)), mainmenu_c);
//     }
// 
//     if(scanned_field == _new_button)
//         Reset_Animation_Frame(mainmenu_n);
//     else
//         FLIC_Set_CurrentFrame(mainmenu_n, 1);
//     Draw(menu_x_start, (menu_y_start + 24), mainmenu_n);
// 
//     if(scanned_field == _hof_button)
//         Reset_Animation_Frame(mainmenu_h);
//     else
//         FLIC_Set_CurrentFrame(mainmenu_h, 1);
//     Draw(menu_x_start, (menu_y_start + 36), mainmenu_h);
// 
//     if(scanned_field == _quit_button)
//         Reset_Animation_Frame(mainmenu_q);
//     else
//         FLIC_Set_CurrentFrame(mainmenu_q, 1);
//     Draw(menu_x_start, (menu_y_start + 48), mainmenu_q);
// 
//     // TODO  IDK_frame_count = ((IDK_frame_count + 1) % 20);
//     /* CLAUDE */  /* (debug copy) ported in Draw_Main_Menu_Screen() */
// 
}
#endif
