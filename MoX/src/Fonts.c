/*
    WIZARDS.EXE
        seg017
        seg018
        seg019
        seg020  MoO2 Module: palette
        seg021
*/

#include "../../STU/src/STU_DBG.h"

#include "Allocate.h"
#include "file_ani.h"
#include "Fonts.h"
#include "Graphics.h"
#include "LBX_Load.h"
#include "MOX_BASE.h"
#include "MOX_BITS.h"
#include "MOX_DEF.h"
#include "MOX_T4.h"  // ~ MOX & MOX2 //MoO2
#include "MOX_TYPE.h"
#include "paragrph.h"  /* CLAUDE */  /* Allocate_Paragraph_Lines() */
#include "Util.h"
#include "Video.h"
#include "capture.h"

#include "../../platform/include/Platform.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "../../ext/stu_compat.h"

#include "Init_Data/FONTS_LBX.h"
#include "../../STU/src/STU_LOG.h"
#include "../../STU/src/STU_CLOG.h"  /* CLAUDE: drawing catalog -- STU_CLOG_Palette_Loaded() */
#include "random.h"  /* g_random_call_count for CALL_TRACE */



// WZD dseg:783C                                                 seg017  MoO2 Module: fonts

// WZD dseg:783C
uint16_t outline_color = 0;

// WZD dseg:783E
int16_t draw_alias_flag = 0;

// WZD dseg:7840 00 00                                           paragraph_lines_allocated dw 0          ; DATA XREF: Allocate_Paragraph_Lines+4^w
// WZD dseg:7842 00 00                                           exclusion_count dw 0                    ; DATA XREF: Print_Paragraph+181^w ...

// WZD dseg:7844                                                 seg020  MoO2 Module: palette
/*
{-1:disabled, 0:normal, 1:reverse}
*/
int16_t cycle_direction_flag = ST_UNDEFINED;

// WZD dseg:7846 68 35 68 35                                     random_seed dd 35683568h                ; DATA XREF: Set_Random_Seed+6^w ...





/*
    BEGIN:  Fonts
*/
// WZD  dseg:E7DE 00 00                                           gsa_VGAFILEH_Header dw 0 
// WZD  dseg:E7E0 00 00                                           palette_flags dw 0      

// WZD  dseg:E7E2 00 00                                           
// byte_ptr gsa_ShadingColors;
byte_ptr remap_colors;

// WZD  dseg:E7E4
// SAMB_ptr Replacement_Colors;  // picture_remap_color_list[24][256]
byte_ptr glass_remap_colors;

// WZD  dseg:E7E6
SAMB_ptr saved_palette;

// WZD dseg:E7E8
// current_palette

// WZD dseg:E7EA
char font_name[16];                             // set in Load_Font_File

// WZD  dseg:E7FA
SAMB_ptr palette_intensity_remap_table;

// WZD dseg:E7FC
SAMB_ptr palette_data;
// WZD dseg:E7FE0
SAMB_ptr palette_block;

// WZD dseg:E800
uint8_t old_alias_colors[16];

// WZD dseg:E810 00                      
uint8_t VGA_Current_AA_Color;

// WZD dseg:E811 00                      
uint8_t VGA_AA_Color_1;

// WZD dseg:E812 00                      
uint8_t VGA_AA_Color_2;

// WZD dseg:E813 00                      
uint8_t VGA_AA_Color_3;

// WZD dseg:E814
int16_t m_current_special_color;
// WZD dseg:E816
int16_t m_current_highlight_color;
// WZD dseg:E818
int16_t m_current_normal_color;
// WZD dseg:E81A
/*
XREF:
    PSTRM+25   mov     ax, [m_current_font_style]                              
    Disp_PSTR+54     mov     ax, [m_current_font_style]                              
    Get_Current_Font_Style+6 mov     ax, [m_current_font_style]                              
    Set_Font_Style+4E        mov     [m_current_font_style], ax      ; ? current_font_style ?
*/
int16_t m_current_font_style;

// WZD dseg:E81C
int16_t print_ypos;
// WZD dseg:E81E
int16_t print_xpos;
// WZD dseg:E820
SAMB_ptr font_style_data;                       // MGC dseg:A816    alloc & load in Load_Font_File
// font_data dw 0
struct s_FONT_HEADER * font_header;
SAMB_ptr border_style_data;                     // MGC dseg:A818    alloc & load in Load_Font_File
byte_ptr mouse_palette;                         // MGC dseg:A81A    set in Load_Palette()  16 (16*16) cursor images
// WZD dseg:E822
// border_data dw 0
// WZD dseg:E824
// mouse_palette dw 0                      ; 500h into the palette entry

// WZD dseg:E826
/* OGBUG: unused -- points 400h into the palette entry, at 256 bytes that are zero in every FONTS.LBX palette; Load_Palette() only uses it to find mouse_palette */
byte_ptr palette_spare;

// WZD dseg:E828 00 00                   font_colors dw 0                        ; 300h into the palette entry, 16 arrays of 16 colors

// WZD dseg:E82A 00 00 00 00             VGA_TextLine_Starts dd 0                ; points to an array of starting string indexes for
// WZD dseg:E82A                                                                 ; drawing lines of text (128 bytes, LBX_Alloc_Space)
// WZD dseg:E82E 00 00 00 00             VGA_TextLine_Tops dd 0                  ; points to an array of starting Y positions for
// WZD dseg:E82E                                                                 ; drawing lines of text (128 bytes, LBX_Alloc_Space)
// WZD dseg:E832 00 00 00 00             VGA_TextLine_Rights dd 0                ; points to an array of ending X positions for
// WZD dseg:E832                                                                 ; drawing lines of text (128 bytes, LBX_Alloc_Space)
// WZD dseg:E836 00 00 00 00             VGA_TextLine_Lefts dd 0                 ; points to an array of starting X positions for
// WZD dseg:E836                                                                 ; drawing lines of text (128 bytes, LBX_Alloc_Space)
// WZD dseg:E83A 00 00                   VGA_TextDraw_Lines dw 0                 ; the amount of elements in the VGA_TextLine_ arrays
// WZD dseg:E83C 00 00 00 00 00 00 00 00 VGA_FltBlock_Bottoms dw 4 dup(0)        ; up to 4 bottom row positions used to reserve space
// WZD dseg:E83C                                                                 ; where floating text won't be drawn
// WZD dseg:E844 00 00 00 00 00 00 00 00 VGA_FltBlock_Rights dw 4 dup(0)         ; up to 4 right column positions used to reserve space
// WZD dseg:E844                                                                 ; where floating text won't be drawn
// WZD dseg:E84C 00 00 00 00 00 00 00 00 VGA_FltBlock_Tops dw 4 dup(0)           ; up to 4 top row positions used to reserve space
// WZD dseg:E84C                                                                 ; where floating text won't be drawn
// WZD dseg:E854 00 00 00 00 00 00 00 00 VGA_FltBlock_Lefts dw 4 dup(0)          ; up to 4 left column positions used to reserve space
// WZD dseg:E854                                                                 ; where floating text won't be drawn



// WZD dseg:E85C                                                 seg020  MoO2 Module: palette
int16_t cycle_step_value;
// WZD dseg:E85E                                                 seg020  MoO2 Module: palette
int16_t cycle_color_value;



// WZD dseg:A81E
byte_ptr font_colors;  // 300h into the palette entry, 16 arrays of 16 colors


// WZD dseg:E7E8
// MGC dseg:A7DE    alloc in Load_Font_File()
uint8_t * current_palette;

// WZD dseg:E7E0
uint8_t * palette_flags;


// WZD s014p03
/*
    MoO2  Module  init
*/
void Load_Font_File(char * font_file)
{
    int itr = 0;
    TRACE_ENTER();
    stu_strcpy(font_name, font_file);
    if(FONTS_LBX_ENTRY_0_SIZE > 0)
    {
        font_style_data = Allocate_Space_No_Header(1 + (FONTS_LBX_ENTRY_0_SIZE / SZ_PARAGRAPH_B));
        memcpy(font_style_data, &FONTS_LBX_ENTRY_0, FONTS_LBX_ENTRY_0_SIZE);
    }
    else
    {
        font_style_data = Farload(font_file, 0);
    }
    if(FONTS_LBX_ENTRY_1_SIZE > 0)
    {
        border_style_data = Allocate_Space_No_Header(1 + (FONTS_LBX_ENTRY_1_SIZE / SZ_PARAGRAPH_B));
        memcpy(border_style_data, FONTS_LBX_ENTRY_1, FONTS_LBX_ENTRY_1_SIZE);
    }
    else
    {
        border_style_data = Farload(font_file, 1);
    }
    font_header = (struct s_FONT_HEADER *)font_style_data;
    palette_block = Allocate_Space(348);
    current_palette = Allocate_Space(64);
    palette_flags = current_palette + (48 * SZ_PARAGRAPH_B);
    saved_palette = Allocate_Space(48);  /* in MoO1, also unused, maybe debug code */
    glass_remap_colors = (uint8_t *)Allocate_Space(384);
    file_animation_header = Allocate_Space(2);
    palette_intensity_remap_table = Allocate_Space(96);
    Allocate_Paragraph_Lines();
    for(itr = 0; itr < 768; itr++)
    {
        Far_Poke_Byte(current_palette, itr, ST_TRANSPARENT);
    }
    for(itr = 0; itr < 256; itr++)
    {
        Far_Poke_Byte(palette_flags, itr, ST_TRUE);
    }
    TRACE_EXIT();
}


/*
    WIZARDS.EXE  seg017
*/

// WZD s017p01
void Set_Font_Style_Shadow_Down(int16_t style_num, int16_t Color_1, int16_t Color_2, int16_t Color_3)
{
    Set_Font_Style(style_num, Color_1, Color_2, Color_3);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_SHADOW_FLAG, e_Font_Shadow_Down);
}
// WZD s017p02
void Set_Font_Style_Shadow_Up(int16_t style_num, int16_t Color_1, int16_t Color_2, int16_t Color_3)
{
    Set_Font_Style(style_num, Color_1, Color_2, Color_3);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_SHADOW_FLAG, e_Font_Shadow_Up);
}
// WZD s017p03
void Set_Font_Style_Shadow_Heavy(int16_t style_num, int16_t Color_1, int16_t Color_2, int16_t Color_3)
{
    Set_Font_Style(style_num, Color_1, Color_2, Color_3);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_SHADOW_FLAG, e_Font_Shadow_Heavy);
}
// WZD s017p04
void Set_Font_Style_Outline(int16_t style_num, int16_t Color_1, int16_t Color_2, int16_t Color_3)
{
    Set_Font_Style(style_num, Color_1, Color_2, Color_3);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_SHADOW_FLAG, e_Font_Shadow_Outline);
}
// WZD s017p05
void Set_Font_Style_Outline_Heavy(int16_t style_num, int16_t Color_1, int16_t Color_2, int16_t Color_3)
{
    Set_Font_Style(style_num, Color_1, Color_2, Color_3);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_SHADOW_FLAG, e_Font_Shadow_Outline_Heavy);
}


// WZD s017p06
void Set_Outline_Color(int16_t color_num)
{
    outline_color = color_num;
}

// WZD s017p07
void Set_Font_LF(int16_t spacing)
{
    Far_Poke_Word(font_style_data, FONT_HDR_POS_CURRENT_BASE_HEIGHT, (Far_Peek_Word(font_style_data, FONT_HDR_POS_HEIGHT) + spacing));  /* asm: farpeekw, farpokew */
}

// WZD s017p08
// overrides the default width of the SPACE character
void Set_Font_Spacing_Width(int16_t spacing)
{
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_CURRENT_FONT_WIDTHS, spacing);
}

// WZD s017p09
void Set_Font_Spacing(int16_t spacing)
{
    Far_Poke_Word(font_style_data, FONT_HDR_POS_CURRENT_HORIZONTAL_SPACING, spacing);
}


// WZD s017p10
/* OGBUG: dead code -- no caller */
void Set_Font_Highlight_Colors(int8_t * colors)
{
    int16_t itr = 0;
    for(itr = 0; itr < 8; itr++)
    {
        Far_Poke_Word(font_style_data, (itr + itr), (int16_t)colors[itr]);
    }
}


// WZD s017p11
// TODO  Set_Remap_Font_Style...(style_num, colors)
/* CLAUDE */  /* MoO2 does have Set_Remap_Font_Style_ (and _Shadow_Down_ / _Shadow_Up_) in fonts.c (doc/@MoO2/MasterOfOrion2-DebugExtract.md), but with no MoO2 body to compare, Set_Remap_Font_Style keeps its name */
// Set_Alias_Color(int16_t palette_num) ... int16_t i;  int16_t start_offset
/*
    sets 16 colors, starting at font colors index 240
    ¿ font colors block 15 is font remap colors ?

98:  162,162,186
*/
void Set_Remap_Font_Style(int16_t font_idx, uint8_t * colors)
{
    int16_t itr;
    int16_t color_start;
    color_start = 240;
    for(itr = 0; itr < 16; itr++)
    {
        Far_Poke_Byte(font_colors, (color_start + itr), colors[itr]);
    }
    Set_Font_Style(font_idx, 15, 0, 0);
}


// WZD s017p12
void Set_Alias_Color(int16_t color)
{
    int16_t itr;

    for(itr = 0; itr < 16; itr++)
    {
        Far_Poke_Byte(font_colors, (itr * 16), color);
    }
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_CURRENT_COLORS, color);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_NORMAL_COLORS, color);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_HIGHLIGHT_COLORS, color);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_SPECIAL_COLORS, color);
}

// WZD s017p13
void Save_Alias_Colors(void)
{
    int16_t itr_color_count;
    for(itr_color_count = 0; itr_color_count < 16; itr_color_count++)
    {
        old_alias_colors[itr_color_count] = Far_Peek_Byte(font_colors, (itr_color_count * 16));
    }
    VGA_Current_AA_Color = Far_Peek_Byte(font_style_data, FONT_HDR_POS_CURRENT_COLORS);
    VGA_AA_Color_1 = Far_Peek_Byte(font_style_data, FONT_HDR_POS_NORMAL_COLORS);
    VGA_AA_Color_2 = Far_Peek_Byte(font_style_data, FONT_HDR_POS_HIGHLIGHT_COLORS);
    VGA_AA_Color_3 = Far_Peek_Byte(font_style_data, FONT_HDR_POS_SPECIAL_COLORS);
}

// WZD s017p14
void Restore_Alias_Colors(void)
{
    int16_t itr_color_count;
    for(itr_color_count = 0; itr_color_count < 16; itr_color_count++)
    {
        Far_Poke_Byte(font_colors, (itr_color_count * 16), old_alias_colors[itr_color_count]);
    }
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_CURRENT_COLORS, VGA_Current_AA_Color);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_NORMAL_COLORS, VGA_AA_Color_1);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_HIGHLIGHT_COLORS, VGA_AA_Color_2);
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_SPECIAL_COLORS, VGA_AA_Color_3);
}


// WZD s017p15
int16_t Print_Far(int16_t x, int16_t y, char * string)
{
    far_strcpy(near_buffer, string);
    /* HACK */  return Print(x, y, near_buffer);
}


// WZD s017p16
int16_t Print_Centered_Far(int16_t x, int16_t y, char * src)
{
    far_strcpy(near_buffer, src);
    /* HACK */  return Print_Centered(x, y, near_buffer);
}


