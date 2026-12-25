/*
    WIZARDS.EXE
        ovr093

Named for CONQUEST.LBX, the art of the conquest animation.
*/

#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/EXIT.h"
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/paragrph.h"
#include "../../MoX/src/SOUND.h"
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/Util.h"
#include "../../MoX/src/MOM_DAT.h"  /* _cities[], _UNITS[] */
#include "../../MoX/src/MOX_DAT.h"  /* _players[] */
#include "../../MoX/src/MOM_DEF.h"  /* NEUTRAL_PLAYER_IDX */
#include "../../MoX/src/MOX_DEF.h"  /* NEUTRAL_PLAYER_IDX */
#include "../../MoX/src/MOX_SET.h"  /* magic_set */

#include "City_ovr55.h"
#include "CITYCALC.h"
#include "Combat.h"
#include "DIPLOMAC.h"
#include "MainScr.h"  /* Allocate_Reduced_Map(); Play_Background_Music() */
#include "NEXTTURN.h"
#include "SBookScr.h"   /* Full_Draw_Main_Screen() */
#include "SCORE.h"
#include "Spellbook.h"
#include "Spells128.h"
#include "UNITTYPE.h"  /* _unit_type_table[] */
#include "WZD_o059.h"

#include "../../ext/stu_compat.h"

#include "CONQUEST.h"



// WZD dseg:511C                                                 BEGIN:  ovr093 - Initialized Data

/*
    One step of the losing wizard's fall into the vortex (Draw_Loose_Flic()): where the picture is drawn, its rotation, and its scale in percent.
*/
// sizeof  8
#pragma pack(push)
#pragma pack(2)
struct s_LIMBO_FALL_STEP
{
    /* 00 */ int16_t x;
    /* 02 */ int16_t y;
    /* 04 */ int16_t angle;
    /* 06 */ int8_t scale;
};
#pragma pack(pop)

struct s_LIMBO_FALL_STEP limbo_fall_steps[27] = {
    {   0,  90,   0, 100 },
    {  12,  73,  10, 100 },
    {  25,  57,  20, 100 },
    {  32,  45,  30, 100 },
    {  40,  29,  40, 100 },
    {  42,  15,  50, 100 },
    {  55,   3,  60, 100 },
    {  77,  -4,  70, 100 },
    { 119, -10,  80,  95 },
    { 147,  -8,  90,  90 },
    { 170,  -5, 100,  85 },
    { 190,   7, 110,  80 },
    { 212,  19, 120,  75 },
    { 218,  40, 130,  70 },
    { 227,  59, 140,  65 },
    { 217,  79, 150,  60 },
    { 212,  97, 160,  55 },
    { 196, 106, 170,  50 },
    { 179, 113, 180,  45 },
    { 160, 109, 190,  40 },
    { 145, 105, 200,  35 },
    { 135, 100, 210,  30 },
    { 130,  94, 220,  25 },
    { 135,  87, 230,  20 },
    { 147,  87, 240,  15 },
    { 152,  89, 250,  10 },
    { 159,  98, 260,   5 }
};

// WZD dseg:51F4
char magic_exe_file__ovr093[] = "MAGIC.EXE";
// WZD dseg:51FD
char str_empty_string__ovr093[] = "";
// WZD dseg:51FE
char str_JENNY__ovr093[] = "JENNY";
// WZD dseg:5204
char str_SPACE__ovr093[] = " ";
// WZD dseg:5206
char wizlab_lbx_file__ovr093[] = "WIZLAB";
// WZD dseg:520D
char cnst_Conquest_Msg3[] = "banishes";
// WZD dseg:5216
char cnst_Conquest_Msg4[] = "defeats";
// WZD dseg:521E
char cnst_Raiders_2[] = "Raiders";
// WZD dseg:5226
char cnst_Conquest_Msg1[] = "destroy";
// WZD dseg:522E
char cnst_Conquest_Msg2[] = "fortress";
// WZD dseg:5237
char cnst_Dot7[] = ".";
// WZD dseg:5239
char conquest_lbx_file__ovr093[] = "CONQUEST";
// WZD dseg:5242
char music_lbx_file__ovr093[] = "MUSIC";
// WZD dseg:5248
char str_hotkey_ESC__ovr093[] = "\x1B";
// WZD dseg:524A
char soundfx_lbx_file__ovr093[] = "SOUNDFX";
// WZD dseg:5252
char win_lbx_file__ovr093[] = "WIN";
// WZD dseg:5256
char cnst_WIN_Msg_1 [] = "Having conquered both the";
// WZD dseg:5270
char cnst_WIN_Msg_2 [] = "world of Arcanus and Myrror,";
// WZD dseg:528D
char cnst_WIN_Msg_3 [] = "I and only I, remain the one";
// WZD dseg:52AA
char cnst_WIN_Msg_4 [] = "and true Master of Magic.";
// WZD dseg:52C4
char lose_lbx_file__ovr093[] = "LOSE";
// WZD dseg:52C9
char cnst_SoReturn_Msg1[] = "There are at least ";
// WZD dseg:52DD
char cnst_SoReturn_Msg2[] = " turns remaining until you may return. Do you wish to resign?";
// WZD dseg:531B
char cnst_SoReturn_Msg3[] = " begins casting the Spell Of Return.";
// WZD dseg:5340
char vortex_lbx_file__ovr093[] = "VORTEX";
// WZD dseg:5347
char cmbtfx_lbx_file__ovr093[] = "CMBTFX";

// WZD dseg:5347                                                 END:  ovr093 - Initialized Data



// WZD dseg:C5BA                                                 BEGIN:  ovr093 - Uninitialized Data

