/*
    ¿ ~== City (Screen) Util / Misc ?

    WIZARDS.EXE
        ovr055

*/

#ifdef STU_DEBUG
#include "../../STU/src/STU_DBG.h"
#endif
#include "../../STU/src/STU_GARB.h"  /* Stack_Garbage() */  /* CLAUDE */  /* outside STU_DEBUG: the HACK stand-ins are in Release too */

#include "../../ext/stu_compat.h"

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOX_BASE.h"
#include "../../MoX/src/TEXTBOX.h"  /* COL_HLP_Titles, COL_HLP_Text */
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/Util.h"
#include "../../MoX/src/random.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_T4.h"

#include "CONQUEST.h"
#include "MainScr.h"
#include "MainScr_Maps.h"
#include "NEXTTURN.h"
#include "RACETYPE.h"
#include "Explore.h"
#include "../../MoX/src/MOM_DEF.h"
#include "UNITTYPE.h"
#include "CityScr.h"
#include "../../MoX/src/Help.h"
#include "ProdScr.h"
#include "UnitMove.h"
#include "WZD_o059.h"
#include "WZD_o143.h"
#include "CITYCALC.h"
#include "CITYSCAP.h"

#include <assert.h>
#include <string.h>     /* memcpy() memset(), stu_strcat(), stu_strcpy(), stricmp() */
#include <stdlib.h>

#include "../../ext/stu_compat.h"

#include "City_ovr55.h"



// WZD dseg:2C9A                                                 BEGIN:  ovr055 - Initialized Data

// WZD dseg:2C9A
char reload_lbx_file__ovr055[] = "RELOAD";

// WZD dseg:2CA0
char str_empty_string__ovr055[] = "";

// WZD dseg:2CA1
char str_hotkey_ESC__ovr055[] = "\x1B";

// WZD dseg:2CA3
char str_hotkey_X__ovr055[] = "X";

// WZD dseg:2CA5
char str_City[] = "city";

// WZD dseg:2CAA
char str_hotkey_Y__ovr055[] = "Y";

// WZD dseg:2CAC
char str_Plane[] = "plane";

// WZD dseg:2CB2
char str_TurnOffSpell_1__ovr055[] = "Do you wish to turn off the \x02";

// WZD dseg:2CD0
char str_TurnOffSpell_2__ovr055[] = "\x01 spell?";

// WZD dseg:2CD9
char str_Sp_Of_Sp[] = " of ";

// WZD dseg:2CDE
char str_Units__ovr055[] = "Units";

// WZD dseg:2CE4
char str_NoReport[] = "No Report";

// WZD dseg:2CEE
char str_Destroyed[] = "Destroyed";

// WZD dseg:2CF8
char str_Nightshade[] = "Nightshade";

// WZD dseg:2D03
char str_Genitive_NoS[] = "\x27";

// WZD dseg:2D05
char str_Genitive_S[] = "\x27s";

// WZD dseg:2D08
char help_lbx_file__ovr055[] = "HELP";

// WZD dseg:2D0D
char str_listdat_lbx_file__ovr055[] = "LISTDAT";

// WZD dseg:2D15
char str_hotkey_M__ovr055[] = "M";

// WZD dseg:2D17 46 6F 6F 64 00                                  cnst_Food db 'Food',0
char str_Food__ovr055[] = "Food";

// WZD dseg:2D1C 20 28 52 65 70 6C 61 63 65 64 29 00             aReplaced db ' (Replaced)',0
char str_Replaced__ovr055[] = " (Replaced)";

// WZD dseg:2D28 50 72 6F 64 75 63 74 69 6F 6E 00                aProduction_0 db 'Production',0
char str_Production__ovr055[] = "Production";

// WZD dseg:2D33 42 75 69 6C 64 69 6E 67 20 4D 61 69 6E 74 65 6E+aBuildingMaintenance db 'Building Maintenance',0
char str_BuildingMaintenance__ovr055[] = "Building Maintenance";

// WZD dseg:2D48 4D 6F 72 65 00                                  aMore db 'More',0
char str_More__ovr055[] = "More";

// WZD dseg:2D4D 47 6F 6C 64 00                                  cnst_Gold db 'Gold',0                   ; could use dseg:2ac5
char str_Gold__ovr055[] = "Gold";

// WZD dseg:2D52 4D 61 67 69 63 61 6C 20 50 6F 77 65 72 00       aMagicalPower db 'Magical Power',0
char str_MagicalPower__ovr055[] = "Magical Power";

// WZD dseg:2D60 2D 00                                           asc_39800 db '-',0
char str_Minus__ovr055[] = "-";

// WZD dseg:2D62 53 70 65 6C 6C 20 52 65 73 65 61 72 63 68 00    aSpellResearch db 'Spell Research',0
char str_SpellResearch__ovr055[] = "Spell Research";


// WZD dseg:2D71 00                                              align 2

// WZD dseg:2D71                                                 END:  ovr055 - Initialized Data



// WZD dseg:BFE8                                                 BEGIN:  ovr055 - Uninitialized Data

// WZD dseg:BFE8
int16_t * m_troop_fields;

// WZD dseg:BFEA
int16_t * m_troops;

// WZD dseg:BFEC
int16_t m_troop_count;

// WZD dseg:BFEE
int16_t y_start;

// WZD dseg:BFF0
int16_t x_start;

// WZD dseg:BFF0                                                 END:  ovr055 - Uninitialized Data




/*
    WIZARDS.EXE  ovr055
*/

// WZD o55p01
void Enemy_City_Screen(void)
{
    int16_t y1 = 0;
    int16_t x1 = 0;
    int16_t hotkey_X = 0;
    int16_t full_screen_ESC_field = 0;
    int16_t screen_changed = 0;
    int16_t leave_screen = 0;
    int16_t itr_troops = 0;  // _SI_
    int16_t itr = 0;  // _SI_
    int16_t input_field_idx = 0;  // _DI_

    Clear_Fields();

    Set_Page_Off();

    Copy_On_To_Off_Page();

    Copy_Off_To_Back();

    PageFlip_FX();

    Set_Mouse_List(1, mouse_list_default);

    Deactivate_Auto_Function();

    Assign_Auto_Function(Enemy_City_Screen_Draw, 1);

    x_start = 60;

    y_start = 0;

    Deactivate_Help_List();

    Set_Enemy_City_Screen_Help_List();

    Enemy_City_Screen_Load();

    Player_Army_At_Square(_CITIES[_city_idx].wx, _CITIES[_city_idx].wy, _CITIES[_city_idx].wp, _CITIES[_city_idx].owner_idx, &m_troop_count, &m_troops[0]);

    for(itr_troops = 0; itr_troops < m_troop_count; itr_troops++)
    {
        if(Unit_Has_Invisibility(m_troops[itr_troops]) == ST_TRUE)
        {
            Clear_Structure(itr_troops, (uint8_t *)&m_troops[0], 2, m_troop_count);
            m_troop_count--;
        }
    }


    // RELOAD.LBX, 026  ENEMYCIT
    _enemy_city_seg = LBX_Reload(reload_lbx_file__ovr055, 26, _screen_seg);

    Do_Build_City_Enchantment_List();

    Do_City_Calculations(_city_idx);

    city_screen_scanned_field = ST_UNDEFINED;

    cityscape_bldg_count = 0;

    Clear_Fields();

    Set_Input_Delay(1);

    screen_changed = ST_FALSE;
    leave_screen = ST_FALSE;

    while(leave_screen == ST_FALSE)
    {
        Mark_Time();

        Clear_Fields();

        City_Add_Fields_City_Enchantments((x_start + 139), (y_start + 51));

        Cityscape_Add_Fields();

        for(itr_troops = 0; itr_troops < m_troop_count; itr_troops++)
        {

            x1 = (x_start +  5 + ((itr_troops % 6) * 22));
            y1 = (y_start + 52 + ((itr_troops / 6) * 20));

            m_troop_fields[itr_troops] = Add_Hidden_Field(x1, y1, (x1 + 19), (y1 + 18), str_empty_string__ovr055, ST_UNDEFINED);
        }

        full_screen_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_hotkey_ESC__ovr055, ST_UNDEFINED);

        hotkey_X = Add_Hot_Key(str_hotkey_X__ovr055);

        input_field_idx = Get_Input();

        city_screen_scanned_field = Scan_Input();


        if(input_field_idx == hotkey_X)
        {

            PSTRM(0, 0, _city_idx, str_City);  // "city"

            PSTRM(0, 1, _CITIES[_city_idx].wx, str_hotkey_X__ovr055);  // "X"

            PSTRM(0, 2, _CITIES[_city_idx].wy, str_hotkey_Y__ovr055);  // "Y"

            PSTRM(0, 2, _CITIES[_city_idx].wp, str_Plane);  // "plane"

            for(itr = 0; itr < 20; itr++)
            {

                ST_PSTR(itr, 4, _CITIES[_city_idx].bldg_status[itr]);
                
            }

            for(itr = 20; itr < 36; itr++)
            {

                ST_PSTR((itr - 20), 5, _CITIES[_city_idx].bldg_status[itr]);

            }

        }


        if(abs(input_field_idx) == full_screen_ESC_field)
        {
            Play_Left_Click();
            leave_screen = ST_TRUE;
        }


        for(itr_troops = 0; itr_troops < m_troop_count; itr_troops++)
        {
            if(m_troop_fields[itr_troops] == input_field_idx)
            {
                Play_Left_Click();
                leave_screen = ST_UNDEFINED;
            }
        }


        for(itr = 0; itr < city_cityscape_field_count; itr++)
        {
            if(city_cityscape_fields[itr] == input_field_idx)
            {
                Play_Left_Click();
                leave_screen = ST_UNDEFINED;
            }
        }


        /*
            BEGIN:  City Enchantment List  (=== ¿ City_Screen() ?, Enemy_City_Screen(), Outpost_Screen)
        */
        {
            for(itr = 0; itr < city_enchantment_display_count; itr++)
            {
                if(
                    (city_enchantment_fields[itr] == input_field_idx)
                    &&
                    (city_enchantment_owner_list[(city_enchantment_display_first + itr)] == _current_player_idx)
                )
                {
                    Play_Left_Click();
                    Deactivate_Help_List();
                    stu_strcpy(GUI_String_1, str_TurnOffSpell_1__ovr055);
                    stu_strcat(GUI_String_1, _city_enchantment_names[city_enchantment_list[(city_enchantment_display_first + itr)]]);
                    stu_strcat(GUI_String_1, str_TurnOffSpell_2__ovr055);
                    if(Confirmation_Box(GUI_String_1) == ST_TRUE)
                    {
                        
                        Turn_Off_City_Enchantment(_city_idx, city_enchantment_list[(city_enchantment_display_first + itr)]);

                        Build_City_Enchantment_List(_city_idx, &city_enchantment_list[0], &city_enchantment_owner_list[0], &city_enchantment_list_count);
                        city_enchantment_display_scroll_flag = ST_FALSE;
                        if(city_enchantment_list_count > 6)
                        {
                            city_enchantment_display_scroll_flag = ST_TRUE;
                        }
                        else
                        {
                            city_enchantment_display_first = 0;
                        }
                    }
                    Deactivate_Auto_Function();
                    Assign_Auto_Function(Enemy_City_Screen_Draw, 1);
                    screen_changed = ST_TRUE;
                    Reset_Map_Draw();
                    Deactivate_Help_List();
                    Set_Enemy_City_Screen_Help_List();
                }
            }
        }
        /*
            END:  City Enchantment List  (=== ¿ City_Screen() ?, Enemy_City_Screen(), Outpost_Screen)
        */


        if(input_field_idx == city_up_button)
        {
            Play_Left_Click();
            city_enchantment_display_first -= 6;
            if(city_enchantment_display_first < 0)
            {
                /* OGBUG  (count / 6) * 6 is one page past the end when the count is a multiple of 6 (12, 18, 24): City_Add_Fields_City_Enchantments then resets the empty page to 0, so 'previous' on the first page stays there; City_Screen() adds 'first >= count -> count - 6' */
                city_enchantment_display_first = ((city_enchantment_list_count / 6) * 6);
            }
            screen_changed = ST_TRUE;
        }


        if(input_field_idx == city_dn_button)
        {
            Play_Left_Click();
            city_enchantment_display_first += 6;
            // if(city_enchantment_display_first > city_enchantment_list_count)
            if(city_enchantment_display_first >= city_enchantment_list_count)  /* CLAUDE */  /* REBUG */  /* asm: cmp ax, [city_enchantment_list_count] / jl (keep) */
            {
                city_enchantment_display_first = 0;
            }
            screen_changed = ST_TRUE;
        }


        if((leave_screen == ST_FALSE) && (screen_changed == ST_FALSE))
        {
            Copy_Back_To_Off();
            Enemy_City_Screen_Draw();
            PageFlip_FX();
            Release_Time(1);
        }
        screen_changed = ST_FALSE;
    }

    _page_flip_effect = pfe_Dissolve;
    Deactivate_Auto_Function();
    Deactivate_Help_List();
    Reset_Window();
    Clear_Fields();

}


