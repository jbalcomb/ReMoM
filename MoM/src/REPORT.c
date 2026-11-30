/*
    WIZARDS.EXE
        ovr126

    MoO2
        Module: REPORT

*/

#include "../../STU/src/STU_DBG.h"

#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOX_DAT.h"  /* _screen_seg */
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/Timer.h"  /* CLAUDE: Mark_Time(), Release_Time() for the scroll up / down hotkeys */
#include "../../MoX/src/Util.h"
#include "../../MoX/src/Video.h"

#include "MainScr.h"
#include "MainScr_Maps.h"
#include "REPORT.h"
#include "SBookScr.h"
#include "UNITTYPE.h"

#include "../../ext/stu_compat.h"

#include <string.h>

#include "REPORT.h"
#include "../../STU/src/STU_LOG.h"



// WZD dseg:6292                                                 BEGIN:  ovr126 - Initialized Data

// WZD dseg:6292
char scroll_lbx_file__ovr126__1[] = "Scroll";
// WZD dseg:6299
char aTheOutpostOf[] = "The outpost of ";
// WZD dseg:62A9
char aHasBeenDeserte[] = " has been deserted.";
// WZD dseg:62BD
char aHasGrownIntoAH[] = " has grown into a hamlet.";
// WZD dseg:62D7
char scroll_lbx_file__ovr126__2[] = "scroll";
// WZD dseg:62DE
char str_hotkey_U__ovr126[] = "U";
// WZD dseg:62E0
char str_hotkey_D__ovr126[] = "D";
// WZD dseg:62E2
char str_hotkey_ESC__ovr126[] = "\x1B";
// WZD dseg:62E4
char str_RANDOM_EVENTS[] = "RANDOM EVENTS";
// WZD dseg:62F2
char str_Plague[] = "Plague in ";
// WZD dseg:62F8
char aIn[] = " in ";  // String-Optimizer
// WZD dseg:62FD
char aPopulationBoom[] = "Population Boom in ";
// WZD dseg:6311
char aGoodMoon[] = "Good Moon";
// WZD dseg:631B
char aBadMoon[] = "Bad Moon";
// WZD dseg:6324
char aRedConjunction[] = "Red Conjunction";
// WZD dseg:6334
char aGreenConjuncti[] = "Green Conjunction";
// WZD dseg:6346
char aBlueConjunctio[] = "Blue Conjunction";
// WZD dseg:6357
char aManaShort[] = "Mana Short";
// WZD dseg:6362
char aUnitsDisbanded[] = "UNITS DISBANDED";
// WZD dseg:6372
char aDesertedLackOf[] = " - deserted: lack of food.";
// WZD dseg:638D
char aDesertedLack_0[] = " - deserted: lack of gold.";
// WZD dseg:63A8
char aDispelledLackO[] = " - dispelled: lack of mana.";
// WZD dseg:63C4
char aDesertedToMake[] = " deserted to make room for new units";
// WZD dseg:63E9
char aDrownedBecause[] = " drowned because unit carrying it was destroyed.";
// WZD dseg:641A
char aUnitsKilled[] = "UNITS KILLED";
// WZD dseg:6427
char aKilledBy[] = " killed by ";
// WZD dseg:6433
char aCityGrowth[] = "CITY GROWTH";
// WZD dseg:643F
char aHasGrownToAPop[] = " has grown to a population of ";
// WZD dseg:645E
char aCityDeaths[] = "CITY DEATHS";
// WZD dseg:646A
char aNowHasAPopulat[] = " now has a population of ";
// WZD dseg:6484
char aDestroyedBui_0[] = "Destroyed Buildings";
// WZD dseg:6498
char aHasLostIts[] = " has lost its ";
// WZD dseg:64A7
char aUnitSpellsDiss[] = "UNIT SPELLS DISSIPATED";
// WZD dseg:64BE
char aCitySpellsDiss[] = "CITY SPELLS DISSIPATED";
// WZD dseg:64D5
char aGlobalSpellsDi[] = "GLOBAL SPELLS DISSIPATED";
// WZD dseg:64EE
char aNoEventsThisMo[] = "NO EVENTS THIS MONTH";

// WZD dseg:6503 00                                              align 2

// WZD dseg:6503                                                 END:  ovr126 - Initialized Data



// WZD dseg:C9CC                                                 BEGIN:  ovr126 - Uninitialized Data  (EoT Summary / Scroll Chancellor / Combat Results)

// WZD dseg:C9CC
SAMB_ptr _scroll_dn_arrow_seg = 0;