// WZD s017p17
int16_t Print_Right_Far(int16_t x, int16_t y, char * src)
{
    far_strcpy(near_buffer, src);
    /* HACK */  return Print_Right(x, y, near_buffer);
}


// WZD s017p18
int16_t Clipped_Print_Far(int16_t x, int16_t y, char * src)
{
    far_strcpy(near_buffer, src);
    /* HACK */  return Clipped_Print(x, y, near_buffer);
}


// WZD s017p19
int16_t Clipped_Print_Centered_Far(int16_t x, int16_t y, char * src)
{
    far_strcpy(near_buffer, src);
    /* HACK */  return Clipped_Print_Centered(x, y, near_buffer);
}


// WZD s017p20
int16_t Clipped_Print_Right_Far(int16_t x, int16_t y, char * src)
{
    far_strcpy(near_buffer, src);
    /* HACK */  return Clipped_Print_Right(x, y, near_buffer);
}


// WZD s017p21
int16_t Print_Integer(int16_t x, int16_t y, int16_t val)
{
    char buffer[10];
    stu_itoa(val, buffer, 10);
    /* HACK */  return Print(x, y, buffer);
}


// WZD s017p22
int16_t Print_Long(int16_t x, int16_t y, int32_t val)
{
    char buffer[10];
    stu_ltoa(val, buffer, 10);
    /* HACK */  return Print(x, y, buffer);
}


// WZD s017p23
int16_t Print_Right(int16_t x, int16_t y, char * string)
{
    int16_t next_x;
    int16_t string_len;
    string_len = Get_String_Width(string) - 1;
    next_x = Print((x - string_len), y, string);
    return next_x;
}


// WZD s017p24
int16_t Print_Centered(int16_t x, int16_t y, char * string)
{
    int16_t next_x;
    int16_t string_len;
    string_len = Get_String_Width(string);
    next_x = Print((x - (string_len/2)), y, string);
    return next_x;
}


// WZD s017p25
int16_t Print_Integer_Right(int16_t x, int16_t y, int16_t val)
{
    int16_t next_x;
    char buffer[LEN_TEMP_BUFFER];
    stu_itoa(val, buffer, 10);
    next_x = Print_Right(x, y, buffer);
    return next_x;
}


// WZD s017p26
int16_t Print_Integer_Centered(int16_t x, int16_t y, int16_t val)
{
    int16_t next_x;
    char buffer[LEN_TEMP_BUFFER];
    stu_itoa(val, buffer, 10);
    next_x = Print_Centered(x, y, buffer);
    return next_x;
}


// WZD s017p27
int16_t Print_Long_Right(int16_t x, int16_t y, int32_t val)
{
    int16_t next_x;
    char buffer[LEN_TEMP_BUFFER];
    stu_itoa(val, buffer, 10);
    next_x = Print_Right(x, y, buffer);
    return next_x;
}


// WZD s017p28
int16_t Clipped_Print_Integer(int16_t x, int16_t y, int16_t val)
{
    char buffer[LEN_TEMP_BUFFER];
    stu_itoa(val, buffer, 10);
    /* HACK */  return Clipped_Print(x, y, buffer);
}


// WZD s017p29
int16_t Clipped_Print_Long(int16_t x, int16_t y, int32_t val)
{
    char buffer[LEN_TEMP_BUFFER];
    stu_ltoa(val, buffer, 10);
    /* HACK */  return Clipped_Print(x, y, buffer);
}


// WZD s017p30
int16_t Clipped_Print_Right(int16_t x, int16_t y, char * string)
{
    int16_t next_x;
    int16_t string_len;
    string_len = Get_String_Width(string) - 1;
    next_x = Clipped_Print((x - string_len), y, string);
    return next_x;
}


// WZD s017p31
/*
    DNE in MoO2
Print_Centered()
    |-> Print()
        |-> Print_Display()
*/
int16_t Clipped_Print_Centered(int16_t x, int16_t y, char * string)
{
    int16_t next_x;
    int16_t string_len;
    string_len = Get_String_Width(string);
    next_x = Clipped_Print((x - (string_len / 2)), y, string);
    return next_x;
}


// WZD s017p32
int16_t Clipped_Print_Integer_Right(int16_t x, int16_t y, int16_t val)
{
    int16_t next_x;
    char buffer[10];
    stu_itoa(val, buffer, 10);
    next_x = Clipped_Print_Right(x, y, buffer);
    return next_x;
}


// WZD s017p33
int16_t Clipped_Print_Long_Right(int16_t x, int16_t y, int32_t val)
{
    int16_t next_x;
    char buffer[LEN_TEMP_BUFFER];
    stu_ltoa(val, buffer, 10);
    next_x = Clipped_Print_Right(x, y, buffer);
    return next_x;
}


// WZD s017p34
int16_t Print_Full(int16_t x, int16_t y, char * string, int16_t right_side)
{
    if(right_side < 0) { right_side = 0; }
    /* HACK */  return Print_Display(x, y, string, right_side);
}


// WZD s017p35
int16_t Print(int16_t x, int16_t y, char * string)
{
    /* HACK */  return Print_Display(x, y, string, ST_FALSE);
}


// WZD s017p36
int16_t Print_Display(int16_t x, int16_t y, char * string, int16_t full_flag)
{
    int16_t itr;
    uint16_t outline_style;
    outline_style = Far_Peek_Byte(font_style_data, FONT_HDR_POS_SHADOW_FLAG);
    if(outline_style != 0)
    {
        for(itr = 0; itr < COLOR_SET_COUNT; itr++)
        {
            Far_Poke_Byte(font_style_data, (FONT_HDR_POS_CURRENT_COLORS + itr), outline_color);
        }
        draw_alias_flag = ST_TRUE;
        if(outline_style != e_Font_Shadow_Up)
        {
            Print_String(x + 1, y + 1, string, ST_FALSE, full_flag);  // overdraw right + botton
            Print_String(x    , y + 1, string, ST_FALSE, full_flag);  // overdraw bottom
            Print_String(x + 1, y    , string, ST_FALSE, full_flag);  // overdraw right
        }
        if( outline_style != e_Font_Shadow_Down && outline_style != e_Font_Shadow_Heavy)
        {
            Print_String(x - 1, y    , string, ST_FALSE, full_flag);  // overdraw left
            Print_String(x - 1, y - 1, string, ST_FALSE, full_flag);  // overdraw left + top
            Print_String(x    , y - 1, string, ST_FALSE, full_flag);  // overdraw top
        }
        if(outline_style == e_Font_Shadow_Heavy || outline_style == e_Font_Shadow_Outline_Heavy)
        {
            Print_String(x + 2, y + 2, string, ST_FALSE, full_flag);
            Print_String(x + 1, y + 2, string, ST_FALSE, full_flag);
            Print_String(x + 2, y + 1, string, ST_FALSE, full_flag);
        }
        if(outline_style > e_Font_Shadow_Heavy)
        {
            Print_String(x + 1, y - 1, string, ST_FALSE, full_flag);  // overdraw right + top
            Print_String(x - 1, y + 1, string, ST_FALSE, full_flag);  // overdraw left + bottom
        }
        if(outline_style == e_Font_Shadow_Outline_Heavy)
        {
            Print_String(x + 2, y    , string, ST_FALSE, full_flag);
            Print_String(x    , y + 2, string, ST_FALSE, full_flag);
        }
        Set_Colors_On(Far_Peek_Byte(font_style_data, FONT_HDR_POS_CURRENT_COLOR_SET));
    }
    draw_alias_flag = ST_FALSE;
    /* HACK */  return Print_String(x, y, string, ST_TRUE, full_flag);
}


// WZD s017p37
/*
    handles text drawing control codes
    if the string contains non-printable ASCII values, other than '\0', behavior changes
        '\x01'  Set_Normal_Colors_On();
        '\x02'  Set_Highlight_Colors_On();
        '\x03'  Set_Special_Colors_On();
        '\x04'  Set_Highlight_Colors_On();

*/
int16_t Print_String(int16_t x, int16_t y, char * string, int16_t change_color_ok_flag, int16_t full_flag)
{
    int16_t str_idx;
    int16_t space_add;
    int16_t space_remainder;
    int16_t current_space;
    int16_t space_count;
    char character;
    uint16_t ptr;

    ptr = 0;

    print_xpos = x;
    print_ypos = y;

    if(full_flag != ST_FALSE)
    {
        current_space = 0;
        space_remainder = 0;
        str_idx = 0;
        space_count = 0;

        while(str_idx++)
        {
            if(string[str_idx] != '\x00') { break; }            /*  ASCII  00h  00d  NUL (null)                  */
            if(string[str_idx] != '\x0D') { break; }            /*  ASCII  0Dh  13d  CR (carriage return)        */
            if(string[str_idx] != '\x14') { break; }            /*  ASCII  14h  20d  DC4 (device control 4)      */
            if(string[str_idx] != '\x19') { break; }            /*  ASCII  15h  21d  NAK (negative acknowledge)  */
            if(string[str_idx] != '\x15') { break; }            /*  ASCII  19h  25d  EM (end of medium)          */
            if(string[str_idx] != '\x1D') { break; }            /*  ASCII  1Dh  29d  GS (group separator)        */
            if(string[str_idx] == '\x20') { space_count++; }    /*  ASCII  20h  32d  SPACE                       */
        }

        if(space_count == 0) { full_flag = ST_FALSE; }

        full_flag -= Get_String_Width(string);

        if(full_flag > 0)
        {
            // Warning	C4724	potential mod by 0	010_ReMoM	C:\STU\devel\ReMoM\MoX\src\Fonts.c	1883		
            // Warning	C4723	potential divide by 0	010_ReMoM	C:\STU\devel\ReMoM\MoX\src\Fonts.c	1884		
            // cant actually happen, because the full_flag guards against it
            if(space_count != 0) { space_remainder = (full_flag % space_count); }
            if(space_count != 0) { space_add = (full_flag / space_count); }
        }
        else
        {
            full_flag = ST_FALSE;
        }
    }

    while(string[ptr] != '\0')
    {
        character = string[ptr];

        switch(character)
        {
            case 1:  /* character == '\x01' */
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Normal_Colors_On(); }
            } break;
            case 2:  /* character == '\x02' */
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Highlight_Colors_On(); }
            } break;
            case 3:  /* character == '\x03' */
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Special_Colors_On(); }
            } break;
            case 4:  /* character == '\x04' */
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Highlight_Colors_On(); }
            } break;
            case 13:  /*  ASCII  0Dh  13d  CR (carriage return)        */
            case 20:  /*  ASCII  14h  20d  DC4 (device control 4)      */
            {
                print_ypos += Far_Peek_Word(font_style_data, FONT_HDR_POS_CURRENT_BASE_HEIGHT);
                print_xpos = x;
            } break;
            case 21:  /*  ASCII  15h  21d  NAK (negative acknowledge)  */
            {
                goto Done;
            } break;
            case 25:  /*  ASCII  19h  25d  EM (end of medium)          */
            case 29:  /*  ASCII  1Dh  29d  GS (group separator)        */
            {
                print_xpos = x + string[ptr+1];
                ptr++;
            } break;

        }

        if(draw_alias_flag != ST_FALSE) { print_xpos = Print_Character_No_Alias(print_xpos, print_ypos, character); }
        else { print_xpos = Print_Character(print_xpos, print_ypos, character); }

        if(full_flag != ST_FALSE)
        {
            if(character == 0x20)  /* ASCII SPACE 0x20 ' ' */
            {
                print_xpos += space_add;

                if(current_space < space_remainder) { print_xpos++; }
                current_space++;
            }
        }

        ptr++;
    }

Done:
    /* HACK */  return print_xpos;
}


// WZD s017p38
static void No_Print_Alias(void)
{
    draw_alias_flag = ST_TRUE;
}


// WZD s017p39
// MoO2: copies normal_colors into current_colors - 8 words
void Set_Normal_Colors_On(void)
{
    Set_Colors_On(0);
}


// WZD s017p40
// MoO2: copies highlight_colors into current_colors - 8 words
/*
    IDGI:  Dasm definitely looks like a *toggle*, but 'Name Starting City' doesn't work with it like that.
    MoO2 does not look like a *toggle*.
    Something must unset it somewhere else?
        ...in Print(), change_colors_ok_flag?
*/
void Set_Highlight_Colors_On(void)
{
    uint8_t current_color_set;
    current_color_set = Far_Peek_Byte(font_style_data, FONT_HDR_POS_CURRENT_COLOR_SET);
    if(current_color_set != 1) { Set_Colors_On(1); }
    else { Set_Colors_On(0); }
}


// WZD s017p41
// MoO2: copies special_colors into current_colors - 8 words
void Set_Special_Colors_On(void)
{
    uint8_t current_color_set;
    current_color_set = Far_Peek_Byte(font_style_data, FONT_HDR_POS_CURRENT_COLOR_SET);
    Set_Colors_On(2);
}


// WZD s017p42
// copies current color set colors into current_colors
void Set_Colors_On(int16_t color_set_idx)
{
    uint16_t color_set_offset;
    int16_t itr;
    color_set_offset = FONT_HDR_POS_COLOR_SETS_OFST + (color_set_idx * COLOR_SET_COUNT);
    for(itr = 0; itr < COLOR_SET_COUNT; itr += 2)
    {
        Far_Poke_Word(font_style_data, itr, Far_Peek_Word(font_style_data, (color_set_offset + itr)));
    }
    Far_Poke_Byte(font_style_data, FONT_HDR_POS_CURRENT_COLOR_SET, color_set_idx);
}



/*
MoO2
Module: fonts

... Disp_PSTR(), PSTRM(), PSTRS(), PSTR(), PSTRL(), PSTRU(), ...
all debug stuff
looks to be all Ken

MoO2 moved the Check_Release_Version() to Disp_PSTR(), removing it from all the wrapper functions.

MoO2 does not have the function that wraps Disp_PSTR() in Check_Release_Version().

*/

// WZD s017p43
/*
; draws a name-value pair using DBG_DrawTableCell if debug is enabled, or does nothing otherwise
*/
void PSTRM(int16_t x, int16_t y, int16_t val, char * string)
{
    char buffer[15] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t old_style = 0;
    int16_t old_color = 0;
    int16_t j = 0;
    int16_t i = 0;
    if(Check_Release_Version() != ST_TRUE)
    {
        i = 0;
        while(string[i++] != '\0') { }
        old_style = m_current_font_style;
        old_color = m_current_normal_color;
        Set_Font_Style(0, 0, ST_NULL, ST_NULL);
        Disp_PSTR(x, y, string);
        j = ((Get_String_Width(string) + 2) * 10);
        stu_itoa(val ,buffer, 10);
        Disp_PSTR((x + j + 1), y, buffer);
        Set_Font_Style(old_style, old_color, ST_NULL, ST_NULL);
    }
}


// WZD s017p44
/*
OON XREF: Debug_Print_Known_Spells()
*/
void Disp_PSTR_Debug(int16_t x, int16_t y, char * buffer)
{
    if(Check_Release_Version() != ST_TRUE)
    {
        Disp_PSTR(x, y, buffer);
    }
}


