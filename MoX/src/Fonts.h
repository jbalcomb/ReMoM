/*
    WIZARDS.EXE
        seg017
        seg018
        seg019
        seg020  MoO2 Module: palette
        seg021
*/
#ifndef FONTS_H
#define FONTS_H

#include "MOX_BITS.h"
#include "MOX_TYPE.h"



#define SZ_FONT_HDR                             2714

#define COLOR_SET_COUNT                           16
#define COLOR_SET_HIGHLIGHT                        1
#define COLOR_SET_SPECIAL                          2

#define FONT_HDR_POS_CURRENT_COLORS             0x00
#define FONT_HDR_POS_HEIGHT                     0x10
#define FONT_HDR_POS_SHADOW_FLAG                0x12
#define FONT_HDR_POS_CURRENT_COLOR_SET          0x13

#define FONT_HDR_POS_COLOR_SETS_OFST            0x14
#define FONT_HDR_POS_NORMAL_COLORS              0x14
#define FONT_HDR_POS_HIGHLIGHT_COLORS           0x24
#define FONT_HDR_POS_SPECIAL_COLORS             0x34

#define FONT_HDR_POS_CURRENT_BASE_HEIGHT        0x44
#define FONT_HDR_POS_CURRENT_VERTICAL_SPACING   0x46
#define FONT_HDR_POS_CURRENT_HORIZONTAL_SPACING 0x48

#define FONT_HDR_POS_CURRENT_FONT_WIDTHS        0x4A



/*
    {0,1}{F,T} 
*/
#define PALETTE_COLOR_COUNT   256  /* CLAUDE */  /* colors in a VGA palette */
#define PALETTE_FLAGS_OFFSET  768  /* CLAUDE */  /* the palette_flags bytes follow the 256 * 3 RGB bytes in current_palette */
#define PALETTE_FLAG(_palette_index_)                  ( GET_1B_OFS( (current_palette), (768 + (_palette_index_)) ) )





enum e_Font_Style
{
    e_Font_Style_Default = 0,
    e_Font_Style_1 = 1,
    e_Font_Style_2 = 2,
    e_Font_Style_3 = 3,
    e_Font_Style_4 = 4,
    e_Font_Style_5 = 5,
    e_Font_Style_6 = 6,
    e_Font_Style_7 = 7,
};


enum e_Font_Shadow
{
    e_Font_Shadow_None = 0,
    e_Font_Shadow_Down = 1,          // bottom right
    e_Font_Shadow_Up = 2,            // top left
    e_Font_Shadow_Heavy = 3,         // 2x bottom right
    e_Font_Shadow_Outline = 4,       // full
    e_Font_Shadow_Outline_Heavy = 5  // full + bottom right
};

// 96 characters; ASCII: {32, ..., 126}

#pragma pack(push)
#pragma pack(2)
struct s_FONT_HEADER
{
    /*  00 */ uint8_t  current_colors[COLOR_SET_COUNT];
    /*  10 */ uint16_t height;
    /*  12 */ uint8_t  shadow_flag;  /* ¿ Set_Font_Style() does STOSW here ? */
    /*  13 */ uint8_t  current_color_set;  /* {0: normal, 1: highlight, 2: special} */
    /*  14 */ uint8_t  normal_colors[COLOR_SET_COUNT];
    /*  24 */ uint8_t  highlight_colors[COLOR_SET_COUNT];
    /*  34 */ uint8_t  special_colors[COLOR_SET_COUNT];
    /*  44 */ uint16_t current_base_height;  // ¿ Get_Font_Vertical_Spacing() uses farpeekb() ?
    /*  46 */ uint16_t current_vertical_spacing;
    /*  48 */ uint16_t current_horizontal_spacing;
    /*  4A */ uint8_t  current_font_widths[96];
    /*  AA */ uint16_t current_data_offsets[96];

    /* 16A */ uint16_t base_height[8];
    /* 17A */ uint16_t horizontal_spacing[8];
    /* 18A */ uint16_t vertical_spacing[8];
    /* 19A */ uint8_t  font_widths[768];    /* 8 * 96 * sizeof 1 */
    /* 49A */ uint16_t data_offsets[768];   /* 8 * 96 * sizeof 2 */
    /* A9A */
};
#pragma pack(pop)