// WZD dseg:C5BA
SAMB_ptr limbo_fall_bitmap;
// WZD dseg:C5BC
int16_t m_limbo_fall_stage;
// WZD dseg:C5BE
SAMB_ptr wizard_figure_seg;
// WZD dseg:C5C0
SAMB_ptr redpoint_seg;
// WZD dseg:C5C2
int16_t m_conqueror_idx;
// WZD dseg:C5C4
int16_t m_conquered_idx;
// WZD dseg:C5C6
SAMB_ptr conquest_scream_seg;
// WZD dseg:C5C8
int16_t m_conquest_anim_stage;
// WZD dseg:C5CA
SAMB_ptr conquest_effect_seg;
// WZD dseg:C5CC
SAMB_ptr conquest_grow_zap_seg;
// WZD dseg:C5CE
SAMB_ptr conquest_axeboy_seg;
// WZD dseg:C5D0
SAMB_ptr conquest_conehead_seg;
// WZD dseg:C5D2
SAMB_ptr conquest_wizard_seg;
// WZD dseg:C5D4
SAMB_ptr wizlab_wizard_seg__ovr093;

// WZD dseg:C5D4                                                 END:  ovr093 - Uninitialized Data



// WZD o093p01
/*
OON XREF:  Change_City_Ownership() |-> j_Resolve_Wizard_Conquest() |-> Resolve_Wizard_Conquest()
*/
void Resolve_Wizard_Conquest(int16_t loser_idx, int16_t winner_idx, int16_t city_idx)
{
    int16_t troops[MAX_STACK] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t resign = 0;
    int16_t city_count = 0;
    int8_t * city_enchantments = 0;
    uint8_t * overland_enchantments = 0;
    int16_t troop_count = 0;
    int16_t itr_cench = 0;
    int16_t itr_troops = 0;
    int16_t itr_cities = 0;
    int16_t itr_nodes = 0;
    int16_t itr_units = 0;
    int16_t itr_oench = 0;
    int16_t itr_players = 0;
    /* EOG_HACK */ if(magic_master_idx != ST_UNDEFINED) { return; }  /* JIC, AI wins, but then Event_Twiddle - Rebellion */
    for(city_count = 0, itr_cities = 0; ((itr_cities < _cities) && (city_count < 2)); itr_cities++)
    {
        if(_CITIES[itr_cities].owner_idx == loser_idx) { city_count++; }
    }
    resign = ST_FALSE;
    if(city_count > 1)  /* not about to lose very last city */
    {
        resign = Banish_Wizard(loser_idx, winner_idx);
    }
    if((city_count >= 2) && (resign < ST_TRUE)) { return; }
    if(city_idx != ST_UNDEFINED) { _CITIES[city_idx].owner_idx = (int8_t)winner_idx; }
    _FORTRESSES[loser_idx].active = ST_FALSE;
    _players[winner_idx].fame += 5;
    for(itr_cities = 0; itr_cities < _cities; itr_cities++)
    {
        city_enchantments = &_CITIES[itr_cities].enchantments[0];
        for(itr_cench = 0; itr_cench < NUM_CITY_ENCHANTMENTS; itr_cench++)
        {
            if(city_enchantments[itr_cench] > 0)
            {
                if((city_enchantments[itr_cench] - 1) == loser_idx) { city_enchantments[itr_cench] = 0; }
            }
        }
        if(_CITIES[itr_cities].owner_idx == loser_idx)
        {
            Army_At_City(itr_cities, &troop_count, &troops[0]);
            for(itr_troops = 0; itr_troops < troop_count; itr_troops++)
            {
                if(_UNITS[troops[itr_troops]].owner_idx == loser_idx)
                {
                    if((_unit_type_table[_UNITS[troops[itr_troops]].type].Abilities & UA_FANTASTIC) != 0)
                    {
                        Kill_Unit(troops[itr_troops], kt_Dismissed);
                    }
                    else if(_UNITS[troops[itr_troops]].Hero_Slot != ST_UNDEFINED)
                    {
                        Kill_Unit(troops[itr_troops], kt_Dismissed);
                    }
                    else
                    {
                        _UNITS[troops[itr_troops]].owner_idx = NEUTRAL_PLAYER_IDX;
                    }
                }
            }
            if(_CITIES[itr_cities].owner_idx != _current_player_idx)
            {
                _CITIES[itr_cities].owner_idx = NEUTRAL_PLAYER_IDX;
            }
        }
    }
    for(itr_nodes = 0; itr_nodes < NUM_NODES; itr_nodes++)
    {
        if(_NODES[itr_nodes].owner_idx == loser_idx)
        {
            _NODES[itr_nodes].owner_idx = ST_UNDEFINED;
            _NODES[itr_nodes].flags = NF_NONE;
        }
    }
    Add_Player_Gold(winner_idx, (_players[loser_idx].gold_reserve / 2));
    Add_Player_Mana(winner_idx, (_players[loser_idx].mana_reserve / 2));
    for(itr_units = 0; itr_units < _units; itr_units++)
    {
        if(_UNITS[itr_units].owner_idx == loser_idx) { Kill_Unit(itr_units, kt_Dismissed); }
    }
    /* OGBUG  the loser's casting_spell_idx / casting_cost_remaining are not cleared, and Apply_All_Player_Spell_Casting() runs for every player with no fortress test: an eliminated wizard's spell in progress keeps advancing and can complete */
    overland_enchantments = &_players[loser_idx].Globals[0];
    for(itr_oench = 0; itr_oench < NUM_OVERLAND_ENCHANTMENTS; itr_oench++)
    {
        overland_enchantments[itr_oench] = 0;
    }
    if(resign != ST_TRUE) { Play_Conquest_Flic(loser_idx, winner_idx); }
    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {
        _players[itr_players].Dipl.Dipl_Status[loser_idx] = 0;
        _players[loser_idx].Dipl.Dipl_Status[itr_players] = 0;
        _players[itr_players].Dipl.Contacted[loser_idx] = 0;
        _players[loser_idx].Dipl.Contacted[itr_players] = 0;
        if((itr_players != loser_idx) && (itr_players != winner_idx))
        {
            // Note, however, that the conquering wizard suffers permanent diplomatic penalties to his or her interactions with other wizards after such an event.
            Change_Relations(-40, winner_idx, itr_players, 7, 0, 0);
        }
    }
    Plunder_Spells(winner_idx, loser_idx);
    if(loser_idx == _current_player_idx)
    {
        Play_Loose_Flic(loser_idx);
        End_Of_Game_Hi_Score();
        s001p16_empty_function();
        /* EOG_HACK */  // DONT  Execute_Program(magic_exe_file__ovr093, str_JENNY__ovr093, str_empty_string__ovr093, str_empty_string__ovr093);
        /* EOG_HACK */  g_conquest_winner_idx = winner_idx;  /* the game ends here: Get_Winner() reports it */
    }
    else
    {
        if(No_AI_Players_Alive() == ST_TRUE)
        {
            Play_Win_Flic(_current_player_idx);
            End_Of_Game_Hi_Score();
            s001p16_empty_function();
            /* EOG_HACK */  // DONT  Execute_Program(magic_exe_file__ovr093, str_JENNY__ovr093, str_empty_string__ovr093, str_empty_string__ovr093);
            /* EOG_HACK */  g_conquest_winner_idx = _current_player_idx;  /* the game ends here: Get_Winner() reports it */
        }
    }
}