// WZD s017p45
void PSTRS(int16_t x, int16_t y, char * string)
{
    if(Check_Release_Version() != ST_TRUE)
    {
        far_strcpy(near_buffer, string);
        Disp_PSTR(x, y, near_buffer);
    }
}


// WZD s017p46
void ST_PSTR(int x, int y, int val)
{
    char buffer[15] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    if(Check_Release_Version() != ST_TRUE)
    {
        stu_itoa(val, buffer, 10);
        Disp_PSTR(x, y, buffer);
    }
}


// WZD s017p47
void PSTRL(int16_t x, int16_t y, int32_t val)
{
    char buffer[15] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    if(Check_Release_Version() != ST_TRUE)
    {
        stu_ltoa(val, buffer, 10);
        Disp_PSTR(x, y, buffer);
    }
}


// WZD s017p48
void PSTRU(int16_t x, int16_t y, uint32_t value)
{
    char buffer[15] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    uint32_t val = 0;
    if(Check_Release_Version() != ST_TRUE)
    {
// IDGI  mov     ax, [bp+value]
// IDGI  mov     [word ptr bp+val+2], 0
// IDGI  mov     [word ptr bp+val], ax
        val = value;
        stu_ultoa(val, buffer, 10);
        Disp_PSTR(x, y, buffer);
    }
}


// WZD s017p49
/*
; draws a table cell into both the display and draw
; segments using a base 10 by 10 cell size, black
; background, and the default palette colors of the
; first (smallest) font
*/
/*

*/
void Disp_PSTR(int16_t x, int16_t y, char * buffer)
{
    uint8_t * old_page = 0;
    int16_t old_y2 = 0;
    int16_t old_x2 = 0;
    int16_t old_y1 = 0;
    int16_t old_x1 = 0;
    int16_t old_style = 0;
    int16_t old_color = 0;
    old_page = current_video_page;
    x *= 10;  // Why?
    y *= 10;  // Why?
    old_x1 = screen_window_x1;
    old_y1 = screen_window_y1;
    old_x2 = screen_window_x2;
    old_y2 = screen_window_y2;
    Set_Window(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, SCREEN_YMAX);
    old_style = m_current_font_style;
    old_color = m_current_normal_color;
    Set_Font_Style(0, 0, ST_NULL, ST_NULL);
    Set_Page_On();
    Clipped_Fill((x - 3), (y - 3), (x + Get_String_Width(buffer) + 4), (y + Far_Peek_Byte(font_style_data, FONT_HDR_POS_HEIGHT) + 5), ST_TRANSPARENT);
    Clipped_Print((x + 1), (y + 1), buffer);
    Platform_Video_Update();
    Set_Page_Off();
    Clipped_Fill((x - 3), (y - 3), (x + Get_String_Width(buffer) + 4), (y + Far_Peek_Byte(font_style_data, FONT_HDR_POS_HEIGHT) + 5), ST_TRANSPARENT);
    Clipped_Print((x + 1), (y + 1), buffer);
    Set_Window(old_x1, old_y1, old_x2, old_y2);
    Set_Font_Style(old_style, old_color, ST_NULL, ST_NULL);
    current_video_page = old_page;
}


// WZD s017p50
// DNE in MoO2
/*
~ No Alias

; draws a string line into the draw segment, obeying
; any window limits set via VGA_SetDrawWindow, painting
; partial glyphs if necessary, using any font color
; selector bytes encountered in the text, and drawing
; outlines preset in the font header
; returns the next X coordinate to draw to
;
; unlike the other styled string functions, this one
; does not disable antialiasing for the outlines

looks like Print_Display()

Print()
    |-> Print_Display()
        |-> Print_String
            |-> Print_Character()
            |-> Print_Character_No_Alias()

So, ...
    not equivalent
    ¿ Print() vs. Print_Display() ?
        OON Print() hard codes full_flag to ST_FALSE
Here, ...
    Print() / Print_Display()
    includes hard-coded full_flag = ST_FALSE on every call to Clipped_Print_String()
    neither equivalent tp Print() or Print_Display()
    everywhere else calls Print(), so just Clipped_Print()

*/
int16_t Clipped_Print(int16_t x, int16_t y, char * string)
{
    int16_t itr;
    uint16_t outline_style;

    outline_style = Far_Peek_Byte(font_style_data, FONT_HDR_POS_SHADOW_FLAG);

    if(outline_style != 0)
    {
        for(itr = 0; itr < 16; itr++)
        {
            Far_Poke_Byte(font_style_data, (FONT_HDR_POS_CURRENT_COLORS + itr), outline_color);
        }
        
        if(outline_style != 2) /* Shadow_TopLeft */
        {
            Clipped_Print_String(x + 1, y + 1, string, ST_FALSE);  // overdraw right + botton
            Clipped_Print_String(x    , y + 1, string, ST_FALSE);  // overdraw bottom
            Clipped_Print_String(x + 1, y    , string, ST_FALSE);  // overdraw right
        }

        if( outline_style != 1 && outline_style != 3)  /* Shadow_BtmRight || Shadow_BtmRight_2px */
        {
            Clipped_Print_String(x - 1, y    , string, ST_FALSE);  // overdraw left
            Clipped_Print_String(x - 1, y - 1, string, ST_FALSE);  // overdraw left + top
            Clipped_Print_String(x    , y - 1, string, ST_FALSE);  // overdraw top
        }

        if(outline_style == 3 || outline_style == 5)  /* Shadow_BtmRight_2px || Outline_Plus_BR2px */
        {
            Clipped_Print_String(x + 2, y + 2, string, ST_FALSE);
            Clipped_Print_String(x + 1, y + 2, string, ST_FALSE);
            Clipped_Print_String(x + 2, y + 1, string, ST_FALSE);
        }

        if(outline_style > 3)  /* Shadow_BtmRight_2px */
        {
            Clipped_Print_String(x + 1, y - 1, string, ST_FALSE);  // overdraw right + top
            Clipped_Print_String(x - 1, y + 1, string, ST_FALSE);  // overdraw left + bottom
        }

        if(outline_style == 5)  /* Outline_Plus_BR2px */
        {
            Clipped_Print_String(x + 2, y    , string, ST_FALSE);
            Clipped_Print_String(x    , y + 2, string, ST_FALSE);
        }

        Set_Colors_On(Far_Peek_Byte(font_style_data, FONT_HDR_POS_CURRENT_COLOR_SET));
    }

    /* HACK */  return Clipped_Print_String(x, y, string, ST_TRUE);

}


// WZD s017p51
int16_t Clipped_Print_String(int16_t x, int16_t y, char * string, int16_t change_color_ok_flag)
{
    int16_t Switch_Char = 0;
    char character = 0;
    int16_t width = 0;
    int16_t height = 0;
    uint16_t ptr = 0;
    ptr = 0;
    print_xpos = x;
    print_ypos = y;
    height = Far_Peek_Word(font_style_data, FONT_HDR_POS_HEIGHT);
    if((y > screen_window_y2) || ((y + height) < screen_window_y1)) { return 0; }
    if(x > screen_window_x2) { return x; }
    width = Get_String_Width(string);
    if((x + width) < screen_window_x1) { return (x + width); }
    while(string[ptr] != '\0')
    {
        character = string[ptr];
        switch(character)
        {
            case 1:  /* character == '\x01' */  /* ASCII   1h  1d  SOH (start of heading)  */  /* sw_character_values[0] == character */
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Normal_Colors_On(); }
            } break;
            case 2:
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Highlight_Colors_On(); }
            } break;
            case 3:
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Special_Colors_On(); }
            } break;
            case 4:
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Highlight_Colors_On(); }
            } break;
            case 13:  /*  ASCII  0Dh  13d  CR (carriage return)        */
            {
                return print_xpos;
            } break;
            default:
            {
                print_xpos = Print_Clipped_Character(print_xpos, print_ypos, character);
            } break;
        }
        ptr++;
    }
    return print_xpos;
}


// WZD s017p52
int16_t Print_Clipped_Character(int16_t x, int16_t y, int16_t character)
{
    int16_t next_x;
    int16_t skip_x;
    int16_t height;
    int16_t width;
    int16_t spacing;
    int16_t char_num;
    int16_t skip_y;
    int16_t max_y;
    char_num = (character - 32);
    /* OGBUG accepts 32..126, but the fonts end at 125 ('~' has width 0 and no data) and Print_Character() rejects 126; a clipped '~' draws nothing but advances x by horizontal spacing, an unclipped one does not */
    if((char_num < 0) || (char_num > 94)) { return x; }
    height = font_header->height;
    spacing = font_header->current_horizontal_spacing;
    width = font_header->current_font_widths[char_num];
    if((x >= screen_window_x1) && ((x + width) <= screen_window_x2) && (y >= screen_window_y1) && ((y + height) <= screen_window_y2))
    {
        next_x = Print_Character(x, y, character);
    }
    else
    {
        next_x = x + width + spacing;
        if(x < screen_window_x1)
        {
            skip_x = screen_window_x1 - x;
            if(skip_x >= width) { return next_x; }
            x = screen_window_x1;
            width -= skip_x;
        }
        else
        {
            skip_x = 0;
        }
        if((x + width) > screen_window_x2)
        {
            width = (screen_window_x2 + 1) - x;
            if(width < 1) { return next_x; }
        }
        if(y < screen_window_y1)
        {
            skip_y = screen_window_y1 - y;
            y = screen_window_y1;
        }
        else
        {
            skip_y = 0;
        }
        max_y = ((y + height) > screen_window_y2) ? ((screen_window_y2 + 1) - y) : height;
        Print_Clipped_Letter(x, y, char_num, skip_x, width, skip_y, max_y);
    }
    return next_x;
}


// WZD s017p53
int16_t Get_Current_Font_Style(void)
{
    return m_current_font_style;
}


// WZD s017p54
int16_t Get_Current_Font_Color(void)
{
    return m_current_normal_color;
}


// WZD s017p55
int16_t Get_Current_Highlight_Color(void)
{
    return m_current_highlight_color;
}


// WZD s017p56
int16_t Get_Current_Special_Color(void)
{
    return m_current_special_color;
}


// WZD s017p57
void Copy_Far_String(int offset, char * src)
{
    far_strcpy((char *)&near_buffer[offset], src);
}


// WZD s017p58
int16_t Get_Font_Vertical_Spacing(void)
{
    int16_t vertical_spacing;
    vertical_spacing = (Far_Peek_Byte(font_style_data, FONT_HDR_POS_CURRENT_BASE_HEIGHT) - Far_Peek_Word(font_style_data, FONT_HDR_POS_HEIGHT));
    return vertical_spacing;
}


// WZD s017p59
/*
; trims white space from the beginning and end of the passed string
*/
void Trim(char * string)
{
    int16_t Trailing_Space;
    int16_t itr1;
    int16_t itr2;

    itr1 = 0;
    while(string[itr1] == ' ') { itr1++; }

    /* asm seg017 Trim: `push string + itr1; push string; call strcpy` - memmove because the overlapping strcpy() is undefined behaviour in C (Borland's copies forward) */
    memmove(string, &string[itr1], (strlen(&string[itr1]) + 1));

    itr2 = 0;
    Trailing_Space = ST_UNDEFINED;

    /* OGBUG  Trailing_Space is set at every space and reset at every other character, so it ends at the LAST space of a trailing run, not the first: only one trailing space is removed ("Abc   " becomes "Abc  ") */
    while(string[itr2] != '\0')
    {
        if(string[itr2] == ' ') { Trailing_Space = itr2; }
        else { Trailing_Space = ST_UNDEFINED; }
        itr2++;
    }

    if(Trailing_Space != ST_UNDEFINED) { string[Trailing_Space] = '\0'; }

}


// WZD s017p60
/*
Meh. Return type is void in MoO2, so HACK might be wrong here.
*/
int16_t Print_To_Bitmap(int16_t x, int16_t y, char * string, SAMB_ptr bitmap)
{
    /* HACK */  return Print_Display_To_Bitmap(x, y, string, 0, bitmap);
}


// WZD s017p61
int16_t Print_Display_To_Bitmap(int16_t x, int16_t y, char * string, int16_t full_flag, SAMB_ptr bitmap)
{
    int16_t itr;
    int16_t outline_style;

    outline_style = Far_Peek_Byte(font_style_data, FONT_HDR_POS_SHADOW_FLAG);

    if(outline_style != 0)
    {
        for(itr = 0; itr < 16; itr++)
        {
            Far_Poke_Byte(font_style_data, (FONT_HDR_POS_CURRENT_COLORS + itr), outline_color);
        }
        draw_alias_flag = ST_TRUE;
        
        if(outline_style != 2) /* Shadow_TopLeft */
        {
            Print_String_To_Bitmap(x + 1, y + 1, string, ST_FALSE, full_flag, bitmap);  // overdraw right + botton
            Print_String_To_Bitmap(x    , y + 1, string, ST_FALSE, full_flag, bitmap);  // overdraw bottom
            Print_String_To_Bitmap(x + 1, y    , string, ST_FALSE, full_flag, bitmap);  // overdraw right
        }

        if( outline_style != 1 && outline_style != 3)  /* Shadow_BtmRight || Shadow_BtmRight_2px */
        {
            Print_String_To_Bitmap(x - 1, y    , string, ST_FALSE, full_flag, bitmap);  // overdraw left
            Print_String_To_Bitmap(x - 1, y - 1, string, ST_FALSE, full_flag, bitmap);  // overdraw left + top
            Print_String_To_Bitmap(x    , y - 1, string, ST_FALSE, full_flag, bitmap);  // overdraw top
        }

        if(outline_style == 3 || outline_style == 5)  /* Shadow_BtmRight_2px || Outline_Plus_BR2px */
        {
            Print_String_To_Bitmap(x + 2, y + 2, string, ST_FALSE, full_flag, bitmap);
            Print_String_To_Bitmap(x + 1, y + 2, string, ST_FALSE, full_flag, bitmap);
            Print_String_To_Bitmap(x + 2, y + 1, string, ST_FALSE, full_flag, bitmap);
        }

        if(outline_style > 3)  /* Shadow_BtmRight_2px */
        {
            Print_String_To_Bitmap(x + 1, y - 1, string, ST_FALSE, full_flag, bitmap);  // overdraw right + top
            Print_String_To_Bitmap(x - 1, y + 1, string, ST_FALSE, full_flag, bitmap);  // overdraw left + bottom
        }

        if(outline_style == 5)  /* Outline_Plus_BR2px */
        {
            Print_String_To_Bitmap(x + 2, y    , string, ST_FALSE, full_flag, bitmap);
            Print_String_To_Bitmap(x    , y + 2, string, ST_FALSE, full_flag, bitmap);
        }

        Set_Colors_On(Far_Peek_Byte(font_style_data, FONT_HDR_POS_CURRENT_COLOR_SET));
    }

    /* HACK */  return Print_String_To_Bitmap(x, y, string, ST_TRUE, full_flag, bitmap);

}


