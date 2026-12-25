/*
    Armies Screen

    WIZARDS.EXE
        ovr066
    
    MoO2:
        Module: ¿ Fleet Screen ?
*/

#include "../../STU/src/STU_GARB.h"  /* Stack_Garbage_Range() */  /* CLAUDE */
#include "../../STU/src/STU_LOG.h"
#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/paragrph.h"  /* Get_Paragraph_Max_Width(), Print_Paragraph() */
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/Util.h"

#include "CITYCALC.h"
#include "../../MoX/src/Help.h"
#include "ItemScrn.h"
#include "MainScr.h"
#include "MainScr_Maps.h"
#include "MOM_SCR.h"
#include "RACETYPE.h"
#include "UNITTYPE.h"   // WTFMATE
#include "UnitView.h"

#include "../../ext/stu_compat.h"

#include <string.h>

#include "ArmyList.h"



/*
Army List Screen Background

ARMYLIST.LBX
    Entries: 9
    Type:    0  ("Pictures")

Name        Description
ARMYLIST    armylist backgrnd
ARMYLBUT    armylist up but
ARMYLBUT    armylist down but
ARMLBUT2    armylist items bu
ARMLBUT2    armylist ok but
HEROBACK    hero background
HEROBAC2    hero outline
HEROBUT4    hero alchemy butt
HEROBUT4    hero ok butt

*/




// ¿ BEGIN: ArmyList Screen - Initialized Data ?

// WZD dseg:3244
char armylist_hotkey_NUL[] = "";
// char armylist_hotkey_NUL[] = "";
// WZD dseg:3245
char cnst_HOTKEY_I_2[] = "I";
// WZD dseg:3247
char cnst_HOTKEY_O_4[] = "O";
// WZD dseg:3249
char cnst_HOTKEY_Esc5[] = "\x1B";
// WZD dseg:324B
char cnst_HOTKEY_U_3[] = "U";
// WZD dseg:324D
char cnst_HOTKEY_D_3[] = "D";
// WZD dseg:324F
char aTheArmiesOf[] = "The Armies Of ";
// WZD dseg:325E
char cnst_Upkeep[] = "UPKEEP";
// WZD dseg:3265
char cnst_ARMYLIST_File2[] = "ARMYLIST";
// WZD dseg:326E
char cnst_PORTRAIT_File[] = "PORTRAIT";
/* CLAUDE */ char str_space__ovr075[] = " ";  /* tail-merged at aTheArmiesOf + 0Dh */
// WZD dseg:3277 00                                              db    0
// WZD dseg:3278 05 07 0A 0B 0D 0E                               NoSide_Explores db SCT_BottomLeft or SCT_TopRight
// WZD dseg:3278                                                                                         ; DATA XREF: TILE_ExploreCorners+Dvo

// ¿ END: ArmyList Screen - Initialized Data ?





// WZD dseg:956E 00 00                                           mirror_screen_background_seg dw 0           ; DATA XREF: Load_Main_Screen_Pictures+35Fvw ...

// WZD dseg:9570
// ; 2 frame image (normal - clicked)
SAMB_ptr armylist_ok_button_seg;
// WZD dseg:9572
// ; 2 frame image (normal - clicked)
SAMB_ptr armylist_items_button_seg;
// WZD dseg:9574
// ; 2 frame image (normal - clicked)  ; should use dseg:9510
SAMB_ptr armylist_down_button_seg;
// WZD dseg:9576
// ; 2 frame image (normal - clicked)  ; should use dseg:9512
SAMB_ptr armylist_up_button_seg;
// WZD dseg:9578
SAMB_ptr armylist_background_seg;

// WZD dseg:957A 00 00 00 00 00 00 00 00 00 00 00 00             item_slot_icons_seg@ ISLT_ICONS <0>      ; DATA XREF: GFX_Swap_AppendItems+A3vw ...
// WZD dseg:957A                                                                                         ; array of 6 appended reserved EMM headers in
// WZD dseg:957A                                                                                         ; GFX_Swap_Seg, each with one item slot image
// WZD dseg:9586 00 00                                           IMG_ItemScrn_Ok@ dw 0                   ; DATA XREF: ITEM_ScreenRedraw+3D6vr ...
// WZD dseg:9586                                                                                         ; 2 frame image (normal - clicked)
// WZD dseg:9588 00 00                                           IMG_ItemScrn_Alch@ dw 0                 ; DATA XREF: ITEM_ScreenRedraw+3AEvr ...
// WZD dseg:9588                                                                                         ; 2 frame image (normal - clicked)
// WZD dseg:958A 00 00                                           IMG_ItemScrn_HeroBr@ dw 0               ; DATA XREF: ITEM_ScreenRedraw+9Cvr ...
// WZD dseg:958C 00 00                                           IMG_ItemScrn_BG@ dw 0                   ; DATA XREF: Items_Screen+2Fvr ...
// WZD dseg:958E 00 00                                           profile_gem dw 0                        ; DATA XREF: Magic_Screen_Load_Pictures+BFvw ...



// WZD dseg:95F2 00 00                                           goto_booty_icon dw 0                    ; DATA XREF: Load_Main_Screen_Pictures+371vw ...

// WZD dseg:95F4
/*
shared with 'Item Screen'
*/
SAMB_ptr hero_portraits_seg[6];

// WZD dseg:9600 00 00 00 00                                     TBL_TERRSTAT_EMS@ dd 0                  ; allocated in the overland djikstra patch





