/*
    WIZARDS.EXE
        seg030
        seg031
        seg032
        seg033
        seg034

seg030    
MoO2 Module: bitmap

seg033
MoO2 Module: bitmap
MoO2 Module: shear

*/

#ifndef FLIC_DRAW_H
#define FLIC_DRAW_H

#include "MOX_TYPE.h"



/*
"BRUN"  "byte run"
"FRM"   "frame"
"HDR"   "header"
"LC"    "line compressed"  ~== Run-Length Encoded (RLE)
"PAL"   "palette"
"POS"   "position"
"SZ"    "size"
*/

/*
    first byte of the flic frame data

*/


struct s_WTF
{
    char * IDGI_how_is_this_pragma_unterminated;
};

#pragma pack(push)
#pragma pack(2)
struct s_FLIC_HDR
{
    /* 00 */ int16_t width;
    /* 02 */ int16_t height;
    /* 04 */ int16_t current_frame;
    /* 06 */ int16_t frame_count;
    /* 08 */ int16_t loop_frame;
    /* 0A */ int8_t emm_handle_number;
    /* 0B */ int8_t emm_logical_page_number;
    /* 0C */ uint16_t emm_logical_page_offset;
    /* 0E */ int16_t palette_header_offset;
};
#pragma pack(pop)


#define SZ_FLIC_HDR                             16
#define SZ_FLIC_PAL_HDR                          8
#define SZ_FLIC_FRM_PAL_HDR                      4

#define FLIC_HDR_POS_WIDTH                      0x00
#define FLIC_HDR_POS_HEIGHT                     0x02
#define FLIC_HDR_POS_CURRENT_FRAME              0x04
#define FLIC_HDR_POS_FRAME_COUNT                0x06
#define FLIC_HDR_POS_LOOP_FRAME                 0x08
#define BITMAP_HDR_POS_GLASS_FLAG               0x08    // a bitmap's header has its glass flag where an animation's has its loop frame
#define FLIC_HDR_POS_EMM_HANDLE_NUMBER          0x0A
#define FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER    0x0B
#define FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET    0x0C
#define FLIC_HDR_POS_PALETTE_HEADER_OFFSET      0x0E    // End of 16-byte FLIC Header / animation_header
#define FLIC_HDR_POS_FRAME_TYPE                 0x10    // "full store flag" ¿ store_type ? ¿ {full, delta} ?
#define FLIC_HDR_POS_GLASS_FLAG                 0x11    // Glass Colors Flag
#define FLIC_HDR_POS_FRAME_OFFSET_TABLE         0x12    // 18 bytes from BoF; 4-byte values for offsets from BoF to the FLIC Frame Data

#define FLIC_PAL_HDR_POS_PALETTE_DATA_OFFSET    0x00
#define FLIC_PAL_HDR_POS_COLOR_START            0x02
#define FLIC_PAL_HDR_POS_COLOR_COUNT            0x04
#define FLIC_PAL_HDR_POS_FRAME_PALETTES         0x06

#define FLIC_FRM_PAL_HDR_POS_PALETTE_DATA_OFFSET    0x00
#define FLIC_FRM_PAL_HDR_POS_COLOR_START            0x02
#define FLIC_FRM_PAL_HDR_POS_COLOR_COUNT            0x03

/*
    BEGIN: GET/SET FLIC File

    FLIC_Get/Set            Offset from FLIC File / FLIC Header
    FLIC_PAL_Get/Set        Offset from FLIC File Palette Header
    FLIC_FRM_PAL_Get/Set    Offset from FLIC Frame Palette Header

    _ptr_ is (Far) Pointer to FLIC File (Header)
*/

// #define FLIC_LBX_Has_Palette(_ptr_)               ( FLIC_LBX_Get_Palette_Header_Offset(_ptr_) != 0 )
// #define FLIC_LBX_Has_Palette_PerFrame(_ptr_)      ( FLIC_LBX_Get_Palette_PerFrame_Flag(_ptr_) != 0 )

