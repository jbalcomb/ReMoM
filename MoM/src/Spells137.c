/*
    WIZARDS.EXE
        ovr137  ¿ ~ Spell Animation(s) ?
*/

#include "../../STU/src/STU_DBG.h"

#include "../../MoX/src/Allocate.h"
#include "../../MoX/src/FLIC_Draw.h"
#include "Integrity_Check.h"  /* Integrity_Checkpoint() */
#include "../../MoX/src/Fields.h"
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/GENDRAW.h"
#include "../../MoX/src/Graphics.h"
#include "../../MoX/src/Help.h"
#include "../../MoX/src/LBX_Load.h"
#include "../../MoX/src/MOM_DAT.h"
#include "../../MoX/src/MOX_DAT.h"
#include "../../MoX/src/MOM_DEF.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/MOX_SET.h"
#include "../../MoX/src/MOX_T4.h"
#include "../../MoX/src/MOX_TYPE.h"
#include "../../MoX/src/paragrph.h"
#include "../../MoX/src/random.h"
#include "../../MoX/src/SOUND.h"
#include "../../MoX/src/Timer.h"
#include "../../MoX/src/Video.h"

#include "NEXTTURN.h"
#include "SCastScr.h"
#include "Spells129.h"
#include "Spells130.h"
#include "CITYSCAP.h"
#include "MainScr.h"
#include "RACETYPE.h"
#include "SBookScr.h"
#include "Spellbook.h"
#include "SPLMASTR.h"
#include "UNITTYPE.h"
#include "WIZVIEW.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../../ext/stu_compat.h"

#include "Spells137.h"



// MagicScr.C
// WZD dseg:35A4
extern char * diplo_state[11];
// WZD dseg:958E
extern SAMB_ptr lilwiz_gem_segs[5];
// WZD dseg:95C0
extern SAMB_ptr grey_gem_seg;
// WZD dseg:95C2
extern SAMB_ptr broken_grey_gem_seg;
// WZD dseg:C20C
extern int16_t gem_player_nums[4];

// SPLMASTR.C
// WZD dseg:CA14
extern int16_t _osc_anim_ctr;
// WZD dseg:CA2A
extern SAMB_ptr IMG_OVL_TrgtWizCncl;
// WZD dseg:CA32
extern SAMB_ptr IMG_OVL_TargetWizBG;



// WZD dseg:6C4A                                                 BEGIN:  ovr137 - Initialized Data

// WZD dseg:6C4A
char spellscr_lbx_file__ovr137__1[] = "Spellscr";
// WZD dseg:6C52
char empty_string__ovr137[] = "";
// WZD dseg:6C53
char monster_lbx_file__ovr137[] = "Monster";
// WZD dseg:6C5B
char aSummoned[] = " Summoned";
// WZD dseg:6C65
char aItemEnchanted[] = "Item Enchanted";
// WZD dseg:6C74
char aHeroSummoned_0 [] = "Hero Summoned";
// WZD dseg:6C82
char aChampionSumm_0 [] = "Champion Summoned";
// WZD dseg:6C94
char music_lbx_file__ovr137[] = "Music";
// WZD dseg:6C9A
char spellscr_lbx_file__ovr137__2[] = "spellscr";
// WZD dseg:6CA3
char cnst_Sp_Of_Sp_5[] = " of ";
// WZD dseg:6CA8
char aYouCast[] = "You cast ";
// WZD dseg:6CB2
char aCasts[] = " casts ";
// WZD dseg:6CBA
char aDestroyed[] = "Destroyed";
// WZD dseg:6CC4
char moodwiz_lbx_file__ovr137[] = "moodwiz";
// WZD dseg:6CCC
char backgrnd_lbx_file__ovr137[] = "BACKGRND";
// WZD dseg:6CD5
char specfx_lbx_file__ovr137[] = "Specfx";
// WZD dseg:6CDC
char diplomac_lbx_file__ovr137[] = "Diplomac";
// WZD dseg:6CE5
char cnst_Spellcast_Msg_1[] = "You have completed casting...";
// WZD dseg:6D03
char cnst_Spellcast_Msg_2[] = " has cast...";
// WZD dseg:6D10
char spellscr_lbx_file__ovr137__3[] = "SPELLSCR";
// WZD dseg:6D19
char magic_lbx_file__ovr137[] = "MAGIC";
// WZD dseg:6D1F
char lilwiz_lbx_file__ovr137[] = "Lilwiz";
// WZD dseg:6D26
char hlpentry_lbx_file__ovr137[] = "hlpentry";
// WZD dseg:6D2F
char cnst_Space_MP_3[] = " MP";
// WZD dseg:6D33
char aChooseTargetFo[] = "Choose target for a ";
// WZD dseg:6D48
char aSpell_0[] = " spell";
// WZD dseg:6D4F
char aHasBeenSpellBl[] = " has been spell blasted";
// WZD dseg:6D67
char aLoses[] = " loses ";
// WZD dseg:6D6F
char aPointsOfCastin[] = " points of casting ability";
// WZD dseg:6D8A
char aPointsOfMana[] = " points of mana";
// WZD dseg:6D9A
char cnst_Apostrophe_3[] = "' ";
// WZD dseg:6D9D
char cnst_Possessive_3[] = "'s ";
// WZD dseg:6DA1
char aRelationsHaveB[] = " relations have been subverted";
// WZD dseg:6DC0
char str_hotkey_ESC__ovr137[] = "\x1B";
// WZD dseg:6DC2
char message_lbx_file__ovr137[] = "message";

// WZD dseg:6E4B                                                 END:  ovr137 - Initialized Data



// WZD dseg:CA38                                                 BEGIN: ovr137 - Uninitialized Data

// WZD dseg:CA38
SAMB_ptr spell_subject_figure_seg;
// WZD dseg:CA3A
SAMB_ptr summon_fx_front_seg;
// WZD dseg:CA3C
SAMB_ptr summon_flame_frame_seg;
// WZD dseg:CA3E
SAMB_ptr summon_fx_back_seg;

// WZD dseg:CA40
// WZD dseg:CA42
/*
Item_Make_Screen()
    mana_slider_thumb_seg is used to hold the pict for m_itemmake_icon_window_left_arrow_button
    mana_slider_arrow_bar_seg is used to hold the pict for m_itemmake_icon_window_right_arrow_button
In the mana-adder it's the scrolling arrow strip that animates inside the slider trough — SPELLSCR.LBX record 4, named "XTRAMANA" "arrow bar" in the load comment at SPLMASTR.c:466.
*/
SAMB_ptr mana_slider_arrow_bar_seg;
SAMB_ptr mana_slider_thumb_seg;

// WZD dseg:CA44
/*
¿ was array of 4 ?
*/
SAMB_ptr ge_anim_moodwiz_seg;

// WZD dseg:CA46 00                                              db    0
// WZD dseg:CA47 00                                              db    0
// WZD dseg:CA48 00                                              db    0
// WZD dseg:CA49 00                                              db    0
// WZD dseg:CA4A 00                                              db    0
// WZD dseg:CA4B 00                                              db    0

// WZD dseg:CA4C
/*
Play_Global_Spell_Flic()
    used as leave_screen flag
*/
int16_t _osc_leave_screen;
// WZD dseg:CA4E
/*
    {F,T} 'need target' for wizard or wizard spell
    Play_City_Spell_Flic() reuses this as a 0 / 1 draw-pass flag for Draw_City_Spell_Flic()
*/
int16_t _osc_need_target_flag;
// Spells137.c  // WZD dseg:CA50
// Spells137.c  int16_t _temp_sint_1;
// WZD dseg:CA50 00 00                                           _osc_player_idx dw 0                 ; DATA XREF: SBK_SliderRedraw+8vr ...
int16_t _temp_sint_1;
#define _osc_player_idx _temp_sint_1
#define _osc_spell_idx _temp_sint_1
#define _osc_city_idx _temp_sint_1
#define _osc_bldg_idx _temp_sint_1


