/*
    WIZARDS.EXE
        ovr059
*/

#ifndef WZD_O059_H
#define WZD_O059_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr059
*/

// WZD o059p01
int16_t Player_Fortress_City(int16_t player_idx);

// WZD o059p02
int16_t Player_Summon_City(int16_t player_idx);

// WZD o059p03
void Army_At_City(int16_t city_idx, int16_t * troop_count, int16_t troops[]);

// WZD o059p04
void Player_Army_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx, int16_t * troop_count, int16_t troops[]);

// WZD o059p05
void Enemy_Army_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx, int16_t * troop_count, int16_t troops[]);

// WZD o059p06
void Army_At_Square_2(int16_t wx, int16_t wy, int16_t wp, int16_t * troop_count, int16_t troops[]);

// WZD o059p07
void Army_At_Square_3(int16_t wx, int16_t wy, int16_t wp, int16_t * troop_count, int16_t troops[]);

// WZD o059p08
void Army_At_Square_4(int16_t wx, int16_t wy, int16_t wp, int16_t * troop_count, int16_t troops[]);

// WZD o059p09
int16_t Check_For_Settle_Button(int16_t troop_count, int16_t troops[]);

// WZD o059p10
void o059p10_empty_function(void);

// WZD o059p11
void o059p11_empty_function(void);

// WZD o059p12
int16_t Get_Map_Square_Magic_Node(int16_t wx, int16_t wy, int16_t wp);

// WZD o059p13
void Set_Stack_In_Tower(int16_t troop_count, int16_t troops[], int16_t map_p);

// WZD o059p14
void Update_Units_In_Towers(void);

// WZD o059p15
void Dismiss_Unit(int16_t unit_idx);

// WZD o059p16
void Reveal_Whole_Map(void);

// WZD o059p17
void o059p17_empty_function(void);

// WZD o059p18
void Set_Square_Explored_Flags_Range(int16_t wx, int16_t wy, int16_t wp, int16_t scout_range);

// WZD o059p19
void Do_Plane_Button(int16_t player_idx, int16_t * map_x, int16_t * map_y, int16_t * map_plane);

// WZD o059p20
int16_t Stack_Can_Shift_Plane(int16_t unit_idx, int16_t map_plane);



#ifdef __cplusplus
}
#endif



#endif /* WZD_O059_H */