// WZD o093p02
/*
"banishes", "defeats", "destroy", "fortress"
WIZ_Conquer()
    Play_Conquest_Flic(loser_idx, winner_idx);
Banish_Wizard()
    Play_Conquest_Flic(loser_idx, winner_idx);
*/
void Play_Conquest_Flic(int16_t loser_idx, int16_t winner_idx)
{
    char space_string[4] = { 0, 0, 0, 0 };
    int16_t city_count = 0;
    SAMB_ptr music_data_seg = 0;
    int16_t full_screen_esc = 0;
    int16_t input_field_idx = 0;
    int16_t leave_screen = 0;
    int16_t itr_cities = 0;
    SAMB_ptr wizlab_seg = 0;
    stu_strcpy(space_string, str_SPACE__ovr093);
    if(
        (winner_idx != NEUTRAL_PLAYER_IDX) &&
        (loser_idx == NEUTRAL_PLAYER_IDX))
    {
        return;
    }
    if(winner_idx == _current_player_idx) { Set_Bit_Field_Near(loser_idx, (char *)&_players[_current_player_idx].Defeated_Wizards); }
    m_conquered_idx = loser_idx;
    m_conqueror_idx = winner_idx;
    Stop_All_Sounds();
    Set_Mouse_List(1, mouse_list_none);
    Clear_Fields();
    Fade_Out();
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Toggle_Pages();
    for(city_count = 0, itr_cities = 0; ((itr_cities < _cities) && (city_count < 2)); itr_cities++)
    {
        if(_CITIES[itr_cities].owner_idx == m_conquered_idx) { city_count++; }
    }
    Load_Palette(3, ST_UNDEFINED, ST_NULL);  // ; WILZAB - conquest palette
    Refresh_Palette();
    Set_Page_Off();
    // WIZLAB.LBX, 019    "WIZLAB"      ""
    wizlab_seg = Far_Reload(wizlab_lbx_file__ovr093, 19, _screen_seg);
    Draw(0, 0, wizlab_seg);
    Copy_Off_To_Back();
    Copy_Off_To_Back2();
    temp_string1 = (char *)Allocate_First_Block_Near(100);
    temp_string2 = (char *)Allocate_Next_Block_Near(100);
    if(m_conqueror_idx != NEUTRAL_PLAYER_IDX)
    {
        stu_strcpy(temp_string1, _players[winner_idx].name);
        stu_strcat(temp_string1, &space_string[0]);
        if(city_count > 1)
        {
            stu_strcat(temp_string1, cnst_Conquest_Msg3);  // "banishes"
        }
        else
        {
            stu_strcat(temp_string1, cnst_Conquest_Msg4);  // "defeats"
        }
        stu_strcat(temp_string1, space_string);
        stu_strcat(temp_string1, _players[loser_idx].name);
    }
    else
    {
        stu_strcpy(temp_string1, cnst_Raiders_2);
        stu_strcat(temp_string1, space_string);
        stu_strcat(temp_string1, cnst_Conquest_Msg1);  // "destroy"
        stu_strcat(temp_string1, space_string);
        stu_strcpy(temp_string2, _players[loser_idx].name);
        if(city_count > 1)
        {
            Make_Possessive(temp_string2);
            stu_strcat(temp_string1, temp_string2);
            stu_strcat(temp_string1, space_string);
            stu_strcat(temp_string1, cnst_Conquest_Msg2);  // "fortress"
        }
        else
        {
            stu_strcat(temp_string1, temp_string2);
        }
        stu_strcat(temp_string1, cnst_Dot7);
    }
    // WIZLAB.LBX, 000    "MERLIN"      ""
    // WIZLAB.LBX, 001    "RAVEN"       ""
    // WIZLAB.LBX, 002    "SHAREE"      ""
    // WIZLAB.LBX, 003    "LOPAN"       ""
    // WIZLAB.LBX, 004    "JAFAR"       ""
    // WIZLAB.LBX, 005    "OBERIC"      ""
    // WIZLAB.LBX, 006    "RJAK"        ""
    // WIZLAB.LBX, 007    "SSSRA"       ""
    // WIZLAB.LBX, 008    "TAURON"      ""
    // WIZLAB.LBX, 009    "FREYA"       ""
    // WIZLAB.LBX, 010    "HORUS"       ""
    // WIZLAB.LBX, 011    "ARIEL"       ""
    // WIZLAB.LBX, 012    "TLALOC"      ""
    // WIZLAB.LBX, 013    "KALI"        ""
    wizlab_wizard_seg__ovr093 = Far_Reload(wizlab_lbx_file__ovr093, _players[loser_idx].wizard_id, _screen_seg);
    // CONQUEST.LBX, 000    "MERLIN"    ""
    // CONQUEST.LBX, 001    "SHAMAN"    ""
    // CONQUEST.LBX, 002    "SHAREE"    ""
    // CONQUEST.LBX, 003    "LOPAN"     ""
    // CONQUEST.LBX, 004    "ARAB"      ""
    // CONQUEST.LBX, 005    "ALERIC"    ""
    // CONQUEST.LBX, 006    "WRAITH"    ""
    // CONQUEST.LBX, 007    "DRACON"    ""
    // CONQUEST.LBX, 008    "HORUS"     ""
    // CONQUEST.LBX, 009    "FREYA"     ""
    // CONQUEST.LBX, 010    "GALEN"     ""
    // CONQUEST.LBX, 011    "ARIEL"     ""
    // CONQUEST.LBX, 012    "AZTEC"     ""
    // CONQUEST.LBX, 013    "KALI"      ""
    conquest_wizard_seg = Far_Reload_Next(conquest_lbx_file__ovr093, _players[winner_idx].wizard_id, _screen_seg);
    // CONQUEST.LBX, 014    "CONEHEAD"  ""
    conquest_conehead_seg = Far_Reload_Next(conquest_lbx_file__ovr093, 14, _screen_seg);
    // CONQUEST.LBX, 015    "AXEBOY"    ""
    conquest_axeboy_seg = Far_Reload_Next(conquest_lbx_file__ovr093, 15, _screen_seg);
    // CONQUEST.LBX, 017    "ZAP"       ""
    Open_File_Animation(conquest_lbx_file__ovr093, 17);
    if(magic_set.background_music == ST_TRUE)
    {
        itr_cities = MUSIC_WIN_Military;
        if(loser_idx == _current_player_idx) { itr_cities = MUSIC_LOSE_Military; }
        music_data_seg = Far_Reload(music_lbx_file__ovr093, itr_cities, SND_Music_Segment);
        Play_Sound(music_data_seg);
    }
    Assign_Auto_Function(Draw_Conquest_Flic, 6);
    m_conquest_anim_stage = 0;
    leave_screen = ST_FALSE;
    for(itr_cities = 0; itr_cities < 3; itr_cities++)
    {
        Mark_Time();
        Draw_Conquest_Flic();
        m_conquest_anim_stage = 0;
        Toggle_Pages_Effect();
        Release_Time(5);
    }
    m_conquest_anim_stage = 0;  /* OGBUG: redundant -- the loop above leaves it 0 */
    Set_Input_Delay(3);
    while(leave_screen == ST_FALSE)
    {
        Mark_Time();
        Clear_Fields();
        full_screen_esc = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_hotkey_ESC__ovr093, ST_UNDEFINED);
        input_field_idx = Get_Input();
        if(input_field_idx == full_screen_esc) { leave_screen = ST_UNDEFINED; }
        if(m_conquest_anim_stage > 30) { leave_screen = ST_UNDEFINED; }
        if(leave_screen == ST_FALSE)
        {
            Draw_Conquest_Flic();
            Toggle_Pages_Effect();
            Release_Time(5);
        }
    }
    Stop_All_Sounds();
    Clear_Fields();
    Reset_Window();
    Clear_Fields();
    Deactivate_Auto_Function();
    Fade_Out();
    Load_Palette(0, ST_UNDEFINED, ST_NULL);  // ; EMPERATO - main game palette
    Reset_Cycle_Palette_Color();
    Clear_Palette_Changes(0, 255);
    Set_Palette_Changes(0, 223);
    Update_Glass_Remap_Colors();
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Toggle_Pages();
    Set_Mouse_List(1, mouse_list_default);
    Play_Background_Music();
}


