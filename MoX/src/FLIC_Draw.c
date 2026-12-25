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

#include "../../STU/src/STU_GARB.h"  /* Stack_Garbage() */
#include "../../STU/src/STU_CLOG.h"  /* drawing catalog -- STU_CLOG_Draw(), STU_CLOG_Palette_Loaded() */

#include "../../ext/stu_compat.h"

#include "EMS/EMS.h"

#include "angle.h"
#include "file_ani.h"
#include "Allocate.h"  /* Far_Peek_Word(), Far_Poke_Word() */
#include "Fonts.h"
#include "Graphics.h"
#include "LBX_Load.h"
#include "MOX_BASE.h"
#include "MOX_DEF.h"
#include "MOX_T4.h"  /* lbx_seek(), lbx_read_sgmt() */
#include "MOX_TYPE.h"
#include "Util.h"  /* Swap_Short() */

#include <assert.h>
#include <string.h>

#include "FLIC_Draw.h"


/* Forward Declare Static Functions, because out-of-order */
static void Clipped_Draw_Animated_Sprite(int16_t x1, int16_t y1, int16_t width, int16_t height, int16_t skip_x, int16_t skip_y, SAMB_ptr frame_data);
static void Remap_Clipped_Draw_Animated_Sprite(int16_t x1, int16_t y1, int16_t width, int16_t height, int16_t skip_x, int16_t skip_y, SAMB_ptr frame_data);
static SAMB_ptr Picture_EMM_Handle(uint16_t emm_handle_number);
static void Clipped_Map_Next_EMM_Frame(uint16_t * frame_data_offset);
static void Clipped_Draw_Glassed_EMM_Animated_Sprite(int16_t x1, int16_t y1, int16_t width, int16_t height, int16_t skip_x, int16_t skip_y, uint16_t frame_data_offset);
static void Map_Next_EMM_Frame(uint16_t * frame_data_offset);
static void Draw_Glassed_EMM_Animated_Sprite(int16_t x_start, int16_t y_start, SAMB_ptr picture, uint16_t frame_data_offset);



/*
    Video
*/
// WZD dseg:76EC
extern uint8_t * current_video_page;
// WZD s028p02
void Set_Page_Off(void);



// WZD dseg:E860                                                 BEGIN: seg030

// WZD dseg:E860
char file_animation_file_name[16];

// WZD dseg:E870
int16_t file_animation_entry_num;

// WZD dseg:E870                                                 END: seg030



/*
    WZD  seg021
*/

// WZD s021p07
void Set_Animation_Palette(SAMB_ptr p_FLIC_Header, int16_t frame_index)
{
    SAMB_ptr p_FLIC_File = 0;
    int16_t start = 0;
    int16_t count = 0;
    byte_ptr flic_palette_data = 0;
    int16_t itr = 0;
    /* OGBUG  (#386) for an EMS picture the asm maps EMM_Logical_Page_Number to physical page 0 AND to physical page 1 (the second int 67h / 4401h reloads the same number, no inc): a palette block crossing 16 KB past the page start would be read from the wrong page */
    /* asm: when emm_handle_number != 0, maps EMS pages 0 and 1 (int 67h / 4400h, 4401h) and reads from EMS_PFBA + EMM_Logical_Page_Offset */
    /* PLATFORM */  p_FLIC_File = (p_FLIC_Header + 0);  // ~== p_FLIC_File = &p_FLIC_Header[0]  
    /*
        asm: @@HaveEmmHndlNbr
        - an EMS picture's palette is read from the EMS copy of the file, not from the 16-byte header copy
        (a file animation's file_animation_header is only that, so every offset read past it);
        through the EMS emulation, as Draw_File_Animation_Frame_ASM() does.
    */
    if(FLIC_GET_EMM_HANDLE_NUMBER(p_FLIC_Header) != 0)
    {
        Map_EMM_Frame(Picture_EMM_Handle(FLIC_GET_EMM_HANDLE_NUMBER(p_FLIC_Header)), FLIC_GET_EMM_LOGICAL_PAGE_NUMBER(p_FLIC_Header));
        p_FLIC_File = (Get_EMM_Frame_Seg() + FLIC_GET_EMM_LOGICAL_PAGE_OFFSET(p_FLIC_Header));
    }
    if((frame_index == 0) || (GET_1B_OFS(p_FLIC_File, (FLIC_GET_PALETTE_HEADER_OFFSET(p_FLIC_File) + FLIC_PAL_HDR_POS_FRAME_PALETTES)) == 0))
    {
        start = FLIC_GET_PALETTE_COLOR_START(p_FLIC_File);
        count = FLIC_GET_PALETTE_COLOR_COUNT(p_FLIC_File);
        flic_palette_data = (p_FLIC_File + FLIC_GET_PALETTE_DATA_OFFSET(p_FLIC_File));
    }
    else
    {
        flic_palette_data = (p_FLIC_File + FLIC_GET_FRAME_PALETTE_DATA_OFFSET(p_FLIC_File,frame_index));
        start = FLIC_GET_FRAME_PALETTE_COLOR_INDEX(p_FLIC_File,frame_index);
        count = FLIC_GET_FRAME_PALETTE_COLOR_COUNT(p_FLIC_File,frame_index);
        if(count == 0) { return; }
    }
#if STU_CLOG
    STU_CLOG_Palette_Loaded(STU_CLOG_Asset_Name(p_FLIC_Header), frame_index, start, count);  /* CLAUDE */  /* drawing catalog -- a picture's own palette */
#endif
    for(itr = 0; itr < count; itr++)
    {
        *(current_palette + (start * 3) + (itr * 3) + 0) = *(flic_palette_data + (itr * 3) + 0);
        *(current_palette + (start * 3) + (itr * 3) + 1) = *(flic_palette_data + (itr * 3) + 1);
        *(current_palette + (start * 3) + (itr * 3) + 2) = *(flic_palette_data + (itr * 3) + 2);
        *(current_palette + PALETTE_FLAGS_OFFSET + start + itr) = ST_TRUE;
    }
}



/*
    WZD seg024
*/


// WZD s024p07
// Screen_Bitmap_Capture()  — see capture.c

// WZD s024p08
// Capture_Screen_Block()  — see capture.c



/*
    WZD  seg029
*/

// WZD s029p01
void Draw_No_Glassed_Animated_Sprite(int16_t x_start, int16_t y_start, int16_t width, byte_ptr frame_data)
{
    uint8_t * screen_start = 0;
    uint8_t * screen_pos = 0;
    uint8_t packet_op = 0;
    uint8_t data_byte = 0;
    int16_t packet_byte_count = 0;
    uint16_t sequence_byte_count = 0;
    uint16_t itr_op_repeat = 0;

    /* DOMSDOS  out 3C4h, 2 -- select the Map Mask register; the start column's plane mask is the byte at dseg:78A0h + (x_start & 3) */
    screen_start = current_video_page + ((y_start * SCREEN_WIDTH) + x_start);

    do
    {
        screen_pos = screen_start;
        /* DOMSDOS  out 3C5h, ah -- write to this column's plane */
        packet_op = *frame_data++;
        if(packet_op != 0xFF)
        {
            packet_byte_count = (int16_t)((packet_op << 8) | *frame_data++);
            if(packet_op >= 0x80)  /* decode packet */
            {
                packet_byte_count &= 0x7FFF;
                do
                {
                    screen_pos += (frame_data[1] * SCREEN_WIDTH);
                    sequence_byte_count = *frame_data++;
                    frame_data++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        data_byte = *frame_data++;
                        if(data_byte >= 224)  /* run */
                        {
                            itr_op_repeat = ((data_byte & 31) + 1);
                            data_byte = *frame_data++;
                            do
                            {
                                *screen_pos = data_byte;
                                screen_pos += SCREEN_WIDTH;
                            } while(--itr_op_repeat != 0);
                            sequence_byte_count--;
                        }
                        else
                        {
                            *screen_pos = data_byte;
                            screen_pos += SCREEN_WIDTH;
                        }
                    } while(--sequence_byte_count != 0);
                } while(packet_byte_count >= 1);
            }
            else  /* copy packet */
            {
                do
                {
                    screen_pos += (frame_data[1] * SCREEN_WIDTH);
                    sequence_byte_count = *frame_data++;
                    frame_data++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        *screen_pos = *frame_data++;
                        screen_pos += SCREEN_WIDTH;
                    } while(--sequence_byte_count != 0);
                } while(packet_byte_count >= 1);
            }
        }
        screen_start++;
    } while(--width != 0);
}


// WZD s029p02
void Draw_Glassed_Animated_Sprite(int16_t x_start, int16_t y_start, int16_t width, byte_ptr frame_data)
{
    uint8_t * screen_start = 0;
    uint8_t * screen_pos = 0;
    uint8_t packet_op = 0;
    uint8_t data_byte = 0;
    int16_t packet_byte_count = 0;
    uint16_t sequence_byte_count = 0;
    uint16_t itr_op_repeat = 0;

    /* DOMSDOS  the start column's plane mask is the byte at dseg:78A0h + (x_start & 3); the high nibble of ah keeps the plane number for the Read Map Select register */
    screen_start = current_video_page + ((y_start * SCREEN_WIDTH) + x_start);

    do
    {
        screen_pos = screen_start;
        /* DOMSDOS  out 3CEh, 4 / out 3CFh -- read this column's plane; out 3C4h, 2 / out 3C5h -- write to it */
        packet_op = *frame_data++;
        if(packet_op != 0xFF)
        {
            packet_byte_count = (int16_t)((packet_op << 8) | *frame_data++);
            if(packet_op < 0x80)  /* copy packet */
            {
                do
                {
                    screen_pos += (frame_data[1] * SCREEN_WIDTH);
                    sequence_byte_count = *frame_data++;
                    frame_data++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        data_byte = *frame_data++;
                        if(data_byte >= 232) { *screen_pos = glass_remap_colors[((data_byte - 232) * 256) + *screen_pos]; }
                        else { *screen_pos = data_byte; }
                        screen_pos += SCREEN_WIDTH;
                    } while(--sequence_byte_count != 0);
                } while(packet_byte_count >= 1);
            }
            else  /* decode packet */
            {
                packet_byte_count &= 0x7FFF;
                do
                {
                    screen_pos += (frame_data[1] * SCREEN_WIDTH);
                    sequence_byte_count = *frame_data++;
                    frame_data++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        data_byte = *frame_data++;
                        if(data_byte >= 224)  /* run */
                        {
                            itr_op_repeat = ((data_byte & 31) + 1);
                            data_byte = *frame_data++;
                            if(data_byte >= 232)
                            {
                                do
                                {
                                    *screen_pos = glass_remap_colors[((data_byte - 232) * 256) + *screen_pos];
                                    screen_pos += SCREEN_WIDTH;
                                } while(--itr_op_repeat != 0);
                            }
                            else
                            {
                                do
                                {
                                    *screen_pos = data_byte;
                                    screen_pos += SCREEN_WIDTH;
                                } while(--itr_op_repeat != 0);
                            }
                            sequence_byte_count--;
                        }
                        else if(data_byte >= 232)  /* OGBUG: dead code -- a byte >= 232 has already been taken as a run by the >= 224 test above, so a single glass pixel is never drawn here */
                        {
                            *screen_pos = glass_remap_colors[((data_byte - 232) * 256) + *screen_pos];
                            screen_pos += SCREEN_WIDTH;
                        }
                        else
                        {
                            *screen_pos = data_byte;
                            screen_pos += SCREEN_WIDTH;
                        }
                    } while(--sequence_byte_count != 0);
                } while(packet_byte_count >= 1);
            }
        }
        screen_start++;
    } while(--width != 0);
}


// WZD seg029:02EC
static uint16_t CS029_emm_logical_page = 0;
// WZD seg029:02EE
static uint16_t CS029_emm_handle = 0;
// WZD seg029:02F0
static uint16_t CS029_width = 0;


// WZD s029p03
/*
    Draw() of a picture held in EMS: the header in conventional memory gives the EMS handle, the logical page and the offset of the picture there. Maps four pages
    (Fast_Map_EMM_Frame()), finds the frame (offset + 1, in 16K pages), maps from its page, then decodes it as Draw_No_Glassed_Animated_Sprite() does, mapping the next pages
    (Map_Next_EMM_Frame()) whenever a column starts at 0C000h or past it; a remap picture goes to Draw_Glassed_EMM_Animated_Sprite() instead.
*/
void Draw_EMM_Animated_Sprite(int16_t x_start, int16_t y_start, SAMB_ptr picture, int16_t frame_num)
{
    uint8_t * screen_start = 0;
    uint8_t * screen_pos = 0;
    uint8_t packet_op = 0;
    uint8_t data_byte = 0;
    int16_t packet_byte_count = 0;
    uint16_t sequence_byte_count = 0;
    uint16_t itr_op_repeat = 0;
    uint16_t itr_width = 0;
    uint16_t emm_handle_number = 0;
    uint16_t logical_page = 0;
    uint16_t header_offset = 0;
    uint16_t frame_data_offset = 0;
    uint32_t frame_offset = 0;
    uint8_t glass_flag = 0;

    CS029_width = FLIC_GET_WIDTH(picture);
    emm_handle_number = GET_1B_OFS(picture, FLIC_HDR_POS_EMM_HANDLE_NUMBER);
    logical_page = GET_1B_OFS(picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER);
    header_offset = GET_2B_OFS(picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET);
    Fast_Map_EMM_Frame(logical_page, Picture_EMM_Handle(emm_handle_number));

    frame_offset = GET_4B_OFS(EMS_PFBA, (header_offset + (frame_num * 4) + 18));
    frame_offset++;
    logical_page = (uint16_t)((frame_offset >> 14) + GET_1B_OFS(picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER));
    frame_data_offset = (uint16_t)((frame_offset & 0x3FFF) + GET_2B_OFS(picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET));
    if(frame_data_offset >= 49152)
    {
        frame_data_offset -= 49152;
        logical_page += 3;
    }
    CS029_emm_logical_page = logical_page;

    glass_flag = GET_1B_OFS(EMS_PFBA, (header_offset + FLIC_HDR_POS_GLASS_FLAG));

    emm_handle_number = GET_1B_OFS(picture, FLIC_HDR_POS_EMM_HANDLE_NUMBER);
    CS029_emm_handle = emm_handle_number;
    // INT 67h  AX = 4400h  BX = logical_page        DX = emm_handle_number
    // INT 67h  AX = 4401h  BX = (logical_page + 1)  DX = emm_handle_number
    /* OGBUG: maps only physical pages 0 and 1 to the frame; 2 and 3 keep the header's pages from the Fast_Map_EMM_Frame() above, but the next map waits for 0C000h, so frame data past 8000h is read from the wrong pages. Clipped_Draw_EMM_Animated_Sprite() maps all four. Not reproduced: the EMS emulation's page frame is a window onto the whole handle, not four separately mapped pages. */
    Map_EMM_Frame(Picture_EMM_Handle(emm_handle_number), logical_page);

    if(glass_flag != 0)
    {
        Draw_Glassed_EMM_Animated_Sprite(x_start, y_start, picture, frame_data_offset);  /* asm: the frame data offset goes in SI */
        return;
    }

    /* DOMSDOS  out 3C4h, 2 -- select the Map Mask register; the start column's plane mask is the byte at dseg:78A0h + (x_start & 3) */
    screen_start = current_video_page + ((y_start * SCREEN_WIDTH) + x_start);

    itr_width = CS029_width;

    do
    {
        screen_pos = screen_start;
        if(frame_data_offset >= 49152) { Map_Next_EMM_Frame(&frame_data_offset); }
        /* DOMSDOS  out 3C5h, ah -- write to this column's plane */
        packet_op = EMS_PFBA[frame_data_offset++];
        if(packet_op != 0xFF)
        {
            packet_byte_count = (int16_t)((packet_op << 8) | EMS_PFBA[frame_data_offset++]);
            if(packet_op < 0x80)  /* copy packet */
            {
                do
                {
                    screen_pos += (EMS_PFBA[(frame_data_offset + 1)] * SCREEN_WIDTH);
                    sequence_byte_count = EMS_PFBA[frame_data_offset++];
                    frame_data_offset++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        *screen_pos = EMS_PFBA[frame_data_offset++];
                        screen_pos += SCREEN_WIDTH;
                    } while(--sequence_byte_count != 0);
                } while(packet_byte_count >= 1);
            }
            else  /* decode packet */
            {
                packet_byte_count &= 0x7FFF;
                do
                {
                    screen_pos += (EMS_PFBA[(frame_data_offset + 1)] * SCREEN_WIDTH);
                    sequence_byte_count = EMS_PFBA[frame_data_offset++];
                    frame_data_offset++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        data_byte = EMS_PFBA[frame_data_offset++];
                        if(data_byte >= 224)  /* run */
                        {
                            itr_op_repeat = ((data_byte & 31) + 1);
                            data_byte = EMS_PFBA[frame_data_offset++];
                            do
                            {
                                *screen_pos = data_byte;
                                screen_pos += SCREEN_WIDTH;
                            } while(--itr_op_repeat != 0);
                            sequence_byte_count--;
                        }
                        else
                        {
                            *screen_pos = data_byte;
                            screen_pos += SCREEN_WIDTH;
                        }
                    } while(--sequence_byte_count != 0);
                } while(packet_byte_count >= 1);
            }
        }
        screen_start++;
    } while(--itr_width != 0);
}


// WZD s029p04
/*
    Maps the next pages of the picture: four from three on from CS029_emm_logical_page, and moves the data offset back by 0C000h.
    The asm takes and returns the frame data offset in SI.
*/
static void Map_Next_EMM_Frame(uint16_t * frame_data_offset)
{
    CS029_emm_logical_page += 3;
    Fast_Map_EMM_Frame(CS029_emm_logical_page, Picture_EMM_Handle(CS029_emm_handle));
    *frame_data_offset -= 49152;
}


// WZD s029p05
/*
    The remap decoder for an EMS picture: Draw_EMM_Animated_Sprite()'s decoding, with every byte >= 0E8h drawn as glass_remap_colors[(byte - 0E8h) * 256 + the pixel under it], as
    Draw_Glassed_Animated_Sprite() does. Called from Draw_EMM_Animated_Sprite() with the frame's pages already mapped; the asm takes the frame data offset in SI.
    picture is passed, but not used.
*/
static void Draw_Glassed_EMM_Animated_Sprite(int16_t x_start, int16_t y_start, SAMB_ptr picture, uint16_t frame_data_offset)
{
    uint8_t * screen_start = 0;
    uint8_t * screen_pos = 0;
    uint8_t packet_op = 0;
    uint8_t data_byte = 0;
    int16_t packet_byte_count = 0;
    uint16_t sequence_byte_count = 0;
    uint16_t itr_op_repeat = 0;
    uint16_t itr_width = 0;

    /* DOMSDOS  the start column's plane mask is the byte at dseg:78A0h + (x_start & 3); the high nibble of ah keeps the plane number for the Read Map Select register */
    screen_start = current_video_page + ((y_start * SCREEN_WIDTH) + x_start);

    itr_width = CS029_width;

    do
    {
        screen_pos = screen_start;
        if(frame_data_offset >= 49152) { Map_Next_EMM_Frame(&frame_data_offset); }
        /* DOMSDOS  out 3CEh, 4 / out 3CFh -- read this column's plane; out 3C4h, 2 / out 3C5h -- write to it */
        packet_op = EMS_PFBA[frame_data_offset++];
        if(packet_op != 0xFF)
        {
            packet_byte_count = (int16_t)((packet_op << 8) | EMS_PFBA[frame_data_offset++]);
            if(packet_op < 0x80)  /* copy packet */
            {
                do
                {
                    screen_pos += (EMS_PFBA[(frame_data_offset + 1)] * SCREEN_WIDTH);
                    sequence_byte_count = EMS_PFBA[frame_data_offset++];
                    frame_data_offset++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        data_byte = EMS_PFBA[frame_data_offset++];
                        if(data_byte >= 232) { *screen_pos = glass_remap_colors[((data_byte - 232) * 256) + *screen_pos]; }
                        else { *screen_pos = data_byte; }
                        screen_pos += SCREEN_WIDTH;
                    } while(--sequence_byte_count != 0);
                } while(packet_byte_count >= 1);
            }
            else  /* decode packet */
            {
                packet_byte_count &= 0x7FFF;
                do
                {
                    screen_pos += (EMS_PFBA[(frame_data_offset + 1)] * SCREEN_WIDTH);
                    sequence_byte_count = EMS_PFBA[frame_data_offset++];
                    frame_data_offset++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        data_byte = EMS_PFBA[frame_data_offset++];
                        if(data_byte >= 224)  /* run */
                        {
                            itr_op_repeat = ((data_byte & 31) + 1);
                            data_byte = EMS_PFBA[frame_data_offset++];
                            if(data_byte >= 232)
                            {
                                do
                                {
                                    *screen_pos = glass_remap_colors[((data_byte - 232) * 256) + *screen_pos];
                                    screen_pos += SCREEN_WIDTH;
                                } while(--itr_op_repeat != 0);
                            }
                            else
                            {
                                do
                                {
                                    *screen_pos = data_byte;
                                    screen_pos += SCREEN_WIDTH;
                                } while(--itr_op_repeat != 0);
                            }
                            sequence_byte_count--;
                        }
                        else if(data_byte >= 232)  /* OGBUG: dead code -- a byte >= 232 has already been taken as a run by the >= 224 test above, so a single glass pixel is never drawn here */
                        {
                            *screen_pos = glass_remap_colors[((data_byte - 232) * 256) + *screen_pos];
                            screen_pos += SCREEN_WIDTH;
                        }
                        else
                        {
                            *screen_pos = data_byte;
                            screen_pos += SCREEN_WIDTH;
                        }
                    } while(--sequence_byte_count != 0);
                } while(packet_byte_count >= 1);
            }
        }
        screen_start++;
    } while(--itr_width != 0);
}



/*
    WZD seg030
*/


