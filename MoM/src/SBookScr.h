/*
    Spellbook Screen

    WIZARDS.EXE
        ovr134
    
    SPELLSCR.LBX
*/

#ifndef SBOOKSCR_H
#define SBOOKSCR_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr134
*/

// WZD o134p01
// PRIVATE  void Load_Spellbook_Screen(void);

// WZD o134p02
void Draw_Spellbook_Screen(void);

// WZD o134p03
void Spellbook_Screen(void);

// WZD o134p04
int16_t Start_Overland_Spell(int16_t player_idx, int16_t spell_idx, int16_t spellbook_page_spell_index);

// WZD o134p05
void Confirm_Spell_Cast(int16_t spell_idx, int16_t * confirm_result);

// WZD o134p06
void Full_Draw_Main_Screen(void);

// WZD o134p07
void Dissolve_Main_Screen(void);

// WZD o134p08
void Fizzle_Spell_Popup(int16_t player_idx, int16_t counter_player_idx, int16_t spell_idx, char * counter_spell_name);

// WZD o134p09
// sub_B9D14()
void Load_City_Spell_Music(int16_t spell_idx, int16_t good_bad);

// WZD o134p10
int16_t Load_Spell_Anim(int16_t spell_idx);

// WZD o134p11
void Load_Spell_Sound(int16_t spell_idx);

// WZD o134p12
void Play_Spell_Anim(int16_t wx, int16_t wy, int16_t wp);



#ifdef __cplusplus
}
#endif


#endif  /* SBOOKSCR_H */