// WZD dseg:CA52
/*
in IDK_Spell_Cityscape_Draw()
passed to  Cityscape_Window
as bldg_idx_1 and bldg_idx_2
*/
int16_t _ce_bldg_idx;

// WZD dseg:CA54
SAMB_ptr spell_caster_figure_seg;

// WZD dseg:CA54                                                 END: ovr137 - Uninitialized Data



/*
    WIZARDS.EXE  ovr137
*/

// WZD o137p01
void Load_Summon_Flic(int16_t type_or_other, int16_t player_idx)
{
    SAMB_ptr summon_palette_seg = NULL;
    int16_t unit_race = 0;
    if(type_or_other < 0)
    {
        unit_race = rt_Arcane;  /* rt_Arcane = 15; 46 + 15 = 61; SPELLSCR.LBX, 061  "SUMMGREY"    "" */
    }
    else
    {
        unit_race = _unit_type_table[type_or_other].race_type;
    }
    unit_race += 46;
    Mark_Block(_screen_seg);
    // SPELLSCR.LBX, 009  "FLAMEFR1"    ""
    summon_flame_frame_seg = Far_Reload_Next(spellscr_lbx_file__ovr137__1, 9, _screen_seg);
    // SPELLSCR.LBX, 046  "SUMMON00"    ""
    // SPELLSCR.LBX, 047  "SUMMON01"    ""
    // SPELLSCR.LBX, 048  "SUMMON02"    ""
    // SPELLSCR.LBX, 049  "SUMMON03"    ""
    // SPELLSCR.LBX, 050  "SUMMON04"    ""
    // SPELLSCR.LBX, 051  "SUMMON05"    ""
    // SPELLSCR.LBX, 052  "SUMMON06"    ""
    // SPELLSCR.LBX, 053  "SUMMON07"    ""
    // SPELLSCR.LBX, 054  "SUMMON08"    ""
    // SPELLSCR.LBX, 055  "SUMMON09"    ""
    // SPELLSCR.LBX, 056  "SUMMON10"    "horus"
    // SPELLSCR.LBX, 057  "SUMMON11"    "ariel"
    // SPELLSCR.LBX, 058  "SUMMON12"    "tlaloc"
    // SPELLSCR.LBX, 059  "SUMMON13"    "kali"
    // SPELLSCR.LBX, 060  "SMLRESCH"    ""
    // SPELLSCR.LBX, 061  "SUMMGREY"    ""
    // SPELLSCR.LBX, 062  "SUMGREEN"    ""
    // SPELLSCR.LBX, 063  "SUMMBLUE"    ""
    // SPELLSCR.LBX, 064  "SUMMRED"     ""
    // SPELLSCR.LBX, 065  "SUMWHITE"    ""
    // SPELLSCR.LBX, 066  "SUMMPURP"    ""
    summon_palette_seg = Far_Reload_Next(spellscr_lbx_file__ovr137__1, unit_race, _screen_seg);
    Draw_Palette(summon_palette_seg);
    Set_Page_Off();
    Draw_Main_Screen();
    Draw(30, 42, summon_flame_frame_seg);
    Copy_Off_To_Back();
    Release_Block(_screen_seg);
    Mark_Block(_screen_seg);
    // SPELLSCR.LBX, 010  "GLOBALMK"    ""
    summon_fx_back_seg = Far_Reload_Next(spellscr_lbx_file__ovr137__1, 10, _screen_seg);
    // SPELLSCR.LBX, 011  "ENCHANT"     ""
    summon_fx_front_seg = Far_Reload_Next(spellscr_lbx_file__ovr137__1, 11, _screen_seg);
    if(type_or_other > 0)
    {
        // MONSTER.LBX, 000  "MONSTER1" "Magic Spirit"
        // ...
        // MONSTER.LBX, 043  "MONSTER4" "Nagas"
        // MONSTER.LBX starts at the first fantastic unit type, Magic Spirit, so the entry is the unit type minus spell_data_table[spl_Magic_Spirit].unit_type.
        spell_subject_figure_seg = Far_Reload_Next(monster_lbx_file__ovr137, (type_or_other - spell_data_table[spl_Magic_Spirit].unit_type), _screen_seg);
    }
    else
    {
        if(type_or_other == -1)
        {
            // MONSTER.LBX, 046  "MONSTER2" "Sword"
            spell_subject_figure_seg = Far_Reload_Next(monster_lbx_file__ovr137, 46, _screen_seg);
        }
        if(
            (type_or_other == -2)
            ||
            (type_or_other == -20)
        )
        {
            // MONSTER.LBX, 045  "MONSTER4" "Male Hero"
            spell_subject_figure_seg = Far_Reload_Next(monster_lbx_file__ovr137, 45, _screen_seg);
        }
        if(
            (type_or_other == -3)
            ||
            (type_or_other == -30)
        )
        {
            // MONSTER.LBX, 044  "MONSTER4" "Female Hero"
            spell_subject_figure_seg = Far_Reload_Next(monster_lbx_file__ovr137, 44, _screen_seg);
        }
    }
    // SPELLSCR.LBX, 046  "SUMMON00"    ""
    // SPELLSCR.LBX, 047  "SUMMON01"    ""
    // SPELLSCR.LBX, 048  "SUMMON02"    ""
    // SPELLSCR.LBX, 049  "SUMMON03"    ""
    // SPELLSCR.LBX, 050  "SUMMON04"    ""
    // SPELLSCR.LBX, 051  "SUMMON05"    ""
    // SPELLSCR.LBX, 052  "SUMMON06"    ""
    // SPELLSCR.LBX, 053  "SUMMON07"    ""
    // SPELLSCR.LBX, 054  "SUMMON08"    ""
    // SPELLSCR.LBX, 055  "SUMMON09"    ""
    // SPELLSCR.LBX, 056  "SUMMON10"    "horus"
    // SPELLSCR.LBX, 057  "SUMMON11"    "ariel"
    // SPELLSCR.LBX, 058  "SUMMON12"    "tlaloc"
    // SPELLSCR.LBX, 059  "SUMMON13"    "kali"
    spell_caster_figure_seg = Far_Reload_Next(spellscr_lbx_file__ovr137__1, (46 + _players[player_idx].wizard_id), _screen_seg);
    // SPELLSCR.LBX, 046  "SUMMON00"    ""
    // SPELLSCR.LBX, 047  "SUMMON01"    ""
    // SPELLSCR.LBX, 048  "SUMMON02"    ""
    // SPELLSCR.LBX, 049  "SUMMON03"    ""
    // SPELLSCR.LBX, 050  "SUMMON04"    ""
    // SPELLSCR.LBX, 051  "SUMMON05"    ""
    // SPELLSCR.LBX, 052  "SUMMON06"    ""
    // SPELLSCR.LBX, 053  "SUMMON07"    ""
    // SPELLSCR.LBX, 054  "SUMMON08"    ""
    // SPELLSCR.LBX, 055  "SUMMON09"    ""
    // SPELLSCR.LBX, 056  "SUMMON10"    "horus"
    // SPELLSCR.LBX, 057  "SUMMON11"    "ariel"
    // SPELLSCR.LBX, 058  "SUMMON12"    "tlaloc"
    // SPELLSCR.LBX, 059  "SUMMON13"    "kali"
    // SPELLSCR.LBX, 060  "SMLRESCH"    ""
    // SPELLSCR.LBX, 061  "SUMMGREY"    ""
    // SPELLSCR.LBX, 062  "SUMGREEN"    ""
    // SPELLSCR.LBX, 063  "SUMMBLUE"    ""
    // SPELLSCR.LBX, 064  "SUMMRED"     ""
    // SPELLSCR.LBX, 065  "SUMWHITE"    ""
    // SPELLSCR.LBX, 066  "SUMMPURP"    ""
    summon_palette_seg = Far_Reload_Next(spellscr_lbx_file__ovr137__1, unit_race, _screen_seg);
    Draw_Palette(summon_palette_seg);
    Refresh_Palette();
}


