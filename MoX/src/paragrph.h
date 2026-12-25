/*
    WIZARDS.EXE
        seg019

    MoO2
        paragrph
*/

#ifndef PARAGRPH_H
#define PARAGRPH_H

#include "MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WIZARDS.EXE  seg019
*/

// WZD s019p01
void Print_Paragraph(int16_t x, int16_t y, int16_t max_width, char * string, int16_t print_type);

// WZD s019p02
void Clipped_Print_Paragraph(int16_t x, int16_t y, int16_t width, char * string, int16_t align);

// WZD s019p03
void Add_Paragraph_Fields(int16_t x, int16_t y, int16_t width, char * string, int16_t align, int16_t * variable, char * hotkey, int16_t help);

// WZD s019p04
void Mark_Paragraph(int16_t x, int16_t y, int16_t text_width, char * text_string);

// WZD s019p05
int16_t Get_Paragraph_Max_Height(int16_t max_width, char * string);

// WZD s019p06
int16_t Get_Paragraph_Max_Width(int16_t max_width, char * string, int16_t print_type);

// WZD s019p07
void Reset_Paragraph_Exclusions(void);

// WZD s019p08
void Set_Paragraph_Exclusion_Area(int16_t x1, int16_t y1, int16_t x2, int16_t y2);

// WZD s019p09
void Set_Paragraph_Exclusion_Picture(int16_t x1, int16_t y1, SAMB_ptr picture);

// WZD s019p10
void Remove_Paragraph_Marks(char * string);

// WZD s019p11
// Get_Font_Height()

// WZD s019p12
int16_t Get_Font_Max_Width(void);

// WZD s019p13
void Print_Paragraph_To_Bitmap(int16_t x, int16_t y, int16_t max_width, char * string, int16_t print_type, SAMB_ptr bitmap);

// WZD s019p14
void Allocate_Paragraph_Lines(void);



#ifdef __cplusplus
}
#endif

#endif  /* PARAGRPH_H */