// WZD o55p02
void Enemy_City_Screen_Draw(void)
{
    int16_t unit_window_y = 0;
    int16_t unit_window_x = 0;
    uint8_t colors[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t unit_type = 0;
    int16_t itr = 0;  // _SI_

    // TODO  mov     [_help_entries.help_01.entry_idx], (HLP_BARBARIAN_TOWNSFOLK + _CITIES[_city_idx].race)
    // TODO  mov     [_help_entries.help_02.entry_idx], HLP_ENCHANTMENTS_City
    // TODO  mov     [_help_entries.help_03.entry_idx], HLP_CITY_SCAPE_2

    // for(itr = 0; itr < city_cityscape_field_count; itr++)
    // {
    //     if(city_cityscape_fields[itr] == city_screen_scanned_field)
    //     {
    //         if(cityscape_bldg_fields[itr].field_bldg_idx < bt_NUM_BUILDINGS)
    //         {
    //             // TODO  mov     [_help_entries.help_03.entry_idx], (HLP_GUISE + cityscape_bldg_fields[itr].bldg_idx)
    //         }
    //         else
    //         {
    //             // TODO  mov     [_help_entries.help_03.entry_idx], (HLP_LAND_SIZE + cityscape_bldg_fields[itr].bldg_idx)
    //         }
    //     }
    // }

    // for( itr = 0; itr < 6; itr++)
    // {
    //     // TODO  mov     [_help_entries[itr].help_05.entry_idx+bx], ST_UNDEFINED
    // }

    // if(city_enchantment_display_count > 0)
    // {
    //     // TODO  mov     [_help_entries.help_02.entry_idx], ST_UNDEFINED
    //     for(itr = 0; itr < city_enchantment_display_count; itr++)
    //     {
    //         // TODO  mov     [_help_entries[itr].help_05.entry_idx+bx], City_Enchantment_HelpIdx(city_enchantment_list[(city_enchantment_display_first + itr)]);
    //     }
    // }
    /* BEGIN:   REBUG */
    /* BEGIN:   CLAUDE */
    /* asm: the help entries were not ported; the scanned-building test is bldg_idx >= 100 (LAND_SIZE) first, jl to GUISE, and the loop exits on the match (jmp short loc_4A996) */
    _help_entries[1].help_idx = (HLP_BARBARIAN_TOWNSFOLK + _CITIES[_city_idx].race);
    _help_entries[2].help_idx = HLP_ENCHANTMENTS_City;
    _help_entries[3].help_idx = HLP_CITY_SCAPE_2;
    for(itr = 0; itr < city_cityscape_field_count; itr++)
    {
        if(city_cityscape_fields[itr] == city_screen_scanned_field)
        {
            if(cityscape_bldg_fields[itr].field_bldg_idx >= bt_NUM_BUILDINGS) { _help_entries[3].help_idx = (cityscape_bldg_fields[itr].field_bldg_idx + HLP_LAND_SIZE); }
            else { _help_entries[3].help_idx = (cityscape_bldg_fields[itr].field_bldg_idx + HLP_GUISE); }
            break;
        }
    }
    for(itr = 0; itr < 6; itr++)
    {
        _help_entries[(5 + itr)].help_idx = ST_UNDEFINED;
    }
    if(city_enchantment_display_count > 0)
    {
        _help_entries[2].help_idx = ST_UNDEFINED;
        for(itr = 0; itr < city_enchantment_display_count; itr++)
        {
            _help_entries[(5 + itr)].help_idx = City_Enchantment_HelpIdx(city_enchantment_list[(city_enchantment_display_first + itr)]);
        }
    }
    /* END:     CLAUDE */
    /* END:     REBUG */


    Reset_Window();
    Set_Page_Off();


    Draw((x_start - 1), y_start, _enemy_city_seg);

    Set_Font_Style_Shadow_Down(5, 5, 0, 0);
    Set_Font_Spacing_Width(1);
    Set_Outline_Color(0);
    stu_strcpy(GUI_String_1, _city_size_names[_CITIES[_city_idx].size]);
    stu_strcat(GUI_String_1, str_Sp_Of_Sp);
    stu_strcpy(GUI_String_2, _CITIES[_city_idx].name);
    stu_strcat(GUI_String_1, GUI_String_2);
    Print_Centered((x_start + 106), (y_start + 3), GUI_String_1);

    colors[0] = 190;
    colors[1] = 179;
    Set_Font_Colors_15(0, &colors[0]);
    Set_Outline_Color(19);
    Set_Font_Style_Shadow_Down(1, 15, 0, 0);
    Print((x_start + 6), (y_start + 19), *_race_type_table[_CITIES[_city_idx].race].name);
    Print((x_start + 6), 43, str_Units__ovr055);  // "Units"

    City_Screen_Draw_Population_Row(_city_idx, (x_start + 4), (y_start + 27));

    // TODO  mov     [_help_entries.help_04.entry_idx], HLP_CITY_GARRISONS
    /* CLAUDE */ /* REBUG */ _help_entries[4].help_idx = HLP_CITY_GARRISONS;  /* asm: mov [_help_entries.help_04.help_idx], HLP_CITY_GARRISONS */

    Set_Font_Spacing_Width(1);

    if(Check_Square_Scouted(_CITIES[_city_idx].wx, _CITIES[_city_idx].wy, _CITIES[_city_idx].wp) == ST_TRUE)
    {
        for(itr = 0; itr < m_troop_count; itr++)
        {
            if(m_troop_fields[itr] == city_screen_scanned_field)
            {
                unit_type = _UNITS[m_troops[itr]].type;
                Print((x_start + 36), 43, *_unit_type_table[unit_type].name);
            }
        }
        
        unit_window_x = (x_start + 5);

        unit_window_y = (y_start + 52);

        for(itr = 0; itr < m_troop_count; itr++)
        {
            Draw_Unit_StatFig((unit_window_x + ((itr % 6) * 22)), (unit_window_y + ((itr / 6) * 20)), m_troops[itr], 1);
        }

        Cycle_Unit_Enchantment_Animation();
    }
    else
    {
        // TODO  mov     [_help_entries.help_04.entry_idx], HLP_NO_REPORT
        /* CLAUDE */ /* REBUG */ _help_entries[4].help_idx = HLP_NO_REPORT;  /* asm: mov [_help_entries.help_04.help_idx], HLP_NO_REPORT */
        Print((x_start + 54), (y_start + 64), str_NoReport);  // "No Report"
    }

    City_Screen_Draw_City_Enchantments((x_start + 139), (y_start + 51));

    Cityscape_Window(_city_idx, (x_start + 4), (y_start + 101), 0, ST_UNDEFINED);

    // BUGBUG  Dasm looks like Cityscape_Draw_Scanned_Building_Name(_CITIES[_city_idx].owner_idx, x_start, city_screen_scanned_field);
    /* CLAUDE */  // Not a bug: the asm pushes owner_idx, x_start, scanned_field in that order, so the first parameter is scanned_field; the call below matches.
    Cityscape_Draw_Scanned_Building_Name(city_screen_scanned_field, x_start, _CITIES[_city_idx].owner_idx);

}


// WZD o55p03
void Enemy_City_Screen_Load(void)
{

    GUI_String_1 = (char *)Near_Allocate_First(80);

    GUI_String_2 = (char *)Near_Allocate_Next(80);

    city_enchantment_list = (int16_t *)Near_Allocate_Next(52);  // 26 2-byte values

    city_enchantment_owner_list = (int16_t *)Near_Allocate_Next(52);  // 26 2-byte values

    city_enchantment_fields = (int16_t *)Near_Allocate_Next(52);  // 26 2-byte values

    city_cityscape_fields = (byte_ptr)Near_Allocate_Next(72);  // 36 2-byte values

    city_population_row_fields = (int16_t *)Near_Allocate_Next(40);  // 20 2-byte values

    m_troops = (int16_t *)Near_Allocate_Next(18);  // 9 2-byte values

    m_troop_fields = (int16_t *)Near_Allocate_Next(18);  // 9 2-byte values

}


// WZD o55p04
void Cityscape_Draw_Scanned_Building_Name(int16_t scanned_field, int16_t x_start, int16_t owner_idx)
{
    char string[LEN_BUILDING_NAME_26] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t x2 = 0;
    int16_t itr = 0;  // _SI_
    int16_t x1 = 0;  // _DI_

    if(owner_idx == ST_UNDEFINED)
    {
        return;
    }

    x2 = 175;

    if(x_start == 1)
    {
        x1 = 38;
    }
    else
    {
        x1 = (x_start + 38);
        x2 = (x_start + 175);
    }

    for(itr = 0; itr < city_cityscape_field_count; itr++)
    {
        assert(cityscape_bldg_fields[itr].field_bldg_idx >= bt_Barracks);
        assert(cityscape_bldg_fields[itr].field_bldg_idx <= bt_Altar_Of_Battle);

        if(city_cityscape_fields[itr] != scanned_field)
        {
            continue;
        }

        if(cityscape_bldg_fields[itr].field_bldg_idx < bt_Summoning_Circle)
        {
            if(_CITIES[_city_idx].bldg_status[cityscape_bldg_fields[itr].field_bldg_idx] == bs_Removed)
            {
                if(
                    (cityscape_bldg_fields[itr].field_print_sx > x1)
                    &&
                    (cityscape_bldg_fields[itr].field_print_sx <= x2)
                )
                {
                    Set_Font_Style_Outline(1, 2, 0, 0);
                }
                else
                {
                    Set_Font_Style_Outline(0, 2, 0, 0);
                    Set_Font_Spacing_Width(1);
                }
                Set_Alias_Color(166);
                Set_Outline_Color(0);
                Print_Centered((cityscape_bldg_fields[itr].field_print_sx + 1), cityscape_bldg_fields[itr].field_print_sy, str_Destroyed);  // "Destroyed"
                Print_Centered((cityscape_bldg_fields[itr].field_print_sx + 1), (cityscape_bldg_fields[itr].field_print_sy + 6), bldg_data_table[cityscape_bldg_fields[itr].field_bldg_idx].name);
            }
            else
            {
                if(
                    (cityscape_bldg_fields[itr].field_print_sx > x1)
                    &&
                    (cityscape_bldg_fields[itr].field_print_sx <= x2)
                )
                {
                    Set_Font_Style_Outline(1, 0, 0, 0);
                }
                else
                {
                    Set_Font_Style_Outline(0, 0, 0, 0);
                    Set_Font_Spacing_Width(1);
                }
                Set_Alias_Color(8);
                Set_Outline_Color(0);
                Print_Centered((cityscape_bldg_fields[itr].field_print_sx + 1), (cityscape_bldg_fields[itr].field_print_sy + 6), bldg_data_table[cityscape_bldg_fields[itr].field_bldg_idx].name);
            }
        }
        else  /* (cityscape_bldg_fields[itr].field_bldg_idx >= bt_Summoning_Circle) */
        {
            Set_Font_Style_Outline(1, 0, 0, 0);
            if(
                (cityscape_bldg_fields[itr].field_print_sx <= x1)
                ||
                (cityscape_bldg_fields[itr].field_print_sx > x2)
            )
            {
                    Set_Font_Style_Outline(0, 0, 0, 0);
                    Set_Font_Spacing_Width(1);
            }
            Set_Alias_Color(8);
            Set_Outline_Color(0);
            
            if(cityscape_bldg_fields[itr].field_bldg_idx == bt_Fortress)
            {
                stu_strcpy(string, _players[owner_idx].name);
                Possessive(&string[0]);
                Print_Centered((cityscape_bldg_fields[itr].field_print_sx + 1), (cityscape_bldg_fields[itr].field_print_sy - 4), string);
                Print_Centered((cityscape_bldg_fields[itr].field_print_sx + 1), (cityscape_bldg_fields[itr].field_print_sy + 3), _magic_building_names[(cityscape_bldg_fields[itr].field_bldg_idx - bt_NUM_BUILDINGS)]);
            }
            else
            {
                Print_Centered((cityscape_bldg_fields[itr].field_print_sx + 1), (cityscape_bldg_fields[itr].field_print_sy + 3), _magic_building_names[(cityscape_bldg_fields[itr].field_bldg_idx - bt_NUM_BUILDINGS)]);
            }

        }

    }

}

// WZD o55p05
// drake178: CTY_CreateEmpty()
/*
; if there aren't 99 cities yet, clear the next record
; and increase the total counter by one, effectively
; creating a new city (with 0-0-0 coordinates)
; returns 1 if successful, 0 otherwise
*/
int16_t Init_Outpost(void)
{
    int16_t itr = 0;  // _CX_

    if(_cities == (MAX_CITY_COUNT - 1))
    {
        return ST_FALSE;
    }

    _CITIES[_cities].race = 0;
    _CITIES[_cities].wx = 0;
    _CITIES[_cities].wy = 0;
    _CITIES[_cities].wp = 0;
    _CITIES[_cities].owner_idx = ST_UNDEFINED;
    _CITIES[_cities].size = 0;
    _CITIES[_cities].population = 0;
    _CITIES[_cities].sold_building = ST_FALSE;
    _CITIES[_cities].Pop_10s = 0;
    _CITIES[_cities].contacts = 0;
    _CITIES[_cities].construction = bt_Housing;
    _CITIES[_cities].bldg_cnt = 0;

    for(itr = 0; itr < NUM_BUILDINGS; itr++)
    {
        _CITIES[_cities].bldg_status[itr] = bs_NotBuilt;
    }


    _CITIES[_cities].bldg_status[bt_NONE] = bs_Replaced;


    _CITIES[_cities].enchantments[WALL_OF_FIRE] = ST_FALSE;
    _CITIES[_cities].enchantments[CHAOS_RIFT] = ST_FALSE;
    _CITIES[_cities].enchantments[DARK_RITUALS] = ST_FALSE;
    _CITIES[_cities].enchantments[EVIL_PRESENCE] = ST_FALSE;
    _CITIES[_cities].enchantments[CURSED_LANDS] = ST_FALSE;
    _CITIES[_cities].enchantments[PESTILENCE] = ST_FALSE;
    _CITIES[_cities].enchantments[CLOUD_OF_SHADOW] = ST_FALSE;
    _CITIES[_cities].enchantments[FAMINE] = ST_FALSE;
    _CITIES[_cities].enchantments[FLYING_FORTRESS] = ST_FALSE;
    _CITIES[_cities].enchantments[NATURE_WARD] = ST_FALSE;
    _CITIES[_cities].enchantments[SORCERY_WARD] = ST_FALSE;
    _CITIES[_cities].enchantments[CHAOS_WARD] = ST_FALSE;
    _CITIES[_cities].enchantments[LIFE_WARD] = ST_FALSE;
    _CITIES[_cities].enchantments[DEATH_WARD] = ST_FALSE;
    _CITIES[_cities].enchantments[NATURES_EYE] = ST_FALSE;
    _CITIES[_cities].enchantments[EARTH_GATE] = ST_FALSE;
    _CITIES[_cities].enchantments[STREAM_OF_LIFE] = ST_FALSE;
    _CITIES[_cities].enchantments[GAIAS_BLESSING] = ST_FALSE;
    _CITIES[_cities].enchantments[INSPIRATIONS] = ST_FALSE;
    _CITIES[_cities].enchantments[PROSPERITY] = ST_FALSE;
    _CITIES[_cities].enchantments[ASTRAL_GATE] = ST_FALSE;
    _CITIES[_cities].enchantments[HEAVENLY_LIGHT] = ST_FALSE;
    _CITIES[_cities].enchantments[CONSECRATION] = ST_FALSE;
    _CITIES[_cities].enchantments[WALL_OF_DARKNESS] = ST_FALSE;
    // _CITIES[_cities].enchantments[INSPIRATIONS] = ST_FALSE;  /* CLAUDE */  /* REBUG */  /* asm: WALL_OF_DARKNESS is followed by NIGHTSHADE */
    _CITIES[_cities].enchantments[NIGHTSHADE] = 0;  // this is a count, not (ST_FALSE || PLAYER_NUM())
    _CITIES[_cities].enchantments[ALTAR_OF_BATTLE] = ST_FALSE;
    _CITIES[_cities].enchantments[CONSECRATION] = ST_FALSE;  // BUGBUG dupe

    _CITIES[_cities].production_units = 0;
    _CITIES[_cities].Prod_Accu = 0;
    _CITIES[_cities].gold_units = 0;
    _CITIES[_cities].mana_units = 0;
    _CITIES[_cities].food_units = 0;

    _cities++;

    return ST_TRUE;

}


// WZD o55p06
// drake178: CTY_TakeOver()
void Change_City_Ownership(int16_t city_idx, int16_t player_idx)
{
    int16_t city_count = 0;
    int16_t summon_city_idx = 0;
    int16_t fortress_city_idx = 0;
    int8_t * city_enchantments = 0;
    int16_t city_owner_idx = 0;
    int16_t itr = 0;  // _DI_

    city_owner_idx = _CITIES[city_idx].owner_idx;

    city_enchantments = &_CITIES[city_idx].enchantments[0];

    // clear all enchantments belonging to the current owner
    /* OGBUG  removes only the OLD owner's enchantments: curses the conqueror himself cast on the city (Famine, Pestilence, Cursed Lands, Evil Presence, Chaos Rift ...) stay on his new city and keep costing him their upkeep */
    for(itr = 0; itr < NUM_CITY_ENCHANTMENTS; itr++)
    {
        if(city_enchantments[itr] > 0)
        {
            if((city_enchantments[itr] - 1) == city_owner_idx)
            {
                city_enchantments[itr] = 0;
            }
        }
    }

    fortress_city_idx = Player_Fortress_City(city_owner_idx);

    summon_city_idx = Player_Summon_City(city_owner_idx);

    city_count = 0;
    for(itr = 0; ((itr < _cities) && (city_count < 2)); itr++)
    {
        if(_CITIES[itr].owner_idx == city_owner_idx)
        {
            city_count++;
        }
    }

    /*
        Banish HP or CP
    */
    if(
        (city_owner_idx != NEUTRAL_PLAYER_IDX)
        &&
        (
            (city_idx == fortress_city_idx)
            ||
            (city_count < 2)
        )
    )
    {

        Resolve_Wizard_Conquest(city_owner_idx, player_idx, city_idx);

    }

    if(
        (city_idx == summon_city_idx)
        &&
        (fortress_city_idx != ST_UNDEFINED)
    )
    {
        // _players[player_idx].summon_wp = _CITIES[fortress_city_idx].wp;
        // _players[player_idx].summon_wx = _CITIES[fortress_city_idx].wx;
        // _players[player_idx].summon_wy = _CITIES[fortress_city_idx].wy;
        /* CLAUDE */  /* REBUG */  /* asm: mov [_players.summon_wp+bx], ax with bx = city_owner_idx * size s_WIZARD - the OLD owner's summoning circle moves to his fortress */
        _players[city_owner_idx].summon_wp = _CITIES[fortress_city_idx].wp;
        _players[city_owner_idx].summon_wx = _CITIES[fortress_city_idx].wx;
        _players[city_owner_idx].summon_wy = _CITIES[fortress_city_idx].wy;
    }

    if(player_idx == _current_player_idx)
    {
        /* OGBUG  the new (human) owner always explores radius 2 around the conquered city, whatever it holds: a conquered Oracle's larger scouting radius is not revealed here */
        Set_Square_Explored_Flags_Range(
_CITIES[city_idx].wx, _CITIES[city_idx].wy, _CITIES[city_idx].wp, 2);  // TODO  manifest constant for default scout range
    }

    _CITIES[city_idx].owner_idx = (int8_t)player_idx;

    _CITIES[city_idx].construction = bt_TradeGoods;

    _CITIES[city_idx].Prod_Accu = 0;

    _CITIES[city_idx].sold_building = ST_FALSE;

    Do_City_Calculations(city_idx);

    Reset_City_Road_Connection_Bitfields();

    // DONT  NOOP_Current_Player_All_City_Areas()
    NOOP_Current_Player_All_City_Areas();  /* CLAUDE */  /* REBUG */  /* asm: call j_NOOP_Current_Player_All_City_Areas */

    Reset_City_Area_Bitfields();

}

// WZD o55p07
/*
city_idx
    index into _CITIES[]
population_lost
    count of population units killed
bldg_chance
    chance of building being destroyed
bldg_list[]
    array of bldg_status, of each NUM_BUILDINGS
*/
void Apply_Damage_To_City(int16_t city_idx, int16_t population_lost, int16_t bldg_chance, int16_t bldg_list[])
{
    int16_t bldg_roll = 0;
    int16_t bldg_ctr = 0;
    int16_t itr_buildings = 0;
    if(bldg_chance > 0)
    {
        bldg_ctr = 0;
        for(itr_buildings = 1; itr_buildings < NUM_BUILDINGS; itr_buildings++)
        {
            /* OGBUG  'status >= bs_Built' includes bs_Removed (sold / destroyed this turn, cleared only at the turn end): a second damage event in the same turn can 'destroy' and list such a building again; replaced buildings (bs_Replaced) are never hit */
            if(_CITIES[city_idx].bldg_status[itr_buildings] >= bs_Built)
            {
                bldg_roll = Random(100);
                if(bldg_roll <= bldg_chance)
                {
                    if(City_Remove_Building(itr_buildings, city_idx) == ST_TRUE)
                    {
                        bldg_list[bldg_ctr] = itr_buildings;
                        bldg_ctr++;
                    }
                }
            }
        }
    }
    if(population_lost > 0)
    {
        _CITIES[city_idx].population -= population_lost;
    }
    _CITIES[city_idx].size = ((_CITIES[city_idx].population + 3) / 4);
    SETMAX(_CITIES[city_idx].size, 5);
    City_Check_Production(city_idx);
    /* OGBUG  an outpost has population 0 and size 0 (Init_Outpost), so every call on an outpost destroys it */
    if
    (
        (_CITIES[city_idx].population < 1)
        ||
        (_CITIES[city_idx].size < 1)
    )
    {
        _CITIES[city_idx].size = 0;
        Destroy_City(city_idx);
    }
}


// WZD o55p08
// drake178: CTY_Remove()
// ~ MoO2 Destroy_Colony_()
void Destroy_City(int16_t city_idx)
{
    int16_t did_destroy_city = 0;
    int16_t itr_cities = 0;  // _DI_

    did_destroy_city = ST_FALSE;

    itr_cities = 0;

    City_Remove_Road(_CITIES[city_idx].wx, _CITIES[city_idx].wy, _CITIES[city_idx].wp);

    // ¿ definitely a while-loop ?
    while((itr_cities < _cities) && (did_destroy_city == ST_FALSE))
    {
        if(itr_cities == city_idx)
        {
            Delete_Structure(itr_cities, (uint8_t *)&_CITIES[0], (int16_t)sizeof(struct s_CITY), _cities);

            City_Delete_Building_Complete_Messages(city_idx);

            _cities--;

            did_destroy_city = ST_TRUE;

            Reset_City_Area_Bitfields();

            Reset_City_Road_Connection_Bitfields();

        }

        itr_cities++;
    }

}


// WZD o55p09
/*

CityList_Screen_Draw()
    |-> Print_City_Enchantment_List(100, 168, city_enchantment_list, city_enchantment_owner_list, city_enchantment_list_count)
*/
void Print_City_Enchantment_List(int16_t start_x, int16_t start_y, int16_t * city_enchantment_list, int16_t * city_enchantment_owner_list, int16_t city_enchantment_list_count)
{
    uint8_t player_banner_id = 0;
    int16_t y = 0;
    int16_t x = 0;
    uint8_t banner_colors[6] = { 0, 0, 0, 0, 0, 0 };
    uint8_t colors[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t var_2 = 0;
    int16_t itr = 0;  // _DI_
    int16_t itr_colors = 0;  // _SI_

    banner_colors[0] = 221;
    banner_colors[1] = 218;
    banner_colors[2] = 125;
    banner_colors[3] = 201;
    banner_colors[4] = 211;
    banner_colors[5] =  50;  // brown

    var_2 = 0;

    x = start_x;

    for(itr = 0; itr < city_enchantment_list_count; itr++)
    {
        y = start_y + (7 * itr);

        if(itr > 3)
        {
            x = (start_x + 63);
            y = (start_y + ((itr - 4) * 7));
        }

        if(city_enchantment_owner_list[itr] == 10)
        {
            for(itr_colors = 0; itr_colors < 6; itr_colors++)
            {
                colors[itr_colors] = 6;
            }
        }
        else
        {
            player_banner_id = _players[city_enchantment_owner_list[itr]].banner_id;
            for(itr_colors = 0; itr_colors < 6; itr_colors++)
            {
                colors[itr_colors] = banner_colors[player_banner_id];
            }
        }

        Set_Font_Colors_15(1, &colors[0]);

        if(city_enchantment_list_count > 4)
        {
            Set_Font_Style(0, 15, 0, 0);
        }
        else
        {
            Set_Font_Style(1, 15, 0, 0);
        }

        Set_Font_Spacing_Width(1);

        Set_Alias_Color(2);

        Print(x, y, _city_enchantment_names[city_enchantment_list[itr]]);

    }

}

// WZD o55p10
// drake178: CTY_ClearEnchant()
/*
; clears the selected enchantment from the city record
*/
/*

*/
void Turn_Off_City_Enchantment(int16_t city_idx, int16_t ench_idx)
{
    int8_t * echantments = 0;

    echantments = &_CITIES[city_idx].enchantments[0];

    echantments[ench_idx] = 0;

}


// WZD o55p11
// drake178: N/A
// sub_4B9BF()


// WZD o55p12
// drake178: CTY_DestroyBuilding()
/*
*/
/*

*/
int16_t City_Remove_Building(int16_t bldg_idx, int16_t city_idx)
{
    int16_t has_reqd_bldg = 0;
    int16_t itr_buildings = 0;  // _CX_
    int16_t did_remove_building = 0;  // DNE in Dasm

    has_reqd_bldg = ST_FALSE;

    for(itr_buildings = 1; ((itr_buildings < NUM_BUILDINGS) && (has_reqd_bldg == ST_FALSE)); itr_buildings++)
    {
        if(
            (_CITIES[city_idx].bldg_status[itr_buildings] == bs_Built) ||
            (_CITIES[city_idx].bldg_status[itr_buildings] == bs_Replaced)
        )
        {
            if(
                (bldg_data_table[itr_buildings].reqd_bldg_1 == bldg_idx) ||
                (bldg_data_table[itr_buildings].reqd_bldg_2 == bldg_idx)
            )
            {
                has_reqd_bldg = ST_TRUE;
            }
        }
    }

    if(has_reqd_bldg != ST_TRUE)
    {
        _CITIES[city_idx].bldg_status[bldg_idx] = bs_Removed;
        did_remove_building = ST_TRUE;
    }
    else
    {
        did_remove_building = ST_FALSE;
    }

    return did_remove_building;
}


// WZD o55p13
int16_t City_Sell_Building(int16_t bldg_idx, int16_t city_idx, int16_t gold_amount)
{
    int16_t sold_building = 0;  // DNE in Dasm
    if(City_Remove_Building(bldg_idx, city_idx) != ST_TRUE)
    {
        sold_building = ST_FALSE;
    }
    else
    {
        Player_Add_Gold(_CITIES[city_idx].owner_idx, gold_amount);
        sold_building = ST_TRUE;
    }
    return sold_building;
}


// WZD o55p14
// drake178: ¿ ?
/*
    if returns ST_FALSE, "You cannot sell back the [] because it is required by the []."
    BUGBUG  return boolean is backwards
    TODO  rename to ¿ ? ~ NOT required / can sell

    loops through all buildings
    that are not already built
    checks if any prerequisites are missing

    XREF: City Screen - Sell Building
        after valid bldg_idx, sold_building == ST_FALSE
        if this returns ST_TRUE
            it calls City_Building_Not_Needed_For_Product()

bldg_idx is the the from the building that was left-clicked in the 'Cityscape Window'
the in/out bldg_idx is subsequently checked for being -1
    and, then used to get the required building name for the Warning_Message()
        "You cannot sell back the " " because it is required by the "
if this returns ST_TRUE, that in/out bldg_idx is cleared/set to 0

there's actually no way the bldg_status could be bs_Removed, right?

if inquiring about a building that has already been removed
    responds with values meaning there's reqd_bldg, and it's set to INVALID

default to ST_TRUE
loop through all the buildings
    check for any that have been built
for any/all that have been built
    check if the building in question is a prerequisite
Hrrrmm...
    then iter through the balance and see if they aren't all just Replaced?
But, sets ST_FALSE and the in/out reqd_bldg_idx

*/
int16_t City_Building_Has_Requirement(int16_t bldg_idx, int16_t city_idx, int16_t * reqd_bldg_idx)
{
    int16_t has_reqd_bldg = 0;  // _DI_
    int16_t itr_all = 0;  // _CX_
    int16_t itr_reqd = 0;  // _SI_

    if(_CITIES[city_idx].bldg_status[bldg_idx] != bs_Removed)
    {
        has_reqd_bldg = ST_TRUE;
        // TODO  find a sensible place to set this, after fixing this function
        *reqd_bldg_idx = ST_UNDEFINED;  // DNE in Dasm

        for(itr_all = 1; ((itr_all < NUM_BUILDINGS) && (has_reqd_bldg == ST_TRUE)); itr_all++)
        {
            if(
                (_CITIES[city_idx].bldg_status[itr_all] == bs_Built) ||
                (_CITIES[city_idx].bldg_status[itr_all] == bs_Replaced)
            )
            {
                if(
                    (bldg_data_table[itr_all].reqd_bldg_1 == bldg_idx) ||
                    (bldg_data_table[itr_all].reqd_bldg_2 == bldg_idx)
                )
                {
                    itr_reqd = itr_all;
                    while((itr_reqd < NUM_BUILDINGS) && (_CITIES[city_idx].bldg_status[itr_reqd] == bs_Replaced)) { itr_reqd++; }

                    if(itr_reqd < NUM_BUILDINGS)
                    {
                        *reqd_bldg_idx = itr_reqd;
                        has_reqd_bldg = ST_FALSE;
                    }
                }
            }
        }
    }
    else
    {
        *reqd_bldg_idx = ST_UNDEFINED;
        has_reqd_bldg = ST_FALSE;
    }

    return has_reqd_bldg;
}


// WZD o55p15
// drake178: N/A
// JimBalcomb: City_Building_Is_Currently_Required()
/*
    OOX XREF: City Screen - Sell Building
        after valid bldg_idx, sold_building == ST_FALSE, and Bldg_PreChk() == ST_TRUE
        if returns ST_FALSE, Warning_Message() of "Selling back your " " will cease production of your " "."
the building you are trying to sell is a required building for the building you are currently constructing
*/
int16_t City_Building_Not_Needed_For_Product(int16_t city_idx, int16_t bldg_idx)
{
    int16_t product_idx = 0;  // _CX_

    product_idx = _CITIES[city_idx].construction;

    if(product_idx >= bt_NUM_BUILDINGS)
    {

        product_idx -= bt_NUM_BUILDINGS;  // translate to unit_type_idx

        if(
            (_unit_type_table[product_idx].reqd_bldg_1 == bldg_idx)
            ||
            (_unit_type_table[product_idx].reqd_bldg_2 == bldg_idx)
        )
        {

            return ST_FALSE;

        }
        else
        {

            return ST_TRUE;

        }

    }
    else
    {

        if(
            (bldg_data_table[product_idx].reqd_bldg_1 == bldg_idx)
            ||
            (bldg_data_table[product_idx].reqd_bldg_2 == bldg_idx)
        )
        {

            return ST_FALSE;

        }
        else
        {

            return ST_TRUE;

        }

    }

}


// WZD o55p16
void City_Check_Production(int16_t city_idx)
{
    // int16_t city_idx;  // _SI_
    int16_t production_idx = 0;  // _DI_

    production_idx = _CITIES[city_idx].construction;

    if(production_idx < bt_NUM_BUILDINGS)
    {

        if(bldg_data_table[production_idx].reqd_bldg_1 > bt_NUM_BUILDINGS)
        {

            if(
                (_CITIES[city_idx].bldg_status[bldg_data_table[production_idx].reqd_bldg_2] != bs_Built)
                &&
                (_CITIES[city_idx].bldg_status[bldg_data_table[production_idx].reqd_bldg_2] != bs_Replaced)
            )
            {

                City_Cancel_Production(city_idx);

            }

        }
        else  /* if(bldg_data_table[production_idx].reqd_bldg_1 > bt_NUM_BUILDINGS) */
        {

            // C6385  Reading invalid data from '_CITIES[city_idx].bldg_status':  the readable size is '36' bytes, but 'bldg_data_table[production_idx].reqd_bldg_1' bytes may be read.
            if(
                (
                    (_CITIES[city_idx].bldg_status[bldg_data_table[production_idx].reqd_bldg_1] != bs_Built)
                    &&
                    (_CITIES[city_idx].bldg_status[bldg_data_table[production_idx].reqd_bldg_1] != bs_Replaced)
                )
                ||
                (
                    (_CITIES[city_idx].bldg_status[bldg_data_table[production_idx].reqd_bldg_2] != bs_Built)
                    &&
                    (_CITIES[city_idx].bldg_status[bldg_data_table[production_idx].reqd_bldg_2] != bs_Replaced)
                )
            )
            {

                City_Cancel_Production(city_idx);

            }

        }

    }
    else  /* if(_CITIES[city_idx].construction] < bt_NUM_BUILDINGS) */
    {

        production_idx -= bt_NUM_BUILDINGS;  // production index - bt_NUM_BUILDINGS == unit type index

        if(
            (
                (_CITIES[city_idx].bldg_status[_unit_type_table[production_idx].reqd_bldg_1] != bs_Built)
                &&
                (_CITIES[city_idx].bldg_status[_unit_type_table[production_idx].reqd_bldg_1] != bs_Replaced)
            )
            ||
            (
                (_CITIES[city_idx].bldg_status[_unit_type_table[production_idx].reqd_bldg_2] != bs_Built)
                &&
                (_CITIES[city_idx].bldg_status[_unit_type_table[production_idx].reqd_bldg_2] != bs_Replaced)
            )
        )
        {

            City_Cancel_Production(city_idx);

        }

    }

}


// WZD o55p17
void City_Cancel_Production(int16_t city_idx)
{

    if(_CITIES[city_idx].owner_idx == _current_player_idx)
    {

        if(g_bldg_msg_ctr < 20)
        {

            MSG_Building_Complete[g_bldg_msg_ctr].city_idx = (int8_t)city_idx;

            MSG_Building_Complete[g_bldg_msg_ctr].bldg_type_idx = -(_CITIES[city_idx].construction);  // DEDU  negative means?  ("...can no longer produce...")

            g_bldg_msg_ctr++;

        }
        else
        {

            _CITIES[city_idx].construction = bt_Housing;

        }
        
    }
    else
    {

        _CITIES[city_idx].construction = bt_AUTOBUILD;

    }

}


// WZD o55p18
/*
What the asm fixes. The call site pushes [_city_idx] first and [bp+cityscape_bldg_idx] second, then cleans up with pop cx / pop cx (4 bytes). Borland pushes arguments right to left, so the call was written as:
building_value = City_Sell_Building_Value(cityscape_bldg_idx, _city_idx);
The callee only ever reads [bp+6], which is the first argument, bldg_idx.
BC 3.1 tests (-mm -a -d), in /c/Users/jbalcomb/AppData/Local/Temp/claude/c00932cd21261fca/d4f00be7-c55a-4638-9b50-07bd75edd53f/scratchpad/sellval/:
What the call site could see	Result
int f(int bldg_idx); in scope	Error: "Extra parameter in call". Ruled out.
No declaration at all	Warning "Call to function with no prototype". Pushes city_idx then bldg_idx, pop cx ×2: matches.
int f(); (empty parentheses, K&R style)	Same warning, same code: matches.
int f(int bldg_idx, int city_idx);	No warning, same code: matches.
The two possible definitions also compile to identical callee code:
int f(int bldg_idx)
int f(int bldg_idx, int city_idx) with city_idx never used
The only difference is the warning "Parameter 'city_idx' is never used". An unused parameter gets no stack-slot reference, so the callee asm can't show it.
So, to your question: either cause is possible.
It was in the declaration. The function was declared and defined as (bldg_idx, city_idx) and never used city_idx. That compiles cleanly at the call site.
There wasn't a usable prototype. There was no declaration at all, or an empty-parentheses one, and the call passed two arguments to a one-parameter definition. C allows this, and BC only warns.
...
MoO2 hint, not proof. The header names MoO2's Building_Worth_. In ORION2.asm:344119, that function takes two arguments in registers (EAX = colony record, EDX = building index) and does use the colony: it reads the owner's government. So in the MoO2 design this function really did take a colony/city argument. That makes "two parameters, the MoM version just doesn't use the city" the more likely reading, but nothing in the MoM bytes proves it. The argument order is also reversed between the two games (MoM passes the building first).
*/
int16_t City_Sell_Building_Value(int16_t bldg_idx, int16_t city_idx)
{
    int16_t building_value = 0;
    building_value = (bldg_data_table[bldg_idx].construction_cost / 3);
    if(bldg_idx == bt_CityWalls)
    {
        building_value /= 2;
    }
    SETMIN(building_value, 1);
    return building_value;
}

// WZD o55p19
// drake178: N/A
// sub_4BEF0()
/*
NIU  nothing in WIZARDS.EXE calls it
can player_idx pay the base production cost of city_idx's current product out of its gold reserve?
    compares City_Production_Cost(), not City_Cost_To_Buy_Product()
returns {ST_FALSE,ST_TRUE}
*/
int16_t Player_Gold_Covers_Production_Cost__NIU(int16_t player_idx, int16_t city_idx)
{
    int16_t production_cost = 0;
    int16_t gold_reserve = 0;
    int16_t can_afford = 0;  // _DI_

    production_cost = City_Production_Cost(_CITIES[city_idx].construction, city_idx);

    gold_reserve = _players[player_idx].gold_reserve;  /* asm: mov ax, [bx-5DE0h] - the word at _players + gold_reserve */

    if(production_cost <= gold_reserve)  /* asm: cmp ax, [bp+var_4] / jg - a signed compare */
    {

        can_afford = ST_TRUE;

    }
    else
    {

        can_afford = ST_FALSE;

    }

    return can_afford;

}


// WZD o55p20
// drake178: CTY_BuyProduction()
// MoO2  
// 1oom  
void Player_City_Buy_Production(int16_t player_idx, int16_t city_idx)
{
    int16_t cost = 0;

    cost = City_Cost_To_Buy_Product(city_idx);

    _players[player_idx].gold_reserve -= cost;

    _CITIES[city_idx].Prod_Accu += City_Production_Cost(_CITIES[city_idx].construction, city_idx);

}


// WZD o55p21
// drake178: CTY_GetProdBuyCost()
/*
    Production Cost:
        0%: 4x
    <  50%: 3x
    < 100%: 2x
*/
int16_t City_Cost_To_Buy_Product(int16_t city_idx)
{
    int16_t production_cost = 0;  // _SI_

    production_cost = City_Production_Cost(_CITIES[city_idx].construction, city_idx);

    if(_CITIES[city_idx].Prod_Accu >= 1)
    {
        if(_CITIES[city_idx].Prod_Accu < (production_cost / 2))
        {
            production_cost = (production_cost * 3);
        }
        else
        {
            production_cost = (production_cost * 2);
        }
    }
    else
    {
        production_cost = (production_cost * 4);
    }

    return production_cost;
}


// WZD o55p22
// drake178: ¿ ?
/*
    Why does this also draw the icons?
    Just to get the space of the fields for Food Group Two and Gold Group Two?

*/
void City_Screen_Add_Fields_Resource_Window(int16_t city_idx, int16_t xstart, int16_t ystart)
{
    int16_t group_amount = 0;
    int16_t xpos = 0;
//     int16_t food_units_p1 = 0;
//     int16_t production_units = 0;
//     int16_t var_C = 0;
//     int16_t mana_units = 0;
//     int16_t research_units = 0;
    int16_t resources[5] = { 0, 0, 0, 0, 0 };
    int16_t abs_diff_gold = 0;
    int16_t abs_diff_food = 0;
    int16_t city_resource_row_field_idx = 0;
    int16_t itr_resource_types = 0;  // _SI_
    int16_t group_two_x1 = 0;  // DNE in Dasm, uses city_resource_row_field_idx

    abs_diff_food = abs(_CITIES[city_idx].food_units - _CITIES[city_idx].population);
    abs_diff_gold = abs(_CITIES[city_idx].gold_units - _CITIES[city_idx].building_maintenance);

    resources[0] = (_CITIES[city_idx].food_units + 1);
    resources[1] = _CITIES[city_idx].production_units;
    resources[3] = _CITIES[city_idx].mana_units;
    resources[4] = _CITIES[city_idx].research_units;

    // IDGI: 
    if(_CITIES[city_idx].gold_units < _CITIES[city_idx].building_maintenance)
    {
            resources[2] = _CITIES[city_idx].gold_units + abs(_CITIES[city_idx].gold_units - _CITIES[city_idx].building_maintenance);
    }
    else
    {
            resources[2] = _CITIES[city_idx].building_maintenance + abs(_CITIES[city_idx].gold_units - _CITIES[city_idx].building_maintenance);
    }

    for(itr_resource_types = 0; itr_resource_types < NUM_RESOURCE_TYPES; itr_resource_types++)
    {
        if(itr_resource_types == 0)
        {

            if(_CITIES[city_idx].population < _CITIES[city_idx].food_units)
            {
                group_amount = _CITIES[city_idx].population;
            }
            else
            {
                group_amount = _CITIES[city_idx].food_units;
            }

            xpos = xstart;

            Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], group_amount, city_big_resource_icon_seg[itr_resource_types], city_lil_resource_icon_seg[itr_resource_types]);

            if(group_amount > 0)
            {
                xpos += 6;
            }

            city_resources_rows_fields[0] = Add_Hidden_Field(xstart, (ystart + (itr_resource_types * 8)), xpos, (ystart + (itr_resource_types * 8) + 7),  str_empty_string__ovr055, ST_UNDEFINED);

            // city_resource_row_field_idx = xpos;
            group_two_x1 = xpos;

            if(_CITIES[city_idx].food_units < _CITIES[city_idx].population)
            {
                Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], abs_diff_food, city_grey_big_bread_icon_seg, city_grey_lil_bread_icon_seg);
            }
            else
            {
                Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], abs_diff_food, city_big_resource_icon_seg[itr_resource_types], city_lil_resource_icon_seg[itr_resource_types]);
            }

            city_resources_rows_fields[1] = Add_Hidden_Field(group_two_x1, (ystart + (itr_resource_types * 8)), 132, (ystart + (itr_resource_types * 8) + 7),  str_empty_string__ovr055, ST_UNDEFINED);

        }
        else if(itr_resource_types == 2)
        {

            if(_CITIES[city_idx].gold_units < _CITIES[city_idx].building_maintenance)
            {
                group_amount = _CITIES[city_idx].gold_units;
            }
            else
            {
                group_amount = _CITIES[city_idx].building_maintenance;
            }

            xpos = xstart;

            Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], group_amount, city_big_resource_icon_seg[itr_resource_types], city_lil_resource_icon_seg[itr_resource_types]);

            if(group_amount > 0)
            {
                xpos += 5;  // BUGBUG: ¿ should be 6 like food, because (icon space - min icon space) = (8 - 2) = 6 ?  /* OGBUG: true -- the asm adds 5 here and 6 for food, so the gold group is one pixel narrower */
            }

            city_resources_rows_fields[3] = Add_Hidden_Field(xstart, (ystart + (itr_resource_types * 8)), xpos, (ystart + (itr_resource_types * 8) + 7),  str_empty_string__ovr055, ST_UNDEFINED);

            // BUGBUG: recalculates abs_diff_gold as group_amount  probably just shouldn't calculate either in the prep-work and just do this for food as well
            /* OGBUG: redundant -- this abs() repeats the prep-work one; abs_diff_gold itself is a dead store (written once, never read) */
            group_amount = abs(_CITIES[city_idx].gold_units - _CITIES[city_idx].building_maintenance);

            // city_resource_row_field_idx = xpos;
            group_two_x1 = xpos;

            if(_CITIES[city_idx].gold_units < _CITIES[city_idx].building_maintenance)
            {
                Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], group_amount, city_big_resource_icon_seg[5], black_gold1_icon_seg);
            }
            else
            {
                Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], group_amount, city_big_resource_icon_seg[itr_resource_types], city_lil_resource_icon_seg[itr_resource_types]);
            }

            city_resources_rows_fields[4] = Add_Hidden_Field(group_two_x1, (ystart + (itr_resource_types * 8)), 132, (ystart + (itr_resource_types * 8) + 7),  str_empty_string__ovr055, ST_UNDEFINED);

        }
        else
        {

            xpos = xstart;

            Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], resources[itr_resource_types], city_big_resource_icon_seg[itr_resource_types], city_lil_resource_icon_seg[itr_resource_types]);

            // Eh? food has two groups, so it's 0,1 and gold has two groups, so it's 3,4
            switch(itr_resource_types)
            {
                case 1:  // Production
                {
                    city_resource_row_field_idx = 2;
                } break;
                case 3:  // Magic Power
                {
                    city_resource_row_field_idx = 5;
                } break;
                case 4:  // Research
                {
                    city_resource_row_field_idx = 6;
                } break;
            }

            // city_resources_rows_fields[city_resource_row_field_idx] = Add_Hidden_Field(xstart, (ystart + (itr_resource_types * 8)), 132, (ystart + (itr_resource_types * 8) + 7),  cnst_ZeroString_30, 0xFFFF);
            city_resources_rows_fields[city_resource_row_field_idx] = Add_Hidden_Field(xstart, (ystart + (itr_resource_types * 8)), 132, (ystart + (itr_resource_types * 8) + 7),  "", ST_UNDEFINED);

        }

    }

}