// WZD o093p03
void Draw_Conquest_Flic(void)
{
    Set_Page_Off();
    Reset_Window();
    Copy_Back_To_Off();
    if(m_conquest_anim_stage == 0) { Draw(69, 75, wizlab_wizard_seg__ovr093); }
    if(m_conquest_anim_stage > 0)
    {
        if(m_conquest_anim_stage < 7)
        {
            Draw_Conquest_Approach();
        }
        else
        {
            if(m_conquest_anim_stage == 7) { Load_Conquest_Zap_Anims(); }
            if(m_conquest_anim_stage < 11)
            {
                Draw_Zapped_Wizard(1);
            }
            else if(m_conquest_anim_stage < 19)
            {
                if((m_conqueror_idx != NEUTRAL_PLAYER_IDX) && (m_conquest_anim_stage == 11) && (magic_set.sound_effects == ST_TRUE))
                {
                    Play_Sound(conquest_scream_seg);
                }
                Draw_Zap_Strike();
            }
            else if(m_conquest_anim_stage < 23)
            {
                Draw_Zapped_Wizard(0);
            }
        }
    }
    if((m_conquest_anim_stage > 6) && (m_conqueror_idx == NEUTRAL_PLAYER_IDX))
    {
        Draw(69, 75, wizlab_wizard_seg__ovr093);
        Draw_Conquest_End_Pose();
    }
    Set_Font_Style_Outline_Heavy(5, 5, 0, 0);
    Set_Outline_Color(1);
    Print_Centered(160, 6, temp_string1);
    m_conquest_anim_stage++;
}


// WZD o093p04
void Draw_Conquest_Approach(void)
{
    int16_t x_offset = 0;
    int16_t y_offset = 0;
    Draw(69, 75, wizlab_wizard_seg__ovr093);
    Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX);
    x_offset = (66 - ((m_conquest_anim_stage - 1) * 11));
    y_offset = -(m_conquest_anim_stage + 5);
    Clipped_Draw((x_offset + 252), (y_offset + 88), conquest_axeboy_seg);
    if(m_conqueror_idx != NEUTRAL_PLAYER_IDX)
    {
        x_offset = (90 - ((m_conquest_anim_stage - 1) * 15));
        y_offset = (78 - ((m_conquest_anim_stage - 1) * 13));
        Clipped_Draw((x_offset + 208), (y_offset + 60), conquest_wizard_seg);
    }
    x_offset = (30 - ((m_conquest_anim_stage - 1) * 5));
    y_offset = (60 - ((m_conquest_anim_stage - 1) * 10));
    Clipped_Draw((x_offset + 100), (y_offset + 120), conquest_conehead_seg);
}