// WZD o137p02
void Draw_Summon_Flic(void)
{
    int16_t start_y = 0;
    int16_t start_x = 0;
    start_x = 30;
    start_y = 42;
    Copy_Back_To_Off();
    Set_Window((start_x + 7), (start_y + 8), SCREEN_XMAX, SCREEN_YMAX);
    Clipped_Draw((start_x + 8), (start_y + 3), spell_caster_figure_seg);
    Draw((start_x + 55), (start_y + 54), summon_fx_back_seg);
    Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, (start_y + 105));
    if((_osc_anim_ctr < 30) && (magic_set.spell_animations == ST_TRUE) && (_osc_player_idx == HUMAN_PLAYER_IDX))
    {
        Clipped_Draw((start_x + 76), (start_y + 110 - (_osc_anim_ctr * 3)), spell_subject_figure_seg);
    }
    else
    {
        Clipped_Draw((start_x + 76), (start_y + 18), spell_subject_figure_seg);
    }
    Draw((start_x + 64), (start_y + 80), summon_fx_front_seg);
    Set_Outline_Color(16);
    Set_Font_Style_Shadow_Down(4, 4, 0, 0);
    Set_Alias_Color(190);
    if(_osc_summon_unit_type > 0)
    {
        stu_strcpy(GUI_NearMsgString, *_unit_type_table[spell_data_table[_players[_osc_player_idx].casting_spell_idx].unit_type].name);
        stu_strcat(GUI_NearMsgString, aSummoned);
    }
    else
    {
        if(_osc_summon_unit_type == -1)
        {
            stu_strcpy(GUI_NearMsgString, aItemEnchanted);
        }
        else
        {
            if(_osc_summon_unit_type > -10) { stu_strcpy(GUI_NearMsgString, aHeroSummoned_0); }
            else { stu_strcpy(GUI_NearMsgString, aChampionSumm_0); }
        }
    }
    Print_Centered((start_x + 90), (start_y + 117), GUI_NearMsgString);
}


// WZD o137p03
void Play_Summon_Flic(int16_t unit_type, int16_t rarity, int16_t player_idx)
{
    int16_t anim_stg_cnt;
    int16_t input_field_idx;
    int16_t full_screen_field;
    Integrity_Checkpoint("Play_Summon_Flic enter");
    Stop_All_Sounds();
    // MUSIC.LBX, 013 "MOM56 XM"    "Weak Creature Summons"
    // MUSIC.LBX, 014 "MOM57 XM"    "Avg Creature Summons"
    // MUSIC.LBX, 015 "MOM58 XM"    "Powerful Creature Summ"
    // MUSIC.LBX, 016 "MOM59 XM"    "Mighty Creature Summon"
    SND_Spell_Music = Far_Reload(music_lbx_file__ovr137, (MUSIC_Weak_Summon + rarity), SND_Music_Segment);
    if(magic_set.background_music == ST_TRUE) { Play_Sound(SND_Spell_Music); }
    _osc_anim_ctr = 0;
    _osc_player_idx = player_idx;
    _osc_summon_unit_type = unit_type;
    Allocate_Reduced_Map_2();
    Full_Draw_Main_Screen();
    Load_Summon_Flic(unit_type, player_idx);
    Assign_Auto_Function(Draw_Summon_Flic, 2);
    _page_flip_effect = pfe_Dissolve;
    Clear_Fields();
    full_screen_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, empty_string__ovr137, ST_UNDEFINED);
    if(magic_set.spell_animations == ST_TRUE) { anim_stg_cnt = 130; }
    else { anim_stg_cnt = 40; }
    _osc_leave_screen = ST_FALSE;
    for(_osc_anim_ctr = 0; ((_osc_anim_ctr < anim_stg_cnt) && (_osc_leave_screen == ST_FALSE)); _osc_anim_ctr++)
    {
        Mark_Time();
        input_field_idx = Get_Input();
        if(input_field_idx == full_screen_field) { _osc_leave_screen = ST_TRUE; }
        Set_Page_Off();
        Draw_Summon_Flic();
        Toggle_Pages_Effect();
        Release_Time(2);
        _page_flip_effect = pfe_Default;
    }
    Deactivate_Auto_Function();
    Dissolve_Main_Screen();
    Stop_All_Sounds();
    Release_Block(_screen_seg);
    Play_Background_Music();
    if(player_idx == HUMAN_PLAYER_IDX) { Set_Mouse_List(1, mouse_list_default); }
    else { Set_Mouse_List(1, mouse_list_hourglass); }
    Integrity_Checkpoint("Play_Summon_Flic exit");
}


// WZD o137p04
void Load_City_Spell_Flic(int16_t spell_idx,int16_t  player_idx)
{
    char string[26] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

    Copy_On_To_Off();

    // SPELLSCR.LBX, 073  "CITYSPEL"    ""
    cityspel_seg = Far_Reload(spellscr_lbx_file__ovr137__2, 73, _screen_seg);

    Set_Page_Off();

    Draw(53, 38, cityspel_seg);

    Set_Outline_Color(17);

    Set_Font_Style_Shadow_Down(5, 5, 0, 0);

    stu_strcpy(GUI_NearMsgString, _city_size_names[_CITIES[_osc_city_idx].size]);  // { "Outpost", "Hamlet", "Village", "Town", "City", "Capital" }

    stu_strcat(GUI_NearMsgString, cnst_Sp_Of_Sp_5);  // " of "

    far_strcpy(string, _CITIES[_osc_city_idx].name);  // [YOUR CITY NAME HERE]

    stu_strcat(GUI_NearMsgString, string);

    Print_Centered(160, 44, GUI_NearMsgString);

    Set_Outline_Color(17);

    Set_Font_Style_Shadow_Down(4, 4, 0, 0);

    Set_Alias_Color(24);

    if(player_idx == HUMAN_PLAYER_IDX)
    {

        stu_strcpy(GUI_NearMsgString, aYouCast);  // "You cast "

    }
    else
    {

        stu_strcpy(GUI_NearMsgString, _players[player_idx].name);

        stu_strcat(GUI_NearMsgString, aCasts);  // " casts "

    }

    far_strcpy(string, spell_data_table[spell_idx].name);

    stu_strcat(GUI_NearMsgString, string);

    Print_Centered(160, 164, GUI_NearMsgString);

    Copy_Off_To_Back();

    Mark_Block_Near();

    city_cityscape_fields = Allocate_First_Block_Near(144);

}

