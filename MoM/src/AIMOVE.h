/*
    AI - Move

    WIZARDS.EXE
        ovr158
        ovr162
*/

#ifndef AIMOVE_H
#define AIMOVE_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr158
*/

// WZD o158p01
void AI_Set_Unit_Orders(int16_t player_idx);

// WZD o158p02
void AI_Stage_Expedition_Forces(int16_t landmass_idx, int16_t wp, int16_t player_idx);

// WZD o158p03
void AI_Garrison_Sites(int16_t player_idx, int16_t wp, int16_t landmass_idx);

// WZD o158p04
void AI_Move_Ocean_Stacks_To_War(int16_t player_idx, int16_t wp);

// WZD o158p05
void Move_Transports(int16_t player_idx, int16_t wp);

// WZD o158p06
void AI_Target_Or_Deploy_Roamers(int16_t landmass_idx, int16_t wp, int16_t player_idx);

// WZD o158p07
void AI_Relocate_Roamers(int16_t landmass_idx, int16_t wp, int16_t player_idx);

// WZD o158p08
void AI_Move_To_War_Landmass(int16_t player_idx, int16_t wp);

// WZD o158p09
void AI_Set_Up_Ferry(int16_t stack_idx, int16_t landmass_idx, int16_t wp, int16_t stage_wx, int16_t stage_wy, int16_t stage_count_slot_count, int16_t player_idx);

// WZD o158p10
void AI_Build_Target_List(int16_t player_idx, int16_t landmass_idx, int16_t wp);

// WZD o158p11
void AI_Add_Target(int16_t wx, int16_t wy, int16_t strength, int16_t value);

// WZD o158p12
int16_t AI_Assign_Stack_Target(int16_t stack_wx, int16_t stack_wy, int16_t * target_wx, int16_t * target_wy, int16_t unit_list_idx, int16_t niu_list_unit_idx);

// WZD o158p13
void AI_Init_Stack_Orders(int16_t player_idx, int16_t landmass_idx, int16_t wp);

// WZD o158p14
int16_t AI_Find_Nearest_Hostile_Stack(int16_t stack_idx, int16_t landmass_idx, int16_t * target_wx, int16_t * target_wy, int16_t wp);

// WZD o158p15
void Find_Opportunity_Attack(int16_t wp, int16_t player_idx);

// WZD o158p16
void AI_Disband_To_Balance_Budget(int16_t player_idx);

// WZD o158p17
void AI_Shift_Off_Home_Plane(int16_t player_idx);

// WZD o158p18
void AI_Move_Out_Boats(void);

// WZD o158p19
void AI_Move_Out_Nonmilitary_Units(int16_t wp);

// WZD o158p20
void AI_Survey_Expedition_Forces(void);

// WZD o158p21
void AI_Survey_Expedition_Stack(int16_t stack_idx, int16_t unit_count, int16_t excess_count);

// WZD o158p22
void AI_Do_Meld(int16_t player_idx);

// WZD o158p23
void AI_Do_Settle(int16_t player_idx, int16_t landmass_idx);

// WZD o158p24
void AI_Do_Purify(int16_t landmass_idx, int16_t wp);

// WZD o158p25
void AI_Do_Road_Build(int16_t landmass_idx);

// WZD o158p26
void AI_Order_Attack_Or_Goto(int16_t unit_idx, int16_t target_wx, int16_t target_wy, int16_t itr_stacks1, int16_t itr_stacks2);

// WZD o158p27
void AI_Order_Settle(int16_t unit_idx, int16_t unit_list_idx, int16_t list_unit_idx);

// WZD o158p28
void AI_Order_Road_Build(int16_t unit_idx, int16_t wx, int16_t wy, int16_t unit_list_idx, int16_t list_unit_idx);

// WZD o158p29
void AI_Order_Ferry(int16_t unit_idx, int16_t unit_list_idx, int16_t list_unit_idx);

// WZD o158p30
void AI_Order_Meld(int16_t unit_idx, int16_t unit_list_idx, int16_t list_unit_idx);

// WZD o158p31
void AI_Order_Purify(int16_t unit_idx, int16_t unit_list_idx, int16_t list_unit_idx);

// WZD o158p32
int16_t Map_Square_Area_Has_Opponent(int16_t wx, int16_t wy, int16_t wp, int16_t radius, int16_t player_idx);

// WZD o158p33
int16_t AI_Enemy_Unit_In_Range(int16_t wx, int16_t wy, int16_t wp, int16_t radius, int16_t player_idx, int16_t landmass_idx);

// WZD o158p34
int16_t AI_Find_Tower_To_Settle_Elsewhere(int16_t player_idx, int16_t unit_idx, int16_t * tower_wx, int16_t * tower_wy, int16_t wp);

// WZD o158p35
void AI_Reorder_Settle_Elsewhere(int16_t unit_idx, int16_t wx, int16_t wy, int16_t wp, int16_t player_idx, int16_t unit_list_idx, int16_t list_unit_idx);