// WZD s030p01
void Copy_Bitmap_To_Bitmap(SAMB_ptr target_bitmap, SAMB_ptr source_bitmap)
{
    int16_t width = 0;
    int16_t height = 0;
    int16_t length = 0;
    width = Far_Peek_Word(source_bitmap, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(source_bitmap, FLIC_HDR_POS_HEIGHT);
    length = (SZ_FLIC_HDR + (width * height));
    Copy_Memory(target_bitmap, source_bitmap, length);
}


// WZD s030p02
/*
    Makes pict_seg a width x height bitmap with every pixel transparent. Create_Filled_Bitmap() writes the same header and fills the pixels with a color instead.
    The current frame word is set to 0DE0Ah; nothing in WIZARDS.EXE or MAGIC.EXE reads it back.
*/
void Create_Blank_Bitmap(int16_t width, int16_t height, byte_ptr pict_seg)
{
    uint16_t length = 0;
    uint16_t counter = 0;
    byte_ptr dst_sgmt = 0;
    uint16_t dst_ofst = 0;
    Far_Poke_Word(pict_seg, FLIC_HDR_POS_WIDTH, width);
    Far_Poke_Word(pict_seg, FLIC_HDR_POS_HEIGHT, height);
    Far_Poke_Word(pict_seg, FLIC_HDR_POS_CURRENT_FRAME, 0xDE0A);
    Far_Poke_Word(pict_seg, FLIC_HDR_POS_FRAME_COUNT, 0);
    Far_Poke_Word(pict_seg, BITMAP_HDR_POS_GLASS_FLAG, 0);
    length = width * height;
    dst_sgmt = pict_seg;
    dst_ofst = SZ_FLIC_HDR;
    counter = length;
    while(counter > 0)
    {
        *(dst_sgmt + dst_ofst) = ST_TRANSPARENT;
        dst_ofst++;
        counter--;
    }
}


// WZD s030p03
/**
 * In-place vertical column shearing and perspective distortion engine.
 * Refactored for linear flat memory arrays from legacy 16-bit register syntax.
 */
void Shear_Bitmap_Y(int16_t x1, int16_t shear1, int16_t x2, int16_t shear2, byte_ptr bitmap)
{
    int16_t width = 0;
    int16_t height = 0;
    int16_t x = 0;  // the horizontal loop column cursor
    int16_t i = 0;  // the vertical row cursor loop index ..  handles both the pixel-shifting iteration and the transparency-filling loops
    int32_t shear_add = 0;
    int32_t shear = 0;
    int16_t current_shear = 0;
    byte_ptr bitmap_array = NULL;
    int16_t ofst = 0;
    int16_t clipped_image_height = 0;  // DNE in Shear_Bitmap_Y(), calc'd in Shear_Y_Negative_()/Shear_Y_Positive_()

    /* Extract dimensions directly from the raw asset header descriptors */
    width = Far_Peek_Word(bitmap, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(bitmap, FLIC_HDR_POS_HEIGHT);

    /* Horizontal bounding box safety clip adjustments */
    if(x1 < 0) { x1 = 0; }
    if(x2 > width) { x2 = width; }

    if(x1 > x2)
    {
        Swap_Short(&x1, &x2);
        Swap_Short(&shear1, &shear2);
    }

    /* Compute initial 16.16 fixed-point accumulation values scaled by 1000 */
    shear = (int32_t)shear1 * 1000;

    if(x2 == x1)
    {
        shear_add = 0;
    }
    else
    {
        /* Replicate long multiplication/division gradient path scaling updates */
        shear_add = ((int32_t)(shear2 - shear1) * 1000) / (x2 - x1);
    }

    /* Locate the pixel data segment following standard header layouts */
    bitmap_array = (bitmap + SZ_FLIC_HDR);

    /* Initialize workspace tracker offsets mapping to column-major layouts */
    ofst = (x1 * height);
    
    for(x = x1; x <= x2; ++x)
    {
        current_shear = (shear / 1000);

        if(current_shear != 0)
        {
            if(current_shear < 0)
            {
                /* MoO2 Shear_Y_Negative_() */
                /* Negative Shear Path: Shift column up, erase trailing bottom pixels */
                clipped_image_height = (height + current_shear);
                
                if(clipped_image_height > 0)
                {
                    i = 0;
                    do {
                        bitmap_array[ofst + i] = bitmap_array[ofst + i - current_shear];
                        i++;
                    } while(i < clipped_image_height);
                    
                    /* Pad clear remaining column slots down to image floor */
                    while(i < height)
                    {
                        bitmap_array[i + ofst] = ST_TRANSPARENT;
                        i++;
                    }
                }
                else
                {
                    /* If shear exceeds bounds, fill the entire active column tracking row with zero */
                    i = 0;
                    do {
                        bitmap_array[i + ofst] = ST_TRANSPARENT;
                        i++;
                    } while(i < height);
                }
            } 
            else
            {
                /* MoO2 Shear_Y_Positive_() */
                /* Positive Shear Path: Shift column down, erase top pixels */
                clipped_image_height = (height - current_shear);
                
                if(clipped_image_height > 0)
                {
                    /* Process from bottom to top to prevent copy collisions */
                    i = height - 1;
                    do {
                        bitmap_array[ofst + i] = bitmap_array[ofst + i - current_shear];
                        i--;
                    } while(i >= current_shear);
                    
                    /* Pad clear remaining column headers from top down */
                    i = 0;
                    while(i < current_shear)
                    {
                        bitmap_array[ofst + i] = ST_TRANSPARENT;
                        i++;
                    }
                }
                else
                {
                    /* Total shear collapse coverage safety override */
                    i = 0;
                    do {
                        bitmap_array[ofst + i] = ST_TRANSPARENT;
                        i++;
                    } while(i < height);
                }
            }
        }

        /* Update fixed point accumulations and step pointer to next column */
        shear += shear_add;
        ofst += height;
    }
}


// WZD s030p04
void Shear_Array_Bitmap_Y(int8_t * shear_array, SAMB_ptr bitmap)
{
    byte_ptr bitmap_array = NULL;
    int16_t warped_height = 0;
    int16_t current_shear = 0;
    int16_t x = 0;
    int16_t height = 0;
    int16_t width = 0;
    int16_t ofst = 0;
    int16_t i = 0;
    width = Far_Peek_Word(bitmap, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(bitmap, FLIC_HDR_POS_HEIGHT);
    bitmap_array = (bitmap + SZ_FLIC_HDR);
    ofst = 0;
    for(x = 0; x < width; x++)
    {
        current_shear = shear_array[x];
        if(current_shear == 0) { continue; }
        if(current_shear < 0)
        {
            /* Negative */
            /* Warp Up: current_shear pixels towards lower indices (top of screen) */
            warped_height = (height + current_shear);
            if(warped_height > 0)
            {
                i = 0;
                while(i < warped_height)
                {
                    /* Move pixel from below to current position */
                    bitmap_array[ofst + i] = bitmap_array[ofst + i - current_shear];
                    i++;
                }
                /* Fill vacated bottom area with transparent color */
                while(i < height)
                {
                    bitmap_array[ofst + i] = ST_TRANSPARENT;
                    i++;
                }
            }
            else
            {
                if(warped_height < 0)
                {
                    /* Entire column is shifted out upwards */
                    for(i = 0; i < height; i++)
                    {
                        bitmap_array[ofst + i] = ST_TRANSPARENT;
                    }
                }
            }
        }
        else
        {
            /* Positive */
            /* Warp Down: shift pixels towards higher indices (bottom of screen) */
            warped_height = (height - current_shear);
            if(warped_height > 0)
            {
                /* Move pixels from top to bottom, iterating backwards to avoid overwriting */
                i = (height - 1);
                while(i >= current_shear)
                {
                    bitmap_array[ofst + i] = bitmap_array[ofst + i - current_shear];
                    i--;
                }
                /* Fill vacated top area with transparent color */
                for(i = 0; i < current_shear; i++)
                {
                    bitmap_array[ofst + i] = ST_TRANSPARENT;
                }
            }
            else
            {
                if(warped_height < 0)
                {
                    /* Entire column is shifted out downwards */
                    for(i = 0; i < height; i++)
                    {
                        bitmap_array[ofst + i] = ST_TRANSPARENT;
                    }
                }
            }
        }
        /* Advance the base memory pointer to the start of the next column */
        ofst += height;
    }
}


// WZD s030p05
void Shear_Array_Bitmap_X(int8_t * shear_array, SAMB_ptr bitmap)
{
    int16_t width = 0;
    int16_t height = 0;
    int16_t y = 0;
    int16_t current_shear = 0;
    int16_t niu_var1 = 0;
    int16_t niu_var2 = 0;
    int16_t warped_width = 0;
    int16_t shear_add = 0;
    byte_ptr bitmap_array = NULL;
    int16_t total_pixels = 0;
    int16_t i = 0;
    width = Far_Peek_Word(bitmap, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(bitmap, FLIC_HDR_POS_HEIGHT);
    /* bitmap_array points to the start of pixel data (header is usually 16 bytes / 1 paragraph) */
    bitmap_array = (bitmap + SZ_FLIC_HDR);
    niu_var2 = 0;
    total_pixels = (width * height);
    for(y = 0; y < height; y++)
    {
        current_shear = shear_array[y];
        /* Because the image is stored in column-major order, shifting 1 pixel horizontally requires jumping by 'height' bytes in memory. */
        shear_add = current_shear * height;
        if(current_shear == 0) { continue; }
        if(current_shear < 0)
        {
            /* Negative Shift (Left) */
            warped_width = width + current_shear;
            if(warped_width > 0)
            {
                for(i = y; i < total_pixels; i += height)
                {
                    /* Shift pixels left by current_shear columns */
                    bitmap_array[i] = bitmap_array[i - shear_add];
                    
                }
                /* Fill remaining pixels in row with transparent color (0) */
                for(i = (y + warped_width * height); i < total_pixels; i += height)
                {
                    bitmap_array[i + niu_var2] = ST_TRANSPARENT;
                }
            }
            else
            {
                /* Entire line shifted out or zero width */
                /* Shift is larger than the image, zero out the whole row */
                if(warped_width < 0)
                {
                    for(i = y; i < total_pixels; i += height)
                    {
                        bitmap_array[i] = ST_TRANSPARENT;
                    }
                }
            }
        }
        else
        {
            /* Positive Shift (Right) */
            /* OGBUG: uses height instead of width for warped_width calculation */
            warped_width = (height - current_shear);
            if(warped_width > 0)
            {
                /* OGBUG: i is undefined here; it contains the last value from the previous block */
                niu_var1 = bitmap_array[i];
                /* OGBUG: loop condition 'i >= 0' incorrect; should stop at (i >= shear_add); reads up to -18 on bitmap_array */
                /* Shift pixels right by current_shear columns */
                /* Shift pixels right. We iterate backwards to avoid overwriting pixels we haven't shifted yet. */
                /* Start from the last pixel in the row and move backwards */
                for(i = (total_pixels - height + y); i >= 0; i -= height)
                {
                    bitmap_array[i] = bitmap_array[i - shear_add];
                }
                /* Fill the start of the row with transparent color (0) */
                /* Cleanup: Zero out the left side gap left by the shift */
                for(i = y; i < shear_add; i += height)
                {
                    bitmap_array[i] = ST_TRANSPARENT;
                }
            }
            else
            {
                /* Entire line shifted out or zero width */
                if(warped_width < 0)
                {
                    for(i = y; i < total_pixels; i += height)
                    {
                        bitmap_array[i] = ST_TRANSPARENT;
                    }
                }
            }
        }
    }
}


// WZD s030p06
/*
    Makes pict_seg a width x height bitmap with every pixel set to color; the header is the one Create_Blank_Bitmap() writes.
*/
void Create_Filled_Bitmap(int16_t width, int16_t height, byte_ptr pict_seg, uint8_t color)
{
    int16_t length = 0;
    int16_t itr_length = 0;
    Far_Poke_Word(pict_seg, FLIC_HDR_POS_WIDTH, width);
    Far_Poke_Word(pict_seg, FLIC_HDR_POS_HEIGHT, height);
    Far_Poke_Word(pict_seg, FLIC_HDR_POS_CURRENT_FRAME, 0xDE0A);
    Far_Poke_Word(pict_seg, FLIC_HDR_POS_FRAME_COUNT, 0);
    Far_Poke_Word(pict_seg, BITMAP_HDR_POS_GLASS_FLAG, 0);
    length = width * height;
    for(itr_length = 0; itr_length < length; itr_length++)
    {
        *(pict_seg + SZ_FLIC_HDR + itr_length) = color;
    }
}


// WZD s030p07
/*
    Adds shift_by to every pixel of the rectangle (left, top)-(right, bottom) of a picture (8-bit wrap). Pictures are stored a column at a time, height bytes per column.
*/
/* OGBUG: dead code -- no caller */
void Shift_Bitmap_Block_Colors(int16_t left, int16_t top, int16_t right, int16_t bottom, SAMB_ptr pict_seg, int16_t shift_by)
{
    int16_t unused_local = 0;
    int16_t skip_height = 0;
    int16_t draw_width = 0;
    int16_t draw_height = 0;
    int16_t start_offset = 0;
    int16_t image_width = 0;
    int16_t image_height = 0;
    uint8_t * pixel = 0;     /* read and written in place */
    uint8_t skip = 0;
    uint8_t rows = 0;
    uint16_t columns = 0;

    image_width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);  /* OGBUG: dead store */
    image_height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);
    draw_height = ((bottom - top) + 1);
    start_offset = ((left * image_height) + SZ_FLIC_HDR - image_height + draw_height + top);
    skip_height = (image_height - draw_height);
    draw_width = ((right - left) + 1);
    unused_local = shift_by;  /* OGBUG: dead store */

    pixel = (pict_seg + (uint16_t)start_offset);
    skip = (uint8_t)skip_height;  /* OGBUG: the column skip is kept in a byte (bh) -- a picture more than 255 rows taller than the rectangle is walked wrong */
    columns = (uint16_t)draw_width;
    do
    {
        pixel += skip;
        rows = (uint8_t)draw_height;
        do
        {
            *pixel = (uint8_t)(*pixel + shift_by);
            pixel++;
        } while(--rows != 0);
    } while(--columns != 0);
}


// WZD s030p08
/*
    Replace_Color() inside the rectangle (left, top)-(right, bottom) only: every pixel equal to old_color becomes new_color.
*/
/* OGBUG: dead code -- no caller */
void Replace_Bitmap_Block_Color(int16_t left, int16_t top, int16_t right, int16_t bottom, SAMB_ptr pict_seg, int16_t old_color, int16_t new_color)
{
    int16_t skip_height = 0;
    int16_t draw_width = 0;
    int16_t draw_height = 0;
    int16_t start_offset = 0;
    int16_t image_width = 0;
    int16_t image_height = 0;
    uint8_t * src = 0;
    uint8_t * dst = 0;
    uint8_t skip = 0;
    uint8_t rows = 0;
    uint16_t columns = 0;
    uint8_t pixel = 0;
    image_width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);  /* OGBUG: dead store */
    image_height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);
    draw_height = ((bottom - top) + 1);
    start_offset = ((left * image_height) + SZ_FLIC_HDR - image_height + draw_height + top);
    skip_height = (image_height - draw_height);
    draw_width = ((right - left) + 1);
    src = (pict_seg + (uint16_t)start_offset);
    dst = src;
    skip = (uint8_t)skip_height;  /* OGBUG: the column skip is kept in a byte (bh), as in Shift_Bitmap_Block_Colors() */
    columns = (uint16_t)draw_width;
    do
    {
        src += skip;
        dst += skip;
        rows = (uint8_t)draw_height;
        do
        {
            pixel = *src++;
            dst++;
            if(pixel == (uint8_t)old_color)
            {
                dst--;
                *dst++ = (uint8_t)new_color;
            }
        } while(--rows != 0);
    } while(--columns != 0);
}


// WZD s030p09
/*
    replaces all colors with replacement color, excluding transparent
*/
void Replace_Color_All(SAMB_ptr pict_seg, int16_t replacement_color)
{
    int16_t pict_size = 0;
    int16_t width = 0;
    int16_t height = 0;
    uint8_t * src_ptr = NULL;
    uint8_t * dst_ptr = NULL;
    uint8_t pixel = 0;
    width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);
    pict_size = width * height;
    src_ptr = (uint8_t *)(pict_seg + SZ_FLIC_HDR);
    dst_ptr = (uint8_t *)(pict_seg + SZ_FLIC_HDR);
    while(pict_size--)
    {
        pixel = *src_ptr++;
        dst_ptr++;
        if(pixel != ST_TRANSPARENT)
        {
            dst_ptr--;
            pixel = (uint8_t)replacement_color;
            *dst_ptr++ = pixel;
        }
    }
}


// WZD s030p10
void Draw_Palette(SAMB_ptr picture)
{
    struct s_FLIC_HDR animation_header;
    Copy_Memory((uint8_t *)&animation_header, picture, sizeof(struct s_FLIC_HDR));
    if(animation_header.palette_header_offset != 0)
    {
        Set_Animation_Palette(picture, 0);
    }
}


// WZD s030p11
/*
    Draws the picture's current frame at (x_start, y_start) and moves its current frame on, back to the loop frame after the last one. Sets the frame's palette first
    when the picture has one. A picture held in EMS (the file animation) is drawn by Draw_EMM_Animated_Sprite(); any other by Draw_No_Glassed_Animated_Sprite(),
    or Draw_Glassed_Animated_Sprite() when its glass flag is set.
*/
void Draw(int16_t x_start, int16_t y_start, SAMB_ptr picture)
{
    struct s_FLIC_HDR animation_header = { 0 };
    int16_t current_frame = 0;
    int16_t next_frame = 0;
    unsigned int frame_offset = 0;
    unsigned short flic_frame_offset_sgmt = 0;
    unsigned short flic_frame_offset_ofst = 0;
    byte_ptr source_start = 0;
    int16_t glass_flag = 0;
#if STU_CLOG
    STU_CLOG_Draw(x_start, y_start, FLIC_GET_WIDTH(picture), FLIC_GET_HEIGHT(picture), picture);  /* CLAUDE */  /* drawing catalog */
#endif
    Copy_Memory((uint8_t *)&animation_header, picture, sizeof(struct s_FLIC_HDR));
    current_frame = animation_header.current_frame;
    animation_header.current_frame++;
    if(animation_header.current_frame >= animation_header.frame_count)
    {
        Far_Poke_Word(picture, FLIC_HDR_POS_CURRENT_FRAME, animation_header.loop_frame);
    }
    else
    {
        Far_Poke_Word(picture, FLIC_HDR_POS_CURRENT_FRAME, animation_header.current_frame);
    }
    if(animation_header.palette_header_offset != 0) { Set_Animation_Palette(picture, current_frame); }
    if(animation_header.emm_handle_number == 0)
    {
        glass_flag = FLIC_GET_GLASS_FLAG(picture);
        frame_offset = FLIC_GET_FRAME_OFFSET(picture, current_frame);
        source_start = picture + (frame_offset + 1);
        if(glass_flag == 0) { Draw_No_Glassed_Animated_Sprite(x_start, y_start, animation_header.width, source_start); }
        else { Draw_Glassed_Animated_Sprite(x_start, y_start, animation_header.width, source_start); }
    }
    else
    {
        Draw_EMM_Animated_Sprite(x_start, y_start, picture, current_frame);
    }
}


// WZD s030p12
void Clipped_Draw(int16_t x, int16_t y, SAMB_ptr picture)
{
    struct s_FLIC_HDR l_animation_header;
    int16_t skip_y;
    int16_t skip_x;
    int16_t actual_height;
    int16_t actual_width;
    int16_t y2;
    int16_t x2;
    int16_t current_frame;
    int16_t glass_flag;
    int16_t start_x;
    int16_t start_y;
    uint16_t frame_offset;
    byte_ptr frame_data;
    if((x > screen_window_x2) || (y > screen_window_y2)) { return; }
    Copy_Memory((uint8_t *)&l_animation_header, picture, 16);
    x2 = x + l_animation_header.width - 1;
    if(x2 < screen_window_x1) { return; }
    y2 = y + l_animation_header.height - 1;
    if(y2 < screen_window_y1) { return; }
    if(x < screen_window_x1)
    {
        skip_x = screen_window_x1 - x;
        start_x = screen_window_x1;
    }
    else
    {
        skip_x = 0;
        start_x = x;
    }
    if(y < screen_window_y1)
    {
        skip_y = screen_window_y1 - y;
        start_y = screen_window_y1;
    }
    else
    {
        skip_y = 0;
        start_y = y;
    }
    if(x2 >= screen_window_x2) { actual_width = screen_window_x2 - start_x + 1; }
    else { actual_width = x2 - start_x + 1; }
    if(y2 >= screen_window_y2) { actual_height = screen_window_y2 - start_y + 1; }
    else { actual_height = y2 - start_y + 1; }
    current_frame = l_animation_header.current_frame;
    l_animation_header.current_frame += 1;
    if(l_animation_header.current_frame < l_animation_header.frame_count) { Far_Poke_Word(picture, FLIC_HDR_POS_CURRENT_FRAME, l_animation_header.current_frame); }
    else { Far_Poke_Word(picture, FLIC_HDR_POS_CURRENT_FRAME, l_animation_header.loop_frame); }
    if(l_animation_header.palette_header_offset != 0) { Set_Animation_Palette(picture, current_frame); }
    if(l_animation_header.emm_handle_number != 0) { Clipped_Draw_EMM_Animated_Sprite(start_x, start_y, actual_width, actual_height, skip_x, skip_y, picture, current_frame); return; }
    frame_offset = FLIC_GET_FRAME_OFFSET(picture, current_frame);
    frame_data = picture + frame_offset + 1;
    glass_flag = FLIC_GET_GLASS_FLAG(picture);
    if(glass_flag == ST_FALSE) { Clipped_Draw_Animated_Sprite(start_x, start_y, actual_width, actual_height, skip_x, skip_y, frame_data); }
    else { Remap_Clipped_Draw_Animated_Sprite(start_x, start_y, actual_width, actual_height, skip_x, skip_y, frame_data); }
}


// WZD s030p13
// NOTE: Draw_Picture_To_Bitmap(SAMB_ptr src_pict_seg) ~== Draw(SAMB_ptr p_FLIC_File)
void Draw_Picture_To_Bitmap(SAMB_ptr source_picture, SAMB_ptr destination_bitmap)
{
    struct s_FLIC_HDR animation_header = { 0 };
    int16_t current_frame = 0;
    int8_t full_store_flag = 0;
    int16_t frame_start = 0;
    int16_t frame_idx = 0;
    int16_t itr_frames = 0;
    uint32_t frame_offset = 0;
    byte_ptr source_start = 0;
    int16_t loop_frame_index = 0;  // DNE in Dasm
    int16_t frame_count = 0;  // DNE in Dasm
    int16_t emm_offset = 0;
    int16_t emm_page = 0;
    int16_t emm_handle = 0;

    /*
        BEGIN: same as Draw()
    */
    Copy_Memory((uint8_t *)&animation_header, source_picture, sizeof(struct s_FLIC_HDR));
    current_frame = animation_header.current_frame;
    animation_header.current_frame++;
    if(animation_header.current_frame >= animation_header.frame_count) { Far_Poke_Word(source_picture, FLIC_HDR_POS_CURRENT_FRAME, animation_header.loop_frame); }
    else { Far_Poke_Word(source_picture, FLIC_HDR_POS_CURRENT_FRAME, animation_header.current_frame); }
    if(animation_header.palette_header_offset != 0) { Set_Animation_Palette(source_picture, current_frame); }
    /*
        END: same as Draw()
    */

   Create_Multi_Frame_Blank_Bitmap(source_picture, destination_bitmap, current_frame);

    if(animation_header.emm_handle_number != 0)
    {
        emm_offset = (animation_header.emm_logical_page_offset + 16);
        emm_page = (int8_t)animation_header.emm_logical_page_number;
        emm_handle = (int8_t)animation_header.emm_handle_number;
        if(emm_offset >= 16384)
        {
            emm_offset -= 16384;
            emm_page++;
        }
        Map_EMM_Frame(Picture_EMM_Handle((uint16_t)(emm_handle & 0xFF)), (uint16_t)(emm_page & 0xFF));  /* asm: int 67h AX=4400h -- logical page emm_page into physical page 0 */
        full_store_flag = EMS_PFBA[emm_offset];
        if(full_store_flag != 0) { frame_start = current_frame; } else { frame_start = 0; }
        frame_idx = current_frame;
        for(itr_frames = frame_start; itr_frames <= frame_idx; itr_frames++) { Add_EMM_Picture_To_Bitmap(source_picture, itr_frames, destination_bitmap); }
        return;
    }
    
    full_store_flag = Far_Peek_Byte(source_picture, FLIC_HDR_POS_FRAME_TYPE);

    if(full_store_flag != ST_FALSE) { frame_start = current_frame; }
    else { frame_start = 0; }

    frame_idx = current_frame;

    for(itr_frames = frame_start; itr_frames <= frame_idx; itr_frames++)
    {
        /*
            BEGIN: same as Draw()
        */
        frame_offset = FLIC_GET_FRAME_OFFSET(source_picture, itr_frames);
        source_start = (source_picture + (frame_offset + 1));
        /*
            END: same as Draw()
        */

        Add_Picture_To_Bitmap(source_start, destination_bitmap);

    }

}


