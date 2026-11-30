
#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_LOG.h"

#include "../../ext/stu_compat.h"

#include "../../MoX/src/MOX_BASE.h"
#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/Help.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_SET.h"  /* magic_set */
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/SOUND.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/Util.h"
#include "../../MoX/src/Video.h"
#include "../../MoX/src/paragrph.h"
#include "../../MoX/src/EMS/EMS.h"

#include "City_ovr55.h"
#include "CITYCALC.h"
#include "CITYSCAP.h"
#include "Lair.h"
#include "MainScr.h"
#include "MainScr_Maps.h"
#include "MOM_SCR.h"
#include "ProdScr.h"
#include "RACETYPE.h"
#include "SBookScr.h"
#include "UNITTYPE.h"   // WTFMATE
#include "UnitView.h"
#include "WZD_o143.h"
#include "WZD_o146.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "CityScr.h"



// WZD dseg:2A8A                                                 BEGIN:  ovr054 - Strings  (City Screen)

// WZD dseg:2A8A 58                                              
char str_hotkey_X[] = "X";
// WZD dseg:2A8B
char emptystring__ovr054[] = "";  // string optimizer

// WZD dseg:2A8C
char aPopulation[] = "population";
// WZD dseg:2A97
char aProduction[] = "production";
// WZD dseg:2AA2
char aCity_0[] = "city";
// WZD dseg:2AA7
char aWalls[] = "walls";
// WZD dseg:2AAD
char aDoYouWishToSpend[] = "Do you wish to spend \x02";
// WZD dseg:2AC4
char aGold_3[] = " Gold";
// WZD dseg:2ACB
char aByPurchasing[] = "\x01  by purchasing ";
// WZD dseg:2AD9
char cnst_Space[] = " ";  // string optimizer
// WZD dseg:2ADB
char cnst_QuestionMark[] = "?";
// WZD dseg:2ADD
char cnst_SpellCancel_Msg[] = "Do you wish to turn off the \x02";
// WZD dseg:2AFB
char cnst_SpellCnclMsg_12[] = "\x01  spell?";
// WZD dseg:2B04
char aYouCanOnlySellBackO[] = "You can only sell back one building each turn.";
// WZD dseg:2B31
char cnst_Dot[] = ".";  // string optimizer
// WZD dseg:2B33
char aSellingBackYour[] = "Selling back your \x02";
// WZD dseg:2B33
char aWillCeaseProductionOfYour1[] = "\x01 will cease production of your \x02";
// WZD dseg:2B69
char aWillCeaseProductionOfYour2[] = "\x01.";
// WZD dseg:2B6C
char str_sell_back_1[] = "Do you wish to sell back the \x02";
// WZD dseg:2B8B
char str_sell_back_2[] = "\x01 for ";
// WZD dseg:2B92
char str_sell_back_3[] = " gold?";
// WZD dseg:2B99
char str_cannot_sell_back_1[] = "You cannot sell back the ";
// WZD dseg:2BB3
char str_cannot_sell_back_2[] = " because it is required by the ";

// WZD dseg:2BD3
char proddescr_tradegoods[] = "Converts production to gold.";
// WZD dseg:2BF0
char proddescr_housing[] = "Increases population growth rate.";

// WZD dseg:2C12
char cnst_Sp_Of_Sp[] = " of ";
// WZD dseg:2C17
char aPlague[] = " (Plague)";
// WZD dseg:2C21
char aPop_Boom[] = " (Pop. Boom)";
// WZD dseg:2C2E
char aPopulation_0[] = "Population: ";
// WZD dseg:2C3B
char cnst_Comma_0[] = ",";
// WZD dseg:2C3D
char a00[] = "00";
// WZD dseg:2C40
char cnst_SpaceOpenBrace[] = " (";
// WZD dseg:2C43
char cnst_Plus[] = "+";
// WZD dseg:2C45
char aTurns_0[] = "Turns";
// WZD dseg:2C4B
char aTurn_0[] = "Turn";
// WZD dseg:2C50
char str_hotkey_B[] = "B";
// WZD dseg:2C52
char str_hotkey_C[] = "C";
// WZD dseg:2C54
char str_hotkey_O[] = "O";
// WZD dseg:2C56
char str_hotkey_ESC[] = "\x0B";
// WZD dseg:2C58
char aThe_2[] = "The ";
// WZD dseg:2C5D
char aHasCompletedTheCons[] = " has completed the construction of ";
// WZD dseg:2C81
char music_lbx_file__ovr054[] = "MUSIC";
// WZD dseg:2C87
char cstr_NameStartingCity[] = "Name Starting City";


// WZD dseg:2C87                                                 END:  ovr054 - Strings  (City Screen)





// WZD dseg:9936
SAMB_ptr city_background_seg;

// WZD dseg:9938
SAMB_ptr city_block_out_seg;

// WZD dseg:993A
SAMB_ptr city_full_resource_seg;

// WZD dseg:993C
SAMB_ptr city_reqd_resource_seg;

// WZD dseg:993E
SAMB_ptr city_lock_buy_button_seg;

// WZD dseg:9940
SAMB_ptr city_ok_button_seg;

// WZD dseg:9942
SAMB_ptr city_buy_button_seg;

// WZD dseg:9944
SAMB_ptr city_change_button_seg;



