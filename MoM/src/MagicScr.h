/*
    Magic Screen
    Mirrow Screen
    
    WIZARDS.EXE
        ovr073
        ovr074
    
    MoO2:
        Module: ¿  ?
*/

#ifndef MAGICSCR_H
#define MAGICSCR_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr073
*/

// WZD o073p01
void Magic_Screen(void);

// WZD o073p02
void Draw_Magic_Screen(void);

// WZD o073p03
void Add_Magic_Screen_Fields(void);

// WZD o073p04
void Build_Overland_Enchantment_List(void);

// WZD o073p05
void Load_Magic_Screen(void);

// WZD o073p06
void Alchemy_Popup(int16_t start_x, int16_t y_start);

// WZD o073p07
void Draw_Alchemy_Popup(void);

// WZD o073p08
void Add_Alchemy_Popup_Fields(void);



#ifdef __cplusplus
}
#endif

#endif  /* MAGICSCR_H */