// WZD o066p01
void Army_List_Screen(void)
{
    
    int16_t hotkey_esc_fld = 0;
    int16_t no_active_stack = 0;
    int16_t y2 = 0;
    int16_t x2 = 0;
    int16_t y1 = 0;
    int16_t x1 = 0;
    int16_t screen_changed = 0;
    int16_t button_armylist_items = 0;
    int16_t button_armylist_ok = 0;
    int16_t hotkey_d = 0;
    int16_t hotkey_u = 0;
    int16_t button_armylist_down_left = 0;
    int16_t button_armylist_up_left = 0;
    int16_t button_armylist_down_right = 0;
    int16_t button_armylist_up_right = 0;
    int16_t scanned_field = 0;
    int16_t leave_screen_flag = 0;
    int16_t input_field_idx = 0;
    int16_t itr = 0;
    int16_t itr_hero_portraits = 0;
    Load_Army_List_Screen();
    armylist_start_x = 77;
    armylist_start_y = 24;
    armylist_hero_portrait_start_x = 12;
    armylist_hero_portrait_start_y = 5;
    armylist_hero_portrait_column_2_y = 5;
    armylist_hero_portrait_column_2_x = 168;
    Build_Army_List();
    list_first_item = 0;
    Update_Army_List();
    Deactivate_Auto_Function();
    Assign_Auto_Function(Draw_Army_List_Screen, 1);
    Set_Input_Delay(1);
    no_active_stack = ST_FALSE;
    if(_unit_stack_count == 0) { no_active_stack = ST_TRUE; }
    Draw_Army_List_Reduced_Map();
    armylist_upkeep_gold = Player_Armies_Gold_Upkeep(_current_player_idx);
    armylist_upkeep_mana = Player_Mana_Upkeep(_current_player_idx);
    armylist_upkeep_food = Player_Armies_Food_Upkeep(_current_player_idx);
    Draw_Palette(armylist_up_button_seg);
    Refresh_Palette();
    Clear_Palette_Changes(0, 243);
    Set_Palette_Changes(0, 255);
    Update_Glass_Remap_Block_Range(0, 1);
    Deactivate_Help_List();
    Set_Army_List_Screen_Help_List();
    armylist_item_scanned_field = 0;  /* the first unit in the list (an index into list_armies[]) */
    leave_screen_flag = ST_FALSE;
    while(leave_screen_flag == ST_FALSE)
    {
        Mark_Time();
        Clear_Fields();
        Add_Army_List_Fields();
        button_armylist_items = Add_Button_Field(273, 163, armylist_hotkey_NUL, armylist_items_button_seg, cnst_HOTKEY_I_2, ST_UNDEFINED);
        button_armylist_ok = Add_Button_Field(273, 182, armylist_hotkey_NUL, armylist_ok_button_seg, cnst_HOTKEY_O_4, ST_UNDEFINED);
        hotkey_esc_fld = Add_Hot_Key(cnst_HOTKEY_Esc5);
        if(list_first_item == 0)
        {
            hotkey_u = INVALID_FIELD;
            button_armylist_up_right = INVALID_FIELD;
            button_armylist_up_left = INVALID_FIELD;
        }
        else
        {
            hotkey_u = Add_Hot_Key(cnst_HOTKEY_U_3);
            button_armylist_up_right = Add_Button_Field(250, 26, armylist_hotkey_NUL, armylist_up_button_seg, armylist_hotkey_NUL, ST_UNDEFINED);
            button_armylist_up_left = Add_Button_Field(  60, 26, armylist_hotkey_NUL, armylist_up_button_seg, armylist_hotkey_NUL, ST_UNDEFINED);
        }
        // YayNay Army List Scroll Down
        if(((list_first_item + 6) == m_army_list_count) || (list_item_count == m_army_list_count))
        {
            hotkey_d = INVALID_FIELD;
            button_armylist_down_right = INVALID_FIELD;
            button_armylist_down_left = INVALID_FIELD;
        }
        else
        {
            hotkey_d = Add_Hot_Key(cnst_HOTKEY_D_3);
            button_armylist_down_right = Add_Button_Field(250, 139, armylist_hotkey_NUL, armylist_down_button_seg, armylist_hotkey_NUL, ST_UNDEFINED);
            button_armylist_down_left = Add_Button_Field(  60, 139, armylist_hotkey_NUL, armylist_down_button_seg, armylist_hotkey_NUL, ST_UNDEFINED);
        }
        input_field_idx = Get_Input();
        scanned_field = Scan_Input();  /* "highlighted unit" */
        /*
            Leave Screen
        */
        if((input_field_idx == button_armylist_ok) || (input_field_idx == hotkey_esc_fld))
        {
            Play_Left_Click();
            leave_screen_flag = ST_TRUE;
            current_screen = scr_Main_Screen;
            o062p01_empty_function(_current_player_idx);
            if(no_active_stack == ST_TRUE) { _unit_stack_count = 0; }
            else { Select_Unit_Stack(_current_player_idx, &_map_x, &_map_y, _map_plane, _UNITS[_unit].wx, _UNITS[_unit].wy); }
        }
        /*
            Items Button
        */
        if(input_field_idx == button_armylist_items)
        {
            Play_Left_Click();
            leave_screen_flag = ST_TRUE;
            item_pool_item_idx = ST_UNDEFINED;
            current_screen = scr_Item_Screen;
        }
        /*
            Scroll Up
        */
        if( (input_field_idx == button_armylist_up_right) || (input_field_idx == button_armylist_up_left) || (input_field_idx == hotkey_u) )
        {
            Play_Left_Click();
            if(list_first_item != 0)
            {
                list_first_item--;
                Update_Army_List();
                screen_changed = ST_TRUE;
            }
        }
        /*
            Scroll Down
        */
        if( (input_field_idx == button_armylist_down_right) || (input_field_idx == button_armylist_down_left) || (input_field_idx == hotkey_d) )
        {
            Play_Left_Click();
            if((list_first_item + 6) < m_army_list_count)
            {
                list_first_item++;
                Update_Army_List();
                screen_changed = ST_TRUE;
            }
        }
        /*
            left-click army list unit
        */
        for(itr = 0; itr < m_armies_list_field_count; itr++)
        {
            if(m_armies_list_fields[itr] == input_field_idx)
            {
                Play_Left_Click();
                { int16_t _prev_unit_dbg = _unit; _unit = list_armies[itr];
                  LOG_INFO(LOG_CAT_GENERAL, "[_unit ASSIGN] %d -> %d", _prev_unit_dbg, _unit); }
                _map_plane  = _UNITS[_unit].wp;
                Select_Unit_Stack(_current_player_idx, &_map_x, &_map_y, _map_plane, _UNITS[_unit].wx, _UNITS[_unit].wy);
                if(all_units_moved == ST_TRUE) { all_units_moved = ST_FALSE; }
                _active_world_x = _UNITS[_unit].wx;
                _active_world_y = _UNITS[_unit].wy;
                leave_screen_flag = ST_TRUE;
                current_screen = scr_Main_Screen;
                break;
            }
        }
        /*
            right-click army list unit
        */
        for(itr = 0; itr < m_armies_list_field_count; itr++)
        {
            if(-(m_armies_list_fields[itr]) == input_field_idx)
            {
                Deactivate_Help_List();
                Get_Army_List_Figure_XY(itr, &x1, &y1, &x2, &y2);
                Map_Unit_Statistics_Popup(list_armies[itr], x1, y1, x2, y2);
                Assign_Auto_Function(Draw_Army_List_Screen, 1);
                Load_Army_List_Screen();
                Build_Army_List();
                Update_Army_List();
                Draw_Army_List_Reduced_Map();
                Set_Input_Delay(1);
                armylist_upkeep_gold = Player_Armies_Gold_Upkeep(_current_player_idx);
                armylist_upkeep_mana = Player_Mana_Upkeep(_current_player_idx);
                armylist_upkeep_food = Player_Armies_Food_Upkeep(_current_player_idx);
                Deactivate_Help_List();
                Set_Army_List_Screen_Help_List();
                screen_changed = ST_TRUE;
                Set_Army_List_Count();
                break;
            }
        }
        /*
            scanned army list unit
        */
        for(itr = 0; itr < m_armies_list_field_count; itr++)
        {
            if(m_armies_list_fields[itr] == scanned_field)
            {
                armylist_item_scanned_field = itr;
                break;
            }
        }
        /*
            scanned hero portrait
        */
        for(itr_hero_portraits = 0; itr_hero_portraits < armylist_hero_portrait_count; itr_hero_portraits++)
        {
            if(armylist_hero_portrait_fields[itr_hero_portraits] == scanned_field)
            {
                armylist_item_scanned_field = Goto_Army_List_Unit(armylist_hero_portrait_unit_indices[itr_hero_portraits]);
                break;
            }
        }
        /*
            left-click hero portrait
        */
        for(itr = 0; itr < armylist_hero_portrait_count; itr++)
        {
            if(armylist_hero_portrait_fields[itr] == input_field_idx)
            {
                Play_Left_Click();
                { int16_t _prev_unit_dbg = _unit; _unit = _players[_current_player_idx].Heroes[itr].unit_idx;
                  LOG_INFO(LOG_CAT_GENERAL, "[_unit ASSIGN] %d -> %d", _prev_unit_dbg, _unit); }
                _map_plane  = _UNITS[_unit].wp;
                Select_Unit_Stack(_current_player_idx, &_map_x, &_map_y, _map_plane, _UNITS[_unit].wx, _UNITS[_unit].wy);
                if(all_units_moved == ST_TRUE) { all_units_moved = ST_FALSE; }
                leave_screen_flag = ST_TRUE;
                current_screen = scr_Main_Screen;
                break;
            }
        }
        /*
            right-click hero portrait
        */
        for(itr = 0; itr < armylist_hero_portrait_count; itr++)
        {
            if(-(armylist_hero_portrait_fields[itr]) == input_field_idx)
            {
                Deactivate_Help_List();
                Get_Army_List_Hero_XY(itr, &x1, &y1, &x2, &y2);
                Map_Unit_Statistics_Popup(armylist_hero_portrait_unit_indices[itr], x1, y1, x2, y2);
                Assign_Auto_Function(Draw_Army_List_Screen, 1);
                Load_Army_List_Screen();
                Build_Army_List();
                Update_Army_List();
                Draw_Army_List_Reduced_Map();
                armylist_upkeep_gold = Player_Armies_Gold_Upkeep(_current_player_idx);
                armylist_upkeep_mana = Player_Mana_Upkeep(_current_player_idx);
                armylist_upkeep_food = Player_Armies_Food_Upkeep(_current_player_idx);
                Deactivate_Help_List();
                Set_Army_List_Screen_Help_List();
                Set_Army_List_Count();
                screen_changed = ST_TRUE;
                break;
            }
        }
        if((leave_screen_flag == ST_FALSE) && (screen_changed == ST_FALSE))
        {
            Draw_Army_List_Screen();
            Toggle_Pages_Effect();
            Release_Time(1);
        }
        screen_changed = ST_FALSE;
    }
    Clear_Palette_Changes(0, 255);
    Set_Palette_Changes(0, 223);
    Update_Glass_Remap_Darken_Block();
    Deactivate_Auto_Function();
    Deactivate_Help_List();
    Reset_Window();
    Clear_Fields();
}


