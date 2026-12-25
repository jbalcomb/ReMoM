/*
    Unit Statistics Window
    
    WIZARDS.EXE
        ovr072
*/

#include "../../STU/src/STU_DBG.h"

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/Video.h"
#include "../../MoX/src/paragrph.h"

#include "CITYCALC.h"
#include "Combat.h"
#include "COMBINIT.h"
#include "LOADER.h"
#include "Terrain.h"
#include "UNITSTK.h"
#include "UNITTYPE.h"
#include "CityScr.h"
#include "Lair.h"
#include "MainScr.h"
#include "MainScr_Maps.h"
#include "UnitView.h"
#include "City_ovr55.h"
#include "ItemView.h"
#include "RACETYPE.h"
#include "WZD_o059.h"

#include <stdlib.h>
#include <string.h>

#include "../../ext/stu_compat.h"

#include "UnitStat.h"



/*
    Product Screen
    used for Thing_View(); view_type == 0, thing_idx < 100, thing_type == 0
*/
extern char * building_description;
void Build_Allowed_Buildings_List(int16_t bldg_idx, int16_t * allows_list_count, int16_t allows_list[]);



// WZD dseg:33B8 01 00 20 00 40 00 04 00 02 00 08 00             MoveFlag_Array dw M_Cavalry, M_Forester, M_Mntnr, M_Swimming, M_Sailing, M_Flying
// WZD dseg:33B8                                                                                         ; DATA XREF: Stack_Movement_Modes+10vo

// WZD dseg:33C4
char portrait_lbx_file[] = "PORTRAIT";

// WZD dseg:33CC
char cnst_ZeroString_10[] = "";

// WZD dseg:33CD
char cnst_Ok_BtnMsg_2[] = "Ok";

// WZD dseg:33D0
char cnst_HOTKEY_O_6[] = "O";

// WZD dseg:33D2
char cnst_Dismiss_BtnMsg[] = "Dismiss";

// WZD dseg:33DA
char cnst_HOTKEY_D_4[] = "D";

// WZD dseg:33DC
char cnst_HOTKEY_Esc6[] = "\x1B";

// WZD dseg:33DE
char cnst_HOTKEY_X_4[] = "X";

// WZD dseg:33E0
char cnst_Disband_Msg1[] = "Do you wish to disband the unit of \x02";
// WZD dseg:3405
char cnst_Disband_Msg2[] = "\x01?";
// WZD dseg:3408
char cnst_Dismiss_Msg[] = "Do you wish to dismiss \x02";
/* CLAUDE */ char cnst_Cost__UnitStat[] = "Cost";
/* CLAUDE */ char cnst_lparen__UnitStat[] = "(";
/* CLAUDE */ char cnst_rparen__UnitStat[] = ")";
/* CLAUDE */ char cnst_The__UnitStat[] = "The";
/* CLAUDE */ char cnst_Moves__UnitStat[] = "Moves";
/* CLAUDE */ char cnst_Heads__UnitStat[] = "Heads";
/* CLAUDE */ char cnst_Damage__UnitStat[] = "Damage";
/* CLAUDE */ char cnst_Upkeep__UnitStat[] = "Upkeep";
/* CLAUDE */ char cnst_Melee__UnitStat[] = "Melee";
/* CLAUDE */ char cnst_Range__UnitStat[] = "Range";
/* CLAUDE */ char cnst_Armor__UnitStat[] = "Armor";
/* CLAUDE */ char cnst_Resist__UnitStat[] = "Resist";
/* CLAUDE */ char cnst_Hits__UnitStat[] = "Hits";
/* CLAUDE */ char cnst_Maintenance__UnitStat[] = "Maintenance";
/* CLAUDE */ char cnst_Allows__UnitStat[] = "Allows";
/* CLAUDE */ char cnst_dot__UnitStat[] = ".";
/* CLAUDE */ char cnst_HOTKEY_U__UnitStat[] = "U";

// WZD dseg:3421 43 6F 73 74 00                                  cnst_Cost db 'Cost',0                   ; DATA XREF: Unit_Statistics_Popup_Draw+190vo
// WZD dseg:3426 28 00                                           str_PAREN_OPEN db '(',0              ; DATA XREF: Unit_Statistics_Popup_Draw+1C6vo
// WZD dseg:3428 29 00                                           str_PAREN_CLOSE db ')',0              ; DATA XREF: Unit_Statistics_Popup_Draw+202vo
// WZD dseg:342A 54 68 65 00                                     cnst_The db 'The',0                     ; DATA XREF: Unit_Statistics_Popup_Draw+32Cvo
// WZD dseg:342E 4D 6F 76 65 73 00                               cnst_Moves_2 db 'Moves',0               ; DATA XREF: Unit_Statistics_Popup_Draw:loc_5F1CCvo
// WZD dseg:342E                                                                                         ; could use dseg:6204
// WZD dseg:3434 48 65 61 64 73 00                               cnst_Heads db 'Heads',0                 ; DATA XREF: Unit_Statistics_Popup_Draw+5FEvo
// WZD dseg:343A 44 61 6D 61 67 65 00                            cnst_Damage db 'Damage',0               ; DATA XREF: Unit_Statistics_Popup_Draw:loc_5F2BAvo
// WZD dseg:343A                                                                                         ; could use dseg:4259
// WZD dseg:3441 55 70 6B 65 65 70 00                            cnst_Upkeep_2 db 'Upkeep',0             ; DATA XREF: Unit_Statistics_Popup_Draw:loc_5F304vo
// WZD dseg:3448 4D 65 6C 65 65 00                               cnst_Melee db 'Melee',0                 ; DATA XREF: Unit_Statistics_Popup_Draw+72Bvo
// WZD dseg:344E 52 61 6E 67 65 00                               cnst_Range db 'Range',0                 ; DATA XREF: Unit_Statistics_Popup_Draw+7A7vo
// WZD dseg:344E                                                                                         ; could use dseg:40c0
// WZD dseg:3454 41 72 6D 6F 72 00                               cnst_Armor db 'Armor',0                 ; DATA XREF: Unit_Statistics_Popup_Draw:loc_5F4C9vo
// WZD dseg:3454                                                                                         ; could use dseg:4363 (or dseg:4425)
// WZD dseg:345A 52 65 73 69 73 74 00                            cnst_Resist db 'Resist',0               ; DATA XREF: Unit_Statistics_Popup_Draw+8BBvo
// WZD dseg:3461 48 69 74 73 00                                  cnst_Hits db 'Hits',0                   ; DATA XREF: Unit_Statistics_Popup_Draw+916vo
// WZD dseg:3466 4D 61 69 6E 74 65 6E 61 6E 63 65 00             cnst_Maintenance db 'Maintenance',0     ; DATA XREF: Unit_Statistics_Popup_Draw:loc_5F764vo
// WZD dseg:3466                                                                                         ; could use dseg:2d3c
// WZD dseg:3472 41 6C 6C 6F 77 73 00                            cnst_Allows db 'Allows',0               ; DATA XREF: Unit_Statistics_Popup_Draw+C3Bvo
// WZD dseg:3479 2E 00                                           cnst_Dot4 db '.',0                      ; DATA XREF: Unit_Statistics_Popup_Draw+D4Fvo
// WZD dseg:3479                                                                                         ; should use dseg:2b31
// WZD dseg:347B 55 00                                           cnst_HOTKEY_U_4 db 'U',0                ; DATA XREF: USW_CreateScrollBtns+22vo
// WZD dseg:347B                                                                                         ; should use dseg:2e28
// WZD dseg:347D 00                                              db    0

// WZD dseg:347E                                                 ?
// WZD dseg:347E                                                     BEGIN: DIPLOMAC || Magic Screen - Initialized Data
// WZD dseg:347E                                                 ?
// WZD dseg:347E
// WZD dseg:347E 01 00                                           GAME_AlchemyDir dw 1                    ; DATA XREF: GAME_AlchemyWindow+19Dvr ...



// WZD dseg:C176                                                 ¿ BEGIN:  ovr072  Unit View ?

// dseg:C176
/*
{F,T} 'Unit View' was called from Combat
*/
int16_t uv_combat;

// dseg:C178
/*
{F,T} Viewed Unit is Hero Unit
*/
int16_t uv_hero;

// dseg:C17A
/*
{F,T} ¿ fill background for Unit Figure / Hero Portrait ?
*/
int16_t uv_fill_base;

// dseg:C17C
// XREFs: Load_Unit_Figure()  Draw_Unit_Figure()
SAMB_ptr unit_figure_seg;  // loaded into screen_seg

// dseg:C17E
int16_t unitview_dn_button;

// dseg:C180
int16_t unitview_up_button;

// dseg:C182
int16_t unitview_dismiss_button;

// dseg:C184
int16_t unitview_ok_button;

// dseg:C186
int16_t unitview_full_screen;

// dseg:C188
int16_t unitview_button_box;

// dseg:C18A
int16_t unitview_window;

// dseg:C18C
int16_t uv_specials_list_index;

// dseg:C18E
/*
{F,T} more than one page of specials - add up/dn buttons, etc.  (>8 or hero & >4)
*/
int16_t uv_multipage;

// dseg:C190
int16_t uv_specials_list_count;

// dseg:C192
struct s_UV_List * uv_specials_list_array;

// dseg:C194
int32_t uv_specials_fields_ability_flags[8];

// dseg:C1B4
int16_t uv_item_desc_fields[3];

// dseg:C1BA
int16_t uv_item_icon_fields[3];