// WZD s017p62
int16_t Print_String_To_Bitmap(int16_t x, int16_t y, char * string, int16_t change_color_ok_flag, int16_t full_flag, SAMB_ptr bitmap)
{
    int16_t str_idx;
    int16_t space_add;
    int16_t space_remainder;
    int16_t current_space;
    int16_t space_count;
    char character;
    uint16_t ptr;

    ptr = 0;

    print_xpos = x;
    print_ypos = y;

    if(full_flag != ST_FALSE)
    {
        current_space = 0;
        space_remainder = 0;
        str_idx = 0;
        space_count = 0;

        while(str_idx++)
        {
            if(string[str_idx] != '\x00') { break; }            /*  ASCII  00h  00d  NUL (null)                  */
            if(string[str_idx] != '\x0D') { break; }            /*  ASCII  0Dh  13d  CR (carriage return)        */
            if(string[str_idx] != '\x14') { break; }            /*  ASCII  14h  20d  DC4 (device control 4)      */
            if(string[str_idx] != '\x19') { break; }            /*  ASCII  15h  21d  NAK (negative acknowledge)  */
            if(string[str_idx] != '\x15') { break; }            /*  ASCII  19h  25d  EM (end of medium)          */
            if(string[str_idx] != '\x1D') { break; }            /*  ASCII  1Dh  29d  GS (group separator)        */
            if(string[str_idx] == '\x20') { space_count++; }    /*  ASCII  20h  32d  SPACE                       */
        }

        if(space_count == 0) { full_flag = ST_FALSE; }

        full_flag -= Get_String_Width(string);

        // Warning	C4724	potential mod by 0	010_ReMoM	C:\STU\devel\ReMoM\MoX\src\Fonts.c	1883		
        // Warning	C4723	potential divide by 0	010_ReMoM	C:\STU\devel\ReMoM\MoX\src\Fonts.c	1884		
        // cant actually happen, because the full_flag guards against it
        if(full_flag > 0)
        {
            if(space_count != 0) { space_remainder = (full_flag % space_count); }
            if(space_count != 0) { space_add = (full_flag / space_count); }
        }
        else
        {
            full_flag = ST_FALSE;
        }
    }

    while(string[ptr] != '\0')
    {
        character = string[ptr];

        switch(character)
        {
            case 1:  /* character == '\x01' */  /* ASCII   1h  1d  SOH (start of heading)  */  /* sw_character_values[0] == character */
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Normal_Colors_On(); }
            } break;
            case 2:
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Highlight_Colors_On(); }
            } break;
            case 3:
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Special_Colors_On(); }
            } break;
            case 4:
            {
                if(change_color_ok_flag != ST_FALSE) { Set_Highlight_Colors_On(); }
            } break;
            case 13:  /*  ASCII  0Dh  13d  CR (carriage return)        */
            case 20:  /*  ASCII  14h  20d  DC4 (device control 4)      */
            {
                print_ypos += Far_Peek_Word(font_style_data, FONT_HDR_POS_CURRENT_BASE_HEIGHT);
                print_xpos = x;
            } break;
            case 21:  /*  ASCII  15h  21d  NAK (negative acknowledge)  */
            {
                goto Done;
            } break;
            case 25:  /*  ASCII  19h  25d  EM (end of medium)          */
            case 29:  /*  ASCII  1Dh  29d  GS (group separator)        */
            {
                print_xpos = x + string[ptr+1];
                ptr++;
            } break;

        }

        print_xpos = Print_Character_To_Bitmap(print_xpos, print_ypos, character, bitmap);

        if(full_flag != ST_FALSE)
        {
            if(character == 0x20)  /* ASCII SPACE 0x20 ' ' */
            {
                print_xpos += space_add;

                if(current_space < space_remainder) { print_xpos++; }
                current_space++;
            }
        }

        ptr++;
    }

Done:
    return print_xpos;
}


// WZD s017p63
int16_t Print_Right_To_Bitmap(int16_t x, int16_t y, char * string, SAMB_ptr bitmap)
{
    int16_t next_x = 0;
    int16_t string_len = 0;
    string_len = (Get_String_Width(string) - 1);
    next_x = Print_To_Bitmap((x - string_len), y, string, bitmap);
    return next_x;
}


// WZD s017p64
int16_t Print_Centered_To_Bitmap(int16_t x, int16_t y, char * string, SAMB_ptr bitmap)
{
    int16_t next_x = 0;
    int16_t string_len = 0;
    string_len = Get_String_Width(string);
    next_x = Print_To_Bitmap((x - (string_len / 2)), y, string, bitmap);
    return next_x;
}


// WZD s017p65
int16_t Print_Full_To_Bitmap(int16_t x, int16_t y, char * string, int16_t right_side, SAMB_ptr bitmap)
{
    SETMIN(right_side, 0);
    /* HACK */  return Print_Display_To_Bitmap(x, y, string, right_side, bitmap);
}


// WZD s017p66
int16_t Print_To_Bitmap_Far(int16_t x, int16_t y, char * string, SAMB_ptr bitmap)
{
    far_strcpy(near_buffer, string);
    /* HACK */  return Print_To_Bitmap(x, y, near_buffer, bitmap);
}


// WZD s017p67
/* OGBUG: dead code -- no caller */
int16_t Print_Right_To_Bitmap_Far(int16_t x, int16_t y, char * string, SAMB_ptr bitmap)
{
    far_strcpy(near_buffer, string);
    /* HACK */  return Print_Right_To_Bitmap(x, y, near_buffer, bitmap);
}


// WZD s017p68
/* OGBUG: dead code -- no caller */
int16_t Print_Centered_To_Bitmap_Far(int16_t x, int16_t y, char * string, SAMB_ptr bitmap)
{
    far_strcpy(near_buffer, string);
    /* HACK */  return Print_Centered_To_Bitmap(x, y, near_buffer, bitmap);
}


// WZD s017p69
/* OGBUG: dead code -- no caller */
int16_t Print_Full_To_Bitmap_Far(int16_t x, int16_t y, char * string, int16_t right_side, SAMB_ptr bitmap)
{
    far_strcpy(near_buffer, string);
    /* HACK */  return Print_Full_To_Bitmap(x, y, near_buffer, right_side, bitmap);
}



/*
    WIZARDS.EXE  seg018
*/
/*
    Assembly Code
        Register Variables
            DS  font_style_data:
            SI  
            ES  Screen Page Scan-Line Offset
            BX  start x
            DX  character width
        Code Segment Variables
            next_x
            skip_x
            width

            Print_Character
                mov ax, [bp+x]
                mov [cs:_CS_skip_x], ax
                ...
                mov     bx, [bp+char_num]
                sub     bx, 32                          ; map char from 32-126 to 0-96
                mov     dl, [bx+s_FONT_HEADER.current_font_widths]
                xor     dh, dh
                mov     ax, [ds:s_FONT_HEADER.current_horizontal_spacing]
                add     ax, dx
                add     ax, [cs:_CS_skip_x]
                mov     [cs:_CS_next_x], ax

            Print_Character_ASM_
                mov [cs:_CS_width], dx


*/
// WZD seg018:0000  Font_ColorIndex_2 dw 0            
// WZD seg018:0002  Font_ColorIndex_3 dw 0            
// WZD seg018:0004  current_font_syle dw 0            
// WZD seg018:0006  _CS_skip_x dw 0                   
// WZD seg018:0008  _CS_height dw 0                   
// WZD seg018:000A  _CS_next_x dw 0                   
// WZD seg018:000C  _CS_bitmap_start dw 0             
// WZD seg018:000E  _CS_width dw 0                    
// WZD seg018:0010  VGA_GlyphDraw_VTrim dw 0          
// WZD seg018:0012  VGA_GlyphDraw_FHgt dw 0           
// WZD seg018:0014  VGA_GlyphDraw_DHgt dw 0           
// WZD seg018:0016  VGA_GlyphDraw_Top dw 0            
// WZD seg018:0018  VGA_GlyphDraw_Buffer db 50h dup(0)
int16_t _CS_skip_x;
int16_t _CS_height;
int16_t _CS_next_x;
byte_ptr _CS_bitmap_start;
int16_t _CS_width;

int16_t _CS_skip_y;
int16_t _CS_max_y;
int16_t _CS_draw_height;
byte_ptr _CS_screen_start;
uint8_t _CS_glyph_buffer[80];

// WZD s018p01
/*
    sets font style
    sets color1 as current & normal colors
    sets color2 as highlight colors
    sets color3 as special colors
16 color blocks  {0,...,15}

Draw_Settings_Screen()
    Set_Font_Style_Shadow_Down(2, 2, 45, ST_NULL);
    ~== Set_Font_Style_Shadow_Down(2, 2, 45, 0);
    ...
    Set_Remap_Font_Style(3, &colors[0]);
    Set_Font_Style_Shadow_Down(3, 15, 45, ST_NULL);

style num
    0 ¿ narrow font style ?  used when GP/MP are too wide  >19999
    1 ¿ normal font style ?
    5 fancy script, used for overland spell cast animation

*/
void Set_Font_Style(int16_t font_idx, int16_t color1, int16_t color2, int16_t color3)
{
    int16_t itr = 0;

    /*
        OGBUG:
            53 WIZARDS call sites push only three words 
            (e.g. Lair_Confirm_Popup, Confirmation_Box: 15, 4, 4), 
            so color3 is whatever word lies on the caller's stack, kept when < 16 (else 0);
            ReMoM's call sites pass ST_NULL there
    */
    color1 = ((uint16_t)color1 < COLOR_SET_COUNT) ? color1 : 0;
    color2 = ((uint16_t)color2 < COLOR_SET_COUNT) ? color2 : 0;
    color3 = ((uint16_t)color3 < COLOR_SET_COUNT) ? color3 : 0;

    m_current_font_style = font_idx;
    m_current_normal_color = color1;
    m_current_highlight_color = color2;
    m_current_special_color = color3;

    for(itr = 0; itr < COLOR_SET_COUNT; itr++)
    {
        font_style_data[(FONT_HDR_POS_CURRENT_COLORS + itr)] = font_colors[((color1 * COLOR_SET_COUNT) + itr)];  // /*  00 */ uint8_t  current_colors[16];
    }

    for(itr = 0; itr < COLOR_SET_COUNT; itr++)
    {
        font_style_data[(FONT_HDR_POS_NORMAL_COLORS + itr)] = font_colors[((color1 * COLOR_SET_COUNT) + itr)];   // /*  14 */ uint8_t  normal_colors[16];
    }

    for(itr = 0; itr < COLOR_SET_COUNT; itr++)
    {
        font_style_data[(FONT_HDR_POS_HIGHLIGHT_COLORS + itr)] = font_colors[((color2 * COLOR_SET_COUNT) + itr)];
    }

    for(itr = 0; itr < COLOR_SET_COUNT; itr++)
    {
        font_style_data[(FONT_HDR_POS_SPECIAL_COLORS + itr)] = font_colors[((color3 * COLOR_SET_COUNT) + itr)];
    }

    font_header->height = font_header->base_height[font_idx];

    font_header->current_vertical_spacing = font_header->vertical_spacing[font_idx];

    // font_header->current_base_height = font_header->height;
    font_header->current_base_height = font_header->current_vertical_spacing + font_header->height;  /* CLAUDE  asm: `lodsw` vertical_spacing, `stosw`, `add ax, [ds:s_FONT_HEADER.height]`, `stosw` to current_base_height */

    font_header->current_horizontal_spacing = font_header->horizontal_spacing[font_idx];

    font_header->shadow_flag = ST_FALSE;

    for(itr = 0; itr < 96; itr++)
    {
        font_header->current_font_widths[itr] = font_header->font_widths[((font_idx * 96) + itr)];
    }

    for(itr = 0; itr < 96; itr++)
    {
        font_header->current_data_offsets[itr] = font_header->data_offsets[((font_idx * 96) + itr)];
    }

}


// WZD s018p02
int16_t Print_Character(int16_t x, int16_t y, int16_t char_num)
{
    int16_t width;
    byte_ptr font_data_offset;
    _CS_skip_x = x;
    if(char_num >= 32 && char_num < 126)
    {
        char_num = char_num - 32;
        _CS_next_x = _CS_skip_x;
        _CS_next_x += font_header->current_horizontal_spacing;
        _CS_next_x += font_header->current_font_widths[char_num];
        width = font_header->current_font_widths[char_num];
        font_data_offset = (font_style_data + font_header->current_data_offsets[char_num]);
        Print_Character_ASM(x, y, width, font_data_offset);
        return _CS_next_x;
    }
    else
    {
        return _CS_skip_x;
    }
}


// WZD s018p03
int16_t Print_Character_No_Alias(int16_t x, int16_t y, int16_t char_num)
{
    int16_t width;
    byte_ptr font_data_offset;

    _CS_skip_x = x;

    if(char_num >= 32 && char_num < 126)
    {
        char_num = char_num - 32;

        _CS_next_x = _CS_skip_x;
        _CS_next_x += font_header->current_horizontal_spacing;
        _CS_next_x += font_header->current_font_widths[char_num];

        width = font_header->current_font_widths[char_num];
        font_data_offset = (font_style_data + font_header->current_data_offsets[char_num]);

        Print_Character_No_Alias_ASM(x, y, width, font_data_offset);

        return _CS_next_x;
    }
    else
    {
        return _CS_skip_x;
    }

}


// WZD s018p04
int16_t Print_Character_To_Bitmap(int16_t x, int16_t y, uint8_t char_num, SAMB_ptr bitmap)
{
    int16_t width;
    byte_ptr font_data_offset;
    byte_ptr bitmap_pos;
    uint8_t font_data_byte;
    uint8_t skip_count;
    uint8_t repeat_count;
    uint8_t color_index;
    uint8_t palette_index;
    int16_t DBG_width;
    byte_ptr DBG_bitmap_pos;

    _CS_next_x = x;

    _CS_height = FLIC_GET_HEIGHT(bitmap);

    if((char_num >= 32) && (char_num < 126))
    {

        bitmap_pos = ((bitmap + SZ_PARAGRAPH_B) + ((x * _CS_height) + y));
        DBG_bitmap_pos = bitmap_pos;

        _CS_skip_x = x;

        char_num = char_num - 32;

        width = font_header->current_font_widths[char_num];
        DBG_width = width;

        _CS_next_x = _CS_skip_x;
        _CS_next_x += width;
        _CS_next_x += font_header->current_horizontal_spacing;

        font_data_offset = (font_style_data + font_header->current_data_offsets[char_num]);

// BEGIN:  ~== Print_Character_ASM()
        _CS_bitmap_start = bitmap_pos;
        while(width)
        {
            font_data_byte = *font_data_offset++;
            if((font_data_byte & 0x80) == 0)
            {
                repeat_count = ((font_data_byte & 0xF0) >> 4);
                while(repeat_count--)
                {
                    color_index = (font_data_byte & 0x0F);
                    palette_index = font_header->current_colors[color_index];
                    *bitmap_pos++ = palette_index;
                }
            }
            /* Type: skip */
            else if((font_data_byte & 0x7F) != 0)
            {
                skip_count = (font_data_byte & 0x7F);
                bitmap_pos += skip_count;
            }
            /* Type: end/skip column */
            else
            {
                bitmap_pos = _CS_bitmap_start;
                bitmap_pos += _CS_height;
                _CS_bitmap_start = bitmap_pos;
                width--;
                assert(_CS_bitmap_start == (DBG_bitmap_pos + ((DBG_width - width) * _CS_height)));
            }

        }
// END:  ~== Print_Character_ASM()

        return _CS_next_x;

    }

    return _CS_next_x;

}