// WZD dseg:C9CE
SAMB_ptr _scroll_up_arrow_seg = 0;

// WZD dseg:C9D0
// MoM_Data  SAMB_ptr _scroll_paper_seg = 0;

// WZD dseg:C9D2
int16_t IDK_chancellor_screen_incr_mod_7 = 0;

// WZD dseg:C9D4
// MoM_Data  int16_t CMB_Scroll_MinHeight = 0;

// WZD dseg:C9D6
// MoM_Data  int16_t _scroll_text_height = 0;

// WZD dseg:C9D8
// drake178: G_CMB_NextScrollLineTop
// MoM_Data  int16_t _scroll_start_x = 0;

// WZD dseg:C9DA
int16_t m_report_scroll_text_height = 0;

// WZD dseg:C9DC
// MoM_Data  int16_t _scroll_text_top = 0;

// WZD dseg:C9DC                                                 END:  ovr126 - Uninitialized Data  (EoT Summary / Scroll Chancellor / Combat Results)




/*
    WIZARDS.EXE ovr126
*/

// WZD o126p01
void Chancellor_Screen_Draw(void)
{

    Copy_On_To_Off_Page();

    if(_scroll_text_top < 0)
    {
        Draw(156, 13, _scroll_up_arrow_seg);
    }

    if((-(m_report_scroll_text_height) + 127) < _scroll_text_top)
    {
        Draw(156, 172, _scroll_dn_arrow_seg);
    }

}

// WZD o126p02
void Chancellor_Screen_Load(void)
{
    Allocate_Reduced_Map();
    // SCROLL.LBX, 005  "SCRLPAPR"  ""
    // SCROLL.LBX, 000  "SCROLARR"  "up arrow"
    // SCROLL.LBX, 001  "SCROLARR"  "down arrow"
    _scroll_paper_seg    = LBX_Reload_Next(scroll_lbx_file__ovr126__1, 5, _screen_seg);
    _scroll_up_arrow_seg = LBX_Reload_Next(scroll_lbx_file__ovr126__1, 0, _screen_seg);
    _scroll_dn_arrow_seg = LBX_Reload_Next(scroll_lbx_file__ovr126__1, 1, _screen_seg);
}

