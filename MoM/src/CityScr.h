/*
    City Screen

    WIZARDS.EXE
        ovr054

*/

#ifndef CITYSCR_H
#define CITYSCR_H

#include "../../MoX/src/MOX_TYPE.h"



// WZD dseg:9936
extern SAMB_ptr city_background_seg;                  // BACKGRND.LBX, 6

// WZD dseg:9938
extern SAMB_ptr city_block_out_seg;                  // BACKGRND.LBX, 

// WZD dseg:993A
extern SAMB_ptr city_full_resource_seg;                  // BACKGRND.LBX, 

// WZD dseg:993C
extern SAMB_ptr city_reqd_resource_seg;                  // BACKGRND.LBX, 

// WZD dseg:993E
extern SAMB_ptr city_lock_buy_button_seg;                  // BACKGRND.LBX, 

// WZD dseg:9940
extern SAMB_ptr city_ok_button_seg;                  // BACKGRND.LBX, 

// WZD dseg:9942
extern SAMB_ptr city_buy_button_seg;                  // BACKGRND.LBX, 

// WZD dseg:9944
extern SAMB_ptr city_change_button_seg;                  // BACKGRND.LBX, 



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr054
*/

// WZD o054p01
void City_Screen(void);

// WZD o054p02
void Draw_City_Screen(void);

// WZD o054p03
void Draw_City_Screen2(void);

// WZD o054p04
void Add_City_Screen_Fields(void);

// WZD o054p05
void Add_Cityscape_Fields(void);

// WZD o054p06
void Add_City_Production_Window_Fields(void);

// WZD o054p07
void Draw_City_Screen_Buttons(void);

// WZD o054p08
void City_Built_Building_Message(int16_t x, int16_t y, int16_t city_idx, int16_t bldg_idx);

// WZD o054p09
void Change_Home_City_Name_Popup(int16_t city_idx);

// WZD o054p10
void Draw_Change_Home_City_Name_Popup(void);

// WZD o054p11
void Build_Required_Buildings_List(int16_t city_idx);

// WZD o054p12
void Draw_City_Garrison_Window(void);

// WZD o054p13
void Load_City_Screen(void);

// WZD o054p14
void Allocate_City_Screen_Block(void);

// WZD o054p15
void Draw_Building_Picture_To_Bitmap(int16_t city_idx, int16_t bldg_idx, int16_t * x1, int16_t * y1, int16_t * width, int16_t * height, SAMB_ptr bitmap);

// WZD o054p16
int16_t City_Can_Buy_Product(void);

// WZD o054p17
void Draw_City_Screen_Map(void);



#ifdef __cplusplus
}
#endif



#endif /* CITYSCR_H */
