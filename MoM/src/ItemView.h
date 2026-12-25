/*
    Item View

    WIZARDS.EXE
        ovr082
*/

#ifndef ITEMVIEW_H
#define ITEMVIEW_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr082
*/

// WZD o082p01
void Item_View_Popup(int16_t item_idx, int16_t start_x, int16_t start_y);

// WZD o082p02
void Draw_Item_View_Popup(void);

// WZD o082p03
void Prepare_Item_View(int16_t item_idx, SAMB_ptr item_bitmap_seg, SAMB_ptr item_icon_pict_seg);

// WZD o082p04
void Item_Pool_Popup(void);

// WZD o082p05
void Draw_Item_Pool_Popup(void);

// WZD o082p06
void Draw_Item_Icon_With_Enchantment_Outline(int16_t item_idx, SAMB_ptr item_icon_pict_seg);

// WZD o082p07
void Cycle_Item_Enchantment_Animation(void);



#ifdef __cplusplus
}
#endif


#endif  /* ITEMVIEW_H */
