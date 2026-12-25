/**
 * @file Util.c
 * @brief Utility functions for memory manipulation, string handling, bit operations, and screen effects.
 *
 * This module provides a collection of low-level utility functions used throughout the game engine,
 * organized into several categories:
 *
 * **Keyboard and Timing (no callers):**
 * - Beep() - PC speaker beep through the BIOS
 * - Wait_For_Key() - Wait for a key through the BIOS
 * - Wait_30_Ticks() - Wait 30 ticks
 *
 * **Screen Operations:**
 * - Cls_Both() - Clear both display and draw frames
 * - Zoom_Fade() - Animated grow-out effect with page flipping
 * - Full_Screen_Capture() - Copy current video page data
 *
 * **String Operations:**
 * - String_To_Upper() - Convert string to uppercase
 * - String_To_Lower() - Convert string to lowercase
 *
 * **Memory Operations:**
 * - Copy_Structure() - Copy count bytes
 * - Copy_Memory_Less_Than_Near() / Copy_Memory_Less_Than() - Keep the smaller of each dst and src byte (unsigned) in dst
 * - Clear_Memory() - Zero-fill memory region
 * - Set_Memory() - Fill memory region with value
 * - Copy_Memory() - Copy count bytes, a word at a time when count is even
 * - Swap_Short() - Swap two 16-bit values
 * - Swap_Char() - Exchange count bytes between two addresses
 *
 * **Structure Operations:**
 * - Clear_Structure() - Zero count bytes
 * - Set_Structure() - Fill count bytes with a value
 * - Delete_Structure_Near() - Delete a record from a structure array: shift the later records down and zero the last one
 * - Delete_Structure() - Delete a record from a structure array: shift the later records down (the last one is left as it was)
 *
 * **Bit Field Operations:**
 * - Test_Bit_Field() - Test bit in a bit field
 * - Set_Bit_Field() - Set bit in a bit field
 * - Clear_Bit_Field() - Clear bit in a bit field
 * - Test_Bit_Field_Near() - Test bit in near bit field
 * - Set_Bit_Field_Near() - Set bit in near bit field
 * - Toggle_Bit_Field_Near() - Flip bit in near bit field
 *
 * **Choice Box (no callers):**
 * - Set_Choice_Box_Style() - Set the choice box colors and font
 * - Choice_Box() - Question with up to three answers
 *
 * @note This module contains low-level operations originally from WIZARDS.EXE segment 022 (seg022).
 *
 * @see MOX_DEF.h for macro definitions and constants
 * @see MOX_TYPE.h for type definitions
 */

/*
    WIZARDS.EXE
    seg022

    MoO2:
        ...
        Module: random
        ...
        Module: struct
        ...
        Module: strings
        ...
*/

#include "FLIC_Draw.h"
#include "Fields.h"
#include "Fonts.h"
#include "Graphics.h"
#include "Input.h"
#include "MOX_DEF.h"
#include "MOX_TYPE.h"
#include "Timer.h"
#include "EMS/EMS.h"  /* CLAUDE */  /* Copy_Far_To_EMM(), Copy_EMM_To_Far(), _VGAFILEH_seg */

#include <stdlib.h>
#include <string.h>

#include "Util.h"

/* CLAUDE */ char str_empty_string__seg022[] = "";



// WZD 0003E2E6                                                 BEGIN: seg022 - Initialized Data

// 0003E2E6 68 35 68 35                                     random_seed dd 35683568h                ; DATA XREF: Set_Random_Seed+6^w ...

// WZD dseg:784A
uint16_t bit_field_test_bits[8] = {
    0x0001,
    0x0002,
    0x0004,
    0x0008,
    0x0010,
    0x0020,
    0x0040,
    0x0080
};

int16_t UU_DBG_OptionBoxColor = 100;
int16_t UU_DBG_UnknownOValue= 50;
int16_t UU_DBG_OptionsFontColor = 0;
int16_t UU_DBG_OptionsFont = 0;

// 0003E302
// cnst_RND_Error db 'RND no 0',27h,'s'

// 0003E30C
// cnst_ZeroString_2 db 0