// WZD o066p02
void Draw_Army_List_Screen(void)
{
    uint8_t colors1[6] = { 0, 0, 0, 0, 0, 0 };
    uint8_t colors2[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t unit_race = 0;
    int16_t hero_unit_idx = 0;
    int16_t scanned_unit_idx = 0;
    int16_t unit_enchantment_count = 0;
    int16_t unit_type = 0;
    int16_t list_armies_idx = 0;
    int16_t y2 = 0;
    int16_t x2 = 0;
    int16_t y1 = 0;
    int16_t x1 = 0;
    int16_t itr_units = 0;
    int16_t itr_colors = 0;
    int16_t itr_hero_portraits = 0;
    int16_t itr_stacks = 0;
    int16_t itr_unit_enchantment_count = 0;
    int16_t hero_slot = 0;
    int16_t print_y_offset = 0;
    int16_t unit_idx = 0;

    Set_Army_List_Count();

    Set_Page_Off();

    Copy_Back_To_Off();

    /*
        BEGIN: Print Title
    */
    stu_strcpy(temp_string1, aTheArmiesOf);
    stu_strcat(temp_string1, _players[_current_player_idx].name);
    for(itr_colors = 0; itr_colors < 5; itr_colors++)
    {
        colors1[itr_colors] = 237;
    }
    Set_Remap_Font_Style(4, &colors1[0]);
    Print_Centered(162, 9, temp_string1);
    Print_Centered(161, 9, temp_string1);
    Print_Centered(162, 8, temp_string1);
    for(itr_colors = 0; itr_colors < 5; itr_colors++)
    {
        colors1[itr_colors] = 238;
    }
    Set_Remap_Font_Style(4, &colors1[0]);
    Print_Centered(161, 7, temp_string1);
    Print_Centered(160, 8, temp_string1);
    for(itr_colors = 0; itr_colors < 5; itr_colors++)
    {
        colors1[itr_colors] = 239;
    }
    Set_Remap_Font_Style(4, &colors1[0]);
    Print_Centered(161, 8, temp_string1);
    colors2[0] = 236;
    colors2[1] = 177;
    colors2[2] = 178;
    colors2[3] = 177;
    colors2[4] = 176;
    Set_Remap_Font_Style(4, &colors2[0]);
    Print_Centered(160, 7, temp_string1);
    /*
        END: Print Title
    */

    Set_Outline_Color(231);
    colors2[0] = 236;
    colors2[1] = 129;
    colors2[2] = 129;
    Set_Remap_Font_Style(1, &colors2[0]);
    Set_Font_Style_Shadow_Down(1, 15, 0, 0);

    Print_Integer_Centered(45, 173, armylist_upkeep_gold);
    Print_Integer_Centered(45, 183, armylist_upkeep_mana);
    Print_Integer_Centered(45, 192, armylist_upkeep_food);
    Print_Centered(30, 162, cnst_Upkeep);

    /*
        Up Arrows
    */
    if((list_first_item == 0) && (m_army_list_count > 6))
    {
        Set_Animation_Frame(armylist_up_button_seg, 1);
        Draw(250, 26, armylist_up_button_seg);
        Set_Animation_Frame(armylist_up_button_seg, 1);
        Draw(60, 26, armylist_up_button_seg);
    }
    else
    {
        Set_Animation_Frame(armylist_up_button_seg, 0);
        Draw(250, 26, armylist_up_button_seg);
        Set_Animation_Frame(armylist_up_button_seg, 0);
        Draw(60, 26, armylist_up_button_seg);
    }

    /*
        Down Arrows
    */
    if((m_army_list_count > NUM_ARMY_LIST) && (((NUM_ARMY_LIST + list_first_item) == m_army_list_count) || (list_item_count == m_army_list_count)))
    {
        Set_Animation_Frame(armylist_down_button_seg, 1);
        Draw(250, 139, armylist_down_button_seg);
        Set_Animation_Frame(armylist_down_button_seg, 1);
        Draw(60, 139, armylist_down_button_seg);
    }
    else
    {
        Set_Animation_Frame(armylist_down_button_seg, 0);
        Draw(250, 139, armylist_down_button_seg);
        Set_Animation_Frame(armylist_down_button_seg, 0);
        Draw(60, 139, armylist_down_button_seg);
    }

    Draw(273, 163, armylist_items_button_seg);

    Draw(273, 182, armylist_ok_button_seg);

    if(m_army_list_count <= NUM_ARMY_LIST)
    {
        _help_entries[12].help_idx = ST_UNDEFINED;
        _help_entries[13].help_idx = ST_UNDEFINED;
        _help_entries[14].help_idx = ST_UNDEFINED;
        _help_entries[15].help_idx = ST_UNDEFINED;
    }

    scanned_unit_idx = list_armies[armylist_item_scanned_field];

    Set_Outline_Color(240);

    /*
        Hero Portraits
    */
    for(itr_hero_portraits = 0; itr_hero_portraits < NUM_HEROES; itr_hero_portraits++)
    {
        hero_unit_idx = _players[_current_player_idx].Heroes[itr_hero_portraits].unit_idx;
        if((hero_unit_idx > ST_UNDEFINED) && (_UNITS[hero_unit_idx].owner_idx != ST_UNDEFINED))
        {
            Get_Army_List_Hero_XY(itr_hero_portraits, &x1, &y1, &x2, &y2);

            Draw(x1, y1, hero_portraits_seg[itr_hero_portraits]);

            colors2[0] = 236;
            colors2[1] = 129;
            colors2[2] = 129;
            Set_Remap_Font_Style(0, &colors2[0]);
            Set_Font_Style_Shadow_Down(0, 15, 0, 0);
            Set_Font_LF(0);
            Set_Font_Spacing_Width(1);
            Print_Centered(x1 + 15, y1 + 37, _players[_current_player_idx].Heroes[itr_hero_portraits].name);
            _help_entries[(6 + itr_hero_portraits)].help_idx = ST_UNDEFINED;
        }
        else
        {
            _help_entries[(6 + itr_hero_portraits)].help_idx = HLP_EMPTY_HERO_SLOT;
        }
    }

    Set_Outline_Color(231);

    /*
        BEGIN:  Armies, Units
    */
    list_armies_idx = 0;

    for(itr_stacks = 0; itr_stacks < list_item_count; itr_stacks++)
    {
        for(itr_units = 0; itr_units < armylist_list_item_count[itr_stacks]; itr_units++)
        {
            x1 = armylist_start_x + (18 * itr_units);
            y1 = armylist_start_y + (22 * itr_stacks);

            if(list_armies_idx == armylist_item_scanned_field)
            {
                Gradient_Fill((x1 + 1), (y1 + 2), (x1 + 19), (y1 + 16), 15, 1, ST_NULL, ST_NULL, ST_NULL);
            }

            Draw_Unit_Status_Figure(x1, y1, list_armies[list_armies_idx], 1);

            list_armies_idx++;
        }
    }
    /*
        END:  Armies, Units
    */

    Cycle_Unit_Enchantment_Animation();

    /*
        BEGIN:  Scanned Unit Info
    */
    {
        if(m_army_list_count > 0)
        {
            unit_type = _UNITS[scanned_unit_idx].type;
            hero_slot = _UNITS[scanned_unit_idx].Hero_Slot;
            if(hero_slot != ST_UNDEFINED)
            {
                stu_strcpy(temp_string1, _players[_current_player_idx].Heroes[_UNITS[scanned_unit_idx].Hero_Slot].name);
            }
            else
            {
                if((_unit_type_table[unit_type].Attribs_1 & 0x8000) == 0)  /* enum ATTRIB_1 Std_Unit */
                {
                    /* "Standard Units" */
                    stu_strcpy(temp_string1, *(_unit_type_table[unit_type].name));
                }
                else
                {
                    /* Race-Specific Units */
                    unit_race = _unit_type_table[unit_type].race_type;
                    if(unit_race < 15)
                    {
                        // stu_strcpy(temp_string1, *_race_type_table[unit_race].name);
                        /* HACK */ stu_strcpy(temp_string1, ((unit_race < NUM_RACES) ? *_race_type_table[unit_race].name : _race_type_names[unit_race]));  /* race 14 (rt_Standard) indexes one entry past the 14-entry table; in the OG that word is rtn14, the pointer to "", so read _race_type_names[14] ("") instead of running off the array */
                    }
                    else
                    {
                        /* Summoned Units */
                        stu_strcpy(temp_string1, _race_type_names[unit_race]);
                    }
                    stu_strcat(temp_string1, str_space__ovr075);
                    stu_strcat(temp_string1, *(_unit_type_table[unit_type].name));
                }
            }
            Set_Outline_Color(231);
            colors2[0] = 236;
            colors2[1] = 129;
            colors2[2] = 129;
            Set_Remap_Font_Style(1, &colors2[0]);
            Set_Font_Style_Shadow_Down(1, 15, 0, 0);
            String_To_Upper(temp_string1);
            Print_Centered(188, 161, temp_string1);
            Get_Unit_Enchantment_Names(scanned_unit_idx, &armylist_unit_enchantment_names[0], &unit_enchantment_count);
            if(unit_enchantment_count > 0)
            {
                Set_Font_Style_Shadow_Down(1, 15, 0, 0);
                SETMAX(unit_enchantment_count, 4);
                for(itr_unit_enchantment_count = 0; itr_unit_enchantment_count < unit_enchantment_count; itr_unit_enchantment_count++)
                {
                    if(unit_enchantment_count < 4) { print_y_offset = 7; }
                    else { print_y_offset = 6; }
                    Print(144, 172 + (print_y_offset * itr_unit_enchantment_count), armylist_unit_enchantment_names[itr_unit_enchantment_count]);
                }
            }
            Set_Outline_Color(0);
            Draw_Army_List_Reduced_Map();
        }
    }
    /*
        END:  Scanned Unit Info
    */

}


// WZD o066p03
/*
    armylist_fields[] field_idx for each Unit
    armylist_hero_portrait_fields[] field_idx for each Hero Portrait
    ¿ armylist_row_fields[] field_idx for each Row/Item List ?
*/
void Add_Army_List_Fields(void)
{
    int16_t x1 = 0;
    int16_t y1 = 0;
    int16_t x2 = 0;
    int16_t y2 = 0;
    int16_t hero_unit_idx = 0;
    int16_t itr_list_item_count = 0;
    int16_t itr_armylist_list_item_count = 0;
    int16_t itr_num_hero_portrait = 0;
    int16_t itr_stacks = 0;
    int16_t itr_units = 0;

    m_armies_list_field_count = 0;

    Set_Army_List_Count();

    /*
        iter over the count of armies
            iter over the count of units in each army
    */
    for(itr_stacks = 0; itr_stacks < list_item_count; itr_stacks++)
    {
        for(itr_units = 0; itr_units < armylist_list_item_count[itr_stacks]; itr_units++)
        {
            x1 = armylist_start_x + (18 * itr_units) + 1;
            y1 = armylist_start_y + (22 * itr_stacks) + 1;
            x2 = x1 + 18;  /* unit figure icon width */
            y2 = y1 + 15;  /* unit figure icon height */
            m_armies_list_fields[m_armies_list_field_count] = Add_Hidden_Field(x1, y1, x2, y2, armylist_hotkey_NUL, ST_UNDEFINED);
            m_armies_list_field_count++;
        }
    }

    /*
        armylist_row_fields
        ¿ may be here just to *block* clicks ?
    */
    armylist_row_count = 0;
    for(itr_list_item_count = 0; itr_list_item_count < list_item_count; itr_list_item_count++)
    {
        x1 = armylist_start_x + 1;
        y1 = armylist_start_y + (22 * itr_list_item_count) + 1;
        x2 = x1 + 162;  /* armies list row width  (9 * 18) (MAX_STACK * unit figure icon width) */
        y2 = y1 + 15;   /* armies list row height (unit figure icon height) */
        armylist_row_fields[armylist_row_count] = (unsigned char)Add_Hidden_Field(x1, y1, x2, y2, armylist_hotkey_NUL, ST_UNDEFINED);
        armylist_row_count++;
    }

    /*
        armylist_hero_portrait_fields
    */
    armylist_hero_portrait_count = NUM_HERO_PORTRAIT;
    for(itr_num_hero_portrait = 0; itr_num_hero_portrait < NUM_HERO_PORTRAIT; itr_num_hero_portrait++)
    {
        hero_unit_idx = _players[_current_player_idx].Heroes[itr_num_hero_portrait].unit_idx;
        if( (hero_unit_idx <= ST_UNDEFINED) || (_UNITS[hero_unit_idx].owner_idx == ST_UNDEFINED) )
        {
            armylist_hero_portrait_fields[itr_num_hero_portrait] = INVALID_FIELD;
            armylist_hero_portrait_unit_indices[itr_num_hero_portrait] = ST_UNDEFINED;
        }
        else
        {
            Get_Army_List_Hero_XY(itr_num_hero_portrait, &x1, &y1, &x2, &y2);
            armylist_hero_portrait_fields[itr_num_hero_portrait] = Add_Hidden_Field(x1, y1, x2, y2, armylist_hotkey_NUL, ST_UNDEFINED);
            armylist_hero_portrait_unit_indices[itr_num_hero_portrait] = _players[_current_player_idx].Heroes[itr_num_hero_portrait].unit_idx;
        }
    }

}


// WZD o066p04
void Get_Army_List_Figure_XY(int16_t armylist_idx, int16_t * x1, int16_t * y1, int16_t * x2, int16_t * y2)
{
    int16_t var_4;
    int16_t var_2;
    int16_t row;
    int16_t item_count;

    row = 0;
    
    item_count = armylist_list_item_count[row];

    var_2 = 0;

    while(var_2 == 0)
    {
        if(item_count > armylist_idx)
        {
            item_count = (item_count - armylist_list_item_count[row]);
            var_4 = (armylist_idx - item_count);
            item_count = var_4;
            *x1 = (armylist_start_x + (item_count * 18) - 1);
            *y1 = (armylist_start_y + (row * 22) - 1);
            *x2 = (*x1 + 18);
            *y2 = (*y1 + 16);
            var_2 = 1;
        }
        else
        {
            row++;
            item_count += armylist_list_item_count[row];
        }
    }

}


// WZD o066p05
void Draw_Army_List_Reduced_Map(void)
{
    int16_t unit_world_x;
    int16_t unit_world_y;
    int16_t unit_world_p;
    /* OGBUG  no count test: with an empty list the minimap position is read from whatever list_armies[armylist_item_scanned_field] holds */
    // unit_world_x = _UNITS[list_armies[armylist_item_scanned_field]].wx;
    // unit_world_y = _UNITS[list_armies[armylist_item_scanned_field]].wy;
    // unit_world_p = _UNITS[list_armies[armylist_item_scanned_field]].wp;
    /* HACK */  /* CLAUDE */  /* with no army the near-buffer word is stale: in-range stand-in for the unit index, drawn once (the OG reads the same word three times), so ReMoM does not index _UNITS out of range */
    int16_t list_unit_idx = ((m_army_list_count == 0) ? Stack_Garbage_Range(0, (MAX_UNIT_COUNT - 1)) : list_armies[armylist_item_scanned_field]);
    unit_world_x = _UNITS[list_unit_idx].wx;
    unit_world_y = _UNITS[list_unit_idx].wy;
    unit_world_p = _UNITS[list_unit_idx].wp;
    Draw_List_Reduced_Map(ARMYLIST_REDUCED_MAP_X, ARMYLIST_REDUCED_MAP_Y, ARMYLIST_REDUCED_MAP_W, ARMYLIST_REDUCED_MAP_H, unit_world_p, unit_world_x, unit_world_y);
}


// WZD o066p06
/*
    loops through m_armies_list_field_count[] to match unit_idx
    three branches back to top of loop, but just fall-throughs
    sets list_first_item to 0 on first run through
    ¿ (only) calls Update_Army_List(), because it changes list_first_item ?
    ¿ branch around list_first_item is to avoid changing the screen if the hero unit is already displayed ?
    so, runs thorugh current list
    then, restarts from the beginning

    calls Update_Army_List()
        calls Set_Army_List_Count(), which uses list_first_item to set list_item_count
        uses list_item_count to iterate through armylist_list_item_count
        uses list_first_item to while indexing into armylist_world_?_1000
        updates list_armies[]

*/
/*
    moves army list view to show scanned hero portrait unit
    returns index of list_armies[]
*/
int16_t Goto_Army_List_Unit(int16_t unit_idx)
{
    int16_t list_armies_itr;
    int16_t found_unit_flag;
    int16_t itr;
    int16_t first_time_done;
    first_time_done = ST_FALSE;
    found_unit_flag = ST_FALSE;
    /* OGBUG  this loop has no exit other than finding unit_idx in list_armies[]; a unit that is in no row (e.g., an in-tower unit whose wp differs from its row's: Build_Army_List() merges it into that row, but Update_Army_List() matches wp exactly) is never found, list_first_item keeps increasing past m_army_list_count, and the screen hangs */
    while(found_unit_flag == ST_FALSE)
    {
        for(itr = 0; itr < m_armies_list_field_count; itr++)
        {
            if(list_armies[itr] == unit_idx)
            {
                list_armies_itr = itr;
                found_unit_flag = ST_TRUE;
                break;
            }
        }
        if(found_unit_flag == ST_FALSE)
        {
            if(first_time_done == ST_FALSE)
            {
                list_first_item = 0;
                first_time_done = ST_TRUE;
            }
            else
            {
                list_first_item++;
                /* HACK */  /* CLAUDE */  // the OG reads m_armies_wx/wy/wp[list_first_item + n] past their 1000-byte allocations here; ReMoM wraps list_first_item so the reads stay in bounds (the loop still does not end)
                if((list_first_item + NUM_ARMY_LIST) > 1000) { list_first_item = 0; }
            }
            Update_Army_List();
        }
    }
    return list_armies_itr;
}


// WZD o066p07
void Build_Army_List(void)
{
    int16_t itr_units = 0;
    int16_t itr_armylist_army_count = 0;
    int16_t same_stack = 0;
    armylist_unit_count = 0;  /* OGBUG: dead store -- armylist_unit_count is counted here and read nowhere */
    m_army_list_count = 0;
    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        if(_UNITS[itr_units].owner_idx == _current_player_idx)
        {
            armylist_unit_count++;  /* OGBUG: dead store -- see above */
            same_stack = ST_UNDEFINED;
            for(itr_armylist_army_count = 0; itr_armylist_army_count < m_army_list_count; itr_armylist_army_count++)
            {
                if(
                    (_UNITS[itr_units].wx == m_armies_wx[itr_armylist_army_count])
                    &&
                    (_UNITS[itr_units].wy == m_armies_wy[itr_armylist_army_count])
                    &&
                    (
                        (_UNITS[itr_units].wp == m_armies_wp[itr_armylist_army_count])
                        ||
                        (_UNITS[itr_units].in_tower == ST_TRUE)
                    )
                )
                {
                    same_stack = ST_TRUE;
                    break;
                }
            }
            if(same_stack == ST_UNDEFINED)
            {
                m_armies_wx[m_army_list_count] = _UNITS[itr_units].wx;
                m_armies_wy[m_army_list_count] = _UNITS[itr_units].wy;
                m_armies_wp[m_army_list_count] = _UNITS[itr_units].wp;
                m_army_list_count++;
            }
        }
    }
}


