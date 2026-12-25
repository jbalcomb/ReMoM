/*
    Armies Screen

    WIZARDS.EXE
        ovr066
    
    MoO2:
        Module: ¿ Fleet Screen ?
*/

#ifndef ARMYLIST_H
#define ARMYLIST_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



// shared with 'Item Screen'
extern SAMB_ptr hero_portraits_seg[6];



/*
    WIZARDS.EXE  ovr066
*/

// WZD o066p01
void Army_List_Screen(void);

// WZD o066p02
void Draw_Army_List_Screen(void);

// WZD o066p03
void Add_Army_List_Fields(void);

// WZD o066p04
void Get_Army_List_Figure_XY(int16_t armylist_idx, int16_t * x1, int16_t * y1, int16_t * x2, int16_t * y2);

// WZD o066p05
void Draw_Army_List_Reduced_Map(void);

// WZD o066p06
int16_t Goto_Army_List_Unit(int16_t armylist_hero_portrait_unit_idx);

// WZD o066p07
void Build_Army_List(void);

// WZD o066p08
void Update_Army_List(void);

// WZD o066p09
void Set_Army_List_Count(void);

// WZD o066p10
void Load_Army_List_Screen(void);

// WZD o066p11
void Print_Hyphenated_Paragraph(int16_t x, int16_t y, int16_t max_width, int16_t line_height, int16_t print_type, char * string);

// WZD o066p12
void Get_Army_List_Hero_XY(int16_t hero_portrait_num, int16_t * x1, int16_t * y1, int16_t * x2, int16_t * y2);




#ifdef __cplusplus
}
#endif

#endif  /* ARMYLIST_H */