// WZD s018p05
void Print_Character_ASM(int16_t x_start, int16_t y_start, int16_t width, byte_ptr font_data_offset)
{
    byte_ptr screen_start;
    byte_ptr screen_pos;
    uint8_t font_data_byte;
    uint8_t skip_count;
    uint8_t repeat_count;
    uint8_t color_index;
    uint8_t palette_index;

    screen_start = current_video_page + ((y_start * SCREEN_WIDTH) + x_start);

    screen_pos = screen_start;
    while(width)
    {

        font_data_byte = *font_data_offset++;

        /* Type: end/skip column */
        if(font_data_byte == 0x80)
        {
            width--;
            screen_start++;
            screen_pos = screen_start;
            continue;
        }

        /* Type: skip */
        if((font_data_byte & 0x80) != 0 && (font_data_byte & 0x7F) != 0)
        {
            skip_count = (font_data_byte & 0x7F);

            while(skip_count--)
            {
                screen_pos += SCREEN_WIDTH;
            }
        }

        // @@Nay_Negative
        if((font_data_byte & 0x80) == 0)
        {
            repeat_count = ((font_data_byte & 0xF0) >> 4);

            while(repeat_count--)
            {
                color_index = (font_data_byte & 0x0F);

                // *screen_pos = font_header->current_colors[color_index];
                // FTW palette_index = font_header->current_colors[color_index];
                palette_index = GET_1B_OFS(font_style_data,FONT_HDR_POS_CURRENT_COLORS + color_index);

                *screen_pos = palette_index;

                screen_pos += SCREEN_WIDTH;
            }
        }
    }

}


// WZD s018p06
/*

*/
void Print_Character_No_Alias_ASM(int16_t x_start, int16_t y_start, int16_t width, byte_ptr font_data_offset)
{
    byte_ptr screen_start;
    byte_ptr screen_pos;
    uint8_t font_data_byte;
    uint8_t skip_count;
    uint8_t repeat_count;
    uint8_t color_index;
    uint8_t palette_index;

    screen_start = current_video_page + ((y_start * SCREEN_WIDTH) + x_start);

    screen_pos = screen_start;
    while(width)
    {
        font_data_byte = *font_data_offset++;

        /* Type: end/skip column */
        if(font_data_byte == 0x80)
        {
            width--;
            screen_start++;
            screen_pos = screen_start;
            continue;
        }

        /* Type: skip */
        if((font_data_byte & 0x80) != 0 && (font_data_byte & 0x7F) != 0)
        {
            skip_count = (font_data_byte & 0x7F);

            while(skip_count--)
            {
                screen_pos += SCREEN_WIDTH;
            }
        }

        // @@Nay_Negative
        if((font_data_byte & 0x80) == 0)
        {
            repeat_count = ((font_data_byte & 0xF0) >> 4);

            if((font_data_byte & 0x0F) == 0)
            {
                screen_pos += SCREEN_WIDTH;
            }
            else
            {
                while(repeat_count--)
                {
                    color_index = (font_data_byte & 0x0F);

                    palette_index = font_header->current_colors[color_index];

                    *screen_pos = palette_index;
                    screen_pos += SCREEN_WIDTH;
                }
            }
        }
    }

}


// WZD s018p07
int16_t Get_String_Width(char * string)
{
    int16_t pos;
    int16_t width;
    int16_t char_num = 0;
    int16_t horizontal_spacing;

    pos = 0;
    width = 0;

    // MoM - ASM: horizontal_spacing
    // horizontal_spacing = font_style_data[72];
    horizontal_spacing = GET_2B_OFS(font_style_data,FONT_HDR_POS_CURRENT_HORIZONTAL_SPACING);


Next_Char:
    char_num = string[pos++];  // ~== LODSB

    char_num -= 32;  // subtract the offset to the first printable character to get the index into the font data tables

    // Non-Printable Character
    if(char_num < 0)
    {
        char_num += 32;
        if(char_num == 0)        /* ASCII  00h  00d  NUL (null) */
        {
            goto Done;
        }
        else if(char_num == 13)  /* ASCII  0Dh  13d  CR (carriage return) */
        {
            goto Done;
        }
        else if(char_num == 20)  /* ASCII  14h  20d  DC4 (device control 4) */
        {
            goto Done;
        }
        else if(char_num == 21)  /* ASCII  15h  21d  NAK (negative acknowledge) */
        {
            goto Done;
        }
        else if(char_num == 25)  /* ASCII  19h  25d  EM (end of medium) */
        {
            goto Done;
        }
        else if(char_num == 29)  /* ASCII  1Dh  29d  GS (group separator) */
        {
            goto Done;
        }
        else
        {
            goto Next_Char;
        }
    }

    if(char_num - 94 > 0) { goto Next_Char; }

    // width = width + font_style_data[74 + char_num];

    // width += GET_1B_OFS(font_style_data,FONT_HDR_POS_CURRENT_FONT_WIDTHS + char_num);
    width += font_header->current_font_widths[char_num];
    width += horizontal_spacing;  // MoO2:    ax, font_header.current_horizontal_spacing

goto Next_Char;


Done:
    width -= horizontal_spacing;  // remove the extra one that was added to the last character

    return width;
}



// WZD s018p08
/*
    draws font character char_num at (x, y), with its first skip_x columns and its top skip_y rows cut off, width columns wide and down to row max_y
    unlike the other character printers, it returns nothing
*/
void Print_Clipped_Letter(int16_t x, int16_t y, int16_t char_num, int16_t skip_x, int16_t width, int16_t skip_y, int16_t max_y)  /* asm: mov bx, [bp+arg_4] / shl bx, 1 -- a word */
{
    byte_ptr font_data_offset = 0;
    font_data_offset = (font_style_data + font_header->current_data_offsets[char_num]);
    while(skip_x)
    {
        if(*font_data_offset++ == 0x80) { skip_x--; }
    }
    _CS_skip_y = skip_y;
    _CS_max_y = max_y;
    _CS_draw_height = (max_y - skip_y);
    _CS_width = width;
    _CS_screen_start = current_video_page + (y * SCREEN_WIDTH);
    Print_Clipped_Letter_ASM(x, font_data_offset);

// mov     [cs:VGA_GlyphDraw_VTrim], ax
// mov     [cs:VGA_GlyphDraw_FHgt], cx
// sub     cx, ax
// mov     [cs:VGA_GlyphDraw_DHgt], cx
// mov     [cs:_CS_width], dx
// mov     ax, es
// mov     [cs:VGA_GlyphDraw_Top], ax

// VGA_GlyphDraw_VTrim = skip_y
// VGA_GlyphDraw_FHgt = max_y
// VGA_GlyphDraw_DHgt = (max_y - skip_y)
// _CS_width = width
// VGA_GlyphDraw_Top = current_video_page + (y * SCREEN_WIDTH)

}


// WZD s018p09
/*
draws a partial font glyph into the draw segment
requires the following setup beforehand:
  ds:si = character glyph data pointer
  es = segment of the top scan line
  ax = top lines to trim
  bx = X pixel position
  cx = original font height
  dx = character width

font format - glyph_width columns, for each column
  sign bit: skip if set, dots if not
    can skip up to 127 pixels, 0 ($80) is next col
  otherwise bits 0-3: font color, 4-6: repeat count
    can repeat up to 7 pixels in up to 16 colors
*/
void Print_Clipped_Letter_ASM(int16_t x_start, byte_ptr font_data_offset)
{
    int16_t  itr = 0;
    uint8_t * ptr_glyhp_buffer = 0;
    uint8_t font_data_byte = 0;
    uint16_t repeat_count = 0;
    uint8_t color_index = 0;
    uint8_t palette_index = 0;
    uint8_t skip_count = 0;
    int16_t draw_height = 0;
    byte_ptr screen_start = 0;
    byte_ptr screen_pos = 0;
    uint8_t glyph_buffer_byte = 0;

    while(_CS_width)
    {

        // DEDU  Is there a reason why this is done on every iteration?
        /* CLAUDE */  /* yes: each pass decodes one glyph column into _CS_glyph_buffer, a skip run leaves rows unwritten, and the copy below treats 0xFF as transparent -- so it is refilled per column */
        for(itr = 0; itr < _CS_max_y; itr++)
        {
            _CS_glyph_buffer[itr] = 0xFF;
        }

        ptr_glyhp_buffer = &_CS_glyph_buffer[0];

        font_data_byte = *font_data_offset++;

        if(!(font_data_byte & 0x80))
        {
            repeat_count = (font_data_byte >> 4);
            color_index = (font_data_byte & 0x0F);
            palette_index = font_style_data[color_index];
            while(repeat_count--)
            {
                // ES:DI++ = palette_index;
                // ES = screen_start = current_video_page + (y_start * SCREEN_WIDTH)
                // DS = ptr_glyhp_buffer = &_CS_glyph_buffer[0]
                *ptr_glyhp_buffer++ = palette_index;
            }

        }
        else if(font_data_byte & 0x7f)
        {
            skip_count = (font_data_byte & 0x7F);
            ptr_glyhp_buffer += skip_count;
        }
        else
        {
            break;
        }


        /*
            BEGIN:  copy glyph buffer to screen
        */
        // screen_start = current_video_page + ((y_start * SCREEN_WIDTH) + x_start);
        // screen_pos = screen_start;
        screen_pos = _CS_screen_start + x_start;
        ptr_glyhp_buffer = &_CS_glyph_buffer[0];
        draw_height = _CS_draw_height;
        while(draw_height--)
        {
            glyph_buffer_byte = *ptr_glyhp_buffer++;
            screen_pos++;
            if(glyph_buffer_byte != 0xFF)
            {
                screen_pos--;
                *screen_pos++ = glyph_buffer_byte;
            }
            screen_pos += SCREEN_WIDTH;  // same column, one pixel down
        }
        /*
            END:  copy glyph buffer to screen
        */

        _CS_width--;
    }

}



/*
    WIZARDS.EXE  seg019
*/

// WZD s019p01  Print_Paragraph()
// WZD s019p02
// WZD s019p03
// WZD s019p04
// WZD s019p05
// WZD s019p06
// WZD s019p07
// WZD s019p08
// WZD s019p09  Set_Paragraph_Exclusion_Picture()
// WZD s019p10  Remove_Paragraph_Marks()


// WZD s019p11
int16_t Get_Font_Height(void)
{
    int16_t font_height;
    font_height = Far_Peek_Word(font_style_data, FONT_HDR_POS_HEIGHT);
    return font_height;
}


// WZD s019p12
/* The widest of the current font's 96 glyphs, plus its horizontal spacing. */
/* OGBUG: dead code -- no caller */
int16_t Get_Font_Max_Width(void)
{
    int16_t glyph_width = 0;
    int16_t widest = 0;
    int16_t itr = 0;
    widest = 0;
    for(itr = 0; itr < 96; itr++)
    {
        glyph_width = ((struct s_FONT_HEADER *)font_style_data)->current_font_widths[itr];
        if(glyph_width > widest) { widest = glyph_width; }
    }
    widest += (uint8_t)((struct s_FONT_HEADER *)font_style_data)->current_horizontal_spacing;
    return widest;
}


// WZD s019p13


// WZD s019p14
/* Allocate_Paragraph_Lines(), in paragrph.c */



/*
    WIZARDS.EXE  seg020
*/

// WZD s020p01
/*
    loads palette entry from FONTS.LBX (entry + 2) into palette_block, points font_colors, mouse_palette and remap_colors into it, and copies colors start_color..end_color (all 256 for ST_UNDEFINED) into current_palette, flagging each that changed
*/
void Load_Palette(int16_t entry, int16_t start_color, int16_t end_color)
{
    int16_t color_count = 0;
    int16_t color_start = 0;
    int16_t itr = 0;

    TRACE_ENTER();

    /* palette 0 comes from the copy of FONTS.LBX entry 2 built into ReMoM, when there is one */
    if((entry == 0) && (FONTS_LBX_ENTRY_2_SIZE > 0))
    {
        palette_data = palette_block + 16;
        SA_SET_USED(palette_block, (1 + (FONTS_LBX_ENTRY_2_SIZE / SZ_PARAGRAPH_B) + 1));
        memcpy(palette_data, &FONTS_LBX_ENTRY_2, FONTS_LBX_ENTRY_2_SIZE);
    }
    else
    {
        palette_data = Far_Reload(font_name, entry + 2, palette_block);
    }

    // font_colors = (palette_data + (16 * (48)));  // 768
    font_colors = &palette_data[768];

    palette_spare = (font_colors + 256);

    mouse_palette = (palette_spare + 256);

    // 5376 - 1280 = 4096
    // CURSOR_WIDTH == 16; CURSOR_HEIGHT == 16
    // 16 * 16 = 256
    // 4096 / 256 = 16
    
    // array of 24 color fractions (B-G-R-Percent)
    // used to set shaded replacement colors for each color index
    remap_colors = (mouse_palette + 4096);

    if(start_color == ST_UNDEFINED)
    {
        color_start = 0;
        color_count = 256;
    }
    else
    {
        color_start = start_color;
        color_count = (end_color - start_color) + 1;
    }

    for(itr = 0; itr < color_count; itr++)
    {
        if(palette_data[(((color_start + itr) * 3) + 0)] != current_palette[(((color_start + itr) * 3) + 0)]) { palette_flags[(color_start + itr)] = ST_TRUE; }
        current_palette[(((color_start + itr) * 3) + 0)] = palette_data[(((color_start + itr) * 3) + 0)];
        if(palette_data[(((color_start + itr) * 3) + 1)] != current_palette[(((color_start + itr) * 3) + 1)]) { palette_flags[(color_start + itr)] = ST_TRUE; }
        current_palette[(((color_start + itr) * 3) + 1)] = palette_data[(((color_start + itr) * 3) + 1)];
        if(palette_data[(((color_start + itr) * 3) + 2)] != current_palette[(((color_start + itr) * 3) + 2)]) { palette_flags[(color_start + itr)] = ST_TRUE; }
        current_palette[(((color_start + itr) * 3) + 2)] = palette_data[(((color_start + itr) * 3) + 2)];
    }
#if STU_CLOG
    /* CLAUDE: drawing catalog -- a base palette; Farload_Library named palette_data, except for the embedded copy of entry 0 */
    STU_CLOG_Palette_Loaded((STU_CLOG_Asset_Name(palette_data)[0] != '\0') ? STU_CLOG_Asset_Name(palette_data) : "FONTS.LBX:2(embedded)", -1, (int16_t)color_start, (int16_t)color_count);
#endif

    /* OGBUG  passes 2 of Set_Font_Style()'s 4 arguments, so color2 and color3 are whatever is on the stack (kept when < 16) */
    /* HACK */  Set_Font_Style(0, 0, 0, 0);

    if(start_color == ST_UNDEFINED)
    {
        Set_Palette_Changes(0, 255);
    }
    else
    {
        Set_Palette_Changes(start_color, end_color);
    }

    TRACE_EXIT();
}


// WZD s020p02
void Update_Glass_Remap_Darken_Block(void)
{
    Update_Glass_Remap_Color_Range(0, 0, 0, 0, 50);
}