// WZD o093p05
void Load_Conquest_Zap_Anims(void)
{
    int16_t scream_entry_idx = 0;
    int16_t x_offset = 0;
    int16_t y_offset = 0;
    int16_t wizard_id = 0;
    if(m_conqueror_idx == NEUTRAL_PLAYER_IDX) { return; }
    Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX);
    x_offset = (66 - ((m_conquest_anim_stage - 1) * 11));
    y_offset = -(m_conquest_anim_stage + 5);
    Clipped_Draw((x_offset + 252), (y_offset + 88), conquest_axeboy_seg);
    x_offset = (90 - ((m_conquest_anim_stage - 1) * 15));
    y_offset = (78 - ((m_conquest_anim_stage - 1) * 13));
    Clipped_Draw((x_offset + 208), (y_offset + 60), conquest_wizard_seg);
    x_offset = (30 - ((m_conquest_anim_stage - 1) * 5));
    y_offset = (60 - ((m_conquest_anim_stage - 1) * 10));
    Clipped_Draw((x_offset + 100), (y_offset + 120), conquest_conehead_seg);
    Copy_Off_To_Back();
    wizlab_wizard_seg__ovr093 = Far_Reload(wizlab_lbx_file__ovr093, _players[m_conquered_idx].wizard_id, _screen_seg);
    conquest_wizard_seg = Far_Reload_Next(conquest_lbx_file__ovr093, (_players[m_conqueror_idx].wizard_id + 33), _screen_seg);
    conquest_effect_seg = Far_Reload_Next(conquest_lbx_file__ovr093, (_players[m_conquered_idx].wizard_id + 18), _screen_seg);
    conquest_grow_zap_seg = Far_Reload_Next(conquest_lbx_file__ovr093, 16, _screen_seg);
    conquest_conehead_seg = Far_Reload_Next(conquest_lbx_file__ovr093, 32, _screen_seg);
    if(magic_set.sound_effects == ST_TRUE)
    {
        wizard_id = _players[m_conquered_idx].wizard_id;
        /* OGBUG: Raven (wizard_id 1) is a woman but has no case here, so she gets the male scream */
        switch(wizard_id)
        {
            case 2:   /* Sharee */
            case 9:   /* Freya */
            case 11:  /* Ariel */
            case 13:  /* Kali */
            {
                scream_entry_idx = SFX_FemaleScream;
            } break;
            default:
            {
                scream_entry_idx = SFX_MaleScream;
            } break;
        }
        conquest_scream_seg = Far_Reload_Next(soundfx_lbx_file__ovr093, scream_entry_idx, _screen_seg);
    }
    return;
}


// WZD o093p06
void Draw_Zapped_Wizard(int16_t zap_growing)
{
    int16_t zap_frame_count = 0;
    int16_t frame = 0;
    if(m_conqueror_idx == NEUTRAL_PLAYER_IDX) { return; }
    zap_frame_count = Get_Animation_Total_Frames(conquest_grow_zap_seg);  /* OGBUG: dead store -- never read */
    frame = Get_Animation_Frame(conquest_grow_zap_seg);
    if(zap_growing == ST_TRUE)
    {
        Draw(69, 75, wizlab_wizard_seg__ovr093);
        Draw(177, 62, conquest_grow_zap_seg);
    }
    else
    {
        /* the zap is held on its last frame; the zapped wizard's frames are drawn again from frame 0 up to the current one, each drawn on the one before */
        Draw(177, 62, conquest_grow_zap_seg);
        Set_Animation_Frame(conquest_grow_zap_seg, (frame - 1));
        frame = Get_Animation_Frame(conquest_effect_seg);
        switch(frame)
        {
            case 0:
            {
                Draw(66, 16, conquest_effect_seg);
            } break;
            case 1:
            {
                Set_Animation_Frame(conquest_effect_seg, 0);
                Draw(66, 16, conquest_effect_seg);
                Draw(66, 16, conquest_effect_seg);
            } break;
            case 2:
            {
                Set_Animation_Frame(conquest_effect_seg, 0);
                Draw(66, 16, conquest_effect_seg);
                Draw(66, 16, conquest_effect_seg);
                Draw(66, 16, conquest_effect_seg);
            } break;
            case 3:
            {
                Set_Animation_Frame(conquest_effect_seg, 0);
                Draw(66, 16, conquest_effect_seg);
                Draw(66, 16, conquest_effect_seg);
                Draw(66, 16, conquest_effect_seg);
                Draw(66, 16, conquest_effect_seg);
            } break;
        }
    }
    Clipped_Draw(208, 60, conquest_wizard_seg);
    Clipped_Draw(100, 120, conquest_conehead_seg);
}


// WZD o093p07
void Draw_Zap_Strike(void)
{
    if(m_conqueror_idx == NEUTRAL_PLAYER_IDX) { return; }
    Draw(69, 75, wizlab_wizard_seg__ovr093);
    Draw_File_Animation();
    Clipped_Draw(208, 60, conquest_wizard_seg);
    Clipped_Draw(100, 120, conquest_conehead_seg);
}


// WZD o093p08
void Draw_Conquest_End_Pose(void)
{
    Clipped_Draw(252, 88, conquest_axeboy_seg);
    if(m_conqueror_idx != NEUTRAL_PLAYER_IDX) { Clipped_Draw(208, 60, conquest_wizard_seg); }
    Clipped_Draw(100, 120, conquest_conehead_seg);
}