#define FLIC_GET_WIDTH(_ptr_)                    ( GET_2B_OFS( (_ptr_), FLIC_HDR_POS_WIDTH)                   )
#define FLIC_GET_HEIGHT(_ptr_)                   ( GET_2B_OFS( (_ptr_), FLIC_HDR_POS_HEIGHT)                  )
#define FLIC_GET_CURRENT_FRAME(_ptr_)            ( GET_2B_OFS( (_ptr_), FLIC_HDR_POS_CURRENT_FRAME)           )
#define FLIC_GET_FRAME_COUNT(_ptr_)              ( GET_2B_OFS( (_ptr_), FLIC_HDR_POS_FRAME_COUNT)             )
#define FLIC_GET_LOOP_FRAME(_ptr_)               ( GET_2B_OFS( (_ptr_), FLIC_HDR_POS_LOOP_FRAME)              )
#define FLIC_GET_EMM_HANDLE_NUMBER(_ptr_)        ( GET_1B_OFS( (_ptr_), FLIC_HDR_POS_EMM_HANDLE_NUMBER)       )
#define FLIC_GET_EMM_LOGICAL_PAGE_NUMBER(_ptr_)  ( GET_1B_OFS( (_ptr_), FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER) )
#define FLIC_GET_EMM_LOGICAL_PAGE_OFFSET(_ptr_)  ( GET_2B_OFS( (_ptr_), FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET) )
#define FLIC_GET_PALETTE_HEADER_OFFSET(_ptr_)    ( GET_2B_OFS( (_ptr_), FLIC_HDR_POS_PALETTE_HEADER_OFFSET)   )
#define FLIC_GET_FRAME_TYPE(_ptr_)               ( GET_1B_OFS( (_ptr_), FLIC_HDR_POS_FRAME_TYPE)              )
#define FLIC_GET_GLASS_FLAG(_ptr_)               ( GET_1B_OFS( (_ptr_), FLIC_HDR_POS_GLASS_FLAG)              )
// #define FLIC_GET_FRAME_OFFSET_TABLE(_ptr_)       ( GET_2B_OFS( (_ptr_), FLIC_HDR_POS_FRAME_OFFSET_TABLE)      )
#define FLIC_GET_FRAME_OFFSET(_ptr_,_idx_)       ( GET_4B_OFS( (_ptr_), FLIC_HDR_POS_FRAME_OFFSET_TABLE + (4 * (_idx_)) )      )

#define FLIC_SET_WIDTH(_ptr_,_width_)                ( SET_2B_OFS( (_ptr_), FLIC_HDR_POS_WIDTH,         (_width_)       ) )
#define FLIC_SET_HEIGHT(_ptr_,_height_)              ( SET_2B_OFS( (_ptr_), FLIC_HDR_POS_HEIGHT,        (_height_)      ) )
#define FLIC_SET_CURRENT_FRAME(_ptr_,_frame_index_)  ( SET_2B_OFS( (_ptr_), FLIC_HDR_POS_CURRENT_FRAME, (_frame_index_) ) )
#define FLIC_SET_FRAME_COUNT(_ptr_,_frame_count_)               ( SET_2B_OFS( (_ptr_), FLIC_HDR_POS_FRAME_COUNT,             (_frame_count_) ) )
#define FLIC_SET_LOOP_FRAME(_ptr_,_frame_index_)     ( SET_2B_OFS( (_ptr_), FLIC_HDR_POS_LOOP_FRAME,    (_frame_index_) ) )
#define FLIC_SET_EMM_HANDLE_NUMBER(_ptr_,_handle_)             ( SET_1B_OFS( (_ptr_), FLIC_HDR_POS_EMM_HANDLE_NUMBER,       (_handle_)      ) )
#define FLIC_SET_EMM_LOGICAL_PAGE_NUMBER(_ptr_,_page_)         ( SET_1B_OFS( (_ptr_), FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER, (_page_)        ) )
#define FLIC_SET_EMM_LOGICAL_PAGE_OFFSET(_ptr_,_offset_)       ( SET_2B_OFS( (_ptr_), FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET, (_offset_)      ) )
#define FLIC_SET_PALETTE_HEADER_OFFSET(_ptr_,_offset_)         ( SET_2B_OFS( (_ptr_), FLIC_HDR_POS_PALETTE_HEADER_OFFSET,   (_offset_)      ) )
#define FLIC_SET_FRAME_TYPE(_ptr_,_frame_type_)                ( SET_1B_OFS( (_ptr_), FLIC_HDR_POS_FRAME_TYPE,              (_frame_type_)  ) )
#define FLIC_SET_GLASS_FLAG(_ptr_,_glass_flag_)                ( SET_1B_OFS( (_ptr_), FLIC_HDR_POS_GLASS_FLAG,              (_glass_flag_)  ) )
#define FLIC_SET_FRAME_OFFSET(_ptr_,_idx_,_offset_)            ( SET_4B_OFS( (_ptr_), FLIC_HDR_POS_FRAME_OFFSET_TABLE + (4 * (_idx_)), (_offset_) ) )