// WZD o54p01
/* was City_Screen__WIP() */
void City_Screen(void)
{
    int16_t entered_without_stack = 0;  /* asm: zz_active_stack_flag */
    int16_t city_rebel_count = 0;
    int16_t required_farmer_count = 0;
    int16_t uv_y2 = 0;
    int16_t uv_x2 = 0;
    int16_t uv_y1 = 0;
    int16_t uv_x1 = 0;
    int16_t cityscape_bldg_idx = 0;
    int16_t building_value = 0;
    int16_t hotkey_x_field_idx = 0;
    int16_t city_wy = 0;
    int16_t city_wx = 0;
    // IDK_Row__prod_idx
    int16_t product_unit_type = 0;
    int16_t unit_type = 0;
    int16_t reqd_bldg_idx = 0;  // IDK_Row__prod_idx
    // int16_t itr = 0;
    int16_t itr_stack = 0;  // itr
    int16_t itr_cityscape = 0;  // itr
    int16_t itr_job_fields = 0;  // itr
    int16_t itr_ench_fields = 0;  // itr
    int16_t itr_entity_row = 0;  // IDK_Row__prod_idx
    int16_t itr_entity_col = 0;  // itr
    int16_t screen_changed = 0;
    int16_t leave_screen = 0;
    int16_t input_field_idx = 0;  // _DI_
    int16_t debug_print_row = 0;  // _SI_
    // int16_t itr;  // DNE in Dasm
    int16_t itr = 0;  /* CLAUDE */  /* asm: itr [bp-6] */


    Set_City_Screen_Help_List();


    if((_page_flip_effect != pfe_Default) && (_page_flip_effect != pfe_Dissolve))
    {
        _page_flip_effect = pfe_Default;
    }


    _active_stack_has_path = ST_FALSE;


    Deactivate_Auto_Function();
    
    Assign_Auto_Function(City_Screen_Draw, 1);


    City_Screen_Load();


    city_map_wx = 0;
    city_map_wy = 0;

    City_Center_Map(&city_map_wx, &city_map_wy, _CITIES[_city_idx].wx, _CITIES[_city_idx].wy, _map_plane);


    _garrison_window_start_x = 215;
    _garrison_window_start_y = 102;


    entered_without_stack = ST_FALSE;
    // if(_unit_stack_count != 0)
    if(_unit_stack_count == 0)  /* CLAUDE */  /* REBUG */  /* asm: cmp [_unit_stack_count], 0 / jnz skip */
    {
        entered_without_stack = ST_TRUE;
    }


    city_wx = _CITIES[_city_idx].wx;
    city_wy = _CITIES[_city_idx].wy;

    Select_Unit_Stack(_current_player_idx, &city_map_wx, &city_map_wy, _map_plane, city_wx, city_wy);

    Set_Draw_Active_Stack_Always();

    Set_Entities_On_Map_Window(city_map_wx, city_map_wy, _map_plane);

    Reset_Map_Draw();


    City_Screen_Required_Buildings_List(_city_idx);

    Do_Build_City_Enchantment_List();


    required_farmer_count = City_Minimum_Farmers(_city_idx);

    if(_CITIES[_city_idx].farmer_count < required_farmer_count)
    {

        CITIES_FARMER_COUNT(_city_idx, required_farmer_count);

    }

    city_rebel_count = City_Rebel_Count(_city_idx);

    if(_CITIES[_city_idx].farmer_count > (_CITIES[_city_idx].population - city_rebel_count))
    {

        CITIES_FARMER_COUNT(_city_idx, (_CITIES[_city_idx].population - city_rebel_count));

    }

    if(_CITIES[_city_idx].construction == bt_NONE)
    {

        CITIES_CONSTRUCTION(_city_idx, bt_Housing);

    }


    Do_City_Calculations(_city_idx);


    m_city_production_cost = City_Production_Cost(_CITIES[_city_idx].construction, _city_idx);

    m_city_n_turns_to_produce = City_N_Turns_To_Produce(m_city_production_cost, _city_idx);


    // if(_CITIES[_city_idx].construction < 100)
    // {
    //     String_Copy_Far(m_city_screen_product_name, bldg_data_table[_CITIES[_city_idx].construction].name);
    // }
    // else
    // {
    //     Row = (_CITIES[_city_idx].construction - 100);
    //     stu_strcpy(m_city_screen_product_name, *_unit_type_table[Row].name);
    // }
    /* CLAUDE */  /* REBUG */  /* asm: cmp construction, 100 / jl - the unit name is the fall-through branch */
    if(_CITIES[_city_idx].construction >= bt_NUM_BUILDINGS)
    {

        product_unit_type = (_CITIES[_city_idx].construction - bt_NUM_BUILDINGS);

        stu_strcpy(m_city_screen_product_name, *_unit_type_table[product_unit_type].name);

    }
    else
    {

        String_Copy_Far(m_city_screen_product_name, bldg_data_table[_CITIES[_city_idx].construction].name);

    }

    cityscape_bldg_count = 0;

    City_Can_Buy_Product();

    city_screen_scanned_field = ST_UNDEFINED;


    City_Screen_Allocate_First_Block();


    Do_City_Calculations(_city_idx);

    m_city_production_cost = City_Production_Cost(_CITIES[_city_idx].construction, _city_idx);

    m_city_n_turns_to_produce = City_N_Turns_To_Produce(m_city_production_cost, _city_idx);


    Reset_Cycle_Palette_Color();

    Set_Input_Delay(2);

    screen_changed = ST_FALSE;

    leave_screen = ST_FALSE;

    city_screen_scanned_field = ST_UNDEFINED;

    while(leave_screen == ST_FALSE)
    {

        Mark_Time();

        City_Screen_Add_Fields();

        // hotkey_x_field_idx = Add_Hot_Key(cnst_HOTKEY_X);
        hotkey_x_field_idx = Add_Hot_Key("X");

        input_field_idx = Get_Input();

        city_screen_scanned_field = Scan_Input();



        /*
            BEGIN:  Left-Click Resource Row
        */
        for(itr = 0; itr < 7; itr++)
        {
            if(city_resources_rows_fields[itr] == input_field_idx)
            {
                Resource_Breakdown(itr);
                screen_changed = ST_TRUE;
                City_Screen_Load();
                Deactivate_Help_List();
                Set_City_Screen_Help_List();
                Assign_Auto_Function(City_Screen_Draw, 1);
                City_Can_Buy_Product();
                if(_CITIES[_city_idx].construction >= bt_NUM_BUILDINGS)  // bt_MAX_BLDG_IDX
                {
                    unit_type = (_CITIES[_city_idx].construction - bt_NUM_BUILDINGS);
                    stu_strcpy(m_city_screen_product_name, *_unit_type_table[unit_type].name);
                }
                else
                {
                    String_Copy_Far(m_city_screen_product_name, bldg_data_table[_CITIES[_city_idx].construction].name);
                }
                City_Screen_Allocate_First_Block();
                Do_Build_City_Enchantment_List();
                city_screen_scanned_field = ST_UNDEFINED;
                screen_changed = ST_TRUE;
                Clear_Fields();
                cityscape_bldg_count = 0;
                Set_Input_Delay(2);
                break;  /* CLAUDE */  /* REBUG */  /* asm: jmp short loc_47FF5 - leaves the loop after the match */
            }
        }
        /*
            END:  Left-Click Resource Row
        */


        /*
            BEGIN:  Hot-Key X
        */
        if(input_field_idx == hotkey_x_field_idx)
        {

            Clear_Screens();

            debug_print_row = 5;

            debug_print_row ++;

            PSTRM(0, debug_print_row, _CITIES[_city_idx].population, aPopulation);  // "population"

            debug_print_row++;

            PSTRM(0, debug_print_row, _CITIES[_city_idx].production_units, aProduction);  // "production"

            debug_print_row++;

            for(itr = 0; itr < 20; itr++)
            {

                ST_PSTR(itr, debug_print_row, _CITIES[_city_idx].bldg_status[itr]);

            }

            debug_print_row++;

            for(itr = 20; itr < NUM_BUILDINGS; itr++)
            {

                ST_PSTR((itr - 20), debug_print_row, _CITIES[_city_idx].bldg_status[itr]);

            }

            debug_print_row++;

            ST_PSTR(0, debug_print_row, _CITIES[_city_idx].wx);

            ST_PSTR(5, debug_print_row, _CITIES[_city_idx].wy);

            ST_PSTR(10, debug_print_row , _CITIES[_city_idx].wp);

            debug_print_row++;

            PSTRM(0, debug_print_row, _city_idx, aCity_0);  // "city"

            debug_print_row++;

            PSTRM(0, debug_print_row, _CITIES[_city_idx].bldg_status[bt_CityWalls], aWalls);  // "walls"

            for(itr_entity_row = 0; itr_entity_row < 5; itr_entity_row++)
            {

                for(itr_entity_col = 0; itr_entity_col < 5; itr_entity_col++)
                {

                    ST_PSTR(itr_entity_col, itr_entity_row, entities_on_movement_map[((itr_entity_row * MAP_WIDTH) + itr_entity_col)]);

                }

            }

            // TODO  DOMSDOS  getch();  BCPP30 library function
            Wait_For_Input();
            Reset_Map_Draw();


        }
        /*
            END:  Hot-Key X
        */


        /*
            BEGIN:  Left-Click Up Button - City Enchantment List
        */
        if(input_field_idx == city_up_button)
        {

            Play_Left_Click();

            city_enchantment_display_first -= 6;

            if(city_enchantment_display_first < 0)
            {

                // city_enchantment_display_first = ((city_enchantment_list_count * 6) / 6);
                city_enchantment_display_first = ((city_enchantment_list_count / 6) * 6);  /* CLAUDE */  /* REBUG */  /* asm: idiv bx (6) / mov dx, 6 / imul dx */

            }

            if(city_enchantment_display_first >= city_enchantment_list_count)
            {

                city_enchantment_display_first = (city_enchantment_list_count - 6);

            }

            screen_changed = ST_TRUE;

        }
        /*
            END:  Left-Click Up Button - City Enchantment List
        */


        /*
            BEGIN: Left-Click Down Button - City Enchantment List
        */
        if(input_field_idx == city_dn_button)
        {

            Play_Left_Click();

            city_enchantment_display_first += 6;

            if(city_enchantment_display_first >= city_enchantment_list_count)
            {

                city_enchantment_display_first = 0;

            }

            screen_changed = ST_TRUE;

        }
        /*
            END: Left-Click Down Button - City Enchantment List
        */


        /*
            BEGIN:  Left-Click Change Button
        */
        {
            if(input_field_idx == city_screen_change_button)
            {
                Play_Left_Click();
                production_screen_return_screen = 2;  // {1: CityList Screen, 2: City Screen}
                Production_Screen();
                City_Screen_Load();
                Deactivate_Help_List();
                Set_City_Screen_Help_List();
                Assign_Auto_Function(City_Screen_Draw, 1);
                Do_City_Calculations(_city_idx);
                m_city_production_cost = City_Production_Cost(_CITIES[_city_idx].construction, _city_idx);
                m_city_n_turns_to_produce = City_N_Turns_To_Produce(m_city_production_cost, _city_idx);
                City_Can_Buy_Product();
                // if(_CITIES[_city_idx].construction < 100)
                // {
                //     String_Copy_Far(m_city_screen_product_name, bldg_data_table[_CITIES[_city_idx].construction].name);
                // }
                // else
                // {
                //     Row = (_CITIES[_city_idx].construction - 100);
                //     stu_strcpy(m_city_screen_product_name, *_unit_type_table[Row].name);
                // }
                /* CLAUDE */  /* REBUG */  /* asm: cmp construction, 100 / jl - the unit name is the fall-through branch */
                if(_CITIES[_city_idx].construction >= bt_NUM_BUILDINGS)
                {
                    product_unit_type = (_CITIES[_city_idx].construction - bt_NUM_BUILDINGS);
                    stu_strcpy(m_city_screen_product_name, *_unit_type_table[product_unit_type].name);
                }
                else
                {
                    String_Copy_Far(m_city_screen_product_name, bldg_data_table[_CITIES[_city_idx].construction].name);
                }
                City_Screen_Allocate_First_Block();
                production_screen_return_screen = 2;
                screen_changed = ST_TRUE;
            }
        }
        /*
            END:  Left-Click Change Button
        */


        /*
            BEGIN:  Left-Click OK Button  ||  Hot-Key ESC
        */
        {
            if((input_field_idx == city_screen_ok_button) || (input_field_idx == city_screen_esc_hotkey))
            {
                _unit_stack_count = 0;
                Play_Left_Click();
                _prev_world_x = _map_x;
                _prev_world_y = _map_y;
                Deactivate_Auto_Function();
                Deactivate_Help_List();
                if(entered_without_stack == ST_TRUE)
                {
                    _unit_stack_count = 0;  // BUGBUG  does this always above - what is controlled by _unit_stack_count?
                    // jmp     short $+2
                }
                leave_screen = ST_TRUE;
                current_screen = scr_Main_Screen;
            }
        }
        /*
            END:  Left-Click OK Button  ||  Hot-Key ESC
        */


        /*
            BEGIN:  Left-Click Buy Button
        */
        {
            if(input_field_idx == city_screen_buy_button)
            {
                Play_Left_Click();
                building_value = _players[_current_player_idx].gold_reserve;
                if(
                    (m_city_n_turns_to_produce > 1)
                    &&
                    (City_Cost_To_Buy_Product(_city_idx) <= building_value)
                )
                {
                    Deactivate_Help_List();
                    Set_Mouse_List(1, mouse_list_default);
                    stu_strcpy(GUI_String_1, aDoYouWishToSpend);  // "Do you wish to spend \x02"
                    stu_itoa(City_Cost_To_Buy_Product(_city_idx), GUI_String_2, 10);
                    stu_strcat(GUI_String_1, GUI_String_2);
                    stu_strcat(GUI_String_1, aGold_3);  // " Gold"
                    stu_strcat(GUI_String_1, aByPurchasing);  // "\x01 by purchasing"
                    stu_strcat(GUI_String_1, An(m_city_screen_product_name));
                    stu_strcat(GUI_String_1, cnst_Space);  // " "
                    stu_strcat(GUI_String_1, m_city_screen_product_name);
                    stu_strcat(GUI_String_1, cnst_QuestionMark);  // "?"
                    if(Confirmation_Box(GUI_String_1) == ST_TRUE)
                    {
                        Player_City_Buy_Production(_current_player_idx, _city_idx);
                    }
                    Deactivate_Auto_Function();
                    Assign_Auto_Function(City_Screen_Draw, 1);
                    Do_City_Calculations(_city_idx);
                    m_city_production_cost = City_Production_Cost(_CITIES[_city_idx].construction, _city_idx);
                    m_city_n_turns_to_produce = City_N_Turns_To_Produce(m_city_production_cost, _city_idx);
                    City_Can_Buy_Product();
                    // ¿ BUG ? jmp     short $+2
                }
                // @@WrapUp_BuyButton:
                Deactivate_Auto_Function();
                Assign_Auto_Function(City_Screen_Draw, 1);
                screen_changed = ST_TRUE;
                Reset_Map_Draw();
                Deactivate_Help_List();
                Set_City_Screen_Help_List();
            }
        }
        /*
            END:  Left-Click Buy Button
        */


        /*
            BEGIN:  Left-Click City Enchantment
        */
        /*
            Confirmation_Box()
            "Do you wish to turn off the " ... " spell?"
        */
        for(itr_ench_fields = 0; itr_ench_fields < city_enchantment_display_count; itr_ench_fields++)
        {

            if(
                (city_enchantment_fields[itr_ench_fields] == input_field_idx)
                &&
                (city_enchantment_owner_list[(city_enchantment_display_first + itr_ench_fields)] == _current_player_idx)
            )
            {

                Play_Left_Click();

                Deactivate_Help_List();

                stu_strcpy(GUI_String_1, cnst_SpellCancel_Msg);  // "Do you wish to turn off the \x02"

                stu_strcat(GUI_String_1, _city_enchantment_names[city_enchantment_list[(city_enchantment_display_first + itr_ench_fields)]]);

                stu_strcat(GUI_String_1, cnst_SpellCnclMsg_12);

                if(Confirmation_Box(GUI_String_1) == ST_TRUE)
                {

                    Turn_Off_City_Enchantment(_city_idx, city_enchantment_list[(city_enchantment_display_first + itr_ench_fields)]);

                    Build_City_Enchantment_List(_city_idx, city_enchantment_list, city_enchantment_owner_list, &city_enchantment_list_count);

                    city_enchantment_display_scroll_flag = ST_FALSE;

                    if(city_enchantment_list_count > 6)
                    {

                        city_enchantment_display_scroll_flag = ST_TRUE;

                    }
                    else
                    {

                        // city_enchantment_display_scroll_flag = ST_FALSE;
                        city_enchantment_display_first = ST_FALSE;  /* CLAUDE */  /* REBUG */  /* asm: mov [city_enchantment_display_first], e_ST_FALSE */

                    }

                    Do_City_Calculations(_city_idx);

                    m_city_production_cost = City_Production_Cost(_CITIES[_city_idx].construction, _city_idx);

                    m_city_n_turns_to_produce = City_N_Turns_To_Produce(m_city_production_cost, _city_idx);

                }

                Deactivate_Auto_Function();

                Assign_Auto_Function(City_Screen_Draw, 1);

                screen_changed = ST_TRUE;

                Reset_Map_Draw();

                Deactivate_Help_List();

                Set_City_Screen_Help_List();

                break;  /* CLAUDE */  /* REBUG */  /* asm: jmp short loc_4863B - leaves the loop after the match */

            }

        }
        /*
            END:  Left-Click City Enchantment
        */


        /*
            BEGIN:  Left-Click Cityscape - Sell Building
        */
        /*
            lotsa logic
                ...only one per turn
                ...will cease production
                ...do you wish to sell
            City_Can_Sell_Building()
        */
        for(itr_cityscape = 0; itr_cityscape < city_cityscape_field_count; itr_cityscape++)
        {
            if(city_cityscape_fields[itr_cityscape] == input_field_idx)
            {
                Play_Left_Click();
                cityscape_bldg_idx = cityscape_bldg_fields[itr_cityscape].field_bldg_idx;

                if(cityscape_bldg_idx <= NUM_BUILDINGS)
                {

                    if(_CITIES[_city_idx].sold_building == ST_TRUE)
                    {
                        Warn0(aYouCanOnlySellBackO);  // "You can only sell back one building each turn."
                    }
                    else
                    {
                        // BUGBUG  return boolean is backwards
                        // TODO  rename to ¿ ? ~ NOT required / can sell
                        if(City_Building_Has_Requirement(cityscape_bldg_idx, _city_idx, &reqd_bldg_idx) == ST_TRUE)
                        {
                            Deactivate_Help_List();

                            reqd_bldg_idx = ST_FALSE;

                            if(City_Building_Not_Needed_For_Product(_city_idx, cityscape_bldg_idx) == ST_FALSE)
                            {
                                stu_strcpy(GUI_String_1, aSellingBackYour);  // "Selling back your \x02"
                                stu_strcpy(GUI_String_2, bldg_data_table[cityscape_bldg_idx].name);
                                stu_strcat(GUI_String_1, GUI_String_2);
                                stu_strcat(GUI_String_1, aWillCeaseProductionOfYour1);  // "\x01 will cease production of your \x02"
                                if(_CITIES[_city_idx].construction >= bt_NUM_BUILDINGS)
                                {
                                    stu_strcat(GUI_String_1, *_unit_type_table[(_CITIES[_city_idx].construction - bt_NUM_BUILDINGS)].name);
                                }
                                else
                                {
                                    stu_strcpy(GUI_String_2, bldg_data_table[_CITIES[_city_idx].construction].name);
                                    stu_strcat(GUI_String_1, GUI_String_2);
                                }
                                stu_strcat(GUI_String_1, aWillCeaseProductionOfYour2);
                                Warn0(GUI_String_1);
                                reqd_bldg_idx = ST_TRUE;
                            }

                            Deactivate_Help_List();

                            building_value = City_Sell_Building_Value(cityscape_bldg_idx, _city_idx);

                            stu_strcpy(GUI_String_1, str_sell_back_1);  // "Do you wish to sell back the \x02"
                            stu_strcpy(GUI_String_2, bldg_data_table[cityscape_bldg_idx].name);
                            stu_strcat(GUI_String_1, GUI_String_2);
                            stu_strcat(GUI_String_1, str_sell_back_2);  // "\x01 for "
                            stu_itoa(building_value, GUI_String_2, 10);
                            stu_strcat(GUI_String_1, GUI_String_2);
                            stu_strcat(GUI_String_1, str_sell_back_3);  // " gold?"

                            if(Confirmation_Box(GUI_String_1) == ST_TRUE)
                            {
                                City_Sell_Building(cityscape_bldg_idx, _city_idx, building_value);

                                if(reqd_bldg_idx == ST_TRUE)
                                {
                                    _CITIES[_city_idx].construction = bt_Housing;
                                }

                                City_Screen_Required_Buildings_List(_city_idx);
                                Do_City_Calculations(_city_idx);
                                m_city_production_cost = City_Production_Cost(_CITIES[_city_idx].construction, _city_idx);
                                m_city_n_turns_to_produce = City_N_Turns_To_Produce(m_city_production_cost, _city_idx);
                                City_Can_Buy_Product();
                                if(_CITIES[_city_idx].construction >= bt_NUM_BUILDINGS)
                                {
                                    reqd_bldg_idx = (_CITIES[_city_idx].construction - bt_NUM_BUILDINGS);
                                    stu_strcpy(m_city_screen_product_name, *_unit_type_table[reqd_bldg_idx].name);
                                }
                                else
                                {
                                    stu_strcpy(m_city_screen_product_name, bldg_data_table[_CITIES[_city_idx].construction].name);
                                }

                                CITIES_SOLD_BUILDING(_city_idx, ST_TRUE);

                            }

                        }
                        else
                        {
                            Deactivate_Help_List();

                            if(reqd_bldg_idx > ST_UNDEFINED)
                            {
                                stu_strcpy(GUI_String_1, str_cannot_sell_back_1);  // "You cannot sell back the "
                                stu_strcpy(GUI_String_2, bldg_data_table[cityscape_bldg_idx].name);
                                stu_strcat(GUI_String_1, GUI_String_2);
                                stu_strcat(GUI_String_1, str_cannot_sell_back_2);  // " because it is required by the "
                                stu_strcpy(GUI_String_2, bldg_data_table[reqd_bldg_idx].name);
                                stu_strcat(GUI_String_1, GUI_String_2);
                                stu_strcat(GUI_String_1, cnst_Dot);  // "."
                                Copy_On_To_Off_Page();
                                Clear_Fields();
                                Warn0(GUI_String_1);
                            }

                        }

                    }

                }

                Deactivate_Auto_Function();
                Assign_Auto_Function(City_Screen_Draw, 1);
                screen_changed = ST_TRUE;
                Reset_Map_Draw();
                Deactivate_Help_List();
                Set_City_Screen_Help_List();
                break;
            }
        }
        /*
            END:  Left-Click Cityscape - Sell Building
        */

        /*
            BEGIN:  Left-Click Unit Window
        */
        {
            // itr
            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {
                if(g_unit_window_fields[itr_stack] == input_field_idx)
                {
                    Play_Left_Click();
                    _prev_world_x = _map_x;
                    _prev_world_y = _map_y;
                    leave_screen = ST_TRUE;
                    current_screen = scr_Main_Screen;
                    if(all_units_moved == ST_TRUE)
                    {
                        all_units_moved = ST_FALSE;
                    }
                    break;
                }
            }
        }
        /*
            END:  Left-Click Unit Window
        */

        /*
            BEGIN:  Right-Click Unit Window
        */
        {
            // itr
            for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
            {
                if(-(g_unit_window_fields[itr_stack]) == input_field_idx)
                {
                    City_Screen_Garrison_Window_Picture_Coords(itr_stack, &uv_x1, &uv_y1, &uv_x2, &uv_y2);
                    Main_Unit_Statistics_Window(_unit_stack[itr_stack].unit_idx, (uv_x1 + 1), (uv_y1 + 1), (uv_x2 + 1), (uv_y2 + 1));
                    Assign_Auto_Function(City_Screen_Draw, 1);
                    City_Screen_Load();
                    City_Screen_Required_Buildings_List(_city_idx);
                    if(_CITIES[_city_idx].construction >= bt_NUM_BUILDINGS)
                    {
                        unit_type = (_CITIES[_city_idx].construction - bt_NUM_BUILDINGS);
                        stu_strcpy(m_city_screen_product_name, *_unit_type_table[unit_type].name);
                    }
                    else
                    {
                        stu_strcpy(m_city_screen_product_name, bldg_data_table[_CITIES[_city_idx].construction].name);
                    }
                    screen_changed = ST_TRUE;
                    City_Screen_Allocate_First_Block();
                    city_wx = _CITIES[_city_idx].wx;
                    city_wy = _CITIES[_city_idx].wy;
                    Select_Unit_Stack(_current_player_idx, &city_map_wx, &city_map_wy, _map_plane, city_wx, city_wy);
                    Do_Build_City_Enchantment_List();
                    Reset_Map_Draw();
                    Deactivate_Help_List();
                    Set_City_Screen_Help_List();
                    break;
                }
            }
        }
        /*
            END:  Right-Click Unit Window
        */

        /*
            BEGIN:  Left-Click Population Row
        */
        for(itr_job_fields = 0; ((_CITIES[_city_idx].population - City_Rebel_Count(_city_idx)) > itr_job_fields); itr_job_fields++)
        {
            if(city_population_row_fields[itr_job_fields] == input_field_idx)
            {
                Play_Left_Click();
                required_farmer_count = City_Minimum_Farmers(_city_idx);
                city_rebel_count = City_Rebel_Count(_city_idx);  /* OGBUG  this city_rebel_count is never used */
                if(required_farmer_count == 0)
                {
                    if(_CITIES[_city_idx].farmer_count == 0)
                    {
                        CITIES_FARMER_COUNT(_city_idx, (itr_job_fields + 1));
                    }
                    else
                    {
                        if(itr_job_fields == 0)
                        {
                            CITIES_FARMER_COUNT(_city_idx, 0);
                        }
                        else
                        {
                            CITIES_FARMER_COUNT(_city_idx, (itr_job_fields + 1));
                        }
                    }
                }
                else
                {
                    if(itr_job_fields < required_farmer_count)
                    {
                        CITIES_FARMER_COUNT(_city_idx, required_farmer_count);
                    }
                    else
                    {
                        CITIES_FARMER_COUNT(_city_idx, (itr_job_fields + 1));
                    }
                }
                Do_City_Calculations(_city_idx);
                m_city_production_cost = City_Production_Cost(_CITIES[_city_idx].construction, _city_idx);
                m_city_n_turns_to_produce = City_N_Turns_To_Produce(m_city_production_cost, _city_idx);
                Do_City_Calculations(_city_idx);
                City_Can_Buy_Product();
                break;
            }
        }

        /*
            END:  Left-Click Population Row
        */


        if((leave_screen == ST_FALSE) && (screen_changed == ST_FALSE))
        {

            City_Screen_Draw();

            s146p5_empty_function();

            PageFlip_FX();

            Release_Time(1);

        }

        screen_changed = ST_FALSE;

    }

    // @@Leave_Screen
    cityscreen_city_built_bldg_idx = ST_UNDEFINED;
    Deactivate_Auto_Function();
    Deactivate_Help_List();
    Clear_Fields();
    Reset_Window();
    Reset_Draw_Active_Stack();

}