// WZD s030p14
void Set_Animation_Frame(SAMB_ptr picture, int16_t frame_num)
{
    int16_t loop_length = 0;
    int16_t loop_frame = 0;
    int16_t frame_count = 0;
    frame_num = (frame_num & 0x7fff);
    frame_count = Far_Peek_Word(picture, FLIC_HDR_POS_FRAME_COUNT);
    loop_frame = Far_Peek_Word(picture, FLIC_HDR_POS_LOOP_FRAME);
    loop_length = frame_count - loop_frame;
    if( !(frame_num < frame_count) ) { frame_num = loop_frame + ((frame_num - frame_count) % loop_length); }
    Far_Poke_Word(picture, FLIC_HDR_POS_CURRENT_FRAME, frame_num);
}


// WZD s030p15
void Reset_Animation_Frame(SAMB_ptr picture)
{
    Far_Poke_Word(picture, FLIC_HDR_POS_CURRENT_FRAME, 0);
}


// WZD s030p16
int16_t Get_Animation_Frame(SAMB_ptr p_FLIC_Header)
{
    int16_t current_frame;
    current_frame = Far_Peek_Word(p_FLIC_Header, FLIC_HDR_POS_CURRENT_FRAME);
    return current_frame;
}


// WZD s030p17
int16_t Get_Animation_Total_Frames(SAMB_ptr p_FLIC_Header)
{
    int16_t frame_count;
    frame_count = Far_Peek_Word(p_FLIC_Header, FLIC_HDR_POS_FRAME_COUNT);
    return frame_count;
}


// WZD s030p18
int16_t Get_Picture_Width(SAMB_ptr p_FLIC_Header)
{
    int16_t flic_width;
    flic_width = Far_Peek_Word(p_FLIC_Header, FLIC_HDR_POS_WIDTH);
    return flic_width;
}


// WZD s030p19
int16_t Get_Picture_Height(SAMB_ptr p_FLIC_Header)
{
    int16_t flic_height;
    flic_height = Far_Peek_Word(p_FLIC_Header, FLIC_HDR_POS_HEIGHT);
    return flic_height;
}


// WZD s030p20
/*
    BCC 3.1 codegen test (-mm -a -d): matches the asm (SI = pict_seg, DI = height) apart from link-time and -S artifacts (push cs / call near ptr vs call far ptr, retf vs ret)
    height must be declared before width: declared after it, BCC 3.1 puts width in DI instead
*/
void Draw_Bitmap_Rotated(int16_t x, int16_t y, int16_t angle, SAMB_ptr pict_seg)
{
    int16_t tr_x;
    int16_t tr_y;
    int16_t br_x;
    int16_t br_y;
    int16_t bl_x;
    int16_t bl_y;
    int16_t height;
    int16_t width;
    width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);
    Get_Rotated_Pixels(angle, width, height, &x, &y, &tr_x, &tr_y, &br_x, &br_y, &bl_x, &bl_y);
    Draw_Bitmap_Animation_Block(x, y, tr_x, tr_y, br_x, br_y, bl_x, bl_y, pict_seg, height, width);
}