// WZD o093p09
/*
OON XREF:  Resolve_Wizard_Conquest()

ST_TRUE when every computer player (players 1 and up) has lost their fortress and all their cities.
*/
int16_t No_AI_Players_Alive(void)
{
    int16_t city_count = 0;
    int16_t itr_cities = 0;
    int16_t itr_players = 0;
    int16_t active_computer_players = 0;
    active_computer_players = 0;
    for(itr_players = 1; itr_players < _num_players; itr_players++)
    {
        if(_FORTRESSES[itr_players].active == ST_TRUE)
        {
            active_computer_players++;
        }
        else
        {
            city_count = 0;
            for(itr_cities = 0; ((itr_cities < _cities) && (city_count < 2)); itr_cities++)
            {
                if(_CITIES[itr_cities].owner_idx == itr_players) { city_count++; }
            }
            if(city_count > 0) { active_computer_players++; }
        }
    }
    if(active_computer_players == 0) { return ST_TRUE; }
    return ST_FALSE;
}


// WZD o093p10
void Play_Win_Flic(int16_t player_idx)
{
    int16_t leave_screen = 0;
    int16_t input_field_idx = 0;
    int16_t full_screen_esc = 0;
    SAMB_ptr sound_data_seg = ST_NULL;
    int16_t hands_type = 0;
    SAMB_ptr temp_seg = ST_NULL;
    Save_World_Data();
    // ; OGBUG: overwrites the city data pointer, only to be overwritten itself by an Far_Reload()...
    _CITIES = (struct s_CITY *)Allocate_First_Block(World_Data, 714);
    Stop_All_Sounds();
    Set_Mouse_List(1, mouse_list_none);
    Clear_Fields();
    Fade_Out();
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Toggle_Pages();
    Load_Palette(5, ST_UNDEFINED, ST_NULL);
    Refresh_Palette();
    Set_Page_Off();
    // WIN.LBX, 000  "BACKGRND" "'
    temp_seg = Far_Reload(win_lbx_file__ovr093, 0, _screen_seg);
    Draw(0, 0, temp_seg);
    switch(_players[player_idx].wizard_id)
    {
        case 1:   /* Raven */
        {
            hands_type = 20;
        } break;
        case 2:   /* Sharee */
        {
            hands_type = 19;
        } break;
        case 5:   /* Oberic */
        {
            hands_type = 21;
        } break;
        case 7:   /* Sss'ra */
        {
            hands_type = 22;
        } break;
        case 9:   /* Freya */
        case 11:  /* Ariel */
        case 13:  /* Kali */
        {
            hands_type = 18;
        } break;
        default:
        {
            hands_type = 17;
        } break;
    }
    // WIN.LBX, 017  "MHANDS"   "male hands"
    // WIN.LBX, 018  "FHANDS"   "female hands"
    // WIN.LBX, 019  "PHANDS"   "priestess hands"
    // WIN.LBX, 020  "SHANDS"   "shaman hands"
    // WIN.LBX, 021  "OHANDS"   "oberic hands"
    // WIN.LBX, 022  "DHANDS"   "draconian hands"
    temp_seg = Far_Reload(win_lbx_file__ovr093, hands_type, _screen_seg);
    Draw(22, 143, temp_seg);
    Copy_Off_To_Back();
    Copy_Off_To_Back2();  /* OGBUG: ; this image is never loaded back from here */
    // WIN.LBX, 003  "MERLBLUE" ""
    // WIN.LBX, 004  "SHAMBLUE" ""
    // WIN.LBX, 005  "PRIEBLUE" ""
    // WIN.LBX, 006  "WUBLUE"   ""
    // WIN.LBX, 007  "ARABBLUE" ""
    // WIN.LBX, 008  "OBERBLUE" ""
    // WIN.LBX, 009  "WRAIBLUE" ""
    // WIN.LBX, 010  "DRACBLUE" ""
    // WIN.LBX, 011  "NMOIBLUE" ""
    // WIN.LBX, 012  "FREYBLUE" ""
    // WIN.LBX, 013  "GALEBLUE" ""
    // WIN.LBX, 014  "ARIEBLUE" ""
    // WIN.LBX, 015  "AZTEBLUE" ""
    // WIN.LBX, 016  "KARLBLUE" ""
    wizard_figure_seg = Far_Reload(win_lbx_file__ovr093, (3 + _players[player_idx].wizard_id), _screen_seg);
    // WIN.LBX, 001  "REDPOINT" "'
    redpoint_seg = Far_Reload(win_lbx_file__ovr093, 1, World_Data);
    // WIN.LBX, 002  "PLANETS"  ""
    Open_File_Animation(win_lbx_file__ovr093, 2);
    if(magic_set.background_music == ST_TRUE)
    {
        sound_data_seg = Far_Reload(music_lbx_file__ovr093, MUSIC_WIN_Military, SND_Music_Segment);
        Play_Sound(sound_data_seg);
    }
    /* OGBUG: Draw_Win_Flic() copies its text into temp_string1, but Play_Win_Flic() doesn't allocate it: it writes wherever the last screen left it */
/* HACK */ temp_string1 = (char *)Allocate_First_Block_Near(100);  /* not in the asm: gives Draw_Win_Flic() a buffer of its own */
    Assign_Auto_Function(Draw_Win_Flic, 4);
    leave_screen = ST_FALSE;
    m_conquest_anim_stage = 0;
    Set_Input_Delay(3);
    while(leave_screen == ST_FALSE)
    {
        Mark_Time();
        Clear_Fields();
        full_screen_esc = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_hotkey_ESC__ovr093, ST_UNDEFINED);
        input_field_idx = Get_Input();
        if(input_field_idx == full_screen_esc) { leave_screen = ST_UNDEFINED; }
        if(m_conquest_anim_stage > 90) { leave_screen = ST_UNDEFINED; }
        if(leave_screen == ST_FALSE)
        {
            Draw_Win_Flic();
            Toggle_Pages_Effect();
            Release_Time(4);
        }
    }
    Stop_All_Sounds();
    Clear_Fields();
    Reset_Window();
    Clear_Fields();
    Deactivate_Auto_Function();
    Fade_Out();
    Load_Palette(0, ST_UNDEFINED, ST_NULL);
    Reset_Cycle_Palette_Color();
    Clear_Palette_Changes(0, 255);
    Set_Palette_Changes(0, 223);
    Update_Glass_Remap_Colors();
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Toggle_Pages();
    Set_Mouse_List(1, mouse_list_default);
    Play_Background_Music();
    Restore_World_Data();
}


