/*
    WIZARDS.EXE
        ovr100

    Moo2
        Module: COLONIZE

*/

#ifndef SETTLE_H
#define SETTLE_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE ovr100
*/

// WZD o100p01
void Do_AI_Unit_Orders(int16_t player_idx);

// WZD o100p02
void Do_AI_Stack_Meld(int16_t unit_idx);

// WZD o100p03
void Do_AI_Stack_Settle(int16_t unit_idx);

// WZD o100p04
int16_t Settle_Active_Stack(void);

// WZD o100p05
int16_t Settle_Stack(int16_t troop_count, int16_t troops[]);

// WZD o100p06
int16_t Do_AI_Stack_Move(int16_t unit_idx);

// WZD o100p07
int16_t Find_Nearby_Open_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx, int16_t * found_wx, int16_t * found_wy);

// WZD o100p08
int16_t Stack_Space_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx);

// WZD o100p09
void Evict_Unit(int16_t unit_idx);

// WZD o100p10
int16_t Unit_Space_At_Square(int16_t wx, int16_t wy, int16_t wp, int16_t player_idx, int16_t unit_idx);

// WZD o100p11
void Do_AI_Stack_Ferry(int16_t unit_idx);

// WZD o100p12
void Do_AI_Stack_Road(int16_t unit_idx);

// WZD o100p13
int16_t Stack_Can_Plane_Shift(int16_t wx, int16_t wy, int16_t wp);



#ifdef __cplusplus
}
#endif

#endif  /* SETTLE_H */
