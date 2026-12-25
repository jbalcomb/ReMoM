/*
    AI - Data

    WIZARDS.EXE
        ¿ ovr145 ?
*/

#ifndef AIDUDES_H
#define AIDUDES_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr145
*/

// WZD o145p01
int16_t AI_Accept_Mercenaries(int16_t player_idx, int16_t cost);

// WZD o145p02
void AI_Next_Turn(void);

// WZD o145p03
void AI_Compute_Landmass_Values(int16_t player_idx);

// WZD o145p04
void AI_Update_Magic_Power(int16_t player);

// WZD o145p05
int16_t Player_Knows_Spell(int16_t player_idx, int16_t spell_idx);

// WZD o145p06
int16_t Player_N_Known_Spells(int16_t player_idx);

// WZD o145p07
void AI_Compute_Target_Values(int16_t player_idx);

// WZD o145p08
void Build_Hostile_Opponent_List(int16_t player_idx);

// WZD o145p09
int16_t AI_Weakest_Own_Landmass(int16_t * landmass_idx, int16_t * wp);

// WZD o145p10
int16_t N_Units_At_Square(int16_t wx, int16_t wy, int16_t wp);

// WZD o145p11
void AI_Update_Gold_And_Mana_Reserves(int16_t player_idx);

// WZD o145p12
void AI_Update_Gold_Income_And_Food_Income(int16_t player_idx);

// WZD o145p13
void Assign_NPC_Farmers(void);

// WZD o145p14
void AI_Kill_Excess_Settlers_And_Engineers(int16_t player_idx);

// WZD o145p15
void AI_Kill_Units_In_Stasis(void);

// WZD o145p16
void Map_Landmass_Data(void);

// WZD o145p17
void Build_Land_Linked_List(void);

// WZD o145p18
void Build_Dock_Linked_List(void);



#ifdef __cplusplus
}
#endif

#endif  /* AIDUDES_H */