// WZD o066p08
// ¿ ~== Update_Col_List() ?
/*

called from Goto_Army_List_Unit(), after changing list_first_item
which could change list_item_count, in the call to Set_Army_List_Count()

*/
void Update_Army_List(void)
{
    int16_t list_armies_idx;
    int16_t itr_list_item_count;
    int16_t itr_units;

    Set_Army_List_Count();

    list_armies_idx = 0;  /* count of units in the army */

    for(itr_list_item_count = 0; itr_list_item_count < list_item_count; itr_list_item_count++)
    {
        armylist_list_item_count[itr_list_item_count] = 0;

        for(itr_units = 0; itr_units < _units; itr_units++)
        {
            if(
                (_UNITS[itr_units].owner_idx == _current_player_idx)
                &&
                (_UNITS[itr_units].wx == m_armies_wx[(list_first_item + itr_list_item_count)])
                &&
                (_UNITS[itr_units].wy == m_armies_wy[(list_first_item + itr_list_item_count)])
                &&
                (_UNITS[itr_units].wp == m_armies_wp[(list_first_item + itr_list_item_count)])
            )
            {
                list_armies[list_armies_idx] = itr_units;  // ¿ ~== unit_idx ? Yup. SEE: 'left-click army list unit'
                list_armies_idx++;
                armylist_list_item_count[itr_list_item_count]++;
            }
        }
    }

}