#define FONT_GET_HEIGHT(_ptr_)                  ( GET_2B_OFS( (_ptr_), FONT_HDR_POS_HEIGHT            )             )
#define FONT_GET_SHADOW_FLAG(_ptr_)             ( GET_1B_OFS( (_ptr_), FONT_HDR_POS_SHADOW_FLAG       )             )
#define FONT_GET_CURRENT_COLOR_SET(_ptr_)       ( GET_1B_OFS( (_ptr_), FONT_HDR_POS_CURRENT_COLOR_SET )             )

#define FONT_GET_CURRENT_BASE_HEIGHT(_ptr_)            ( GET_2B_OFS( (_ptr_), FONT_HDR_POS_CURRENT_BASE_HEIGHT        )    )
#define FONT_GET_CURRENT_VERTICAL_SPACING(_ptr_)       ( GET_2B_OFS( (_ptr_), FONT_HDR_POS_CURRENT_VERTICAL_SPACING   )    )
#define FONT_GET_CURRENT_HORIZONTAL_SPACING(_ptr_)     ( GET_2B_OFS( (_ptr_), FONT_HDR_POS_CURRENT_HORIZONTAL_SPACING )    )

// #define FONT_GET_CURRENT_FONT_WIDTH()           ( GET_1B_OFS( (_ptr_), FONT_HDR_POS_CURRENT_FONT_WIDTHS)       )

#define FONT_SET_CURRENT_COLOR(_ptr_,_color_)   ( SET_1B_OFS( (_ptr_), FONT_HDR_POS_CURRENT_COLORS, (_color_) )     )