// 0003E30D
// UU_cnst_NoHelp db 'NO_HELP',0

// 0003E315 00                                                      align 2

// WZD 0003E315                                                 END:  seg022 - Initialized Data



/*
    WZD seg022
*/

// WZD s022p01
/* OGBUG: dead code -- no caller */
void Beep(void)
{
    // DOMSDOS  xor bx, bx / mov ax, 0E07h / int 10h  -- BIOS teletype output of BEL (07h), the PC speaker beep
    /* HACK */  /* no PC speaker */
}


// WZD s022p02
/* OGBUG: dead code -- no caller */
int16_t Wait_For_Key(void)
{
    // DOMSDOS  mov ah, 0 / int 16h  -- BIOS: waits for a key and returns it in ax (scan code << 8 | character)
    /* HACK */ return 0;
}


// WZD s022p03
/* OGBUG: dead code -- no caller */
void Wait_30_Ticks(void)
{
    Mark_Time();
    Release_Time(30);
}


// WZD s022p04
/*
OON XREF:  City_Screen()
*/
void Cls_Both(void)
{
    Set_Page_On();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
    Set_Page_Off();
    Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, ST_TRANSPARENT);
}


// WZD s022p05
// random.c  Set_Random_Seed()


// WZD s022p06
// random.c  Get_Random_Seed()


// WZD s022p07
// random.c  Randomize()


// WZD s022p08
// random.c  Random()


// WZD s022p09
void String_To_Upper(char * string)
{
    int16_t itr = 0;

    itr = 0;
    while(string[itr] != '\0')
    {

        if((string[itr] >= 'a') && (string[itr] <= 'z')) { string[itr] = string[itr] + ('A' - 'a'); }

        itr++;

    }

}


// WZD s022p10
void String_To_Lower(char * string)
{
    int16_t itr = 0;
    itr = 0;
    while(string[itr] != '\0')
    {
        if((string[itr] >= 'A') && (string[itr] <= 'Z')) { string[itr] = string[itr] + ('a' - 'A'); }
        itr++;
    }
}


// WZD s022p11
void Copy_Structure(uint8_t * dst, uint8_t * src, int16_t count)
{
    if(count == 0) { return; }
    memcpy(dst, src, count);
}


// WZD s022p12
/*
    Copy_Memory_Less_Than() on near pointers: each byte of dst becomes the src byte when that is not larger (unsigned compare: lodsb / cmp [es:di], al / jb).
*/
/* OGBUG: dead code -- no caller */
void Copy_Memory_Less_Than_Near(uint8_t * dst, uint8_t * src, int16_t count)
{
    uint16_t cnt = 0;
    uint8_t byte = 0;
    if(count == 0) { return; }
    cnt = (uint16_t)count;
    do
    {
        byte = *src++;
        if(*dst >= byte) { *dst = byte; }
        dst++;
    } while(--cnt != 0);
}


// WZD s022p13
/* OGBUG: dead code -- no caller */
void Clear_Structure(uint8_t * dst, int16_t count)
{
    if(count == 0) { return; }
    memset(dst, 0, (uint16_t)count);  /* asm: mov al, 0 / rep stosb */
}


// WZD s022p14
/* OGBUG: dead code -- no caller */
void Set_Structure(uint8_t * dst, int16_t count, int16_t value)
{
    if(count == 0) { return; }
    memset(dst, (uint8_t)value, (uint16_t)count);  /* asm: mov ax, [value] / rep stosb */
}


// WZD s022p15
void Delete_Structure_Near(int16_t record_index, uint8_t * records, int16_t record_size, int16_t record_count)
{
    int16_t shift_count;
    int16_t record_offset;
    uint8_t * dst;
    uint8_t * src;
    uint16_t cnt;
    record_offset = (record_index * record_size);
    shift_count = ((record_count - record_index - 1) * record_size);
    if(shift_count < 0) { return; }
    if(shift_count == 0)  // last record?
    {
        dst = (records + ((record_count - 1) * record_size));
        cnt = record_size;
        while(cnt != 0)
        {
            *dst++ = 0;
            cnt--;
        }
    }
    else
    {
        dst = (records + record_offset);
        src = (dst + record_size);
        cnt = shift_count;
        while(cnt != 0)
        {
            *dst++ = *src++;
            cnt--;
        }
        cnt = record_size;
        while(cnt != 0)
        {
            *dst++ = 0;
            cnt--;
        }
    }
}