// dseg:C1C0
int16_t uv_special_desc_fields[8];

// dseg:C1D0
int16_t uv_special_icon_fields[8];

// dseg:C1E0
// ~== m_item_icon_workarea@ for Item Screen
SAMB_ptr UV_item_icon_pict_seg;

// dseg:C1E2
int16_t uv_unit_idx;

// dseg:C1E4
int16_t uv_view_type;  // enum e_VIEW_TYPE

// dseg:C1E6
int16_t UV_y_start;

// dseg:C1E8
int16_t UV_x_start;

// WZD dseg:C1E8                                                 ¿ END:  ovr072  Unit View ?



/*
    WIZARDS.EXE  ovr072
*/

// WZD o072p01
/*
; a wrapper for USW_Display that performs the necessary
; memory management to show the unit statistics window
; in combat before doing it, and swaps back the combat
; graphics afterward
the OGBUGs of the window it shows are in Draw_Unit_Or_Building_Info() (the movement icon, the "Allows" list, item index 0)
*/
/*
every caller (Combat()) passes uvt_Cmbt as view_type; the combat flag (uv_combat) and the graphics cache (Cache_Graphics_Combat()) are set here
*/
void Combat_Unit_Statistics_Popup(int16_t x_start, int16_t y_start, int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t view_type, int16_t unit_idx)
{

    Cache_Graphics_Things();

    Mark_Block(_screen_seg);

    Allocate_Unit_View();

    if(_UNITS[unit_idx].type > ut_Chosen) { Load_Unit_Figure(unit_idx, 0); }
    else { m_hero_portrait_seg = Far_Reload_Next(portrait_lbx_file, _unit_type_table[_UNITS[unit_idx].type].hero_portrait, _screen_seg); }

    uv_combat = ST_TRUE;

    Unit_Statistics_Popup(x_start, y_start, x1, y1, x2, y2, view_type, unit_idx);

    Release_Block(_screen_seg);

    Cache_Graphics_Combat();

}


// WZD o072p02
/*
; a wrapper for USW_Display that swaps in the overland
; graphics, loads the figure or portrait image of the
; unit, and allocates the USW structure memory,
; swapping back the city graphics afterwards
the OGBUGs of the window it shows are in Draw_Unit_Or_Building_Info() (the movement icon, the "Allows" list, item index 0)
*/
/*
XREF: Map_Unit_Statistics_Popup(), its only caller, with uvt_Stat
    Map_Unit_Statistics_Popup() is called by the Main, City, Armies, Item and Outpost screens, e.g. Main_Screen():
        Map_Unit_Statistics_Popup(_unit_stack[itr_stack].unit_idx, target_world_x, target_world_y, (target_world_x + 18), (target_world_y + 18));
            Overland_Unit_Statistics_Popup(31, 6, x1, y1, x2, y2, uvt_Stat, unit_idx);

combat calls Combat_Unit_Statistics_Popup() instead;
the Production Screen calls neither: Draw_Production_Screen2() draws through Draw_Unit_Or_Building_Info() with uvt_Prod
*/
void Overland_Unit_Statistics_Popup(int16_t x_start, int16_t y_start, int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t view_type, int16_t unit_idx)
{
    SAMB_ptr temp_seg = 0;

    Cache_Graphics_Things();

    /* OGBUG: dead store -- temp_seg is never read */
    temp_seg = Allocate_First_Block(_screen_seg, 1);

    Mark_Block(_screen_seg);

    Allocate_Unit_View();

    uv_combat = ST_FALSE;
    
    if(_UNITS[unit_idx].type > ut_Chosen) { Load_Unit_Figure(unit_idx, 0); }
    else { m_hero_portrait_seg = Far_Reload_Next(portrait_lbx_file, _unit_type_table[_UNITS[unit_idx].type].hero_portrait, _screen_seg); }

    Unit_Statistics_Popup(x_start, y_start, x1, y1, x2, y2, view_type, unit_idx);

    Release_Block(_screen_seg);

    Cache_Graphics_Overland();

}