// WZD o55p23
// drake178: ¿ ?
void City_Screen_Draw_Resource_Icons(int16_t city_idx, int16_t xstart, int16_t ystart)
{
    int16_t group_amount = 0;
    int16_t xpos = 0;
    int16_t resources[5] = { 0, 0, 0, 0, 0 };
    int16_t abs_diff_gold = 0;
    int16_t abs_diff_food = 0;
    int16_t itr_resource_types = 0;  // _SI_

    abs_diff_food = abs(_CITIES[city_idx].food_units - _CITIES[city_idx].population);
    abs_diff_gold = abs(_CITIES[city_idx].gold_units - _CITIES[city_idx].building_maintenance);

    resources[0] = (_CITIES[city_idx].food_units + 1);
    resources[1] = _CITIES[city_idx].production_units;
    resources[3] = _CITIES[city_idx].mana_units;
    resources[4] = _CITIES[city_idx].research_units;

    // IDGI: 
    if(_CITIES[city_idx].gold_units < _CITIES[city_idx].building_maintenance)
    {
            resources[2] = _CITIES[city_idx].gold_units + abs(_CITIES[city_idx].gold_units - _CITIES[city_idx].building_maintenance);
    }
    else
    {
            resources[2] = _CITIES[city_idx].building_maintenance + abs(_CITIES[city_idx].gold_units - _CITIES[city_idx].building_maintenance);
    }

    for(itr_resource_types = 0; itr_resource_types < NUM_RESOURCE_TYPES; itr_resource_types++)
    {

        if(itr_resource_types == 0)
        {

            if(_CITIES[city_idx].population < _CITIES[city_idx].food_units)
            {
                group_amount = _CITIES[city_idx].population;
            }
            else
            {
                group_amount = _CITIES[city_idx].food_units;
            }

            xpos = xstart;

            Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], group_amount, city_big_resource_icon_seg[itr_resource_types], city_lil_resource_icon_seg[itr_resource_types]);

            if(group_amount > 0)
            {
                xpos += 6;
            }

            if(_CITIES[city_idx].food_units < _CITIES[city_idx].population)
            {
                Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], abs_diff_food, city_grey_big_bread_icon_seg, city_grey_lil_bread_icon_seg);
            }
            else
            {
                Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], abs_diff_food, city_big_resource_icon_seg[itr_resource_types], city_lil_resource_icon_seg[itr_resource_types]);
            }

        }
        else if(itr_resource_types == 2)
        {

            xpos = xstart;

            if(_CITIES[city_idx].gold_units < _CITIES[city_idx].building_maintenance)
            {
                group_amount = _CITIES[city_idx].gold_units;
            }
            else
            {
                group_amount = _CITIES[city_idx].building_maintenance;
            }

            Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], group_amount, city_big_resource_icon_seg[itr_resource_types], city_lil_resource_icon_seg[itr_resource_types]);

            if(group_amount > 0)
            {
                xpos += 5;  // BUGBUG: ¿ should be 6 like food, because (icon space - min icon space) = (8 - 2) = 6 ?  /* OGBUG: true -- the asm adds 5 here and 6 for food, so the gold group is one pixel narrower */
            }

            city_resources_rows_fields[3] = Add_Hidden_Field(xstart, (ystart + (itr_resource_types * 8)), xpos, (ystart + (itr_resource_types * 8) + 7),  str_empty_string__ovr055, ST_UNDEFINED);

            // BUGBUG: recalculates abs_diff_gold as group_amount  probably just shouldn't calculate either in the prep-work and just do this for food as well
            /* OGBUG: redundant -- this abs() repeats the prep-work one; abs_diff_gold itself is a dead store (written once, never read) */
            group_amount = abs(_CITIES[city_idx].gold_units - _CITIES[city_idx].building_maintenance);

            if(_CITIES[city_idx].gold_units < _CITIES[city_idx].building_maintenance)
            {
                Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], group_amount, city_big_resource_icon_seg[5], black_gold1_icon_seg);
            }
            else
            {
                Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], group_amount, city_big_resource_icon_seg[itr_resource_types], city_lil_resource_icon_seg[itr_resource_types]);
            }

        }
        else
        {

            xpos = xstart;

            Draw_Resource_Icons(&xpos, (ystart + (itr_resource_types * 8)), resources[itr_resource_types], resources[itr_resource_types], city_big_resource_icon_seg[itr_resource_types], city_lil_resource_icon_seg[itr_resource_types]);

        }

    }

}