#define FLIC_GET_PALETTE_DATA_OFFSET(_ptr_)   ( GET_2B_OFS( (_ptr_), (FLIC_GET_PALETTE_HEADER_OFFSET(_ptr_) + FLIC_PAL_HDR_POS_PALETTE_DATA_OFFSET) ) )
#define FLIC_GET_PALETTE_COLOR_START(_ptr_)   ( GET_2B_OFS( (_ptr_), (FLIC_GET_PALETTE_HEADER_OFFSET(_ptr_) + FLIC_PAL_HDR_POS_COLOR_START)         ) )
#define FLIC_GET_PALETTE_COLOR_COUNT(_ptr_)   ( GET_2B_OFS( (_ptr_), (FLIC_GET_PALETTE_HEADER_OFFSET(_ptr_) + FLIC_PAL_HDR_POS_COLOR_COUNT)         ) )
#define FLIC_GET_FRAME_PALETTES(_ptr_)        ( GET_2B_OFS( (_ptr_), (FLIC_GET_PALETTE_HEADER_OFFSET(_ptr_) + FLIC_PAL_HDR_POS_FRAME_PALETTES)      ) )

// #define FLIC_PAL_GET_DATA_OFFSET(_ptr_)          ( GET_2B_OFS( (_ptr_), FLIC_PAL_HDR_POS_PALETTE_DATA_OFFSET) )
// #define FLIC_PAL_GET_COLOR_START(_ptr_)          ( GET_2B_OFS( (_ptr_), FLIC_PAL_HDR_POS_COLOR_START)         )
// #define FLIC_PAL_GET_COLOR_COUNT(_ptr_)          ( GET_2B_OFS( (_ptr_), FLIC_PAL_HDR_POS_COLOR_COUNT)         )
// #define FLIC_PAL_GET_FRAME_PALETTES(_ptr_)       ( GET_1B_OFS( (_ptr_), FLIC_PAL_HDR_POS_FRAME_PALETTES)      )

// frame_palette_header_offset = palette_header_offset + 8 + (4 * (frame_index - 1));

#define FLIC_GET_FRAME_PALETTE_DATA_OFFSET(_ptr_,_idx_)   ( GET_2B_OFS( (_ptr_), (FLIC_GET_PALETTE_HEADER_OFFSET(_ptr_) + SZ_FLIC_PAL_HDR + (4 * ((_idx_) - 1)) + FLIC_FRM_PAL_HDR_POS_PALETTE_DATA_OFFSET) ) )
#define FLIC_GET_FRAME_PALETTE_COLOR_INDEX(_ptr_,_idx_)   ( GET_1B_OFS( (_ptr_), (FLIC_GET_PALETTE_HEADER_OFFSET(_ptr_) + SZ_FLIC_PAL_HDR + (4 * ((_idx_) - 1)) + FLIC_FRM_PAL_HDR_POS_COLOR_START ) ) )
#define FLIC_GET_FRAME_PALETTE_COLOR_COUNT(_ptr_,_idx_)   ( GET_1B_OFS( (_ptr_), (FLIC_GET_PALETTE_HEADER_OFFSET(_ptr_) + SZ_FLIC_PAL_HDR + (4 * ((_idx_) - 1)) + FLIC_FRM_PAL_HDR_POS_COLOR_COUNT ) ) )

