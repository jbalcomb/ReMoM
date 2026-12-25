/*
    Next Turn Procedure

    WIZARDS.EXE
        ovr060
        ovr119
        ovr121
        ovr140
        ovr141
*/
#ifndef NEXTTURN_H
#define NEXTTURN_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/* BEGIN:   EOG_HACK */
extern int16_t magic_master_idx;
extern int16_t g_conquest_winner_idx;
/* END:     EOG_HACK */



/*
    WIZARDS.EXE  ovr060
*/

// WZD o060p01
void Delete_Dead_Units(void);

// WZD o060p02
int16_t Max_Scout_Range_At_Square(int16_t player_idx, int16_t wx, int16_t wy, int16_t wp);

// WZD o060p03
// static void o060p03_empty_function(void);

// WZD o060p04
void Next_Turn(void);

// WZD o060p05
void Init_AI_Units_For_Start_Of_Turn(void);

// WZD o060p06
void Init_Units_For_Start_Of_Turn(void);

// WZD o060p07
void Compute_Contacts(void);



/*
    WIZARDS.EXE  ovr119
*/

// WZD o119p01
void Next_Turn_Calc(void);

// WZD o119p02
void Do_City_Calculations(void);

// WZD o119p03
void Do_Player_City_Calculations(int16_t player_idx);



/*
    WIZARDS.EXE  ovr121
*/

// WZD o121p01
int16_t Create_Unit(int16_t unit_type, int16_t owner_idx, int16_t wx, int16_t wy, int16_t wp, int16_t R_Param);

// WZD o121p02
int16_t Player_Base_Casting_Skill(int16_t player_idx);

// WZD o121p03
int16_t Casting_Cost(int16_t player_idx, int16_t spell_idx, int16_t combat_flag);

// WZD o121p04
int16_t Casting_Cost_Reduction(int16_t player_idx, int16_t spell_idx);

// WZD o121p05
int16_t N_Heroes_Owned_By_Player(int16_t player_idx);

// WZD o121p06
int16_t N_Dead_Heroes_Of_Player(int16_t player_idx);

// WZD o121p07
int16_t Pick_Random_Hero(int16_t player_idx, int16_t zero_cost, int16_t hero_type_class);

// WZD o121p08
int16_t Unit_Moves2(int16_t unit_idx);

// WZD o121p09
int16_t Unit_Is_Normal(int16_t unit_idx);

// WZD o121p10
void Cheat_Power(void);

// WZD o121p11
int16_t Effective_Unit_Type_Strength(int16_t unit_type);

// WZD o121p12
int16_t Effective_Unit_Strength(int16_t unit_idx);

// WZD o121p13
void Init_Unit_Type_Upkeep_And_Sound(void);

// WZD o121p14
void Delete_City_Building_Messages(int16_t city_idx);



/*
    WIZARDS.EXE  ovr140
*/

// WZD o140p01
void All_City_Calculations(void);

// WZD o140p02
void Initialize_Reports(void);

// WZD o140p03
void Apply_Production(int16_t city_idx);

// WZD o140p04
void Apply_All_Player_Gold(void);

// WZD o140p05
void Apply_All_Player_Magic_Power(void);

// WZD o140p06
void Apply_All_Player_Upkeeps(void);

// WZD o140p07
void Match_Food_Upkeep(int16_t player_idx, int16_t food_excess, int16_t food_upkeep);

// WZD o140p08
int16_t Match_Gold_Upkeep(int16_t player_idx, int16_t gold_upkeep);

// WZD o140p09
int16_t Match_Mana_Upkeep(int16_t player_idx, int16_t mana_upkeep);

// WZD o140p10
int16_t Disband_Summons_For_Upkeep(int16_t player_idx, int16_t mana_upkeep);

// WZD o140p11
int16_t Remove_City_Enchantments_For_Upkeep(int16_t player_idx, int16_t mana_upkeep);

// WZD o140p12
int16_t Remove_Overland_Enchantments_For_Upkeep(int16_t player_idx, int16_t mana_upkeep);

// WZD o140p13
int16_t Remove_Unit_Enchantments_For_Upkeep(int16_t player_idx, int16_t mana_upkeep);

// WZD o140p14
// sub_C538E()
int16_t Human_Gold_Upkeep_Shortfall(void);

// WZD o140p15
// sub_C53FA()
int16_t Human_Mana_Upkeep_Shortfall(void);

// WZD o140p16
void Apply_City_Changes(void);

// WZD o140p17
int16_t Player_Hero_Casting_Skill(int16_t player_idx);

// WZD o140p18
void Apply_All_Player_Spell_Casting(void);

// WZD o140p19
void Check_For_Offers(void);

// WZD o140p20
void Check_All_Player_Research(void);

// WZD o140p21
void Player_Gets_Spell(int16_t player_idx, int16_t spell_idx, int16_t New_Research);

// WZD o140p22
void Heal_Unit(int16_t unit_idx, int16_t fraction, int16_t flag);

// WZD o140p23
void Heal_All_Units(void);

// WZD o140p24
void Apply_Global_Enchantments(void);

// WZD o140p25
void Do_All_Units_XP_Check(void);

// WZD o140p26
void Cool_Off_Volcanoes(void);

// WZD o140p27
void AI_Kill_Lame_Units(void);

// WZD o140p28
void AI_Calculate_Average_Unit_Cost(void);



/*
    WIZARDS.EXE  ovr141
*/

// WZD o141p01
void Do_Autosave(void);



// DNE in MoM
int16_t Get_Winner(void);

int16_t N_Living_Players(void);

int16_t N_Living_Human_Players(void);



#ifdef __cplusplus
}
#endif

#endif  /* NEXTTURN_H */