// WZD o072p03
/*
; displays the unit statistics window for the specified
; unit at the selected coordinates, "growing out" of
; the passed rectangle if expanding help is enabled and
; the function is called out of combat
the OGBUGs of the window it shows are in Draw_Unit_Or_Building_Info() (the movement icon, the "Allows" list, item index 0); it has OGBUGs of its own in the body
*/
void Unit_Statistics_Popup(int16_t x_start, int16_t y_start, int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t view_type, int16_t unit_idx)
{
    int16_t hotkey_idx_X = 0;
    int16_t hotkey_idx_ESC = 0;
    int16_t item_idx = 0;
    int16_t screen_changed = 0;
    int16_t shown_specials_count = 0;
    int16_t enable_disenchant = 0;  /* {F,T} allow left-click specials - remove enchantment */
    int16_t scanned_field = 0;
    int16_t input_field_idx = 0;
    int16_t dismissed_unit = 0;  // {F,T} unit was dismissed as a consequence of the enchantment removal
    int16_t leave_screen = 0;
    int16_t itr = 0;

    UV_x_start = x_start;
    UV_y_start = y_start;

    uv_view_type = view_type;

    uv_unit_idx = unit_idx;

    Clear_Fields();

    Deactivate_Auto_Function();
    Assign_Auto_Function(Draw_Unit_Statistics_Popup, 1);

    Deactivate_Help_List();

    Set_Unit_View_Help_List(view_type);

    uv_specials_list_count = 0;

    if((view_type == uvt_Stat) || (view_type == uvt_Cmbt))
    {
        Build_Unit_Specials_List(uv_unit_idx, &uv_specials_list_array[0], &uv_specials_list_count);
    }

    uv_specials_list_index = 0;
    uv_multipage = ST_FALSE;
    uv_hero = ST_FALSE;

    if(_UNITS[uv_unit_idx].Hero_Slot != ST_UNDEFINED) { uv_hero = ST_TRUE; }
    
    if( (uv_hero == ST_TRUE) && (uv_specials_list_count > 4) ) { uv_multipage = ST_TRUE; }

    if(uv_specials_list_count > 8) { uv_multipage = ST_TRUE; }

    enable_disenchant = ST_TRUE;

    if(view_type == uvt_Cmbt) { enable_disenchant = ST_FALSE; }

    Draw_Palette(unitview_large_background_seg);
    Refresh_Palette();
    Set_Palette_Changes(244, 255);
    Update_Glass_Remap_Colors();
    Set_Page_Off();
    Copy_On_To_Off();
    Copy_Off_To_Back();
    /* OGBUG  screen_changed is not set before the loop, so the first pass tests whatever word is on the stack; ReMoM's zero initializer makes it ST_FALSE */
    Set_Input_Delay(4);
    
    uv_fill_base = ST_TRUE;
    Set_Page_Off();
    Draw_Unit_Statistics_Popup();

    if(uv_combat == ST_FALSE)
    {
        Draw_Expanding_Box_Picture(UV_x_start, UV_y_start, (UV_x_start + 217), (UV_y_start + 184), UV_x_start, UV_y_start, (UV_x_start + 282), (UV_y_start + 184), x1, y1, x2, y2, ST_TRUE);
    }

    uv_fill_base = ST_FALSE;

    Set_Specials_List_Help(uv_specials_list_array, uv_specials_list_count, 0);

    leave_screen = ST_FALSE;
    while(leave_screen == ST_FALSE)
    {
        Mark_Time();
        Clear_Fields();

        Add_Specials_List_Fields((UV_x_start + 8), (UV_y_start + 108), uv_specials_list_array, uv_specials_list_count, uv_specials_list_index);

        Set_Font_Style(4, 4, 0, 0);
        Set_Alias_Color(203);

        unitview_ok_button = INVALID_FIELD;
        if(view_type != uvt_Cmbt)
        {
            unitview_ok_button = Add_Button_Field((UV_x_start + 222), (UV_y_start + 162), cnst_Ok_BtnMsg_2, red_button_seg, cnst_HOTKEY_O_6, ST_UNDEFINED);
        }

        unitview_dismiss_button = INVALID_FIELD;
        if(view_type == uvt_Stat)
        {
            unitview_dismiss_button = Add_Button_Field((UV_x_start + 222), (UV_y_start + 143), cnst_Dismiss_BtnMsg, red_button_seg, cnst_HOTKEY_D_4, ST_UNDEFINED);
        }

        unitview_window = Add_Hidden_Field(UV_x_start, UV_y_start, (UV_x_start + 217), (UV_y_start + 184), cnst_ZeroString_10, ST_UNDEFINED);

        unitview_button_box = INVALID_FIELD;
        if(view_type != uvt_Cmbt)
        {
            unitview_button_box = Add_Hidden_Field((UV_x_start + 213), (UV_y_start + 133), (UV_x_start + 280), (UV_y_start + 183), cnst_ZeroString_10, ST_UNDEFINED);
        }

        unitview_full_screen = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, cnst_ZeroString_10, ST_UNDEFINED);

        hotkey_idx_ESC = Add_Hot_Key(cnst_HOTKEY_Esc6);
        hotkey_idx_X = Add_Hot_Key(cnst_HOTKEY_X_4);

        Set_Specials_List_Help(uv_specials_list_array, uv_specials_list_count, 0);

        input_field_idx = Get_Input();

        /* OGBUG: dead store -- scanned_field is never read */
        scanned_field = Scan_Input();

        /* OGBUG  the 'X' hot key is added every pass of the loop but its handler is empty, so pressing X does nothing; also, Add_Specials_Arrow_Fields() gives the down-arrow button cnst_HOTKEY_D_4, the same 'D' hot key as the Dismiss button added above */
        if(input_field_idx == hotkey_idx_X)
        {

        }

        Evaluate_Specials_List_Input(input_field_idx, &shown_specials_count);

        /*
            BEGIN:  Right-Click Items Fields - Icon or Description
        */
        {
            for(itr = 0; itr < NUM_HERO_ITEMS; itr++)
            {
                if((-(uv_item_icon_fields[itr]) == input_field_idx) || (-(uv_item_desc_fields[itr]) == input_field_idx))
                {
                    Play_Left_Click();
                    
                    item_idx = _players[_UNITS[uv_unit_idx].owner_idx].Heroes[_UNITS[uv_unit_idx].Hero_Slot].Items[itr];
                    if(item_idx != ST_UNDEFINED)
                    {
                        Deactivate_Help_List();

                        Item_View_Popup(item_idx, (UV_x_start + 16), (UV_y_start + 116 + ((itr + 1) * 17)));
                        
                        Deactivate_Auto_Function();
                        Assign_Auto_Function(Draw_Unit_Statistics_Popup, 1);
                        Set_Input_Delay(2);
                        screen_changed = ST_TRUE;
                        Release_Block(_screen_seg);
                        Mark_Block(_screen_seg);
                        Allocate_Unit_View();
                        if(_UNITS[uv_unit_idx].type > ut_Chosen)
                        {
                            Load_Unit_Figure(uv_unit_idx, 0);
                        }
                        else
                        {
                            m_hero_portrait_seg = Far_Reload_Next(portrait_lbx_file, _unit_type_table[_UNITS[uv_unit_idx].type].hero_portrait, _screen_seg);
                        }
                        Build_Unit_Specials_List(uv_unit_idx, uv_specials_list_array, &uv_specials_list_count);
                        if(uv_specials_list_index >= uv_specials_list_count) { uv_specials_list_index -= 8; }
                        uv_multipage = ST_FALSE;
                        if((uv_hero == ST_TRUE) && (uv_specials_list_count > 4)) { uv_multipage = ST_TRUE; }
                        if(uv_specials_list_count > 8) { uv_multipage = ST_TRUE; }
                        Set_Unit_View_Help_List(view_type);
                        Set_Specials_List_Help(uv_specials_list_array, uv_specials_list_count, 0);
                    }
                    break;
                }
            }
        }
        /*
            END:    Right-Click Items Fields - Icon or Description
        */

        /*
            BEGIN:  Left-Click Specials Fields - Icon or Description - Remove Unit Enchantment
        */
        {
            for(itr = 0; ((itr < shown_specials_count) && (enable_disenchant == ST_TRUE)); itr++)
            {
                if((uv_special_icon_fields[itr] == input_field_idx) || (uv_special_desc_fields[itr] == input_field_idx))
                {
                    if((uv_specials_fields_ability_flags[itr] != -1) && (uv_specials_fields_ability_flags[itr] != -99))
                    {
                        Play_Left_Click();
                        Deactivate_Help_List();

                        dismissed_unit = Do_Remove_Unit_Enchantment(uv_unit_idx, uv_specials_fields_ability_flags[itr], temp_string1);

                        if(dismissed_unit == ST_TRUE)
                        {
                            leave_screen = ST_UNDEFINED;
                            Next_Idle_Stack(_current_player_idx, &_map_x, &_map_y, &_map_plane);
                        }
                        else
                        {
                            Deactivate_Auto_Function();
                            Assign_Auto_Function(Draw_Unit_Statistics_Popup, 1);
                            screen_changed = ST_TRUE;
                            Release_Block(_screen_seg);
                            Mark_Block(_screen_seg);
                            Allocate_Unit_View();
                            if(_UNITS[uv_unit_idx].type > ut_Chosen)
                            {
                                Load_Unit_Figure(uv_unit_idx, 0);
                            }
                            else
                            {
                                m_hero_portrait_seg = Far_Reload_Next(portrait_lbx_file, _unit_type_table[_UNITS[uv_unit_idx].type].hero_portrait, _screen_seg);
                            }
                            Load_Combat_Unit(uv_unit_idx, global_battle_unit);
                            Build_Unit_Specials_List(uv_unit_idx, uv_specials_list_array, &uv_specials_list_count);
                            if(uv_specials_list_index >= uv_specials_list_count) { uv_specials_list_index -= 8; }
                            uv_multipage = ST_FALSE;
                            if((uv_hero == ST_TRUE) && (uv_specials_list_count > 4)) { uv_multipage = ST_TRUE; }
                            if(uv_specials_list_count > 8) { uv_multipage = ST_TRUE; }
                            Set_Unit_View_Help_List(view_type);
                            Set_Specials_List_Help(uv_specials_list_array, uv_specials_list_count, 0);
                        }
                        break;
                    }
                }
            }
        }
        /*
            END:    Left-Click Specials Fields - Icon or Description - Remove Unit Enchantment
        */

        /*
            BEGIN:  Left-Click Dismiss Button
        */
        {
            if(input_field_idx == unitview_dismiss_button)
            {
                Play_Left_Click();
                if(_UNITS[uv_unit_idx].Hero_Slot == ST_UNDEFINED)
                {
                    stu_strcpy(temp_string1, cnst_Disband_Msg1);  // "Do you wish to disband the unit of \x02"
                    stu_strcat(temp_string1, *_unit_type_table[_UNITS[uv_unit_idx].type].name);
                }
                else
                {
                    stu_strcpy(temp_string1, cnst_Dismiss_Msg);  // "Do you wish to dismiss "
                    stu_strcat(temp_string1, _players[_current_player_idx].Heroes[_UNITS[uv_unit_idx].Hero_Slot].name);
                }
                stu_strcat(temp_string1, cnst_Disband_Msg2);
                Deactivate_Help_List();
                if(Confirmation_Box(temp_string1) == ST_TRUE)
                {
                    leave_screen = ST_TRUE;
                    Dismiss_Unit(uv_unit_idx);
                    o062p01_empty_function(_current_player_idx);
                    Select_Unit_Stack(_current_player_idx, &_map_x, &_map_y, _map_plane, _UNITS[uv_unit_idx].wx, _UNITS[uv_unit_idx].wy);
                    Set_Unit_Draw_Priority();
                    Reset_Stack_Draw_Priority();
                }
                Deactivate_Auto_Function();
                Assign_Auto_Function(Draw_Unit_Statistics_Popup, 1);
                Set_Unit_View_Help_List(view_type);
                Set_Specials_List_Help(uv_specials_list_array, uv_specials_list_count, 0);
                screen_changed = ST_TRUE;
            }
        }
        /*
            END:    Left-Click Dismiss Button
        */

        /*
            BEGIN: Left-Click Off-Window, Left-Click OK Button, hotkey ESCAPE
        */
        {
            if((input_field_idx == unitview_full_screen) || (input_field_idx == unitview_ok_button) || (input_field_idx == hotkey_idx_ESC))
            {
                Play_Left_Click();
                leave_screen = ST_UNDEFINED;
            }
        }
        /*
            END: Left-Click Off-Window, Left-Click OK Button, hotkey ESCAPE
        */


        if((leave_screen == ST_FALSE) && (screen_changed == ST_FALSE))
        {
            Copy_Back_To_Off();
            Draw_Unit_Statistics_Popup();
            Toggle_Pages_Effect();
            Release_Time(1);
        }
        screen_changed = ST_FALSE;
    }

// @@Done:
    _page_flip_effect = pfe_Dissolve;
    Reset_Window();
    Clear_Fields();
    Deactivate_Auto_Function();
    Deactivate_Help_List();

}

// WZD o072p04
/*
    calls Draw_Unit_Or_Building_Info() for the *body* of the 'Unit View'
    handles expanding box, Ok and Dismiss buttons, and Up/Down arrow buttons
*/
void Draw_Unit_Statistics_Popup(void)
{

    if(uv_combat == ST_FALSE) { Redraw_Expanding_Box_Lines(); }

    Draw_Unit_Or_Building_Info(UV_x_start, UV_y_start, uv_view_type, uv_unit_idx, uv_specials_list_array, uv_specials_list_count, UV_item_icon_pict_seg);

    if(uv_view_type != uvt_Cmbt)
    {
        Set_Animation_Frame(red_button_seg, 0);
        Draw((UV_x_start + 222), (UV_y_start + 162), red_button_seg);  // Ok
        Set_Animation_Frame(red_button_seg, 0);
        Draw((UV_x_start + 222), (UV_y_start + 143), red_button_seg);  // Dismiss
    }

    if(uv_multipage == ST_TRUE)
    {
        Set_Animation_Frame(unitview_up_arrow_seg, 0);
        Draw((UV_x_start + 204), (UV_y_start + 105), unitview_up_arrow_seg);
        Set_Animation_Frame(unitview_down_arrow_seg, 0);
        Draw((UV_x_start + 204), (UV_y_start + 168), unitview_down_arrow_seg);
    }

}