// WZD s022p16
void Delete_Structure(int16_t record_num, uint8_t * address, int16_t struct_size, int16_t total_records)
{
    int16_t byte_count;
    int16_t record_offset;
    uint8_t * dst_records; // target record
    uint8_t * src_records; // record after target record
    record_offset = (struct_size * record_num);  // offset to the start of the record to be eliminated by the down-shift
    byte_count = (((total_records - record_num) - 1) * struct_size);  // count of byte to move(copy) down
    if(byte_count != 0)
    {
        dst_records = address + record_offset;
        src_records = dst_records + struct_size;
        while(byte_count--)
        {
            *dst_records++ = *src_records++;
        }
    }
}


// WZD s022p17
void Copy_Memory_Less_Than(int8_t * dst, int8_t * src, int16_t n)
{
    uint8_t byte = 0;

    if(n != 0)
    {
        while(n--)
        {
            byte = (uint8_t)*src++;
            if((uint8_t)*dst >= byte)
            {
                *dst++ = (int8_t)byte;
                dst--;
            }
            dst++;
        }
    }
}


// WZD s022p18
void Clear_Memory(int8_t * s, int32_t n)
{
    if(n == 0) { return; }
    while(n--) { *s++ = 0; }
}


// WZD s022p19
/*
    s
    n   number of bytes
    c   *character*
*/
void Set_Memory(int8_t * s, int32_t n, int16_t c)
{
    if(n == 0) { return; }
    while(n--) { *s++ = (int8_t)c; }
}


// WZD s022p20
void Swap_Short(int16_t * word1, int16_t * word2)
{
    int16_t tmp_word;
    tmp_word = *word1;
    *word1 = *word2;
    *word2 = tmp_word;
}


// WZD s022p21
/*
    Exchanges count bytes between two near addresses; nothing when they are the same address.
    MoO2's Swap_Char (strings.c) swaps one char between two pointers; this one takes a byte count.
*/
void Swap_Char(uint8_t * src, uint8_t * dst, int16_t count)
{
    uint16_t cnt = 0;
    uint8_t byte = 0;
    if(src == dst) { return; }
    cnt = (uint16_t)count;
    do
    {
        byte = *dst;
        *dst++ = *src;
        *src++ = byte;
    } while(--cnt != 0);
}


// WZD s022p22
void Copy_Memory(uint8_t * dst, uint8_t * src, uint16_t count)
{
    uint16_t cnt = 0;
    if(count == 0) { return; }
    // DOMSDOS  a zero segment in dst or src is replaced by DS
    if((count & 1) != 0)
    {
        cnt = count;
        while(cnt-- != 0) { *dst++ = *src++; }
    }
    else
    {
        cnt = (count >> 1);
        while(cnt-- != 0)
        {
            *dst++ = *src++;
            *dst++ = *src++;
        }
    }
}


// WZD s022p23
int16_t Test_Bit_Field(int16_t bit_idx, uint8_t * bit_field)
{
    int16_t bit_is_set;
    int16_t byte_idx;
    int16_t bit_field_byte;
    int16_t byte_bit_idx;

    // mov     dx, [bp+bit_idx]
    // mov     ax, dx
    // mov     cl, 3
    // sar     ax, cl                          ; ¿ AX = bit_idx >> 3 ?

    // Dasm uses SAR - not sure of SAR vs. SHR
    byte_idx = (bit_idx >> 3);  // ~== (bit_idx / 8)

    // les     bx, [bp+bit_field]
    // add     bx, ax
    // mov     al, [es:bx]
    // cbw                                     ; ~ AX = (int16)AL

    bit_field_byte = (int16_t)bit_field[byte_idx];

    // mov     bx, dx
    // and     bx, 111b
    // shl     bx, 1  // ~ sizeof(bit_field_test_bits[0])

    byte_bit_idx = (bit_idx & 0x07);

    // test    [bit_field_test_bits+bx], ax

    if( (bit_field_test_bits[byte_bit_idx] & bit_field_byte) != 0) { bit_is_set = ST_TRUE; }
    else { bit_is_set = ST_FALSE; }

    return bit_is_set;
}