// WZD o066p09
// ~== Set_City_List_Count()
/*
    sets list item count to max of 6 or army count
    (expects list_first_item and m_army_list_count to already be set)
*/
void Set_Army_List_Count(void)
{
    /* OGBUG  first + 6 capped at 6 is always 6, so the count ignores list_first_item: after a unit is dismissed while the list is scrolled to the bottom, list_item_count stays min(6, m_army_list_count) and the last row(s) past the end show stale stacks */
    list_item_count = NUM_ARMY_LIST + list_first_item;
    SETMAX(list_item_count, NUM_ARMY_LIST);
    SETMAX(list_item_count, m_army_list_count);
}



// WZD o066p10
void Load_Army_List_Screen(void)
{
    int16_t itr = 0;
    int16_t hero_unit_idx = 0;
    int16_t hero_portrait_lbx_entry_num = 0;

    m_armies_wx = Allocate_First_Block_Near(1000);  // 1000 is one byte per unit of 1000 unit count max
    m_armies_wy = Allocate_Next_Block_Near(1000);   // 1000 is one byte per unit of 1000 unit count max
    m_armies_wp = Allocate_Next_Block_Near(1000);   // 1000 is one byte per unit of 1000 unit count max

    armylist_list_item_count = Allocate_Next_Block_Near(54);  // one unit count byte per list row: NUM_ARMY_LIST (6) rows, so 6 of the 54 bytes are used

    list_armies = (int16_t *)Allocate_Next_Block_Near(108);

    temp_string1 = (char *)Allocate_Next_Block_Near(100);

    for(itr = 0; itr < 20; itr++)
    {
        armylist_unit_enchantment_names[itr] = (char *)Allocate_Next_Block_Near(20);
    }

    m_armies_list_fields = (int16_t *)Allocate_Next_Block_Near(108);

    armylist_hero_portrait_fields = (int16_t *)Allocate_Next_Block_Near(12);        // 6 2-byte values
    armylist_hero_portrait_unit_indices = (int16_t *)Allocate_Next_Block_Near(12);  // 6 2-byte values
    armylist_row_fields = Allocate_Next_Block_Near(12);  // one field index byte per list row: NUM_ARMY_LIST (6) rows in 12 bytes

    Set_Page_Off();

    /* CLAUDE */ armylist_background_seg = Far_Reload(cnst_ARMYLIST_File2, 0, _screen_seg);

    Draw(0, 0, armylist_background_seg);

    Copy_Off_To_Back();

    /* CLAUDE */ armylist_up_button_seg    = Far_Reload(cnst_ARMYLIST_File2, 1, _screen_seg);
    /* CLAUDE */ armylist_down_button_seg  = Far_Reload_Next(cnst_ARMYLIST_File2, 2, _screen_seg);
    /* CLAUDE */ armylist_items_button_seg = Far_Reload_Next(cnst_ARMYLIST_File2, 3, _screen_seg);
    /* CLAUDE */ armylist_ok_button_seg    = Far_Reload_Next(cnst_ARMYLIST_File2, 4, _screen_seg);

    for(itr = 0; itr < NUM_HERO_PORTRAIT; itr++)
    {
        hero_unit_idx = _players[_current_player_idx].Heroes[itr].unit_idx;

        if((hero_unit_idx > -1) && (_UNITS[hero_unit_idx].owner_idx != ST_UNDEFINED))
        {
            /* CLAUDE */ hero_portraits_seg[itr] = Far_Reload_Next(cnst_PORTRAIT_File, _unit_type_table[_UNITS[hero_unit_idx].type].hero_portrait, _screen_seg);
        }
    }

    _reduced_map_seg = Allocate_Next_Block(_screen_seg, 153);  // 153 PR, 2448 B;  ¿ only needs 49 * 33 = 1617 ? ¿ allocating for 60 * 40 = 2400 + 3 16-byte SAMB headers ?

}


