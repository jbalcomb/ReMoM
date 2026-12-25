/*
    WIZARDS.EXE
        seg024

MoO2
    Module: capture
    Module: fields

*/
#ifndef CAPTURE_H
#define CAPTURE_H

#include "MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



/*
    WZD  seg024
*/

// WZD s024p01
void F11_Key(void);

// WZD s024p02
void Screen_Flic_Capture(void);

// WZD s024p03
// static void Get_Palette_Block(int dac_block, uint8_t *buffer);

// WZD s024p04
// static void Get_Screen_Row(int line, char *scanline_buffer);

// WZD s024p05
void Release_Version(void);

// WZD s024p06
int Check_Release_Version(void);

// WZD s024p07
void Screen_Bitmap_Capture(int16_t x1, int16_t y1, int16_t x2, int16_t y2, byte_ptr pict_seg);

// WZD s024p08
void Capture_Screen_Block(byte_ptr frame_data, int16_t x1, int16_t y1, int16_t x2, int16_t y2);



#ifdef __cplusplus
}
#endif

#endif /* CAPTURE_H */