// WZD o126p03
/*

XREF:
    j_Chancellor_Screen()
        Next_Turn_Proc()
        Advisor_Screen()

Next_Turn_Proc()
    Chancellor_Screen(0)

Advisor_Screen()
    Chancellor_Screen(1)

*/
// void Chancellor_Screen__WIP(int16_t flag)
/* CLAUDE */ /* REBUG */ int16_t Chancellor_Screen(int16_t flag)  /* asm: the early exit is mov ax, e_ST_TRUE / jmp @@Done -- the function returns a value; neither caller (Next_Turn_Proc, Advisor_Screen) reads it */
{
    char temp_string[LEN_TEMP_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t ongoing_event_count = 0;
    int16_t hotkey_D = 0;
    int16_t hotkey_U = 0;
    int16_t full_screen_ESC_field = 0;
    int16_t leave_screen = 0;
    int16_t input_field_idx = 0;
    int16_t total_message_count = 0;
    int16_t record_index = 0;
    int16_t arg_0 = 0;
    int16_t itr_msgs = 0;  // _SI_
    int16_t scroll_text_line_count = 0;  // _DI_

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: BEGIN: Chancellor_Screen()", __FILE__, __LINE__);

    scroll_text_line_count = 0;

    total_message_count = 0;

    ongoing_event_count = 0;

    _scroll_text_top = 0;

    IDK_chancellor_screen_incr_mod_7 = 0;

    Chancellor_Screen_Load();

    Set_Entities_On_Map_Window(_map_x, _map_y, _map_plane);

    Full_Draw_Main_Screen();

    Copy_On_To_Off_Page();

    // Outpost Deserted
    for(itr_msgs = 0; MSG_CityLost_Count > itr_msgs; itr_msgs++)
    {

        stu_strcpy(GUI_NearMsgString, aTheOutpostOf);  // "The outpost of "

        // ; BUG: incorrect array element size, should be 14
        // stu_strcat(GUI_NearMsgString, (MSG_CityLost_Names + (itr_msgs * 20)));
        stu_strcat(GUI_NearMsgString, &MSG_CityLost_Names[(itr_msgs * 20)]);
        // stu_strcat(GUI_NearMsgString, MSG_CityLost_Names[itr_msgs]);

        stu_strcat(GUI_NearMsgString, aHasBeenDeserte);  // " has been deserted."

        Warn0(GUI_NearMsgString);

    }

    // Outpost Grown
    for(itr_msgs = 0; MSG_CityGained_Count > itr_msgs; itr_msgs++)
    {

        stu_strcpy(GUI_NearMsgString, aTheOutpostOf);  // "The outpost of "

        // String_Copy_Far(temp_string, _CITIES[MSG_CityGained_Array[itr_msgs]].name);
        stu_strcpy(temp_string, _CITIES[MSG_CityGained_Array[itr_msgs]].name);

        stu_strcat(GUI_NearMsgString, temp_string);

        stu_strcat(GUI_NearMsgString, aHasGrownIntoAH);  // " has grown into a hamlet."

        Warn0(GUI_NearMsgString);

    }


    for(itr_msgs = 0; MSG_CityGrowth_Count > itr_msgs; itr_msgs++)
    {

        for(record_index = 0; MSG_CityDeath_Count > record_index; record_index++)
        {

            // same city_idx
            if(MSG_CityGrowth_Array[itr_msgs] == MSG_CityDeath_Array[record_index])
            {

                Clear_Structure(record_index, (uint8_t *)&MSG_CityDeath_Array[0], 1, MSG_CityDeath_Count);

                MSG_CityDeath_Count -= 1;

                record_index--;

            }

        }

    }

    total_message_count = (msg_unit_lost_ctr + MSG_CityGrowth_Count + MSG_BldLost_Count + MSG_UEsLost_Count + MSG_CEsLost_Count + MSG_UnitKilled_Count + MSG_GEs_Lost + MSG_CityDeath_Count);

    if(flag == 1)
    {

        if(
            (events_table->Plague_Status == 2)
            &&
            (events_table->Plague_Player == HUMAN_PLAYER_IDX)
        )
        {

            ongoing_event_count++;

        }

        if(
            (events_table->Population_Boom_Status == 2)
            &&
            (events_table->Population_Boom_Player == HUMAN_PLAYER_IDX)
        )
        {

            ongoing_event_count++;

        }

        if(events_table->Good_Moon_Status == 2)
        {

            ongoing_event_count++;

        }

        if(events_table->Bad_Moon_Status == 2)
        {

            ongoing_event_count++;

        }

        if(events_table->Conjunction_Chaos_Status == 2)
        {

            ongoing_event_count++;

        }

        if(events_table->Conjunction_Nature_Status == 2)
        {

            ongoing_event_count++;

        }

        if(events_table->Conjunction_Sorcery_Status == 2)
        {

            ongoing_event_count++;

        }

        if(events_table->Mana_Short_Status == 2)
        {

            ongoing_event_count++;

        }

        total_message_count += ongoing_event_count;

    }


    if(total_message_count == 0)
    {

        if(flag == 1)
        {

            scroll_text_line_count++;

        }
        else
        {

            // return;
            /* CLAUDE */ /* REBUG */ return ST_TRUE;  /* asm: @@JmpDone_Return_True: mov ax, e_ST_TRUE / jmp @@Done */

        }

    }


    if(ongoing_event_count > 0)
    {

        scroll_text_line_count++;

    }

    if(msg_unit_lost_ctr > 0)
    {

        scroll_text_line_count++;

    }

    if(MSG_UnitKilled_Count > 0)
    {

        scroll_text_line_count++;

    }

    if(MSG_CityGrowth_Count > 0)
    {

        scroll_text_line_count++;

    }

    if(MSG_CityDeath_Count > 0)
    {

        scroll_text_line_count++;

    }

    if(MSG_BldLost_Count > 0)
    {

        scroll_text_line_count++;

    }

    if(MSG_UEsLost_Count > 0)
    {

        scroll_text_line_count++;

    }

    if(MSG_CEsLost_Count > 0)
    {

        scroll_text_line_count++;

    }

    if(MSG_GEs_Lost > 0)
    {

        scroll_text_line_count++;

    }

    // ~ (report count * report line height) + (message count * message line height)
    _scroll_text_height = ((total_message_count * 7) + (scroll_text_line_count * 12));

    m_report_scroll_text_height = _scroll_text_height;

    SETMAX(_scroll_text_height, 127);

    _scroll_start_x = (2 + (99 - (_scroll_text_height / 2)));

    Clear_Fields();

    // SCROLL.LBX, 002      "SCROLOUT"  ""
    Open_File_Animation(scroll_lbx_file__ovr126__2, 2);

    // IDGI  for(itr_msgs = 0; ((_scroll_text_height + 7) / 8) >= itr_msgs; itr_msgs++)
    // for (itr_msgs = 0; itr_msgs < ((_scroll_text_height + 7) / 8); itr_msgs++)
    /* CLAUDE: answers the IDGI -- the scroll opens 8 pixels per frame (the window grows 4 up and 4 down) until it covers the text; the <= takes one more frame, so the last 0-7 pixels are open too */
    /* CLAUDE */ /* REBUG */ for(itr_msgs = 0; ((_scroll_text_height + 7) / 8) >= itr_msgs; itr_msgs++)  /* asm: ax = (_scroll_text_height + 7) / 8 / cmp ax, _SI_itr_msgs / jl exit -- the IDGI line above is the asm; the < replacing it dropped the last frame */
    {

        Set_Page_Off();

        Reset_Map_Draw();

        Main_Screen_Draw();

        Set_Window(0, (88 - (itr_msgs * 4)), 319, (108 + (itr_msgs * 4)));

        Clipped_Draw(62, 29, _scroll_paper_seg);

        Chancellor_Screen_Scroll_Draw(flag);

        Reset_Window();

        Draw_File_Animation();

        if(itr_msgs == 0)
        {

            Apply_Palette();

            PageFlip_Dissolve();

        }
        else
        {

            PageFlip_FX();

        }

    }

    Copy_On_To_Off_Page();

    Assign_Auto_Function(Chancellor_Screen_Draw, 1);

    leave_screen = ST_FALSE;

    if(m_report_scroll_text_height > 127)
    {

        hotkey_U = Add_Hidden_Field(28, 9, 288, 25, str_hotkey_U__ovr126, ST_UNDEFINED);

        hotkey_D = Add_Hidden_Field(28, 170, 288, 190, str_hotkey_D__ovr126, ST_UNDEFINED);

    }
    else
    {

        hotkey_U = INVALID_FIELD;

        hotkey_D = INVALID_FIELD;

    }

    full_screen_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_hotkey_ESC__ovr126, ST_UNDEFINED);

    while(leave_screen == ST_FALSE)
    {

        input_field_idx = Get_Input();


        if(input_field_idx == full_screen_ESC_field)
        {

            leave_screen = ST_TRUE;

        }

        if(input_field_idx == hotkey_U)
        {

            // TODO
            // TODO
            // TODO
/* BEGIN:   CLAUDE */
            /* CLAUDE: reconstructed from the asm (loc_A9EC4 .. loc_A9FFE): scroll the text down (towards its top) 5 pixels a frame, up to 5 frames */
            if(_scroll_text_top < 0)
            {

                Play_Left_Click__DUPE();

                // SCROLL.LBX, 003
                Open_File_Animation(scroll_lbx_file__ovr126__1, 3);

                for(itr_msgs = 0; ((itr_msgs < 5) && (_scroll_text_top < 0)); itr_msgs++)
                {

                    Mark_Time();

                    _scroll_text_top += 5;

                    if(_scroll_text_top > 0)
                    {

                        _scroll_text_top = 0;

                    }

                    Set_Page_Off();

                    Reset_Map_Draw();

                    Main_Screen_Draw();

                    Set_Window(0, 29, 319, (_scroll_text_top + 156));

                    Clipped_Draw(62, (_scroll_text_top + 29), _scroll_paper_seg);

                    Set_Window(0, (_scroll_text_top + 156), 319, 177);

                    Clipped_Draw(62, (_scroll_text_top + 156), _scroll_paper_seg);

                    Set_Window(0, 22, 319, 176);

                    Chancellor_Screen_Scroll_Draw(flag);

                    Reset_Window();

                    Draw_File_Animation();

                    if(_scroll_text_top < 0)
                    {

                        Draw(156, 13, _scroll_up_arrow_seg);

                    }

                    if((127 - m_report_scroll_text_height) < _scroll_text_top)
                    {

                        Draw(156, 172, _scroll_dn_arrow_seg);

                    }

                    PageFlip_FX();

                    Release_Time(2);

                }

                Copy_On_To_Off_Page();

            }
/* END:     CLAUDE */

        }

        if(input_field_idx == hotkey_D)
        {

            // TODO
            // TODO
            // TODO
/* BEGIN:   CLAUDE */
            /* CLAUDE: reconstructed from the asm (loc_AA009 .. loc_AA16D): scroll the text up (towards its end) 6 pixels a frame, up to 5 frames */
            if((127 - m_report_scroll_text_height) < _scroll_text_top)
            {

                Play_Left_Click__DUPE();

                // SCROLL.LBX, 004
                Open_File_Animation(scroll_lbx_file__ovr126__1, 4);

                for(itr_msgs = 0; ((itr_msgs < 5) && ((127 - m_report_scroll_text_height) < _scroll_text_top)); itr_msgs++)
                {

                    Mark_Time();

                    _scroll_text_top += -6;

                    if((127 - m_report_scroll_text_height) > _scroll_text_top)
                    {

                        _scroll_text_top = (127 - m_report_scroll_text_height);

                    }
                    else
                    {

                        IDK_chancellor_screen_incr_mod_7 = ((IDK_chancellor_screen_incr_mod_7 + 1) % 7);

                    }

                    Set_Page_Off();

                    Reset_Map_Draw();

                    Main_Screen_Draw();

                    Set_Window(0, 29, 319, (_scroll_text_top + 156));

                    Clipped_Draw(62, (_scroll_text_top + 29), _scroll_paper_seg);

                    Set_Window(0, (_scroll_text_top + 156), 319, 177);

                    Clipped_Draw(62, (_scroll_text_top + 156), _scroll_paper_seg);

                    Set_Window(0, 22, 319, 176);

                    Chancellor_Screen_Scroll_Draw(flag);

                    Reset_Window();

                    Draw_File_Animation();

                    if(_scroll_text_top < 0)
                    {

                        Draw(156, 13, _scroll_up_arrow_seg);

                    }

                    if((127 - m_report_scroll_text_height) < _scroll_text_top)
                    {

                        Draw(156, 172, _scroll_dn_arrow_seg);

                    }

                    PageFlip_FX();

                    Release_Time(2);

                }

                Copy_On_To_Off_Page();

            }
/* END:     CLAUDE */

        }

        if(leave_screen == ST_FALSE)
        {

            Set_Page_Off();

            Chancellor_Screen_Draw();

            PageFlip_FX();

        }

    }

    Deactivate_Auto_Function();

    Release_Block(_screen_seg);

    Full_Draw_Main_Screen();

    Copy_On_To_Off_Page();

    LOG_DEBUG(LOG_CAT_GENERAL, "DEBUG: [%s, %d]: END: Chancellor_Screen()", __FILE__, __LINE__);

    /* HACK */  /* CLAUDE */  /* no return value in the asm here (AX is whatever Copy_On_To_Off_Page() left); neither caller reads it */
    return ST_FALSE;

}