// WZD s030p21
/*
High-level coordinate transformation and clipping pipeline.
    OGBUG: max_y / min_y seeds are backwards and the compares are unsigned; min_y never moves, a negative corner y becomes max_y and fails the window test
    OGBUG: MinOff / MaxOff are built from screen_window_x1 / screen_window_x2, not screen_window_y1 / screen_window_y2
    OGBUG: col1_hgt is read before it is ever written (y[1] < y[0] branch)
*/
void Draw_Bitmap_Animation_Block(int16_t tl_x, int16_t tl_y, int16_t tr_x, int16_t tr_y, int16_t br_x, int16_t br_y, int16_t bl_x, int16_t bl_y, SAMB_ptr pict_seg, uint16_t height, uint16_t width)
{
    int16_t horizontal_left_slope;
    int16_t loop_var_y;
    int16_t loop_var_x;
    uint16_t x[4];
    uint16_t y[4];
    int16_t corner[4];  // Left_Corner, Corner_2, Corner_3, Right_Corner
    uint16_t draw_left;
    uint16_t draw_top;
    int16_t col_height_incr;
    int16_t nl_constant;
    int16_t min_y;
    int16_t max_y;
    int16_t up_slope;
    int16_t next_draw_line;
    int16_t horizontal_read_skip;
    int16_t horizontal_left_pixel;
    int16_t horizontal_x_slope;
    int16_t horizontal_down_pixel;
    int16_t vertical_read_skip;
    int16_t vertical_y_slope;
    int16_t vertical_down_pixel;
    int16_t vertical_x_slope;
    int16_t vertical_left_pixel;
    int16_t draw_width;
    int16_t y_left;
    int16_t y_down;
    int16_t replacement_colors;
    int16_t skip_width;
    uint16_t draw_height;
    /* OGBUG  col1_hgt is read uninitialised by the y[1] < y[0] draw_height branch (cmp [bp+Col1_Hgt], 1), and the col1_hgt = 1 that read can lead to is overwritten by the unconditional col1_hgt = 1 that follows, before col1_hgt is used */
    /* HACK */  uint16_t col1_hgt = Stack_Garbage();
    int16_t read_offset;

    replacement_colors = Far_Peek_Byte(pict_seg, BITMAP_HDR_POS_GLASS_FLAG);

    x[0] = tl_x;
    x[1] = tr_x;
    x[2] = br_x;
    x[3] = bl_x;

    y[0] = tl_y;
    y[1] = tr_y;
    y[2] = br_y;
    y[3] = bl_y;

    corner[0] = 1;
    corner[1] = 2;
    corner[2] = 3;
    corner[3] = 4;

    max_y = 10000;
    min_y = 0;

    /* OGBUG  the min/max test reads y[loop_var_y] while the same loop bubble-sorts x / y / corner, so it can read one corner twice and never read another: x = 1, 3, 2, 0 (corners 1-4) reads corners 1, 3, 3, 2 and never reads corner 4. A corner above the screen only makes max_y negative (and the frame get rejected) if it is one of the corners that gets read */
    for(loop_var_y = 0; loop_var_y < 4; loop_var_y++)
    {
        if(y[loop_var_y] < (uint16_t)min_y)  /* HACK:  Borland CPP -  unsigned < signed is an unsigned compare (jnb); modern C promotes both to int */
        {
            min_y = y[loop_var_y];
        }
        if(y[loop_var_y] > (uint16_t)max_y)  /* HACK:  Borland CPP - unsigned compare (jbe); signed int here lets a later positive y replace a negative max_y */
        {
            max_y = y[loop_var_y];
        }
        for(loop_var_x = 0; loop_var_x < 3; loop_var_x++)
        {
            if(x[loop_var_x] > x[(loop_var_x + 1)])
            {
                // Swap_Short(&x[loop_var_x], &x[(loop_var_x + 1)]);
                Swap_Short((int16_t *)&x[loop_var_x], (int16_t *)&x[(loop_var_x + 1)]);  /* HACK */
                // Swap_Short(&y[loop_var_x], &y[(loop_var_x + 1)]);
                Swap_Short((int16_t *)&y[loop_var_x], (int16_t *)&y[(loop_var_x + 1)]);  /* HACK */
                Swap_Short(&corner[loop_var_x], &corner[(loop_var_x + 1)]);
            }
        }
    }

    if((x[0] > screen_window_x2) || (x[3] < screen_window_x1) || (min_y > screen_window_y2) || (max_y < screen_window_y1))
    {
        // return 0;
        /* HACK */ return;  /* asm: xor ax, ax / jmp loc_22512 -- `return 0;` in a void function; BCC warns and emits it, MSVC rejects it */
    }

    if(x[0] == x[1])
    {
        if(y[0] > y[1])
        {
            Swap_Short((int16_t *)&x[0], (int16_t *)&x[1]);  /* HACK */
            Swap_Short((int16_t *)&y[0], (int16_t *)&y[1]);  /* HACK */
            Swap_Short(&corner[0], &corner[1]);
        }

        draw_left = x[0];
        draw_top = y[0];
        col1_hgt = (y[1] - y[0] + 1);
        col_height_incr = 0;
        draw_width = (x[2] - x[0] + 1);
        nl_constant = 0;
        up_slope = 0;
        next_draw_line = 0;

        switch(corner[0])
        {
            case 1:
            {
                read_offset = 0;
                y_down = 1;
                y_left = height;
                horizontal_left_slope = 0;
                horizontal_x_slope = (((int32_t)width << 8) / (x[2] - x[0] + 1));
                vertical_y_slope = (((int32_t)height << 8) / (y[1] - y[0] + 1));
                vertical_x_slope = 0;
            } break;
            case 2:
            {
                read_offset = ((width - 1) * height);
                y_down = -height;
                y_left = 1;
                horizontal_x_slope = (((int32_t)height << 8) / (x[2] - x[0] + 1));
                horizontal_left_slope = 0;
                vertical_x_slope = 0;
                vertical_y_slope = (((int32_t)width << 8) / (y[1] - y[0] + 1));
            } break;
            case 3:
            {
                read_offset = ((width * height) - 1);
                y_down = -1;
                y_left = -height;
                horizontal_x_slope = (((int32_t)width << 8) / (x[2] - x[0] + 1));
                horizontal_left_slope = 0;
                vertical_x_slope = 0;
                vertical_y_slope = (((int32_t)height << 8) / (y[1] - y[0] + 1));
            } break;
            case 4:
            {
                read_offset = (height - 1);
                y_down = height;
                y_left = -1;
                horizontal_left_slope = 0;
                horizontal_x_slope = (((int32_t)height << 8) / (x[2] - x[0] + 1));
                vertical_y_slope = (((int32_t)width << 8) / (y[1] - y[0] + 1));
                vertical_x_slope = 0;
            } break;
        }

        horizontal_read_skip = 0;
        if(horizontal_left_slope >= 256)
        {
            horizontal_read_skip = ((horizontal_left_slope / 256) * y_down);
            horizontal_left_slope = (horizontal_left_slope % 256);
        }
        if(horizontal_x_slope >= 256)
        {
            horizontal_read_skip += ((horizontal_x_slope / 256) * y_left);
            horizontal_x_slope = (horizontal_x_slope % 256);
        }

        vertical_read_skip = 0;
        if(vertical_y_slope >= 256)
        {
            vertical_read_skip = ((vertical_y_slope / 256) * y_down);
            vertical_y_slope = (vertical_y_slope % 256);
        }
        if(vertical_x_slope >= 256)
        {
            vertical_read_skip += ((vertical_x_slope / 256) * y_left);
            vertical_x_slope = (vertical_x_slope % 256);
        }

        if((x[2] >= screen_window_x1) && (x[0] <= screen_window_x2))
        {
            skip_width = (screen_window_x1 - x[0] - 1);
            if(screen_window_x2 < x[2]) { draw_width = (screen_window_x2 - x[0] + 1); }
            if(replacement_colors == 0)
            {
                Texture_Map_Block(&(TextureRenderParams){ draw_left, draw_top, draw_width, col1_hgt, col_height_incr, nl_constant, up_slope, next_draw_line, read_offset, (pict_seg + 16), horizontal_read_skip, horizontal_left_slope, y_down, horizontal_x_slope, y_left, vertical_read_skip, vertical_y_slope, y_down, vertical_x_slope, y_left, skip_width, (screen_window_x1 * 80), ((screen_window_x2 + 1) * 80) });
            }
            else
            {
                Texture_Map_Glassed_Block(&(TextureRenderParams){ draw_left, draw_top, draw_width, col1_hgt, col_height_incr, nl_constant, up_slope, next_draw_line, read_offset, (pict_seg + 16), horizontal_read_skip, horizontal_left_slope, y_down, horizontal_x_slope, y_left, vertical_read_skip, vertical_y_slope, y_down, vertical_x_slope, y_left, skip_width, (screen_window_x1 * 80), ((screen_window_x2 + 1) * 80) });
            }
        }
    }
    else
    {
        draw_left = x[0];
        draw_top = y[0];
        draw_width = (x[1] - x[0] + 1);

        if(y[1] < y[0])
        {
            draw_height = (((uint16_t)((uint32_t)(y[2] - y[0]) * (uint32_t)(x[1] - x[0])) / (uint16_t)(x[2] - x[0])) + y[0] - y[1] + 1);  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
            if(col1_hgt < 1) { col1_hgt = 1; }
        }
        else
        {
            draw_height = (((uint16_t)((uint32_t)(y[0] - y[2]) * (uint32_t)(x[1] - x[0])) / (uint16_t)(x[2] - x[0])) + y[1] - y[0] + 1);  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
        }

        col1_hgt = 1;
        // col_height_incr = (((draw_height - col1_hgt) << 8) / (draw_width - 1));
        col_height_incr = ((uint16_t)((uint16_t)(draw_height - col1_hgt) << 8) / (uint16_t)(draw_width - 1));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
        next_draw_line = -80;

        if(y[1] < y[2])
        {
            up_slope = ((uint16_t)((uint16_t)(y[0] - y[1]) << 8) / (uint16_t)(x[1] - x[0]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
        }
        else
        {
            up_slope = ((uint16_t)((uint16_t)(y[0] - y[2]) << 8) / (uint16_t)(x[2] - x[0]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
        }

        if(up_slope < 256)
        {
            nl_constant = 0;
        }
        else
        {
            nl_constant = ((up_slope / 256) * -80);
            up_slope = (up_slope % 256);
        }

        if((corner[0] == 1) || (corner[0] == 3))
        {
            if(y[1] < y[2])
            {
                vertical_x_slope = (((int32_t)(width - 1) << 8) / (draw_height - 1));
                vertical_y_slope = ((int16_t)((((int32_t)(height - 1) << 8) * (x[1] - x[0])) / (draw_height - 1)) / (int32_t)(x[2] - x[0]));
            }
            else
            {
                vertical_x_slope = ((int16_t)((((int32_t)(width - 1) << 8) * (x[1] - x[0])) / (draw_height - 1)) / (int32_t)(x[2] - x[0]));
                vertical_y_slope = (((int32_t)(height - 1) << 8) / (draw_height - 1));
            }
        }
        else
        {
            if(y[1] < y[2])
            {
                vertical_x_slope = ((int16_t)((((int32_t)(width - 1) << 8) * (x[3] - x[2])) / (draw_height - 1)) / (int32_t)(x[3] - x[1]));
                vertical_y_slope = (((int32_t)(height - 1) << 8) / (draw_height - 1));
            }
            else
            {
                vertical_x_slope = (((int32_t)(width - 1) << 8) / (draw_height - 1));
                vertical_y_slope = ((int16_t)((((int32_t)(height - 1) << 8) * (x[1] - x[0])) / (draw_height - 1)) / (int32_t)(x[2] - x[0]));
            }
        }

        switch(corner[0])
        {
            case 1:
            {
                read_offset = 0;
                horizontal_left_pixel = 1;
                horizontal_down_pixel = height;
                vertical_down_pixel = 1;
                vertical_left_pixel = -height;
                horizontal_left_slope = 0;
                if(y[1] < y[2]) { horizontal_x_slope = (((int32_t)(width - 1) << 8) / (x[1] - x[0])); }
                else { horizontal_x_slope = (((int32_t)(width - 1) << 8) / (x[2] - x[0])); }
            } break;
            case 2:
            {
                read_offset = ((width - 1) * height);
                horizontal_left_pixel = 1;
                horizontal_down_pixel = -height;
                vertical_down_pixel = -1;
                vertical_left_pixel = -height;
                horizontal_x_slope = 0;
                if(y[1] < y[2]) { horizontal_left_slope = (((int32_t)(height - 1) << 8) / (x[1] - x[0])); }
                else { horizontal_left_slope = (((int32_t)(height - 1) << 8) / (x[2] - x[0])); }
            } break;
            case 3:
            {
                read_offset = ((width * height) - 1);
                horizontal_left_pixel = -1;
                horizontal_down_pixel = -height;
                vertical_down_pixel = -1;
                vertical_left_pixel = height;
                horizontal_left_slope = 0;
                if(y[1] < y[2]) { horizontal_x_slope = (((int32_t)(width - 1) << 8) / (x[1] - x[0])); }
                else { horizontal_x_slope = (((int32_t)(width - 1) << 8) / (x[2] - x[0])); }
            } break;
            case 4:
            {
                read_offset = (height - 1);
                horizontal_left_pixel = -1;
                horizontal_down_pixel = height;
                vertical_down_pixel = 1;
                vertical_left_pixel = height;
                horizontal_x_slope = 0;
                if(y[1] < y[2]) { horizontal_left_slope = (((int32_t)(height - 1) << 8) / (x[1] - x[0])); }
                else { horizontal_left_slope = (((int32_t)(height - 1) << 8) / (x[2] - x[0])); }
            } break;
        }

        horizontal_read_skip = 0;
        if(horizontal_left_slope >= 256)
        {
            horizontal_read_skip = ((horizontal_left_slope / 256) * horizontal_left_pixel);
            horizontal_left_slope = (horizontal_left_slope % 256);
        }
        if(horizontal_x_slope >= 256)
        {
            horizontal_read_skip += ((horizontal_x_slope / 256) * horizontal_down_pixel);
            horizontal_x_slope = (horizontal_x_slope % 256);
        }

        vertical_read_skip = 0;
        if(vertical_y_slope >= 256)
        {
            vertical_read_skip = ((vertical_y_slope / 256) * vertical_down_pixel);
            vertical_y_slope = (vertical_y_slope % 256);
        }
        if(vertical_x_slope >= 256)
        {
            vertical_read_skip += ((vertical_x_slope / 256) * vertical_left_pixel);
            vertical_x_slope = (vertical_x_slope % 256);
        }

        if((x[1] >= screen_window_x1) && (x[0] <= screen_window_x2))
        {
            skip_width = (screen_window_x1 - x[0] - 1);
            if(screen_window_x2 < x[1]) { draw_width = (screen_window_x2 - x[0] + 1); }
            if(replacement_colors == 0)
            {
                Texture_Map_Block(&(TextureRenderParams){ draw_left, draw_top, draw_width, col1_hgt, col_height_incr, nl_constant, up_slope, next_draw_line, read_offset, (pict_seg + 16), horizontal_read_skip, horizontal_left_slope, horizontal_left_pixel, horizontal_x_slope, horizontal_down_pixel, vertical_read_skip, vertical_y_slope, vertical_down_pixel, vertical_x_slope, vertical_left_pixel, skip_width, (screen_window_x1 * 80), ((screen_window_x2 + 1) * 80) });
            }
            else
            {
                Texture_Map_Glassed_Block(&(TextureRenderParams){ draw_left, draw_top, draw_width, col1_hgt, col_height_incr, nl_constant, up_slope, next_draw_line, read_offset, (pict_seg + 16), horizontal_read_skip, horizontal_left_slope, horizontal_left_pixel, horizontal_x_slope, horizontal_down_pixel, vertical_read_skip, vertical_y_slope, vertical_down_pixel, vertical_x_slope, vertical_left_pixel, skip_width, (screen_window_x1 * 80), ((screen_window_x2 + 1) * 80) });
            }
        }

        draw_left = x[1];
        draw_width = (x[2] - x[1] + 1);
        col1_hgt = draw_height;
        col_height_incr = 0;

        if(y[1] < y[2])
        {
            draw_top = y[1];
            next_draw_line = 80;
            up_slope = ((uint16_t)((uint16_t)(y[3] - y[1]) << 8) / (uint16_t)(x[3] - x[1]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
            if(up_slope < 256)
            {
                nl_constant = 0;
            }
            else
            {
                nl_constant = ((up_slope / 256) * 80);
                up_slope = (up_slope % 256);
            }
        }
        else
        {
            draw_top = (y[0] - ((uint16_t)((uint32_t)(y[0] - y[2]) * (uint32_t)(x[1] - x[0])) / (uint16_t)(x[2] - x[0])));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
        }

        switch(corner[0])
        {
            case 1:
            {
                if(y[1] < y[2])
                {
                    read_offset = ((width - 1) * height);
                    horizontal_x_slope = 0;
                    horizontal_left_slope = ((uint16_t)((uint16_t)(height - 1) << 8) / (uint16_t)(x[3] - x[1]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
                }
                else
                {
                    read_offset = ((int16_t)(((int32_t)(width - 1) * (x[1] - x[0])) / (x[2] - x[0])) * height);
                }
            } break;
            case 2:
            {
                if(y[1] < y[2])
                {
                    read_offset = ((width * height) - 1);
                    horizontal_x_slope = ((uint16_t)((uint16_t)(width - 1) << 8) / (uint16_t)(x[3] - x[1]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
                    horizontal_left_slope = 0;
                }
                else
                {
                    read_offset = (((width - 1) * height) + (int16_t)(((int32_t)(height - 1) * (x[1] - x[0])) / (x[2] - x[0])));
                }
            } break;
            case 3:
            {
                if(y[1] < y[2])
                {
                    read_offset = (height - 1);
                    horizontal_x_slope = 0;
                    horizontal_left_slope = ((uint16_t)((uint16_t)(height - 1) << 8) / (uint16_t)(x[3] - x[1]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
                }
                else
                {
                    read_offset = (((width * height) - 1) - ((int16_t)(((int32_t)(width - 1) * (x[1] - x[0])) / (x[2] - x[0])) * height));
                }
            } break;
            case 4:
            {
                if(y[1] < y[2])
                {
                    read_offset = 0;
                    horizontal_x_slope = ((uint16_t)((uint16_t)(width - 1) << 8) / (uint16_t)(x[3] - x[1]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
                    horizontal_left_slope = 0;
                }
                else
                {
                    read_offset = ((height - 1) - (int16_t)(((int32_t)(height - 1) * (x[1] - x[0])) / (x[2] - x[0])));
                }
            } break;
        }

        if(y[1] < y[2])
        {
            horizontal_read_skip = 0;
            if(horizontal_left_slope >= 256)
            {
                horizontal_read_skip = ((horizontal_left_slope / 256) * horizontal_left_pixel);
                horizontal_left_slope = (horizontal_left_slope % 256);
            }
            if(horizontal_x_slope >= 256)
            {
                horizontal_read_skip += ((horizontal_x_slope / 256) * horizontal_down_pixel);
                horizontal_x_slope = (horizontal_x_slope % 256);
            }
        }

        if((x[2] >= screen_window_x1) && (x[1] <= screen_window_x2))
        {
            skip_width = (screen_window_x1 - x[1] - 1);
            if(screen_window_x2 < x[2]) { draw_width = (screen_window_x2 - x[1] + 1); }
            if(replacement_colors == 0)
            {
                Texture_Map_Block(&(TextureRenderParams){ draw_left, draw_top, draw_width, col1_hgt, col_height_incr, nl_constant, up_slope, next_draw_line, read_offset, (pict_seg + 16), horizontal_read_skip, horizontal_left_slope, horizontal_left_pixel, horizontal_x_slope, horizontal_down_pixel, vertical_read_skip, vertical_y_slope, vertical_down_pixel, vertical_x_slope, vertical_left_pixel, skip_width, (screen_window_x1 * 80), ((screen_window_x2 + 1) * 80) });  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
            }
            else
            {
                Texture_Map_Glassed_Block(&(TextureRenderParams){ draw_left, draw_top, draw_width, col1_hgt, col_height_incr, nl_constant, up_slope, next_draw_line, read_offset, (pict_seg + 16), horizontal_read_skip, horizontal_left_slope, horizontal_left_pixel, horizontal_x_slope, horizontal_down_pixel, vertical_read_skip, vertical_y_slope, vertical_down_pixel, vertical_x_slope, vertical_left_pixel, skip_width, (screen_window_x1 * 80), ((screen_window_x2 + 1) * 80) });  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
            }
        }

        draw_left = x[2];
        draw_width = (x[3] - x[2] + 1);
        col_height_incr = -((uint16_t)((uint16_t)(draw_height - 1) << 8) / (uint16_t)(draw_width - 1));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int

        if(y[1] < y[2])
        {
            draw_top = (y[3] - ((uint16_t)((uint32_t)(y[3] - y[1]) * (uint32_t)(x[3] - x[2])) / (uint16_t)(x[3] - x[1])));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
        }
        else
        {
            draw_top = y[2];
            next_draw_line = 80;
            up_slope = ((uint16_t)((uint16_t)(y[3] - y[2]) << 8) / (uint16_t)(x[3] - x[2]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
            if(up_slope < 256)
            {
                nl_constant = 0;
            }
            else
            {
                nl_constant = ((up_slope / 256) * 80);
                up_slope = (up_slope % 256);
            }
        }

        switch(corner[0])
        {
            case 1:
            {
                if(y[1] < y[2])
                {
                    read_offset = ((int16_t)(((int32_t)(height - 1) * (x[2] - x[1])) / (x[3] - x[1])) + ((width - 1) * height));
                }
                else
                {
                    read_offset = ((width - 1) * height);
                    horizontal_x_slope = 0;
                    horizontal_left_slope = ((uint16_t)((uint16_t)(height - 1) << 8) / (uint16_t)(x[3] - x[2]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
                }
            } break;
            case 2:
            {
                if(y[1] < y[2])
                {
                    read_offset = (((width * height) - 1) - ((int16_t)(((int32_t)(width - 1) * (x[2] - x[1])) / (x[3] - x[1])) * height));
                }
                else
                {
                    read_offset = ((width * height) - 1);
                    horizontal_x_slope = ((uint16_t)((uint16_t)(width - 1) << 8) / (uint16_t)(x[3] - x[2]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
                    horizontal_left_slope = 0;
                }
            } break;
            case 3:
            {
                if(y[1] < y[2])
                {
                    read_offset = ((height - 1) - (int16_t)(((int32_t)(height - 1) * (x[2] - x[1])) / (x[3] - x[1])));
                }
                else
                {
                    read_offset = (height - 1);
                    horizontal_x_slope = 0;
                    horizontal_left_slope = ((uint16_t)((uint16_t)(height - 1) << 8) / (uint16_t)(x[3] - x[2]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
                }
            } break;
            case 4:
            {
                if(y[1] < y[2])
                {
                    read_offset = ((int16_t)(((int32_t)(width - 1) * (x[2] - x[1])) / (x[3] - x[1])) * height);
                }
                else
                {
                    read_offset = 0;
                    horizontal_x_slope = ((uint16_t)((uint16_t)(width - 1) << 8) / (uint16_t)(x[3] - x[2]));  // HACK:  Borland: 16-bit unsigned (product keeps its low word, << 8 is a 16-bit shl, xor dx,dx / div); MSVC would promote the uint16_t operands to signed int
                    horizontal_left_slope = 0;
                }
            } break;
        }

        if(y[1] >= y[2])
        {
            horizontal_read_skip = 0;
            if(horizontal_left_slope >= 256)
            {
                horizontal_read_skip = ((horizontal_left_slope / 256) * horizontal_left_pixel);
                horizontal_left_slope = (horizontal_left_slope % 256);
            }
            if(horizontal_x_slope >= 256)
            {
                horizontal_read_skip += ((horizontal_x_slope / 256) * horizontal_down_pixel);
                horizontal_x_slope = (horizontal_x_slope % 256);
            }
        }

        if((x[3] >= screen_window_x1) && (x[2] <= screen_window_x2))
        {
            skip_width = (screen_window_x1 - x[2] - 1);
            if(screen_window_x2 < x[3]) { draw_width = (screen_window_x2 - x[2] + 1); }
            if(replacement_colors == 0)
            {
                Texture_Map_Block(&(TextureRenderParams){ draw_left, draw_top, draw_width, col1_hgt, col_height_incr, nl_constant, up_slope, next_draw_line, read_offset, (pict_seg + 16), horizontal_read_skip, horizontal_left_slope, horizontal_left_pixel, horizontal_x_slope, horizontal_down_pixel, vertical_read_skip, vertical_y_slope, vertical_down_pixel, vertical_x_slope, vertical_left_pixel, skip_width, (screen_window_x1 * 80), ((screen_window_x2 + 1) * 80) });  // HACK:
            }
            else
            {
                Texture_Map_Glassed_Block(&(TextureRenderParams){ draw_left, draw_top, draw_width, col1_hgt, col_height_incr, nl_constant, up_slope, next_draw_line, read_offset, (pict_seg + 16), horizontal_read_skip, horizontal_left_slope, horizontal_left_pixel, horizontal_x_slope, horizontal_down_pixel, vertical_read_skip, vertical_y_slope, vertical_down_pixel, vertical_x_slope, vertical_left_pixel, skip_width, (screen_window_x1 * 80), ((screen_window_x2 + 1) * 80) });  // HACK:
            }
        }
    }
}


// WZD s030p22
/*
    Draws the picture as a band of its own height along the line from (lm_x, lm_y) to (rm_x, rm_y).
    OGBUG: dead code -- no caller
    OGBUG: dead store -- uu_replacement_colors is read and never used; Draw_Bitmap_Animation_Block() reads the glass flag itself.
    BCC 3.1 codegen test (-mm -a -d): matches the asm (DI = lm_x, SI = height) apart from link-time and -S artifacts
*/
void Draw_Bitmap_Line(int16_t lm_x, int16_t lm_y, int16_t rm_x, int16_t rm_y, SAMB_ptr pict_seg)
{
    int16_t br_x = 0;
    int16_t br_y = 0;
    int16_t bl_x = 0;
    int16_t bl_y = 0;
    int16_t y_dist = 0;
    int16_t x_dist = 0;
    int16_t width = 0;
    int16_t angle = 0;
    int16_t uu_replacement_colors = 0;
    int16_t transform_angle = 0;
    int16_t half_height_cos = 0;
    int16_t half_height_sin = 0;
    int16_t height = 0;

    width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);
    uu_replacement_colors = Far_Peek_Word(pict_seg, BITMAP_HDR_POS_GLASS_FLAG);

    x_dist = rm_x - lm_x;
    y_dist = rm_y - lm_y;

    angle = Get_Angle(x_dist, y_dist);

    transform_angle = 90 - angle;
    if(transform_angle < 0) { transform_angle += 360; }

    half_height_cos = Cos(transform_angle, height) / 2;
    half_height_sin = Sin(transform_angle, height) / 2;

    lm_x += half_height_cos;
    lm_y -= half_height_sin;
    rm_x += half_height_cos;
    rm_y -= half_height_sin;

    br_x = rm_x - (Sin(angle, (height * 12)) / 10);
    br_y = rm_y + Cos(angle, height);
    bl_x = lm_x - (Sin(angle, (height * 12)) / 10);
    bl_y = lm_y + Cos(angle, height);

    Draw_Bitmap_Animation_Block(lm_x, lm_y, rm_x, rm_y, br_x, br_y, bl_x, bl_y, pict_seg, height, width);
}


// WZD s030p23
/*
    BCC 3.1 codegen test (-mm -a -d): matches the asm exactly (apart from the -S artifact retf vs ret)
*/
void Get_Rotated_Pixels(int16_t angle, int16_t width, int16_t height, int16_t * tl_x_ptr, int16_t * tl_y_ptr, int16_t * tr_x_ptr, int16_t * tr_y_ptr, int16_t * br_x_ptr, int16_t * br_y_ptr, int16_t * bl_x_ptr, int16_t * bl_y_ptr)
{
    int16_t center_x;
    int16_t center_y;
    int16_t original_x;

    center_x = *tl_x_ptr + (width / 2);
    center_y = *tl_y_ptr + (height / 2);

    *tr_x_ptr = *tl_x_ptr + width - 1;
    *tr_y_ptr = *tl_y_ptr;
    *br_x_ptr = *tl_x_ptr + width - 1;
    *br_y_ptr = *tl_y_ptr + height - 1;
    *bl_x_ptr = *tl_x_ptr;
    *bl_y_ptr = *tl_y_ptr + height - 1;

    original_x = *tl_x_ptr;
    *tl_x_ptr = center_x + Cos(angle, (*tl_x_ptr - center_x)) - (Sin(angle, ((*tl_y_ptr - center_y) * 12)) / 10);
    *tl_y_ptr = center_y + Cos(angle, (*tl_y_ptr - center_y)) + (Sin(angle, ((original_x - center_x) * 22)) / 25);

    original_x = *tr_x_ptr;
    *tr_x_ptr = center_x + Cos(angle, (*tr_x_ptr - center_x)) - (Sin(angle, ((*tr_y_ptr - center_y) * 12)) / 10);
    *tr_y_ptr = center_y + Cos(angle, (*tr_y_ptr - center_y)) + (Sin(angle, ((original_x - center_x) * 22)) / 25);

    original_x = *br_x_ptr;
    *br_x_ptr = center_x + Cos(angle, (*br_x_ptr - center_x)) - (Sin(angle, ((*br_y_ptr - center_y) * 12)) / 10);
    *br_y_ptr = center_y + Cos(angle, (*br_y_ptr - center_y)) + (Sin(angle, ((original_x - center_x) * 22)) / 25);

    original_x = *bl_x_ptr;
    *bl_x_ptr = center_x + Cos(angle, (*bl_x_ptr - center_x)) - (Sin(angle, ((*bl_y_ptr - center_y) * 12)) / 10);
    *bl_y_ptr = center_y + Cos(angle, (*bl_y_ptr - center_y)) + (Sin(angle, ((original_x - center_x) * 22)) / 25);
}



// WZD s030p24
void Draw_Bitmap_Sprite(int16_t x, int16_t y, byte_ptr pict_seg)
{
    int16_t height;
    int16_t width;
    height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);
    width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);
    Draw_Bitmap_Sprite_ASM(x, y, SZ_FLIC_HDR, pict_seg, width, height, 0);
}


// WZD s030p25
void Clipped_Draw_Bitmap_Sprite(int16_t x1, int16_t y1, byte_ptr pict_seg)
{
    int16_t height;
    int16_t width;
    int16_t x2;
    int16_t y2;
    int16_t skip_x;
    int16_t start_x;
    int16_t skip_y;
    int16_t start_y;
    int16_t actual_width;
    int16_t actual_height;
    int16_t buffer_add;
    int16_t skip_add;

    // Test - completely off on the right or completely off on the bottom
    if((x1 > screen_window_x2) || (y1 > screen_window_y2)) { return; }

    width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);

    x2 = x1 + width - 1;
    // Test - completely off on the left
    if(x2 < screen_window_x1) { return; }
    
    y2 = y1 + height - 1;
    // Test - completely off on the top
    if(y2 < screen_window_y1) { return; }

    // Test - partially off on the left
    if(x1 >= screen_window_x1)
    {
        skip_x = 0;
        start_x = x1;
    }
    else
    {
        skip_x = screen_window_x1 - x1;
        start_x = screen_window_x1;
    }
    // Test - partially off on the top
    if(y1 >= screen_window_y1)
    {
        skip_y = 0;
        start_y = y1;
    }
    else
    {
        skip_y = screen_window_y1 - y1;
        start_y = screen_window_y1;
    }
    // Test - partially off on the right
    if(x2 < screen_window_x2) { actual_width = x2 - start_x + 1; }
    else { actual_width = screen_window_x2 - start_x + 1; }
    // Test - partially off on the bottom
    if(y2 < screen_window_y2) { actual_height = y2 - start_y + 1; }
    else { actual_height = screen_window_y2 - start_y + 1; }

    buffer_add = SZ_FLIC_HDR + skip_y + (skip_x * height);
    skip_add = height - actual_height;

    Draw_Bitmap_Sprite_ASM(start_x, start_y, buffer_add, pict_seg, actual_width, actual_height, skip_add);

}


// WZD s030p26
/*
    Copies src_pict_seg into dst_pict_seg with its top left at (x, y), clipped to dst_pict_seg. Transparent pixels of the source are not copied, so the destination
    keeps its own pixels there (Mask_Bitmap_Pixels()).
*/
void Draw_Bitmap_To_Bitmap(int16_t x, int16_t y, byte_ptr dst_pict_seg, byte_ptr src_pict_seg)
{
    int16_t dst_ofst = 0;
    int16_t src_ofst = 0;
    int16_t cwidth = 0;
    int16_t cy1 = 0;
    int16_t cx1 = 0;
    int16_t skip_y = 0;
    int16_t skip_x = 0;
    int16_t dst_width = 0;
    int16_t dst_skip_y = 0;
    int16_t src_skip_y = 0;
    int16_t y2 = 0;
    int16_t x2 = 0;
    int16_t dst_height = 0;
    int16_t cheight = 0;
    byte_ptr dst = 0;  /* the asm passes the offset and the segment separately */
    byte_ptr src = 0;  /* the asm passes the offset and the segment separately */

    dst_width = Far_Peek_Word(dst_pict_seg, FLIC_HDR_POS_WIDTH);
    dst_height = Far_Peek_Word(dst_pict_seg, FLIC_HDR_POS_HEIGHT);

    if(((dst_width - 1) < x) || ((dst_height - 1) < y)) { return; }

    x2 = (x + Far_Peek_Word(src_pict_seg, FLIC_HDR_POS_WIDTH) - 1);

    if(x2 < 0) { return; }

    y2 = (y + Far_Peek_Word(src_pict_seg, FLIC_HDR_POS_HEIGHT) - 1);

    if(y2 < 0) { return; }

    if(x < 0)
    {
        skip_x = (-x);
        cx1 = 0;
    }
    else
    {
        skip_x = 0;
        cx1 = x;
    }

    if(y < 0)
    {
        skip_y = (-y);
        cy1 = 0;
    }
    else
    {
        skip_y = 0;
        cy1 = y;
    }

    if((dst_width - 1) > x2) { cwidth = (x2 - cx1 + 1); }
    else { cwidth = (dst_width - cx1); }

    if(cwidth > dst_width) { cwidth = dst_width; }

    cheight = ((((dst_height - 1) > y2) ? y2 : (dst_height - 1)) - cy1 + 1);

    if(cheight > dst_height) { cheight = dst_height; }

    dst_ofst = (sizeof(struct s_FLIC_HDR) + ((cx1 * dst_height) + cy1));
    dst_skip_y = (dst_height - cheight);

    src_ofst = (sizeof(struct s_FLIC_HDR) + (skip_x * Far_Peek_Word(src_pict_seg, FLIC_HDR_POS_HEIGHT)) + skip_y);
    src_skip_y = (Far_Peek_Word(src_pict_seg, FLIC_HDR_POS_HEIGHT) - cheight);

    dst = (dst_pict_seg + dst_ofst);
    src = (src_pict_seg + src_ofst);

    Mask_Bitmap_Pixels(dst, src, dst_skip_y, src_skip_y, cwidth, cheight);

}


// WZD s030p27
/*
    Places mask_bitmap with its top left at (x, y) in target_bitmap, clipped to target_bitmap, and makes transparent every pixel of target_bitmap that is under a
    transparent pixel of the mask (Mask_Bitmap_Pixels_Inverse()). Used for the warped node square and the global spell animations.
*/
void Mask_Out_Bitmap_With_Bitmap(int16_t x, int16_t y, SAMB_ptr target_bitmap, SAMB_ptr mask_bitmap)
{

    int16_t dst_ofst = 0;
    int16_t src_ofst = 0;
    int16_t cwidth = 0;
    int16_t cy1 = 0;
    int16_t cx1 = 0;
    int16_t skip_y = 0;
    int16_t skip_x = 0;
    int16_t dst_width = 0;
    int16_t dst_skip_y = 0;
    int16_t src_skip_y = 0;
    int16_t y2 = 0;
    int16_t x2 = 0;
    int16_t dst_height = 0;
    int16_t cheight = 0;
    byte_ptr dst = 0;  /* the asm passes the offset and the segment separately */
    byte_ptr src = 0;  /* the asm passes the offset and the segment separately */

    dst_width = Far_Peek_Word(target_bitmap, FLIC_HDR_POS_WIDTH);
    dst_height = Far_Peek_Word(target_bitmap, FLIC_HDR_POS_HEIGHT);

    if(((dst_width - 1) < x) || ((dst_height - 1) < y)) { return; }

    x2 = (x + Far_Peek_Word(mask_bitmap, FLIC_HDR_POS_WIDTH) - 1);

    if(x2 < 0) { return; }

    y2 = (y + Far_Peek_Word(mask_bitmap, FLIC_HDR_POS_HEIGHT) - 1);

    if(y2 < 0) { return; }

    if(x < 0)
    {
        skip_x = (-x);
        cx1 = 0;
    }
    else
    {
        skip_x = 0;
        cx1 = x;
    }

    if(y < 0)
    {
        skip_y = (-y);
        cy1 = 0;
    }
    else
    {
        skip_y = 0;
        cy1 = y;
    }

    if((dst_width - 1) > x2) { cwidth = (x2 - cx1 + 1); }
    else { cwidth = (dst_width - cx1); }

    if(cwidth > dst_width) { cwidth = dst_width; }

cheight = ((((dst_height - 1) > y2) ? y2 : (dst_height - 1)) - cy1 + 1);

    if(cheight > dst_height) { cheight = dst_height; }

    dst_ofst = (sizeof(struct s_FLIC_HDR) + ((cx1 * dst_height) + cy1));
    dst_skip_y = (dst_height - cheight);

    src_ofst = (sizeof(struct s_FLIC_HDR) + (skip_x * Far_Peek_Word(mask_bitmap, FLIC_HDR_POS_HEIGHT)) + skip_y);
    src_skip_y = (Far_Peek_Word(mask_bitmap, FLIC_HDR_POS_HEIGHT) - cheight);

    dst = (target_bitmap + dst_ofst);
    src = (mask_bitmap + src_ofst);

    Mask_Bitmap_Pixels_Inverse(dst, src, dst_skip_y, src_skip_y, cwidth, cheight);

}


// WZD s030p28
/*
    Makes transparent every pixel of the bitmap whose color is in color_start..color_end (compared unsigned, as bytes).
*/
void Mask_Out_Colors(SAMB_ptr bitmap, int16_t color_start, int16_t color_end)
{
    int16_t height = 0;
    int16_t width = 0;
    int16_t bitmap_size = 0;
    byte_ptr src_sgmt = NULL;
    byte_ptr dst_sgmt = NULL;
    uint16_t src_ofst = 0;
    uint16_t dst_ofst = 0;
    uint8_t pixel = 0;
    width = Far_Peek_Word(bitmap, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(bitmap, FLIC_HDR_POS_HEIGHT);
    bitmap_size = (height * width);
    src_ofst = SZ_FLIC_HDR;
    dst_ofst = SZ_FLIC_HDR;
    dst_sgmt = (uint8_t *)(bitmap);
    src_sgmt = (uint8_t *)(bitmap);
    while(bitmap_size--)
    {
        pixel = *(src_sgmt + src_ofst++);
        if(pixel >= (uint8_t)color_start && pixel <= (uint8_t)color_end)
        {
            pixel = ST_TRANSPARENT;
            *(dst_sgmt + dst_ofst) = pixel;
            dst_ofst -= 1;
        }
        dst_ofst += 1;
    }
}


// WZD s030p29
/*
    Clears (to color 0, transparent) the part of a picture outside the rectangle (x1, y1)-(x2, y2); clears all of it when the rectangle is entirely outside.
*/
/* OGBUG: dead code -- no caller */
int16_t Clip_Bitmap(int16_t x1, int16_t y1, int16_t x2, int16_t y2, SAMB_ptr pict_seg)
{
    int16_t trim_bottom = 0;
    int16_t column = 0;
    int16_t image_width = 0;
    int16_t image_height = 0;

    image_width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);
    image_height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);

    if((x1 >= image_width) || (y1 >= image_height) || (x2 < 0) || (y2 < 0))
    {
        Clear_Memory((int8_t *)(pict_seg + SZ_FLIC_HDR), (uint16_t)(image_height * image_width));
        return 0;
    }

    if(x1 < 0) { x1 = 0; }
    if(y1 < 0) { y1 = 0; }
    if((image_width - 1) < x2) { x2 = (image_width - 1); }
    if((image_height - 1) < y2) { y2 = (image_height - 1); }

    if(x1 > 0) { Clear_Memory((int8_t *)(pict_seg + SZ_FLIC_HDR), (uint16_t)(x1 * image_height)); }

    trim_bottom = ((image_height - 1) - y2);

    for(column = x1; column <= x2; column++)
    {
        if(y1 != 0) { Clear_Memory((int8_t *)(pict_seg + (uint16_t)((column * image_height) + SZ_FLIC_HDR)), y1); }
        /* OGBUG: starts at row y2, inside the rectangle, for height - 1 - y2 rows: clears row y2 and leaves the last row */
        if(trim_bottom != 0) { Clear_Memory((int8_t *)(pict_seg + (uint16_t)((column * image_height) + y2 + SZ_FLIC_HDR)), trim_bottom); }
    }

    /* OGBUG: starts at column x2, inside the rectangle */
    if((image_width - 1) > x2) { Clear_Memory((int8_t *)(pict_seg + (uint16_t)((x2 * image_height) + SZ_FLIC_HDR)), (uint16_t)((image_width - x2) * image_height)); }

    /* HACK */ return 0;  /* asm: falls off the end -- AX is whatever was last in it; no caller reads it */
}


// WZD s030p30
void Clear_Bitmap_Region(int16_t x1, int16_t y1, int16_t x2, int16_t y2, byte_ptr bitm)
{
    int16_t Draw_Height = 0;
    int16_t Draw_Width = 0;
    int16_t Draw_Start = 0;
    int16_t Skip_Height = 0;
    int16_t height = 0;
    int16_t width = 0;
    int16_t itr_draw_height = 0;
    int16_t itr_draw_width = 0;
    byte_ptr rvr_bitm = NULL;

    width  = Far_Peek_Word(bitm, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(bitm, FLIC_HDR_POS_HEIGHT);

    if((x1 < width) && (y1 < height) && (x2 >= 0) && (y2 >= 0))
    {
        if(x1 < 0) { x1 = 0; }
        if(y1 < 0) { y1 = 0; }
        if((width  - 1) < x2) { x2 = (width  - 1); }
        if((height - 1) < y2) { y2 = (height - 1); }
        Draw_Height = (y2 - y1 + 1);
        Skip_Height = (height - Draw_Height);
        Draw_Start = ((x1 * height) + y1);
        Draw_Width = (x2 - x1 + 1);

        rvr_bitm = (byte_ptr)(bitm + sizeof(struct s_FLIC_HDR) + Draw_Start);

        itr_draw_width = Draw_Width;
        while(itr_draw_width != 0)
        {
            itr_draw_height = Draw_Height;
            while(itr_draw_height != 0)
            {
                *rvr_bitm++ = ST_TRANSPARENT;
                itr_draw_height--;
            }
            rvr_bitm += Skip_Height;
            itr_draw_width--;
        }
    }
    else
    {
        Clear_Memory2((bitm + SZ_FLIC_HDR), (height * width));
    }

}


// WZD s030p31
/*
    Gradient_Scale_Bitmap() over the whole of colors[0 .. color_count - 1].
*/
/* OGBUG: dead code -- no caller */
void Gradient_Scale_Bitmap_All(SAMB_ptr pict_seg, uint8_t * colors, int16_t color_count)
{
    Gradient_Scale_Bitmap(pict_seg, colors, color_count, 0, (color_count - 1));
}

// WZD s030p32
/*
    Gradient_Scale_Bitmap() with first clamped to >= 0 and last to <= color_count - 1.
*/
/* OGBUG: dead code -- no caller */
void Gradient_Scale_Bitmap_Range(SAMB_ptr pict_seg, uint8_t * colors, int16_t color_count, int16_t first, int16_t last)
{
    if(first < 0) { first = 0; }
    if(last >= color_count) { last = (color_count - 1); }
    Gradient_Scale_Bitmap(pict_seg, colors, color_count, first, last);
}

// WZD s030p33
/*
    Recolors a picture by brightness: each color the picture uses is ranked by its intensity (Get_Bitmap_Color_Values()) between the darkest and brightest used, scaled onto
    colors[0 .. color_count - 1], and replaced by that entry (Replace_Color()). A color whose scaled value is outside first .. last is left alone. When every used color has the same
    intensity, all of them become colors[0]. Does nothing when color_count is 0.
*/
/* OGBUG: dead code -- its callers, Gradient_Scale_Bitmap_All() and Gradient_Scale_Bitmap_Range(), have no callers */
int16_t Gradient_Scale_Bitmap(SAMB_ptr pict_seg, uint8_t * colors, int16_t color_count, int16_t first, int16_t last)
{
    uint8_t intensities[256] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };  /* asm: Palette_Intensity_Array, [bp-106h] -- every entry is written by Get_Bitmap_Color_Values() */
    int16_t scale_value = 0;
    int16_t contrast = 0;
    uint8_t highest_intensity = 0;
    uint8_t lowest_intensity = 0;
    int16_t itr = 0;

    if(color_count == 0) { return 0; }

    Get_Bitmap_Color_Values(pict_seg, &intensities[0]);

    highest_intensity = 0;
    lowest_intensity = 255;
    for(itr = 0; itr < 256; itr++)
    {
        if(intensities[itr] != 255)
        {
            if(intensities[itr] < lowest_intensity) { lowest_intensity = intensities[itr]; }
            if(intensities[itr] > highest_intensity) { highest_intensity = intensities[itr]; }
        }
    }

    contrast = (highest_intensity - lowest_intensity);

    if(contrast != 0)
    {
        for(itr = 0; itr < 256; itr++)
        {
            if(intensities[itr] != 255)
            {
                scale_value = (int16_t)((int16_t)((intensities[itr] + ((contrast / color_count) / 2) - lowest_intensity) * (color_count - 1)) / contrast);  /* asm: imul / cwd -- the product is cut to 16 bits */
                if((scale_value >= first) && (scale_value <= last)) { intensities[itr] = colors[scale_value]; } else { intensities[itr] = 255; }
            }
        }
    }
    else
    {
        for(itr = 0; itr < 256; itr++)
        {
            if(intensities[itr] != 255) { intensities[itr] = colors[0]; }
        }
    }

    for(itr = 0; itr < 256; itr++)
    {
        if(intensities[itr] != 255) { Replace_Color(pict_seg, (uint8_t)itr, intensities[itr]); }
    }

    /* HACK */ return 0;  /* asm: falls off the end -- AX is whatever the last loop left; no caller reads it */
}

// WZD s030p34
void Scale_Bitmap(SAMB_ptr bitmap, int16_t scale_x, int16_t scale_y)
{
    int16_t height;
    int16_t width;
    int16_t initial_y_scale;
    int16_t initial_x_scale;

    width = Far_Peek_Word(bitmap, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(bitmap, FLIC_HDR_POS_HEIGHT);

    if((scale_x <= 0) || (scale_y <= 0) || (((width  * scale_x) / 100) < 1) || (((height * scale_y) / 100) < 1))
    {
        Create_Blank_Bitmap(width, height, bitmap);
    }
    else
    {

        initial_x_scale = scale_x;
        initial_y_scale = scale_y;

        if((scale_x < 100) && (scale_y > 100)) { scale_x = 100; }

        if((scale_x > 100) && (scale_y < 100)) { scale_y = 100; }

        if((scale_x > 100) || (scale_y > 100)) { Enlarge_Bitmap(bitmap, scale_x, scale_y); }

        if(initial_x_scale > 100) { initial_x_scale = 100; }

        if(initial_y_scale > 100) { initial_y_scale = 100; }

        if((scale_x < 100) || (scale_y < 100)) { Reduce_Bitmap(bitmap, scale_x, scale_y); }

    }

}


// WZD s030p35
void Open_File_Animation(char  * file_name, int16_t entry_num)
{
    strcpy(file_animation_file_name, file_name);
    file_animation_entry_num = entry_num;
    Load_File_Animation_Frame(0L, 16300L, 0);
    Copy_EMM_To_Far(0, file_animation_header, 0, 16, _VGAFILEH_seg);
    /* HACK */ Far_Poke_Word(file_animation_header, FLIC_HDR_POS_EMM_HANDLE_NUMBER, Platform_EMM_Handle_Number(_VGAFILEH_seg));  /* asm: farpokew of the VGAFILEH EMM handle -- a ReMoM handle is the address of its pages; the header gets its number */
    Far_Poke_Word(file_animation_header, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET, 0);
}


// WZD s030p36
void Draw_File_Animation(void)
{
    int32_t frame_length = 0;
    int32_t frame_end = 0;
    int32_t value_to_write = 0;
    int32_t frame_start = 0;
    int16_t current_frame_idx = 0;
    int16_t next_frame_idx = 0;
    current_frame_idx = Far_Peek_Word(file_animation_header, FLIC_HDR_POS_CURRENT_FRAME);
    next_frame_idx = current_frame_idx + 1;
    if(Far_Peek_Word(file_animation_header, FLIC_HDR_POS_FRAME_COUNT) > next_frame_idx)
    {
        Far_Poke_Word(file_animation_header, FLIC_HDR_POS_CURRENT_FRAME, next_frame_idx);
    }
    else
    {
        Far_Poke_Word(file_animation_header, FLIC_HDR_POS_CURRENT_FRAME, Far_Peek_Word(file_animation_header, FLIC_HDR_POS_LOOP_FRAME));
    }
    if(Far_Peek_Word(file_animation_header, FLIC_HDR_POS_PALETTE_HEADER_OFFSET) != 0)
    {
        Set_Animation_Palette(file_animation_header, current_frame_idx);
    }
    Copy_EMM_To_Far(0, (SAMB_ptr)&frame_start, ((current_frame_idx * 4) + FLIC_HDR_POS_FRAME_OFFSET_TABLE), 4, _VGAFILEH_seg);
    Copy_EMM_To_Far(0, (SAMB_ptr)&frame_end, (((current_frame_idx * 4) + FLIC_HDR_POS_FRAME_OFFSET_TABLE) + 4), 4, _VGAFILEH_seg);
    frame_length = frame_end - frame_start;
    /* a frame of 64K or more is an error, a frame of exactly 65536 bytes included */
    if(frame_length >= 65536L)
    {
        Error_Handler(file_animation_file_name, le_anim_over_64k, file_animation_entry_num, ST_NULL);
    }
    value_to_write = 16384L;
    Copy_Far_To_EMM(0, (SAMB_ptr)&value_to_write, ((current_frame_idx * 4) + FLIC_HDR_POS_FRAME_OFFSET_TABLE), 4, _VGAFILEH_seg);
    Load_File_Animation_Frame(frame_start, frame_length, 1);
    Draw_File_Animation_Frame_ASM(0, 0, file_animation_header, current_frame_idx);
    Copy_Far_To_EMM(0, (SAMB_ptr)&frame_start, ((current_frame_idx * 4) + FLIC_HDR_POS_FRAME_OFFSET_TABLE), 4, _VGAFILEH_seg);
}


// WZD s030p37
/*
XREF:
    Open_File_Animation()
    Draw_File_Animation()
*/
void Load_File_Animation_Frame(int32_t offset, int32_t size, int16_t logical_page)
{
    char file_name[LEN_FILE_NAME] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};  /* HACK  the OG never writes this 20-byte local (bp-26h); an empty string stands in for its unterminated stack garbage */
    int32_t entry_start = 0;
    int32_t entry_length = 0;
    int32_t total_bytes_left = 0;
    uint16_t read_size = 0;
    SAMB_ptr page_frame = ST_NULL;
    int16_t page_count = 0;
    FILE * lbx_fptr = NULL;
    int16_t current_page = 0;
    if(_VGAFILEH_seg == 0) { Error_Handler(file_animation_file_name, le_low_emm, 0, ST_NULL); }
    lbx_fptr = Open_Farload_Entry(
        file_animation_file_name,
        file_animation_entry_num,
        &entry_start,
        &entry_length,
        0);
    entry_start += offset;
    entry_length -= offset;
    if(entry_length <= 0L)
    {
        /* OGBUG  reports the error under the never-written local file_name (stack garbage), not file_animation_file_name, so the message shows garbage instead of the LBX name */
        Error_Handler(file_name, le_corrupted, file_animation_entry_num, ST_NULL);
    }
    if(size < entry_length) { entry_length = size; }
    if(lbx_seek(entry_start, lbx_fptr) == 0)
    {
        /* OGBUG  same as above: the seek error is reported under the never-written local file_name, not file_animation_file_name */
        Error_Handler(file_name, le_corrupted, file_animation_entry_num, ST_NULL);
    }
    page_count = (int16_t)(entry_length / 16384L);
    if((entry_length % 16384L) != 0L) { page_count++; }
    page_frame = Get_EMM_Frame_Seg();
    current_page = logical_page;
    total_bytes_left = entry_length;
    read_size = 16384;
    while(total_bytes_left >= 16384L)
    {
        total_bytes_left -= 16384L;
        Map_EMM_Frame(_VGAFILEH_seg, current_page);
        lbx_read_sgmt(page_frame, read_size, lbx_fptr);
        current_page++;
    }
    if(total_bytes_left > 0L)
    {
        read_size = (unsigned int)total_bytes_left;
        Map_EMM_Frame(_VGAFILEH_seg, current_page);
        lbx_read_sgmt(page_frame, read_size, lbx_fptr);
    }
}


// WZD s030p38
int16_t Get_File_Animation_Frame(void)
{
    return Far_Peek_Word(file_animation_header, FLIC_HDR_POS_CURRENT_FRAME);
}


// WZD s030p39
void Set_File_Animation_Frame(int16_t frame_num)
{
    Far_Poke_Word(file_animation_header, FLIC_HDR_POS_CURRENT_FRAME, frame_num);
}


// WZD s030p40
int16_t Get_Full_Store_Flag(SAMB_ptr p_FLIC_Header)
{
    uint32_t emm_header_offset;
    int16_t emm_handle_number;
    int16_t full_store_flag;
    emm_handle_number = Far_Peek_Byte(p_FLIC_Header, FLIC_HDR_POS_EMM_HANDLE_NUMBER);
    full_store_flag = 0;
    if(emm_handle_number == 0)
    {
        full_store_flag = Far_Peek_Byte(p_FLIC_Header, FLIC_HDR_POS_FRAME_TYPE);
    }
    else
    {
        emm_header_offset = (((uint32_t)Far_Peek_Byte(p_FLIC_Header, FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER) << 14) + Far_Peek_Word(p_FLIC_Header, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET));
        Copy_EMM_To_Far(0, (SAMB_ptr)&full_store_flag, (emm_header_offset + FLIC_HDR_POS_FRAME_TYPE), 1, Picture_EMM_Handle(emm_handle_number));
    }
    return full_store_flag;
}


// WZD s030p41
void Set_Picture_Glassed(SAMB_ptr p_FLIC_Header)
{
    Far_Poke_Byte(p_FLIC_Header, FLIC_HDR_POS_LOOP_FRAME, 1);
}


// WZD s030p42
// checks transparent, outline color  (NOT > 223)
void Outline_Bitmap_Pixels(SAMB_ptr pict_seg, uint8_t outline_color)
{
    int16_t width;
    int16_t height;
    int16_t pict_size;
    uint8_t * src_sgmt;
    uint8_t pixel;
    uint8_t inside_state;
    uint8_t outside_state;
    int16_t itr_height;
    uint16_t src_ofst;
    int16_t itr_pict_size;
    width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);
    pict_size = width * height;
    src_sgmt = (uint8_t *)(pict_seg + 16);
    /*
        Height-Wise / Horizontal Axis (horz)
    */
    itr_pict_size = pict_size;
    src_ofst = 0;
    inside_state = ST_FALSE;
    outside_state = ST_FALSE;
    itr_height = 0;
    while(itr_pict_size--)
    {
        pixel = *(src_sgmt + src_ofst++);
        if(pixel == ST_TRANSPARENT || pixel == outline_color)  /* outside pixel */
        {
            if(inside_state != ST_FALSE)  /* inside pixel & inside state */
            {
                *(src_sgmt + (src_ofst - 1)) = outline_color;
            }
            inside_state = ST_FALSE;
            outside_state = ST_TRUE;
        }
        else  /* inside pixel */
        {
            if(outside_state != ST_FALSE) { *(src_sgmt + (src_ofst - 2)) = outline_color; }
            outside_state = ST_FALSE;
            inside_state = ST_TRUE;
        }
        // @@Increment_Horz
        itr_height++;
        if(height < itr_height)
        {
            itr_height = 0;
            outside_state = ST_FALSE;
            inside_state = ST_FALSE;
        }
    }
    /*
        Width-Wise / Vertical Axis (vert)
    */
    itr_pict_size = pict_size;
    src_ofst = 0;
    inside_state = ST_FALSE;
    outside_state = ST_FALSE;
    while(itr_pict_size--)
    {
        pixel = *(src_sgmt + src_ofst++);
        if(pixel == ST_TRANSPARENT || pixel == outline_color)  /* outside pixel */
        {
            if(inside_state != ST_FALSE)  /* inside pixel & inside state */
            {
                *(src_sgmt + (src_ofst - 1)) = outline_color;
            }
            inside_state = ST_FALSE;
            outside_state = ST_TRUE;
        }
        else  /* inside pixel */
        {
            if(outside_state != ST_FALSE)
            {
                src_ofst -= height;  /* previous column */
                *(src_sgmt + (src_ofst - 1)) = outline_color;
                src_ofst += height;
            }
            outside_state = ST_FALSE;
            inside_state = ST_TRUE;
        }
        // @@Increment_Vert
        src_ofst--;
        src_ofst += height;
        if(src_ofst >= pict_size)
        {
            src_ofst -= pict_size;
            src_ofst++;
            outside_state = ST_FALSE;
            inside_state = ST_FALSE;
        }
    }
}


// WZD s030p43
// checks transparent, outline color, and > 223
void Outline_Bitmap_Pixels_No_Glass(SAMB_ptr pict_seg, uint8_t outline_color)
{
    int16_t width;
    int16_t height;
    int16_t pict_size;
    uint8_t * src_sgmt;
    uint8_t pixel;
    uint8_t inside_state;
    uint8_t outside_state;
    int16_t itr_height;
    uint16_t src_ofst;
    int16_t itr_pict_size;
    width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);
    pict_size = width * height;
    src_sgmt = (uint8_t *)(pict_seg + SZ_FLIC_HDR);
    /*
        Height-Wise / Horizontal Axis (horz)
    */
    itr_pict_size = pict_size;
    src_ofst = 0;
    inside_state = ST_FALSE;
    outside_state = ST_FALSE;
    itr_height = 0;
    while(itr_pict_size--)
    {
        pixel = *(src_sgmt + src_ofst++);
        if(pixel == ST_TRANSPARENT || pixel == outline_color || pixel >= 224)  /* outside pixel */
        {
            if(inside_state != ST_FALSE)  /* inside pixel & inside state */
            {
                *(src_sgmt + (src_ofst - 1)) = outline_color;
            }
            inside_state = ST_FALSE;
            outside_state = ST_TRUE;
        }
        else  /* inside pixel */
        {
            if(outside_state != ST_FALSE) { *(src_sgmt + (src_ofst - 2)) = outline_color; }
            outside_state = ST_FALSE;
            inside_state = ST_TRUE;
        }
        // @@Increment_Horz
        itr_height++;
        if(height < itr_height)
        {
            itr_height = 0;
            outside_state = ST_FALSE;
            inside_state = ST_FALSE;
        }
    }
    /*
        Width-Wise / Vertical Axis (vert)
    */
    itr_pict_size = pict_size;
    src_ofst = 0;
    inside_state = ST_FALSE;
    outside_state = ST_FALSE;
    while(itr_pict_size--)
    {
        pixel = *(src_sgmt + src_ofst++);
        if(pixel == ST_TRANSPARENT || pixel == outline_color || pixel >= 224)  /* outside pixel */
        {
            if(inside_state != ST_FALSE)  /* inside pixel & inside state */
            {
                *(src_sgmt + (src_ofst - 1)) = outline_color;
            }
            inside_state = ST_FALSE;
            outside_state = ST_TRUE;
        }
        else  /* inside pixel */
        {
            if(outside_state != ST_FALSE)
            {
                src_ofst -= height;  /* previous column */
                *(src_sgmt + (src_ofst - 1)) = outline_color;
                src_ofst += height;
            }
            outside_state = ST_FALSE;
            inside_state = ST_TRUE;
        }
        // @@Increment_Vert
        src_ofst--;
        src_ofst += height;
        if(src_ofst >= pict_size)
        {
            src_ofst -= pict_size;
            src_ofst++;
            outside_state = ST_FALSE;
            inside_state = ST_FALSE;
        }
    }
}


// WZD s030p44
/*
    Replaces every pixel of aura_color in the picture with one of the eight colors in color_list. The index into color_list moves on for every pixel, aura or not,
    by a step that grows by one each pixel (mod 8), so the indexes repeat every 16 pixels: 0, 0, 1, 3, 6, 2, 7, 5, 4, 4, 5, 7, 2, 6, 3, 1.
*/
void Bitmap_Aura_Pixels(SAMB_ptr pict_seg, uint8_t aura_color, uint8_t * color_list)
{
    int16_t width = 0;
    int16_t height = 0;
    int16_t pict_size = 0;
    uint8_t * pict_sgmt = 0;
    uint16_t pict_ofst = 0;
    uint8_t color_list_idx = 0;
    uint8_t color_list_ctr = 0;
    width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);
    pict_size = width * height;
    pict_sgmt = (uint8_t *)(pict_seg + SZ_FLIC_HDR);
    pict_ofst = 0;
    color_list_idx = 0;
    color_list_ctr = 0;
    while(pict_size--)
    {
        if(*(pict_sgmt + pict_ofst) == aura_color) { *(pict_sgmt + pict_ofst) = *(color_list + color_list_idx); }
        pict_ofst++;
        color_list_idx = ((color_list_idx + color_list_ctr) & 7);
        color_list_ctr = ((color_list_ctr + 1) & 7);
    }
}


// WZD s030p45
/*
    Draws the outline of the width x height rectangle at (left, top) into a picture in color, skipping any part outside the picture.
*/
/* OGBUG: dead code -- no caller */
void Draw_Bitmap_Box(SAMB_ptr pict_seg, int16_t left, int16_t top, int16_t width, int16_t height, uint8_t color)
{
    uint8_t * image_data = 0;
    int16_t image_size = 0;
    int16_t image_width = 0;
    int16_t image_height = 0;
    int16_t x = 0;
    int16_t y = 0;

    image_width = Far_Peek_Word(pict_seg, FLIC_HDR_POS_WIDTH);
    image_height = Far_Peek_Word(pict_seg, FLIC_HDR_POS_HEIGHT);
    image_size = (image_height * image_width);  /* OGBUG: dead store */
    /* OGBUG: Segment_To_Far_Pointer(pict_seg) is the start of the header, so every pixel lands 16 bytes early; and each column is `height` (the box's) bytes, not image_height */
    /* OGBUG: the `> 0` bounds tests skip an edge on x 0 or y 0 */
    image_data = pict_seg;

    /* left edge */
    if((left < image_width) && (left > 0))
    {
        for(y = top; (top + height) > y; y++)
        {
            if((y < image_height) && (y > 0)) { image_data[(uint16_t)((left * height) + y)] = color; }
        }
    }

    /* right edge */
    if((((left + width) - 1) < image_width) && (((left + width) - 1) > 0))
    {
        for(y = top; (top + height) > y; y++)
        {
            if((y < image_height) && (y > 0)) { image_data[(uint16_t)(((((left + width) - 1)) * height) + y)] = color; }
        }
    }

    /* top edge */
    if((top < image_height) && (top > 0))
    {
        for(x = left; (left + width) > x; x++)
        {
            if((x < image_width) && (x > 0)) { image_data[(uint16_t)((x * height) + top)] = color; }
        }
    }

    /* bottom edge */
    if((((top + height) - 1) < image_height) && (((top + height) - 1) > 0))
    {
        for(x = left; (left + width) > x; x++)
        {
            if((x < image_width) && (x > 0)) { image_data[(uint16_t)(((x * height) + (top + height)) - 1)] = color; }
        }
    }
}


// WZD s030p46
/*
sets x, y, w, h based on the first and last non-transparent pixel
    No RLE, therefore "Bitmap", per MoO2
*/
void Get_Bitmap_Actual_Size(SAMB_ptr bitmap_addr, int16_t * x1, int16_t * y1, int16_t * width, int16_t * height)
{
    uint8_t * bitmap;
    int16_t offset;
    int16_t itr_height;
    int16_t itr_width;
    int16_t length;
    int16_t x2;
    int16_t y2;
    int16_t flic_width;
    int16_t flic_height;

    flic_width  = Far_Peek_Word(bitmap_addr, FLIC_HDR_POS_WIDTH);
    flic_height = Far_Peek_Word(bitmap_addr, FLIC_HDR_POS_HEIGHT);

    length = flic_height * flic_width;

    bitmap = (uint8_t *)bitmap_addr;

    *x1 = 1000;
    *y1 = 1000;

    x2 = 0;
    y2 = 0;

    offset = SZ_FLIC_HDR;

    for(itr_width = 0; itr_width < flic_width; itr_width++)
    {
        for(itr_height = 0; itr_height < flic_height; itr_height++)
        {
            if(bitmap[offset] != ST_TRANSPARENT)
            {
                if(*x1 > itr_width) { *x1 = itr_width; }
                if(*y1 > itr_height) { *y1 = itr_height; }
                if(x2 < itr_width) { x2 = itr_width; }
                if(y2 < itr_height) { y2 = itr_height; }

            }
            offset++;
        }
    }

    *height = (y2 - *y1 + 1);
    *width  = (x2 - *x1 + 1);

}



/*
    WIZARDS.EXE  seg031
*/

// WZD seg031:000A
int16_t CS031_skip_y;
// WZD seg031:000C
int16_t CS031_skip_x;  /* OGBUG: unused -- nothing reads or writes it */
// WZD seg031:000E
int16_t CS031_height;
// WZD seg031:0010
int16_t CS031_width;
// WZD seg031:0012

// WZD s031p01
static void Clipped_Draw_Animated_Sprite(int16_t x1, int16_t y1, int16_t width, int16_t height, int16_t skip_x, int16_t skip_y, SAMB_ptr frame_data)
{
    uint8_t * screen_start = 0;
    uint8_t * screen_pos = 0;
    uint8_t packet_op = 0;
    uint8_t data_byte = 0;
    int16_t packet_byte_count = 0;
    int16_t line_count = 0;
    uint16_t data_count = 0;
    uint16_t saved_data_count = 0;

    /* DOMSDOS  out 3C4h, 2 -- select the Map Mask register; the start column's plane mask is VGA_WriteMapMasks5[x1 & 3] */
    screen_pos = current_video_page + ((y1 * SCREEN_WIDTH) + x1);

    CS031_skip_y = skip_y;
    CS031_width = width;
    CS031_height = height;

    data_count = skip_x;
    if(data_count != 0)
    {
        do
        {
            packet_op = *frame_data++;
            packet_byte_count = *frame_data++;
            if(packet_op == 0xFF) { frame_data--; }
            else { frame_data += (((packet_op << 8) | packet_byte_count) & 0x7FFF); }
        } while(--data_count != 0);
    }

loop_lines:
    screen_start = screen_pos;
    /* DOMSDOS  cmp si, 64512 / jb -- normalize the far pointer near the end of its segment */
    /* OGBUG: mov ds, cx / add cx, 4032 / mov cx, ds loads DS from CX and leaves CX as it was; the intended mov cx, ds / add cx, 4032 / mov ds, cx has its operands reversed */
    /* DOMSDOS  out 3C5h, ah -- write to this column's plane */
    data_byte = *frame_data++;
    if(data_byte == 0xFF) { goto next_column; }
    packet_op = data_byte;
    packet_byte_count = (int16_t)((packet_op << 8) | *frame_data++);
    if(packet_op >= 0x80) { goto decode_packet; }

    /* copy packet: each sequence is a skip, a count, and count pixels */
    line_count = CS031_skip_y;
copy_consume_skip_y:
    if(line_count == 0) { goto copy_sequence_pre1; }
    data_count = frame_data[1];
    line_count -= data_count;
    if(line_count <= 0) { goto copy_sequence_pre2; }
    data_count = *frame_data++;
    line_count -= data_count;
    if(line_count < 0) { goto copy_sequence_pre3; }
    frame_data++;
    frame_data += data_count;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
    if(packet_byte_count != 0) { goto copy_consume_skip_y; }
    goto next_column;

copy_sequence_pre1:
    line_count = CS031_height;
copy_sequence_start:
    data_count = frame_data[1];
copy_sequence_start_loop:
    line_count -= data_count;
    screen_pos += (data_count * SCREEN_WIDTH);
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
copy_loop_height:
    line_count--;
    if(line_count < 0) { goto copy_end_loop_height; }
    *screen_pos = *frame_data++;
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto copy_loop_height; }
    if(packet_byte_count >= 1) { goto copy_sequence_start; }

next_column:
    screen_pos = screen_start;
    CS031_width--;
    if(CS031_width == 0) { return; }
    screen_pos++;
    goto loop_lines;

copy_end_loop_height:
    frame_data += data_count;
    if(packet_byte_count >= 1) { goto copy_sequence_start; }
    goto next_column;

copy_sequence_pre2:
    line_count = -line_count;
    data_count = line_count;
    line_count = CS031_height;
    goto copy_sequence_start_loop;

copy_sequence_pre3:
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
    frame_data += line_count;
    frame_data += data_count;
    line_count = -line_count;
    data_count = line_count;
    line_count = CS031_height;
    goto copy_loop_height;

    /* decode packet: as copy, but a byte >= 224 is a run of ((byte & 31) + 1) copies of the next byte */
decode_packet:
    packet_byte_count &= 0x7FFF;
    line_count = CS031_skip_y;
decode_check_skip_y:
    if(line_count == 0) { goto decode_pre1; }
    data_count = frame_data[1];
    line_count -= data_count;
    if(line_count < 0) { goto decode_pre2; }
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
decode_loop_sequence:
    data_byte = *frame_data++;
    if(data_byte >= 224) { goto decode_skip_run; }
    line_count--;
    if(line_count < 0) { goto decode_skip_ends_on_pixel; }
    if(--data_count != 0) { goto decode_loop_sequence; }
    if(packet_byte_count >= 1) { goto decode_check_skip_y; }
    goto next_column;

decode_skip_ends_on_pixel:
    data_count += line_count;
    line_count = CS031_height;
    line_count--;
    data_count++;
    goto decode_put_pixel;

decode_skip_run:
    data_byte = ((data_byte & 31) + 1);
    frame_data++;
    line_count -= data_byte;
    if(line_count < 0) { goto decode_skip_ends_in_run; }
    data_count--;
    if(--data_count != 0) { goto decode_loop_sequence; }
    if(packet_byte_count >= 1) { goto decode_check_skip_y; }
    goto next_column;

decode_pre2:
    line_count = -line_count;
    data_count = line_count;
    line_count = CS031_height;
    goto decode_do_sequence;

decode_skip_ends_in_run:
    frame_data--;
    data_byte = *frame_data++;
    saved_data_count = data_count;
    line_count = -line_count;
    data_count = line_count;
    line_count = CS031_height;
    goto decode_run_loop;

decode_pre1:
    line_count = CS031_height;
decode_start_sequence:
    data_count = frame_data[1];
decode_do_sequence:
    line_count -= data_count;
    screen_pos += (data_count * SCREEN_WIDTH);
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
decode_loop_height:
    line_count--;
    if(line_count < 0) { goto decode_end_sequence; }
    data_byte = *frame_data++;
    if(data_byte >= 224) { goto decode_run; }
decode_put_pixel:
    *screen_pos = data_byte;
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto decode_loop_height; }
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;

decode_run:
    data_byte = ((data_byte & 31) + 1);
    saved_data_count = data_count;
    data_count = data_byte;
    data_byte = *frame_data++;
    line_count++;
decode_run_loop:
    line_count--;
    if(line_count < 0) { goto decode_run_clipped; }
    *screen_pos = data_byte;
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto decode_run_loop; }
    data_count = saved_data_count;
    data_count--;
    if(--data_count != 0) { goto decode_loop_height; }
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;  /* asm: @@next_column_2, a second copy of @@next_column_1 */

decode_run_clipped:
    data_count = saved_data_count;
    data_count -= 2;
decode_end_sequence:
    frame_data += data_count;
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;
}


// WZD s031p02
/*
    The remap decoder:
        Clipped_Draw_Animated_Sprite()'s decoding,
        with every byte >= 0E8h drawn as glass_remap_colors[(byte - 0E8h) * 256 + the pixel under it], as Draw_Glassed_Animated_Sprite() does.
        Clipped_Draw_Glassed_EMM_Animated_Sprite() is the same code reading from the EMS page frame.
*/
static void Remap_Clipped_Draw_Animated_Sprite(int16_t x1, int16_t y1, int16_t width, int16_t height, int16_t skip_x, int16_t skip_y, SAMB_ptr frame_data)
{
    uint8_t * screen_start = 0;
    uint8_t * screen_pos = 0;
    uint8_t packet_op = 0;
    uint8_t data_byte = 0;
    int16_t packet_byte_count = 0;
    int16_t line_count = 0;
    uint16_t data_count = 0;
    uint16_t saved_data_count = 0;
    uint8_t * remap_palette = 0;

    /* DOMSDOS  the start column's plane: VGA_WriteMapMasks5[x1 & 3], with its read-map number (x1 & 3) in the high nibble */
    screen_pos = current_video_page + ((y1 * SCREEN_WIDTH) + x1);

    CS031_skip_y = skip_y;
    CS031_width = width;
    CS031_height = height;

    data_count = skip_x;
    if(data_count != 0)
    {
        do
        {
            packet_op = *frame_data++;
            packet_byte_count = *frame_data++;
            if(packet_op == 0xFF) { frame_data--; }
            else { frame_data += (((packet_op << 8) | packet_byte_count) & 0x7FFF); }
        } while(--data_count != 0);
    }

loop_lines:
    screen_start = screen_pos;
    /* DOMSDOS  out 3CEh, 4 / out 3CFh, ah >> 4 -- read from this column's plane; out 3C4h, 2 / out 3C5h, ah & 0Fh -- write to it */
    /* DOMSDOS  cmp si, 0FC00h / jb -- normalize the far pointer near the end of its segment */
    /* OGBUG: mov ds, cx / add cx, 0FC0h / mov cx, ds loads DS from CX and leaves CX as it was; the intended mov cx, ds / add cx, 0FC0h / mov ds, cx has its operands reversed */
    /* DOMSDOS  out 3C5h, ah -- write to this column's plane */
    data_byte = *frame_data++;
    if(data_byte == 0xFF) { goto next_column; }
    packet_op = data_byte;
    packet_byte_count = (int16_t)((packet_op << 8) | *frame_data++);
    if(packet_op >= 0x80) { goto decode_packet; }

    /* copy packet: each sequence is a skip, a count, and count pixels */
    line_count = CS031_skip_y;
copy_consume_skip_y:
    if(line_count == 0) { goto copy_sequence_pre1; }
    data_count = frame_data[1];
    line_count -= data_count;
    if(line_count <= 0) { goto copy_sequence_pre2; }
    data_count = *frame_data++;
    line_count -= data_count;
    if(line_count < 0) { goto copy_sequence_pre3; }
    frame_data++;
    frame_data += data_count;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
    if(packet_byte_count != 0) { goto copy_consume_skip_y; }
    goto next_column;

copy_sequence_pre1:
    line_count = CS031_height;
copy_sequence_start:
    data_count = frame_data[1];
copy_sequence_start_loop:
    line_count -= data_count;
    screen_pos += (data_count * SCREEN_WIDTH);
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
copy_loop_height:
    line_count--;
    if(line_count < 0) { goto copy_end_loop_height; }
    data_byte = *frame_data++;
    if(data_byte >= 232) { *screen_pos = glass_remap_colors[((data_byte - 232) * 256) + *screen_pos]; }
    else { *screen_pos = data_byte; }
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto copy_loop_height; }
    if(packet_byte_count >= 1) { goto copy_sequence_start; }

next_column:
    screen_pos = screen_start;
    CS031_width--;
    if(CS031_width == 0) { return; }
    screen_pos++;
    goto loop_lines;

copy_end_loop_height:
    frame_data += data_count;
    if(packet_byte_count >= 1) { goto copy_sequence_start; }
    goto next_column;

copy_sequence_pre2:
    line_count = -line_count;
    data_count = line_count;
    line_count = CS031_height;
    goto copy_sequence_start_loop;

copy_sequence_pre3:
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
    frame_data += line_count;
    frame_data += data_count;
    line_count = -line_count;
    data_count = line_count;
    line_count = CS031_height;
    goto copy_loop_height;

    /* decode packet: as copy, but a byte >= 224 is a run of ((byte & 31) + 1) copies of the next byte */
decode_packet:
    packet_byte_count &= 0x7FFF;
    line_count = CS031_skip_y;
decode_check_skip_y:
    if(line_count == 0) { goto decode_pre1; }
    data_count = frame_data[1];
    line_count -= data_count;
    if(line_count < 0) { goto decode_pre2; }
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
decode_loop_sequence:
    data_byte = *frame_data++;
    if(data_byte >= 224) { goto decode_skip_run; }
    line_count--;
    if(line_count < 0) { goto decode_skip_ends_on_pixel; }
    if(--data_count != 0) { goto decode_loop_sequence; }
    if(packet_byte_count >= 1) { goto decode_check_skip_y; }
    goto next_column;

decode_skip_ends_on_pixel:
    data_count += line_count;
    line_count = CS031_height;
    line_count--;
    data_count++;
    goto decode_put_pixel;

decode_skip_run:
    data_byte = ((data_byte & 31) + 1);
    frame_data++;
    line_count -= data_byte;
    if(line_count < 0) { goto decode_skip_ends_in_run; }
    data_count--;
    if(--data_count != 0) { goto decode_loop_sequence; }
    if(packet_byte_count >= 1) { goto decode_check_skip_y; }
    goto next_column;

decode_pre2:
    line_count = -line_count;
    data_count = line_count;
    line_count = CS031_height;
    goto decode_do_sequence;

decode_skip_ends_in_run:
    frame_data--;
    data_byte = *frame_data++;
    saved_data_count = data_count;
    line_count = -line_count;
    data_count = line_count;
    line_count = CS031_height;
    goto decode_run_check;

decode_pre1:
    line_count = CS031_height;
decode_start_sequence:
    data_count = frame_data[1];
decode_do_sequence:
    line_count -= data_count;
    screen_pos += (data_count * SCREEN_WIDTH);
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
decode_loop_height:
    line_count--;
    if(line_count < 0) { goto decode_end_sequence; }
    data_byte = *frame_data++;
    if(data_byte >= 224) { goto decode_run; }
decode_put_pixel:
    if(data_byte >= 232) { *screen_pos = glass_remap_colors[((data_byte - 232) * 256) + *screen_pos]; }  /* OGBUG: dead code -- every way here has already sent a byte >= 224 to a run, so a single glass pixel is never drawn here */
    else { *screen_pos = data_byte; }
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto decode_loop_height; }
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;

decode_run:
    data_byte = ((data_byte & 31) + 1);
    saved_data_count = data_count;
    data_count = data_byte;
    data_byte = *frame_data++;
    line_count++;
decode_run_check:
    if(data_byte >= 232) { goto decode_remap_run; }
decode_run_loop:
    line_count--;
    if(line_count < 0) { goto decode_run_clipped; }
    *screen_pos = data_byte;
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto decode_run_loop; }
decode_run_done:
    data_count = saved_data_count;
    data_count--;
    if(--data_count != 0) { goto decode_loop_height; }
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;  /* asm: a second copy of the next-column code */

decode_run_clipped:
    data_count = saved_data_count;
    data_count -= 2;
decode_end_sequence:
    frame_data += data_count;
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;

decode_remap_run:
    remap_palette = (glass_remap_colors + ((data_byte - 232) * 256));
decode_remap_run_loop:
    line_count--;
    if(line_count < 0) { goto decode_run_clipped; }
    *screen_pos = remap_palette[*screen_pos];
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto decode_remap_run_loop; }
    goto decode_run_done;
}


/*
    WIZARDS.EXE  seg032
*/

// WZD seg032:0000
static uint16_t CS032_LBX_Image_Width = 0;
static uint16_t CS032_LBXIMG_EMM_LogPage = 0;
static uint16_t CS032_LBXIMG_EMM_Handle = 0;
static int16_t CS032_LBXIMG_TrimTop = 0;
static int16_t CS032_LBXIMG_DrawWidth = 0;
static int16_t CS032_LBXIMG_DrawHeight = 0;

/*
    The EMS handle of an EMS-resident picture. The OG keeps the DOS EMS handle number in the picture header (emm_handle_number) and passes it to Fast_Map_EMM_Frame(); ReMoM's
    emulated handles are the addresses of their pages, so the number is looked up.
*/
static SAMB_ptr Picture_EMM_Handle(uint16_t emm_handle_number)
{
    return Platform_EMM_Handle_Address((int16_t)emm_handle_number);
}

// WZD s032p01
/*
    Clipped_Draw() of a picture held in EMS: the header in conventional memory gives the EMS handle, the logical page and the offset of the picture there. Maps four pages
    (Fast_Map_EMM_Frame()), finds the frame (offset + 1, in 16K pages), maps from its page, then decodes it as Clipped_Draw_Animated_Sprite() does, mapping the next pages
    (Clipped_Map_Next_EMM_Frame()) whenever a column starts past 0C000h; a remap picture goes to Clipped_Draw_Glassed_EMM_Animated_Sprite() instead.
*/
void Clipped_Draw_EMM_Animated_Sprite(int16_t x1, int16_t y1, int16_t width, int16_t height, int16_t skip_x, int16_t skip_y, SAMB_ptr picture, int16_t frame_num)
{
    SAMB_ptr frame_data = 0;
    uint8_t * screen_start = 0;
    uint8_t * screen_pos = 0;
    uint8_t packet_op = 0;
    uint8_t data_byte = 0;
    int16_t packet_byte_count = 0;
    int16_t line_count = 0;
    uint16_t data_count = 0;
    uint16_t saved_data_count = 0;
    uint16_t emm_handle_number = 0;
    uint16_t logical_page = 0;
    uint16_t header_offset = 0;
    uint16_t frame_data_offset = 0;
    uint32_t frame_offset = 0;
    uint8_t glass_flag = 0;

    CS032_LBX_Image_Width = FLIC_GET_WIDTH(picture);  /* OGBUG: dead store */
    emm_handle_number = GET_1B_OFS(picture, FLIC_HDR_POS_EMM_HANDLE_NUMBER);
    logical_page = GET_1B_OFS(picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER);
    header_offset = GET_2B_OFS(picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET);
    Fast_Map_EMM_Frame(logical_page, Picture_EMM_Handle(emm_handle_number));

    frame_offset = GET_4B_OFS(EMS_PFBA, (header_offset + (frame_num * 4) + 18));
    frame_offset++;
    logical_page = (uint16_t)((frame_offset >> 14) + GET_1B_OFS(picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER));
    frame_data_offset = (uint16_t)((frame_offset & 0x3FFF) + GET_2B_OFS(picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET));
    if(frame_data_offset >= 0xC000)
    {
        frame_data_offset &= 0x3FFF;
        logical_page += 3;
    }
    CS032_LBXIMG_EMM_LogPage = logical_page;

    glass_flag = GET_1B_OFS(EMS_PFBA, (header_offset + FLIC_HDR_POS_GLASS_FLAG));

    emm_handle_number = GET_1B_OFS(picture, FLIC_HDR_POS_EMM_HANDLE_NUMBER);
    CS032_LBXIMG_EMM_Handle = emm_handle_number;
    Fast_Map_EMM_Frame(logical_page, Picture_EMM_Handle(emm_handle_number));

    if(glass_flag != 0)
    {
        Clipped_Draw_Glassed_EMM_Animated_Sprite(x1, y1, width, height, skip_x, skip_y, frame_data_offset);  /* asm: the frame data offset goes in SI */
        return;
    }

    frame_data = (EMS_PFBA + frame_data_offset);

    /* DOMSDOS  out 3C4h, 2 -- select the Map Mask register; the start column's plane mask is VGA_WriteMapMasks6[x1 & 3] */
    screen_pos = current_video_page + ((y1 * SCREEN_WIDTH) + x1);

    CS032_LBXIMG_TrimTop = skip_y;
    CS032_LBXIMG_DrawWidth = width;
    CS032_LBXIMG_DrawHeight = height;

    data_count = skip_x;
    if(data_count != 0)
    {
        do
        {
            packet_op = *frame_data++;
            packet_byte_count = *frame_data++;
            if(packet_op == 0xFF) { frame_data--; }
            else { frame_data += (((packet_op << 8) | packet_byte_count) & 0x7FFF); }
            frame_data_offset = (uint16_t)(frame_data - EMS_PFBA);
            if(frame_data_offset >= 0xC000)
            {
                Clipped_Map_Next_EMM_Frame(&frame_data_offset);
                frame_data = (EMS_PFBA + frame_data_offset);
            }
        } while(--data_count != 0);
    }

loop_lines:
    screen_start = screen_pos;
    frame_data_offset = (uint16_t)(frame_data - EMS_PFBA);
    if(frame_data_offset >= 0xC000)
    {
        Clipped_Map_Next_EMM_Frame(&frame_data_offset);
        frame_data = (EMS_PFBA + frame_data_offset);
    }
    /* DOMSDOS  out 3C5h, ah -- write to this column's plane */
    data_byte = *frame_data++;
    if(data_byte == 0xFF) { goto next_column; }
    packet_op = data_byte;
    packet_byte_count = (int16_t)((packet_op << 8) | *frame_data++);
    if(packet_op >= 0x80) { goto decode_packet; }

    /* copy packet: each sequence is a skip, a count, and count pixels */
    line_count = CS032_LBXIMG_TrimTop;
copy_consume_skip_y:
    if(line_count == 0) { goto copy_sequence_pre1; }
    data_count = frame_data[1];
    line_count -= data_count;
    if(line_count <= 0) { goto copy_sequence_pre2; }
    data_count = *frame_data++;
    line_count -= data_count;
    if(line_count < 0) { goto copy_sequence_pre3; }
    frame_data++;
    frame_data += data_count;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
    if(packet_byte_count != 0) { goto copy_consume_skip_y; }
    goto next_column;

copy_sequence_pre1:
    line_count = CS032_LBXIMG_DrawHeight;
copy_sequence_start:
    data_count = frame_data[1];
copy_sequence_start_loop:
    line_count -= data_count;
    screen_pos += (data_count * SCREEN_WIDTH);
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
copy_loop_height:
    line_count--;
    if(line_count < 0) { goto copy_end_loop_height; }
    *screen_pos = *frame_data++;
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto copy_loop_height; }
    if(packet_byte_count >= 1) { goto copy_sequence_start; }

next_column:
    screen_pos = screen_start;
    CS032_LBXIMG_DrawWidth--;
    if(CS032_LBXIMG_DrawWidth == 0) { return; }
    screen_pos++;
    goto loop_lines;

copy_end_loop_height:
    frame_data += data_count;
    if(packet_byte_count >= 1) { goto copy_sequence_start; }
    goto next_column;

copy_sequence_pre2:
    line_count = -line_count;
    data_count = line_count;
    line_count = CS032_LBXIMG_DrawHeight;
    goto copy_sequence_start_loop;

copy_sequence_pre3:
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
    frame_data += line_count;
    frame_data += data_count;
    line_count = -line_count;
    data_count = line_count;
    line_count = CS032_LBXIMG_DrawHeight;
    goto copy_loop_height;

    /* decode packet: as copy, but a byte >= 224 is a run of ((byte & 31) + 1) copies of the next byte */
decode_packet:
    packet_byte_count &= 0x7FFF;
    line_count = CS032_LBXIMG_TrimTop;
decode_check_skip_y:
    if(line_count == 0) { goto decode_pre1; }
    data_count = frame_data[1];
    line_count -= data_count;
    if(line_count < 0) { goto decode_pre2; }
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
decode_loop_sequence:
    data_byte = *frame_data++;
    if(data_byte >= 224) { goto decode_skip_run; }
    line_count--;
    if(line_count < 0) { goto decode_skip_ends_on_pixel; }
    if(--data_count != 0) { goto decode_loop_sequence; }
    if(packet_byte_count >= 1) { goto decode_check_skip_y; }
    goto next_column;

decode_skip_ends_on_pixel:
    data_count += line_count;
    line_count = CS032_LBXIMG_DrawHeight;
    line_count--;
    data_count++;
    goto decode_put_pixel;

decode_skip_run:
    data_byte = ((data_byte & 31) + 1);
    frame_data++;
    line_count -= data_byte;
    if(line_count < 0) { goto decode_skip_ends_in_run; }
    data_count--;
    if(--data_count != 0) { goto decode_loop_sequence; }
    if(packet_byte_count >= 1) { goto decode_check_skip_y; }
    goto next_column;

decode_pre2:
    line_count = -line_count;
    data_count = line_count;
    line_count = CS032_LBXIMG_DrawHeight;
    goto decode_do_sequence;

decode_skip_ends_in_run:
    frame_data--;
    data_byte = *frame_data++;
    saved_data_count = data_count;
    line_count = -line_count;
    data_count = line_count;
    line_count = CS032_LBXIMG_DrawHeight;
    goto decode_run_loop;

decode_pre1:
    line_count = CS032_LBXIMG_DrawHeight;
decode_start_sequence:
    data_count = frame_data[1];
decode_do_sequence:
    line_count -= data_count;
    screen_pos += (data_count * SCREEN_WIDTH);
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
decode_loop_height:
    line_count--;
    if(line_count < 0) { goto decode_end_sequence; }
    data_byte = *frame_data++;
    if(data_byte >= 224) { goto decode_run; }
decode_put_pixel:
    *screen_pos = data_byte;
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto decode_loop_height; }
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;

decode_run:
    data_byte = ((data_byte & 31) + 1);
    saved_data_count = data_count;
    data_count = data_byte;
    data_byte = *frame_data++;
    line_count++;
decode_run_loop:
    line_count--;
    if(line_count < 0) { goto decode_run_clipped; }
    *screen_pos = data_byte;
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto decode_run_loop; }
    data_count = saved_data_count;
    data_count--;
    if(--data_count != 0) { goto decode_loop_height; }
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;  /* asm: a second copy of the next-column code */

decode_run_clipped:
    data_count = saved_data_count;
    data_count -= 2;
decode_end_sequence:
    frame_data += data_count;
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;
}

// WZD s032p02
/*
    Maps the next pages of the picture: three on from CS032_LBXIMG_EMM_LogPage, and moves the data offset back by 0C000h.
    OGBUG: adds one more to CS032_LBXIMG_EMM_LogPage after mapping, so a second call maps one page too far (L + 7, not L + 6).
*/
static void Clipped_Map_Next_EMM_Frame(uint16_t * frame_data_offset)
{
    CS032_LBXIMG_EMM_LogPage += 3;
    Fast_Map_EMM_Frame(CS032_LBXIMG_EMM_LogPage, Picture_EMM_Handle(CS032_LBXIMG_EMM_Handle));
    *frame_data_offset -= 0xC000;
    CS032_LBXIMG_EMM_LogPage++;
}

// WZD s032p03
/*
    The remap decoder for an EMS picture: Clipped_Draw_Animated_Sprite()'s decoding, with every byte >= 0E8h drawn as glass_remap_colors[(byte - 0E8h) * 256 + the pixel
    under it], as Draw_Glassed_Animated_Sprite() does. The frame data starts at EMS_PFBA + frame_data_offset, which Clipped_Draw_EMM_Animated_Sprite() has mapped; unlike it, this maps no further pages.
*/
static void Clipped_Draw_Glassed_EMM_Animated_Sprite(int16_t x1, int16_t y1, int16_t width, int16_t height, int16_t skip_x, int16_t skip_y, uint16_t frame_data_offset)
{
    uint8_t * screen_start = 0;
    uint8_t * screen_pos = 0;
    uint8_t packet_op = 0;
    uint8_t data_byte = 0;
    int16_t packet_byte_count = 0;
    int16_t line_count = 0;
    uint16_t data_count = 0;
    uint16_t saved_data_count = 0;
    uint8_t * remap_palette = 0;
    SAMB_ptr frame_data = 0;

    /* DOMSDOS  the start column's plane: VGA_WriteMapMasks6[x1 & 3], with its read-map number (x1 & 3) in the high nibble */
    screen_pos = current_video_page + ((y1 * SCREEN_WIDTH) + x1);

    frame_data = (EMS_PFBA + frame_data_offset);  /* the frame data offset comes in from Clipped_Draw_EMM_Animated_Sprite() */

    CS032_LBXIMG_TrimTop = skip_y;
    CS032_LBXIMG_DrawWidth = width;
    CS032_LBXIMG_DrawHeight = height;

    data_count = skip_x;
    if(data_count != 0)
    {
        do
        {
            packet_op = *frame_data++;
            packet_byte_count = *frame_data++;
            if(packet_op == 0xFF) { frame_data--; }
            else { frame_data += (((packet_op << 8) | packet_byte_count) & 0x7FFF); }
        } while(--data_count != 0);
    }

loop_lines:
    screen_start = screen_pos;
    /* DOMSDOS  out 3CEh, 4 / out 3CFh, ah >> 4 -- read from this column's plane; out 3C4h, 2 / out 3C5h, ah & 0Fh -- write to it */
    /* DOMSDOS  cmp si, 0FC00h / jb -- normalize the far pointer near the end of its segment */
    /* OGBUG: mov ds, cx / add cx, 0FC0h / mov cx, ds loads DS from CX and leaves CX as it was; the intended mov cx, ds / add cx, 0FC0h / mov ds, cx has its operands reversed */
    /* DOMSDOS  out 3C5h, ah -- write to this column's plane */
    data_byte = *frame_data++;
    if(data_byte == 0xFF) { goto next_column; }
    packet_op = data_byte;
    packet_byte_count = (int16_t)((packet_op << 8) | *frame_data++);
    if(packet_op >= 0x80) { goto decode_packet; }

    /* copy packet: each sequence is a skip, a count, and count pixels */
    line_count = CS032_LBXIMG_TrimTop;
copy_consume_skip_y:
    if(line_count == 0) { goto copy_sequence_pre1; }
    data_count = frame_data[1];
    line_count -= data_count;
    if(line_count <= 0) { goto copy_sequence_pre2; }
    data_count = *frame_data++;
    line_count -= data_count;
    if(line_count < 0) { goto copy_sequence_pre3; }
    frame_data++;
    frame_data += data_count;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
    if(packet_byte_count != 0) { goto copy_consume_skip_y; }
    goto next_column;

copy_sequence_pre1:
    line_count = CS032_LBXIMG_DrawHeight;
copy_sequence_start:
    data_count = frame_data[1];
copy_sequence_start_loop:
    line_count -= data_count;
    screen_pos += (data_count * SCREEN_WIDTH);
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
copy_loop_height:
    line_count--;
    if(line_count < 0) { goto copy_end_loop_height; }
    data_byte = *frame_data++;
    if(data_byte >= 232) { *screen_pos = glass_remap_colors[((data_byte - 232) * 256) + *screen_pos]; }
    else { *screen_pos = data_byte; }
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto copy_loop_height; }
    if(packet_byte_count >= 1) { goto copy_sequence_start; }

next_column:
    screen_pos = screen_start;
    CS032_LBXIMG_DrawWidth--;
    if(CS032_LBXIMG_DrawWidth == 0) { return; }
    screen_pos++;
    goto loop_lines;

copy_end_loop_height:
    frame_data += data_count;
    if(packet_byte_count >= 1) { goto copy_sequence_start; }
    goto next_column;

copy_sequence_pre2:
    line_count = -line_count;
    data_count = line_count;
    line_count = CS032_LBXIMG_DrawHeight;
    goto copy_sequence_start_loop;

copy_sequence_pre3:
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
    frame_data += line_count;
    frame_data += data_count;
    line_count = -line_count;
    data_count = line_count;
    line_count = CS032_LBXIMG_DrawHeight;
    goto copy_loop_height;

    /* decode packet: as copy, but a byte >= 224 is a run of ((byte & 31) + 1) copies of the next byte */
decode_packet:
    packet_byte_count &= 0x7FFF;
    line_count = CS032_LBXIMG_TrimTop;
decode_check_skip_y:
    if(line_count == 0) { goto decode_pre1; }
    data_count = frame_data[1];
    line_count -= data_count;
    if(line_count < 0) { goto decode_pre2; }
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
decode_loop_sequence:
    data_byte = *frame_data++;
    if(data_byte >= 224) { goto decode_skip_run; }
    line_count--;
    if(line_count < 0) { goto decode_skip_ends_on_pixel; }
    if(--data_count != 0) { goto decode_loop_sequence; }
    if(packet_byte_count >= 1) { goto decode_check_skip_y; }
    goto next_column;

decode_skip_ends_on_pixel:
    data_count += line_count;
    line_count = CS032_LBXIMG_DrawHeight;
    line_count--;
    data_count++;
    goto decode_put_pixel;

decode_skip_run:
    data_byte = ((data_byte & 31) + 1);
    frame_data++;
    line_count -= data_byte;
    if(line_count < 0) { goto decode_skip_ends_in_run; }
    data_count--;
    if(--data_count != 0) { goto decode_loop_sequence; }
    if(packet_byte_count >= 1) { goto decode_check_skip_y; }
    goto next_column;

decode_pre2:
    line_count = -line_count;
    data_count = line_count;
    line_count = CS032_LBXIMG_DrawHeight;
    goto decode_do_sequence;

decode_skip_ends_in_run:
    frame_data--;
    data_byte = *frame_data++;
    saved_data_count = data_count;
    line_count = -line_count;
    data_count = line_count;
    line_count = CS032_LBXIMG_DrawHeight;
    goto decode_run_check;

decode_pre1:
    line_count = CS032_LBXIMG_DrawHeight;
decode_start_sequence:
    data_count = frame_data[1];
decode_do_sequence:
    line_count -= data_count;
    screen_pos += (data_count * SCREEN_WIDTH);
    data_count = *frame_data++;
    frame_data++;
    packet_byte_count -= 2;
    packet_byte_count -= data_count;
decode_loop_height:
    line_count--;
    if(line_count < 0) { goto decode_end_sequence; }
    data_byte = *frame_data++;
    if(data_byte >= 224) { goto decode_run; }
decode_put_pixel:
    if(data_byte >= 232) { *screen_pos = glass_remap_colors[((data_byte - 232) * 256) + *screen_pos]; }  /* OGBUG: dead code -- every way here has already sent a byte >= 224 to a run, so a single glass pixel is never drawn here */
    else { *screen_pos = data_byte; }
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto decode_loop_height; }
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;

decode_run:
    data_byte = ((data_byte & 31) + 1);
    saved_data_count = data_count;
    data_count = data_byte;
    data_byte = *frame_data++;
    line_count++;
decode_run_check:
    if(data_byte >= 232) { goto decode_remap_run; }
decode_run_loop:
    line_count--;
    if(line_count < 0) { goto decode_run_clipped; }
    *screen_pos = data_byte;
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto decode_run_loop; }
decode_run_done:
    data_count = saved_data_count;
    data_count--;
    if(--data_count != 0) { goto decode_loop_height; }
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;  /* asm: a second copy of the next-column code */

decode_run_clipped:
    data_count = saved_data_count;
    data_count -= 2;
decode_end_sequence:
    frame_data += data_count;
    if(packet_byte_count >= 1) { goto decode_start_sequence; }
    goto next_column;

decode_remap_run:
    remap_palette = (glass_remap_colors + ((data_byte - 232) * 256));
decode_remap_run_loop:
    line_count--;
    if(line_count < 0) { goto decode_run_clipped; }
    *screen_pos = remap_palette[*screen_pos];
    screen_pos += SCREEN_WIDTH;
    if(--data_count != 0) { goto decode_remap_run_loop; }
    goto decode_run_done;
}


/*
    WIZARDS.EXE  seg033

    ? MoO2: Module: bitmap
*/

// WZD s033p01
/*
    copy width and height
    set type, count, loop
    ? frame index is 
*/
// ? MoO2: Create_Multi_Frame_Bitmap_Header() ?
void Create_Multi_Frame_Blank_Bitmap(SAMB_ptr src_pict_seg, SAMB_ptr dst_pict_seg, int16_t frame_idx)
{
    int16_t src_width;
    int16_t src_height;
    int16_t dst_width;
    int16_t dst_height;
    int16_t dst_current;
    int16_t dst_count;
    int16_t dst_loop;
    int16_t length;
    int16_t word_length;
    uint16_t * word_ptr;

    src_width = GET_2B_OFS(src_pict_seg, 0);
    src_height = GET_2B_OFS(src_pict_seg, 2);

    /*
        animation_header
            width, height, current, count, loop, ehn, elpn, elpo, pal_hdr_ofst
    */
    dst_width = src_width;
    dst_height = src_height;
    dst_current = 0xDE0A;  // ?!? CurrentFrame = enum ? e_FLIC_Decoded
    dst_count = frame_idx;
    dst_loop = 0;
    // DNE dst ehn
    // DNE dst elpn
    // DNE dst elpo
    // DNE dst pal_hdr_ofst

    SET_2B_OFS(dst_pict_seg, 0, dst_width);
    SET_2B_OFS(dst_pict_seg, 2, dst_height);
    SET_2B_OFS(dst_pict_seg, 4, dst_current);
    SET_2B_OFS(dst_pict_seg, 6, dst_count);
    SET_2B_OFS(dst_pict_seg, 8, dst_loop);
    // SET_2B_OFS(dst_pict_seg, 10, 0);
    // SET_2B_OFS(dst_pict_seg, 12, 0);
    // SET_2B_OFS(dst_pict_seg, 14, 0);

    length = src_width * src_height;
    word_length = ((length + 1) / 2);
    word_ptr = (uint16_t *)(dst_pict_seg + SZ_FLIC_HDR);

    while(word_length)
    {
        *word_ptr++ = 0;
        word_length--;
    }

}


// WZD s033p02
void Add_Picture_To_Bitmap(byte_ptr source_picture, byte_ptr destination_bitmap)
{
    int16_t width;
    int16_t height;
    byte_ptr src;
    byte_ptr dst;
    byte_ptr dst_pos;
    byte packet_op;
    byte packet_byte_count;
    byte sequence_byte_count;
    byte delta_byte_count;
    byte data_byte;
    byte itr_op_repeat;
    byte_ptr dst_base;
    byte_ptr dst_curr;
    uint16_t dst_diff;
    int16_t dst_w;
    int16_t dst_h;
    int16_t dst_x;
    int16_t dst_y;

    width = FLIC_GET_WIDTH(destination_bitmap);
    height = FLIC_GET_HEIGHT(destination_bitmap);

    src = source_picture;
    dst = (destination_bitmap + SZ_FLIC_HDR);
    dst_pos = (destination_bitmap + SZ_FLIC_HDR);

    dst_base = dst;
    dst_curr = dst;
    dst_diff = (uint16_t)(dst_curr - dst_base);
    dst_w = width;
    dst_h = height;
    // ? x = diff / height ?
    dst_x = dst_diff / dst_h;
    // ? diff - (x * height) ?
    dst_y = dst_diff - (dst_x * dst_h);

    while(width--)
    {
        dst = dst_pos;
        dst_pos += height;
        packet_op = *src++;
        if(packet_op == 0xFF)
        {
            dst += height;
            continue;
        }
        packet_byte_count = *src++;
        if(packet_op == 0x80)  /* Type: decode */
        {
            do {
                sequence_byte_count = *src++;
                delta_byte_count = *src++;
                dst += delta_byte_count;
                packet_byte_count -= sequence_byte_count + 2;
                while(sequence_byte_count--)
                {
                    data_byte = *src++;
                    if(data_byte >= 224)  /* op: repeat */
                    {
                        itr_op_repeat = (data_byte - 224) + 1;
                        sequence_byte_count--;
                        data_byte = *src++;
                        while(itr_op_repeat--)
                        {
                            *dst = data_byte;
                            dst++;
                        }
                    }
                    else  /* op: copy */
                    {
                        *dst = data_byte;
                        dst++;
                    }
                }
            } while(packet_byte_count >= 1);
        }
        if(packet_op == 0x00)  /* Type: copy */
        {
            do {
                sequence_byte_count = *src++;
                delta_byte_count = *src++;
                dst += delta_byte_count;
                packet_byte_count -= sequence_byte_count + 2;
                while(sequence_byte_count--)
                {
                    *dst = *src;
                    src++;
                    dst++;
                }
            } while(packet_byte_count >= 1);
        }
    }

}


// WZD seg033
static uint16_t add_bitmap_emm_image_width = 0;
static uint16_t add_bitmap_emm_logical_page = 0;
static uint16_t add_bitmap_emm_handle = 0;

static void Map_Next_EMM_Frame_2(uint16_t * frame_data_offset);

// WZD s033p03
/*
    Add_Picture_To_Bitmap() for a picture held in EMS: maps the picture's pages, finds frame frame_index (as Clipped_Draw_EMM_Animated_Sprite() does) and decodes it column by column
    into destination_bitmap (16-byte header, then each column of FLIC_GET_HEIGHT(destination_bitmap) bytes), mapping the next pages whenever a column starts past 0C000h.
*/
void Add_EMM_Picture_To_Bitmap(SAMB_ptr source_picture, int16_t frame_index, SAMB_ptr destination_bitmap)
{
    uint16_t emm_handle_number = 0;
    uint16_t logical_page = 0;
    uint16_t header_offset = 0;
    uint16_t frame_data_offset = 0;
    uint16_t destination_offset = 0;
    uint16_t column_start = 0;
    uint32_t frame_offset = 0;
    uint16_t packet_byte_count = 0;
    uint8_t packet_op = 0;
    uint16_t data_count = 0;
    uint16_t repeat_count = 0;
    uint8_t data_byte = 0;

    add_bitmap_emm_image_width = FLIC_GET_WIDTH(source_picture);
    emm_handle_number = GET_1B_OFS(source_picture, FLIC_HDR_POS_EMM_HANDLE_NUMBER);
    logical_page = GET_1B_OFS(source_picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER);
    header_offset = GET_2B_OFS(source_picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET);
    Fast_Map_EMM_Frame(logical_page, Picture_EMM_Handle(emm_handle_number));

    frame_offset = GET_4B_OFS(EMS_PFBA, (header_offset + (frame_index * 4) + 18));
    frame_offset++;
    logical_page = (uint16_t)((frame_offset >> 14) + GET_1B_OFS(source_picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER));
    frame_data_offset = (uint16_t)((frame_offset & 0x3FFF) + GET_2B_OFS(source_picture, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET));
    if(frame_data_offset >= 0xC000)
    {
        frame_data_offset &= 0x3FFF;
        logical_page += 3;
    }
    add_bitmap_emm_logical_page = logical_page;

    emm_handle_number = GET_1B_OFS(source_picture, FLIC_HDR_POS_EMM_HANDLE_NUMBER);
    add_bitmap_emm_handle = emm_handle_number;
    Fast_Map_EMM_Frame(logical_page, Picture_EMM_Handle(emm_handle_number));

    destination_offset = SZ_FLIC_HDR;

    do
    {
        column_start = destination_offset;

        if(frame_data_offset >= 0xC000) { Map_Next_EMM_Frame_2(&frame_data_offset); }

        packet_op = EMS_PFBA[frame_data_offset++];

        if(packet_op != 0xFF)
        {
            packet_byte_count = (uint16_t)((packet_op << 8) | EMS_PFBA[frame_data_offset++]);

            if((packet_op & 0x80) == 0)  /* copy */
            {
                do
                {
                    destination_offset += EMS_PFBA[(frame_data_offset + 1)];
                    data_count = EMS_PFBA[frame_data_offset++];
                    frame_data_offset++;
                    packet_byte_count -= (data_count + 2);
                    while(data_count--) { destination_bitmap[destination_offset++] = EMS_PFBA[frame_data_offset++]; }  /* asm: rep movsb */
                } while((int16_t)(packet_byte_count - 1) >= 0);
            }
            else  /* decode */
            {
                packet_byte_count &= 0x7FFF;
                do
                {
                    destination_offset += EMS_PFBA[(frame_data_offset + 1)];
                    data_count = EMS_PFBA[frame_data_offset++];
                    frame_data_offset++;
                    packet_byte_count -= (data_count + 2);
                    do
                    {
                        data_byte = EMS_PFBA[frame_data_offset++];
                        if(data_byte < 0xE0)
                        {
                            destination_bitmap[destination_offset++] = data_byte;
                        }
                        else
                        {
                            repeat_count = ((data_byte & 0x1F) + 1);
                            data_byte = EMS_PFBA[frame_data_offset++];
                            while(repeat_count--) { destination_bitmap[destination_offset++] = data_byte; }  /* asm: rep stosb */
                            data_count--;
                        }
                    } while(--data_count != 0);
                } while((int16_t)(packet_byte_count - 1) >= 0);
            }
        }

        destination_offset = (uint16_t)(column_start + FLIC_GET_HEIGHT(destination_bitmap));

    } while(--add_bitmap_emm_image_width != 0);

}

// WZD s033p04
/*
    Clipped_Map_Next_EMM_Frame() for Add_EMM_Picture_To_Bitmap(): maps three pages on, moves the data offset back by 0C000h, then adds one more to the logical page
    (the same OGBUG: a second call maps one page too far).
    OGBUG: pushes DX as the handle; DX holds the previous column's packet byte count by then (the handle only on the first column), not add_bitmap_emm_handle.
    ReMoM has only the one EMS picture handle, so it maps add_bitmap_emm_handle.
*/
static void Map_Next_EMM_Frame_2(uint16_t * frame_data_offset)
{
    add_bitmap_emm_logical_page += 3;
    /* HACK */ Fast_Map_EMM_Frame(add_bitmap_emm_logical_page, Picture_EMM_Handle(add_bitmap_emm_handle));
    *frame_data_offset -= 0xC000;
    add_bitmap_emm_logical_page++;
}


// WZD seg033:024D
int16_t CS_height;
int16_t CS_width;
int16_t CS_skip_add;

// WZD s033p05
/*
    ¿ vs. Draw() ?  AKA Draw() ...just assumes animation frames?
*/
void Draw_Bitmap_Sprite_ASM(int16_t x_start, int16_t y_start, int16_t ofst, byte_ptr pict_seg, int16_t width, int16_t height, int16_t skip_x)
{
    byte_ptr screen_start;
    byte_ptr screen_pos;
    byte_ptr data;
    uint8_t data_byte;
    int16_t itr_width;
    int16_t itr_height;

    screen_start = current_video_page + (y_start * SCREEN_WIDTH) + x_start;
    data = pict_seg + ofst;
    screen_pos = screen_start;
    itr_width = width;

    if(FLIC_GET_LOOP_FRAME(pict_seg) != 0)
    {
        Draw_Glassed_Bitmap_Sprite_ASM(x_start, y_start, ofst, pict_seg, width, height, skip_x);
    }
    else
    {
        while(itr_width)
        {
            screen_pos = screen_start++;
            itr_height = height;
            while(itr_height)
            {
                data_byte = *data++;
                if(data_byte != ST_TRANSPARENT) { *screen_pos = data_byte; }
                screen_pos += SCREEN_WIDTH;  // add screen line stride - same column, one row down

                itr_height--;
            }
            data += skip_x;

            itr_width--;
        }
    }

}


// WZD s033p06
void Draw_Glassed_Bitmap_Sprite_ASM(int16_t x_start, int16_t y_start, int16_t ofst, byte_ptr pict_seg, int16_t width, int16_t height, int16_t skip_x)
{
    byte_ptr screen_start;
    byte_ptr screen_pos;
    byte_ptr data;
    uint8_t data_byte;
    uint8_t remap_block;
    uint8_t remap_block_index;
    uint8_t remap_color;
    int16_t itr_width;
    int16_t itr_height;

    screen_start = current_video_page + (y_start * SCREEN_WIDTH) + x_start;

    data = pict_seg + ofst;
    screen_pos = screen_start;
    itr_width = width;

    while(itr_width)
    {
        screen_pos = screen_start++;
        itr_height = height;
        while(itr_height)
        {
            data_byte = *data++;

            if(data_byte != ST_TRANSPARENT)  /* skip */
            {
                if(data_byte >= 232)
                {
                    remap_block = data_byte - 232;  /* which 256-byte block of glass_remap_colors */
                    remap_block_index = *screen_pos;  // MoO2: "screen_data"
                    remap_color = *(glass_remap_colors + (remap_block * (16 * 16)) + remap_block_index);
                    *screen_pos = remap_color;
                }
                else
                {
                    *screen_pos = data_byte;
                }
            }
            screen_pos += SCREEN_WIDTH;  // add screen line stride - same column, one row down
            itr_height--;
        }
        data += skip_x;
        itr_width--;
    }

}

// WZD s033p07
// 1oom  gfxaux.c  static void gfx_aux_overlay_do_normal(uint8_t *dest, const uint8_t *src, int w, int h, int destskipw, int srcskipw)
/*
doesn't copy transparent pixels
Mask_Bitmap_Pixels() vs. Mask_Bitmap_Pixels_Inverse()
...inverse only copies transparent pixels
*/
void Mask_Bitmap_Pixels(byte_ptr dst, byte_ptr src, int16_t dst_skip_y, int16_t src_skip_y, int16_t width, int16_t height)
{
    int16_t itr_height;
    uint8_t pixel;

    CS_height = height;
    CS_width = width;

    while(CS_width)
    {
        itr_height = CS_height;
        while(itr_height)
        {
            pixel = *src++;
            dst++;
            if(pixel != ST_TRANSPARENT)
            {
                dst--;
                *dst++ = pixel;
            }
            itr_height--;
        }
        dst += dst_skip_y;
        src += src_skip_y;
        CS_width--;
    }

}


// WZD s033p08
void Flip_Bitmap(SAMB_ptr pict_seg)
{
    int16_t w;
    int16_t h;
    uint8_t * p;
    int16_t y;
    int16_t x;
    uint8_t t;
    w = FLIC_GET_WIDTH(pict_seg);
    h = FLIC_GET_HEIGHT(pict_seg);
    p = (pict_seg + SZ_FLIC_HDR);
    for(y = 0; y < h; ++y) {
        for(x = 0; x < (w / 2); ++x) {
            t = p[x];
            p[x] = p[w - 1 - x];
            p[w - 1 - x] = t;
        }
        p += w;
    }
}

// WZD s033p09
void Replace_Color(SAMB_ptr pict_seg, uint8_t color_to_replace, uint8_t replacement_color)
{
    int16_t width;
    int16_t height;
    int16_t pict_size;
    uint8_t * src;
    uint8_t * dst;
    uint8_t pixel;

    width = FLIC_GET_WIDTH(pict_seg);
    height = FLIC_GET_HEIGHT(pict_seg);

    pict_size = width * height;

    src = pict_seg + SZ_FLIC_HDR;
    dst = pict_seg + SZ_FLIC_HDR;

    while(pict_size--)
    {
        pixel = *src++;
        dst++;
        if(pixel == color_to_replace)
        {
            dst--;
            *dst++ = replacement_color;
        }
    }

}


// WZD s033p10
/*
    OGBUG: dead code -- no caller
    For each color the picture uses, its intensity: red + green + (blue / 2), from current_palette (6-bit VGA values, so it fits in a byte).
    intensities[256]: 255 for a color the picture does not use; color 0 (transparent) is never marked.
    The pixels are read as width x height raw bytes after the header, as Replace_Color() does: no frame decoding.
*/
void Get_Bitmap_Color_Values(SAMB_ptr pict_seg, uint8_t * intensities)
{
    uint16_t pixel_count = 0;
    uint8_t * src = NULL;
    uint8_t * palette = NULL;
    uint8_t pixel = 0;
    int16_t itr = 0;

    for(itr = 0; itr < 256; itr++) { intensities[itr] = 255; }  /* asm: mov al, 0FFh / mov cx, 100h / rep stosb */

    pixel_count = (uint16_t)(FLIC_GET_WIDTH(pict_seg) * FLIC_GET_HEIGHT(pict_seg));  /* asm: mul -- the low word, unsigned */
    src = pict_seg + SZ_FLIC_HDR;  /* asm: mov si, 10h */
    while(pixel_count--)
    {
        pixel = *src++;
        if(pixel != 0) { intensities[pixel] = 0; }
    }

    palette = current_palette;
    for(itr = 0; itr < 256; itr++)
    {
        if(intensities[itr] != 255) { intensities[itr] = (uint8_t)(palette[0] + palette[1] + (palette[2] >> 1)); }  /* asm: lodsb / mov ah, al / lodsb / add ah, al / lodsb / shr al, 1 / add ah, al */
        palette += 3;
    }
}


// WZD s033p11
/*
    The inverse of Mask_Bitmap_Pixels(): copies only the transparent pixels of src, so every pixel of dst under a transparent pixel of src becomes transparent and the rest of
    dst is left as it is. Column by column, height pixels each, then dst_skip_y and src_skip_y to the next column.
*/
void Mask_Bitmap_Pixels_Inverse(byte_ptr dst, byte_ptr src, int16_t dst_skip_y, int16_t src_skip_y, int16_t width, int16_t height)
{
    int16_t itr_height = 0;
    uint8_t pixel = 0;
    CS_height = height;
    CS_width = width;
    do
    {
        itr_height = CS_height;
        do
        {
            pixel = *src++;
            dst++;
            if(pixel == ST_TRANSPARENT)
            {
                dst--;
                *dst++ = pixel;
            }
        } while(--itr_height != 0);
        dst += dst_skip_y;
        src += src_skip_y;
    } while(--CS_width != 0);
}


// WZD s033p12
void Clear_Memory2(byte_ptr dst, int16_t n)
{
    byte_ptr rvr_dst;
    rvr_dst = dst;
    while(n != 0)
    {
        *rvr_dst++ = 0;
        n--;
    }
}


// WZD seg033:056B
int16_t CS_Horz_Remainder;
int16_t CS_Horz_Ratio;
int16_t CS_Orig_Height;

// WZD s033p13
void Reduce_Bitmap(SAMB_ptr bitmap, int16_t scale_x, int16_t scale_y)
{
    int16_t Vert_Ratio;
    int16_t Vert_Remainder;
    uint8_t * src_sgmt;
    uint16_t src_ofst;
    byte_ptr src;
    uint8_t * dst_sgmt;
    uint16_t dst_ofst;
    byte_ptr dst;
    int16_t itr_height;
    uint16_t src_ofst_start;

    src_sgmt = (uint8_t *)bitmap;
    dst_sgmt = (uint8_t *)bitmap;
    FLIC_SET_WIDTH(bitmap, ((FLIC_GET_WIDTH(bitmap) * scale_x) / 100));
    CS_Horz_Ratio = (25600 / scale_x);
    CS_Orig_Height = FLIC_GET_HEIGHT(bitmap);
    FLIC_SET_HEIGHT(bitmap, ((FLIC_GET_HEIGHT(bitmap) * scale_y) / 100));
    Vert_Ratio = (25600 / scale_y);
    src_ofst = sizeof(struct s_FLIC_HDR);
    dst_ofst = sizeof(struct s_FLIC_HDR);
    CS_width =  FLIC_GET_WIDTH(bitmap);
    CS_Horz_Remainder = 0;
    dst = (dst_sgmt + dst_ofst);
    src = (src_sgmt + src_ofst);

    while(CS_width)
    {
        src_ofst_start = src_ofst;
        itr_height = FLIC_GET_HEIGHT(bitmap);
        Vert_Remainder = 0;
        while(itr_height)
        {
            *dst++ = *src++;

            src--;
            Vert_Remainder += Vert_Ratio;
            src += (Vert_Remainder >> 8);
            Vert_Remainder &= 0x00FF;
            itr_height--;
        }
        src_ofst = src_ofst_start;
        src_ofst += (CS_Orig_Height * ((CS_Horz_Remainder + CS_Horz_Ratio) / 256));
        src = (src_sgmt + src_ofst);
        CS_Horz_Remainder = ((CS_Horz_Remainder + CS_Horz_Ratio) % 256);
        CS_width--;
    }

}


// WZD s033p14
void Enlarge_Bitmap(SAMB_ptr bitmap, int16_t scale_x, int16_t scale_y)
{
    int16_t Vert_Ratio;
    int16_t Vert_Remainder;
    uint8_t * src_sgmt;
    uint16_t src_ofst;
    byte_ptr src;
    uint8_t * dst_sgmt;
    uint16_t dst_ofst;
    byte_ptr dst;
    int16_t itr_height;
    uint16_t src_ofst_start;

    src_sgmt = (uint8_t *)bitmap;
    dst_sgmt = (uint8_t *)bitmap;

    src_ofst = (15 + FLIC_GET_WIDTH(bitmap) * FLIC_GET_HEIGHT(bitmap));

    FLIC_SET_WIDTH(bitmap, ((FLIC_GET_WIDTH(bitmap) * scale_x) / 100));

    CS_Horz_Ratio = (25600 / scale_x);

    CS_Orig_Height = FLIC_GET_HEIGHT(bitmap);

    FLIC_SET_HEIGHT(bitmap, ((FLIC_GET_HEIGHT(bitmap) * scale_y) / 100));

    Vert_Ratio = (25600 / scale_y);

    dst_ofst = (15 + FLIC_GET_WIDTH(bitmap) * FLIC_GET_HEIGHT(bitmap));

    CS_width =  FLIC_GET_WIDTH(bitmap);

    CS_Horz_Remainder = 0;

    dst = (dst_sgmt + dst_ofst);
    src = (src_sgmt + src_ofst);

    while(CS_width)
    {
        src_ofst_start = src_ofst;
        itr_height = FLIC_GET_WIDTH(bitmap);
        Vert_Remainder = 0;
        while(itr_height)
        {
            *dst++ = *src++;
            dst--;
            dst--;
            src--;
            Vert_Remainder += Vert_Ratio;
            src -= (Vert_Remainder >> 8);
            itr_height--;
        }
        src_ofst = src_ofst_start;
        if((CS_Horz_Remainder + CS_Horz_Ratio) >= 256) { src_ofst -= CS_Orig_Height; }
        src = (src_sgmt + src_ofst);

        CS_Horz_Remainder = ((CS_Horz_Remainder + CS_Horz_Ratio) % 256);

        CS_width--;
    }

}



// WZD seg033:06E3
static uint16_t m_vanish_bitmap_dither_seed = 0;
uint8_t m_dither_threshold_matrix[] = {42,68,35,1,70,25,79,59,63,65,6,46,82,28,62,92,96,43,28,37,92,5,3,54,93,83,22,17,19,96,48,27,72,39,70,13,68,100,36,95,4,12,23,34,74,65,42,12,54,69,48,45,63,58,38,60,24,42,30,79,17,36,91,43,89,7,41,43,65,49,47,6,91,30,71,51,7,2,94,49,30,24,85,55,57,41,67,77,32,9,45,40,27,24,38,39,19,83,30,42,34,16,40,59,5,31,78,7,74,87,22,46,25,73,71,30,78,74,98,13,87,91,62,37,56,68,56,75,32,53,51,51,42,25,67,31,8,92,8,38,58,88,54,84,46,10,10,59,22,89,23,47,7,31,14,69,1,92,63,56,11,60,25,38,49,84,96,42,3,51,92,37,75,21,97,22,49,100,69,85,82,35,54,100,19,39,1,89,28,68,29,94,49,84,8,22,11,18,14,15,10,17,36,52,1,50,20,57,99,4,25,9,45,10,90,3,96,86,94,44,24,88,15,4,49,1,59,19,81,97,99,82,90,99,10,58,73,23,39,93,39,80,91,58,59,92,16,89,57,12,3,35,73,56,29,47};

// WZD s033p15
/*
'Spell Of Mastery' does 'dematerialize'
¿ 'Cityscape' does 'materialize' for 'create building' and 'dematerialize' for 'destroy building' ?
*/
/*
XREF:
    Cast_Plane_Shift()
    Combat_Unit_Teleport()
    Combat_Unit_Tunnel()
    Combat_Unit_Summon_Animation()
    Dispel_Global_Enchantment()
    Draw_Mastery_Loose_Flic()
    Draw_Cityscape_Buildings()
    Draw_Map_Nodes()
*/
void Vanish_Bitmap(SAMB_ptr bitmap, int16_t percent)
{
    uint16_t offset = 0;
    uint8_t  dither_idx = 0;
    uint16_t height = 0;
    m_vanish_bitmap_dither_seed = Vanish_Random(1000);  // MoO2 just uses Random()
    CS_width  = FLIC_GET_WIDTH(bitmap);
    offset = SZ_FLIC_HDR;
    do {
        m_vanish_bitmap_dither_seed = Next_Noise_Seed(m_vanish_bitmap_dither_seed);
        dither_idx = (uint8_t)(m_vanish_bitmap_dither_seed >> 8);
        height = FLIC_GET_HEIGHT(bitmap);
        do {
            if(m_dither_threshold_matrix[dither_idx] > percent) { bitmap[offset] = ST_TRANSPARENT; }
            offset++;
            dither_idx++;
        } while(--height != 0);
    } while(--CS_width != 0);
}


// WZD s033p16
void Gray_Scale_Bitmap(SAMB_ptr bitmap, int16_t color_index)
{
    uint8_t * src_sgmt = NULL;
    uint16_t src_ofst = 0;
    uint8_t * dst_sgmt = NULL;
    uint16_t dst_ofst = 0;
    int16_t itr = 0;
    uint8_t red = 0;
    uint8_t green = 0;
    uint8_t blue = 0;
    int16_t value = 0;
    int16_t width = 0;
    int16_t height = 0;
    uint16_t pict_size = 0;
    uint8_t data = 0;
    uint8_t intensity_value = 0;
    src_sgmt = current_palette;
    src_ofst = 0;
    dst_sgmt = (uint8_t *)palette_intensity_remap_table;
    dst_ofst = 0;
    itr = 256;
    while(itr--)
    {
        value = 0;
        red = *(src_sgmt + src_ofst++);
        value += red;
        value += red / 2;
        green = *(src_sgmt + src_ofst++);
        value += green;
        value += green / 2;
        blue = *(src_sgmt + src_ofst++);
        value += blue;
        value = value >> 4;
        value += color_index;
        *(dst_sgmt + dst_ofst++) = (uint8_t)value;
    }
    src_sgmt = (uint8_t *)palette_intensity_remap_table;
    dst_sgmt = (uint8_t *)bitmap;
    width = FLIC_GET_WIDTH(bitmap);
    height = FLIC_GET_HEIGHT(bitmap);
    pict_size = (uint16_t)(width * height);
    if(pict_size == 0) { return; }
    src_ofst = SZ_FLIC_HDR;
    dst_ofst = SZ_FLIC_HDR;
    while(pict_size--)
    {
        data = *(dst_sgmt + src_ofst);
        if(data != ST_TRANSPARENT)
        {
            intensity_value = *(src_sgmt + data);
            *(dst_sgmt + dst_ofst++) = intensity_value;
            src_ofst++;
        }
        else
        {
            src_ofst++;
            dst_ofst++;
        }
    }
}

// WZD s033p17
/*
vs. Gray_Scale_Bitmap()
...divides the luminance value by 32, instead of 16, creating a shorter, more compressed intensity range
*/
void Inverse_Gray_Scale_Bitmap(byte_ptr bitmap, int16_t color_index)
{
    uint8_t * src_sgmt = NULL;
    uint16_t src_ofst = 0;
    uint8_t * dst_sgmt = NULL;
    uint16_t dst_ofst = 0;
    int16_t itr = 0;
    uint8_t red = 0;
    uint8_t green = 0;
    uint8_t blue = 0;
    int16_t value = 0;
    int16_t width = 0;
    int16_t height = 0;
    int16_t pict_size = 0;
    uint8_t data = 0;
    uint8_t intensity_value = 0;
    src_sgmt = current_palette;
    src_ofst = 0;
    dst_sgmt = (uint8_t *)palette_intensity_remap_table;
    dst_ofst = 0;
    itr = 256;
    while(itr--)
    {
        value = 0;
        red = *(src_sgmt + src_ofst++);
        value += red;
        value += red / 2;
        green = *(src_sgmt + src_ofst++);
        value += green;
        value += green / 2;
        blue = *(src_sgmt + src_ofst++);
        value += blue;
        value = value >> 5;
        *(dst_sgmt + dst_ofst++) = (uint8_t)(color_index - value);
    }
    src_sgmt = (uint8_t *)palette_intensity_remap_table;
    dst_sgmt = (uint8_t *)bitmap;
    width = FLIC_GET_WIDTH(bitmap);
    height = FLIC_GET_HEIGHT(bitmap);
    pict_size = width * height;
    if(pict_size == 0) { return; }
    src_ofst = SZ_FLIC_HDR;
    dst_ofst = SZ_FLIC_HDR;
    while(pict_size--)
    {
        data = *(dst_sgmt + src_ofst);
        if(data != ST_TRANSPARENT)
        {
            intensity_value = *(src_sgmt + data);
            *(dst_sgmt + dst_ofst++) = intensity_value;
            src_ofst++;
        }
        else
        {
            dst_ofst++;
            src_ofst++;
        }
    }
}


// WZD s033p18
/*
byte identical to Inverse_Gray_Scale_Bitmap()
*/
void Inverse_Gray_Scale_Bitmap2(byte_ptr bitmap, int16_t color_index)
{
    uint8_t * src_sgmt = NULL;
    uint16_t src_ofst = 0;
    uint8_t * dst_sgmt = NULL;
    uint16_t dst_ofst = 0;
    int16_t itr = 0;
    uint8_t red = 0;
    uint8_t green = 0;
    uint8_t blue = 0;
    int16_t value = 0;
    int16_t width = 0;
    int16_t height = 0;
    int16_t pict_size = 0;
    uint8_t data = 0;
    uint8_t intensity_value = 0;
    src_sgmt = current_palette;
    src_ofst = 0;
    dst_sgmt = (uint8_t *)palette_intensity_remap_table;
    dst_ofst = 0;
    itr = 256;
    while(itr--)
    {
        value = 0;
        red = *(src_sgmt + src_ofst++);
        value += red;
        value += red / 2;
        green = *(src_sgmt + src_ofst++);
        value += green;
        value += green / 2;
        blue = *(src_sgmt + src_ofst++);
        value += blue;
        value = value >> 5;
        *(dst_sgmt + dst_ofst++) = (uint8_t)(color_index - value);
    }
    src_sgmt = (uint8_t *)palette_intensity_remap_table;
    dst_sgmt = (uint8_t *)bitmap;
    width = FLIC_GET_WIDTH(bitmap);
    height = FLIC_GET_HEIGHT(bitmap);
    pict_size = width * height;
    if(pict_size == 0) { return; }
    src_ofst = SZ_FLIC_HDR;
    dst_ofst = SZ_FLIC_HDR;
    while(pict_size--)
    {
        data = *(dst_sgmt + src_ofst);
        if(data != ST_TRANSPARENT)
        {
            intensity_value = *(src_sgmt + data);
            *(dst_sgmt + dst_ofst++) = intensity_value;
            src_ofst++;
        }
        else
        {
            dst_ofst++;
            src_ofst++;
        }
    }
}


// WZD 2459:09E3
static uint32_t m_dither_random_seed = 665747UL;  /* 0x0A2893 */

// WZD s033p19
/**
 * Bounded 32-bit secondary shift register generator.
 */
/**
 * 32-bit Custom Multi-State LFSR Column Root Value Sampler.
 * Generates an uncorrelated 10-bit seed using a unified 32-bit tap feedback path.
 */
/*
SEEALSO:  random.c  line 299  int16_t Random(int16_t n)
*/
int16_t Vanish_Random(int16_t n)
{
    int16_t step = 0;
    uint16_t result = 0;
    uint16_t seed_lo = 0;
    uint16_t seed_hi = 0;

    if(n == 0) { n = 1; }

    seed_lo = (uint16_t)(m_dither_random_seed & 65535);
    seed_hi = (uint16_t)((m_dither_random_seed >> 16) & 65535);

    /* OGBUG: dead store -- result collects one feedback bit per step and is never read */
    result = 0;
    step = 9;
    do {
        uint16_t parity_accumulator = seed_lo;
        uint16_t tap_source_lo      = seed_lo;
        uint16_t tap_source_hi      = seed_hi;

        /* Step 1: Track the composite tap sequence across the unified 32-bit field */
        tap_source_lo = (tap_source_lo >> 1) | ((tap_source_hi & 1) << 15);
        tap_source_hi >>= 1;
        parity_accumulator ^= tap_source_lo;

        /* Step 2: Extract intermediate feedback parity elements */
        tap_source_lo = (tap_source_lo >> 1) | ((tap_source_hi & 1) << 15);
        tap_source_hi >>= 1;
        parity_accumulator ^= tap_source_lo;

        /* Step 3: Advance past uniform bit intervals */
        tap_source_lo = (tap_source_lo >> 1) | ((tap_source_hi & 1) << 15);
        tap_source_hi >>= 1;
        tap_source_lo = (tap_source_lo >> 1) | ((tap_source_hi & 1) << 15);
        tap_source_hi >>= 1;
        parity_accumulator ^= tap_source_lo;

        /* Step 4: Isolate trailing tap structures */
        tap_source_lo = (tap_source_lo >> 1) | ((tap_source_hi & 1) << 15);
        tap_source_hi >>= 1;
        tap_source_lo = (tap_source_lo >> 1) | ((tap_source_hi & 1) << 15);
        tap_source_hi >>= 1;
        parity_accumulator ^= tap_source_lo;
        tap_source_hi >>= 1;

        /* Step 5: Evaluate the high-register alignment parity bit shift (xor al, dh) */
        parity_accumulator ^= ((tap_source_hi >> 8) & 255);

        /* Step 6: Inject computed feedback back into the continuous 32-bit right-shift loop */
        {
            uint16_t feedback_bit = parity_accumulator & 1;
            result = (uint16_t)((result << 1) | feedback_bit);
            uint16_t carry_to_low = seed_hi & 1;
            
            seed_hi = (seed_hi >> 1) | (feedback_bit << 15);
            seed_lo = (seed_lo >> 1) | (carry_to_low << 15);
        }
    } while(--step != 0);

    /* Prevent lockup condition if state drops completely to zero */
    if(seed_lo == 0 && seed_hi == 0) { seed_lo = 12478; }

    m_dither_random_seed = ((uint32_t)seed_hi << 16) | seed_lo;

    /* Extract the lower 10 bits and filter using the deterministic sieve */
    {
        uint16_t bounded_seed = seed_lo & 1023;  // DNE in Random()
        while(bounded_seed >= n)
        {
            bounded_seed -= n;
        }
        return bounded_seed;
    }
}
