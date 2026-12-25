/*
    WIZARDS.EXE
        seg014
        seg015
        seg016

MoO2:
Module: init
Module: graphcis
Module: regions
Module: shear
*/
#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



// WZD dseg:76DA                                                 BEGIN : ovr014
// WZD dseg:76DA                                                 BEGIN : graphics

// WZD dseg:76DA
extern int16_t screen_window_x1;
// WZD dseg:76DC
extern int16_t screen_window_y1;
// WZD dseg:76DE
extern int16_t screen_window_x2;
// WZD dseg:76E0
extern int16_t screen_window_y2;

// WZD dseg:76E0                                                 END : graphics
// WZD dseg:76E2                                                 � Init ?





// WZD s014p01
/*  Init.C */  // void Init_Drivers(int input_type, char * font_file);

// WZD s014p02
/* Init.C */  // void Init_Drivers_No_Video(int input_type, int midi_driver, int sound_channels, char * font_file)

// WZD s014p03
// Load_Font_File()

// WZD s014p04
void Set_Window(int16_t x1, int16_t y1, int16_t x2, int16_t y2);

// WZD s014p05
void Reset_Window(void);

// WZD s014p06
void Clipped_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color);

// WZD s014p07
void Clipped_Dot(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color);

// WZD s014p08
void Clipped_Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color);

// WZD s014p09
void Clipped_Multi_Colored_Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t colortbl[], int colornum, int colorpos);

// WZD s014p10
void Clip_Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t Patterned, uint8_t color, uint8_t colortbl[], int16_t colornum, int16_t colorpos);

// WZD s014p11
void Shaded_Box(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t color1, int16_t color2);

// WZD s014p12
void Box(int16_t x, int16_t y, int16_t width, int16_t height, int16_t color);

// WZD s014p13
void Clipped_Box(int16_t x, int16_t y, int16_t width, int16_t height, int16_t color);

// WZD s014p14
void Double_Shaded_Box(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t color1, int16_t color2, int16_t color3, int16_t color4);

// WZD s014p15
void Gradient_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t fill_type, int16_t remap_block, int16_t Slope, int16_t Scale, int16_t Seed);

// WZD s014p16
void Dos_Print_String(char * string);



/*
    WIZARDS.EXE
    seg015
*/

// WZD s015p01
void Set_Video_Mode(void);



/*
    WIZARDS.EXE
    seg016
*/

// WZD s016p01
void Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color);

// WZD s016p02
void Dot(int16_t x, int16_t y, uint8_t color);

// WZD s016p03
void Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color);

// WZD s016p04
void Multi_Colored_Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t colortbl[], int16_t colornum, int16_t colorpos);

// WZD s016p05
void Create_Gradient_Colors(intptr_t color_array, int16_t color_count);

// WZD s016p06
void Diagonal_Gradient_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, intptr_t color_array, int16_t color_count, int16_t ripple_count, int16_t seed);

// WZD s016p07
uint16_t Next_Noise_Seed(uint16_t seed);

// WZD s016p08
void Tint_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t remap_block);

// WZD s016p09
void Gray_Scale_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t color_start);

// WZD s016p10
void Horizontal_Gradient_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, intptr_t color_array, int16_t color_count, int16_t ripple_count, int16_t seed);

// WZD s016p11
void Noise_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t color1, int16_t color2, int16_t ripple_count, int16_t seed);



#ifdef __cplusplus
}
#endif

#endif  /* GRAPHICS_H */
