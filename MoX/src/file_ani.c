/*
    WIZARDS.EXE
        seg025  ASM
        seg030

MoO2
    Module: file_ani

*/

#include "MOX_TYPE.h"

#include "EMS/EMS.h"
#include "file_ani.h"
#include "FLIC_Draw.h"
#include "Fonts.h"  /* glass_remap_colors */
#include "MOX_BASE.h"
#include "MOX_BITS.h"
#include "Video.h"  /* current_video_page */



// WZD dseg:E7DE                                                 BEGIN:  Fonts

// WZD dseg:E7DE
SAMB_ptr file_animation_header;



/*
    WIZARDS.EXE  seg025
*/

// WZD seg025
static uint16_t file_animation_emm_logical_page = 0;
static uint16_t file_animation_emm_handle = 0;
static uint16_t file_animation_width = 0;

static void Map_File_Animation_Frame_ASM(uint16_t * frame_data_offset);


// WZD s025p01
/*
    draws a frame of the file animation from its EMM handle
    finds the frame through the frame offset table in the EMM copy of the animation header
    hands off to Draw_Glassed_File_Animation_Frame_ASM() if the glass flag in the EMM copy of the animation header is set
*/
void Draw_File_Animation_Frame_ASM(int16_t x, int16_t y, SAMB_ptr file_animation, int16_t frame_num)
{
    byte_ptr page_frame = 0;
    byte_ptr screen_start = 0;
    byte_ptr screen_pos = 0;
    uint32_t frame_offset = 0;
    uint16_t header_offset = 0;
    uint16_t frame_data_offset = 0;
    uint16_t logical_page = 0;
    uint16_t packet_byte_count = 0;
    uint16_t sequence_byte_count = 0;
    uint16_t itr_op_repeat = 0;
    uint16_t itr_width = 0;
    uint8_t packet_op = 0;
    uint8_t data_byte = 0;
    uint8_t glass_flag = 0;

    file_animation_width = FLIC_GET_WIDTH(file_animation);

    file_animation_emm_handle = GET_1B_OFS(file_animation, FLIC_HDR_POS_EMM_HANDLE_NUMBER);
    logical_page = GET_1B_OFS(file_animation, FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER);
    header_offset = GET_2B_OFS(file_animation, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET);

    // INT 67h  AX = 4400h / 4401h  BX = logical_page / (logical_page + 1)  DX = file_animation_emm_handle
    Map_EMM_Frame(Platform_EMM_Handle_Address((int16_t)file_animation_emm_handle), logical_page);
    page_frame = Get_EMM_Frame_Seg();

    frame_offset = GET_4B_OFS(page_frame, (header_offset + (frame_num * 4) + 18));
    frame_offset++;
    logical_page = (uint16_t)(frame_offset >> 14);
    frame_data_offset = (uint16_t)(frame_offset & 0x3FFF);
    logical_page += GET_1B_OFS(file_animation, FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER);
    frame_data_offset += GET_2B_OFS(file_animation, FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET);
    if(frame_data_offset >= SZ_EMM_LOGICAL_PAGE)
    {
        frame_data_offset &= 0x3FFF;
        logical_page++;
    }
    file_animation_emm_logical_page = logical_page;

    glass_flag = GET_1B_OFS(page_frame, (header_offset + FLIC_HDR_POS_GLASS_FLAG));

    // INT 67h  AX = 4400h / 4401h  BX = file_animation_emm_logical_page / (file_animation_emm_logical_page + 1)  DX = file_animation_emm_handle
    Map_EMM_Frame(Platform_EMM_Handle_Address((int16_t)file_animation_emm_handle), file_animation_emm_logical_page);
    page_frame = Get_EMM_Frame_Seg();

    if(glass_flag != 0)
    {
        Draw_Glassed_File_Animation_Frame_ASM(x, y, file_animation, frame_data_offset);
        return;
    }

    screen_start = current_video_page + ((y * SCREEN_WIDTH) + x);

    itr_width = file_animation_width;

    do
    {
        screen_pos = screen_start;

        if(frame_data_offset >= 31744)
        {
            Map_File_Animation_Frame_ASM(&frame_data_offset);
            page_frame = Get_EMM_Frame_Seg();
        }

        packet_op = page_frame[frame_data_offset++];

        if(packet_op != 0xFF)
        {
            packet_byte_count = ((packet_op << 8) | page_frame[frame_data_offset++]);

            if((int8_t)packet_op >= 0)  /* Type: copy */
            {
                do
                {
                    screen_pos += (page_frame[(frame_data_offset + 1)] * SCREEN_WIDTH);
                    sequence_byte_count = page_frame[frame_data_offset++];
                    frame_data_offset++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        *screen_pos = page_frame[frame_data_offset++];
                        screen_pos += SCREEN_WIDTH;
                    } while(--sequence_byte_count != 0);
                } while((int16_t)(packet_byte_count - 1) >= 0);
            }
            else  /* Type: decode */
            {
                packet_byte_count &= 0x7FFF;
                do
                {
                    screen_pos += (page_frame[(frame_data_offset + 1)] * SCREEN_WIDTH);
                    sequence_byte_count = page_frame[frame_data_offset++];
                    frame_data_offset++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        data_byte = page_frame[frame_data_offset++];
                        if(data_byte >= 224)  /* op: repeat */
                        {
                            itr_op_repeat = ((data_byte & 0x1F) + 1);
                            data_byte = page_frame[frame_data_offset++];
                            do
                            {
                                *screen_pos = data_byte;
                                screen_pos += SCREEN_WIDTH;
                            } while(--itr_op_repeat != 0);
                            sequence_byte_count--;
                        }
                        else  /* op: copy */
                        {
                            *screen_pos = data_byte;
                            screen_pos += SCREEN_WIDTH;
                        }
                    } while(--sequence_byte_count != 0);
                } while((int16_t)(packet_byte_count - 1) >= 0);
            }
        }

        screen_start++;

    } while(--itr_width != 0);
}