// WZD o137p05
/*
~ City_ovr55.C  // WZD o055p04  Draw_Cityscape_Building_Name()
*/
void Draw_City_Spell_Flic(void)
{
    int16_t y_start = 0;
    int16_t x_start = 0;
    int16_t itr = 0;
    struct s_BLDG * cityscape_bldg_field = 0;

    x_start = 53;
    y_start = 38;

    Copy_Back_To_Off();

    Cityscape_Window(_osc_city_idx, (x_start + 5),(y_start + 27), _ce_bldg_idx, _ce_bldg_idx);

    for(itr = 0; itr < city_cityscape_field_count; itr++)
    {

        if(city_cityscape_fields[itr] == _osc_scanned_field)
        {

            cityscape_bldg_field = &cityscape_bldg_fields[itr];
            Set_Font_Style_Outline(1, 0, 0, 0);
            Set_Alias_Color(8);
            if(cityscape_bldg_fields[itr].field_bldg_idx >= bt_NUM_BUILDINGS)
            {
                Print_Centered(cityscape_bldg_fields[itr].field_print_sx, cityscape_bldg_fields[itr].field_print_sy, _magic_building_names[(cityscape_bldg_fields[itr].field_bldg_idx - bt_NUM_BUILDINGS)]);
            }
            else
            {
// Severity	Code	Description	Project	File	Line	Suppression State	Details
// Warning	C6385	Reading invalid data from '_CITIES[_temp_sint_1].bldg_status'.	sdl2_ReMoM	C:\STU\devel\ReMoM\src\Spells137.C	661		
                assert(cityscape_bldg_fields[itr].field_bldg_idx >= 0);
                assert(cityscape_bldg_fields[itr].field_bldg_idx <= 35);
                if(cityscape_bldg_fields[itr].field_bldg_idx < 0) { STU_DEBUG_BREAK(); }
                if(cityscape_bldg_fields[itr].field_bldg_idx > 35) { STU_DEBUG_BREAK(); }
                if(_CITIES[_osc_city_idx].bldg_status[cityscape_bldg_fields[itr].field_bldg_idx] != bs_Removed)
                {
                    Print_Centered_Far(cityscape_bldg_fields[itr].field_print_sx, cityscape_bldg_fields[itr].field_print_sy, bldg_data_table[cityscape_bldg_fields[itr].field_bldg_idx].name);
                }
                else
                {
                    Set_Font_Style_Outline(1, 2, 0, 0);
                    Set_Alias_Color(166);
                    Print_Centered_Far(cityscape_bldg_fields[itr].field_print_sx, (cityscape_bldg_fields[itr].field_print_sy + 6), aDestroyed);
                    Print_Centered_Far(cityscape_bldg_fields[itr].field_print_sx, cityscape_bldg_fields[itr].field_print_sy, bldg_data_table[cityscape_bldg_fields[itr].field_bldg_idx].name);
                }
            }
        }
    }

}


// WZD o137p06
int16_t Play_City_Spell_Flic(int16_t city_idx, int16_t spell_idx, int16_t player_idx)
{
    int16_t sw_spell_idx = 0;
    int16_t good_bad = 0;
    int16_t OT = 0;
    int16_t OL = 0;
    int16_t itr = 0;
    Stop_All_Sounds();
    if(spell_data_table[spell_idx].type == scc_City_Enchantment_Negative)
    {
        good_bad = 6;
    }
    else  /* (spell_data_table[spell_idx].type == scc_City_Enchantment_Positive) */
    {
        good_bad = 0;
    }
    Load_City_Spell_Music(spell_idx, good_bad);
    if(magic_set.background_music == ST_TRUE) { Play_Sound(SND_Spell_Music); }
    _osc_need_target_flag = ST_TRUE;
    _osc_city_idx = city_idx;
    _osc_scanned_field = INVALID_FIELD;
    sw_spell_idx = spell_idx;
    switch(sw_spell_idx)
    {
        case spl_Move_Fortress:    { _ce_bldg_idx = bt_Fortress; } break;
        case spl_Earth_Gate:       { _ce_bldg_idx = bt_Earth_Gate; } break;
        case spl_Stream_Of_Life:   { _ce_bldg_idx = bt_Stream_Of_Life; } break;
        case spl_Astral_Gate:      { _ce_bldg_idx = bt_Astral_Gate; } break;
        case spl_Summoning_Circle: { _ce_bldg_idx = bt_Summoning_Circle; } break;
        case spl_Dark_Rituals:     { _ce_bldg_idx = bt_Dark_Rituals; } break;
        case spl_Altar_Of_Battle:  { _ce_bldg_idx = bt_Altar_Of_Battle; } break;
        case spl_Spell_Of_Return:  { _ce_bldg_idx = bt_Fortress; } break;
        default: { _ce_bldg_idx = bt_NONE; } break;
    }
    Load_City_Spell_Flic(spell_idx, player_idx);
    Reset_First_Block(_screen_seg);
    Assign_Auto_Function(Draw_City_Spell_Flic, 2);
    _osc_need_target_flag = 0;
    Set_Page_Off();
    Draw_City_Spell_Flic();
    Copy_Off_To_Back2();
    _osc_need_target_flag = 1;
    Set_Page_Off();
    Draw_City_Spell_Flic();
    _osc_need_target_flag = 0;
    if(magic_set.spell_animations == ST_FALSE) { return ST_FALSE; }
    {
        OL = _CITIES[city_idx].wx;
        OT = _CITIES[city_idx].wy;
        Get_Square_Draw_Coords(_map_x, _map_y, &OL, &OT);
        Draw_Expanding_Box(53, 38, 268, 162, OL, OT, (OL + 20), (OT + 18), ST_FALSE);
        Set_Page_Off();
        Copy_Back2_To_Off();
        Copy_Off_To_Back();
        Toggle_Pages_Effect();
        if(spell_idx == spl_Earthquake)
        {
            Load_Spell_Sound(spell_idx);
            Set_Page_Off();
            Draw_City_Spell_Flic();
            Copy_Off_To_Back();
            if(SND_SpellCast != (SAMB_ptr)ST_UNDEFINED) { Play_Sound(SND_SpellCast); }
            for(itr = 35; itr > 5; itr--)
            {
                Shake_Screen((Random(itr) / 5), (Random(itr) / 5));
                Toggle_Pages_Effect();
            }
            Set_Page_Off();
            Draw_City_Spell_Flic();
            Toggle_Pages_Effect();
            SND_SpellCast = (SAMB_ptr)ST_UNDEFINED;
        }
        else
        {
            for(itr = 0; itr < 8; itr++)
            {
                Set_Page_Off();
                Draw_City_Spell_Flic();
                Toggle_Pages_Effect();
            }
        }
        Release_Block_Near();
        Clear_Fields();
        Deactivate_Auto_Function();
        Reset_Cityscape_Build_Anim();
    }
    /* HACK */ return ST_FALSE;
}


// WZD o137p07
void Show_Off_City_Spell(int16_t city_idx, int16_t spell_idx, int16_t player_idx)
{
    int16_t y2 = 0;
    int16_t y1 = 0;
    int16_t x2 = 0;
    int16_t x1 = 0;
    int16_t fullscreen_field = 0;
    int16_t itr = 0;
    _osc_city_idx = city_idx;
    if(spell_idx != spl_Earthquake)
    {
        Reset_First_Block(_screen_seg);
        Load_Spell_Sound(spell_idx);
    }
    _ce_bldg_idx = bt_NONE;
    _page_flip_effect = pfe_Dissolve;
    Set_Page_Off();
    Draw_City_Spell_Flic();
    Toggle_Pages_Effect();
    if(
        (spell_idx != spl_Earthquake)
        &&
        (SND_SpellCast != (SAMB_ptr)ST_UNDEFINED)
    )
    {
        Play_Sound(SND_SpellCast);
    }
    Assign_Auto_Function(Draw_City_Spell_Flic, 2);
    Clear_Fields();
    city_cityscape_field_count = 0;
    for(itr = 0; itr < cityscape_bldg_count; itr++)
    {
        x1 = cityscape_bldg_fields[itr].field_x1;
        y1 = cityscape_bldg_fields[itr].field_y1;
        x2 = cityscape_bldg_fields[itr].field_x2;
        y2 = cityscape_bldg_fields[itr].field_y2;
        city_cityscape_fields[city_cityscape_field_count] = (unsigned char)Add_Hidden_Field(x1, y1, x2, y2, empty_string__ovr137, ST_UNDEFINED);
        city_cityscape_field_count++;
    }
    /* OGBUG: dead store -- fullscreen_field is never read */
    fullscreen_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, empty_string__ovr137, ST_UNDEFINED);
    for(itr = 0; ((itr < 250) && (Get_Input() == ST_FALSE)); itr++)
    {
        _osc_scanned_field = Scan_Input();
        Mark_Time();
        Set_Page_Off();
        Draw_City_Spell_Flic();
        Toggle_Pages_Effect();
        Release_Time(2);
    }
    Release_Block_Near();
    Release_Block(_screen_seg);
    Clear_Fields();
    Stop_All_Sounds();
    Play_Background_Music();
    Deactivate_Auto_Function();
    Allocate_Reduced_Map_2();
    Dissolve_Main_Screen();
}


