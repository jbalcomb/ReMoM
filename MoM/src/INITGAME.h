/*
    MAGIC.EXE
    ovr056
*/

#ifndef INITGAME_H
#define INITGAME_H

#include "../../MoX/src/MOX_TYPE.h"

#ifdef __cplusplus
extern "C" {
#endif



/*
    MAGIC.EXE
        ovr056
*/


// MGC o056p01
void Init_Computer_Players(void);

// MGC o056p02
void Init_New_Game_Data(void);

// MGC o056p03
void Init_Diplomatic_Relations(void);

// MGC o056p04
void Initialize_Items(void);

// MGC o056p05
void Init_Summoning_Circle_And_Spell_Of_Mastery(void);

// MGC o056p06
void Init_NPC_Personalities_Objectives(void);

// MGC o056p07
void Init_AI_Strategy(void);

// MGC o056p08
void Init_Players(void);

// MGC o056p09
void Init_Computer_Player_Profiles(void);

// MGC o056p10
void Init_Spell_Libraries(void);

// MGC o056p11
void Initialize_Events(void);

// MGC o056p12
void Init_Heroes(void);

// MGC o056p13
void Initialize_Reports_MGC(void);

// MGC o056p14
void Get_Hero_Slot_Types_MGC(int16_t unit_type_idx, int16_t item_slots[]);

// MGC o056p15
// WIZ_ConsolidateBooks()
void Consolidate_Spell_Book_Realms(int16_t player_idx);

// MGC o056p16
int16_t Player_Base_Casting_Skill(int16_t player_idx);

// MGC o056p17
// RNG_WeightedPick16()



#ifdef __cplusplus
}
#endif

#endif  /* INITGAME_H */