// WZD o54p02
/* was City_Screen_Draw__WIP() */
void City_Screen_Draw(void)
{
    int16_t itr = 0;  // _SI_

    /*
        BEGIN:  Help Entries
    */

    _help_entries[1].help_idx = (HLP_BARBARIAN_TOWNSFOLK + _CITIES[_city_idx].race);

    _help_entries[2].help_idx = ST_UNDEFINED;

    // if(_CITIES[_city_idx].food_units > 0)
    if(_CITIES[_city_idx].food_units > 0)  /* CLAUDE */  /* REBUG */  /* asm: cmp [byte], 0 / jbe - an unsigned byte compare */
    {

        _help_entries[2].help_idx = HLP_FOOD;

    }

    _help_entries[3].help_idx = ST_UNDEFINED;

    // if(_CITIES[_city_idx].production_units > 0)
    if(_CITIES[_city_idx].production_units > 0)  /* CLAUDE */  /* REBUG */  /* asm: cmp [byte], 0 / jbe - an unsigned byte compare */
    {

        _help_entries[3].help_idx = HLP_PRODUCTION;

    }

    _help_entries[4].help_idx = ST_UNDEFINED;

    // if(_CITIES[_city_idx].gold_units > 0)
    /* CLAUDE */  /* REBUG */  /* asm: cmp gold_units, 0 / ja set / cmp building_maintenance, 0 / jbe skip - the building maintenance test was missing */
    if(
        (_CITIES[_city_idx].gold_units > 0)
        ||
        (_CITIES[_city_idx].building_maintenance > 0)
    )
    {

        _help_entries[4].help_idx = HLP_GOLD_City;

    }

    _help_entries[5].help_idx = ST_UNDEFINED;

    if(_CITIES[_city_idx].mana_units > 0)
    {

        _help_entries[5].help_idx = HLP_MAGICAL_POWER;

    }

    _help_entries[6].help_idx = ST_UNDEFINED;

    // if(_CITIES[_city_idx].research_units > 0)
    if(_CITIES[_city_idx].research_units > 0)  /* CLAUDE */  /* REBUG */  /* asm: cmp [byte], 0 / jbe - an unsigned byte compare */
    {

        _help_entries[6].help_idx = HLP_SPELL_RESEARCH_City;

    }

    _help_entries[7].help_idx = HLP_ENCHANTMENTS_City;

    for(itr = 0; itr < 6; itr++)
    {

        _help_entries[(16 + itr)].help_idx = ST_UNDEFINED;

    }

    if(city_enchantment_display_count > 0)
    {

        _help_entries[7].help_idx = ST_UNDEFINED;

        for(itr = 0; itr < city_enchantment_display_count; itr++)
        {

            _help_entries[(16 + itr)].help_idx = City_Enchantment_HelpIdx(city_enchantment_list[(city_enchantment_display_first + itr)]);

        }

    }

    _help_entries[9].help_idx = HLP_CITY_SCAPE;

    for(itr = 0; itr < city_cityscape_field_count; itr++)
    {

        if(city_cityscape_fields[itr] == city_screen_scanned_field)
        {

            if(cityscape_bldg_fields[itr].field_bldg_idx >= bt_NUM_BUILDINGS)
            {

                _help_entries[9].help_idx = (HLP_SUMMONING_CIRCLE + (cityscape_bldg_fields[itr].field_bldg_idx - bt_NUM_BUILDINGS));

            }
            else
            {

                _help_entries[9].help_idx = (HLP_TRADE_GOODS + (cityscape_bldg_fields[itr].field_bldg_idx - 1));

            }

            break;  /* CLAUDE */  /* REBUG */  /* asm: jmp short loc_48F44 - leaves the loop after the match */

        }

    }

    _help_entries[14].help_idx = ST_UNDEFINED;

    /*
        END:  Help Entries
    */



    Reset_Window();
    Set_Page_Off();
    Reset_Map_Draw();
    Reduced_Map_Set_Dims(58, 30);
    Draw_Maps(215, 4, 5, 5, &city_map_wx, &city_map_wy, _map_plane, _prev_world_x, _prev_world_y, _current_player_idx);
    City_Screen_Draw_Map();
    Reset_Window();

    Draw(0, 0, city_background_seg);

    City_Screen_Draw2();

    City_Screen_Draw_Buttons();

    Reset_Window();

    if(cityscreen_city_built_bldg_idx != ST_UNDEFINED)
    {
        /* jmp  short $+2 */
    }

    Cityscape_Window(_city_idx, 4, 101, cityscreen_city_built_bldg_idx, cityscreen_city_built_bldg_idx);

    Cityscape_Draw_Scanned_Building_Name(city_screen_scanned_field, 1, _CITIES[_city_idx].owner_idx);

    if(
        (_CITIES[_city_idx].construction == bt_TradeGoods)
        ||
        (_CITIES[_city_idx].construction == bt_Housing)
    )
    {
        Draw(260, 149, city_block_out_seg);
        Set_Font_Style_Shadow_Up(0, 0, 0, 0);
        Set_Outline_Color(4);
        Set_Alias_Color(26);
        Set_Font_LF(0);

        if(_CITIES[_city_idx].construction == bt_TradeGoods)
        {
            Print_Paragraph(262, 159, 50, proddescr_tradegoods, 2);
        }
        else
        {
            Print_Paragraph(262, 159, 50, proddescr_housing, 2);
        }

    }
    else
    {
        City_Screen_Draw_Production_Coins(_city_idx);
    }

}