// WZD o55p24
// drake178: CTY_DrawResourceCnt()
/*
    UNIT_DrawUpkeep() |-> j_Draw_Resource_Icons() |-> Draw_Resource_Icons()
    City_Screen_Add_Fields_Resource_Window()      |-> Draw_Resource_Icons()
    City_Screen_Draw_Resource_Icons()             |-> Draw_Resource_Icons()

does a Draw() of the big and lil resource icons, of the 1of5 resources
resource count/points/units
logic for draw position to accomodate left and right groups, (only) for food and gold
logic for overlapping the icons

total_amount vs. group_amount  (¿ only food & gold ?)
    for spacing/overlapping the icons
    group_amount is the amount to draw, for this group

check if we need to do any big icons  (~== if count is 10+)
handle overlapping big icons
    if icon space * icon count is > 79  (¿ 79 ? ¿ ~ 5.6 big icons ?)

if we're on the second/right group, how to we get away with drawing the big icons
    without having the spacing from the lil icons of the first/left group?
Something about the <= 79, the initial spacing being calculated off of total_amount, and *knowing* that the max lil icon count is 9?
max lil icon count is 9, therefore, max lil icon width is 9 * 3 = 27?
max group width is 79 + 27 = 106
min big icon space is 3
3 * n + 11?
min lil icon space is 2
2 * n + 6?
max resource amount is 255
25 big, 5 lil
(3 * 25 + 11) + (2 * 5 + 6) = (75 + 11) + (10 + 6) = 86 + 16 = 102

resources window dimensions
x1   6
y1  52
x2 132
y2  91  (52 + resource type * 8 + 7 = 52 + 4 * 8 + 7 = 52 + 32 + 7 = 52 + 39 = 91)

*/
void Draw_Resource_Icons(int16_t * xstart, int16_t ystart, int16_t total_amount, int16_t group_amount, SAMB_ptr big_icon_pict, SAMB_ptr lil_icon_pict)
{
    int16_t icon_space_remainder = 0;
    int16_t big_icon_space = 0;
    int16_t itr_icon_count = 0;
    int16_t icon_count = 0;
    int16_t space_is_set = 0;
    int16_t curr_xstart = 0;
    int16_t icon_space = 0;  //_SI_
    int16_t group_big_amount = 0;  // DNE in Dasm

    curr_xstart = *xstart;
    icon_space_remainder = 0;
    big_icon_space = 0;

    if((total_amount / 10) > 0)
    {
        icon_space = 14;  // width of big icon
        space_is_set = ST_FALSE;
        icon_count = total_amount / 10;  // total big icon count

        while(space_is_set == ST_FALSE)
        {
            if((icon_count * icon_space) <= 79)
            {
                space_is_set = ST_TRUE;
            }
            else
            {
                icon_space--;
            }

            if(icon_space < 4)  // minimum icon space 3 / maximum overlap 11
            {
                space_is_set = ST_TRUE;
            }
        }

        for(itr_icon_count = 0; itr_icon_count < (group_amount / 10); itr_icon_count++)
        {
            Draw((curr_xstart + (itr_icon_count * icon_space)), ystart, big_icon_pict);
        }

        if((group_amount / 10) > 0)
        {
            curr_xstart += (((group_amount / 10) * icon_space) + 1);
            icon_space_remainder = 0;
        }

        group_big_amount = ((group_amount / 10) * 10);
        total_amount -= group_big_amount;
        group_amount -= group_big_amount;
        big_icon_space = (curr_xstart - *xstart);
    }

    // HERE: total_amount was <10 or is the balance after subtracting the 10's of the group_amount
    if(total_amount > 0)
    {
        icon_space = 8;  // width of lil icon
        space_is_set = ST_FALSE;
        icon_count = total_amount;
        while(space_is_set == ST_FALSE)
        {
            if((icon_count * icon_space) < (125 - big_icon_space))
            {
                space_is_set = ST_TRUE;
            }
            else
            {
                icon_space--;
            }

            if(icon_space < 3)
            {
                space_is_set = ST_TRUE;
            }
        }
        
        for(itr_icon_count = 0; itr_icon_count < group_amount; itr_icon_count++)
        {
            Draw((curr_xstart + (itr_icon_count * icon_space)), ystart, lil_icon_pict);
        }

        if(group_amount > 0)
        {
            curr_xstart += (group_amount * icon_space);
            icon_space_remainder = (8 - icon_space);
        }
    }

    *xstart = curr_xstart + icon_space_remainder;
}