// WZD o072p05
/*
    ~ Draw 'View' of *Thing*

Draw_Production_Screen2() passes view_type uvt_Prod and product_idx, a building (< 100) or a unit type (+ 100)
Unit_Statistics_Popup() draws through this, and the hire popups in HIRE.c pass uvt_Stat

; draws the unit statistics window, recruitment, or production detail window into the current draw frame
OGBUG  the movement icon can be wrong: in Get_Moves_Type_Icon() the first set bit wins and MV_CAVALRY / MV_SAILING are tested before MV_FLYING, so a cavalry unit with Flight
       (COMBINIT.c ORs MV_FLYING in) keeps the walking icon (the OGBUG there)
OGBUG  a building's "Allows" list can be wrong: Build_Allowed_Buildings_List()'s terrain branch (ProdScr.c) reads the viewed building's status (the OGBUG there)
OGBUG  the item with index 0 is not animated (the OGBUG in Draw_Specials_List_Page())
*/
/*
; WARNING: not enough icons for top tier units
*/
void Draw_Unit_Or_Building_Info(int16_t x_start, int16_t y_start, int16_t view_type, int16_t thing_idx, struct s_UV_List * specials_list, int16_t specials_count, SAMB_ptr item_icon_pict_seg)
{
    char temp_string[20] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t allows_list[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    SAMB_ptr bldg_pict_seg = 0;
    int16_t unit_type_idx = 0;
    int16_t stat_icon_row_limit = 0;
    uint8_t colors[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t bldg_pict_draw_y = 0;
    int16_t bldg_pict_draw_x = 0;
    int16_t gold_icons = 0;
    int16_t unit_race = 0;
    int16_t thing_type = 0;
    int16_t allows_count = 0;
    int16_t bldg_idx = 0;
    int16_t unit_idx = 0;
    int16_t hero_owner_idx = 0;
    int16_t product_cost = 0;
    int16_t text_top = 0;
    int16_t text_left = 0;
    int16_t product_idx = 0;  /* also the width of the race name, the moves icon index and the unit type of the Hydra test and the name line */
    int16_t attack_icon_index = 0;
    int16_t allows_list_size = 0;
    int16_t itr = 0;
    int16_t uv_x_start_offset = 0;
    int16_t bldg_pict_h = 0;
    int16_t bldg_pict_w = 0;
    int16_t bldg_pict_y1 = 0;  /* also the y offset of the unit lines */
    int16_t bldg_pict_x1 = 0;  /* also the unit type of the race line and the x offset of the moves icons */

    UV_x_start = x_start;
    UV_y_start = y_start;

    unit_idx = thing_idx;
    bldg_idx = thing_idx;

    Set_Page_Off();

    if(uv_fill_base == ST_TRUE) { Fill(UV_x_start, UV_y_start, (UV_x_start + 281), (UV_y_start + 183), ST_TRANSPARENT); }

    /*
        Prod:  small background
        Stat:  large background && buttons
        Cmbt:  large background
    */
    if(view_type == uvt_Prod)
    {
        Draw(UV_x_start, UV_y_start, unitview_small_background_seg);
    }
    else
    {
        Draw(UV_x_start, UV_y_start, unitview_large_background_seg);
        if(view_type != uvt_Cmbt) { Draw((UV_x_start + 213), (UV_y_start + 133), unitview_button_background_seg); }
    }


    /*
        view_type && thing_type
        
        State 1:  Prod && Bldg
        State 2:  Prod && Norm
        State 3:  Stat
        State 4:  Cmbt
    */
    thing_type = view_type;

    if(view_type == uvt_Prod)
    {
        if(unit_idx >= 100)
        {
            unit_idx -= 100;
            unit_type_idx = unit_idx;
            thing_type = 1;
        }
        else
        {
            thing_type = 0;
        }
    }
    else
    {
        unit_type_idx = _UNITS[unit_idx].type;
    }

    uv_hero = ST_FALSE;
    if(view_type != uvt_Prod)
    {
        if(_UNITS[unit_idx].Hero_Slot != ST_UNDEFINED)
        {
            uv_hero = ST_TRUE;
        }
    }
    /*
        view_type && thing_type && uv_hero
        {0,0,0}  Prod-Bldg
        {0,1,0}  Prod-Norm
        {1,1,0}  Stat-Norm
        {2,2,0}  Cmbt-Norm
        {1,1,1}  Stat-Hero
        {2,2,1}  Cmbt-Hero
    
    */

    colors[0] = 197;
    colors[1] = 255;

    Set_Remap_Font_Style(1, &colors[0]);

    Set_Font_Style_Outline(1, 15, 0, 0);

    Set_Outline_Color(251);

    uv_x_start_offset = 0;

    if(view_type == uvt_Prod)  /* on 'Production Screen' */
    {

        product_idx = _CITIES[_city_idx].construction;

        _CITIES[_city_idx].construction = thing_idx;

        product_cost = City_Current_Product_Cost(_city_idx);  // Discount Cost

        _CITIES[_city_idx].construction = product_idx;

        uv_x_start_offset = 4;

        // Print((UV_x_start + uv_x_start_offset + 51), (UV_y_start + 34), "Cost");
        /* CLAUDE */ Print((UV_x_start + uv_x_start_offset + 51), (UV_y_start + 34), cnst_Cost__UnitStat);

        stu_itoa(product_cost, GUI_NearMsgString, 10);

        if(thing_type == 1)  /* Product is Unit */
        {
            
            // stu_strcat(GUI_NearMsgString, "(");
            /* CLAUDE */ stu_strcat(GUI_NearMsgString, cnst_lparen__UnitStat);

            stu_itoa(_unit_type_table[unit_type_idx].cost, temp_string, 10);  // Full Cost

            stu_strcat(GUI_NearMsgString, temp_string);

            // stu_strcat(GUI_NearMsgString, ")");
            /* CLAUDE */ stu_strcat(GUI_NearMsgString, cnst_rparen__UnitStat);

        }

        Print((UV_x_start + uv_x_start_offset + 73), (UV_y_start + 34), GUI_NearMsgString);

    }

    switch(thing_type)
    {
        case 1:
        case 2:
        {
/*
    BEGIN:  Unit View
*/
        colors[0] = 197;
        colors[1] =  14;
        colors[2] = 255;
        colors[3] =  80;
        colors[4] = 255;
        Set_Remap_Font_Style(4, &colors[0]);
        Set_Font_Style_Outline(4, 15, 0, 0);
        Set_Outline_Color(251);

        if((view_type != uvt_Prod) && (_UNITS[unit_idx].Hero_Slot != ST_UNDEFINED))
        {
            hero_owner_idx = _UNITS[unit_idx].owner_idx;
            Draw((UV_x_start + 9), (UV_y_start + 7), m_hero_portrait_seg);
            Draw((UV_x_start + 8), (UV_y_start + 6), IMG_USW_Portrt_Brdr);
            Print((UV_x_start + 51), (UV_y_start + 6), _players[hero_owner_idx].Heroes[_UNITS[unit_idx].Hero_Slot].name);
            // Print((UV_x_start + 51), (UV_y_start + 17), "The");
            /* CLAUDE */ Print((UV_x_start + 51), (UV_y_start + 17), cnst_The__UnitStat);
            Print((UV_x_start + 51 + 24), (UV_y_start + 17), *_unit_type_table[unit_type_idx].name);
        }
        else
        {
            
            if(
                (global_battle_unit->carry_capacity > 0) ||
                ((view_type == uvt_Stat) && (Square_Is_Sailable(_UNITS[unit_idx].wx, _UNITS[unit_idx].wy, _UNITS[unit_idx].wp) == ST_TRUE))
            )
            {
                Draw((uv_x_start_offset + UV_x_start + 6), (UV_y_start + 18), unit_water_diamond_seg);
                Draw_Unit_Figure((uv_x_start_offset + UV_x_start + 11), (UV_y_start - 3), unit_idx, view_type);
            }
            else
            {
                Set_Animation_Frame(unit_grass_diamond_seg, 0);
                Draw(( uv_x_start_offset + (UV_x_start + 5)), (UV_y_start + 5), unit_grass_diamond_seg);
                Draw_Unit_Figure((uv_x_start_offset + UV_x_start + 11), (UV_y_start - 3), unit_idx, view_type);  /* in the Production Screen unit_idx is the unit type (thing_idx - 100) */
            }

            if((view_type != uvt_Prod) && ((global_battle_unit->Attribs_1 & USA_RACE_SPECIFIC_UNIT) != 0))
            {
                unit_race = global_battle_unit->race;
                bldg_pict_x1 = unit_type_idx;
                if(unit_race >= rt_Arcane)
                {
                    Print((uv_x_start_offset + UV_x_start + 51), (UV_y_start + 11), _race_type_names[unit_race]);
                    product_idx = Get_String_Width(_race_type_names[unit_race]);
                    Print((uv_x_start_offset + UV_x_start + product_idx + 56), (UV_y_start + 11), *_unit_type_table[bldg_pict_x1].name);
                }
                else
                {
                    /* OGBUG  for rt_Standard (14, the ships) _race_type_table[unit_race] is one past the 14-entry table; the word read there is _race_type_names[14], so its "" (race_type_name_014) is printed */
                    // Print((uv_x_start_offset + UV_x_start + 51), (UV_y_start + 11), *_race_type_table[unit_race].name);
                    // product_idx = Get_String_Width(*_race_type_table[unit_race].name);
                    /* BEGIN:   CLAUDE */  /* HACK */  /* ReMoM reads _race_type_names[unit_race] for rt_Standard instead of running off the array */
                    Print((uv_x_start_offset + UV_x_start + 51), (UV_y_start + 11), ((unit_race < NUM_RACES) ? *_race_type_table[unit_race].name : _race_type_names[unit_race]));
                    product_idx = Get_String_Width(((unit_race < NUM_RACES) ? *_race_type_table[unit_race].name : _race_type_names[unit_race]));
                    /* END:     CLAUDE */
                    Print((uv_x_start_offset + UV_x_start + product_idx + 56), (UV_y_start + 11), *_unit_type_table[bldg_pict_x1].name);
                }
            }
            else
            {
                product_idx = unit_type_idx;
                if(view_type != uvt_Prod)
                {
                    /* OGBUG: dead code -- the if has an empty body */
                }
                bldg_pict_y1 = 0;
                if(view_type == uvt_Prod) { bldg_pict_y1 = -4; }
                Print((uv_x_start_offset + UV_x_start + 51), (UV_y_start + bldg_pict_y1 + 11), *_unit_type_table[product_idx].name);
            }
        
        }


        // @@After_PortraitFigure_Name

        colors[0] = 197;
        colors[1] = 255;
        Set_Remap_Font_Style(1, &colors[0]);
        Set_Font_Style_Outline(1, 15, 0, 0);
        Set_Outline_Color(251);
        bldg_pict_y1 = 0;
        if(view_type == uvt_Prod) { bldg_pict_y1 = -7; }
        Print((uv_x_start_offset + UV_x_start + 51), (UV_y_start + bldg_pict_y1 + 27), cnst_Moves__UnitStat);
        Get_Moves_Type_Icon(global_battle_unit->Move_Flags, &product_idx);  // {11,12,13} {"walking", "fly", "swim"}  /* asm: lea ax, [bp+var_8] -- product_idx's slot */
        bldg_pict_x1 = 0;
        /* OGBUG  movement_points is in half moves and the icon count is movement_points / 2, so an odd half move is not drawn */
        for(itr = 0; (global_battle_unit->movement_points / 2) > itr; itr++)
        {
            Draw((uv_x_start_offset + UV_x_start + bldg_pict_x1 + 84), (UV_y_start + bldg_pict_y1 + 25), unitview_stat_icons_seg[product_idx]);  /* asm: mov bx, [bp+var_8]; shl bx, 1; push [word ptr bx-6826h] */
            bldg_pict_x1 += 8;
        }

        if(view_type != uvt_Prod)
        {
            product_idx = unit_type_idx;
            // 'Hydra' manual override of figure count, because 'figure_cnt' is actually 'Heads'
            if(spell_data_table[SPL_HYDRA].Param0 == product_idx)
            {
                Print((uv_x_start_offset + UV_x_start + 121), (UV_y_start + 27), cnst_Heads__UnitStat);
                Print_Integer_Right((uv_x_start_offset + UV_x_start + 153), (UV_y_start + 27), global_battle_unit->figure_cnt);
            }
        }

        switch(view_type)
        {
            case uvt_Cmbt:
            {
                // Combat Screen
                Print((UV_x_start + 51), (UV_y_start + 34), cnst_Damage__UnitStat);
                Print_Integer_Right((UV_x_start + 90), (UV_y_start + 34), global_battle_unit->front_figure_damage);
            } break;
            case uvt_Prod:
            case uvt_Stat:
            {
            bldg_pict_y1 = 0;
            if(view_type == uvt_Prod) { bldg_pict_y1 = -7; }
            Print((uv_x_start_offset + UV_x_start + 51), (UV_y_start + bldg_pict_y1 + 34), cnst_Upkeep__UnitStat);
            if(view_type == uvt_Prod)
            {
                // Production Screen
                Draw_Unit_Upkeep_Icons((uv_x_start_offset + UV_x_start + 85), (UV_y_start + bldg_pict_y1 + 33), -(unit_type_idx));
            }
            else
            {
                // Main Screen, City Screen, Armies Screen, Item Screen
                Draw_Unit_Upkeep_Icons((uv_x_start_offset + UV_x_start + 85), (UV_y_start + bldg_pict_y1 + 33), unit_idx);
            }
            } break;
        }

        colors[0] = 197;
        colors[1] = 14;
        colors[2] = 255;
        colors[3] = 80;
        colors[4] = 255;

        Set_Remap_Font_Style(4, &colors[0]);
        Set_Font_Style_Outline(4, 15, 0, 0);
        Set_Outline_Color(251);

        Print((uv_x_start_offset + UV_x_start + 8), (UV_y_start + 47), cnst_Melee__UnitStat);
        Get_Melee_Type_Icon(global_battle_unit->Weapon_Plus1, &attack_icon_index);
        stat_icon_row_limit = 15;
        if(view_type == uvt_Prod) { stat_icon_row_limit = 10; }
        Draw_Unit_Stat_Icons((uv_x_start_offset + UV_x_start + 49), (UV_y_start + 47), attack_icon_index, global_battle_unit->melee, stat_icon_row_limit, global_battle_unit->Gold_Melee, global_battle_unit->Grey_Melee);

        Print((uv_x_start_offset + UV_x_start + 8), (UV_y_start + 58), cnst_Range__UnitStat);
        if(
            (global_battle_unit->ranged_type != rat_UNDEF) &&
            (
                ((global_battle_unit->ranged_type / 10) == rag_Boulder) ||
                ((global_battle_unit->ranged_type / 10) == rag_Missile) ||
                ((global_battle_unit->ranged_type / 10) == rag_Magic)
            )
        )
        {
            Get_Ranged_Type_Icon(global_battle_unit->ranged_type, &attack_icon_index);
            Draw_Unit_Stat_Icons((uv_x_start_offset + UV_x_start + 49), (UV_y_start + 58), attack_icon_index, global_battle_unit->ranged, stat_icon_row_limit, global_battle_unit->Gold_Ranged, global_battle_unit->Grey_Ranged);
        }

        Print((uv_x_start_offset + UV_x_start + 8), (UV_y_start + 68), cnst_Armor__UnitStat);
        Draw_Unit_Stat_Icons((uv_x_start_offset + UV_x_start + 49), (UV_y_start + 68), 9, global_battle_unit->defense, stat_icon_row_limit, global_battle_unit->Gold_Defense, global_battle_unit->Grey_Defense);

        Print((uv_x_start_offset + UV_x_start + 8), (UV_y_start + 79), cnst_Resist__UnitStat);
        Draw_Unit_Stat_Icons((uv_x_start_offset + UV_x_start + 49), (UV_y_start + 79), 14, global_battle_unit->resist, stat_icon_row_limit, global_battle_unit->Gold_Resist, global_battle_unit->Grey_Resist);

        Print((uv_x_start_offset + UV_x_start + 8), (UV_y_start + 90), cnst_Hits__UnitStat);
        Draw_Unit_Hits_Icons((uv_x_start_offset + UV_x_start + 49), (UV_y_start + 90), 10, global_battle_unit->hits, global_battle_unit->front_figure_damage, stat_icon_row_limit, global_battle_unit->Gold_Hits);

        Draw_Specials_List_Page((uv_x_start_offset + UV_x_start + 8), (UV_y_start + 108), specials_list, specials_count, uv_specials_list_index, item_icon_pict_seg);

/*
    END:  Unit View
*/
        } break;
        case 0:
        {
/*
    BEGIN:  Building View
*/

        bldg_pict_draw_x = (UV_x_start + 6);
        bldg_pict_draw_y = (UV_y_start + 4);

        Mark_Block(_screen_seg);
        bldg_pict_seg = Allocate_Next_Block(_screen_seg, 500);  // 500 PR  8000 B
        Release_Block(_screen_seg);

        Draw_Building_Picture_To_Bitmap(_city_idx, bldg_idx, &bldg_pict_x1, &bldg_pict_y1, &bldg_pict_w, &bldg_pict_h, bldg_pict_seg);

        bldg_pict_draw_x += (((44 - bldg_pict_w) / 2) - bldg_pict_x1);
        bldg_pict_draw_y += (((36 - bldg_pict_h) / 2) - bldg_pict_y1);

        Set_Picture_Glassed(bldg_pict_seg);

        Draw_Bitmap_Sprite(bldg_pict_draw_x, bldg_pict_draw_y, bldg_pict_seg);

        colors[0] = 197;
        colors[1] = 14;
        colors[2] = 255;
        colors[3] = 80;
        colors[4] = 255;

        Set_Remap_Font_Style(4, colors);
        Set_Font_Style_Outline(4, 15, 0, 0);
        Set_Outline_Color(251);
        Set_Font_Spacing_Width(1);

        stu_strcpy(GUI_NearMsgString, bldg_data_table[bldg_idx].name);

        if(Get_String_Width(GUI_NearMsgString) > 100)
        {
            Print_Paragraph((uv_x_start_offset + UV_x_start + 51), (UV_y_start + 7), 100, GUI_NearMsgString, 0);
        }
        else
        {
            Print((uv_x_start_offset + UV_x_start + 51), (UV_y_start + 11), GUI_NearMsgString);
        }

        Print((uv_x_start_offset + UV_x_start + 8), (UV_y_start + 47), cnst_Maintenance__UnitStat);

        colors[0] = 197;
        colors[1] = 255;

        Set_Remap_Font_Style(2, colors);
        Set_Font_Style_Outline(2, 15, 0, 0);
        Set_Outline_Color(251);

        if(bldg_data_table[bldg_idx].maintenance_cost == 0)
        {
            Print_Integer_Right((uv_x_start_offset + UV_x_start + 92), (UV_y_start + 48), bldg_data_table[bldg_idx].maintenance_cost);
        }
        else
        {
            gold_icons = abs(bldg_data_table[bldg_idx].maintenance_cost);

            for(itr = 0; itr < gold_icons; itr++)
            {
                Draw((uv_x_start_offset + UV_x_start + (itr * 9) + 89), (UV_y_start + 49), gold1_icon_seg);
            }
        }

        Build_Allowed_Buildings_List(bldg_idx, &allows_count, &allows_list[0]);

        colors[0] = 197;
        colors[1] = 14;
        colors[2] = 255;
        colors[3] = 80;
        colors[4] = 255;

        Set_Remap_Font_Style(4, colors);
        Set_Font_Style_Outline(4, 15, 0, 0);
        Set_Outline_Color(251);

        Print((uv_x_start_offset + UV_x_start + 8), (UV_y_start + 58), cnst_Allows__UnitStat);

        text_left = (uv_x_start_offset + UV_x_start + 60);
        text_top = (UV_y_start + 59);

        colors[0] = 197;
        colors[1] = 255;

        Set_Remap_Font_Style(2, colors);
        Set_Font_Style_Outline(2, 15, 0, 0);
        Set_Font_Spacing_Width(1);
        Set_Font_LF(1);

        stu_strcpy(GUI_NearMsgString, cnst_ZeroString_10);

        allows_list_size = 0;

        for(itr = 0; itr < allows_count; itr++)
        {
            Add_Comma_Or_And(&allows_list_size, allows_count, GUI_NearMsgString);

            if(allows_list[itr] < 100)
            {
                stu_strcpy(temp_string, bldg_data_table[allows_list[itr]].name);
                stu_strcat(GUI_NearMsgString, temp_string);
            }
            else
            {
                stu_strcat(GUI_NearMsgString, *_unit_type_table[(allows_list[itr] - 100)].name);
            }
        }

        if(allows_count > 0) { stu_strcat(GUI_NearMsgString, cnst_dot__UnitStat); }

        Print_Paragraph(text_left, text_top, 100, GUI_NearMsgString, 0);

        colors[0] = 197;
        colors[1] = 14;
        colors[2] = 255;
        colors[3] = 80;
        colors[4] = 255;

        Set_Remap_Font_Style(4, colors);
        Set_Font_Style_Outline(4, 15, 0, 0);
        Set_Outline_Color(251);
        Set_Font_Spacing_Width(2);

        Print_Paragraph((uv_x_start_offset + UV_x_start + 9), (UV_y_start + 107), 147, building_description, 0);

/*
    END:  Building View
*/
        } break;
    }

}


// WZD o072p06
/*
    calls Draw_Resource_Icons() for gold, mana, food
    unit_or_neg_type
        if negative, then Unit Type
        if non-negative, then Unit Index

XREF:
Up J NX_j_UV_Draw_Upkeep_Icons jmp     Draw_Unit_Upkeep_Icons            ; draws the icon representation of the unit's total
Up p Draw_Unit_Or_Building_Info+6E0  call    near ptr Draw_Unit_Upkeep_Icons   ; draws the icon representation of the unit's total

*/
void Draw_Unit_Upkeep_Icons(int16_t xstart, int16_t ystart, int16_t unit_or_neg_type)
{
    int16_t mana_upkeep;
    int16_t gold_upkeep;
    int16_t total_upkeep;
    int16_t icon_x;
    int16_t icon_y;
    int16_t unit_idx;
    int16_t food_upkeep;

    unit_idx = unit_or_neg_type;

    if(unit_or_neg_type > -1)
    {
        // Unit Index
        gold_upkeep = Unit_Gold_Upkeep(unit_idx);
        mana_upkeep = Unit_Mana_Upkeep(unit_idx);
        food_upkeep = 0;
        if(
            ((_unit_type_table[_UNITS[unit_idx].type].Abilities & UA_FANTASTIC) == 0)
            &&
            /* OGBUG  tests type > ut_Trireme where the real food upkeep (Player_Armies_Food_Upkeep, N_Player_Normal_Units) tests type > ut_Chosen: a Trireme pays 1 food but its unit view shows none */
            (_UNITS[unit_idx].type > ut_Trireme)
        )
        {
            food_upkeep = 1;
        }
        if((_UNITS[unit_idx].mutations & UM_UNDEAD) != 0) { food_upkeep = 0; }
    }
    else
    {
        // Unit Type
        unit_idx = abs(unit_or_neg_type);
        gold_upkeep = _unit_type_table[unit_idx].Upkeep;
        mana_upkeep = 0;
        food_upkeep = 1;
    }

    total_upkeep = gold_upkeep + mana_upkeep + food_upkeep;

    icon_y = ystart;
    icon_x = xstart;

    Draw_Resource_Icons(&icon_x, icon_y, total_upkeep, gold_upkeep, city_big_resource_icon_seg[2], city_lil_resource_icon_seg[2]);

    Draw_Resource_Icons(&icon_x, icon_y, total_upkeep, mana_upkeep, city_big_resource_icon_seg[3], city_lil_resource_icon_seg[3]);

    Draw_Resource_Icons(&icon_x, icon_y, total_upkeep, food_upkeep, city_big_resource_icon_seg[0], city_lil_resource_icon_seg[0]);

}

// WZD o072p07
void Draw_Unit_Stat_Icons(int16_t xstart, int16_t ystart, int16_t icon_idx, int16_t Attrib, int16_t row_length, int16_t Gold, int16_t Grey)
{
    int16_t total_icons;
    int16_t row2_length;
    int16_t icon_y;
    int16_t icon_x;
    int16_t itr;

    total_icons = Attrib + Grey;

    if(total_icons >= 1)
    {
        if((row_length * 2) < total_icons)
        {
            if((row_length * 2) < Attrib)
            {
                total_icons = (row_length * 2);
                Grey = 0;
            }
            else
            {
                Grey = ((row_length * 2) - Attrib);
                total_icons = (Attrib + Grey);
            }
        }

        Gold = (total_icons - Gold);
        Grey = (total_icons - Grey);

        icon_x = xstart;
        icon_y = ystart;

        if(total_icons <= row_length)
        {
            for(itr = 0; itr < total_icons; itr++)
            {
                if(itr < Gold) { Draw(icon_x, icon_y, unitview_stat_icons_seg[icon_idx]); }
                else { Draw(icon_x, icon_y, unitview_stat_gold_icons_seg[icon_idx]); }

                if(itr >= Grey)
                {
                    Gradient_Fill(icon_x, icon_y, (icon_x + 8), (icon_y + 7), 3, ST_NULL, ST_NULL, ST_NULL, ST_NULL);  // ...remap_block, Slope, Scale, Seed
                }

                icon_x += 10;

                if(((itr + 1) % 5) == 0) { icon_x += 2; }
            }
        }
        else
        {
            row2_length = (total_icons - row_length);

            for(itr = 0; itr < row_length; itr++)
            {
                if(itr < Gold) { Draw(icon_x, icon_y, unitview_stat_icons_seg[icon_idx]); }
                else { Draw(icon_x, icon_y, unitview_stat_gold_icons_seg[icon_idx]); }

                if(itr >= Grey)
                {
                    Gradient_Fill(icon_x, icon_y, (icon_x + 8), (icon_y + 7), 3, ST_NULL, ST_NULL, ST_NULL, ST_NULL);  // ...remap_block, Slope, Scale, Seed
                }

                icon_x += 10;

                if(((itr + 1) % 5) == 0) { icon_x += 2; }
            }

            icon_x = (xstart + 3);
            icon_y = (ystart + 2);

            for(itr = 0; itr < row2_length; itr++)
            {
                if((itr + row_length) < Gold) { Draw(icon_x, icon_y, unitview_stat_icons_seg[icon_idx]); }
                else { Draw(icon_x, icon_y, unitview_stat_gold_icons_seg[icon_idx]); }

                if((itr + row_length) >= Grey)
                {
                    Gradient_Fill(icon_x, icon_y, (icon_x + 8), (icon_y + 7), 3, ST_NULL, ST_NULL, ST_NULL, ST_NULL);  // ...remap_block, Slope, Scale, Seed
                }

                icon_x += 10;

                if(((itr + 1) % 5) == 0) { icon_x += 2; }
            }
        }
    }

}


// WZD o072p08
/*
Draw_Unit_Hits_Icons((UV_x_start_offset + UV_x_start + 49), (UV_y_start + 90), 10, global_battle_unit->hits, stat_icon_row_limit, global_battle_unit->TopFig_Dmg, global_battle_unit->Gold_Hits);
global_battle_unit->hits is copied from the unit_type_table
base hits?
includes level bonuses?
    improvements are added to the base attributes (before level raises) of the unit
haven't seen that yet, because it would apply to the 'Production Screen'?
the (bonus = total - bonus) must mean that the total already includes the bonus? so, it's definitely total, not base?

    ¿ vs. Draw_Unit_Stat_Icons() ?
        ~ 3 icons  regular, bonus, damage
        total is base + bonus
        or base is total - bonus
        draw regular and/or bonus
        until undamaged count is reach
        then draws damaged regular and/or bonus

"damage hits against its total hits"
"darkened hearts"
"more of its hearts are darkened"

¿ where do bonus hits come from ?
*/
void Draw_Unit_Hits_Icons(int16_t xstart, int16_t ystart, int16_t icon_idx, int16_t hits_total, int16_t hits_damaged, int16_t row_length, int16_t hits_bonus)
{
    int16_t row2_length;
    int16_t row1_length;
    int16_t hits_undamaged;
    int16_t icon_y;
    int16_t icon_x;
    int16_t itr;
    int16_t hits_base;  // DNE in Dasm

    hits_base = (hits_total - hits_bonus);

    if(hits_total >= 1)
    {
        if((row_length * 2) < hits_total) { hits_total = (row_length * 2); }

        icon_x = xstart;
        icon_y = ystart;

        if(hits_total <= row_length)
        {
            hits_undamaged = (hits_total - hits_damaged);

            for(itr = 0; itr < hits_total; itr++)
            {
                if(itr >= hits_base) { Draw(icon_x, icon_y, unitview_stat_gold_icons_seg[icon_idx]); }
                else { Draw(icon_x, icon_y, unitview_stat_icons_seg[icon_idx]); }

                if(itr >= hits_undamaged)
                {
                    Gradient_Fill(icon_x, icon_y, (icon_x + 8), (icon_y + 7), 3, ST_NULL, ST_NULL, ST_NULL, ST_NULL);  // ...remap_block, Slope, Scale, Seed
                }

                icon_x += 10;

                if(((itr + 1) % 5) == 0) { icon_x += 2; }
            }
        }
        else
        {
            row1_length = row_length;
            row2_length = (hits_total - row_length);

            if(hits_damaged < row2_length)
            {
                for(itr = 0; itr < row_length; itr++)
                {
                    if(itr >= hits_base) { Draw(icon_x, icon_y, unitview_stat_gold_icons_seg[icon_idx]); }
                    else { Draw(icon_x, icon_y, unitview_stat_icons_seg[icon_idx]); }

                    icon_x += 10;

                    if(((itr + 1) % 5) == 0) { icon_x += 2; }
                }

                icon_x = (xstart + 3);
                icon_y = (ystart + 2);

                hits_undamaged = (row2_length - hits_damaged);

                for(itr = 0; itr < row2_length; itr++)
                {
                    if(itr >= (hits_base - row_length)) { Draw(icon_x, icon_y, unitview_stat_gold_icons_seg[icon_idx]); }
                    else { Draw(icon_x, icon_y, unitview_stat_icons_seg[icon_idx]); }

                    if(itr >= hits_undamaged)
                    {
                        Gradient_Fill(icon_x, icon_y, (icon_x + 8), (icon_y + 7), 3, ST_NULL, ST_NULL, ST_NULL, ST_NULL);  // ...remap_block, Slope, Scale, Seed
                    }

                    icon_x += 10;

                    if(((itr + 1) % 5) == 0) { icon_x += 2; }
                }
            }
            else  /* (hits_damaged >= row2_length) */
            {
                for(itr = 0; itr < row2_length; itr++)
                {
                    if(itr >= (hits_base - row_length)) { Draw(icon_x, icon_y, unitview_stat_gold_icons_seg[icon_idx]); }
                    else { Draw(icon_x, icon_y, unitview_stat_icons_seg[icon_idx]); }

                    Gradient_Fill(icon_x, icon_y, (icon_x + 8), (icon_y + 7), 3, ST_NULL, ST_NULL, ST_NULL, ST_NULL);  // ...remap_block, Slope, Scale, Seed

                    icon_x += 10;

                    if(((itr + 1) % 5) == 0) { icon_x += 2; }
                }

                icon_x = (xstart + 3);
                icon_y = (ystart + 2);

                hits_undamaged = (row1_length - (hits_damaged - row2_length));

                for(itr = 0; itr < row1_length; itr++)
                {
                    if(itr >= hits_base) { Draw(icon_x, icon_y, unitview_stat_gold_icons_seg[icon_idx]); }
                    else { Draw(icon_x, icon_y, unitview_stat_icons_seg[icon_idx]); }

                    if(itr >= hits_undamaged)
                    {
                        Gradient_Fill(icon_x, icon_y, (icon_x + 8), (icon_y + 7), 3, ST_NULL, ST_NULL, ST_NULL, ST_NULL);  // ...remap_block, Slope, Scale, Seed
                    }

                    icon_x += 10;

                    if(((itr + 1) % 5) == 0) { icon_x += 2; }
                }
            }
        }
    }

}

// WZD o072p09
/*
    UnitView: Draw_Unit_Or_Building_Info()
    UnitList: Draw_Unit_List_Window_Pup()

    Dasm looks like generated code
        tests 0x00, which is a no-op
        only tests one bit, in-order of types
*/
void Get_Moves_Type_Icon(int16_t move_flags, int16_t * moves_icon_idx)
{
    int16_t icon_idx;

    icon_idx = 11;

    /* OGBUG  the first set bit wins: MV_CAVALRY and MV_SAILING are tested before MV_FLYING, so a cavalry unit with Flight (COMBINIT.c ORs MV_FLYING into Move_Flags) shows the walking icon */
    /* OGBUG  MV_WALKING is 0, so this first test (test cx, MV_WALKING) is never true; MV_TELEPORT, MV_FORESTER, MV_MOUNTAINEER and MV_MERGING all set icon 11, the walking icon */
    if((move_flags & MV_WALKING) != 0) { icon_idx = 11; }
    else if((move_flags & MV_CAVALRY) != 0) { icon_idx = 11; }
    else if((move_flags & MV_SAILING) != 0) { icon_idx = 13; }
    else if((move_flags & MV_FLYING) != 0) { icon_idx = 12; }
    else if((move_flags & MV_SWIMMING) != 0) { icon_idx = 13; }
    else if((move_flags & MV_TELEPORT) != 0) { icon_idx = 11; }
    else if((move_flags & MV_FORESTER) != 0) { icon_idx = 11; }
    else if((move_flags & MV_MOUNTAINEER) != 0) { icon_idx = 11; }
    else if((move_flags & MV_MERGING) != 0) { icon_idx = 11; }

    *moves_icon_idx = icon_idx;
}


// WZD o072p10
/*
    OON Draw_Unit_Or_Building_Info()



*/
void Draw_Specials_List_Page(int16_t xstart, int16_t ystart, struct s_UV_List * specials_list, int16_t specials_count, int16_t specials_item, SAMB_ptr item_icon_pict_seg)
{
    uint8_t colors[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t item_icon_y_start = 0;
    int16_t item_icon_x_start = 0;
    int16_t display_count = 0;
    int16_t itr = 0;

    display_count = 8;

    if((specials_item + display_count) > specials_count) { display_count = (specials_count - specials_item); }

    if((specials_item == 0) && (uv_hero == ST_TRUE)) { display_count = 4; }

    colors[0] = 197;
    colors[1] = 255;
    colors[2] =  80;
    colors[3] = 255;

    Set_Remap_Font_Style(2, &colors[0]);
    Set_Font_Style_Outline(2, 15, 0, 0);
    Set_Outline_Color(251);
    Set_Font_Spacing_Width(1);

    item_icon_y_start = ystart;

    for(itr = 0; itr < display_count; itr++)
    {
        item_icon_x_start = xstart;
        if(display_count > 4)
        {
            if(itr > 3)
            {
                item_icon_x_start += 107;
                if(itr == 4) { item_icon_y_start = ystart; }
            }
        }

        if(specials_list->picts[(specials_item + itr)] != -1)
        {
            Draw((item_icon_x_start - 1), (item_icon_y_start - 1), unitview_specials_borders_seg[itr]);

            if(specials_list->flags[(specials_item + itr)] == -99)
            {
                // SPECIAL.LBX, 003  UNICON1   item
                Draw(item_icon_x_start, item_icon_y_start, special_seg[3]);
                // helps was set to the negative if the hero item slot was -1/invalid/empty so do 'slot' instead of 'item'
                /* OGBUG  'helps > 0' (cmp [bx+s_UV_List.helps], 0; jle) also rejects item index 0, so _ITEMS[0] is drawn with the plain Draw() of picts below instead of Draw_Item_Icon_With_Enchantment_Outline() */
                if(specials_list->helps[(specials_item + itr)] > 0)
                {
                    Draw_Item_Icon_With_Enchantment_Outline(specials_list->helps[(specials_item + itr)], item_icon_pict_seg);
                    Clipped_Draw_Bitmap_Sprite((item_icon_x_start - 2), (item_icon_y_start - 2), item_icon_pict_seg);
                }
                else
                {
                    Draw(item_icon_x_start, item_icon_y_start, (SAMB_ptr)specials_list->picts[(specials_item + itr)]);
                }
            }
            else
            {
                Draw(item_icon_x_start, item_icon_y_start, (SAMB_ptr)specials_list->picts[(specials_item + itr)]);
            }
        }

        Print((item_icon_x_start + 19), (item_icon_y_start + 5), specials_list->names[(specials_item + itr)]);

        item_icon_y_start += 17;
    }

    Cycle_Item_Enchantment_Animation();

}


// WZD o072p11
/*
    adds the fields for the icons and descriptions for the specials/effects

*/
void Add_Specials_List_Fields(int16_t xstart, int16_t ystart, struct s_UV_List * specials_list, int16_t specials_count, int16_t specials_index)
{
    int16_t display_index = 0;
    int16_t xpos = 0;
    int16_t display_count = 0;
    int16_t itr = 0;
    int16_t ypos = 0;

    Clear_Specials_List_Fields();

    display_count = 8;

    if((specials_index + display_count) > specials_count) { display_count = (specials_count - specials_index); }

    if((uv_specials_list_index == 0) && (uv_hero == ST_TRUE)) { display_count = 4; }

    Add_Specials_Arrow_Fields((xstart + 196), (ystart - 3));

    display_index = 0;

    ypos = ystart;

    for(itr = 0; itr < display_count; itr++)
    {
        xpos = xstart;
        
        if((display_count > 4) && (itr > 3))
        {
            xpos += 107;
            if(itr == 4) { ypos = ystart; }
        }

        if(specials_list->flags[(specials_index + itr)] == -99)  /* 'Special' is 'Item' */
        {
            uv_item_icon_fields[display_index] = Add_Picture_Field(xpos, ypos, (SAMB_ptr)specials_list->picts[(specials_index + itr)], cnst_ZeroString_10, ST_UNDEFINED);
            /* CLAUDE */ uv_item_desc_fields[display_index] = Add_Hidden_Field((xpos + 19), (ypos + 5), (xpos + 93), (ypos + 13), cnst_ZeroString_10, ST_UNDEFINED);
            display_index++;
        }
        else
        {
            uv_special_icon_fields[itr] = Add_Picture_Field(xpos, ypos, (SAMB_ptr)specials_list->picts[(specials_index + itr)], cnst_ZeroString_10,  specials_list->helps[(specials_index + itr)]);
            /* CLAUDE */ uv_special_desc_fields[itr] = Add_Hidden_Field((xpos + 19), (ypos + 5), (xpos + 93), (ypos + 13), cnst_ZeroString_10, specials_list->helps[(specials_index + itr)]);
            uv_specials_fields_ability_flags[itr] = specials_list->flags[(specials_index + itr)];
        }
        ypos += 17;
    }

}


// WZD o072p12
void Set_Specials_List_Help(struct s_UV_List * specials_list, int16_t specials_count, int16_t specials_index)
{
    int16_t display_count;
    int16_t itr;
    int16_t display_index;

    display_index = specials_index;

    if(uv_multipage != ST_TRUE)
    {
        /* CLAUDE */  /* the two TODO lines are ported below: 0x46 / 0x50 are entries 7 / 8 (10-byte entries), offset by display_index */
        // TODO  _help_entries.help_idx + 0x46 + (display_index * sizeof(struct s_HELP_ENTRY)] = ST_UNDEFINED;
        // TODO  _help_entries.help_idx + 0x50 + (display_index * sizeof(struct s_HELP_ENTRY)] = ST_UNDEFINED;
        // *((int16_t *)&_help_entries.help_07 + (display_index * sizeof(struct s_HELP_ENTRY))) = ST_UNDEFINED;
        // *((int16_t *)&_help_entries.help_08 + (display_index * sizeof(struct s_HELP_ENTRY))) = ST_UNDEFINED;
        _help_entries[(7 + display_index)].help_idx = ST_UNDEFINED;
        _help_entries[(8 + display_index)].help_idx = ST_UNDEFINED;
    }

    display_count = 8;

    if((uv_specials_list_index + display_count) > specials_count) { display_count = (specials_count - uv_specials_list_index); }

    if((uv_specials_list_index == 0) && (uv_hero == ST_TRUE)) { display_count = 4; }

    for(itr = 0; itr < 12; itr++)
    {
        _help_entries[(11 + (display_index + itr))].help_idx = ST_UNDEFINED;
    }

    for(itr = 0; itr < display_count; itr++)
    {
        if(specials_list->flags[(uv_specials_list_index + itr)] == -99)
        {
            if(specials_list->helps[(uv_specials_list_index + itr)] < 0)  /* ¿ negative for item slot type help ? */
            {
                _help_entries[(11 + (display_index + itr))].help_idx = abs(specials_list->helps[(uv_specials_list_index + itr)]);
            }
        }
        else
        {
            if((uv_specials_list_index == 0) && (uv_hero == ST_TRUE))
            {
                _help_entries[(11 + (display_index + itr))].help_idx = specials_list->helps[(uv_specials_list_index + itr)];
            }
            else
            {
                _help_entries[(15 + (display_index + itr))].help_idx = specials_list->helps[(uv_specials_list_index + itr)];
            }
        }
    }

}


// WZD o072p13
void Add_Specials_Arrow_Fields(int16_t xstart, int16_t ystart)
{
    unitview_up_button = INVALID_FIELD;
    unitview_dn_button = INVALID_FIELD;

    if(uv_multipage == ST_TRUE)
    {
        // /* CLAUDE */ unitview_up_button = Add_Button_Field(xstart, ystart,        cnst_ZeroString_10, unitview_up_arrow_seg, "U", ST_UNDEFINED);
        /* CLAUDE */ unitview_up_button = Add_Button_Field(xstart, ystart,        cnst_ZeroString_10, unitview_up_arrow_seg, cnst_HOTKEY_U__UnitStat, ST_UNDEFINED);
        /* CLAUDE */ unitview_dn_button = Add_Button_Field(xstart, (ystart + 63), cnst_ZeroString_10, unitview_down_arrow_seg, cnst_HOTKEY_D_4, ST_UNDEFINED);
    }

}

// WZD o072p14
void Clear_Specials_List_Fields(void)
{
    int16_t itr = 0;

    for(itr = 0; itr < 8; itr++)
    {
        uv_special_icon_fields[itr] = INVALID_FIELD;
        uv_special_desc_fields[itr] = INVALID_FIELD;
        uv_specials_fields_ability_flags[itr]  = INVALID_FIELD;
    }

    unitview_up_button = INVALID_FIELD;
    unitview_dn_button = INVALID_FIELD;

    for(itr = 0; itr < 3; itr++)
    {
        uv_item_icon_fields[itr] = INVALID_FIELD;
        uv_item_desc_fields[itr] = INVALID_FIELD;
    }

}


// WZD o072p15
void Evaluate_Specials_List_Input(int16_t input_field_idx, int16_t * display_count)
{

    if(input_field_idx == unitview_dn_button)
    {
        Play_Left_Click();

        if((uv_specials_list_index == 0) && (uv_hero == ST_TRUE)) { uv_specials_list_index += 4; }
        else { uv_specials_list_index += 8; }

        if(uv_specials_list_index >= uv_specials_list_count) { uv_specials_list_index = 0; }
    }

    if(input_field_idx == unitview_up_button)
    {
        Play_Left_Click();

        if((uv_specials_list_index == 0) && (uv_hero == ST_TRUE))
        {
            uv_specials_list_index = ((((uv_specials_list_count - 4) / 8) * 8) + 4);
            if((uv_specials_list_index != 4) && (uv_specials_list_index == uv_specials_list_count)) { uv_specials_list_index -= 8; }
        }
        else
        {
            uv_specials_list_index -= 8;
        }

        /* OGBUG  paging up from the first page of a non-hero list: 0 - 8 = -8, so the index becomes (count / 8) * 8, which equals count when count is a multiple of 8 (16, 24, ...), and the page shown is empty */
        if(uv_specials_list_index < 0)
        {
            if((uv_specials_list_index == -4) && (uv_hero == ST_TRUE)) { uv_specials_list_index = 0; }
            else { uv_specials_list_index = ((uv_specials_list_count / 8) * 8); }
        }
    }

    *display_count = 8;

    if((uv_specials_list_index + *display_count) > uv_specials_list_count) { *display_count = (uv_specials_list_count - uv_specials_list_index); }

    if((uv_specials_list_index == 0) && (uv_hero == ST_TRUE)) { *display_count = 4; }

}


// WZD o072p16
void Get_Melee_Type_Icon(int16_t melee_type, int16_t * icon_idx)
{
    if(melee_type > 0)
    {
        if(melee_type == 2) { *icon_idx = 3; }
        else if(melee_type == 3) { *icon_idx = 2; }
        else if(melee_type == 4) { *icon_idx = 4; }
        else { *icon_idx = 0; }
    }
    else
    {
        *icon_idx = 0;
    }
}


// WZD o072p17
void Get_Ranged_Type_Icon(int16_t ranged_type, int16_t * icon_idx)
{
    switch(ranged_type)
    {
        case rat_Rock:
        case rat_Cannon:
        case rat_Sling:
        case rat_Unknown:
        {
            *icon_idx = 6;
        } break;
        case rat_Lightning:
        case rat_Fireball:
        case rat_Sorcery:
        case rat_Deathbolt:
        case rat_Icebolt:
        case rat_Pr_Shaman:
        case rat_Drow:
        case rat_Sprite:
        case rat_Nat_Bolt:
        {
            *icon_idx = 1;
        } break;
        case srat_Thrown:
        {
            *icon_idx = 8;
        } break;
        case srat_FireBreath:
        case srat_Lightning:
        case srat_StoneGaze:
        {
            *icon_idx = 7;
        } break;
        default:
        {
            *icon_idx = 5;
        } break;
    }
}
// WZD o072p18
void Setup_Hire_Unit_View(int16_t unit_idx, int16_t specials_list_count)
{

    uv_specials_list_index = 0;
    uv_multipage = ST_FALSE;
    uv_specials_list_count = specials_list_count;
    uv_hero = ST_FALSE;

    if(_UNITS[unit_idx].Hero_Slot != -1)
    {
        uv_hero = ST_TRUE;
        uv_specials_list_index = 4;
        m_hero_portrait_seg = Far_Reload_Next(portrait_lbx_file, _unit_type_table[_UNITS[unit_idx].type].hero_portrait, _screen_seg);
    }

    if((uv_hero == ST_TRUE) && (uv_specials_list_count > 4)) { uv_multipage = ST_TRUE; }

    if(uv_specials_list_count > 8) { uv_multipage = ST_TRUE; }

    uv_fill_base = ST_FALSE;

}

// WZD o072p19
void Setup_Product_Unit_View(int16_t specials_count)
{
    uv_specials_list_index = 0;

    uv_multipage = ST_FALSE;

    uv_specials_list_count = specials_count;

    uv_hero = ST_FALSE;

    uv_fill_base = ST_FALSE;

}