// WZD o137p08
/*
; appends into the sandbox the player's moodwiz
; portrait, the diplomacy mirror, two 12320 byte
; working buffers, and two more images based on the
; current animation frame:
;   0-9:   mirror pane + first mask sequence
;   10-19: mirror pane + second mask sequence
;   20:    global image + first mask sequence
;   30:    global image + second mask sequence
*/
/*

*/
void Load_Global_Spell_Flic(int16_t spell_idx, int16_t player_idx)
{
    int16_t specfx_entry_num = 0;

    // MOODWIZ.LBX, 000  "MERLFACE"  "g,b,n merlin"
    // MOODWIZ.LBX, 001  "SHAMFACE"  "g,b,n raven"
    // MOODWIZ.LBX, 002  "PRIEFACE"  "g,b,n sharee"
    // MOODWIZ.LBX, 003  "WUFACE"    "g,b,n lopan"
    // MOODWIZ.LBX, 004  "ARABFACE"  "g,b,n enki"
    // MOODWIZ.LBX, 005  "OBERFACE"  "g,b,n alric"
    // MOODWIZ.LBX, 006  "WRATFACE"  "g,b,n druga"
    // MOODWIZ.LBX, 007  "DRACFACE"  "g,b,n sss'ra"
    // MOODWIZ.LBX, 008  "NMOIFACE"  "g,b,n horus"
    // MOODWIZ.LBX, 009  "FREYFACE"  "g,b,n freya"
    // MOODWIZ.LBX, 010  "GALEFACE"  "g,b,n ahto?"
    // MOODWIZ.LBX, 011  "ARIELFAC"  "g,b,n ariel"
    // MOODWIZ.LBX, 012  "AZTEFACE"  "g,b,n tlaloc"
    // MOODWIZ.LBX, 013  "KARLFACE"  "g,b,n kali        "
    ge_anim_moodwiz_seg = Far_Reload_Next(moodwiz_lbx_file__ovr137, _players[player_idx].wizard_id, _screen_seg);

    // BACKGRND.LBX, 018    "MIRROR"      "diplomacy mirror"
    diplomacy_mirror_seg = Far_Reload_Next(backgrnd_lbx_file__ovr137, 18, _screen_seg);

    if(spell_idx == spl_Death_Wish) { specfx_entry_num = 23; }
    else if(spell_idx == spl_Great_Unsummoning) { specfx_entry_num = 24; }
    else if(spell_idx == spl_Awareness) { specfx_entry_num = 41; }
    else { specfx_entry_num = spell_data_table[spell_idx].Param0; }

    spl_anim_compose_seg = Allocate_Next_Block(_screen_seg, 770);  // 770 PR, 12320 B

    g_gui_scratch_bitmap = Allocate_Next_Block(_screen_seg, 770);  // 770 PR, 12320 B

    if((g_spell_scratch_int == 20) || (magic_set.spell_animations == ST_FALSE))
    {

        spell_animation_seg = Far_Reload_Next(specfx_lbx_file__ovr137, (15 + specfx_entry_num), _screen_seg);

        // SPECFX.LBX, 054  "MASK1"     ""
        GAME_MP_SpellVar_2 = Far_Reload_Next(specfx_lbx_file__ovr137, 54, _screen_seg);

        Reset_Animation_Frame(GAME_MP_SpellVar_2);

    }
    else if(g_spell_scratch_int == 30)
    {

        spell_animation_seg = Far_Reload_Next(specfx_lbx_file__ovr137, (15 + specfx_entry_num), _screen_seg);

        // SPECFX.LBX, 055  "MASK2"     ""
        GAME_MP_SpellVar_2 = Far_Reload_Next(specfx_lbx_file__ovr137, 55, _screen_seg);

        Reset_Animation_Frame(GAME_MP_SpellVar_2);

    }
    else if(g_spell_scratch_int < 10)
    {

        // DIPLOMAC.LBX, 001    "PANE"      "mirror pane"
        m_global_anim_mirror_pane_seg = Far_Reload_Next(diplomac_lbx_file__ovr137, 1, _screen_seg);

        // SPECFX.LBX, 054  "MASK1"     ""
        GAME_MP_SpellVar_2 = Far_Reload_Next(specfx_lbx_file__ovr137, 54, _screen_seg);

    }
    else if(g_spell_scratch_int < 20)
    {

        // DIPLOMAC.LBX, 001    "PANE"      "mirror pane"
        m_global_anim_mirror_pane_seg = Far_Reload_Next(diplomac_lbx_file__ovr137, 1, _screen_seg);

        // SPECFX.LBX, 055  "MASK2"     ""
        GAME_MP_SpellVar_2 = Far_Reload_Next(specfx_lbx_file__ovr137, 55, _screen_seg);

        Reset_Animation_Frame(GAME_MP_SpellVar_2);
        
    }

}


// WZD o137p09
/*
; redraws the main overland view into the current draw
; segment, then composes the global spell animation
; over it
*/
/*

XREF:
    Play_Global_Spell_Flic()
    j_Draw_Global_Spell_Flic()
        Play_Global_Spell_Flic()

*/
void Draw_Global_Spell_Flic(void)
{
    int16_t start_x = 0;
    int16_t start_y = 0;

    start_x = 58;
    start_y = 28;

    if(_osc_leave_screen == ST_TRUE) { return; }

    Draw_Main_Screen();

    Set_Outline_Color(0);

    Set_Font_Style_Outline(5, 0, 0, 0);  // fancy script

    if(magic_set.spell_animations != ST_TRUE)
    {

        if(_osc_player_idx == HUMAN_PLAYER_IDX)
        {

            stu_strcpy(GUI_NearMsgString, cnst_Spellcast_Msg_1);  // "You have completed casting..."

        }
        else
        {

            stu_strcpy(GUI_NearMsgString, _players[_osc_player_idx].name);

            stu_strcat(GUI_NearMsgString, cnst_Spellcast_Msg_2);  // " has cast..."

        }

        Print_Centered((start_x + 62), (start_y + 133), GUI_NearMsgString);

        Draw(start_x, start_y, diplomacy_mirror_seg);

        Draw((start_x + 10), (start_y + 8), spell_animation_seg);

        Print_Centered_Far((start_x + 62), (start_y + 153), spell_data_table[g_active_spell_idx].name);

    }
    else  /* (magic_set.spell_animations != ST_TRUE) */
    {

        if(g_spell_scratch_int < 34)
        {

            if(_osc_player_idx == 0)
            {

                stu_strcpy(GUI_NearMsgString, cnst_Spellcast_Msg_1);

            }
            else
            {

                stu_strcpy(GUI_NearMsgString, _players[_osc_player_idx].name);

                stu_strcat(GUI_NearMsgString, cnst_Spellcast_Msg_2);

            }

            Print_Centered((start_x + 62), (start_y + 133), GUI_NearMsgString);

        }

        if(g_spell_scratch_int < 14)
        {

            Reset_Animation_Frame(ge_anim_moodwiz_seg);

            Draw((start_x + 12), (start_y + 12), ge_anim_moodwiz_seg);

            Draw_Picture_To_Bitmap(GAME_MP_SpellVar_2, spl_anim_compose_seg);

            Draw_Picture_To_Bitmap(m_global_anim_mirror_pane_seg, g_gui_scratch_bitmap);

            Mask_Out_Bitmap_With_Bitmap(0, 0, g_gui_scratch_bitmap, spl_anim_compose_seg);

            Draw_Bitmap_Sprite((start_x + 12), (start_y + 12), g_gui_scratch_bitmap);

            Draw(start_x, start_y, diplomacy_mirror_seg);

        }
        else if(g_spell_scratch_int < 20)
        {

            Draw((start_x + 12), (start_y + 12), m_global_anim_mirror_pane_seg);

            Reset_Animation_Frame(ge_anim_moodwiz_seg);

            Draw((start_x + 12), (start_y + 12), ge_anim_moodwiz_seg);

            Draw(start_x, start_y, diplomacy_mirror_seg);

        }
        else if(g_spell_scratch_int < 34)
        {

            Draw((start_x + 10), (start_y + 8), spell_animation_seg);

            Draw_Picture_To_Bitmap(GAME_MP_SpellVar_2, spl_anim_compose_seg);

            Reset_Animation_Frame(ge_anim_moodwiz_seg);

            Draw_Picture_To_Bitmap(ge_anim_moodwiz_seg, g_gui_scratch_bitmap);

            Mask_Out_Bitmap_With_Bitmap(0, 0, g_gui_scratch_bitmap, spl_anim_compose_seg);

            Draw_Bitmap_Sprite((start_x + 12), (start_y + 12), g_gui_scratch_bitmap);

            Draw(start_x, start_y, diplomacy_mirror_seg);

        }
        else
        {

            Draw(start_x, start_y, diplomacy_mirror_seg);

            Draw((start_x + 10), (start_y + 8), spell_animation_seg);

            Print_Centered_Far((start_x + 62), (start_y + 133), spell_data_table[g_active_spell_idx].name);

        }


    }


}