// WZD s022p24
void Set_Bit_Field(int16_t bit_idx, uint8_t * bit_field)
{
    int16_t byte_idx;
    uint16_t bit_field_byte;
    int16_t byte_bit_idx;

    // mov     dx, [bp+bit_idx]
    // mov     ax, dx
    // mov     cl, 3
    // sar     ax, cl                          ; ~ divide by 8 (bits per byte) ; to get index into byte array
    // mov     si, ax

    byte_idx = (bit_idx >> 3);

    // les     bx, [bp+bit_field]
    // add     bx, si
    // mov     al, [es:bx]                     ; AL = bit_field[byte_idx]
    // NOTE: no CBW, as seen in Test_Bit_Field()

    bit_field_byte = (uint16_t)bit_field[byte_idx];

    // mov     bx, dx
    // and     bx, 7
    // shl     bx, 1  // ~ sizeof(bit_field_test_bits[0])

    byte_bit_idx = (bit_idx & 0x07);

    // or      al, [byte ptr bit_field_test_bits+bx]
    // les     bx, [bp+bit_field]
    // add     bx, si
    // mov     [es:bx], al
    bit_field[byte_idx] = (bit_field_byte | bit_field_test_bits[byte_bit_idx]);
}

// WZD s022p25
void Clear_Bit_Field(int16_t bit_idx, uint8_t * bit_field)
{
    int16_t byte_idx;
    int16_t bit_field_byte;
    int16_t byte_bit_idx;

    // mov     si, [bp+bit_idx]
    // mov     ax, si
    // mov     cl, 3
    // sar     ax, cl

    byte_idx = (bit_idx >> 3);

    // mov     di, ax
    // les     bx, [bp+bit_field]
    // add     bx, di
    // mov     al, [es:bx]
    // NOTE: no CBW, as seen in Test_Bit_Field()

    bit_field_byte = (int16_t)bit_field[byte_idx];

    // mov     bx, si
    // and     bx, 7
    // shl     bx, 1  // ~ sizeof(bit_field_test_bits[0])

    byte_bit_idx = (bit_idx & 0x07);

    // mov     dl, 0FFh
    // sub     dl, [byte ptr bit_field_test_bits+bx]
    // and     al, dl
    // les     bx, [bp+bit_field]
    // add     bx, di
    // mov     [es:bx], al

    bit_field[byte_idx] = (bit_field_byte & (0xFF - bit_field_test_bits[byte_bit_idx]));
}


// WZD s022p26
int16_t Test_Bit_Field_Near(int16_t bit_idx, char * bit_field)
{
    int16_t result;
    result = (bit_field[bit_idx >> 3] >> (bit_idx & 7)) & 1;
    return result;
}


// WZD s022p27
void Set_Bit_Field_Near(int bit_idx, char * bit_field)
{
    int16_t byte_idx;
    uint16_t bit_field_byte;
    int16_t byte_bit_idx;
    byte_idx = (bit_idx >> 3);
    bit_field_byte = (uint16_t)bit_field[byte_idx];
    byte_bit_idx = (bit_idx & 0x07);
    bit_field[byte_idx] = (bit_field_byte | bit_field_test_bits[byte_bit_idx]);
}


// WZD s022p28
/* OGBUG: dead code -- no caller */
void Toggle_Bit_Field_Near(int16_t bit_idx, char * bit_field)
{
    /* OGBUG: `xor` flips the bit instead of clearing it -- a clear bit gets set */
    bit_field[((uint16_t)bit_idx >> 3)] ^= (uint8_t)(1 << (bit_idx & 7));
}