// WZD o158p36
void AI_Add_Ferry_Location(int16_t wx, int16_t wy, int16_t wp);

// WZD o158p37
int16_t AI_Tower_Target_Worthwhile(int16_t player_idx, int16_t wx, int16_t wy, int16_t wp);

// WZD o158p38
void AI_Reevaluate_Continent(int16_t player_idx, int16_t landmass_idx, int16_t wp);



/*
    WIZARDS.EXE  ovr162
*/

// WZD o162p01
void AI_Stack_Set_Settle(int16_t stack_idx);

// WZD o162p02
void AI_Stack_Set_Purify(int16_t stack_idx);

// WZD o162p03
void AI_Stack_Set_Ferry(int16_t stack_idx);

// WZD o162p04
void AI_Stack_Set_Meld(int16_t stack_idx);

// WZD o162p05
void AI_Stack_Set_Patrol(int16_t stack_idx);

// WZD o162p06
void AI_Stack_Set_Plane_Shift(int16_t stack_idx);

// WZD o162p07
void AI_Stack_Set_Settlers_Goto(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy, int16_t limit_1, int16_t limit_2);

// WZD o162p08
void AI_Stack_Set_Goto_Limited(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy, int16_t limit_1, int16_t limit_2);

// WZD o162p09
void AI_Stack_Set_Fliers_Goto(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy);

// WZD o162p10
void AI_Stack_Set_Third_Goto(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy);

// WZD o162p11
void AI_Stack_Set_Military_Goto(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy, int16_t goto_limit);

// WZD o162p12
void AI_Stack_Set_Destination(int16_t stack_idx, int16_t wx, int16_t wy, int16_t player_idx);

// WZD o162p13
void AI_Stack_Set_Engineers_Goto(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy);

// WZD o162p14
void AI_Stack_Set_Non_Transports_Goto(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy);

// WZD o162p15
void AI_Stack_Set_Goto_Fill(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy);

// WZD o162p16
void AI_Stack_Set_Melders_Goto(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy);

// WZD o162p17
void AI_Stack_Set_Build_Road(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy);

// WZD o162p18
void AI_Stack_Set_Non_Settlers_Goto(int16_t stack_idx, int16_t dst_wx, int16_t dst_wy, int16_t goto_limit);

// WZD o162p19
void AI_Stack_Set_Boats_Goto(int16_t ai_stack_idx, int16_t wx, int16_t wy);

// WZD o162p20
int16_t Nearest_Human_Unit_Distance(int16_t wx, int16_t wy, int16_t wp);

// WZD o162p21
void Nearest_Ferry_Square(int16_t wx, int16_t wy, int16_t wp, int16_t * target_wx, int16_t * target_wy);

// WZD o162p22
int16_t Nearest_Landmass_Square(int16_t wx, int16_t wy, int16_t wp, int16_t landmass_idx, int16_t * target_wx, int16_t * target_wy);

// WZD o162p23
int16_t Adjacent_Land_Square(int16_t wx, int16_t wy, int16_t wp, int16_t * target_wx, int16_t * target_wy);

// WZD o162p24
int16_t Nearest_Unclaimed_Landmass_Square(int16_t player_idx, int16_t wx, int16_t wy, int16_t wp, int16_t * target_wx, int16_t * target_wy);

// WZD o162p25
int16_t Square_Defender_Strength(int16_t player_idx, int16_t wx, int16_t wy, int16_t wp);

// WZD o162p26
int16_t Landmass_Has_Enemy_Stack(int16_t landmass_idx);

// WZD o162p27
int16_t AI_Meld_Target_City(int16_t player_idx, int16_t * city_idx);

// WZD o162p28
int16_t City_Landmass_Has_Free_Node(int16_t player_idx, int16_t city_idx);

// WZD o162p29
int16_t Adjacent_Unclaimed_Land_Square(int16_t stack_idx, int16_t unused_arg, int16_t wx, int16_t wy, int16_t wp, int16_t * target_wx, int16_t * target_wy);

// WZD o162p30
int16_t N_AI_Stack_Units(int16_t stack_idx);

// WZD o162p31
int16_t N_Units_Around_Square(int16_t wx, int16_t wy, int16_t wp);

// WZD o162p32
int16_t Adjacent_Free_Square(int16_t wx, int16_t wy, int16_t wp, int16_t * RetX, int16_t * RetY);

// WZD o162p33
int16_t Make_Monster_List(int16_t budget, int16_t lair_race, int16_t * unit_list);

// WZD o162p34
int16_t AI_Stack_Can_Mobilize(int16_t stack_idx, int16_t wx, int16_t wy, int16_t wp);

// WZD o162p35
void AI_Evaluate_Continents(int16_t player_idx);

// WZD o162p36
void Build_AI_Evaluation_Map(int16_t player_idx);

// WZD o162p37
void AI_Choose_War_Landmass(int16_t player_idx);


// WZD o162p38
void Player_Clear_All_Unit_Orders(int16_t player_idx);



#ifdef __cplusplus
}
#endif

#endif  /* AIMOVE_H */