// WZD o066p11
/*
Prints the string as a paragraph.
If it does not fit in max_width (Get_Paragraph_Max_Width() < 1), it is cut in half instead: the first half, with a hyphen, at (x, y), and the second half at (x, y + line_height).
OGBUG: dead code -- no caller
*/
void Print_Hyphenated_Paragraph(int16_t x, int16_t y, int16_t max_width, int16_t line_height, int16_t print_type, char * string)
{
    char half_string[12] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t second_half_length = 0;
    int16_t paragraph_width = 0;
    int16_t first_half_length = 0;
    int16_t itr = 0;

    paragraph_width = Get_Paragraph_Max_Width(max_width, string, print_type);

    if(paragraph_width < 1)
    {
        first_half_length = ((int16_t)strlen(string) / 2);

        second_half_length = ((int16_t)strlen(string) - first_half_length);

        for(itr = 0; itr < first_half_length; itr++)
        {
            half_string[itr] = string[itr];
        }

        half_string[first_half_length] = '-';
        half_string[(first_half_length + 1)] = '\0';

        Print_Paragraph(x, y, max_width, half_string, print_type);

        for(itr = 0; itr < second_half_length; itr++)
        {
            half_string[itr] = string[(first_half_length + itr)];
        }

        half_string[second_half_length] = '\0';

        Print_Paragraph(x, (y + line_height), max_width, half_string, print_type);
    }
    else
    {
        Print_Paragraph(x, y, max_width, string, print_type);
    }
}


// WZD o066p12
void Get_Army_List_Hero_XY(int16_t hero_portrait_num, int16_t * x1, int16_t * y1, int16_t * x2, int16_t * y2)
{
    *x1 = armylist_hero_portrait_start_x + ((hero_portrait_num % 2) * 265);
    *y1 = armylist_hero_portrait_start_y + ((hero_portrait_num / 2) *  51);
    *x2 = *x1 + 32;
    *y2 = *y1 + 32;
}