// WZD s022p29
/* OGBUG: dead code -- no caller */
void Set_Choice_Box_Style(int B_Color, int UU, int Font, int F_Color)
{
    /* sets the font index / color and dialog box border color */
    UU_DBG_OptionsFont = Font;
    UU_DBG_OptionBoxColor = B_Color;
    UU_DBG_UnknownOValue = UU;
    UU_DBG_OptionsFontColor = F_Color;
}


// WZD s022p30
/* OGBUG: dead code -- no caller */
int Choice_Box(char * Q_ptr, char * A1_ptr, char * A2_ptr, char * A3_ptr, int default_val, int v1, int v2, int v3)
{
    int abort_id = 0;
    int response_3 = 0;
    int response_2 = 0;
    int response_1 = 0;
    int finished = 0;
    int input_field_idx = 0;
    char * a1 = NULL;
    a1 = A1_ptr;
    finished = 0;
    abort_id = INVALID_FIELD;
    response_1 = INVALID_FIELD;
    response_2 = INVALID_FIELD;
    response_3 = INVALID_FIELD;
    Deactivate_Auto_Function();
    while(finished == 0)
    {
        input_field_idx = Get_Input();
        if(input_field_idx == abort_id || input_field_idx == ST_UNDEFINED) { return default_val; }
        if(input_field_idx == response_1) { return v1; }
        if(input_field_idx == response_2) { return v2; }
        if(input_field_idx == response_3) { return v3; }
        Set_Page_Off();
        Fill(0, 0, 319, 199, 0);
        Double_Shaded_Box(5, 5, 315, 199, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor);
        Double_Shaded_Box(100, 90, 220, 110, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor);
        Set_Font_Style(UU_DBG_OptionsFont, UU_DBG_OptionsFontColor, ST_NULL, ST_NULL);
        Print_Centered(160, 98, Q_ptr);
        Clear_Fields();
        if(a1[0] != '\0')
        {
            Double_Shaded_Box(120, 130, 200, 145, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor);
            Print_Centered(160, 136, a1);
            /* cnst_ZeroString_2 likely represents an empty string "" for hotkey */
            // response_1 = Add_Hidden_Field(120, 130, 200, 145, "", ST_UNDEFINED);
            /* CLAUDE */ response_1 = Add_Hidden_Field(120, 130, 200, 145, str_empty_string__seg022, ST_UNDEFINED);
        }
        if(A2_ptr[0] != '\0')
        {
            Double_Shaded_Box(120, 150, 200, 165, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor);
            Print_Centered(160, 156, A2_ptr);
            // response_2 = Add_Hidden_Field(120, 150, 200, 165, "", ST_UNDEFINED);
            /* CLAUDE */ response_2 = Add_Hidden_Field(120, 150, 200, 165, str_empty_string__seg022, ST_UNDEFINED);
        }
        if(A3_ptr[0] != '\0')
        {
            Double_Shaded_Box(120, 170, 200, 185, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor, UU_DBG_OptionBoxColor);
            Print_Centered(160, 176, A3_ptr);
            // response_3 = Add_Hidden_Field(120, 170, 200, 185, "", ST_UNDEFINED);
            /* CLAUDE */ response_3 = Add_Hidden_Field(120, 170, 200, 185, str_empty_string__seg022, ST_UNDEFINED);
        }
        // abort_id = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, "", ST_UNDEFINED);
        /* CLAUDE */ abort_id = Add_Hidden_Field(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX, str_empty_string__seg022, ST_UNDEFINED);
        Toggle_Pages();
    }
    return default_val;
}


// WZD s022p31
/**
 * @brief Play a grow-out page-flip transition from a start point.
 *
 * Builds a full-screen picture buffer from @p picture, snapshots the current
 * video page into that buffer, then animates a scaled draw over multiple
 * frames. Per frame, it computes destination bounds from the current progress,
 * scales the source picture, remaps color 0 to 1, draws to the off page, and
 * flips pages.
 *
 * @param x_start Initial horizontal origin used to compute the animated left
 *                edge.
 * @param y_start Initial vertical origin used to compute the animated top
 *                edge.
 * @param counter Number of animation frames. Values greater than zero are
 *                required for valid progress/division.
 * @param picture Source SAMB image data handle/pointer. The routine expects a
 *                header offset and uses picture + 16 as picture payload.
 *
 * @note The captured bitmap is parked in the VGAFILEH EMM handle and read back
 *       at the start of every frame, because Scale_Bitmap() rewrites it in place.
 * @note Uses global page state and timing/page-flip helpers.
 *
 * @see Full_Screen_Capture()
 */