// WZD o55p25
// drake178: ¿ ?
void City_Screen_Draw_Production_Coins(int16_t city_idx)
{
    int16_t coins_per_row = 0;
    int16_t points_per_coin = 0;
    int16_t accumulated_partial_coin = 0;
    int16_t accumulated_whole_coins = 0;
    int16_t product_coin_count = 0;
    int16_t ypos = 0;
    int16_t icon_space = 0;
    int16_t ystart = 0;
    int16_t xstart = 0;
    int16_t itr = 0;  // _SI_
    int16_t xpos = 0;  // _DI_

    xstart = 262;
    ystart = 151;

    icon_space = 5;  // coin icon is 4px wide + 1px pad

    points_per_coin = 10;

    coins_per_row = 10;

    accumulated_whole_coins = (_CITIES[city_idx].Prod_Accu / points_per_coin);

    accumulated_partial_coin = (_CITIES[city_idx].Prod_Accu % points_per_coin);

    product_coin_count = (City_Current_Product_Cost(city_idx) / points_per_coin);

    if(product_coin_count == 0)
    {
        product_coin_count = 1;
    }

    if(product_coin_count > 50)
    {
        icon_space = 2;
        coins_per_row = 20;
    }

    for(itr = 0; itr < product_coin_count; itr++)
    {
        xpos = (xstart + (itr % coins_per_row) * icon_space);
        ypos = (ystart + (itr / coins_per_row) * 6);

        if(itr < accumulated_whole_coins)
        {
            Draw(xpos, ypos, city_full_resource_seg);
        }
        else
        {
            Draw(xpos, ypos, city_reqd_resource_seg);

            if((itr == accumulated_whole_coins) && (accumulated_partial_coin > 0))
            {

                accumulated_partial_coin = (accumulated_partial_coin / 2);

                Set_Window(0, 0, (xpos + accumulated_partial_coin), 199);

                Clipped_Draw(xpos, ypos, city_full_resource_seg);

                Reset_Window();
            }

        }

    }

}


