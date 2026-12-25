/*
    Cityscape  (City Screen)

    WIZARDS.EXE
        ovr144
*/
#ifndef CITYSCAP_H
#define CITYSCAP_H

#include "../../MoX/src/MOX_TYPE.h"



#define NUM_CITYSCAPE_ROWS         15
#define NUM_CITYSCAPE_COLS         23
#define SZ_CITYSCAPE_ROW           23  // 46 B, 23 int16_t



// WZD dseg:CA7E
extern SAMB_ptr cityscape_roads_vertical_mask_seg;
// WZD dseg:CA80
extern SAMB_ptr cityscape_roads_horizontal_mask_seg;



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  ovr144
*/


// WZD o144p01
void Reset_Cityscape_Build_Anim(void);

// WZD o144p02
void Cityscape_Window(int16_t city_idx, int16_t xstart, int16_t ystart, int16_t bldg_idx_1, int16_t bldg_idx_2);

// WZD o144p03
void Draw_Cityscape_Roads(int16_t xstart, int16_t ystart);

// WZD o144p04
void Mask_Out_Cityscape_Roads(SAMB_ptr picture);

// WZD o144p05
void Mask_Out_Street_Segment(int16_t x, int16_t y, SAMB_ptr cityscape_pict_seg);

// WZD o144p06
void Mask_Out_Street_Intersection(int16_t x, int16_t y, SAMB_ptr cityscape_pict_seg);

// WZD o144p07
void Mask_Out_Cross_Street_Segment(int16_t x, int16_t y, SAMB_ptr cityscape_pict_seg);

// WZD o144p08
void Draw_Cityscape_Buildings(int16_t city_idx, int16_t x_start, int16_t y_start, int16_t bldg_idx);

// WZD o144p09
void Make_Bldg_Array_For_City(int16_t city_idx, int16_t bldg_idx);

// WZD o144p10
void Draw_Cityscape_Foreground(int16_t city_idx, int16_t xstart, int16_t ystart);

// WZD o144p11
void Draw_Cityscape_Background(int16_t city_idx, int16_t xstart, int16_t ystart, int16_t city_wx, int16_t city_wy, int16_t city_wp);

// WZD o144p12
void Add_Cityscape_Bldg_Field(int16_t x, int16_t y, int16_t bldg_idx, int16_t type);

// WZD o144p13
void Outpost_Cityscape(int16_t city_idx, int16_t x_start, int16_t y_start);

// WZD o144p14
void Draw_Outpost_Cityscape(int16_t city_idx, int16_t x_start, int16_t y_start);



#ifdef __cplusplus
}
#endif



#endif /* CITYSCAP_H */