// WZD o54p03
void City_Screen_Draw2(void)
{
    uint8_t colors[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t y = 0;
    int16_t x = 0;
    int16_t bitm_h = 0;
    int16_t bitm_w = 0;
    int16_t bitm_y = 0;
    int16_t bitm_x = 0;
    SAMB_ptr bitmap = 0;
    int16_t product_idx = 0;
    int16_t pops = 0;  // _SI_
    int16_t unit_type = 0;  // _DI_
    int16_t para_width = 0;  // _DI_
    int16_t para_height = 0;  // _DI_
    int16_t print_y = 0;  // _DI_

    stu_strcpy(GUI_String_1, _city_size_names[_CITIES[_city_idx].size]);
    stu_strcat(GUI_String_1, " of ");
    stu_strcpy(GUI_String_2, _CITIES[_city_idx].name);
    stu_strcat(GUI_String_1, GUI_String_2);

    Set_Font_Style_Shadow_Down(5, 5, 0, 0);
    Set_Alias_Color(26);
    Set_Outline_Color(0);

    Print_Centered(105, 3, GUI_String_1);

    colors[0] = 190;
    colors[1] = 179;
    Set_Font_Colors_15(0, &colors[0]);
    Set_Outline_Color(19);
    Set_Font_Style_Shadow_Down(1, 15, 0, 0);

    stu_strcpy(GUI_String_1, *_race_type_table[_CITIES[_city_idx].race].name);

    /*
        Plague
    */
    if((events_table->Plague_Status == 2) && (events_table->Plague_Data == _city_idx))
    {
        // TODO  [_help_entries.help_idx+8Ch], HLP_PLAGUE
        /* CLAUDE */ _help_entries[14].help_idx = HLP_PLAGUE;  /* asm: mov [_help_entries.help_14.help_idx], HLP_PLAGUE -- was a TODO */

        stu_strcat(GUI_String_1, " (Plague)");
    }

    /*
        Population Boom
    */
    if((events_table->Population_Boom_Status == 2) && (events_table->Population_Boom_Data == _city_idx))
    {
        // TODO  [_help_entries.help_idx+8Ch], HLP_POPULATION_BOOM
        /* CLAUDE */ _help_entries[14].help_idx = HLP_POPULATION_BOOM;  /* asm: mov [_help_entries.help_14.help_idx], HLP_POPULATION_BOOM -- was a TODO */

        stu_strcat(GUI_String_1, " (Pop. Boom)");
    }

    Print(6, 19, GUI_String_1);

    pops = (_CITIES[_city_idx].population * 1000) + (_CITIES[_city_idx].Pop_10s * 10);

    stu_strcpy(GUI_String_1, "Population: ");

    if(pops > 999)
    {
        stu_itoa((pops / 1000), GUI_String_2, 10);
        stu_strcat(GUI_String_1, GUI_String_2);
        stu_strcat(GUI_String_1, ",");
        pops = (pops - ((pops / 1000) * 1000));
        stu_itoa(pops, GUI_String_2, 10);
        if(pops < 10)
        {
            stu_strcat(GUI_String_1, "00");
        }
        else
        {
            if(pops < 100)
            {
                stu_strcat(GUI_String_1, "0");
            }
        }
    }
    else
    {
        stu_itoa(pops, GUI_String_2, 10);
    }

    stu_strcat(GUI_String_1, GUI_String_2);

    stu_strcat(GUI_String_1, " (");

    EMMDATAH_Map();

    pops = (City_Growth_Rate(_city_idx) * 10);

    stu_itoa(pops, GUI_String_2, 10);

    if(pops > -1)
    {
        stu_strcat(GUI_String_1, "+");
    }

    stu_strcat(GUI_String_1, GUI_String_2);

    stu_strcat(GUI_String_1, ")");

    Set_Font_Spacing_Width(1);

    Print_Right(208, 19, GUI_String_1);

    City_Screen_Draw_Population_Row(_city_idx, 4, 27);

    City_Screen_Draw_Resource_Icons(_city_idx, 6, 52);

    City_Screen_Draw_City_Enchantments(139, 51);

    City_Screen_Draw_Garrison_Window();  /* OGBUG: redundant -- asm: push [_garrison_window_start_y] / push [_garrison_window_start_x]; the callee takes no arguments */

    colors[0] = 190;
    colors[1] = 179;

    Set_Font_Colors_15(0, &colors[0]);
    Set_Outline_Color(19);
    Set_Font_Style_Shadow_Down(1, 15, 0, 0);

    if(
        (m_city_n_turns_to_produce > 0) &&
        (_CITIES[_city_idx].construction != bt_Housing) &&
        (_CITIES[_city_idx].construction != bt_TradeGoods)
    )
    {
        Print_Integer_Right(286, 140, m_city_n_turns_to_produce);

        if(m_city_n_turns_to_produce > 1)
        {
            stu_strcpy(GUI_String_1, "Turns");
        }
        else
        {
            stu_strcpy(GUI_String_1, "Turn");
        }

        Print(291, 140, GUI_String_1);
    }

    product_idx = _CITIES[_city_idx].construction;

    if(product_idx >= 100)
    {
        unit_type = (product_idx - 100);

        if(_unit_type_table[unit_type].Transport > 0)
        {
            Draw(219, 157, unit_water_diamond_seg);
        }
        else
        {
            Set_Animation_Frame(unit_grass_diamond_seg, 0);
            Draw(218, 144, unit_grass_diamond_seg);
        }

        Draw_Unit_Figure(224, 136, unit_type, 0);

    }
    else
    {
        x = 215;
        y = 147;

        Mark_Block(_screen_seg);

        bitmap = Allocate_Next_Block(_screen_seg, 500);  // ¿ sizeof(header) + 22 x 22 ?  /* CLAUDE: no -- the size is in paragraphs: 500 x 16 = 8000 bytes, as for bldg_pict_seg in UnitStat.c */

        Release_Block(_screen_seg);

        Draw_Building_Picture_To_Bitmap(_city_idx, product_idx, &bitm_x, &bitm_y, &bitm_w, &bitm_h, bitmap);

        // bldg_pict_draw_x -= (((44 - bldg_pict_w) / 2) - bldg_pict_x1);
        // bldg_pict_draw_y += (((36 - bldg_pict_h) / 2) - bldg_pict_y1);
        // 44 is width of building picture space
        // (44 - bitm_w) is how much of the space the picture will take up
        // ... / 2) is half of the balance, so the picture will be centered horizontally
        // ¿ ... - bitm_x) ?   /* CLAUDE: bitm_x / bitm_y are where the picture's opaque pixels start in the bitmap, so subtracting them centres the picture, not the bitmap */
        x += (((44 - bitm_w) / 2) - bitm_x);
        y += (((31 - bitm_h) / 2) - bitm_y );

        FLIC_Set_LoopFrame_1(bitmap);

        Draw_Picture(x, y, bitmap);

    }

    Set_Font_Style_Shadow_Up(1, 0, 0, 0);
    Set_Font_LF(0);
    Set_Alias_Color(26);
    Set_Font_Spacing_Width(1);

    para_width = Get_Paragraph_Max_Width(44, m_city_screen_product_name, 0);

    if((para_width > 42) || (para_width <= 0))
    {
        Set_Font_Style_Shadow_Up(0, 0, 0, 0);
        Set_Font_LF(0);
        Set_Font_Spacing_Width(1);
    }

    if(Get_Paragraph_Max_Height(44, m_city_screen_product_name) > 6)
    {
        Set_Font_Style_Shadow_Up(0, 0, 0, 0);
        Set_Font_LF(0);
        Set_Font_Spacing_Width(1);
    }

    Set_Alias_Color(26);
    Set_Outline_Color(4);

    para_height = Get_Paragraph_Max_Height(44, m_city_screen_product_name);

/* BEGIN:   REBUG */
//     if(para_height > 0)
//     {
//         print_y = (179 - (para_height - 6));
//         Print_Paragraph(216, print_y, 44, m_city_screen_product_name, 2);
//     }
//     else
//     {
//         Print(216, 179, m_city_screen_product_name);
//     }
/* asm: or di, di / jg loc_496AD -- Print() is laid out first, so the test is <= 0 */
    if(para_height <= 0)
    {
        Print(216, 179, m_city_screen_product_name);
    }
    else
    {
        print_y = (179 - (para_height - 6));
        Print_Paragraph(216, print_y, 44, m_city_screen_product_name, 2);
    }
/* END:     REBUG */

    Set_Outline_Color(0);

}


// WZD o54p04
// MoO2  Module: COLONY  Add_Fields_()
// MoO2  Module: COLONY  Add_Screen_Fields_()
// MoO2  Module: COLONY  Add_Job_Fields_()
// MoO2  Module: COLONY  Add_Move_Colonist_Job_Field_For_()
void City_Screen_Add_Fields(void)
{
    int16_t y2 = 0;
    int16_t x2 = 0;
    int16_t y1 = 0;
    int16_t x1 = 0;
    int16_t itr = 0;  // _SI_
    int16_t itr_stack = 0;  // _SI_

    Clear_Fields();

    city_cityscape_field_count = 0;

    _main_map_grid_field = INVALID_FIELD;
    _minimap_grid_field = INVALID_FIELD;

    city_screen_field_something = 0;  /* OGBUG: dead store -- never read */

    for(itr = 0; itr < MAX_STACK; itr++)
    {
        g_unit_window_fields[itr] = -100;  // ¿ BUGBUG  should be -1000 ?  /* CLAUDE: no -- asm: mov [g_unit_window_fields+bx], -100; no field index is negative, so -100 never matches one, the same as INVALID_FIELD would */
    }

    city_screen_buy_button = INVALID_FIELD;
    city_screen_change_button = INVALID_FIELD;
    city_screen_ok_button = INVALID_FIELD;
    city_screen_field = INVALID_FIELD;  /* OGBUG: dead store -- never read */

    // ~== Main Screen Add_Unit_Window_Fields()
    for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
    {
        City_Screen_Garrison_Window_Picture_Coords(itr_stack, &x1, &y1, &x2, &y2);
        // g_unit_window_fields[itr_stack] = Add_Hidden_Field((x1 - 1), (y1 - 1), (x2 - 2), (y2 - 2), emptystring__ovr054, ST_UNDEFINED);
        /* CLAUDE */ /* REBUG */ g_unit_window_fields[itr_stack] = Add_Hidden_Field((x1 + 1), (y1 + 1), (x2 + 1), (y2 + 1), emptystring__ovr054, ST_UNDEFINED);  /* asm: inc ax on each of x1, y1, x2, y2 -- the - 1 / - 2 were copied from Add_Unit_Window_Fields() (ovr057), which does use them */
    }

    City_Add_Fields_City_Enchantments(139, 51);

    Cityscape_Add_Fields();
    assert(city_cityscape_field_count == cityscape_bldg_count);  // DNE in Dasm

    City_Screen_Add_Fields_Production_Window();

    City_Screen_Add_Fields_Population_Row(_city_idx, 4, 27);

    City_Screen_Add_Fields_Resource_Window(_city_idx, 6, 52);

}


// WZD o54p05
// MoO2  Module: COLONY  Add_Screen_Fields_() |-> Add_Bldg_Fields_()
// 000BE486 cmp     _colony_bldgs[eax], 0
// 000BE4EF mov     _colony_bldg_fields[ebx], -1000
// MoO2  Module: COLONY  N_Bldgs_()
void Cityscape_Add_Fields(void)
{
    int16_t y2;
    int16_t x2;
    int16_t y1;
    int16_t x1;
    int16_t itr;  // _SI_

    city_cityscape_field_count = 0;

    for(itr = 0; itr < cityscape_bldg_count; itr++)
    {

        x1 = cityscape_bldg_fields[itr].field_x1;
        y1 = cityscape_bldg_fields[itr].field_y1;
        x2 = cityscape_bldg_fields[itr].field_x2;
        y2 = cityscape_bldg_fields[itr].field_y2;

        city_cityscape_fields[city_cityscape_field_count] = (unsigned char)Add_Hidden_Field(x1, y1, x2, y2, emptystring__ovr054, ST_UNDEFINED);

        city_cityscape_field_count++;
    }

}


// WZD o54p06
void City_Screen_Add_Fields_Production_Window(void)
{
    city_screen_buy_button = INVALID_FIELD;

    if(m_city_no_buy == ST_FALSE)
    {
        // city_screen_buy_button = Add_Button_Field(214, 188, cnst_ZeroString_25, IMG_CTY_BUY_Btn, cnst_HOTKEY_B, 0xFFFF);
        city_screen_buy_button = Add_Button_Field(214, 188, "", city_buy_button_seg, "B", ST_UNDEFINED);
    }

    // city_sceen_change_button = Add_Button_Field(214, 188, cnst_ZeroString_25, IMG_CTY_BUY_Btn, cnst_HOTKEY_C, 0xFFFF);
    city_screen_change_button = Add_Button_Field(247, 188, "", city_change_button_seg, "C", ST_UNDEFINED);

    // city_screen_ok_button = Add_Button_Field(214, 188, cnst_ZeroString_25, IMG_CTY_BUY_Btn, cnst_HOTKEY_O, 0xFFFF);
    city_screen_ok_button = Add_Button_Field(286, 188, "", city_ok_button_seg, "O", ST_UNDEFINED);

    // city_screen_esc_hotkey = Add_Hot_Key(cnst_HOTKEY_Esc);
    city_screen_esc_hotkey = Add_Hot_Key("\x1B");

}


// WZD o54p07
void City_Screen_Draw_Buttons(void)
{

    if(m_city_no_buy != ST_FALSE)
    {
        Draw(214, 188, city_lock_buy_button_seg);
    }
    else
    {
        Set_Animation_Frame(city_buy_button_seg, 0);
        Draw(214, 188, city_buy_button_seg);
    }

    Set_Animation_Frame(city_change_button_seg, 0);
    Draw(247, 188, city_change_button_seg);


    Set_Animation_Frame(city_ok_button_seg, 0);
    Draw(286, 188, city_ok_button_seg);

    if(city_enchantment_display_scroll_flag == ST_TRUE)
    {

        Set_Animation_Frame(city_spell_up_arrow_button_seg, 0);
        Draw(201, 50, city_spell_up_arrow_button_seg);

        Set_Animation_Frame(city_spell_dn_arrow_button_seg, 0);
        Draw(201, 85, city_spell_dn_arrow_button_seg);
    }

}

// WZD o54p08
/*
    ignored params: x, y, city_idx
    bldg_bitm_seg is only used to get the x,y,w,h of the bldg pict

*/
void City_Built_Building_Message(int16_t x, int16_t y, int16_t city_idx, int16_t bldg_idx)
{
    SAMB_ptr bldg_bitm_seg;
    int16_t tmp_strlen;
    SAMB_ptr sound_seg;
    int16_t width;
    int16_t height;
    int16_t ystart;
    int16_t xstart;
    int16_t bitm_x;  // _SI_
    int16_t bitm_y;  // _DI_
    uint32_t sound_seg_size = 0;  // DNE in Dasm

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: City_Built_Building_Message()", __FILE__, __LINE__);

    // DOMSDOS  Stop_All_Sounds__STUB();

    Allocate_Reduced_Map();

    Set_Entities_On_Map_Window(_map_x, _map_y, _map_plane);

    Full_Draw_Main_Screen();

    Copy_On_To_Off_Page();

    GUI_String_1 = (char *)Near_Allocate_First(100);
    GUI_String_2 = (char *)Near_Allocate_Next(100);

    bldg_bitm_seg = Allocate_First_Block(_screen_seg, 500);

    stu_strcpy(GUI_String_1, "The ");
    stu_strcat(GUI_String_1, _city_size_names[_CITIES[_city_idx].size]);
    stu_strcat(GUI_String_1, " of ");
    stu_strcpy(GUI_String_2, _CITIES[_city_idx].name);
    stu_strcat(GUI_String_1, GUI_String_2);
    stu_strcat(GUI_String_1, " has completed the construction of ");
    stu_strcpy(GUI_String_2, bldg_data_table[city_built_bldg_idx].name);
    stu_strcat(GUI_String_1, An(&GUI_String_2[0]));
    stu_strcat(GUI_String_1, " ");
    if(city_built_bldg_idx == bt_CityWalls)
    {
        tmp_strlen = (int16_t)strlen(GUI_String_2);
        GUI_String_2[(tmp_strlen - 1)] = 0;
    }
    stu_strcat(GUI_String_1, GUI_String_2);
    stu_strcat(GUI_String_1, ".");

    if(magic_set.event_music == ST_TRUE)
    {
        sound_seg = LBX_Reload(music_lbx_file__ovr054, MUSIC_Bldng_Finished, SND_Music_Segment);
        sound_seg_size = lbxload_entry_length;
        Play_Sound(sound_seg, sound_seg_size);
    }

    bitm_x = 0;
    bitm_y = 8;
    if(city_built_bldg_idx == bt_CityWalls)
    {
        Draw_Picture_To_Bitmap(cityscape_big_city_wall_seg, bldg_bitm_seg);
    }
    else
    {
        Draw_Picture_To_Bitmap(bldg_picts_seg[bldg_idx], bldg_bitm_seg);
    }
    Get_Bitmap_Actual_Size(bldg_bitm_seg, &xstart, &ystart, &width, &height);  // 0, 7, 23, 25
    bitm_x += (((41 -  width) / 2) - xstart);  // (0 + (((41 - 23) / 2) - 0)) = (0 + ((18 / 2) - 0)( = (0 + (9 - 0)) = (0 + 9) =  9
    bitm_y += (((43 - height) / 2) - ystart);  // (8 + (((43 - 25) / 2) - 7)) = (8 + ((18 / 2) - 7)) = (8 + (9 - 7)) = (8 + 2) = 10
    
    Copy_On_To_Off_Page();

    if(city_built_bldg_idx == bt_CityWalls)
    {
        Notify2(160, 60, tb_Green, GUI_String_1, 0, city_new_build_notify_grass_seg, 0, 8, cityscape_big_city_wall_seg, bitm_x, bitm_y, 0, 0);
    }
    else
    {
        Notify2(
            160,                              /* UU x ¿ (320 / 2) ?        */
            60,                               /* UU y ¿ ((200 - 20) / 3) ? */
            tb_Green,                         /* notify color/type   */
            GUI_String_1,                     /* notify message text */
            0,                                /* pict border {pict box, gem box} */
            city_new_build_notify_grass_seg,  /* pict1   */
            0,                                /* pict1 x */
            8,                                /* pict1 y */
            bldg_picts_seg[bldg_idx],         /* pict2   */
            bitm_x,                           /* pict2 x */
            bitm_y,                           /* pict2 y */
            0,                                /* CSlide {none, mod 8, mod 11} */
            0                                 /* UU BGShade <NO> */
        );
    }

    // DOMSDOS  Play_Background_Music();
    Play_Background_Music();

    Cityscape_Build_Anim_Reset();

    cityscreen_city_built_bldg_idx = bldg_idx;

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: City_Built_Building_Message()", __FILE__, __LINE__);

}


// WZD o54p09
// MoO2  Module: NAMESTAR  Change_Home_Star_Name_Popup_
void Change_Home_City_Name_Popup(int16_t city_idx)
{
    uint8_t color_array[14] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char default_cityname[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char Text[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t start_y = 0;
    int16_t start_x = 0;
    int16_t UU_RetVal_TextEditDialog = 0;
    
    _page_flip_effect = pfe_Default;

    color_array[0]  =  97;
    color_array[1]  =  97;
    color_array[2]  =  98;
    color_array[3]  =  98;
    color_array[4]  =  99;
    color_array[5]  =  99;
    color_array[6]  = 100;
    color_array[7]  = 100;
    color_array[8]  = 101;
    color_array[9]  = 101;
    color_array[10] = 102;
    color_array[11] = 102;
    color_array[12] = 103;
    color_array[13] = 103;

    start_x = 60;
    start_y = 30;

    Clear_Fields();

    Deactivate_Auto_Function();

    Assign_Auto_Function(Draw_NameStartingCity_Background, 1);

    Copy_Off_To_Back();

    Random_City_Name_By_Race(_CITIES[city_idx].race, _CITIES[city_idx].name);

    stu_strcpy(Text, _CITIES[city_idx].name);

    stu_strcpy(default_cityname, Text);

    Clear_Fields();

    Set_Font_Style(4, 4, 3, 3);

    Set_Font_Spacing_Width(1);

    Set_Alias_Color(103);

    UU_RetVal_TextEditDialog = Setup_Input_Box_Popup((start_x + 16), (start_y + 21), 75, Text, 12, 0, 0, 0, &color_array[0], ST_UNDEFINED);

    Trim(Text);

    if(strlen(Text) < 1)
    {
        stu_strcpy(Text, default_cityname);
    }

    stu_strcpy(_CITIES[city_idx].name, Text);

    _page_flip_effect = pfe_Dissolve;

}


// WZD o54p10
void Draw_NameStartingCity_Background(void)
{
    int16_t start_x = 0;  // _SI_
    int16_t start_y = 0;  // _DI_

    start_x = 60;
    start_y = 30;

    Set_Page_Off();

    Copy_Back_To_Off();

    Draw(start_x, start_y, outpost_name_background_seg);

    Set_Font_Style(4, 4, 0, 0);

    Print((start_x + 10), (start_y + 6), cstr_NameStartingCity);  // "Name Starting City"

}


// WZD o54p11
/*
    loops 1 to 36
    default: ST_TRUE
    stays ST_TRUE is bldg status is already NotBuilt or Replaced
    stays ST_TRUE if Prereq() == ST_TRUE
    only ST_FALSE if(Build || Removed) && Prereq() == ST_FALSE
if this is a building is required list, ...
    what would it mean to only test for Built or Removed?
        makes no sense to test for a requirement on a building that been removed
        if a building had been replaced, it is testing for the requirement on the replacement building
            so, buildings that have been replaced are inplicitly required
EoD,
    if NotBuilt, then ST_TRUE
    if Replaced, then ST_TRUE
    if Built   and No Requirement, then ST_TRUE
    if Removed and No Requirement, then ST_TRUE
PoI?
    if ST_FALSE, then it's Built, not Replaced or Removed, and Has Requirement
        so,
            it will be shown in the Cityscape,
        and,
            you can't sell it
*/
void City_Screen_Required_Buildings_List(int16_t city_idx)
{
    int16_t reqd_bldg_idx = 0;
    int16_t itr = 0;  // _SI_

    for(itr = 1; itr < NUM_BUILDINGS; itr++)
    {

        city_screen_required_buildings_list[itr] = ST_TRUE;

        if(_CITIES[city_idx].bldg_status[itr] >= 1)  // ¿ testing for Built and Removed, but not Replaced ?
        {

            if(City_Building_Has_Requirement(itr, city_idx, &reqd_bldg_idx) == ST_FALSE)
            {

                city_screen_required_buildings_list[itr] = ST_FALSE;

            }

        }

    }

}


// WZD o54p12
void City_Screen_Draw_Garrison_Window(void)
{
    int16_t itr_stack = 0;
    int16_t unit_idx = 0;
    int16_t x1 = 0;
    int16_t y1 = 0;
    int16_t x2 = 0;
    int16_t y2 = 0;

    if(_unit != ST_UNDEFINED)
    {
        for(itr_stack = 0; itr_stack < _unit_stack_count; itr_stack++)
        {
            unit_idx = _unit_stack[itr_stack].unit_idx;
            City_Screen_Garrison_Window_Picture_Coords(itr_stack, &x1, &y1, &x2, &y2);
            Draw_Unit_Picture(x1, y1, unit_idx, ST_TRUE);
        }
        Cycle_Unit_Enchantment_Animation();
    }
}


// WZD o54p13
void City_Screen_Load(void)
{
    int16_t IDK_size_city_cityscape_fields = 0;

    GUI_String_1 = (char *)Near_Allocate_First(100);
    GUI_String_2 = (char *)Near_Allocate_Next(100);

    m_city_screen_product_name = (char *)Near_Allocate_Next(40);

    city_screen_required_buildings_list = (int16_t *)Near_Allocate_Next(72);  // 36 int16_t  Buildings

    IDK_size_city_cityscape_fields = 72;  // ¿ 36 int16_t  Buildings ?
    city_cityscape_fields = Near_Allocate_Next(IDK_size_city_cityscape_fields * 2);

    city_enchantment_fields  = (int16_t *)Near_Allocate_Next(52);  // 26 int16_t  City Enchantment Window Fields

    city_enchantment_list    = (int16_t *)Near_Allocate_Next(52);  // 26 int16_t  City Enchantments
    city_enchantment_owner_list  = (int16_t *)Near_Allocate_Next(52);  // 26 int16_t  City Enchantments

    city_population_row_fields = (int16_t *)Near_Allocate_Next(40);  // 20 int16_t  Population Row Field Indices

}


// WZD o54p14
// MoO2  Module: MAINSCR  Allocate_First_Block_()
/*
    allocates the reduced_map_seg, resetting the screen_seg
    if the city's current contruction project is a Unit,
      loads the unit figure picture, into the UV/USW unit_figure_seg
*/
void City_Screen_Allocate_First_Block(void)
{
    int16_t unit_type = 0;

    _reduced_map_seg = Allocate_First_Block(_screen_seg, 303);  // 303 PR  4848 B

    if(_CITIES[_city_idx].construction >= 100)
    {

        unit_type = (_CITIES[_city_idx].construction - 100);

        Load_Unit_Figure(unit_type, 1);

    }

}


// WZD o54p15
// MoO2  Module: HAROLD   Get_Picture_Actual_Size_()
// MoO2  Module: MAINSCR  Get_Star_Anim_Dimension_()
// MoO2  Module: CMBTDRW1 Get_Ship_Anim_Dimensions_()
void Draw_Building_Picture_To_Bitmap(int16_t city_idx, int16_t bldg_idx, int16_t * x1, int16_t * y1, int16_t * width, int16_t * height, SAMB_ptr bitmap)
{
    int16_t itr_frames = 0;
    int16_t l_width = 0;
    int16_t l_height = 0;
    int16_t l_y1 = 0;
    int16_t l_x1 = 0;
    int16_t max_height = 0;
    int16_t max_width = 0;
    int16_t min_y1 = 0;
    int16_t min_x1 = 0;
    int16_t frame_count = 0;
    int16_t current_frame = 0;

    // if(bldg_idx == bt_TradeGoods)
    // {
    //     current_frame = FLIC_Get_CurrentFrame(building_trade_goods_seg);
    //     frame_count = FLIC_Get_FrameCount(building_trade_goods_seg);
    // }
    // else if(bldg_idx == bt_Housing)
    // {
    //     current_frame = FLIC_Get_CurrentFrame(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type]);
    //     frame_count = FLIC_Get_FrameCount(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type]);
    // }
    // else if(bldg_idx == bt_CityWalls)
    // {
    //     current_frame = FLIC_Get_CurrentFrame(cityscape_big_city_wall_seg);
    //     frame_count = FLIC_Get_FrameCount(cityscape_big_city_wall_seg);
    // }
    // else
    // {
    //     // Building Type / Product Idx:  {3, ..., 34}
    //     current_frame = FLIC_Get_CurrentFrame(bldg_picts_seg[bldg_idx]);
    //     frame_count = FLIC_Get_FrameCount(bldg_picts_seg[bldg_idx]);
    // }
    /* CLAUDE */  /* REBUG */  /* asm: mov ax, si / cmp ax, bt_TradeGoods / jz / cmp ax, bt_Housing / jz / cmp ax, bt_CityWalls / jz / jmp default - a switch */
    switch(bldg_idx)
    {
        case bt_TradeGoods:
        {
            current_frame = FLIC_Get_CurrentFrame(building_trade_goods_seg);
            frame_count = FLIC_Get_FrameCount(building_trade_goods_seg);
        } break;
        case bt_Housing:
        {
            current_frame = FLIC_Get_CurrentFrame(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type]);
            frame_count = FLIC_Get_FrameCount(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type]);
        } break;
        case bt_CityWalls:
        {
            current_frame = FLIC_Get_CurrentFrame(cityscape_big_city_wall_seg);
            frame_count = FLIC_Get_FrameCount(cityscape_big_city_wall_seg);
        } break;
        default:
        {
            // Building Type / Product Idx:  {3, ..., 34}
            current_frame = FLIC_Get_CurrentFrame(bldg_picts_seg[bldg_idx]);
            frame_count = FLIC_Get_FrameCount(bldg_picts_seg[bldg_idx]);
        } break;
    }

    min_x1 = 0;
    min_y1 = 0;
    max_height = 0;
    max_width = 0;

    for(itr_frames = 0; itr_frames < frame_count; itr_frames++)
    {

        // if(bldg_idx == bt_TradeGoods)
        // {
        //     Set_Animation_Frame(building_trade_goods_seg, itr_frames);
        //     Draw_Picture_To_Bitmap(building_trade_goods_seg, bitmap);
        //     Get_Bitmap_Actual_Size(bitmap, &l_x1, &l_y1, &l_width, &l_height);
        // }
        // else if(bldg_idx == bt_Housing)
        // {
        //     Set_Animation_Frame(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type], itr_frames);
        //     Draw_Picture_To_Bitmap(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type], bitmap);
        //     Get_Bitmap_Actual_Size(bitmap, &l_x1, &l_y1, &l_width, &l_height);
        // }
        // else if(bldg_idx == bt_CityWalls)
        // {
        //     Set_Animation_Frame(cityscape_big_city_wall_seg, itr_frames);
        //     Draw_Picture_To_Bitmap(cityscape_big_city_wall_seg, bitmap);
        //     Get_Bitmap_Actual_Size(bitmap, &l_x1, &l_y1, &l_width, &l_height);
        // }
        // else
        // {
        //     // Building Type / Product Idx:  {3, ..., 34}
        //     Set_Animation_Frame(bldg_picts_seg[bldg_idx], itr_frames);
        //     Draw_Picture_To_Bitmap(bldg_picts_seg[bldg_idx], bitmap);
        //     Get_Bitmap_Actual_Size(bitmap, &l_x1, &l_y1, &l_width, &l_height);
        // }
        /* CLAUDE */  /* REBUG */  /* asm: mov ax, si / cmp ax, bt_TradeGoods / jz / cmp ax, bt_Housing / jz / cmp ax, bt_CityWalls / jz / jmp default - a switch */
        switch(bldg_idx)
        {
            case bt_TradeGoods:
            {
                Set_Animation_Frame(building_trade_goods_seg, itr_frames);
                Draw_Picture_To_Bitmap(building_trade_goods_seg, bitmap);
                Get_Bitmap_Actual_Size(bitmap, &l_x1, &l_y1, &l_width, &l_height);
            } break;
            case bt_Housing:
            {
                Set_Animation_Frame(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type], itr_frames);
                Draw_Picture_To_Bitmap(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type], bitmap);
                Get_Bitmap_Actual_Size(bitmap, &l_x1, &l_y1, &l_width, &l_height);
            } break;
            case bt_CityWalls:
            {
                Set_Animation_Frame(cityscape_big_city_wall_seg, itr_frames);
                Draw_Picture_To_Bitmap(cityscape_big_city_wall_seg, bitmap);
                Get_Bitmap_Actual_Size(bitmap, &l_x1, &l_y1, &l_width, &l_height);
            } break;
            default:
            {
                // Building Type / Product Idx:  {3, ..., 34}
                Set_Animation_Frame(bldg_picts_seg[bldg_idx], itr_frames);
                Draw_Picture_To_Bitmap(bldg_picts_seg[bldg_idx], bitmap);
                Get_Bitmap_Actual_Size(bitmap, &l_x1, &l_y1, &l_width, &l_height);
            } break;
        }

        /* OGBUG  the frame's height is compared with the best WIDTH (cmp ax, [bp+max_width] for l_height too): a frame wins when its width or its height exceeds the widest frame so far, so a taller but narrower frame can replace a wider one */
        if((l_width > max_width) || (l_height > max_width))
        {
            min_x1 = l_x1;
            min_y1 = l_y1;
            max_width = l_width;
            max_height = l_height;
        }

    }

    *x1 = min_x1;
    *y1 = min_y1;
    *height = max_height;
    *width = max_width;

    // if(bldg_idx == bt_TradeGoods)
    // {
    //     Set_Animation_Frame(building_trade_goods_seg, current_frame);
    //     Draw_Picture_To_Bitmap(building_trade_goods_seg, bitmap);
    // }
    // else if(bldg_idx == bt_Housing)
    // {
    //     Set_Animation_Frame(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type], current_frame);
    //     Draw_Picture_To_Bitmap(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type], bitmap);
    // }
    // else if(bldg_idx == bt_CityWalls)
    // {
    //     Set_Animation_Frame(cityscape_big_city_wall_seg, current_frame);
    //     Draw_Picture_To_Bitmap(cityscape_big_city_wall_seg, bitmap);
    // }
    // else
    // {
    //     // Building Type / Product Idx:  {3, ..., 34}
    //     Set_Animation_Frame(bldg_picts_seg[bldg_idx], current_frame);
    //     Draw_Picture_To_Bitmap(bldg_picts_seg[bldg_idx], bitmap);
    // }
    /* CLAUDE */  /* REBUG */  /* asm: mov ax, si / cmp ax, bt_TradeGoods / jz / cmp ax, bt_Housing / jz / cmp ax, bt_CityWalls / jz / jmp default - a switch */
    switch(bldg_idx)
    {
        case bt_TradeGoods:
        {
            Set_Animation_Frame(building_trade_goods_seg, current_frame);
            Draw_Picture_To_Bitmap(building_trade_goods_seg, bitmap);
        } break;
        case bt_Housing:
        {
            Set_Animation_Frame(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type], current_frame);
            Draw_Picture_To_Bitmap(bldg_housing_seg[_race_type_table[_CITIES[city_idx].race].house_type], bitmap);
        } break;
        case bt_CityWalls:
        {
            Set_Animation_Frame(cityscape_big_city_wall_seg, current_frame);
            Draw_Picture_To_Bitmap(cityscape_big_city_wall_seg, bitmap);
        } break;
        default:
        {
            // Building Type / Product Idx:  {3, ..., 34}
            Set_Animation_Frame(bldg_picts_seg[bldg_idx], current_frame);
            Draw_Picture_To_Bitmap(bldg_picts_seg[bldg_idx], bitmap);
        } break;
    }

}