// WZD o55p26
// drake178: ¿ ?
void Build_City_Enchantment_List(int16_t city_idx, int16_t city_enchantment_list[], int16_t city_enchantment_owner_list[], int16_t * city_enchantment_list_count)
{
    int8_t * city_enchantments = 0;
    int16_t city_owner_idx = 0;
    int16_t itr1_city_enchantment_count = 0;
    int16_t itr_city_enchantments = 0;  // _SI_
    int16_t itr2_city_enchantment_count = 0;  // _SI_
    int16_t city_enchantment_count = 0;  // _DI_

    city_owner_idx = _CITIES[city_idx].owner_idx;

    city_enchantments = &_CITIES[city_idx].enchantments[0];

    city_enchantment_count = 0;

    for(itr_city_enchantments = 0; itr_city_enchantments < NUM_CITY_ENCHANTMENTS; itr_city_enchantments++)
    {
        if(city_enchantments[itr_city_enchantments] > 0)
        {
            city_enchantment_list[city_enchantment_count] = itr_city_enchantments;

            if(stu_stricmp(_city_enchantment_names[itr_city_enchantments], str_Nightshade) == 0)
            {
                city_enchantment_owner_list[city_enchantment_count] = 10;
            }
            else
            {
                // IDGI  city_enchantment_owner_list[city_enchantment_count] = (city_enchantment_list[itr_city_enchantments] - 1);
                city_enchantment_owner_list[city_enchantment_count] = city_owner_idx;
            }

            city_enchantment_count++;
        }
    }

    *city_enchantment_list_count = city_enchantment_count;

    for(itr1_city_enchantment_count = 0; itr1_city_enchantment_count < city_enchantment_count; itr1_city_enchantment_count++)
    {
        itr2_city_enchantment_count = 0;
        while((city_enchantment_count - 1) > itr2_city_enchantment_count)
        {
            if(city_enchantment_owner_list[itr2_city_enchantment_count] < city_enchantment_owner_list[(itr2_city_enchantment_count + 1)])
            {
                Swap_Short(&city_enchantment_owner_list[itr2_city_enchantment_count], &city_enchantment_owner_list[(itr2_city_enchantment_count + 1)]);
                Swap_Short(&city_enchantment_list[itr2_city_enchantment_count], &city_enchantment_list[(itr2_city_enchantment_count + 1)]);
            }
            itr2_city_enchantment_count++;
        }
    }

}


// WZD o55p27
// drake178: ¿ ?
void Do_Build_City_Enchantment_List(void)
{

    Build_City_Enchantment_List(_city_idx, &city_enchantment_list[0], &city_enchantment_owner_list[0], &city_enchantment_list_count);

    city_enchantment_display_first = 0;

    city_enchantment_display_scroll_flag = ST_FALSE;

    if(city_enchantment_list_count > 6)
    {
        city_enchantment_display_scroll_flag = ST_TRUE;
    }

}