// WZD o126p04
void Chancellor_Screen_Scroll_Draw(int16_t flag)
{
    char temp_string[LEN_TEMP_STRING] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t ongoing_event_count = 0;
    int16_t x = 0;
    uint8_t colors2[6] = { 0, 0, 0, 0, 0, 0};
    uint8_t colors1[6] = { 0, 0, 0, 0, 0, 0};
    int16_t next_x = 0;
    int16_t y_add = 0;  // _SI_
    int16_t itr = 0;  // _DI_

    ongoing_event_count = 0;

    /*
        Plague
        Population Boom
        Good Moon
        Bad Moon
        Conjuction - Chaos
        Conjuction - Nature
        Conjuction - Sorcery
        Mana Short
    */
    if(flag != 0)
    {

        if(
            (events_table->Plague_Status == 2)
            &&
            (events_table->Plague_Player == HUMAN_PLAYER_IDX)
        )
        {
            ongoing_event_count++;
        }

        if(
            (events_table->Population_Boom_Status == 2)
            &&
            (events_table->Population_Boom_Player == HUMAN_PLAYER_IDX)
        )
        {
            ongoing_event_count++;
        }

        if(events_table->Good_Moon_Status == 2)
        {
            ongoing_event_count++;
        }

        if(events_table->Bad_Moon_Status == 2)
        {
            ongoing_event_count++;
        }

        if(events_table->Conjunction_Chaos_Status == 2)
        {
            ongoing_event_count++;
        }

        if(events_table->Conjunction_Nature_Status == 2)
        {
            ongoing_event_count++;
        }

        if(events_table->Conjunction_Sorcery_Status == 2)
        {
            ongoing_event_count++;
        }

        if(events_table->Mana_Short_Status == 2)
        {
            ongoing_event_count++;
        }

    }


    for(itr = 0; itr < 5; itr++)
    {
        colors1[itr] = 47;
    }

    for(itr = 0; itr < 5; itr++)
    {
        colors2[itr] = 55;
    }

    colors2[0] = 247;
    colors1[0] = 240;

    y_add = 0;


    if(ongoing_event_count > 0)
    {
        Set_Font_Colors_15(4, &colors1[0]);

        Clipped_Print_Centered(165, (_scroll_start_x + _scroll_text_top + y_add), str_RANDOM_EVENTS);

        y_add += 11;

        Set_Font_Colors_15(1, &colors2[0]);

        Set_Font_Spacing_Width(2);

        /*
            Plague
            Population Boom
            Good Moon
            Bad Moon
            Conjuction - Chaos
            Conjuction - Nature
            Conjuction - Sorcery
            Mana Short
        */

        if(
            (events_table->Plague_Status == 2)
            &&
            (events_table->Plague_Player == HUMAN_PLAYER_IDX)
        )
        {

            x = Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), str_Plague);

            Clipped_Print_Far(x, (_scroll_start_x + _scroll_text_top + y_add), _CITIES[events_table->Plague_Data].name);

            y_add += 7;
        }


        if(
            (events_table->Population_Boom_Status == 2)
            &&
            (events_table->Population_Boom_Player == HUMAN_PLAYER_IDX)
        )
        {

            x = Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), aPopulationBoom);

            Clipped_Print_Far(x, (_scroll_start_x + _scroll_text_top + y_add), _CITIES[events_table->Population_Boom_Data].name);

            y_add += 7;
        }


        if(events_table->Good_Moon_Status == 2)
        {

            x = Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), aGoodMoon);

            y_add += 7;
        }

        if(events_table->Bad_Moon_Status == 2)
        {

            x = Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), aBadMoon);

            y_add += 7;
        }

        if(events_table->Conjunction_Chaos_Status == 2)
        {

            x = Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), aRedConjunction);

            y_add += 7;
        }

        if(events_table->Conjunction_Nature_Status == 2)
        {

            x = Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), aGreenConjuncti);

            y_add += 7;
        }

        if(events_table->Conjunction_Sorcery_Status == 2)
        {

            x = Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), aBlueConjunctio);

            y_add += 7;
        }

        if(events_table->Mana_Short_Status == 2)
        {

            x = Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), aManaShort);

            y_add += 7;
        }

        y_add += 2;

    }


    /*
        msg_unit_lost_ctr
        MSG_UnitKilled_Count
        MSG_CityGrowth_Count
        MSG_CityDeath_Count
        MSG_BldLost_Count
        MSG_UEsLost_Count
        MSG_CEsLost_Count
        MSG_GEs_Lost
    */


    if(msg_unit_lost_ctr > 0)
    {
        Set_Font_Colors_15(4, &colors1[0]);

        Clipped_Print_Centered(165, (_scroll_start_x + _scroll_text_top + y_add), aUnitsDisbanded);

        y_add += 11;

        Set_Font_Colors_15(1, &colors2[0]);

        Set_Font_Spacing_Width(2);

        for(itr = 0; msg_unit_lost_ctr > itr; itr++)
        {

            x = Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), *_unit_type_table[msg_unit_lost[itr].Unit_Type].name);

            switch(msg_unit_lost[itr].Cause)
            {
                case 0:
                {
                    Clipped_Print(x, (_scroll_start_x + _scroll_text_top + y_add), aDesertedLackOf);
                } break;
                case 1:
                {
                    Clipped_Print(x, (_scroll_start_x + _scroll_text_top + y_add), aDesertedLack_0);
                } break;
                case 2:
                {
                    Clipped_Print(x, (_scroll_start_x + _scroll_text_top + y_add), aDispelledLackO);
                } break;
                case 3:
                {
                    Clipped_Print(x, (_scroll_start_x + _scroll_text_top + y_add), aDesertedToMake);
                } break;
                case 4:
                {
                    Clipped_Print(x, (_scroll_start_x + _scroll_text_top + y_add), aDrownedBecause);
                } break;
            }

            y_add += 7;
        }

        y_add += 2;
    }
    
    if(MSG_UnitKilled_Count > 0)
    {
        Set_Font_Colors_15(4, &colors1[0]);

        Clipped_Print_Centered(165, (_scroll_start_x + _scroll_text_top + y_add), aUnitsKilled);

        y_add += 11;

        Set_Font_Colors_15(1, &colors2[0]);

        Set_Font_Spacing_Width(2);

        for(itr = 0; MSG_UnitKilled_Count > itr; itr++)
        {

            if(MSG_UnitKilled_Array[itr].Unit_Type <= ut_Chosen)
            {
                String_Copy_Far(GUI_NearMsgString, hero_names_table[MSG_UnitKilled_Array[itr].Unit_Type].name);
            }
            else
            {
                stu_strcpy(GUI_NearMsgString, *_unit_type_table[MSG_UnitKilled_Array[itr].Unit_Type].name);
            }

            stu_strcat(GUI_NearMsgString, aKilledBy);

            String_Copy_Far(temp_string, spell_data_table[MSG_UnitKilled_Array[itr].Spell].name);

            stu_strcat(GUI_NearMsgString, temp_string);

            // if(MSG_UnitKilled_Array[itr].City > 0)
            /* CLAUDE */ /* REBUG */ if(MSG_UnitKilled_Array[itr].City >= 0)  /* asm: cmp [MSG_UnitKilled_Array.City+bx], 0 / jl -- City is ST_UNDEFINED for no city (Spells132.c); > 0 dropped the " in <city>" for city 0 */
            {

                stu_strcat(GUI_NearMsgString, aIn);

                String_Copy_Far(temp_string, _CITIES[MSG_UnitKilled_Array[itr].City].name);

                stu_strcat(GUI_NearMsgString, temp_string);

            }

            Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), GUI_NearMsgString);

            y_add += 7;

        }

        y_add += 2;
    }
    
    if(MSG_CityGrowth_Count > 0)
    {
        Set_Font_Colors_15(4, &colors1[0]);

        // Clipped_Print_Centered(165, (_scroll_start_x + _scroll_text_top + y_add), aCityGrowth);
        Clipped_Print_Centered(158, (_scroll_start_x + _scroll_text_top + y_add), aCityGrowth);  /* CLAUDE */  /* REBUG */  /* asm: mov ax, 158 */

        y_add += 11;

        Set_Font_Colors_15(1, &colors2[0]);

        // Set_Font_Spacing_Width(2);
        /* CLAUDE */ /* REBUG */ Set_Font_Spacing_Width(1);  /* asm: mov ax, 1 / push ax / call Set_Font_Spacing_Width -- the only section with spacing 1 */

        for(itr = 0; MSG_CityGrowth_Count > itr; itr++)
        {

            next_x = Clipped_Print_Far(70, (_scroll_start_x + _scroll_text_top + y_add), _CITIES[MSG_CityGrowth_Array[itr]].name);

            next_x = Clipped_Print((next_x + 1), (_scroll_start_x + _scroll_text_top + y_add), aHasGrownToAPop);

            Clipped_Print_Integer((next_x + 1), (_scroll_start_x + _scroll_text_top + y_add), _CITIES[MSG_CityGrowth_Array[itr]].population);

            y_add += 7;

        }

        y_add += 2;
    }
    
    if(MSG_CityDeath_Count > 0)
    {
        Set_Font_Colors_15(4, &colors1[0]);

        // Clipped_Print_Centered(165, (_scroll_start_x + _scroll_text_top + y_add), aCityDeaths);
        Clipped_Print_Centered(158, (_scroll_start_x + _scroll_text_top + y_add), aCityDeaths);  /* CLAUDE */  /* REBUG */  /* asm: mov ax, 158 */

        y_add += 11;

        Set_Font_Colors_15(1, &colors2[0]);

        Set_Font_Spacing_Width(2);

        for(itr = 0; MSG_CityDeath_Count > itr; itr++)
        {

            next_x = Clipped_Print_Far(70, (_scroll_start_x + _scroll_text_top + y_add), _CITIES[MSG_CityDeath_Array[itr]].name);

            next_x = Clipped_Print((next_x + 1), (_scroll_start_x + _scroll_text_top + y_add), aNowHasAPopulat);

            Clipped_Print_Integer((next_x + 1), (_scroll_start_x + _scroll_text_top + y_add), _CITIES[MSG_CityDeath_Array[itr]].population);

            y_add += 7;

        }

        y_add += 2;
    }
    
    if(MSG_BldLost_Count > 0)
    {
        Set_Font_Colors_15(4, &colors1[0]);

        // Clipped_Print_Centered(165, (_scroll_start_x + _scroll_text_top + y_add), aUnitsKilled);
        Clipped_Print_Centered(158, (_scroll_start_x + _scroll_text_top + y_add), aDestroyedBui_0);  /* CLAUDE */  /* REBUG */  /* asm: mov ax, offset aDestroyedBui_0 / ... / mov ax, 158 */

        y_add += 11;

        Set_Font_Colors_15(1, &colors2[0]);

        Set_Font_Spacing_Width(2);

        for(itr = 0; MSG_BldLost_Count > itr; itr++)
        {

            next_x = Clipped_Print_Far(70, (_scroll_start_x + _scroll_text_top + y_add), _CITIES[MSG_BldLost_Array[itr].city_idx].name);

            next_x = Clipped_Print((next_x + 1), (_scroll_start_x + _scroll_text_top + y_add), aHasLostIts);

            next_x = Clipped_Print_Far((next_x + 1), (_scroll_start_x + _scroll_text_top + y_add), bldg_data_table[MSG_BldLost_Array[itr].bldg_type_idx].name);

            y_add += 7;

        }

        y_add += 2;
    }
    
    if(MSG_UEsLost_Count > 0)
    {
        Set_Font_Colors_15(4, &colors1[0]);

        // Clipped_Print_Centered(165, (_scroll_start_x + _scroll_text_top + y_add), aUnitSpellsDiss);
        Clipped_Print_Centered(158, (_scroll_start_x + _scroll_text_top + y_add), aUnitSpellsDiss);  /* CLAUDE */  /* REBUG */  /* asm: mov ax, 158 */

        y_add += 11;

        Set_Font_Colors_15(1, &colors2[0]);

        Set_Font_Spacing_Width(2);

        for(itr = 0; MSG_UEsLost_Count > itr; itr++)
        {

            /* OGBUG  MSG_UEsLost_Array holds UNIT indices (WIZ_RemoveUEs stores the unit index as a byte), but this prints _unit_type_table[entry].name, the name of the unit TYPE with that number: the list names the wrong units */
            // next_x = Clipped_Print((next_x + 1), (_scroll_start_x + _scroll_text_top + y_add), *_unit_type_table[MSG_UEsLost_Array[itr]].name);
            next_x = Clipped_Print(70, (_scroll_start_x + _scroll_text_top + y_add), *_unit_type_table[MSG_UEsLost_Array[itr]].name);  /* CLAUDE */  /* REBUG */  /* asm: mov ax, 70 */

            y_add += 7;

        }

        y_add += 2;
    }
    
    if(MSG_CEsLost_Count > 0)
    {
        Set_Font_Colors_15(4, &colors1[0]);

        // Clipped_Print_Centered(165, (_scroll_start_x + _scroll_text_top + y_add), aCitySpellsDiss);
        Clipped_Print_Centered(158, (_scroll_start_x + _scroll_text_top + y_add), aCitySpellsDiss);  /* CLAUDE */  /* REBUG */  /* asm: mov ax, 158 */

        y_add += 11;

        Set_Font_Colors_15(1, &colors2[0]);

        Set_Font_Spacing_Width(2);

        for(itr = 0; MSG_CEsLost_Count > itr; itr++)
        {

            // next_x = Clipped_Print((next_x + 1), (_scroll_start_x + _scroll_text_top + y_add), _CITIES[MSG_CEsLost_Array[itr]].name);
            /* CLAUDE */ /* REBUG */ next_x = Clipped_Print_Far(70, (_scroll_start_x + _scroll_text_top + y_add), _CITIES[MSG_CEsLost_Array[itr]].name);  /* asm: mov ax, 70 / push ax / call Clipped_Print_Far */  /* OGBUG: dead store -- next_x is not read again */
            
            y_add += 7;

        }

        y_add += 2;
    }

    // ¿ BUGBUG:  no loop / no array ?
    /* CLAUDE: not a bug -- MSG_GEs_Lost is a flag, not a count (NEXTTURN.c sets it to 1 / ST_TRUE); there is no array of global spells to list, so only the heading prints */
    if(MSG_GEs_Lost > 0)
    {
        Set_Font_Colors_15(4, &colors1[0]);

        Clipped_Print_Centered(158, (_scroll_start_x + _scroll_text_top + y_add), aGlobalSpellsDi);

        y_add += 13;  // Coincidence? matches the 11 + 2 used everywhere else?  /* CLAUDE: yes -- asm: add si, 13, the heading's 11 plus the section's closing 2, with no list between */
    }


    if(
        (y_add == 0)
        &&
        (flag == ST_TRUE)
    )
    {

        Set_Font_Colors_15(4, &colors1[0]);

        Clipped_Print_Centered(158, (_scroll_start_x + _scroll_text_top + y_add), aNoEventsThisMo);

        /* CLAUDE */ /* REBUG */ y_add += 11;  /* asm: add si, 11 */  /* OGBUG: dead store -- y_add is not read again */

    }


    Reset_Window();

}