// WZD s020p03
void Update_Glass_Remap_Colors(void)
{
    int16_t itr_blocks;
    int16_t block;
    uint16_t block_ofst;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t percent;
    Update_Glass_Remap_Color_Range(0, 0, 0, 0, 50);
    for(itr_blocks = 1; itr_blocks < 24; itr_blocks++)
    {
        block = itr_blocks;
        block_ofst = block * 4;  // sizeof: uint8_t r,g,b,%
        red     = Far_Peek_Byte(remap_colors, (block_ofst + 0));
        green   = Far_Peek_Byte(remap_colors, (block_ofst + 1));
        blue    = Far_Peek_Byte(remap_colors, (block_ofst + 2));
        percent = Far_Peek_Byte(remap_colors, (block_ofst + 3));
        Update_Glass_Remap_Color_Range(block, red, green, blue, percent);
    }
}


// WZD s020p04
void Update_Glass_Remap_Block_Range(int16_t first_set, int16_t last_set)
{
    int16_t itr_blocks;
    int16_t block;
    uint16_t block_ofst;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t percent;
    if(last_set < first_set) { Swap_Short(&first_set, &last_set); }
    if(first_set == 0)
    {
        Update_Glass_Remap_Color_Range(0, 0, 0, 0, 50);  // same as default in Update_Glass_Remap_Colors()
        first_set = 1;
    }
    // NOTE: LTE, therefore "inclusive"
    for(itr_blocks = first_set; itr_blocks <= last_set; itr_blocks++)
    {
        block = itr_blocks;
        block_ofst = block * 4;  // sizeof: uint8_t r,g,b,%
        red     = Far_Peek_Byte(remap_colors, (block_ofst + 0));
        green   = Far_Peek_Byte(remap_colors, (block_ofst + 1));
        blue    = Far_Peek_Byte(remap_colors, (block_ofst + 2));
        percent = Far_Peek_Byte(remap_colors, (block_ofst + 3));
        Update_Glass_Remap_Color_Range(block, red, green, blue, percent);
    }
}


// WZD s020p05
void Set_Palette_Changes(int start_color, int end_color)
{
    int itr;
    for(itr = start_color; itr <= end_color; itr++)
    {
        Far_Poke_Byte(palette_flags, itr, ST_TRUE);
    }
}


// WZD s020p06
void Clear_Palette_Changes(int start_color, int end_color)
{
    int itr;
    for(itr = start_color; itr <= end_color; itr++)
    {
        Far_Poke_Byte(palette_flags, itr, ST_FALSE);
    }
}


// WZD s020p07
/* OGBUG: dead code -- no caller */
void Clear_Palette_Colors(int16_t first_color, int16_t last_color)
{
    int16_t byte_count = 0;
    byte_count = ((last_color - first_color) + 1);
    memset((current_palette + (first_color * 3)), 0, (byte_count * 3));
}


// WZD s020p08
/* OGBUG: dead code -- no caller */
void Save_Palette(void)
{
    Copy_Memory(saved_palette, current_palette, 768);
}


// WZD s020p09
/* OGBUG: dead code -- no caller */
void Restore_Palette(void)
{
    Copy_Memory(current_palette, saved_palette, 768);
    Set_Palette_Changes(0, 255);
}


// WZD s020p10
/* OGBUG: dead code -- no caller */
void Set_Palette_Colors(int16_t first_color, int16_t color_count, uint8_t * source)
{
    Copy_Memory((current_palette + (first_color * 3)), source, (color_count * 3));
    Set_Palette_Changes(first_color, ((first_color + color_count) - 1));
}


// WZD s020p11
/*
    0: normal, 1: reverse, -1: disabled
*/
void Reset_Cycle_Palette_Color(void)
{
    cycle_direction_flag = -1;
}


// WZD s020p12
/**
 * @brief Animates a single palette entry by cycling its RGB value back and forth
 *        between a minimum and maximum color over successive calls.
 *
 * The function uses a "primary color" strategy: it identifies which of the three
 * RGB channels spans the largest absolute range, then linearly interpolates the
 * other two channels from that primary value.  A global ping-pong counter
 * (@c cycle_color_value / @c cycle_direction_flag) is advanced by @p step_value
 * each call so that successive calls smoothly animate the color.
 *
 * On the very first call after @c Reset_Cycle_Palette_Color() the direction
 * flag is @c -1 (disabled); this function initialises it to @c 0 (forward) and
 * seeds @c cycle_color_value from the minimum of the primary channel.
 *
 * The computed 6-bit VGA component values (0–63) are scaled to 8-bit values
 * (0–255) and written to the platform palette entry at index @p color_num
 * via @c Platform_Set_Palette_Color().
 *
 * @param color_num   Index of the palette entry to update (0-based).
 * @param red_min     Minimum red component value (6-bit VGA range 0–63).
 * @param green_min   Minimum green component value (6-bit VGA range 0–63).
 * @param blue_min    Minimum blue component value (6-bit VGA range 0–63).
 * @param red_max     Maximum red component value (6-bit VGA range 0–63).
 * @param green_max   Maximum green component value (6-bit VGA range 0–63).
 * @param blue_max    Maximum blue component value (6-bit VGA range 0–63).
 * @param step_value  Number of primary-channel units to advance per call.
 *                    Larger values produce faster cycling; @c 1 is the slowest.
 *
 * @note Relies on the module-level globals @c cycle_direction_flag,
 *       @c cycle_color_value, and @c cycle_step_value maintained by
 *       @c Reset_Cycle_Palette_Color() and @c Update_Cycle().
 * @note Updates the platform palette via @c Platform_Set_Palette_Color().
 */
void Cycle_Palette_Color(int16_t color_num, int16_t red_min, int16_t green_min, int16_t blue_min, int16_t red_max, int16_t green_max, int16_t blue_max, int16_t step_value)
{
    int16_t delta_red = 0;
    int16_t delta_green = 0;
    int16_t delta_blue = 0;
    int16_t primary_color = 0;
    int16_t store_red = 0;
    int16_t store_blue = 0;
    int16_t store_green = 0;

    /* 1. Calculate Absolute Deltas */
    delta_red = red_max - red_min;
    delta_green = green_max - green_min;
    delta_blue = blue_max - blue_min;

    if(delta_red < 0) delta_red = -delta_red;
    if(delta_green < 0) delta_green = -delta_green;
    if(delta_blue < 0) delta_blue = -delta_blue;

    cycle_step_value = step_value;

    /* 2. Determine Primary Color Channel (the one with the largest change) */
    primary_color = 2; /* Default to Blue */
    if(delta_red >= delta_green && delta_red >= delta_blue) {
        primary_color = 0;
    } else if(delta_green >= delta_red && delta_green >= delta_blue) {
        primary_color = 1;
    }

    /* 3. Handle Initialization / Direction Reset */
    if(cycle_direction_flag == -1) {
        cycle_direction_flag = 0;
        if(primary_color == 0)      cycle_color_value = red_min;
        else if(primary_color == 1) cycle_color_value = green_min;
        else if(primary_color == 2) cycle_color_value = blue_min;
    }

    /* 4. Interpolate the other two colors based on the primary color */
    switch(primary_color) {
        case 0: /* Red is Primary */
            store_red = cycle_color_value;
            store_green = ((green_max - green_min) * (cycle_color_value - red_min)) / (red_max - red_min) + green_min;
            store_blue  = ((blue_max - blue_min)  * (cycle_color_value - red_min)) / (red_max - red_min) + blue_min;
            break;

        case 1: /* Green is Primary */
            store_green = cycle_color_value;
            store_red  = ((red_max - red_min)   * (cycle_color_value - green_min)) / (green_max - green_min) + red_min;
            store_blue = ((blue_max - blue_min) * (cycle_color_value - green_min)) / (green_max - green_min) + blue_min;
            break;

        case 2: /* Blue is Primary */
            store_blue = cycle_color_value;
            store_green = ((green_max - green_min) * (cycle_color_value - blue_min)) / (blue_max - blue_min) + green_min;
            store_red   = ((red_max - red_min)   * (cycle_color_value - blue_min)) / (blue_max - blue_min) + red_min;
            break;
    }

    /* 5. Advance the Cycle State */
    if(primary_color == 0) {
        Update_Cycle(&red_min, &red_max);
    } else if(primary_color == 1) {
        Update_Cycle(&green_min, &green_max);
    } else if(primary_color == 2) {
        Update_Cycle(&blue_min, &blue_max);
    }

    /* 6. Hardware Update: Platform Palette Swap */
    /* Scale the 6-bit VGA values (0-63) up to 8-bit values (0-255) */
    /* Multiplying by 255 and dividing by 63 is the most accurate linear scale */
    /* CLAUDE */ Platform_Set_Palette_Color((uint8_t)color_num, (uint8_t)((store_red * 255) / 63), (uint8_t)((store_green * 255) / 63), (uint8_t)((store_blue * 255) / 63));

}


// WZD s020p13
/**
 * @brief Advances the global ping-pong cycle state by one step along a color range.
 *
 * This is a helper called by @c Cycle_Palette_Color() after the current color
 * value has been read and applied.  It increments or decrements
 * @c cycle_color_value by @c cycle_step_value according to the current
 * @c cycle_direction_flag, then bounces the direction when a boundary is
 * reached.
 *
 * Two gradient orientations are handled:
 * - **Positive gradient** (@p color_max > @p color_min): the value sweeps
 *   upward in the forward direction and downward in the reverse direction.
 * - **Negative gradient** (@p color_max <= @p color_min): the value sweeps
 *   downward in the forward direction and upward in the reverse direction,
 *   so the visual rhythm is preserved regardless of which endpoint is larger.
 *
 * When a boundary is overshot the value is clamped one unit inside the
 * boundary (not exactly at it) to avoid sticking at the extreme for two
 * consecutive frames.
 *
 * @param color_min  Pointer to the lower boundary of the primary color channel
 *                   (typically @c red_min, @c green_min, or @c blue_min as
 *                   passed by @c Cycle_Palette_Color()).  Read-only in practice;
 *                   the pointer indirection matches the calling convention.
 * @param color_max  Pointer to the upper boundary of the primary color channel.
 *                   Read-only in practice.
 *
 * @note Modifies the module-level globals @c cycle_color_value and
 *       @c cycle_direction_flag.  @c cycle_step_value is read but not modified.
 * @note @c cycle_direction_flag meanings: @c 0 = forward, @c 1 = reverse,
 *       @c -1 = disabled/uninitialised (handled by @c Cycle_Palette_Color()).
 */
void Update_Cycle(int16_t *color_min, int16_t * color_max)
{

    if(cycle_direction_flag == 0)
    {
        if(*color_max > *color_min)
        {
            cycle_color_value += cycle_step_value;
            if(*color_max < cycle_color_value)
            {
                cycle_color_value = (*color_max - 1);
                cycle_direction_flag = 1;
            }
        }
        else
        {
            cycle_color_value -= cycle_step_value;
            /* OGBUG  when color_max <= color_min the turn tests compare the opposite ends (color_min here, color_max in the reverse branch), so the value jumps between color_min + 1 and color_max - 1, outside the range, every step */
            if(*color_min > cycle_color_value)
            {
                cycle_color_value = (*color_min + 1);
                cycle_direction_flag = 1;
            }
        }
    }
    else
    {
        if(*color_max > *color_min)
        {
            cycle_color_value -= cycle_step_value;
            if(*color_min > cycle_color_value)
            {
                cycle_color_value = (*color_min + 1);
                cycle_direction_flag = 0;
            }
        }
        else
        {
            cycle_color_value += cycle_step_value;
            /* OGBUG  see above: tests color_max where color_min is the far end */
            if(*color_max < cycle_color_value)
            {
                cycle_color_value = (*color_max - 1);
                cycle_direction_flag = 0;
            }
        }
    }
}


// WZD s020p14
/* OGBUG: dead code -- no caller */
/* OGBUG: dead store -- the asm also saves ds into a local it never reads (mov [bp+UU_Data_Segment], ds) */
void Set_Palette_Gradient(int16_t first_color, int16_t steps, int16_t bottom_red, int16_t bottom_green, int16_t bottom_blue, int16_t top_red, int16_t top_green, int16_t top_blue)
{
    int16_t color_offset = 0;
    int16_t blue_value = 0;
    int16_t green_value = 0;
    int16_t red_value = 0;
    int16_t itr_steps = 0;
    for(itr_steps = 0; itr_steps < steps; itr_steps++)
    {
        red_value = ((((top_red - bottom_red) * itr_steps) / (steps - 1)) + bottom_red);
        green_value = ((((top_green - bottom_green) * itr_steps) / (steps - 1)) + bottom_green);
        blue_value = ((((top_blue - bottom_blue) * itr_steps) / (steps - 1)) + bottom_blue);
        color_offset = ((first_color + itr_steps) * 3);
        Far_Poke_Byte(current_palette, color_offset, red_value);
        Far_Poke_Byte(current_palette, (color_offset + 1), green_value);
        Far_Poke_Byte(current_palette, (color_offset + 2), blue_value);
    }
    Set_Palette_Changes(first_color, ((first_color + steps) - 1));
}



// /*
//     WIZARDS.EXE  seg021
//     (assembly code)
// */
// 
// // WZD seg021:000C                                                 ; Segment type: Pure code
// // WZD seg021:000C                                                 segment seg021 byte public 'CODE' use16
// // WZD seg021:000C                                                 assume cs:seg021
// // WZD seg021:000C                                                 ;org 0Ch
// // WZD seg021:000C                                                 assume es:nothing, ss:nothing, ds:dseg, fs:nothing, gs:nothing
// // WZD seg021:000C 00 00                                           
// uint16_t CS_red1;
// // WZD seg021:000E 00 00                                           
// uint16_t CS_blue1;
// // WZD seg021:0010 00 00                                           
// uint16_t CS_green1;
// // WZD seg021:0012 00 00                                           Pass1_DstColor_1 dw 0                   ; DATA XREF: VGA_SlideColors+18vw ...
// // WZD seg021:0014 00 00                                           Pass1_Count dw 0                        ; DATA XREF: VGA_SlideColors+23vw ...
// // WZD seg021:0016 00 00                                           Pass1_SrcColor1 dw 0                    ; DATA XREF: VGA_SlideColors+2Avw ...
// // WZD seg021:0018 00 00                                           Pass2_DstColor_1 dw 0                   ; DATA XREF: VGA_SlideColors+31vw ...
// // WZD seg021:001A 00 00                                           Pass2_Count dw 0                        ; DATA XREF: VGA_SlideColors+38vw ...
// // WZD seg021:001C 00 00                                           Pass2_SrcColor_1 dw 0                   ; DATA XREF: VGA_SlideColors+45vw ...
// // WZD seg021:001E 00 00                                           Color_Wave_Start dw 0                   ; DATA XREF: UU_VGA_ColorWave+1Fvw ...
// // WZD seg021:0020 00 00                                           Color_Wave_HalfSize dw 0                ; DATA XREF: UU_VGA_ColorWave+27vw ...
// // WZD seg021:0022 00 00                                           Color_Wave_Step dw 0                    ; DATA XREF: UU_VGA_ColorWave+17vw ...
// // WZD seg021:0024 00 00                                           
// uint16_t CS_closest;
// // WZD seg021:0026 00 00                                           
// uint16_t CS_closest_dif;
// // WZD seg021:0028 00                                              
// uint16_t CS_Total_Target_Red;
// // WZD seg021:0029                                                 algn_1CE09:
// // WZD seg021:0029 00                                              align 2
// // WZD seg021:002A 00                                              
// uint16_t CS_Total_Target_Green;
// // WZD seg021:002B                                                 algn_1CE0B:
// // WZD seg021:002B 00                                              align 2
// // WZD seg021:002C 00                                              
// uint16_t CS_Total_Target_Blue;
// // WZD seg021:002D                                                 algn_1CE0D:
// // WZD seg021:002D 00                                              align 2
// // WZD seg021:002E 00 00                                           
// uint16_t CS_Orig_Multiplier;
// // WZD seg021:002E                                                                                         ; original color percent * 256 / 100
// // WZD seg021:0030 00 00                                           
// uint16_t itr_remap_palette;
// // WZD seg021:0032 00                                              
// uint16_t CS_Perc_Target_Red;
// // WZD seg021:0033                                                 algn_1CE13:
// // WZD seg021:0033 00                                              align 2
// // WZD seg021:0034 00                                              
// uint16_t CS_Perc_Target_Green;
// // WZD seg021:0035                                                 algn_1CE15:
// // WZD seg021:0035 00                                              align 2
// // WZD seg021:0036 00                                              
// uint16_t CS_Perc_Target_Blue;
// // WZD seg021:0037                                                 algn_1CE17:
// // WZD seg021:0037 00                                              align 2
// // WZD seg021:0038