// WZD o54p16
// MoO2  Module: COLONY  Colony_Can_Buy_Product_0_()  |-> Module: COLCALC  Colony_Can_Afford_To_Buy_Product_()
int16_t City_Can_Buy_Product(void)
{
    m_city_no_buy = ST_FALSE;

    if(m_city_n_turns_to_produce < 2)
    {
        m_city_no_buy = ST_TRUE;
    }

    if( (_CITIES[_city_idx].construction == bt_Housing) || (_CITIES[_city_idx].construction == bt_TradeGoods) )
    {
        m_city_no_buy = ST_TRUE;
    }
    else
    {
        if(City_Cost_To_Buy_Product(_city_idx) > _players[_current_player_idx].gold_reserve)
        {
            m_city_no_buy = ST_TRUE;
        }
    }

    if(m_city_production_cost == 0)
    {
        m_city_no_buy = ST_TRUE;
    }

    return m_city_no_buy;
}


// WZD o54p17
void City_Screen_Draw_Map(void)
{
    int16_t corner_square;
    int16_t mp;
    int16_t my;
    int16_t mx;
    int16_t ystart;
    int16_t xstart;
    int16_t itr_y;  // _DI_
    int16_t itr_x;  // _SI_

    mp = _map_plane;
    my = city_map_wy;
    ystart = 4;

    for(itr_y = 0; itr_y < 5; itr_y++)
    {
        mx = city_map_wx;
        xstart = 215;

        for(itr_x = 0; itr_x < 5; itr_x++)
        {
            corner_square = ST_FALSE;

            // on a corner {{0,0},{0,4},{4,0},{4,4}}
            if(((itr_y == 0) || (itr_y == 4)) && ((itr_x == 0) || (itr_x == 4)))
            {
                Gradient_Fill(xstart, ystart, (xstart + SQUARE_WIDTH - 1), (ystart + SQUARE_HEIGHT - 1), 15, 7, ST_NULL, ST_NULL, ST_NULL);
                corner_square = ST_TRUE;
            }

            if(corner_square == ST_FALSE)
            {
                EMMDATAH_Map();

                if(City_Area_Square_Is_Shared(mx, my, mp) == ST_TRUE)
                {
                    Draw((xstart + 7), (ystart + 4), city_half_background_seg);
                }
            }

            xstart += SQUARE_WIDTH;
            mx++;

            if(mx >= WORLD_WIDTH)
            {
                mx = 0;
            }

        }

        ystart += SQUARE_HEIGHT;
        my++;

    }

    Redraw_Map_Unexplored_Area(215, 4, 5, 5, city_map_wx, city_map_wy, _map_plane);

    Draw_Map_Units(215, 4, 5, 5, city_map_wx, city_map_wy);

}