// WZD o137p10
/*
; plays the global spell cast animation for the
; selected wizard and spell, which can be clicked away
; but will also end and return automatically
*/
/*
Spell Cast Animation - Global Enchantment
Global Enchantment Animation
*/
void Play_Global_Spell_Flic(int16_t player_idx, int16_t spell_idx)
{
    int16_t music_entry_number = 0;
    int16_t fullscreen_ESC_field = 0;
    int16_t input_field_idx = 0;

    Stop_All_Sounds();

    if(spell_idx == spl_Death_Wish) { music_entry_number = MUSIC_Wind_Mastery; }
    else if(spell_idx == spl_Great_Unsummoning) { music_entry_number = MUSIC_Suppress_Magic; }
    else { music_entry_number = spell_data_table[spell_idx].Param0; }

    if(music_entry_number > 21)
    {
        // MUSIC.LBX, 040 "MOM51 XM"    "New Spell music"
        SND_Spell_Music = Far_Reload(music_lbx_file__ovr137, MUSIC_New_Spell, SND_Music_Segment);
    }
    else
    {
        // MUSIC.LBX, 019 "MOM35 XM"    "Eternal Night  DEATH"
        // MUSIC.LBX, 020 "MOM36 XM"    "Evil Omens"
        // MUSIC.LBX, 021 "MOM37 XM"    "Zombie Mastery"
        // MUSIC.LBX, 022 "MOM31 XM"    "Aura of Majesty  SORCE"
        // MUSIC.LBX, 023 "MOM46 XM"    "Wind Mastery "
        // MUSIC.LBX, 024 "MOM47 XM"    "Supress Magic"
        // MUSIC.LBX, 025 "MOM48 XM"    "Time Stop"
        // MUSIC.LBX, 026 "MOM43 XM"    "Nature's Awareness NAT"
        // MUSIC.LBX, 027 "MOM45 XM"    "Force of Nature"
        // MUSIC.LBX, 028 "MOM44 XM"    "Herb Mastery"
        // MUSIC.LBX, 029 "MOM30 XM"    "Chaos Surge  CHAOS"
        // MUSIC.LBX, 030 "MOM32 XM"    "Doom Mastery"
        // MUSIC.LBX, 031 "MOM29 XM"    "Great Wasting"
        // MUSIC.LBX, 032 "MOM33 XM"    "Meteor Storm"
        // MUSIC.LBX, 033 "MOM34 XM"    "Armagedon"
        // MUSIC.LBX, 034 "MOM41 XM"    "Tranquility    LIFE"
        // MUSIC.LBX, 035 "MOM40 XM"    "Life Force"
        // MUSIC.LBX, 036 "MOM42 XM"    "Crusade"
        // MUSIC.LBX, 037 "MOM38 XM"    "Just Cause"
        // MUSIC.LBX, 038 "MOM39 XM"    "Holy Arms"
        // MUSIC.LBX, 039 "TEMP XMI"    "Wrath of God"
        SND_Spell_Music = Far_Reload(music_lbx_file__ovr137, (19 + music_entry_number), SND_Music_Segment);
    }

    if(magic_set.background_music == ST_TRUE)
    {

        Play_Sound(SND_Spell_Music);

    }

    g_spell_scratch_int = 0;

    _osc_player_idx = player_idx;

    g_active_spell_idx = spell_idx;

    Reset_First_Block(_screen_seg);

    Allocate_Reduced_Map_2();

    Mark_Block(_screen_seg);

    Load_Global_Spell_Flic(spell_idx, player_idx);

    Clear_Fields();

    fullscreen_ESC_field = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, empty_string__ovr137, ST_UNDEFINED);

    Assign_Auto_Function(Draw_Global_Spell_Flic, 2);

    _osc_leave_screen = ST_FALSE;

    for(g_spell_scratch_int = 0; ((g_spell_scratch_int < 120) && (_osc_leave_screen == 0)); g_spell_scratch_int++)
    {

        input_field_idx = abs(Get_Input());

        if(input_field_idx == fullscreen_ESC_field)
        {

            _osc_leave_screen = ST_TRUE;

        }

        if(_osc_leave_screen != ST_TRUE)
        {

            if(g_spell_scratch_int == 10)
            {

                Release_Block(_screen_seg);

                Mark_Block(_screen_seg);

                Load_Global_Spell_Flic(spell_idx, player_idx);

            }
            else if(g_spell_scratch_int == 20)
            {

                Release_Block(_screen_seg);

                Mark_Block(_screen_seg);

                Load_Global_Spell_Flic(spell_idx, player_idx);

            }
            else if(g_spell_scratch_int == 30)
            {

                Release_Block(_screen_seg);

                Mark_Block(_screen_seg);

                Load_Global_Spell_Flic(spell_idx, player_idx);

            }

            if(g_spell_scratch_int == 34) { _page_flip_effect = 3; }

            Mark_Time();  // DNE in Dasm

            Set_Page_Off();

            Draw_Global_Spell_Flic();

            Toggle_Pages_Effect();

            Release_Time(2);

        }

    }

    Release_Block(_screen_seg);

    Stop_All_Sounds();

    Play_Background_Music();

    Dissolve_Main_Screen();

}