// #define FLIC_FRM_PAL_GET_DATA_OFFSET(_ptr_)  ( GET_2B_OFS( (_ptr_), FLIC_FRAME_PAL_HDR_POS_PALETTE_DATA_OFFSET) )
// #define FLIC_FRM_PAL_GET_COLOR_START(_ptr_)  ( GET_1B_OFS( (_ptr_), FLIC_FRAME_PAL_HDR_POS_COLOR_START)         )
// #define FLIC_FRM_PAL_GET_COLOR_COUNT(_ptr_)  ( GET_1B_OFS( (_ptr_), FLIC_FRAME_PAL_HDR_POS_COLOR_COUNT)         )


/*
    END: GET/SET FLIC File
*/



#ifdef __cplusplus
extern "C" {
#endif



/*
    WZD  seg021
*/

// WZD s021p07
void Set_Animation_Palette(SAMB_ptr p_FLIC_Header, int16_t frame_index);


/*
    WZD seg024
*/
// WZD s024p08
// see capture.c/.h  void Screen_Bitmap_Capture(int16_t x1, int16_t y1, int16_t x2, int16_t y2, SAMB_ptr pict_seg);

// WZD s024p09
// see capture.c/.h  void Capture_Screen_Block(SAMB_ptr pict_seg, int16_t x1, int16_t y1, int16_t x2, int16_t y2);



/*
    WZD  seg029
*/

// WZD s029p01
void Draw_No_Glassed_Animated_Sprite(int16_t x_start, int16_t y_start, int16_t width, byte_ptr frame_data);

// WZD s029p02
void Draw_Glassed_Animated_Sprite(int16_t x_start, int16_t y_start, int16_t width, byte_ptr frame_data);

// WZD s029p03
void Draw_EMM_Animated_Sprite(int16_t x_start, int16_t y_start, SAMB_ptr picture, int16_t frame_num);

// WZD s029p04
// Map_Next_EMM_Frame()  (static)

// WZD s029p05
// Draw_Glassed_EMM_Animated_Sprite()  (static)


/*
    WZD  seg030
*/

// WZD s030p01
void Copy_Bitmap_To_Bitmap(SAMB_ptr target_bitmap, SAMB_ptr source_bitmap);

// WZD s030p02
void Create_Blank_Bitmap(int16_t width, int16_t height, byte_ptr pict_seg);

// WZD s030p03
void Shear_Bitmap_Y(int16_t x1, int16_t shear1, int16_t x2, int16_t shear2, byte_ptr bitmap);

// WZD s030p04
void Shear_Array_Bitmap_Y(int8_t * shear_array, SAMB_ptr bitmap);

// WZD s030p05
void Shear_Array_Bitmap_X(int8_t * buffer, SAMB_ptr pict_seg);

// WZD s030p06
void Create_Filled_Bitmap(int16_t width, int16_t height, byte_ptr pict_seg, uint8_t color);

// WZD s030p07
void Shift_Bitmap_Block_Colors(int16_t left, int16_t top, int16_t right, int16_t bottom, SAMB_ptr pict_seg, int16_t shift_by);

// WZD s030p08
void Replace_Bitmap_Block_Color(int16_t left, int16_t top, int16_t right, int16_t bottom, SAMB_ptr pict_seg, int16_t old_color, int16_t new_color);

// WZD s030p09
void Replace_Color_All(SAMB_ptr pict_seg, int16_t replacement_color);

// WZD s030p10
void Draw_Palette(SAMB_ptr picture);


// WZD s030p11
void Draw(int16_t x_start, int16_t y_start, SAMB_ptr p_FLIC_File);

// WZD s030p12
void Clipped_Draw(int16_t x, int16_t y, SAMB_ptr picture);

// WZD s030p13
void Draw_Picture_To_Bitmap(SAMB_ptr src_pict_seg, SAMB_ptr dst_pict_seg);

// WZD s030p14
void Set_Animation_Frame(SAMB_ptr p_FLIC_Header, int16_t frame_index);

// WZD s030p15
void Reset_Animation_Frame(SAMB_ptr p_FLIC_Header);

// WZD s030p16
int16_t Get_Animation_Frame(SAMB_ptr p_FLIC_Header);

// WZD s030p17
int16_t Get_Animation_Total_Frames(SAMB_ptr p_FLIC_Header);

// WZD s030p18
int16_t Get_Picture_Width(SAMB_ptr p_FLIC_Header);

// WZD s030p19
int16_t Get_Picture_Height(SAMB_ptr p_FLIC_Header);

// WZD s030p20
void Draw_Bitmap_Rotated(int16_t x, int16_t y, int16_t Angle, SAMB_ptr IMG_Seg);

// WZD s030p21
void Draw_Bitmap_Animation_Block(int16_t tl_x, int16_t tl_y, int16_t tr_x, int16_t tr_y, int16_t br_x, int16_t br_y, int16_t bl_x, int16_t bl_y, SAMB_ptr pict_seg, uint16_t height, uint16_t width);

// WZD s030p22
void Draw_Bitmap_Line(int16_t lm_x, int16_t lm_y, int16_t rm_x, int16_t rm_y, SAMB_ptr pict_seg);

// WZD s030p23
void Get_Rotated_Pixels(int16_t angle, int16_t width, int16_t height, int16_t * tl_x_ptr, int16_t * tl_y_ptr, int16_t * tr_x_ptr, int16_t * tr_y_ptr, int16_t * br_x_ptr, int16_t * br_y_ptr, int16_t * bl_x_ptr, int16_t * bl_y_ptr);

// WZD s030p24
void Draw_Bitmap_Sprite(int16_t x, int16_t y, byte_ptr pict_seg);

// WZD s030p25
void Clipped_Draw_Bitmap_Sprite(int16_t x, int16_t y, byte_ptr pict_seg);

// WZD s030p26
void Draw_Bitmap_To_Bitmap(int16_t x, int16_t y, byte_ptr dst_pict_seg, byte_ptr src_pict_seg);

// WZD s030p27
void Mask_Out_Bitmap_With_Bitmap(int16_t x, int16_t y, SAMB_ptr target_bitmap, SAMB_ptr mask_bitmap);

// WZD s030p28
void Mask_Out_Colors(SAMB_ptr bitmap, int16_t color_start, int16_t color_end);

// WZD s030p29
int16_t Clip_Bitmap(int16_t x1, int16_t y1, int16_t x2, int16_t y2, SAMB_ptr pict_seg);

// WZD s030p30
void Clear_Bitmap_Region(int16_t x1, int16_t y1, int16_t x2, int16_t y2, byte_ptr bitm);

// WZD s030p31
void Gradient_Scale_Bitmap_All(SAMB_ptr pict_seg, uint8_t * colors, int16_t color_count);

// WZD s030p32
void Gradient_Scale_Bitmap_Range(SAMB_ptr pict_seg, uint8_t * colors, int16_t color_count, int16_t first, int16_t last);

// WZD s030p33
int16_t Gradient_Scale_Bitmap(SAMB_ptr pict_seg, uint8_t * colors, int16_t color_count, int16_t first, int16_t last);

// WZD s030p34
void Scale_Bitmap(SAMB_ptr bitmap, int16_t scale_x, int16_t scale_y);

// WZD s030p35
void Open_File_Animation(char * file_name, int16_t entry_num);

// WZD s030p36
void Draw_File_Animation(void);

// WZD s030p37
void Load_File_Animation_Frame(int32_t offset, int32_t size, int16_t logical_page);

// WZD s030p38
int16_t Get_File_Animation_Frame(void);

// WZD s030p39
void Set_File_Animation_Frame(int16_t frame_num);

// WZD s030p40
int16_t Get_Full_Store_Flag(SAMB_ptr p_FLIC_Header);

// WZD s030p41
void Set_Picture_Glassed(SAMB_ptr p_FLIC_Header);

// WZD s030p42
void Outline_Bitmap_Pixels(SAMB_ptr pict_seg, uint8_t outline_color);

// WZD s030p43
void Outline_Bitmap_Pixels_No_Glass(SAMB_ptr pict_seg, uint8_t outline_color);

// WZD s030p44
void Bitmap_Aura_Pixels(SAMB_ptr pict_seg, uint8_t color, uint8_t * color_list);

// WZD s030p45
void Draw_Bitmap_Box(SAMB_ptr pict_seg, int16_t left, int16_t top, int16_t width, int16_t height, uint8_t color);

// WZD s030p46
void Get_Bitmap_Actual_Size(SAMB_ptr bitmap_addr, int16_t * x1, int16_t * y1, int16_t * width, int16_t * height);



/*
    WIZARDS.EXE  seg031
*/

// WZD s031p01
// static void Clipped_Draw_Animated_Sprite(int16_t x1, int16_t y1, int16_t width, int16_t height, int16_t skip_x, int16_t skip_y, byte_ptr frame_data);

// WZD s031p02
// static void Remap_Clipped_Draw_Animated_Sprite(int16_t x1, int16_t y1, int16_t width, int16_t height, int16_t skip_x, int16_t skip_y, byte_ptr frame_data);


/*
    WIZARDS.EXE  seg032
*/

// WZD s032p01
void Clipped_Draw_EMM_Animated_Sprite(int16_t x1, int16_t y1, int16_t width, int16_t height, int16_t skip_x, int16_t skip_y, SAMB_ptr picture, int16_t frame_num);

// WZD s032p02
// Clipped_Map_Next_EMM_Frame()  (static)

// WZD s032p03
// Clipped_Draw_Glassed_EMM_Animated_Sprite()  (static)



/*
    WIZARDS.EXE  seg033
*/

// WZD s033p01
void Create_Multi_Frame_Blank_Bitmap(SAMB_ptr src_pict_seg, SAMB_ptr dst_pict_seg, int16_t frame_idx);

// WZD s033p02
void Add_Picture_To_Bitmap(byte_ptr source_picture, byte_ptr destination_bitmap);

// WZD s033p03
void Add_EMM_Picture_To_Bitmap(SAMB_ptr source_picture, int16_t frame_index, SAMB_ptr destination_bitmap);

// WZD s033p04
// Map_Next_EMM_Frame_2()  (static)

// WZD s033p05
void Draw_Bitmap_Sprite_ASM(int16_t x_start, int16_t y_start, int16_t ofst, byte_ptr pict_seg, int16_t width, int16_t height, int16_t skip_x);

// WZD s033p06
void Draw_Glassed_Bitmap_Sprite_ASM(int16_t x_start, int16_t y_start, int16_t ofst, byte_ptr pict_seg, int16_t width, int16_t height, int16_t skip_x);

// WZD s033p07
void Mask_Bitmap_Pixels(byte_ptr dst, byte_ptr src, int16_t dst_skip_y, int16_t src_skip_y, int16_t width, int16_t height);

// WZD s033p08
void Flip_Bitmap(SAMB_ptr pict_seg);

// WZD s033p09
void Replace_Color(SAMB_ptr pict_seg, uint8_t color_to_replace, uint8_t replacement_color);

// WZD s033p10
void Get_Bitmap_Color_Values(SAMB_ptr pict_seg, uint8_t * intensities);

// WZD s033p11
void Mask_Bitmap_Pixels_Inverse(byte_ptr dst, byte_ptr src, int16_t dst_skip_y, int16_t src_skip_y, int16_t width, int16_t height);

// WZD s033p12
void Clear_Memory2(byte_ptr dst, int16_t n);

// WZD s033p13
void Reduce_Bitmap(SAMB_ptr bitmap, int16_t scale_x, int16_t scale_y);

// WZD s033p14
void Enlarge_Bitmap(SAMB_ptr bitmap, int16_t scale_x, int16_t scale_y);

// WZD s033p15
void Vanish_Bitmap(SAMB_ptr bitmap, int16_t percent);

// WZD s033p16
void Gray_Scale_Bitmap(SAMB_ptr pict_seg, int16_t color_start);

// WZD s033p17
void Inverse_Gray_Scale_Bitmap(byte_ptr bitmap, int16_t color_index);

// WZD s033p18
// void Inverse_Gray_Scale_Bitmap2(byte_ptr bitmap, int16_t color_index);

// WZD s033p19
int16_t Vanish_Random(int16_t n);



#ifdef __cplusplus
}
#endif



#endif /* FLIC_DRAW_H */