// WZD o093p11
void Draw_Win_Flic(void)
{
    char space_string[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t frame = 0;
    int16_t itr = 0;
    stu_strcpy(space_string, str_SPACE__ovr093);  /* OGBUG: dead store -- space_string is never read */
    Set_Page_Off();
    Reset_Window();
    Copy_Back_To_Off();
    frame = Get_Animation_Frame(wizard_figure_seg);
    Set_Animation_Frame(wizard_figure_seg, 0);
    for(itr = 0; itr <= frame; itr++)
    {
        Draw(93, 2, wizard_figure_seg);
    }
    Draw(0, 0, redpoint_seg);
    Draw_File_Animation();
    Set_Font_Style_Outline_Heavy(5, 5, 0, 0);
    Set_Outline_Color(0);
    if(m_conquest_anim_stage < 15)
    {
        stu_strcpy(temp_string1, cnst_WIN_Msg_1);  // "Having conquered both the"
    }
    else if(m_conquest_anim_stage < 30)
    {
        stu_strcpy(temp_string1, cnst_WIN_Msg_2);  // "world of Arcanus and Myrror,"
    }
    else if(m_conquest_anim_stage < 45)
    {
        stu_strcpy(temp_string1, cnst_WIN_Msg_3);  // "I and only I, remain the one"
    }
    else if(m_conquest_anim_stage < 60)
    {
        stu_strcpy(temp_string1, cnst_WIN_Msg_4);  // "and true Master of Magic."
    }
    Print_Centered(160, 180, temp_string1);
    m_conquest_anim_stage++;
}


// WZD o093p12
void Play_Loose_Flic(int16_t player_idx)
{
    SAMB_ptr music_data_seg = ST_NULL;
    int16_t full_screen_field = 0;
    int16_t input_field_idx = 0;
    int16_t leave_screen = 0;
    Stop_All_Sounds();
    Set_Mouse_List(1, mouse_list_none);
    Clear_Fields();
    Fade_Out();
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Toggle_Pages();
    Load_Palette(6, ST_UNDEFINED, ST_NULL);
    Refresh_Palette();
    Set_Page_Off();
    m_limbo_fall_stage = 0;
    // LOSE.LBX, 001    "MERLIWIN"  ""
    // LOSE.LBX, 002    "SHAMMWIN"  ""
    // LOSE.LBX, 003    "SHAREWIN"  ""
    // LOSE.LBX, 004    "LOPANWIN"  ""
    // LOSE.LBX, 005    "ARABWIN"   ""
    // LOSE.LBX, 006    "OBERWIN"   ""
    // LOSE.LBX, 007    "RJAKWIN"   ""
    // LOSE.LBX, 008    "DRACOWIN"  ""
    // LOSE.LBX, 009    "TAURNWIN"  ""
    // LOSE.LBX, 010    "FREYAWIN"  ""
    // LOSE.LBX, 011    "HORUSWIN"  ""
    // LOSE.LBX, 012    "ARIELWIN"  ""
    // LOSE.LBX, 013    "AZTECWIN"  ""
    // LOSE.LBX, 014    "KALIWIN"   ""
    wizard_figure_seg = Far_Reload(lose_lbx_file__ovr093, (1 + _players[player_idx].wizard_id), _screen_seg);
    limbo_fall_bitmap = Allocate_Next_Block(_screen_seg, 400);
    // LOSE.LBX, 000    "VORTEX"    ""
    Open_File_Animation(lose_lbx_file__ovr093, 0);
    if(magic_set.background_music == ST_TRUE)
    {
        music_data_seg = Far_Reload(music_lbx_file__ovr093, MUSIC_LOSE_Military, SND_Music_Segment);
        Play_Sound(music_data_seg);
    }
    Assign_Auto_Function(Draw_Loose_Flic, 4);
    leave_screen = ST_FALSE;
    m_conquest_anim_stage = 0;
    Set_Input_Delay(3);
    while(leave_screen == ST_FALSE)
    {
        Mark_Time();
        Clear_Fields();
        full_screen_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_empty_string__ovr093, ST_UNDEFINED);
        input_field_idx = Get_Input();
        if(input_field_idx == full_screen_field) { leave_screen = ST_UNDEFINED; }
        if(m_conquest_anim_stage > 45) { leave_screen = ST_UNDEFINED; }
        if(leave_screen == ST_FALSE)
        {
            Draw_Loose_Flic();
            Toggle_Pages_Effect();
            Release_Time(4);
        }
    }
    Stop_All_Sounds();
    Clear_Fields();
    Reset_Window();
    Clear_Fields();
    Deactivate_Auto_Function();
    Fade_Out();
    Load_Palette(0, ST_UNDEFINED, ST_NULL);
    Reset_Cycle_Palette_Color();
    Clear_Palette_Changes(0, 255);
    Set_Palette_Changes(0, 223);
    Update_Glass_Remap_Colors();
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Toggle_Pages();
    Set_Mouse_List(1, mouse_list_default);
    Play_Background_Music();
}


// WZD o093p13
void Draw_Loose_Flic(void)
{
    int16_t y = 0;
    int16_t x = 0;
    Set_Page_Off();
    Draw_File_Animation();
    if(m_limbo_fall_stage < 27)
    {
        x = limbo_fall_steps[m_limbo_fall_stage].x;
        y = limbo_fall_steps[m_limbo_fall_stage].y;
        Draw_Picture_To_Bitmap(wizard_figure_seg, limbo_fall_bitmap);
        Scale_Bitmap(limbo_fall_bitmap, limbo_fall_steps[m_limbo_fall_stage].scale, limbo_fall_steps[m_limbo_fall_stage].scale);
        Draw_Bitmap_Rotated(x, y, limbo_fall_steps[m_limbo_fall_stage].angle, limbo_fall_bitmap);
    }
    m_conquest_anim_stage++;
    m_limbo_fall_stage++;
}