// WZD o137p11
static void Load_Target_Wizard_Screen(int16_t spell_idx)
{
    int16_t y = 0;
    int16_t x = 0;
    int16_t y_start = 0;
    int16_t x_start = 0;
    int16_t itr2 = 0;
    int16_t itr1 = 0;

    x_start = 50;
    y_start = 20;

    Allocate_Reduced_Map_2();

    if(spell_idx != spl_Spell_Blast)
    {
        // SPELLSCR.LBX, 000  "WIZBACK"     ""
        IMG_OVL_TargetWizBG = Far_Reload_Next(spellscr_lbx_file__ovr137__3, 0, _screen_seg);
    }
    else
    {
        // SPELLSCR.LBX, 072  "WIZBLAST"    ""
        IMG_OVL_TargetWizBG = Far_Reload_Next(spellscr_lbx_file__ovr137__3, 72, _screen_seg);
    }

    // SPELLSCR.LBX, 071  "WIZBUTTN"    ""
    IMG_OVL_TrgtWizCncl = Far_Reload_Next(spellscr_lbx_file__ovr137__1, 71, _screen_seg);

    // MAGIC.LBX, 006  "GEMS"      "grey gem"
    grey_gem_seg = Far_Reload_Next(magic_lbx_file__ovr137, 6, _screen_seg);

    // MAGIC.LBX, 051  "GEMS"      "broken grey gem"
    broken_grey_gem_seg = Far_Reload_Next(magic_lbx_file__ovr137, 51, _screen_seg);

    for(itr1 = 1; itr1 < _num_players; itr1++)
    {
        lilwiz_gem_segs[itr1] = Far_Reload_Next(lilwiz_lbx_file__ovr137, ((_players[itr1].wizard_id * 5) + _players[itr1].banner_id), _screen_seg);
    }

    Set_Page_Off();

    Draw_Main_Screen();

    Draw((x_start - 5), (y_start - 10), IMG_OVL_TargetWizBG);

    Set_Font_Style(0, 3, 0, 0);

    Set_Alias_Color(249);

    for(itr2 = 0; itr2 < 4; itr2++)
    {
        x = (x_start + 19 + (itr2 % 2) * 77);
        y = (y_start + 27 + (itr2 / 2) * 61);
        if((_players[HUMAN_PLAYER_IDX].Dipl.Contacted[(1 + itr2)] == ST_TRUE) && (_FORTRESSES[(1 + itr2)].active == ST_TRUE))
        {
            Draw(x, y, lilwiz_gem_segs[(1 + itr2)]);
        }
        else
        {

            if(_FORTRESSES[(1 + itr2)].active == ST_TRUE) { Draw(x, y, grey_gem_seg); }
            else { Draw(x, y, broken_grey_gem_seg); }
        }
    }

    Copy_Off_To_Back();

    Set_Page_On();

    // HLPENTRY.LBX, 037  ""  "Target Wizard Help"
    Farload_Data_Static(hlpentry_lbx_file__ovr137, 37, &_help_entries[0], 0, 7, 10);

}


// WZD o137p12
/*
"Choose target for a " ... " spell"
*/
static void Draw_Target_Wizard_Screen(void)
{
    char string[LEN_SPELL_NAME] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t var_14 = 0;
    char buffer[6] = { 0, 0, 0, 0, 0, 0 };
    uint8_t colors[6] = { 0, 0, 0, 0, 0, 0 };
    int16_t y = 0;
    int16_t x = 0;
    int16_t itr = 0;
    int16_t x_start = 0;
    int16_t y_start = 0;

    x_start = 50;
    y_start = 20;

    colors[0] = 249;

    for(itr = 1; itr < 6; itr++)
    {
        colors[itr] = (177 + itr);
    }

    Copy_Back_To_Off();

    Set_Font_Style(0, 3, 0, 0);

    Set_Alias_Color(249);

    for(itr = 0; itr < NUM_GEMS; itr++)
    {

        x = (x_start + 19 + ((itr % 2) * 77));

        y = (y_start + 27 + ((itr / 2) * 61));

        if((_players[itr].Dipl.Contacted[1] == ST_TRUE) && (_FORTRESSES[itr].active == ST_TRUE))
        {
            
            if(g_active_spell_idx != spl_Spell_Blast)
            {

                var_14 = ((_players[itr].Dipl.Visible_Rel[(1 + _current_player_idx)] + 100) / 20);

                Print_Centered((x + 21), (y + 49), diplo_state[var_14]);

            }
            else
            {

                if(gem_player_nums[itr] == _temp_sint_4)
                {
                    Set_Outline_Color(254);
                    Set_Remap_Font_Style(4, &colors[0]);
                    stu_itoa((_players[(1 + itr)].casting_cost_original - _players[(1 + itr)].casting_cost_remaining), string, 10);
                    stu_strcat(string, cnst_Space_MP_3);
                    Print_Centered((x_start + 39), (y_start + 149), string);
                }
                else
                {
                    Set_Font_Style(0, 3, 0, 0);
                    Set_Alias_Color(249);
                    Print_Centered_Far((x + 21), (y + 49), spell_data_table[_players[(1 + itr)].casting_spell_idx].name);
                }

            }

        }

    }

    Set_Outline_Color(151);

    Set_Remap_Font_Style(4, &colors[0]);

    Set_Font_Style_Shadow_Down(4, 15, 0, 0);

    Set_Font_LF(1);

    if(_osc_need_target_flag == ST_TRUE)
    {

        stu_strcpy(GUI_NearMsgString, aChooseTargetFo);  // "Choose target for a "

        far_strcpy(string, spell_data_table[g_active_spell_idx].name);

        stu_strcat(GUI_NearMsgString, string);

        stu_strcat(GUI_NearMsgString, aSpell_0);  // " spell"

    }
    else
    {

        stu_strcpy(GUI_NearMsgString, _players[_temp_sint_1].name);

        switch(spell_data_table[g_active_spell_idx].Param0)
        {
            case 0:
            {
                stu_strcat(GUI_NearMsgString, aHasBeenSpellBl);  // " has been spell blasted"
            } break;
            case 1:
            {
                stu_strcat(GUI_NearMsgString, aLoses);  // " loses "
                stu_itoa(g_spell_scratch_int, buffer, 10);
                stu_strcat(GUI_NearMsgString, buffer);
                stu_strcat(GUI_NearMsgString, aPointsOfCastin);  // " points of casting ability"
            } break;
            case 2:
            {
                stu_strcat(GUI_NearMsgString, aLoses);  // " loses "
                stu_itoa(g_spell_scratch_int, buffer, 10);
                stu_strcat(GUI_NearMsgString, buffer);
                stu_strcat(GUI_NearMsgString, aPointsOfMana);  // " points of mana"
            } break;
            case 3:
            {
                if(GUI_NearMsgString[(strlen(GUI_NearMsgString) - 1)] == 's')
                {
                    stu_strcat(GUI_NearMsgString, cnst_Apostrophe_3);  // "' "
                }
                else
                {
                    stu_strcat(GUI_NearMsgString, cnst_Possessive_3);  // "'s "
                }
                stu_strcat(GUI_NearMsgString, aRelationsHaveB);  // " relations have been subverted"
            } break;
            default:
            {
                STU_DEBUG_BREAK();
            } break;
        }
    }

    Print_Paragraph((x_start + 5), (y_start - 1), 144, GUI_NearMsgString , 2);

}