// WZD o55p28
// drake178: ¿ ?
void City_Screen_Draw_City_Enchantments(int16_t xstart, int16_t ystart)
{
    uint8_t banner_id = 0;
    uint8_t banner_colors[6] = { 0, 0, 0, 0, 0, 0 };
    uint8_t colors[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t itr = 0;  // _DI_
    int16_t itr_colors = 0;  // _SI_
    
    banner_colors[0] = 222;
    banner_colors[1] =  79;
    banner_colors[2] = 127;
    banner_colors[3] = 201;
    banner_colors[4] = 211;
    banner_colors[5] =  50;

    for(itr = 0; itr < city_enchantment_display_count; itr++)
    {
        if(city_enchantment_owner_list[(city_enchantment_display_first + itr)] == 10)
        {
            for(itr_colors = 0; itr_colors < 6; itr_colors++)
            {
                colors[itr_colors] = ST_BLACK;
            }
        }
        else
        {
            if(city_enchantment_owner_list[(city_enchantment_display_first + itr)] == NEUTRAL_PLAYER_IDX)
            {
                _players[NEUTRAL_PLAYER_IDX].banner_id = 5;  // BNR_Brown
            }

            banner_id = _players[city_enchantment_owner_list[(city_enchantment_display_first + itr)]].banner_id;

            for(itr_colors = 0; itr_colors < 6; itr_colors++)
            {
                colors[itr_colors] = banner_colors[banner_id];
            }
        }

        Set_Font_Colors_15(0, &colors[0]);
        Set_Font_Style_Shadow_Up(1, 15, 0, 0);
        Set_Outline_Color(6);
        Set_Alias_Color(7);
        Set_Font_Spacing(1);

        Print(xstart, (ystart + (itr * 7)), _city_enchantment_names[city_enchantment_list[(city_enchantment_display_first + itr)]]);

    }

}


// WZD o55p29
// drake178: CTY_CreateEnchCtrls()
void City_Add_Fields_City_Enchantments(int16_t xstart, int16_t ystart)
{
    int16_t itr = 0;  // _SI_

    city_up_button = -1000;
    city_dn_button = -1000;

    if(city_enchantment_display_scroll_flag == ST_TRUE)
    {
        city_up_button = Add_Button_Field((xstart + 62), (ystart -  1), str_empty_string__ovr055, city_spell_up_arrow_button_seg, str_empty_string__ovr055, ST_UNDEFINED);
        city_dn_button = Add_Button_Field((xstart + 62), (ystart + 34), str_empty_string__ovr055, city_spell_dn_arrow_button_seg, str_empty_string__ovr055, ST_UNDEFINED);
    }

    city_enchantment_display_count = 0;
    city_enchantment_display_count = (city_enchantment_list_count - city_enchantment_display_first);
    if(city_enchantment_display_count > 6)
    {
        city_enchantment_display_count = 6;
    }
    // if(city_enchantment_display_count < 0)
    if(city_enchantment_display_count <= 0)  /* CLAUDE */  /* REBUG */  /* asm: cmp [city_enchantment_display_count], 0 / jg (keep) */
    {
        city_enchantment_display_first = 0;
        city_enchantment_display_count = (city_enchantment_list_count - city_enchantment_display_first);
        if(city_enchantment_display_count > 6)
        {
            city_enchantment_display_count = 6;
        }
    }
    
    for(itr = 0; itr < city_enchantment_display_count; itr++)
    {
        // city_enchantment_fields[itr] = Add_Hidden_Field(xstart, (ystart + (itr * 7)), (xstart + 60), (ystart + (itr * 7) + 6), cnst_ZeroString_30, 0xFFFF);
        // city_enchantment_fields[itr] = Add_Hidden_Field(xstart, (ystart + (itr * 7)), (xstart + 60), (ystart + (itr * 7) + 6), "", ST_UNDEFINED);
        /* CLAUDE */  /* REBUG */  /* asm: mov ax, offset str_empty_string__ovr055 / push ax */
        city_enchantment_fields[itr] = Add_Hidden_Field(xstart, (ystart + (itr * 7)), (xstart + 60), (ystart + (itr * 7) + 6), str_empty_string__ovr055, ST_UNDEFINED);
    }

}


// WZD o55p30
// drake178: ¿ ?
void City_Screen_Draw_Population_Row(int16_t city_idx, int16_t xstart, int16_t ystart)
{
    int16_t rebel_count = 0;
    int16_t did_min_farmers = 0;
    int16_t icon_space = 0;
    int16_t min_farmer_count = 0;
    int16_t farmer_count = 0;
    int16_t itr_townsfolk = 0;
    int16_t xadd = 0;  // _DI_

    min_farmer_count = City_Minimum_Farmers(city_idx);

    rebel_count = City_Rebel_Count(city_idx);

    if(_CITIES[city_idx].farmer_count < min_farmer_count)
    {

        CITIES_FARMER_COUNT(city_idx, (int8_t)min_farmer_count);

    }

    if(_CITIES[city_idx].farmer_count > (_CITIES[city_idx].population - rebel_count))
    {

        CITIES_FARMER_COUNT(city_idx, (_CITIES[city_idx].population - rebel_count));

    }

    farmer_count = _CITIES[city_idx].farmer_count;

    icon_space = 9;

    if(_CITIES[city_idx].population > 19)
    {
        icon_space = 8;
    }

    xadd = 0;

    did_min_farmers = ST_FALSE;

    if(_CITIES[city_idx].population == 1)
    {
        did_min_farmers = ST_TRUE;
    }

    for(itr_townsfolk = 0; itr_townsfolk < farmer_count; itr_townsfolk++)
    {
        if((itr_townsfolk == min_farmer_count) && (did_min_farmers == ST_FALSE))
        {
            xadd += 4;
            did_min_farmers = ST_TRUE;
        }
        Draw((xstart + xadd), ystart, city_farmer_icon_seg[_CITIES[city_idx].race]);
        xadd += icon_space;
    }

    if(did_min_farmers == ST_FALSE)
    {
        xadd += 4;
    }

    for(itr_townsfolk = 0; itr_townsfolk < (_CITIES[city_idx].population - farmer_count - rebel_count); itr_townsfolk++)
    {
        Draw((xstart + xadd), ystart, city_worker_icon_seg[_CITIES[city_idx].race]);
        xadd += icon_space;
    }

    xadd += 4;

    for(itr_townsfolk = 0; itr_townsfolk < rebel_count; itr_townsfolk++)
    {
        Draw((xstart + xadd), (ystart - 2), city_rebel_icon_seg[_CITIES[city_idx].race]);
        xadd += icon_space;
    }

}


// WZD o55p31
// drake178: ¿ ?
void City_Screen_Add_Fields_Population_Row(int16_t city_idx, int16_t xstart, int16_t ystart)
{
    int16_t rebel_count = 0;
    int16_t farmer_count = 0;
    int16_t skip_xadd = 0;
    int16_t figure_space = 0;
    int16_t min_farmer_count = 0;
    int16_t y2 = 0;
    int16_t x2 = 0;
    int16_t y1 = 0;
    int16_t x1 = 0;
    int16_t itr_figures = 0;
    int16_t xadd = 0;  // _DI_

    min_farmer_count = City_Minimum_Farmers(city_idx);

    rebel_count = City_Rebel_Count(city_idx);

    if(_CITIES[city_idx].farmer_count < min_farmer_count)
    {

        CITIES_FARMER_COUNT(city_idx, (int8_t)min_farmer_count);

    }

    if(_CITIES[city_idx].farmer_count > (_CITIES[city_idx].population - rebel_count))
    {

        CITIES_FARMER_COUNT(city_idx, (_CITIES[city_idx].population - rebel_count));

    }

    figure_space = 9;

    if(_CITIES[city_idx].population > 19)
    {
        figure_space = 8;
    }

    xadd = 0;

    farmer_count = _CITIES[city_idx].farmer_count;

    skip_xadd = ST_FALSE;

    if(_CITIES[city_idx].population == 1)
    {
        skip_xadd = ST_TRUE;
    }

    
    for(itr_figures = 0; ((_CITIES[city_idx].population - rebel_count) > itr_figures); itr_figures++)
    {

        if((itr_figures == min_farmer_count) && (skip_xadd == ST_FALSE) )
        {
            xadd += 4;
            skip_xadd = ST_TRUE;
        }
        
        if((itr_figures == farmer_count) && (skip_xadd == ST_FALSE) )
        {
            xadd += 4;
            skip_xadd = ST_TRUE;
        }

        x1 = xstart + xadd;
        y1 = ystart;
        x2 = x1 + 9;  // BUGBUG: ¿ should use figure_space ?
        y2 = y1 + 14;

        // Add_Hidden_Field(x1, y1, x2, y2, cnst_ZeroString_30, 0xFFFF);
        city_population_row_fields[itr_figures] = Add_Hidden_Field(x1, y1, x2, y2, str_empty_string__ovr055, ST_UNDEFINED);

        xadd += figure_space;
        
    }

}


// WZD o55p32
// drake178: ¿ ?
/*
    ~== WZD o64p09  Main Screen  Unit_Window_Picture_Coords()
        row is 5, vs. 3
        x1 is * 20, vs. * 23
        y1 is * 17, vs. * 29
        x2 is + 17, vs. + 22
        y2 is + 15, vs. + 28
    both use g_unit_window_fields[9]

*/
void City_Screen_Garrison_Window_Picture_Coords(int16_t stack_idx, int16_t * x1, int16_t * y1, int16_t * x2, int16_t * y2)
{
    *x1 = _garrison_window_start_x + ((stack_idx % 5) * 20);
    *y1 = _garrison_window_start_y + ((stack_idx / 5) * 17);
    *x2 = *x1 + 17;
    *y2 = *y1 + 15;
}


// WZD o55p33
// drake178: N/A
void All_City_Removed_Buildings(void)
{
    int16_t itr_buildings = 0;  // _SI_
    int16_t itr_cities = 0;  // _CX_

    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
    {

        if(_CITIES[itr_cities].owner_idx == _current_player_idx)
        {
            _CITIES[itr_cities].sold_building = ST_FALSE;
        }

        for(itr_buildings = 0; itr_buildings < NUM_BUILDINGS; itr_buildings++)
        {

            if(_CITIES[itr_cities].bldg_status[itr_buildings] == bs_Removed)
            {

                if(bldg_data_table[itr_buildings].replace_bldg != ST_UNDEFINED)
                {
                    _CITIES[itr_cities].bldg_status[bldg_data_table[itr_buildings].replace_bldg] = bs_Built;  // set the previously replaced building's status back to 'Built'
                }

                _CITIES[itr_cities].bldg_status[itr_buildings] = bs_NotBuilt;
                
            }

        }

    }

}

// WZD o55p34
// drake178: WIZ_AddGold()
void Player_Add_Gold(int16_t player_idx, int16_t amount)
{
    if(_players[player_idx].gold_reserve < MAX_GOLD_RESERVE)
    {
        if((MAX_GOLD_RESERVE - _players[player_idx].gold_reserve) >= amount)
        {
            _players[player_idx].gold_reserve += amount;
        }
        else
        {
            _players[player_idx].gold_reserve = MAX_GOLD_RESERVE;
        }
    }
    else
    {
        if(amount > 0)
        {
            _players[player_idx].gold_reserve = MAX_GOLD_RESERVE;
        }
        else
        {
            _players[player_idx].gold_reserve += amount;
        }
    }
}

// WZD o55p35
void Player_Add_Mana(int16_t player_idx, int16_t amount)
{
    if(_players[player_idx].mana_reserve < MAX_MANA_RESERVE)
    {
        if((MAX_MANA_RESERVE - _players[player_idx].mana_reserve) >= amount)
        {
            _players[player_idx].mana_reserve += amount;
        }
        else
        {
            _players[player_idx].mana_reserve = MAX_MANA_RESERVE;
        }
    }
    else
    {
        if(amount > 0)
        {
            _players[player_idx].mana_reserve = MAX_MANA_RESERVE;
        }
        else
        {
            _players[player_idx].mana_reserve += amount;
        }
    }
}


// WZD o55p36
// drake178: ¿ ?
int16_t City_Enchantment_HelpIdx(int16_t city_enchantment_idx)
{

    switch(city_enchantment_idx)
    {
        case  0: { return 87; } break;
        case  1: { return 110; } break;
        case  2: { return 163; } break;
        case  3: { return 183; } break;
        case  4: { return 190; } break;
        case  5: { return 196; } break;
        case  6: { return 185; } break;
        case  7: { return 189; } break;
        case  8: { return 77; } break;
        case  9: { return 72; } break;
        case 10: { return 72; } break;
        case 11: { return 72; } break;
        case 12: { return 72; } break;
        case 13: { return 72; } break;
        case 14: { return 12; } break;
        case 15: { return 37; } break;
        case 16: { return 148; } break;
        case 17: { return 29; } break;
        case 18: { return 152; } break;
        case 19: { return 145; } break;
        case 20: { return 153; } break;
        case 21: { return 139; } break;
        case 22: { return 155; } break;
        case 23: { return 178; } break;
        case 24: { return 146; } break;
        case 25: { return HLP_NIGHTSHADE; } break;
        default: { return ST_UNDEFINED; } break;
    }

}


// WZD o55p37
// drake178: STR_GenitiveCase()
/*
; adds the possessive clitic suffix of the genitive
; case to a string based on whether it ends with the
; letter 's' (') or not ('s)
*/
/*
    add ' or 's
    posessive
*/
void Possessive(char * string)
{
    int16_t string_length = 0;  // _DI_

    string_length = (int16_t)strlen(string);

    if(
        (string[(string_length - 1)] == 's')
        ||
        (string[(string_length - 1)] == 'S')
    )
    {
        stu_strcat(string, str_Genitive_NoS);
    }
    else
    {
        stu_strcat(string, str_Genitive_S);
    }

}


// WZD o55p38
// drake178: N/A  sub_4D5EA()
/*
City Screen
Resource Window
loads the 15 line labels and the breakdown for one resource, then runs the window until Esc (or a click anywhere)

resource_id  0, 1 Food;  2 Production;  3 Building Maintenance;  4 Gold;  5 Power;  6 Research
*/
void Resource_Breakdown(int16_t resource_id)
{
    int16_t has_more_lines = 0;
    int16_t more_field_idx = 0;
    int16_t escape_field_idx = 0;
    int16_t input_field_idx = 0;
    int16_t leave_screen = 0;
    int16_t itr = 0;  // _SI_
    int16_t first_label_record = 0;  // _DI_

    m_resource_id = resource_id;

    GUI_String_1 = (char *)Near_Allocate_First(80);

    GUI_String_2 = (char *)Near_Allocate_Next(80);

    m_resource_breakdown = (int16_t *)Near_Allocate_Next(100);  // RESOURCE_BREAKDOWN_LINES 2-byte values

    for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
    {

        m_resource_line_labels[itr] = (char *)Near_Allocate_Next(50);

    }

    m_resource_window_top_seg = LBX_Reload(help_lbx_file__ovr055, 0, _screen_seg);

    m_resource_window_bottom_seg = LBX_Reload_Next(help_lbx_file__ovr055, 1, _screen_seg);

    Clear_Fields();

    Deactivate_Help_List();

    Deactivate_Auto_Function();

    /* OGBUG  pushes only the function pointer (push seg / push offset / call / pop cx / pop cx): 'delay' is the next word on the stack, the saved DI of the caller, so the redraw pacing depends on a leftover register (1..9 is used as is, anything else gives 2) */
    /* HACK */  Assign_Auto_Function(Resource_Breakdown_Draw, Stack_Garbage());  /* stand-in for the caller's DI */

    Copy_On_To_Off_Page();

    Copy_Off_To_Back();

    has_more_lines = ST_FALSE;

    m_resource_first_line = 0;

    m_resource_line_count = 0;

    switch(m_resource_id)
    {

        case 0:
        case 1:
        {

            first_label_record = 0;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                LBX_Load_Data_Static(str_listdat_lbx_file__ovr055, 0, (SAMB_ptr)&GUI_String_1[0], (first_label_record + itr), 1, 200);

                stu_strcpy(m_resource_line_labels[itr], GUI_String_1);

            }

            City_Food_Breakdown(_city_idx, (struct s_FOOD_BREAKDOWN *)m_resource_breakdown);

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    m_resource_line_count++;

                }

            }

        } break;

        case 2:
        {

            first_label_record = (1 * RESOURCE_BREAKDOWN_LINES);

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                LBX_Load_Data_Static(str_listdat_lbx_file__ovr055, 0, (SAMB_ptr)&GUI_String_1[0], (first_label_record + itr), 1, 200);

                stu_strcpy(m_resource_line_labels[itr], GUI_String_1);

            }

            City_Production_Breakdown(_city_idx, (struct s_PRODUCTION_BREAKDOWN *)m_resource_breakdown);

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    m_resource_line_count++;

                }

            }

        } break;

        // case 3:
        /* CLAUDE */ /* REBUG */  /* asm: off_4DA0B[3] = loc_4D8DC, the end of the switch -- Building Maintenance has no case: no labels, no City_Gold_Breakdown(); the m_resource_id == 3 block below fills the list */
        case 4:
        {

            first_label_record = (2 * RESOURCE_BREAKDOWN_LINES);

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                LBX_Load_Data_Static(str_listdat_lbx_file__ovr055, 0, (SAMB_ptr)&GUI_String_1[0], (first_label_record + itr), 1, 200);

                stu_strcpy(m_resource_line_labels[itr], GUI_String_1);

            }

            City_Gold_Breakdown(_city_idx, (struct s_GOLD_BREAKDOWN *)m_resource_breakdown);

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    m_resource_line_count++;

                }

            }

        } break;

        case 5:
        {

            first_label_record = (3 * RESOURCE_BREAKDOWN_LINES);

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                LBX_Load_Data_Static(str_listdat_lbx_file__ovr055, 0, (SAMB_ptr)&GUI_String_1[0], (first_label_record + itr), 1, 200);

                stu_strcpy(m_resource_line_labels[itr], GUI_String_1);

            }

            City_Power_Breakdown(_city_idx, (struct s_POWER_BREAKDOWN *)m_resource_breakdown);

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    m_resource_line_count++;

                }

            }

        } break;

        case 6:
        {

            first_label_record = (4 * RESOURCE_BREAKDOWN_LINES);

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                LBX_Load_Data_Static(str_listdat_lbx_file__ovr055, 0, (SAMB_ptr)&GUI_String_1[0], (first_label_record + itr), 1, 200);

                stu_strcpy(m_resource_line_labels[itr], GUI_String_1);

            }

            City_Research_Breakdown(_city_idx, m_resource_breakdown);

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    m_resource_line_count++;

                }

            }

        } break;

    }

    /* asm: loc_4D8DC - Building Maintenance lists the built buildings (by index) instead of breakdown values */
    if(m_resource_id == 3)
    {

        m_resource_line_count = 0;

        for(itr = 1; itr < NUM_BUILDINGS; itr++)
        {

            if(
                (_CITIES[_city_idx].bldg_status[itr] == bs_Built)
                ||
                (_CITIES[_city_idx].bldg_status[itr] == bs_Replaced)
            )
            {

                m_resource_breakdown[m_resource_line_count] = itr;

                m_resource_line_count++;

            }

        }

        if(m_resource_line_count > RESOURCE_WINDOW_MAX_LINES)
        {

            has_more_lines = ST_TRUE;

        }

    }

    leave_screen = ST_FALSE;

    while(leave_screen == ST_FALSE)
    {

        Mark_Time();

        Clear_Fields();

        more_field_idx = INVALID_FIELD;

        if(has_more_lines == ST_TRUE)
        {

            more_field_idx = Add_Hidden_Field(217, 166, 240, 175, str_hotkey_M__ovr055, ST_UNDEFINED);

        }

        escape_field_idx = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_hotkey_ESC__ovr055, ST_UNDEFINED);

        input_field_idx = Get_Input();

        if(input_field_idx == escape_field_idx)
        {

            leave_screen = ST_TRUE;

        }

        if(input_field_idx == more_field_idx)
        {

            if(m_resource_first_line == 0)
            {

                m_resource_first_line = RESOURCE_WINDOW_MAX_LINES;

            }
            else
            {

                m_resource_first_line = 0;

            }

        }

        if(leave_screen == ST_FALSE)
        {

            Resource_Breakdown_Draw();

            PageFlip_FX();

            Release_Time(1);

        }

    }

    Clear_Fields();

    Deactivate_Help_List();

    Deactivate_Auto_Function();

}