// WZD s021p01
// IBM-PC, VGA, MS-DOS: write to the VGA-DAC
// MS-Windows: write to PFL-provded palette buffer
// PLATFORM  void Refresh_Palette(void)
// PLATFORM  {
// PLATFORM  
// PLATFORM      int16_t itr;
// PLATFORM  
// PLATFORM      for(itr = 0; itr < 256; itr++)
// PLATFORM      {
// PLATFORM          if(*(current_palette + 768 + itr) == 1)
// PLATFORM          {
// PLATFORM              *(g_Palette + itr) = *(current_palette + itr);
// PLATFORM  
// PLATFORM              *(g_Palette_XBGR + (itr * 4) + 3) = 0x00;
// PLATFORM              *(g_Palette_XBGR + (itr * 4) + 2) = (*(current_palette + (itr * 3) + 0) << 2);
// PLATFORM              *(g_Palette_XBGR + (itr * 4) + 1) = (*(current_palette + (itr * 3) + 1) << 2);
// PLATFORM              *(g_Palette_XBGR + (itr * 4) + 0) = (*(current_palette + (itr * 3) + 2) << 2);
// PLATFORM          }
// PLATFORM  
// PLATFORM      }
// PLATFORM  
// PLATFORM  }

// #ifdef _STU_WIN
// 
// #include "../../MoX/src/MOX_TYPE.h"
// 
// // TODO  turn this into MoX64 or somesuch; not PFL, just not OG/DOS/16-bit/6-bpp (VGA)  /* CLAUDE */  /* superseded: the live Refresh_Palette() below writes platform_palette_buffer; this _STU_WIN copy stays for reference */
// 
// /*
//     WIZARDS.EXE  seg021
// */
// 
// // WZD s021p01
// // MoO2: Refresh_Palette |-> Store_Palette_Block_
// // 1oom :: uipal.c :: void ui_palette_set_n(void)
// // IBM-PC, VGA, MS-DOS: write to the VGA-DAC
// // MS-Windows: write to PFL-provded palette buffer
// /*
//     copy current_palette to PFL_palette
// 
// */
// void Refresh_Palette(void)
// {
// 
//     int16_t itr;
// 
//     for (itr = 0; itr < 256; itr++)  // TODO  ~ #define Color Count  /* CLAUDE */  /* done in the live copy below: PALETTE_COLOR_COUNT */
//     {
//         if(*(current_palette + 768 + itr) == 1)  // TODO  ~ #define Palette Flags Offset  /* CLAUDE */  /* done in the live copy below: PALETTE_FLAGS_OFFSET */
//         {
//             // ¿ XBGR pixel format ?
//             *(platform_palette_buffer + (itr * 4) + 3) = 0x00;
//             *(platform_palette_buffer + (itr * 4) + 2) = (*(current_palette + (itr * 3) + 0) << 2);
//             *(platform_palette_buffer + (itr * 4) + 1) = (*(current_palette + (itr * 3) + 1) << 2);
//             *(platform_palette_buffer + (itr * 4) + 0) = (*(current_palette + (itr * 3) + 2) << 2);
//         }
//     }
// 
//     // Here, in MoO1 and MoM, it clears the palette change flags - REP STOSW of 0 128 times
// 
// }
// 
// #endif



// #ifdef _STU_SDL2

// WZD s021p01
void Refresh_Palette(void)
{
    // uint8_t * pal;
    int itr;

    TRACE_ENTER();

    // pal = (uint8_t*)current_palette;
    // 
    // for(itr = 0; itr < 256; itr++)
    // {
    // 
    //     if(*(current_palette + 768 + itr) == ST_TRUE)
    //     {
    // 
    //         platform_palette_buffer[itr].r = *pal++ << 2;
    //         platform_palette_buffer[itr].g = *pal++ << 2;
    //         platform_palette_buffer[itr].b = *pal++ << 2;
    //         platform_palette_buffer[itr].a = 0xFF;
    // 
    //     }
    // 
    // }

    for(itr = 0; itr < PALETTE_COLOR_COUNT; itr++)  /* CLAUDE */  /* was: 256  // TODO  ~ #define Color Count */
    {

        if(*(current_palette + PALETTE_FLAGS_OFFSET + itr) == ST_TRUE)  /* CLAUDE */  /* was: 768  // TODO  ~ #define Palette Flags Offset */
        {

            platform_palette_buffer[itr].r = (*(current_palette + (itr * 3) + 0) << 2);
            platform_palette_buffer[itr].g = (*(current_palette + (itr * 3) + 1) << 2);
            platform_palette_buffer[itr].b = (*(current_palette + (itr * 3) + 2) << 2);
            platform_palette_buffer[itr].a = 0xFF;

        }

    }

    // HERE: in MoO1 and MoM, it clears the palette change flags - REP STOSW of 0 128 times

    TRACE_EXIT();
}

// #endif



// WZD s021p02
/*
    percent <= 0:       just Refresh_Palette()
    percent >= 100:     set VGA DAC to all zeroes, if palette change flag is true
    1 <= percent <= 99: 
*/
void Darken_Palette(int16_t percent)
{
    int16_t vpercent = 0;
    uint16_t color_multiplier = 0;
    int16_t itr = 0;
    uint8_t palette_change_flag = 0;
    uint8_t * tmpcurrpal = 0;
    uint16_t ofst = 0;
    uint8_t color_red = 0;
    uint8_t color_grn = 0;
    uint8_t color_blu = 0;

    vpercent = (100 - percent);
    
    if(vpercent > 0)                    /* percent < 100 */
    {
        if(vpercent < 100)              /* (percent < 100) && (percent > 0) */
        {
            color_multiplier = ((percent << 8) / 100) & 0x00FF;  // ¿ Fixed_Point Math ~== << 8 ?
            tmpcurrpal = (uint8_t *)(current_palette);
            for(itr = 0; itr < 256; itr++)
            {
                palette_change_flag = PALETTE_FLAG(itr);
                if(palette_change_flag != ST_FALSE)
                {
                    ofst = itr * 3;

                    platform_palette_buffer[itr].a = 0xFF;
                    color_red = *(tmpcurrpal + ofst++);
                    platform_palette_buffer[itr].r = (((color_red * color_multiplier) >> 8) << 2);
                    color_grn = *(tmpcurrpal + ofst++);
                    platform_palette_buffer[itr].g = (((color_grn * color_multiplier) >> 8) << 2);
                    color_blu = *(tmpcurrpal + ofst++);
                    platform_palette_buffer[itr].b = (((color_blu * color_multiplier) >> 8) << 2);

                }
            }
        }
        else                            /* (percent < 100) && (percent < 0) */
        {
            Refresh_Palette();
            goto Done;
        }
    }
    else
    {
        for(itr = 0; itr < 256; itr++)
        {
            palette_change_flag = PALETTE_FLAG(itr);
            if(palette_change_flag != ST_FALSE)
            {
                // set hardware palette color to {0,0,0} black
                // ¿ ~== set platform_palette_buffer color to {0,0,0} black ?
                /* CLAUDE */ platform_palette_buffer[itr].a = 0xFF;
                platform_palette_buffer[itr].b = 0x00;
                platform_palette_buffer[itr].g = 0x00;
                platform_palette_buffer[itr].r = 0x00;
            }
        }

    }
    ;
    // ~== REP STOSW
    memset((uint8_t *)(current_palette + 768), 0x00, 256);  // ~== `REP STOSB`

Done:
    return;  // DNE in Dasm - VSBS

}



// WZD s021p03
// seems not in 1oom
/*
; shades the entire screen to the percent of the passed
; color, and the remaining percent of the original
; displayed colors; while it does not change the colors
; stored in the VGA_DAC_Segment (it writes directly to
; the DAC instead), it only affects registers that are
; previously marked as changed
*/
/*
three paths
    percent >= 100
    percent <=   0
    percent {1,...99}

*/
void Tint_Palette(int16_t percent, int16_t red, int16_t grn, int16_t blu)
{
    int16_t vpercent = 0;
    uint16_t multi = 0;
    uint16_t scale = 0;
    static uint16_t red_add = 0;
    static uint16_t grn_add = 0;
    static uint16_t blu_add = 0;
    int16_t itr = 0;
    uint16_t ofst = 0;
    uint16_t cur_red = 0;
    uint16_t cur_grn = 0;
    uint16_t cur_blu = 0;
    uint16_t new_red = 0;
    uint16_t new_grn = 0;
    uint16_t new_blu = 0;
    vpercent = (100 - percent);
    if((uint16_t)percent < 100)
    {
        if(vpercent < 100)          /* (percent > 0) && (percent < 100) */
        {
            multi = (vpercent * 256) / 100;
            scale = (percent * 256) / 100;
            red_add = (red * scale) >> 8;  // CS_red1
            grn_add = (grn * scale) >> 8;  // CS_green1
            blu_add = (blu * scale) >> 8;  // CS_blue1
            /* OGBUG  the blend starts at color 1 (asm `mov bh, 1` / `mov di, 771`): color 0 is never updated on this path */
            for(itr = 1; itr < 256; itr++)
            {
                if(PALETTE_FLAG(itr))
                {
                    ofst = itr * 3;
                    cur_red = *(current_palette + ofst++);
                    cur_grn = *(current_palette + ofst++);
                    cur_blu = *(current_palette + ofst++);
                    new_red = (((cur_red * multi) >> 8) + red_add);
                    new_grn = (((cur_grn * multi) >> 8) + grn_add);
                    new_blu = (((cur_blu * multi) >> 8) + blu_add);
                    // ~== Platform_Palette_Update()
                    platform_palette_buffer[itr].r = (new_red << 2);
                    platform_palette_buffer[itr].g = (new_grn << 2);
                    platform_palette_buffer[itr].b = (new_blu << 2);
                    platform_palette_buffer[itr].a = 0xFF;
                }
            }
        }
        else                        /* (percent == 0) */
        {
            Refresh_Palette();
            Platform_Video_Update();  /* platform: the OG's Refresh_Palette() writes the DAC directly */
            return;
        }
    }
    else                            /* (percent >= 100), unsigned */
    {
        /* OGBUG  the r, g, b arguments are never stored on this path: every changed color, 0 to 255, is uploaded as the code-segment tint words CS_red1 / CS_green1 / CS_blue1
           left by the previous call (the last blend's scaled r, g, b, or Update_Glass_Remap_Color_Range()'s raw r, g, b - ReMoM does not share these with Update_Glass_Remap_Color_Range()) */
        for(itr = 0; itr < 256; itr++)
        {
            if(PALETTE_FLAG(itr))
            {
                platform_palette_buffer[itr].r = (red_add << 2);  // CS_red1
                platform_palette_buffer[itr].g = (grn_add << 2);  // CS_green1
                platform_palette_buffer[itr].b = (blu_add << 2);  // CS_blue1
                platform_palette_buffer[itr].a = 0xFF;
            }
        }
    }
    memset((uint8_t *)(current_palette + 768), 0x00, 256);  // ~== `REP STOSB`
    Platform_Video_Update();  /* platform: the OG's Refresh_Palette() writes the DAC directly */
}


// WZD seg021:0012
uint16_t rotate_pass1_dst_color = 0;
uint16_t rotate_pass1_count = 0;
uint16_t rotate_pass1_src_color = 0;
uint16_t rotate_pass2_dst_color = 0;
uint16_t rotate_pass2_count = 0;
uint16_t rotate_pass2_src_color = 0;

// WZD s021p04
/*
rotates count colors of the VGA DAC, from first_color: DAC color (first_color + ((shift + n) % count)) gets current_palette color (first_color + n)
    writes the DAC directly (two passes, each after a vertical retrace), then clears all 256 palette change flags
hand-written assembly (seg021)

XREF:
    Draw_Lair_Confirm_Popup()  Cycle_Palette(247, 8, notify_color_slide_cycle)
    Draw_Notify1()  Cycle_Palette(244, 11, ...) / (247, 8, ...)
    Draw_Notify2()  Cycle_Palette(244, 11, ...)
*/
void Cycle_Palette(int16_t first_color, int16_t count, int16_t shift)
{
    int16_t itr = 0;

    shift = ((uint16_t)shift % (uint16_t)count);  /* asm: mov dx, 0 / div bx - an unsigned divide */

    rotate_pass1_dst_color = (shift + first_color);

    rotate_pass1_count = (count - shift);

    rotate_pass1_src_color = first_color;

    rotate_pass2_dst_color = first_color;

    rotate_pass2_count = shift;

    rotate_pass2_src_color = ((count - shift) + first_color);

    /* PLATFORM */  /* asm: in al, 3DAh / and al, 8 - waits for the vertical retrace before each pass; platform_palette_buffer[] stands in for the DAC (out 3C8h / 3C9h) */

    for(itr = 0; itr < rotate_pass1_count; itr++)
    {

        platform_palette_buffer[(uint8_t)(rotate_pass1_dst_color + itr)].r = (current_palette[(((rotate_pass1_src_color + itr) * 3) + 0)] << 2);  /* asm: mov al, bl - the DAC index is a byte */
        platform_palette_buffer[(uint8_t)(rotate_pass1_dst_color + itr)].g = (current_palette[(((rotate_pass1_src_color + itr) * 3) + 1)] << 2);
        platform_palette_buffer[(uint8_t)(rotate_pass1_dst_color + itr)].b = (current_palette[(((rotate_pass1_src_color + itr) * 3) + 2)] << 2);
        platform_palette_buffer[(uint8_t)(rotate_pass1_dst_color + itr)].a = 0xFF;

    }

    if(rotate_pass2_count != 0)
    {

        for(itr = 0; itr < rotate_pass2_count; itr++)
        {

            platform_palette_buffer[(uint8_t)(rotate_pass2_dst_color + itr)].r = (current_palette[(((rotate_pass2_src_color + itr) * 3) + 0)] << 2);
            platform_palette_buffer[(uint8_t)(rotate_pass2_dst_color + itr)].g = (current_palette[(((rotate_pass2_src_color + itr) * 3) + 1)] << 2);
            platform_palette_buffer[(uint8_t)(rotate_pass2_dst_color + itr)].b = (current_palette[(((rotate_pass2_src_color + itr) * 3) + 2)] << 2);
            platform_palette_buffer[(uint8_t)(rotate_pass2_dst_color + itr)].a = 0xFF;

        }

    }

    memset(&current_palette[768], 0, 256);  /* asm: mov di, 768 / mov cx, 128 / rep stosw - the 256 palette change flags */

}