// WZD o137p13
/*
"Choose target for a " ... " spell"
*/
int16_t Target_Wizard_Screen(int16_t spell_idx)
{
    int16_t var_10 = 0;
    int16_t var_E = 0;
    int16_t G_Cancel_Button_Index = 0;
    int16_t y = 0;
    int16_t x = 0;
    int16_t input_field_idx = 0;
    int16_t y_start = 0;
    int16_t x_start = 0;
    int16_t player_idx = 0;
    int16_t itr = 0;
#define ADD_FIELDS_LOCAL()  \
    do {  \
        Clear_Fields();  \
        for(itr = 0; itr < 4; itr++)  \
        {  \
            gem_player_nums[itr] = Add_Hidden_Field((x_start + 17 + ((itr % 2) * 77)), (y_start + 27 + ((itr / 2) * 61)), (x_start + 62 + ((itr % 2) * 77)), (y_start + 72 + ((itr / 2) * 61)), empty_string__ovr137, ST_UNDEFINED);  \
        }  \
        if(spell_idx != spl_Spell_Blast)  \
        {  \
            G_Cancel_Button_Index = Add_Button_Field((x_start + 40), (y_start + 145), empty_string__ovr137, IMG_OVL_TrgtWizCncl, str_hotkey_ESC__ovr137, ST_UNDEFINED);  \
            _help_entries[1].help_idx = ST_UNDEFINED;  \
            _help_entries[2].help_idx = ST_UNDEFINED;  \
            for(itr = 0; itr < 4; itr++)  \
            {  \
                _help_entries[(3 + itr)].help_idx = HLP_RELATIONS;  \
            }  \
        }  \
        else  \
        {  \
            G_Cancel_Button_Index = Add_Button_Field((x_start + 78), (y_start + 145), empty_string__ovr137, IMG_OVL_TrgtWizCncl, str_hotkey_ESC__ovr137, ST_UNDEFINED);  \
            _help_entries[0].help_idx = ST_UNDEFINED;  \
            for(itr = 0; itr < 4; itr++)  \
            {  \
                if(_players[(1 + itr)].casting_spell_idx == spl_NONE)  \
                {  \
                    _help_entries[(3 + itr)].help_idx = HLP_NONE;  \
                }  \
                else  \
                {  \
                    _help_entries[(3 + itr)].help_idx = _players[(1 + itr)].casting_spell_idx;  \
                }  \
            }  \
        }  \
        Set_Help_List(&_help_entries[0], 7);  \
    } while(0)
    var_10 = ST_FALSE;
    x_start = 50;
    y_start = 20;
    g_active_spell_idx = spell_idx;
    _osc_need_target_flag = ST_TRUE;
    Load_Target_Wizard_Screen(spell_idx);
    Assign_Auto_Function(Draw_Target_Wizard_Screen, 2);
    ADD_FIELDS_LOCAL();
    _osc_leave_screen = ST_FALSE;
    while(_osc_leave_screen == ST_FALSE)
    {
        input_field_idx = Get_Input();
        _osc_scanned_field = Scan_Input();
        if(input_field_idx == G_Cancel_Button_Index)
        {
            _osc_leave_screen = ST_TRUE;
            var_10 = ST_TRUE;
        }
        for(itr = 0; itr < 4; itr++)
        {
            if(
                (gem_player_nums[itr] == input_field_idx)
                &&
                (_players[HUMAN_PLAYER_IDX].Dipl.Contacted[(1 + itr)] == ST_TRUE)
                &&
                (_FORTRESSES[(1 + itr)].active == ST_TRUE)
            )
            {
                Play_Left_Click();
                player_idx = (itr + 1);
                if(spell_idx == spl_Spell_Blast)
                {
                    var_E = (_players[player_idx].casting_cost_original - _players[player_idx].casting_cost_remaining);
                    if(var_E > _players[HUMAN_PLAYER_IDX].mana_reserve)
                    {
                    Farload_Data_Static(message_lbx_file__ovr137, 0, &GUI_NearMsgString[0], 68, 1, 150);
                    Warning_Box1(GUI_NearMsgString);
                    }
                    else
                    {
                        _osc_leave_screen = ST_TRUE;
                    }
                }
                else
                {
                    _osc_leave_screen = ST_TRUE;
                }
            }
            if(
                (-(gem_player_nums[itr]) == input_field_idx)
                &&
                (_players[HUMAN_PLAYER_IDX].Dipl.Contacted[(1 + itr)] == ST_TRUE)
                &&
                (_FORTRESSES[(1 + itr)].active == ST_TRUE)
            )
            {
                Play_Left_Click();
                player_idx = (itr + 1);
                Mirror_Screen(player_idx, (x_start + 17 + ((itr % 2) * 77)), (y_start + 27 + ((itr / 2) * 61)), (x_start + 62 + ((itr % 2) * 77)), (y_start + 72 + ((itr / 2) * 61)));
                Load_Target_Wizard_Screen(spell_idx);
                Assign_Auto_Function(Draw_Target_Wizard_Screen, 2);
                ADD_FIELDS_LOCAL();
            }
        }
        if(_osc_leave_screen == ST_FALSE)
        {
            Set_Page_Off();
            Draw_Target_Wizard_Screen();
            Toggle_Pages_Effect();
        }
    }
    if(var_10 == ST_FALSE)
    {
        _temp_sint_1 = player_idx;
        x = (x_start + 10 + (((player_idx - 1) % 2) * 77));
        y = (y_start + 21 + (((player_idx - 1) / 2) * 61));
        Reset_First_Block(_screen_seg);
        Load_Spell_Anim(spell_idx);
        Load_Spell_Sound(spell_idx);
        if(SND_SpellCast != (SAMB_ptr)ST_UNDEFINED) { Play_Sound(SND_SpellCast); }
        Clear_Fields();
        G_Cancel_Button_Index = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, empty_string__ovr137, ST_UNDEFINED);
        switch(spell_data_table[spell_idx].Param0)
        {
            case 0:
            {
                /* OGBUG  the human pays the target's invested mana, casting_cost_original - casting_cost_remaining, while the AI (Cast_Spell_Overland()) pays the target spell's BASE casting_cost - casting_cost_remaining */
                var_E = (_players[player_idx].casting_cost_original - _players[player_idx].casting_cost_remaining);
                if(var_E <= _players[HUMAN_PLAYER_IDX].mana_reserve)
                {
                    _players[HUMAN_PLAYER_IDX].mana_reserve -= var_E;
                    if(_players[player_idx].casting_spell_idx != spl_Spell_Of_Return)
                    {
                        _players[player_idx].casting_spell_idx = 0;
                        _players[player_idx].casting_cost_remaining = 0;
                        _players[player_idx].casting_cost_original = 0;
                    }
                    else
                    {
                        _players[player_idx].casting_cost_remaining = Casting_Cost(player_idx, spl_Spell_Of_Return, ST_FALSE);
                    }
                }
            } break;
            case 1:
            {
                g_spell_scratch_int = Apply_Cruel_Unminding(player_idx);
            } break;
            case 2:
            {
                g_spell_scratch_int = Apply_Drain_Power(player_idx);
            } break;
            case 3:
            {
                Apply_Subversion(player_idx);
            } break;
            default:
            {
                STU_DEBUG_BREAK();
            } break;
        }
        for(itr = 0; ((itr < 45) && (Get_Input() != G_Cancel_Button_Index)); itr++)
        {
            Mark_Time();
            Set_Page_Off();
            if(itr == 12) { _osc_need_target_flag = ST_FALSE; }
            Draw_Target_Wizard_Screen();
            if(itr < 36)
            {
                if((itr % 6) == 0) { Reset_Animation_Frame(spell_animation_seg); }
                Draw(x, y, spell_animation_seg);
            }
            Toggle_Pages_Effect();
            Release_Time(2);
        }
    }
    Dissolve_Main_Screen();
    /* OGBUG  Release_Block() is called with nothing pushed (ovr137/Target_Wizard_Screen.asm 716, no push and no 'pop cx'): its block argument is the word on top of the stack, the caller's DI saved by this function's prologue ('push _DI_player_idx', asm 18), so the OG reads SAMB.mark and writes SAMB.used at that value taken as a segment, and the _screen_seg scratch heap is not reset */
    /* HACK */  // Release_Block(_screen_seg);
    /* HACK */  /* skipped: the OG's segment is a register leftover, not a block ReMoM owns; without the call _screen_seg is not reset, as in the OG */
    Deactivate_Auto_Function();
    Deactivate_Help_List();
    return player_idx;
}