// WZD o093p14
/*
    Called by Resolve_Wizard_Conquest() when the loser still has another city: the loser starts casting the Spell of Return, loses their fortress and half their mana
    (which goes to the winner), and the other wizards think less of the winner. A computer player too weak to cast it (casting skill under 40, or no mana) is
    eliminated instead: returns 99, which Resolve_Wizard_Conquest() treats like resigning. A human loser is asked whether to resign; the answer is returned.
*/
int16_t Banish_Wizard(int16_t loser_idx, int16_t winner_idx)
{
    char buffer[50] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char space_string[4] = { 0, 0, 0, 0 };
    int16_t turns_to_return = 0;
    int16_t resign = 0;
    int16_t itr_players = 0;
    stu_strcpy(space_string, str_SPACE__ovr093);  /* OGBUG: dead store -- space_string is never read */
    _players[loser_idx].casting_spell_idx = spl_Spell_Of_Return;
    _players[loser_idx].casting_cost_remaining = Casting_Cost(loser_idx, spl_Spell_Of_Return, 0);
    _players[loser_idx].casting_cost_original = Casting_Cost(loser_idx, spl_Spell_Of_Return, 0);
    turns_to_return = _players[loser_idx].casting_cost_remaining / _players[loser_idx].Nominal_Skill;
    if(loser_idx != _current_player_idx)
    {
        if(((Player_Base_Casting_Skill(loser_idx) + Player_Hero_Casting_Skill(loser_idx)) < 40) || (_players[loser_idx].mana_reserve < 1))
        {
            return 99;
        }
    }
    _FORTRESSES[loser_idx].active = ST_FALSE;
    _players[winner_idx].fame += 5;
    _players[loser_idx].mana_reserve /= 2;
    Add_Player_Mana(winner_idx, _players[loser_idx].mana_reserve);
    Play_Conquest_Flic(loser_idx, winner_idx);
    for(itr_players = 0; itr_players < _num_players; itr_players++)
    {
        if((itr_players != loser_idx) && (itr_players != winner_idx)) { Change_Relations(-20, winner_idx, itr_players, 7, 0, 0); }
    }
    resign = ST_FALSE;
    Allocate_Reduced_Map_2();
    Full_Draw_Main_Screen();
    Copy_On_To_Off();
    /* OGBUG  Plunder_Spells() (the spells looted from the ruins) is called only in the AI-loser branch: a winner that banishes the human loots nothing */
    if(loser_idx == _current_player_idx)
    {
        stu_itoa(turns_to_return, buffer, 10);
        stu_strcpy(GUI_NearMsgString, cnst_SoReturn_Msg1);  // "There are at least "
        stu_strcat(GUI_NearMsgString, buffer);
        stu_strcat(GUI_NearMsgString, cnst_SoReturn_Msg2);  // " turns remaining until you may return. Do you wish to resign?"
        resign = Confirmation_Box(GUI_NearMsgString);
    }
    else
    {
        if(loser_idx != NEUTRAL_PLAYER_IDX)
        {
            Copy_Off_To_Back();
            Play_Return_Flic(loser_idx);
            Plunder_Spells(winner_idx, loser_idx);
        }
    }
    return resign;
}


// WZD o093p15
void Play_Return_Flic(int16_t player_idx)
{
    char space_string[4] = { 0, 0, 0, 0 };
    int16_t full_screen_esc = 0;
    int16_t input_field_idx = 0;
    int16_t leave_screen = 0;
    stu_strcpy(space_string, str_SPACE__ovr093);  /* OGBUG: dead store -- space_string is never read */
    temp_string1 = (char *)Allocate_First_Block_Near(100);
    stu_strcpy(temp_string1, _players[player_idx].name);
    stu_strcat(temp_string1, cnst_SoReturn_Msg3);  // " begins casting the Spell Of Return."
    // VORTEX.LBX, 000   "VORTEX2"  ""
    conquest_effect_seg = Far_Reload(vortex_lbx_file__ovr093, 0, _screen_seg);
    // CMBTFX.LBX, 027  "UNDEADBK"  ""
    conquest_conehead_seg = Far_Reload_Next(cmbtfx_lbx_file__ovr093, 27, _screen_seg);
    Assign_Auto_Function(Draw_Return_Flic, 6);
    m_conquest_anim_stage = 0;
    leave_screen = ST_FALSE;
    m_conquest_anim_stage = 0;  /* OGBUG: redundant -- set two lines up */
    Set_Input_Delay(3);
    while(leave_screen == ST_FALSE)
    {
        Mark_Time();
        Clear_Fields();
        full_screen_esc = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_hotkey_ESC__ovr093, ST_UNDEFINED);
        input_field_idx = Get_Input();
        if(input_field_idx == full_screen_esc) { leave_screen = ST_UNDEFINED; }
        if(m_conquest_anim_stage > 40) { leave_screen = ST_UNDEFINED; }
        if(leave_screen == ST_FALSE)
        {
            Draw_Return_Flic();
            Toggle_Pages_Effect();
            Release_Time(5);
        }
    }
    Clear_Fields();
    Reset_Window();
    Clear_Fields();
    Deactivate_Auto_Function();
}


// WZD o093p16
void Draw_Return_Flic(void)
{
    int16_t x = 0;
    int16_t y = 0;
    x = 51;
    y = 28;
    Set_Page_Off();
    Copy_Back_To_Off();
    Draw(x, y, conquest_conehead_seg);
    Draw(x + 8, y + 8, conquest_effect_seg);
    Set_Outline_Color(16);
    Set_Font_Style_Shadow_Down(4, 4, 0, 0);
    Set_Alias_Color(190);
    Print_Paragraph(x + 7, y + 114, 165, temp_string1, 2);
    m_conquest_anim_stage++;
}