// WZD seg021:001E
uint16_t wave_start_color = 0;
uint16_t wave_half_size = 0;
uint16_t wave_step = 0;

// WZD s021p05
/*
OGBUG: dead code -- no caller
sets count DAC colors from first_color to a back-and-forth sweep of the same count current_palette colors: color n gets palette color first_color + w, w = (n + step) folded over [0, count) - 0 .. count-1, then count-1 .. 0
    then clears all 256 palette change flags
hand-written assembly (seg021)
*/
void Dual_Cycle_Palette(int16_t first_color, int16_t count, int16_t step)
{
    int16_t half_size = 0;
    int16_t wave_idx = 0;
    int16_t itr = 0;

    step = ((uint16_t)step % ((uint16_t)count * 2));  /* asm: mov dx, 0 / shl bx, 1 / div bx - an unsigned divide */

    wave_step = step;

    wave_start_color = first_color;

    wave_half_size = count;

    /* PLATFORM */  /* asm: in al, 3DAh / and al, 8 - waits for the vertical retrace; platform_palette_buffer[] stands in for the DAC (out 3C8h / 3C9h) */

    for(itr = 0; itr < count; itr++)
    {

        half_size = wave_half_size;

        wave_idx = (itr + wave_step);

        if((wave_idx - half_size) >= 0)  /* asm: cmp ax, si / js - the sign of the difference */
        {

            wave_idx -= half_size;

            if((wave_idx - half_size) >= 0)
            {

                wave_idx -= half_size;

            }
            else
            {

                half_size = ((half_size - wave_idx) - 1);

                wave_idx = half_size;

            }

        }

        wave_idx += wave_start_color;

        platform_palette_buffer[(uint8_t)(first_color + itr)].r = (current_palette[((wave_idx * 3) + 0)] << 2);  /* asm: mov al, bl - the DAC index is a byte */
        platform_palette_buffer[(uint8_t)(first_color + itr)].g = (current_palette[((wave_idx * 3) + 1)] << 2);
        platform_palette_buffer[(uint8_t)(first_color + itr)].b = (current_palette[((wave_idx * 3) + 2)] << 2);
        platform_palette_buffer[(uint8_t)(first_color + itr)].a = 0xFF;

    }

    memset(&current_palette[768], 0, 256);  /* asm: mov di, 768 / mov cx, 128 / rep stosw - the 256 palette change flags */

}


// WZD s021p06
// ANI: make_cfit_table()
/*
    dst red = (src1 red * vpercent) + (src2 red * percent)
    e.g.,
        25% of src1 and 75% of src2
        25% of red parameter and 75% of screen red
        ¿ 25% of full saturation ~== "brighten" ?

    passed in color is color2 / 2nd portion of mix/blend

    calculates color3 from color1 and color2
    finds closest color in current palette
*/

/*
    Update_Glass_Remap_Color_Range()
        Create_Remap_Palette_0()
        Create_Remap_Palette_()
            Find_Closest_Color()
        Create_Remap_Palette_1()
*/
void Update_Glass_Remap_Color_Range(int16_t block, uint8_t red, uint8_t green, uint8_t blue, uint8_t percent)
{
    uint8_t vpercent;
    vpercent = (100 - percent);
    if(vpercent <= 0)               /* (percent >= 100) */
    {
        Create_Remap_Palette_1(block, red, green, blue);
    }
    else if(vpercent >= 100)         /* (percent <= 0) */
    {
        Create_Remap_Palette_0(block);
    }
    else                            /* (percent > 0) && (percent < 100) */
    {
        Create_Remap_Palette_(block, red, green, blue, percent);
    }
}

void Create_Remap_Palette_0(int16_t block)
{
    uint8_t * remap_palette;
    uint8_t colormap_idx;
    uint16_t counter;
    remap_palette = (uint8_t *)(glass_remap_colors + (block * 256));
    colormap_idx = 0;
    counter = 256;
    while(counter--)
    {
        *remap_palette++ = colormap_idx++;
    }
}

/*
    takes red, green, blue from the glass_colors{} parameters
    does not use the percent
    sets the entire remap palette to the closest color in the current palette
*/
void Create_Remap_Palette_1(int16_t block, uint8_t red, uint8_t green, uint8_t blue)
{
    uint8_t * remap_palette;
    uint8_t closest;

    remap_palette   = (uint8_t *)(glass_remap_colors + (block * 256));
    closest = Find_Closest_Color(red, green, blue);
    memset(remap_palette, closest, 256);  // ~== `REP STOSB`

}

/*
    builds a color-map index table of indicies that remaps existing color to other existing colors that match based on the parameters

    blend/mix two colors
        ~ alpha-blending
    dst color = src1 color * (100 - percent) + src2 color * percent
    color2 passed in
    color1 from current palette

    e.g., {63,63,63,25} ... add 25% of full saturation, for each of R, G, B

    NOTE: The Assembly code has a lot of instances of only using the hi- or lo-byte.

*/
void Create_Remap_Palette_(int16_t block, uint8_t red, uint8_t green, uint8_t blue, uint8_t percent)
{
    int16_t itr = 0;
    uint8_t palette_change_flag = 0;
    uint8_t * remap_palette = 0;
    uint8_t * tmpcurrpal = 0;
    uint16_t ofst = 0;
    uint8_t vpercent = 0;
    uint16_t color2_multiplier = 0;
    uint16_t color1_multiplier = 0;
    uint8_t color2_red = 0;
    uint8_t color2_grn = 0;
    uint8_t color2_blu = 0;
    uint8_t color1_red = 0;
    uint8_t color1_grn = 0;
    uint8_t color1_blu = 0;
    uint8_t color2_red_portion = 0;
    uint8_t color2_grn_portion = 0;
    uint8_t color2_blu_portion = 0;
    uint8_t color1_red_portion = 0;
    uint8_t color1_grn_portion = 0;
    uint8_t color1_blu_portion = 0;
    uint8_t color3_red = 0;
    uint8_t color3_grn = 0;
    uint8_t color3_blu = 0;
    uint8_t closest = 0;
    
    color2_red = red;
    color2_grn = green;
    color2_blu = blue;

    vpercent = (100 - percent);

    color2_multiplier = (( percent << 8) / 100) & 0x00FF;  // ¿ Fixed_Point Math ~== << 8 ?
    color1_multiplier = ((vpercent << 8) / 100) & 0x00FF;  // ¿ Fixed_Point Math ~== << 8 ?

    color2_red_portion = ((color2_red * color2_multiplier) >> 8);
    color2_grn_portion = ((color2_grn * color2_multiplier) >> 8);
    color2_blu_portion = ((color2_blu * color2_multiplier) >> 8);

    remap_palette   = (uint8_t *)(glass_remap_colors + (block * 256));
    tmpcurrpal = (uint8_t *)(current_palette);

    // iterate through the current build, make the new mixed color, and find the closest existing color
    for(itr = 0; itr < 256; itr++)
    {

        palette_change_flag = PALETTE_FLAG(itr);

        if(palette_change_flag != ST_FALSE)
        {
            ofst = itr * 3;

            color1_red = *(tmpcurrpal + ofst++);
            color1_grn = *(tmpcurrpal + ofst++);
            color1_blu = *(tmpcurrpal + ofst++);

            color1_red_portion = ((color1_red * color1_multiplier) >> 8);
            color1_grn_portion = ((color1_grn * color1_multiplier) >> 8);
            color1_blu_portion = ((color1_blu * color1_multiplier) >> 8);

            color3_red = color1_red_portion + color2_red_portion;
            color3_grn = color1_grn_portion + color2_grn_portion;
            color3_blu = color1_blu_portion + color2_blu_portion;

            closest = 0;
            closest = Find_Closest_Color(color3_red, color3_grn, color3_blu);
            *(remap_palette + itr) = closest;
        }

    }

}

/*
    Animator
        "match-color red", "...green", "...blue"
        "get [red,green,blue] from current table slot"

*/
uint8_t Find_Closest_Color(uint8_t red, uint8_t green, uint8_t blue)
{
    uint8_t * tmpcurrpal = 0;
    uint8_t * remap_palette = 0;
    uint16_t ofst = 0;
    // uint8_t colormap_idx;
    int16_t colormap_idx = 0;
    uint8_t palette_red = 0;
    uint8_t palette_green = 0;
    uint8_t palette_blue = 0;
    int16_t dif_red = 0;
    int16_t dif_green = 0;
    int16_t dif_blue = 0;
    // Meh.  uint16_t counter;
    int16_t current_dif = 0;
    int16_t closest_dif = 0;
    uint8_t closest = 0;

    uint8_t found_color = 0;

    found_color = 0;

    tmpcurrpal = (uint8_t *)(current_palette);

    closest = 0;
    closest_dif = 10000;
    // Meh.  counter = 256;
    // Meh.  ofst = 0;
    // colormap_idx = 0;
    // Meh.  while(counter--)
    for(colormap_idx = 0; colormap_idx < 256; colormap_idx++)
    {
        ofst = colormap_idx * 3;

        // diff color = current color - glass color
        palette_red = *(tmpcurrpal + ofst++);
        dif_red = AbsVal(palette_red - red);

        ofst += 2;
        if(dif_red >= REMAP_THRESHOLD) { continue; }
        ofst -= 2;

        palette_green = *(tmpcurrpal + ofst++);
        dif_green = AbsVal(palette_green - green);

        ofst += 1;
        if(dif_green >= REMAP_THRESHOLD) { continue; }
        ofst -= 1;

        palette_blue = *(tmpcurrpal + ofst++);
        dif_blue = AbsVal(palette_blue - blue);

        if(dif_blue >= REMAP_THRESHOLD) { continue; }

        // current_dif = dif_red * dif_red;
        // current_dif += dif_green * dif_green;
        // current_dif += dif_blue * dif_blue;
        current_dif  = dif_blue * dif_blue;
        current_dif += dif_red * dif_red;
        current_dif += dif_green * dif_green;

        if(current_dif < closest_dif)
        {
            closest_dif = current_dif;
            closest = (uint8_t)colormap_idx;
        }
        // Meh. colormap_idx++;
        // assert(ofst == ((colormap_idx * 3) + 3));
    }

    found_color = closest;
    
    return found_color;
}


// /* CLAUDE */  draft of WZD s021p07 Set_Animation_Palette(), see FLIC_Draw.c  (not an id tag)
// JimBalcomb: Set_Animation_Palette()
/* CLAUDE */  /* duplicate of Set_Animation_Palette() in FLIC_Draw.c (the one that is built and called): this DOS draft (int86 / MK_FP) is kept for reference only */
#if 0
/*
NOT Assembly, but IBM-PC/MS-DOS specific
*/
void /* far */ Set_Animation_Palette(unsigned int sa_FLIC_Header, int frame_index)
{
    unsigned int data_seg;
    unsigned int palette_seg;
    unsigned int base_offset;
    unsigned int pal_hdr_offset;
    unsigned int src_offset;
    unsigned int dst_offset;
    unsigned int flag_offset;
    unsigned int color_start;
    unsigned int color_count;
    unsigned char emm_handle;
    unsigned char emm_page;
    s_FLIC_HDR /* far */ *flic_hdr;
    unsigned char /* far */ *src_bytes;
    unsigned char /* far */ *dst_bytes;
    union REGS regs;

    data_seg = sa_FLIC_Header;
    palette_seg = current_palette;
    flic_hdr = (s_FLIC_HDR /* far */ *)MK_FP(data_seg, 0);

    emm_handle = flic_hdr->emm_handle_number;
    if (emm_handle != 0)
    {
        /* @@HaveEmmHndlNbr: Map EMS logical pages into physical pages 0 and 1 */
        base_offset = flic_hdr->EMM_Logical_Page_Offset;
        emm_page = flic_hdr->EMM_Logical_Page_Number;

        /* INT 67h, AH=44h, AL=00h: Map handle page into physical page 0 */
        regs.x.ax = 0x4400;
        regs.x.bx = (unsigned int)emm_page;
        regs.x.dx = (unsigned int)emm_handle;
        int86(0x67, &regs, &regs);

        /* INT 67h, AH=44h, AL=01h: Map handle page into physical page 1 */
        /* Note: assembly reloads the same EMM_Logical_Page_Number without incrementing */
        emm_page = flic_hdr->EMM_Logical_Page_Number;
        regs.x.ax = 0x4401;
        regs.x.bx = (unsigned int)emm_page;
        regs.x.dx = (unsigned int)emm_handle;
        int86(0x67, &regs, &regs);

        data_seg = EMS_PFBA;
    }
    else
    {
        base_offset = 0;
    }

    src_bytes = (unsigned char /* far */ *)MK_FP(data_seg, 0);
    dst_bytes = (unsigned char /* far */ *)MK_FP(palette_seg, 0);

    /* Read word at offset (base_offset + 0x0E) to get palette header offset */
    pal_hdr_offset = *(unsigned int /* far */ *)(src_bytes + base_offset + 0x0E) + base_offset;

    if ((frame_index != 0) && (src_bytes[pal_hdr_offset + 6] != 0))
    {
        unsigned int frame_entry_offset;
        unsigned int packed_start_and_count;

        /* Per-frame palette entry at pal_hdr_offset + 8 + ((frame_index - 1) * 4) */
        frame_entry_offset = pal_hdr_offset + 8 + ((unsigned int)(frame_index - 1) << 2);

        src_offset = *(unsigned int /* far */ *)(src_bytes + frame_entry_offset) + base_offset;
        packed_start_and_count = *(unsigned int /* far */ *)(src_bytes + frame_entry_offset + 2);

        color_count = (packed_start_and_count >> 8) & 0xFF;
        if (color_count == 0)
        {
            /* @@Done_DoNothing */
            return;
        }
        color_start = packed_start_and_count & 0xFF;
    }
    else
    {
        /* Default/frame-0 palette header at pal_hdr_offset */
        src_offset = *(unsigned int /* far */ *)(src_bytes + pal_hdr_offset + 0) + base_offset;
        color_start = *(unsigned int /* far */ *)(src_bytes + pal_hdr_offset + 2);
        color_count = *(unsigned int /* far */ *)(src_bytes + pal_hdr_offset + 4);
    }

    /* loc_1D4C5:
     * dst_offset = color_start * 3 (3 bytes per RGB entry in 768-byte palette buffer)
     * flag_offset = color_start + 768 (1 byte per color dirty/present flag following RGB data)
     */
    flag_offset = color_start + 768;
    dst_offset = (color_start << 1) + color_start;

    /* @@CopyColorsAndSetFlag: Copy 3 bytes (movsw + movsb) per color and mark flag byte */
    while (color_count != 0)
    {
        *(unsigned int /* far */ *)(dst_bytes + dst_offset) = *(unsigned int /* far */ *)(src_bytes + src_offset);
        dst_bytes[dst_offset + 2] = src_bytes[src_offset + 2];

        src_offset += 3;
        dst_offset += 3;

        dst_bytes[flag_offset] = e_ST_TRUE;
        flag_offset++;

        color_count--;
    }
}
#endif
