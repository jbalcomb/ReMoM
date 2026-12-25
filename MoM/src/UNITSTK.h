/*
    WIZARDS.EXE
        ovr061
*/

#ifndef UNITSTK_H
#define UNITSTK_H

#include "../../MoX/src/MOX_TYPE.h"

#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr061
*/

// WZD o061p01
void Update_Stack_Selection(int16_t stack_idx);

// WZD o061p02
int16_t Move_Stack(int16_t move_x, int16_t move_y, int16_t player_idx, int16_t * map_x, int16_t * map_y, int16_t * map_p);

// WZD o061p03
int16_t Make_Stack_Move_To(int16_t player_idx, int16_t unit_idx, int16_t destination_world_x, int16_t destination_world_y, int16_t * map_x, int16_t * map_y, int16_t map_p);

// WZD o061p04
void Next_Idle_Stack(int16_t player_idx, int16_t * map_x, int16_t * map_y, int16_t * map_p);

// WZD o061p05
int16_t Find_Nearest_Ready_Unit(int16_t player_idx, int16_t * map_plane);

// WZD o061p06
void Set_Special_Action_Flag(void);

// WZD o061p07
void Build_Active_Stack(int16_t * unit_array_count, int16_t unit_array[]);

// WZD o061p08
void Build_Moveable_Stack(int16_t * unit_count, int16_t unit_array[]);

// WZD o061p09
void Build_Goto_Stack(int16_t * troop_count, int16_t troops[], int16_t dst_wx, int16_t dst_wy, int16_t player_idx, int16_t unit_idx);

// WZD o061p10
int16_t Check_For_Road_Button(int16_t troop_count, int16_t troops[]);

// WZD o061p11
int16_t Check_For_Purify_Button(int16_t troop_count, int16_t troops[]);

// WZD o061p12
int16_t Check_For_Meld_Button(int16_t troop_count, int16_t troops[]);

// WZD o061p13
void Meld_Active_Stack(void);

// WZD o061p14
void Meld_Army_With_Node(int16_t troop_count, int16_t troops[]);

// WZD o061p15
void Update_Purify_Progress(void);

// WZD o061p16
int16_t Player_Has_Idle_Units(void);



#ifdef __cplusplus
}
#endif

#endif  /* UNITSTK_H */
