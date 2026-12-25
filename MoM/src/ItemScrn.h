/*
    Item Screen

    WIZARDS.EXE
        ovr075
    
*/

#ifndef ITEMSCRN_H
#define ITEMSCRN_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



// WZD dseg:C25E                                                 BEGIN:  ovr075

// WZD dseg:C25E
extern SAMB_ptr m_item_icon_workarea;

// WZD dseg:C270
extern int16_t item_pool_item_idx;



/*
    WIZARDS.EXE  ovr075
*/

// WZD o075p01
void Item_Screen(void);

// WZD o075p02
void Redraw_Item_Screen(void);

// WZD o075p03
void Draw_Item_Screen(void);

// WZD o075p04
void Load_Item_Screen(void);

// WZD o075p05
int16_t Hero_Slots_At_Same_Square(int16_t item_slot_idx, int16_t hero_idx);

// WZD o075p06
void Draw_Item_With_Name(int16_t x, int16_t y, int16_t item_idx);

// WZD o075p07
void Destroy_Item(void);

// WZD o075p08
void Move_Item(int16_t hero_slot_idx, int16_t item_slot_idx);

// WZD o075p09
void Add_Item_Screen_Fields(void);

// WZD o075p10
void Process_Item_Pool(int16_t item_count, int16_t item_list[]);

// WZD o075p11
void Item_Window_Picture_Coords(int16_t hero_idx, int16_t * x1, int16_t * y1, int16_t * x2, int16_t * y2);

// WZD o075p12
int16_t Hero_Can_Remove_Item(int16_t hero_slot_idx, int16_t item_idx);



#ifdef __cplusplus
}
#endif


#endif  /* ITEMSCRN_H */
