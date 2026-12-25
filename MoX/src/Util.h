/*
    WIZARDS.EXE
    seg022

    MoO2:
        ...
        Module: random
        ...
        Module: struct
        ...
*/

#ifndef MOX_UTIL_H
#define MOX_UTIL_H

#include "MOX_TYPE.h"



// WZD dseg:784A
extern uint16_t bit_field_test_bits[];



#ifdef __cplusplus
extern "C" {
#endif
    /* C and Asm Function Prototypes */



/*
    WZD seg022
*/


// WZD s022p01
void Beep(void);

// WZD s022p02
int16_t Wait_For_Key(void);

// WZD s022p03
void Wait_30_Ticks(void);

// WZD s022p04
void Cls_Both(void);

// WZD s022p05
// random.c  Set_Random_Seed()

// WZD s022p06
// random.c  Get_Random_Seed()

// WZD s022p07
// random.c  Randomize()

// WZD s022p08
// random.c  Random()

// WZD s022p09
void String_To_Upper(char * string);

// WZD s022p10
void String_To_Lower(char * string);

// WZD s022p11
void Copy_Structure(uint8_t * dst, uint8_t * src, int16_t count);

// WZD s022p12
void Copy_Memory_Less_Than_Near(uint8_t * dst, uint8_t * src, int16_t count);

// WZD s022p13
void Clear_Structure(uint8_t * dst, int16_t count);

// WZD s022p14
void Set_Structure(uint8_t * dst, int16_t count, int16_t value);

// WZD s022p15
void Delete_Structure_Near(int16_t record_index, uint8_t * records, int16_t record_size, int16_t record_count);

// WZD s022p16
void Delete_Structure(int16_t record_index, uint8_t * records, int16_t record_size, int16_t record_count);

// WZD s022p17
void Copy_Memory_Less_Than(int8_t * dst, int8_t * src, int16_t n);

// WZD s022p18
void Clear_Memory(int8_t * s, int32_t n);

// WZD s022p19
void Set_Memory(int8_t * s, int32_t n, int16_t c);

// WZD s022p20
void Swap_Short(int16_t * word1, int16_t * word2);

// WZD s022p21
void Swap_Char(uint8_t * src, uint8_t * dst, int16_t count);

// WZD s022p22
void Copy_Memory(uint8_t * dst, uint8_t * src, uint16_t count);

// WZD s022p23
int16_t Test_Bit_Field(int16_t bit_idx, uint8_t * bit_field);

// WZD s022p24
void Set_Bit_Field(int16_t bit_idx, uint8_t * bit_field);

// WZD s022p25
void Clear_Bit_Field(int16_t bit_idx, uint8_t * bit_field);

// WZD s022p26
int16_t Test_Bit_Field_Near(int16_t bit_idx, char * bit_field);

// WZD s022p27
void Set_Bit_Field_Near(int bit_idx, char * bit_field);

// WZD s022p28
void Toggle_Bit_Field_Near(int16_t bit_idx, char * bit_field);

// WZD s022p29
void Set_Choice_Box_Style(int B_Color, int UU, int Font, int F_Color);

// WZD s022p30
int Choice_Box(char * Q_ptr, char * A1_ptr, char * A2_ptr, char * A3_ptr, int default_val, int v1, int v2, int v3);

// WZD s022p31
void Zoom_Fade(int16_t x_start, int16_t y_start, int16_t counter, SAMB_ptr picture);

// WZD s022p32
void Full_Screen_Capture(byte_ptr picture_data);



#ifdef __cplusplus
}
#endif

#endif  /* MOX_UTIL_H */