// WZD s025p02
/*
    maps the next logical page of the file animation into physical pages 0 and 1, and moves the frame data offset back by one page
    the asm takes and returns the frame data offset in SI
*/
static void Map_File_Animation_Frame_ASM(uint16_t * frame_data_offset)
{
    file_animation_emm_logical_page++;
    // INT 67h  AX = 4400h  BX = file_animation_emm_logical_page        DX = file_animation_emm_handle
    // INT 67h  AX = 4401h  BX = (file_animation_emm_logical_page + 1)  DX = file_animation_emm_handle
    Map_EMM_Frame(Platform_EMM_Handle_Address((int16_t)file_animation_emm_handle), file_animation_emm_logical_page);
    *frame_data_offset -= SZ_EMM_LOGICAL_PAGE;
}


// WZD s025p03
/*
    draws a frame of the file animation from its EMM handle, using the glass colors
    called from Draw_File_Animation_Frame() with the frame's pages already mapped
    the asm takes the frame data offset in SI
    file_animation is passed, but not used
*/
void Draw_Glassed_File_Animation_Frame_ASM(int16_t x, int16_t y, SAMB_ptr file_animation, uint16_t frame_data_offset)
{
    byte_ptr page_frame = 0;
    byte_ptr screen_start = 0;
    byte_ptr screen_pos = 0;
    uint16_t packet_byte_count = 0;
    uint16_t sequence_byte_count = 0;
    uint16_t itr_op_repeat = 0;
    uint16_t itr_width = 0;
    uint8_t packet_op = 0;
    uint8_t data_byte = 0;
    screen_start = current_video_page + ((y * SCREEN_WIDTH) + x);
    page_frame = Get_EMM_Frame_Seg();
    itr_width = file_animation_width;
    do
    {
        screen_pos = screen_start;
        if(frame_data_offset >= 31744)
        {
            Map_File_Animation_Frame_ASM(&frame_data_offset);
            page_frame = Get_EMM_Frame_Seg();
        }
        packet_op = page_frame[frame_data_offset++];
        if(packet_op != 0xFF)
        {
            packet_byte_count = ((packet_op << 8) | page_frame[frame_data_offset++]);
            if((int8_t)packet_op >= 0)  /* Type: copy */
            {
                do
                {
                    screen_pos += (page_frame[(frame_data_offset + 1)] * SCREEN_WIDTH);
                    sequence_byte_count = page_frame[frame_data_offset++];
                    frame_data_offset++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        data_byte = page_frame[frame_data_offset++];
                        if(data_byte >= 232)  /* op: glass */
                        {
                            *screen_pos = *(glass_remap_colors + ((data_byte - 232) * (16 * 16)) + *screen_pos);
                        }
                        else
                        {
                            *screen_pos = data_byte;
                        }
                        screen_pos += SCREEN_WIDTH;
                    } while(--sequence_byte_count != 0);
                } while((int16_t)(packet_byte_count - 1) >= 0);
            }
            else  /* Type: decode */
            {
                packet_byte_count &= 0x7FFF;
                do
                {
                    screen_pos += (page_frame[(frame_data_offset + 1)] * SCREEN_WIDTH);
                    sequence_byte_count = page_frame[frame_data_offset++];
                    frame_data_offset++;
                    packet_byte_count -= 2;
                    packet_byte_count -= sequence_byte_count;
                    do
                    {
                        data_byte = page_frame[frame_data_offset++];
                        if(data_byte >= 224)  /* op: repeat */
                        {
                            itr_op_repeat = ((data_byte & 0x1F) + 1);
                            data_byte = page_frame[frame_data_offset++];
                            if(data_byte >= 232)  /* op: glass */
                            {
                                do
                                {
                                    *screen_pos = *(glass_remap_colors + ((data_byte - 232) * (16 * 16)) + *screen_pos);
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
                            *screen_pos = *(glass_remap_colors + ((data_byte - 232) * (16 * 16)) + *screen_pos);
                            screen_pos += SCREEN_WIDTH;
                        }
                        else  /* op: copy */
                        {
                            *screen_pos = data_byte;
                            screen_pos += SCREEN_WIDTH;
                        }
                    } while(--sequence_byte_count != 0);
                } while((int16_t)(packet_byte_count - 1) >= 0);
            }
        }
        screen_start++;
    } while(--itr_width != 0);
}