// WZD o55p39
// drake178: N/A  sub_4DA19()
/*
City Screen
Resource Window
draws the window: the top picture sized to the visible lines, the bottom picture, the title, then one line per non-zero value (icons, then label)
*/
void Resource_Breakdown_Draw(void)
{
    int16_t upkeep = 0;
    int16_t amount = 0;  /* also the visible line count at the top and in Building Maintenance (asm reuses this local) */
    int16_t label_x = 0;
    int16_t first_line_y = 0;
    int16_t icons_end_x = 0;
    int16_t window_bottom = 0;
    int16_t body_height = 0;
    int16_t window_top = 0;
    int16_t window_left = 0;
    int16_t line_x = 0;
    int16_t line_y = 0;  // _DI_
    int16_t itr = 0;  // _SI_

    amount = m_resource_line_count;

    if(amount > RESOURCE_WINDOW_MAX_LINES)
    {

        amount = RESOURCE_WINDOW_MAX_LINES;

    }

    body_height = ((amount * 8) + 15);

    window_left = 50;

    window_top = (100 - ((body_height + 48) / 2));

    window_bottom = (window_top + body_height + 23);

    Set_Page_Off();

    Copy_Back_To_Off();

    Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, window_bottom);

    Clipped_Draw(window_left, window_top, m_resource_window_top_seg);

    Reset_Window();

    Clipped_Draw(window_left, (window_top + body_height + 24), m_resource_window_bottom_seg);

    line_y = (window_top + 26);

    Set_Font_Colors_15(4, &COL_HLP_Titles[0]);

    /* asm: jump table off_4E4F9 (ovr055/_misc.asm 39-45); anything above 6 draws only the frame */
    switch(m_resource_id)
    {

        case 0:
        case 1:
        {

            Print_Centered((window_left + 103), line_y, str_Food__ovr055);

            line_y += 12;

            Set_Font_Colors_15(1, &COL_HLP_Text[0]);

            icons_end_x = 0;

            label_x = 0;

            first_line_y = line_y;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    line_x = (window_left + 20);

                    amount = abs(m_resource_breakdown[itr]);

                    if(m_resource_breakdown[itr] < 0)
                    {

                        icons_end_x = Draw_Stat_Icons_10_And_1(line_x, (line_y - 1), amount, city_grey_lil_bread_icon_seg, city_grey_big_bread_icon_seg);

                    }
                    else
                    {

                        icons_end_x = Draw_Stat_Icons_10_And_1(line_x, (line_y - 1), amount, city_lil_resource_icon_seg[0], city_big_resource_icon_seg[0]);

                    }

                    if(icons_end_x > label_x)
                    {

                        label_x = icons_end_x;

                    }

                    line_y += 8;

                }

            }

            line_y = first_line_y;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    line_x = label_x;

                    stu_strcpy(GUI_String_1, m_resource_line_labels[itr]);

                    if(itr == 1)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_AnimistsGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 2)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_Granary] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 3)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_FarmersMarket] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 4)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_ForestersGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    Print(line_x, line_y, GUI_String_1);

                    line_y += 8;

                }

            }

        } break;

        case 2:
        {

            Print_Centered((window_left + 103), line_y, str_Production__ovr055);

            line_y += 12;

            Set_Font_Colors_15(1, &COL_HLP_Text[0]);

            icons_end_x = 0;

            label_x = 0;

            first_line_y = line_y;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    line_x = (window_left + 20);

                    amount = abs(m_resource_breakdown[itr]);

                    icons_end_x = Draw_Stat_Icons_10_And_1(line_x, (line_y - 1), amount, city_lil_resource_icon_seg[1], city_big_resource_icon_seg[1]);

                    if(icons_end_x > label_x)
                    {

                        label_x = icons_end_x;

                    }

                    line_y += 8;

                }

            }

            line_y = first_line_y;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    line_x = label_x;

                    stu_strcpy(GUI_String_1, m_resource_line_labels[itr]);

                    if(itr == 3)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_Sawmill] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 4)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_ForestersGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 5)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_MinersGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 6)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_MechaniciansGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    Print(line_x, line_y, GUI_String_1);

                    line_y += 8;

                }

            }

        } break;

        case 3:
        {

            Print_Centered((window_left + 103), line_y, str_BuildingMaintenance__ovr055);

            line_y += 12;

            Set_Font_Colors_15(1, &COL_HLP_Text[0]);

            amount = m_resource_line_count;

            if(amount > RESOURCE_WINDOW_MAX_LINES)
            {

                Print(217, 167, str_More__ovr055);

                amount = RESOURCE_WINDOW_MAX_LINES;

            }

            icons_end_x = 0;

            label_x = 0;

            first_line_y = line_y;

            for(itr = 0; ((itr < amount) && ((m_resource_first_line + itr) < m_resource_line_count)); itr++)
            {

                line_x = (window_left + 20);

                upkeep = abs(bldg_data_table[m_resource_breakdown[(m_resource_first_line + itr)]].maintenance_cost);

                icons_end_x = Draw_Stat_Icons_10_And_1(line_x, (line_y - 1), upkeep, city_lil_resource_icon_seg[2], city_big_resource_icon_seg[2]);

                if(icons_end_x > label_x)
                {

                    label_x = icons_end_x;

                }

                line_y += 8;

            }

            line_y = first_line_y;

            for(itr = 0; ((itr < amount) && ((m_resource_first_line + itr) < m_resource_line_count)); itr++)
            {

                line_x = label_x;

                stu_strcpy(GUI_String_2, bldg_data_table[m_resource_breakdown[(m_resource_first_line + itr)]].name);  /* asm: String_Copy_Far(0000:GUI_String_2, name) - segment 0, which String_Copy_Far takes as DS */

                stu_strcpy(GUI_String_1, GUI_String_2);

                if(_CITIES[_city_idx].bldg_status[m_resource_breakdown[(m_resource_first_line + itr)]] == bs_Replaced)
                {

                    stu_strcat(GUI_String_1, str_Replaced__ovr055);

                }

                Print(line_x, line_y, GUI_String_1);

                line_y += 8;

            }

        } break;

        case 4:
        {

            Print_Centered((window_left + 103), line_y, str_Gold__ovr055);

            line_y += 12;

            Set_Font_Colors_15(1, &COL_HLP_Text[0]);

            icons_end_x = 0;

            label_x = 0;

            first_line_y = line_y;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    line_x = (window_left + 20);

                    amount = abs(m_resource_breakdown[itr]);

                    icons_end_x = Draw_Stat_Icons_10_And_1(line_x, (line_y - 1), amount, city_lil_resource_icon_seg[2], city_big_resource_icon_seg[2]);

                    if(icons_end_x > label_x)
                    {

                        label_x = icons_end_x;

                    }

                    line_y += 8;

                }

            }

            line_y = first_line_y;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    line_x = label_x;

                    stu_strcpy(GUI_String_1, m_resource_line_labels[itr]);

                    if(itr == 5)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_MinersGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 7)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_Marketplace] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 8)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_Bank] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 9)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_MerchantsGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    Print(line_x, line_y, GUI_String_1);

                    line_y += 8;

                }

            }

        } break;

        case 5:
        {

            Print_Centered((window_left + 103), line_y, str_MagicalPower__ovr055);

            line_y += 12;

            Set_Font_Colors_15(1, &COL_HLP_Text[0]);

            icons_end_x = 0;

            label_x = 0;

            first_line_y = line_y;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    line_x = (window_left + 20);

                    /* the Wizards' Guild line (power it consumes) gets a minus sign in front of its icons */
                    if(itr == 7)
                    {

                        if(
                            (_CITIES[_city_idx].bldg_status[bt_WizardsGuild] == bs_Replaced)
                            ||
                            (_CITIES[_city_idx].bldg_status[bt_WizardsGuild] == bs_Built)
                        )
                        {

                            Print((line_x - 4), line_y, str_Minus__ovr055);

                        }

                    }

                    amount = abs(m_resource_breakdown[itr]);

                    icons_end_x = Draw_Stat_Icons_10_And_1(line_x, (line_y - 1), amount, city_lil_resource_icon_seg[3], city_big_resource_icon_seg[3]);

                    if(icons_end_x > label_x)
                    {

                        label_x = icons_end_x;

                    }

                    line_y += 8;

                }

            }

            line_y = first_line_y;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    line_x = label_x;

                    stu_strcpy(GUI_String_1, m_resource_line_labels[itr]);

                    if(itr == 2)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_Shrine] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 3)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_Temple] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 4)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_Parthenon] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 5)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_Cathedral] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 6)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_AlchemistsGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 7)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_WizardsGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 12)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_MinersGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    Print(line_x, line_y, GUI_String_1);

                    line_y += 8;

                }

            }

        } break;

        case 6:
        {

            Print_Centered((window_left + 103), line_y, str_SpellResearch__ovr055);

            line_y += 12;

            Set_Font_Colors_15(1, &COL_HLP_Text[0]);

            icons_end_x = 0;

            label_x = 0;

            first_line_y = line_y;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    line_x = (window_left + 20);

                    amount = abs(m_resource_breakdown[itr]);

                    icons_end_x = Draw_Stat_Icons_10_And_1(line_x, (line_y - 1), amount, city_lil_resource_icon_seg[4], city_big_resource_icon_seg[4]);

                    if(icons_end_x > label_x)
                    {

                        label_x = icons_end_x;

                    }

                    line_y += 8;

                }

            }

            line_y = first_line_y;

            for(itr = 0; itr < RESOURCE_BREAKDOWN_LINES; itr++)
            {

                if(m_resource_breakdown[itr] != 0)
                {

                    line_x = label_x;

                    stu_strcpy(GUI_String_1, m_resource_line_labels[itr]);

                    if(itr == 0)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_Library] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 1)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_SagesGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 2)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_University] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    if(itr == 3)
                    {

                        if(_CITIES[_city_idx].bldg_status[bt_WizardsGuild] == bs_Replaced)
                        {

                            stu_strcat(GUI_String_1, str_Replaced__ovr055);

                        }

                    }

                    Print(line_x, line_y, GUI_String_1);

                    line_y += 8;

                }

            }

        } break;

    }

}


// WZD o55p40
// drake178: N/A  sub_4E507()
/*
draws 'value' as a row of tens icons then a row of ones icons, starting at x; returns the x after the last icon (x unchanged for 0)
ones are packed tighter (6 px) when there are more than 3
*/
int16_t Draw_Stat_Icons_10_And_1(int16_t x, int16_t y, int16_t value, SAMB_ptr ones_icon_seg, SAMB_ptr tens_icon_seg)
{
    int16_t tens_count = 0;
    int16_t icon_spacing = 0;
    int16_t itr = 0;  // _SI_
    int16_t icon_x = 0;  // _DI_

    icon_x = x;

    tens_count = (value / 10);

    if(tens_count > 0)
    {

        icon_spacing = 8;

        for(itr = 0; itr < tens_count; itr++)
        {

            Draw((icon_x + (itr * icon_spacing)), y, tens_icon_seg);

        }

        icon_x = (icon_x + (tens_count * icon_spacing) + 6);

        value = (value - (tens_count * 10));

    }

    if(value > 0)
    {

        if(value > 3)
        {

            icon_spacing = 6;

        }
        else
        {

            icon_spacing = 8;

        }

        for(itr = 0; itr < value; itr++)
        {

            Draw((icon_x + (itr * icon_spacing)), y, ones_icon_seg);

        }

        icon_x = (icon_x + (value * icon_spacing) + 4);

    }

    return icon_x;

}
