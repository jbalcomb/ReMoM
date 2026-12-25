/*
    Spell Casting Screen

    WIZARDS.EXE
        ovr070
*/
#ifndef SCASTSCR_H
#define SCASTSCR_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr070

*/

// WZD o070p01
int16_t Spell_Casting_Screen(int16_t spell_target_type, int16_t * wx, int16_t * wy, int16_t * wp, int16_t * target_wx, int16_t * target_wy, char * spell_name);

// WZD o070p02
void Add_Spell_Casting_Fields(void);

// WZD o070p03
void Draw_Spell_Casting_Screen(void);

// WZD o070p04
int16_t Get_Square_Draw_Coords(int16_t map_wx, int16_t map_wy, int16_t * unit_wx, int16_t * unit_wy);

// WZD o070p05
void Allocate_Spell_Casting_Screen(void);

// WZD o070p06
void Build_Select_Target_String(int16_t spell_target_type, char * spell_name);

// WZD o070p07
void Move_Map_Square_Off_Window_Edge(int16_t * new_mx, int16_t * new_my, int16_t old_mx, int16_t old_my);

// WZD o070p08
void Clear_Spell_Target(void);

// WZD o070p09
void Set_Spell_Target_Group(int16_t wx);

// WZD o070p10
void Set_Spell_Target_City(int16_t wx);

// WZD o070p11
void Set_Spell_Target_Enemy_Group(int16_t wx);

// WZD o070p12
void Set_Spell_Target_Node(int16_t wx);

// WZD o070p13
int16_t Map_Square_Is_Targetable(int16_t mx, int16_t my);

// WZD o070p14
void Assign_Spell_Casting_Mouse_Images(void);

// WZD o070p15
void Draw_Spell_Casting_Panel(void);



#ifdef __cplusplus
}
#endif

#endif  /* SCASTSCR_H */