#ifdef __cplusplus
extern "C" {
#endif



// WZD dseg:783C                                                 seg017  MoO2 Module: fonts

// WZD dseg:783C
// extern int16_t outline_color = 0;
// uint16_t outline_color = 0;

// WZD dseg:783E
// int16_t draw_alias_flag;

// WZD dseg:7840 00 00                                           paragraph_lines_allocated dw 0          ; DATA XREF: Allocate_Paragraph_Lines+4^w
// WZD dseg:7842 00 00                                           exclusion_count dw 0                    ; DATA XREF: Print_Paragraph+181^w ...

// WZD dseg:7844                                                 seg020  MoO2 Module: palette
// WZD dseg:7844
// PRIVATE  int16_t cycle_direction_flag;

// WZD dseg:7846 68 35 68 35                                     random_seed dd 35683568h                ; DATA XREF: Set_Random_Seed+6^w ...





// WZD dseg:A81E
extern byte_ptr font_colors;  // 300h into the palette entry, 16 arrays of 16 colors



/*
    BEGIN:  Fonts
*/
// WZD  dseg:E7DE 00 00                                           gsa_VGAFILEH_Header dw 0 
// WZD  dseg:E7E0 00 00                                           p_PaletteFlags dw 0      

// WZD  dseg:E7E2 00 00                                           
// extern byte_ptr gsa_ShadingColors;
extern byte_ptr remap_colors;

// WZD  dseg:E7E4
// extern SAMB_ptr Replacement_Colors;  // Replacement_Colors[24][256] ¿ or 224 ?
// 384 paragraphs = 384 * 16 = 6,144 bytes  (24 * 256  ~'remap color tables')
extern byte_ptr glass_remap_colors;   // alloc in Load_Font_File()  set in Update_Glass_Remap_Color_Range()

// WZD  dseg:E7E6 00 00                                           UU_DAC_Save_Seg dw 0     
extern SAMB_ptr saved_palette;

// WZD dseg:E7E8
extern uint8_t * current_palette;
extern uint8_t * palette_flags;

// WZD dseg:E7EA
// char font_name[16];                             // set in Load_Font_File()

// WZD dseg:E7FA
// 96 paragraphs = 96 * 16 = 1,536 bytes  (1536 / 256 = 6)
extern SAMB_ptr palette_intensity_remap_table;  // alloc in Load_Font_File()  used in Gray_Scale_Bitmap()

// WZD dseg:E820
extern SAMB_ptr font_style_data;                       // alloc & load in Load_Font_File()

extern byte_ptr mouse_palette;                         // MGC dseg:A81A    set in Load_Palette()  16 (16*16) cursor images

// WZD dseg:E826
extern byte_ptr palette_spare;





void Load_Font_File(char * font_file);

void Set_Palette_Changes(int start_color, int end_color);


/*
    WIZARDS.EXE  seg018
*/

// WZD s018p01
void Set_Font_Style(int16_t font_idx, int16_t color1, int16_t color2, int16_t color3);



/*
    WIZARDS.EXE  seg017
*/

// WZD s017p01
void Set_Font_Style_Shadow_Down(int16_t style_num, int16_t Color_1, int16_t Color_2, int16_t Color_3);

// WZD s017p02
void Set_Font_Style_Shadow_Up(int16_t style_num, int16_t Color_1, int16_t Color_2, int16_t Color_3);

// WZD s017p03
void Set_Font_Style_Shadow_Heavy(int16_t style_num, int16_t Color_1, int16_t Color_2, int16_t Color_3);

// WZD s017p04
void Set_Font_Style_Outline(int16_t style_num, int16_t Color_1, int16_t Color_2, int16_t Color_3);

// WZD s017p05
void Set_Font_Style_Outline_Heavy(int16_t style_num, int16_t Color_1, int16_t Color_2, int16_t Color_3);

// WZD s017p06
void Set_Outline_Color(int16_t color_num);

// WZD s017p07
void Set_Font_LF(int16_t spacing);

// WZD s017p08
void Set_Font_Spacing_Width(int16_t spacing);

// WZD s017p09
void Set_Font_Spacing(int16_t spacing);

// WZD s017p10
void Set_Font_Highlight_Colors(int8_t * colors);

// WZD s017p11
void Set_Remap_Font_Style(int16_t font_idx, uint8_t * colors);

// WZD s017p12
void Set_Alias_Color(int16_t color);

// WZD s017p13
void Save_Alias_Colors(void);

// WZD s017p14
void Restore_Alias_Colors(void);

// WZD s017p15
int16_t Print_Far(int16_t x, int16_t y, char /* FAR */ * string);

// WZD s017p16
int16_t Print_Centered_Far(int16_t x, int16_t y, char * src);

// WZD s017p17
int16_t Print_Right_Far(int16_t x, int16_t y, char * src);

// WZD s017p18
int16_t Clipped_Print_Far(int16_t x, int16_t y, char * src);

// WZD s017p19
int16_t Clipped_Print_Centered_Far(int16_t x, int16_t y, char * src);

// WZD s017p20
int16_t Clipped_Print_Right_Far(int16_t x, int16_t y, char * src);

// WZD s017p21
int16_t Print_Integer(int16_t x, int16_t y, int16_t val);

// WZD s017p22
int16_t Print_Long(int16_t x, int16_t y, int32_t val);

// WZD s017p23
int16_t Print_Right(int16_t x, int16_t y, char * string);

// WZD s017p24
int16_t Print_Centered(int16_t x, int16_t y, char * string);

// WZD s017p25
int16_t Print_Integer_Right(int16_t x, int16_t y, int16_t val);

// WZD s017p26
int16_t Print_Integer_Centered(int16_t x, int16_t y, int16_t val);

// WZD s017p27
int16_t Print_Long_Right(int16_t x, int16_t y, int32_t val);

// WZD s017p28
int16_t Clipped_Print_Integer(int16_t x, int16_t y, int16_t val);

// WZD s017p29
int16_t Clipped_Print_Long(int16_t x, int16_t y, int32_t val);

// WZD s017p30
int16_t Clipped_Print_Right(int16_t x, int16_t y, char * string);

// WZD s017p31
int16_t Clipped_Print_Centered(int16_t x, int16_t y, char * string);

// WZD s017p32
int16_t Clipped_Print_Integer_Right(int16_t x, int16_t y, int16_t val);

// WZD s017p33
int16_t Clipped_Print_Long_Right(int16_t x, int16_t y, int32_t val);

// WZD s017p34
int16_t Print_Full(int16_t x, int16_t y, char * string, int16_t right_side);

// WZD s017p35
int16_t Print(int16_t x, int16_t y, char * string);

// WZD s017p36
int16_t Print_Display(int16_t x, int16_t y, char * string, int16_t full_flag);

// WZD s017p37
int16_t Print_String(int16_t x, int16_t y, char * string, int16_t change_color_ok_flag, int16_t full_flag);

// WZD s017p38
// static void No_Print_Alias(void);

// WZD s017p39
void Set_Normal_Colors_On(void);

// WZD s017p40
void Set_Highlight_Colors_On(void);

// WZD s017p41
void Set_Special_Colors_On(void);

// WZD s017p42
void Set_Colors_On(int16_t color_set_idx);

// WZD s017p43
void PSTRM(int16_t x, int16_t y, int16_t val, char * string);

// WZD s017p44
void Disp_PSTR_Debug(int16_t x, int16_t y, char * buffer);

// WZD s017p45
void PSTRS(int16_t x, int16_t y, char * string);

// WZD s017p46
void ST_PSTR(int x, int y, int val);

// WZD s017p47
void PSTRL(int16_t x, int16_t y, int32_t val);

// WZD s017p48
void PSTRU(int16_t x, int16_t y, uint32_t value);

// WZD s017p49
void Disp_PSTR(int16_t x, int16_t y, char * buffer);

// WZD s017p50
int16_t Clipped_Print(int16_t x, int16_t y, char * string);

// WZD s017p51
int16_t Clipped_Print_String(int16_t x, int16_t y, char * string, int16_t change_color_ok_flag);

// WZD s017p52
int16_t Print_Clipped_Character(int16_t x, int16_t y, int16_t character);

// WZD s017p53
int16_t Get_Current_Font_Style(void);

// WZD s017p54
int16_t Get_Current_Font_Color(void);

// WZD s017p55
int16_t Get_Current_Highlight_Color(void);

// WZD s017p56
int16_t Get_Current_Special_Color(void);

// WZD s017p57
void Copy_Far_String(int offset, char * src);

// WZD s017p58
int16_t Get_Font_Vertical_Spacing(void);

// WZD s017p59
void Trim(char * string);

// WZD s017p60
int16_t Print_To_Bitmap(int16_t x, int16_t y, char * string, SAMB_ptr bitmap);

// WZD s017p61
int16_t Print_Display_To_Bitmap(int16_t x, int16_t y, char * string, int16_t full_flag, SAMB_ptr bitmap);

// WZD s017p62
int16_t Print_String_To_Bitmap(int16_t x, int16_t y, char * string, int16_t change_color_ok_flag, int16_t full_flag, SAMB_ptr bitmap);

// WZD s017p63
int16_t Print_Right_To_Bitmap(int16_t x, int16_t y, char * string, SAMB_ptr bitmap);

// WZD s017p64
int16_t Print_Centered_To_Bitmap(int16_t x, int16_t y, char * string, SAMB_ptr bitmap);

// WZD s017p65
int16_t Print_Full_To_Bitmap(int16_t x, int16_t y, char * string, int16_t right_side, SAMB_ptr bitmap);

// WZD s017p66
int16_t Print_To_Bitmap_Far(int16_t x, int16_t y, char * string, SAMB_ptr bitmap);

// WZD s017p67
int16_t Print_Right_To_Bitmap_Far(int16_t x, int16_t y, char * string, SAMB_ptr bitmap);

// WZD s017p68
int16_t Print_Centered_To_Bitmap_Far(int16_t x, int16_t y, char * string, SAMB_ptr bitmap);

// WZD s017p69
int16_t Print_Full_To_Bitmap_Far(int16_t x, int16_t y, char * string, int16_t right_side, SAMB_ptr bitmap);



/*
    WIZARDS.EXE  seg018
*/

// WZD s018p01
void Set_Font_Style(int16_t font_idx, int16_t color1, int16_t color2, int16_t color3);

// WZD s018p02
int16_t Print_Character(int16_t x, int16_t y, int16_t char_num);

// WZD s018p03
int16_t Print_Character_No_Alias(int16_t x, int16_t y, int16_t char_num);

// WZD s018p04
int16_t Print_Character_To_Bitmap(int16_t x, int16_t y, uint8_t char_num, SAMB_ptr bitmap);

// WZD s018p05
void Print_Character_ASM(int16_t x_start, int16_t y_start, int16_t width, byte_ptr font_data_offset);

// WZD s018p06
void Print_Character_No_Alias_ASM(int16_t x_start, int16_t y_start, int16_t width, byte_ptr font_data_offset);

// WZD s018p07
int16_t Get_String_Width(char * string);

// WZD s018p08
void Print_Clipped_Letter(int16_t x, int16_t y, int16_t char_num, int16_t skip_x, int16_t width, int16_t skip_y, int16_t max_y);

// WZD s018p09
void Print_Clipped_Letter_ASM(int16_t x_start, byte_ptr font_data_offset);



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
// WZD s019p09
// WZD s019p10  Remove_Paragraph_Marks()

// WZD s019p11
int16_t Get_Font_Height(void);

// WZD s019p12
// WZD s019p13
// WZD s019p14


/*
    WIZARDS.EXE  seg020
*/

// WZD s020p01
void Load_Palette(int16_t entry, int16_t start_color, int16_t end_color);

// WZD s020p02
void Update_Glass_Remap_Darken_Block(void);

// WZD s020p03
// fills out the Replacement_Colors@ table by combining Shading_Colors@ with any changed palette colors table 0 is set to shades of 50% black instead of whatever the palette originally had (the same)
void Update_Glass_Remap_Colors(void);
void Bogus_Calculate_Remap_Colors(void);

// WZD s020p04
// fills out the Replacement_Colors@ table by combining Shading_Colors@ with any changed palette colors, but only for the color sets indicated by the confines table 0 is set to shades of 50% black instead of whatever the palette originally had, if included
void Update_Glass_Remap_Block_Range(int16_t first_set, int16_t last_set);

// WZD s020p05
void Set_Palette_Changes(int start_color, int end_color);

// WZD s020p06
void Clear_Palette_Changes(int start_color, int end_color);

// WZD s020p07
void Clear_Palette_Colors(int16_t first_color, int16_t last_color);
// WZD s020p08
void Save_Palette(void);
// WZD s020p09
void Restore_Palette(void);
// WZD s020p10
void Set_Palette_Colors(int16_t first_color, int16_t color_count, uint8_t * source);

// WZD s020p11
void Reset_Cycle_Palette_Color(void);

// WZD s020p12
void Cycle_Palette_Color(int16_t color_num, int16_t red_min, int16_t green_min, int16_t blue_min, int16_t red_max, int16_t green_max, int16_t blue_max, int16_t step_value);

// WZD s020p13
void Update_Cycle(int16_t *color_min, int16_t * color_max);

// WZD s020p14
// UU_VGA_CreateHues(int First_DAC_Reg, int Steps, int B_Red, int B_Grn, int B_Blu, int T_Red, int T_Grn, int T_Blu)
void Set_Palette_Gradient(int16_t first_color, int16_t steps, int16_t bottom_red, int16_t bottom_green, int16_t bottom_blue, int16_t top_red, int16_t top_green, int16_t top_blue);



/*
    WIZARDS.EXE  seg021
    (assembly code)
*/

// WZD s021p01
// PLATFORM
void Refresh_Palette(void);

// WZD s021p02
void Darken_Palette(int16_t percent);


// WZD s021p03
void Tint_Palette(int16_t percent, int16_t red, int16_t green, int16_t blue);

// WZD s021p04
void Cycle_Palette(int16_t first_color, int16_t count, int16_t shift);

// WZD s021p05
void Dual_Cycle_Palette(int16_t first_color, int16_t count, int16_t step);


// WZD s021p06
// void VGA_ShadeColorMatch(int16_t Tbl_Index, int16_t Red, int16_t Green, int16_t Blue, int16_t Percent);
// void Update_Glass_Remap_Color_Range(int16_t block, uint8_t red, uint8_t green, uint8_t blue, uint8_t percent);
// WZD s021p06
// ANI: make_cfit_table()
void Update_Glass_Remap_Color_Range(int16_t block, uint8_t red, uint8_t green, uint8_t blue, uint8_t percent);
void Create_Remap_Palette_0(int16_t block);
void Create_Remap_Palette_1(int16_t block, uint8_t red, uint8_t green, uint8_t blue);
void Create_Remap_Palette_(int16_t block, uint8_t red, uint8_t green, uint8_t blue, uint8_t percent);
uint8_t Find_Closest_Color(uint8_t red, uint8_t green, uint8_t blue);
// DELETE  void Create_Remap_Palette_ASM(int16_t block, uint8_t red, uint8_t green, uint8_t blue, uint8_t percent);


// void lbxpal_build_colortables(void);
// void lbxpal_build_colortable(int ctablei, uint8_t pr, uint8_t pg, uint8_t pb, uint8_t percent);
// uint8_t lbxpal_find_closest(uint8_t r, uint8_t g, uint8_t b);
// uint8_t Find_Closest_Color(uint8_t r, uint8_t g, uint8_t b);

// /* CLAUDE */  WZD s021p07  (not an id tag: Set_Animation_Palette() is defined in FLIC_Draw.c, declared in FLIC_Draw.h)
// Set_Animation_Palette()


#ifdef __cplusplus
}
#endif


#endif /* FONTS_H */