void Zoom_Fade(int16_t x_start, int16_t y_start, int16_t counter, SAMB_ptr picture)
{
    int16_t resize_percent = 0;
    int16_t y2 = 0;
    int16_t x2 = 0;
    int16_t y1 = 0;
    int16_t x1 = 0;
    byte_ptr picture_data = 0;
    int16_t itr = 0;
    Clear_Fields();
    picture_data = picture + SZ_PARAGRAPH_B;
    Create_Blank_Bitmap(SCREEN_WIDTH, SCREEN_HEIGHT, picture_data);
    Set_Page_Off();
    Full_Screen_Capture((picture_data + SZ_FLIC_HDR));
    Copy_On_To_Off();
    Copy_Far_To_EMM(0, picture_data, 0, 32000, _VGAFILEH_seg);
    Copy_Far_To_EMM(0, (picture_data + (2000 * SZ_PARAGRAPH_B)), 32000, 32000, _VGAFILEH_seg);
    for(itr = 0; itr < counter; itr++)
    {
        Mark_Time();
        Copy_EMM_To_Far(0, picture_data, 0, 32000, _VGAFILEH_seg);
        Copy_EMM_To_Far(0, (picture_data + (2000 * SZ_PARAGRAPH_B)), 32000, 32000, _VGAFILEH_seg);
        /* Calculate current Left/Top based on frame progress */
        x1 = (x_start - (((itr + 1) * x_start) / counter));
        y1 = (y_start - (((itr + 1) * y_start) / counter));
        /* resize_percent = ((i + 1) * 100) / Frames */
        resize_percent = (((itr + 1) * 100) / counter);
        /* Right = Left + (resize_percent * 32 / 10) */
        /* Note: 320 pixels / 100 percent = 3.2 */
        x2 = (x1 + ((resize_percent * 32) / 10));
        /* Bottom = Top + (resize_percent * 2) */
        /* Note: 200 pixels / 100 percent = 2 */
        y2 = (y1 + (resize_percent * 2));
        if(x2 > SCREEN_WIDTH) { x1 = (SCREEN_WIDTH - ((resize_percent * 32) / 10)); }
        if(y2 > SCREEN_HEIGHT) { y1 = (SCREEN_HEIGHT - (resize_percent * 2)); }
        Scale_Bitmap(picture_data, resize_percent, resize_percent);
        Replace_Color(picture_data, 0, 1);
        Set_Page_Off();
        Draw_Bitmap_Sprite(x1, y1, picture_data);
        Toggle_Pages();
        Release_Time(1);
    }
}


// WZD s022p32
/**
 * @brief Copy the current video page into a picture pixel buffer.
 *
 * Reads pixels from @c current_video_page and writes them to @p picture_data
 * using the same traversal pattern as the original routine used by the
 * grow-out page-flip effect.
 *
 * @param picture_data Destination pixel buffer that receives the copied screen
 *                     data. The caller must provide enough writable space for
 *                     a full screen image.
 *
 * @note The function assumes valid global video page state and does not
 *       perform bounds checking on the destination buffer.
 */
void Full_Screen_Capture(byte_ptr picture_data)
{
    int16_t height = 0;
    int16_t width = 0;
    byte_ptr screen_data = 0;
    uint8_t pixel = 0;
    screen_data = current_video_page;
    width = SCREEN_WIDTH;
    while(width > 0)
    {
        height = SCREEN_HEIGHT;
        while(height > 0)
        {
            pixel = *screen_data++;
            *picture_data++ = pixel;
            screen_data += SCREEN_WIDTH;
            height--;
        }
        width--;
    }
}
