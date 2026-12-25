/*
    WIZARDS.EXE
        ovr137  ¿ ~ Spell Animation(s) ?
*/

#ifndef SPELLS137_H
#define SPELLS137_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



// WZD dseg:CA40
extern SAMB_ptr mana_slider_arrow_bar_seg;
#define m_itemmake_icon_window_right_arrow_seg mana_slider_arrow_bar_seg
extern SAMB_ptr mana_slider_thumb_seg;
#define m_itemmake_icon_window_left_arrow_seg mana_slider_thumb_seg

// WZD dseg:CA4C
extern int16_t _osc_leave_screen;

// WZD dseg:CA4E
extern int16_t _osc_need_target_flag;

// WZD dseg:CA50
/*
AKA  _osc_bldg_idx
AKA  _osc_city_idx
AKA  _osc_player_idx
AKA  _osc_spell_Idx
SmlBook XtraMana & CmbBook XtraMana
    spellbook field index; used to position the popup window
*/
// Spells137.c  extern int16_t _temp_sint_1;
// #define _osc_player_idx _temp_sint_1
// #define _osc_spell_idx _temp_sint_1
// #define _osc_city_idx _temp_sint_1
// #define _osc_bldg_idx _temp_sint_1

// WZD dseg:CA52
extern int16_t _ce_bldg_idx;



/*
    WIZARDS.EXE  ovr137
*/

// WZD o137p01
void Load_Summon_Flic(int16_t unit_type, int16_t player_idx);

// WZD o137p02
void Draw_Summon_Flic(void);

// WZD o137p03
void Play_Summon_Flic(int16_t unit_type, int16_t rarity, int16_t player_idx);

// WZD o137p04
void Load_City_Spell_Flic(int16_t spell_idx,int16_t  player_idx);

// WZD o137p05
// IDK_City_sBEE75()
void Draw_City_Spell_Flic(void);

// WZD o137p06
int16_t Play_City_Spell_Flic(int16_t city_idx, int16_t spell_idx, int16_t player_idx);

// WZD o137p07
void Show_Off_City_Spell(int16_t city_idx, int16_t spell_idx, int16_t player_idx);

// WZD o137p08
void Load_Global_Spell_Flic(int16_t spell_idx, int16_t player_idx);

// WZD o137p09
void Draw_Global_Spell_Flic(void);

// WZD o137p10
void Play_Global_Spell_Flic(int16_t player_idx, int16_t spell_idx);

// WZD o137p11
// static void Load_Target_Wizard_Screen(int16_t spell_idx);

// WZD o137p12
// static void Draw_Target_Wizard_Screen(void);

// WZD o137p13
int16_t Target_Wizard_Screen(int16_t spell_idx);



#ifdef __cplusplus
}
#endif


#endif  /* SPELLS137_H */
