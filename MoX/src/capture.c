/*
    WIZARDS.EXE
        seg024

MoO2
    Module: capture
    Module: fields

*/

#include "../../ext/stu_compat.h"

#include "DOS.h"
#include "EXIT.h"
#include "MOX_DEF.h"
#include "MOX_TYPE.h"
#include "random.h"  /* g_random_call_count for CALL_TRACE */

#include "../../STU/src/STU_LOG.h"  /* CALL_TRACE */
#include "Mouse.h"
#include "Video.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "capture.h"

/* CLAUDE */ char cnst_Scrdmp00_Full[] = "SCRDMP00.FLI";
/* CLAUDE */ char cnst_Scrdmp_0[] = "0";
/* CLAUDE */ char cnst_Scrdmp_Base[] = "SCRDMP";
/* CLAUDE */ char cnst_Scrdmp_Ext[] = ".FLI";
/* CLAUDE */ char cnst_WB7[] = "wb";

/* COPILOT */ extern uint8_t * current_palette;
/* COPILOT */ extern void Create_Blank_Bitmap(int16_t width, int16_t height, byte_ptr pict_seg);

static void Get_Palette_Block(int dac_block, uint8_t *buffer);
static void Get_Screen_Row(int line, char *scanline_buffer);



// WZD dseg:7876                                                 BEGIN : seg024 - Initialized Data

// WZD dseg:7876
int16_t release_flag = ST_FALSE;

// WZD dseg:7878  cnst_Scrdmp00_Full[] = "SCRDMP00";
// WZD dseg:7880  cnst_Scrdmp_Ext[] = ".FLI";
// WZD dseg:7885  cnst_Scrdmp_0[] = "";
// WZD dseg:7887  cnst_Scrdmp_Base[] = "SCRDMP";
// WZD dseg:788E  cnst_WB7[] = "wb";

// WZD dseg:7891 00                                              align 2

// WZD dseg:7891                                                 END : seg024 - Initialized Data



/*
    MAGIC.EXE    seg024
    WIZARDS.EXE  seg024
*/

// WZD s024p01
void F11_Key(void)
{
    if(release_flag == ST_TRUE) { return; }
    Exit_With_Size();
}

// WZD s024p02
/* CLAUDE */
/*
    Writes the screen to the first free SCRDMP00.FLI .. SCRDMPnn.FLI as a one-frame FLI: the 128-byte header, a frame chunk with a COLOR (11) palette chunk and a COPY (16)
    pixel chunk, then an empty frame chunk. Does nothing in a release build (release_flag).
*/
void Screen_Flic_Capture(void)
{
    char buffer[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char file_name[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char scanline_buffer[SCREEN_WIDTH] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    char var_26[30] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };  /* OGBUG: unused -- asm: [bp+var_26], never read or written */
    int16_t file_number = 0;
    uint16_t word_field = 0;
    uint32_t dword_field = 0;
    FILE * file_pointer = NULL;
    int16_t itr = 0;

    if(release_flag == ST_TRUE)
    {
        // return 0;
        /* HACK */ return;  /* asm: xor ax, ax / jmp @@Done -- `return 0;` in a void function */
    }

    Set_Page_On();
    Save_Mouse_State();

    file_number = 0;
    // stu_strcpy(file_name, "SCRDMP00.FLI");  /* cnst_Scrdmp00_Full: 'SCRDMP00' has no terminator in the dseg and runs on into cnst_Scrdmp_Ext '.FLI',0 */
    /* CLAUDE */ stu_strcpy(file_name, cnst_Scrdmp00_Full);

    /* Loop to find an unused filename SCRDMPxx.FLI */
    while(DIR(file_name, scanline_buffer) != 0)
    {
        file_number++;
        if(file_number < 10)
        {
            // stu_strcpy(scanline_buffer, "0");  /* cnst_Scrdmp_0 */
            /* CLAUDE */ stu_strcpy(scanline_buffer, cnst_Scrdmp_0);
            stu_itoa(file_number, buffer, 10);
            stu_strcat(scanline_buffer, buffer);
        }
        else
        {
            stu_itoa(file_number, scanline_buffer, 10);
        }

        // stu_strcpy(file_name, "SCRDMP"); /* cnst_Scrdmp_Base */
        /* CLAUDE */ stu_strcpy(file_name, cnst_Scrdmp_Base);
        stu_strcat(file_name, scanline_buffer);
        // stu_strcat(file_name, ".FLI"); /* cnst_Scrdmp_Ext */
        /* CLAUDE */ stu_strcat(file_name, cnst_Scrdmp_Ext);
    }

    // file_pointer = stu_fopen(file_name, "wb"); /* cnst_WB7 */
    /* CLAUDE */ file_pointer = stu_fopen(file_name, cnst_WB7);

    /* --- FLI MAIN HEADER --- */
    dword_field = 64944L; /* Total file size: 128 (head) + 64816 (frame) */
    stu_fwrite(&dword_field, 4, 1, file_pointer);

    word_field = 0xAF11; /* FLI Magic */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 1; /* Frame count */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 320; /* e_SCREEN_WIDTH */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 200; /* e_SCREEN_HEIGHT */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 8; /* Bits per pixel */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 0; /* Flags */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 5; /* Speed */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 0;
    for (itr = 0; itr < 55; itr++)
    {
        stu_fwrite(&word_field, 2, 1, file_pointer); /* Reserved/Padding */
    }

    /* --- FRAME CHUNK HEADER --- */
    dword_field = 0xFD20; /* Chunk size: 64800 */
    stu_fwrite(&dword_field, 4, 1, file_pointer);

    word_field = 0xF1FA; /* Prefix chunk type */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 2; /* Number of sub-chunks */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    dword_field = 0;
    stu_fwrite(&dword_field, 4, 1, file_pointer); /* Reserved */
    stu_fwrite(&dword_field, 4, 1, file_pointer); /* Reserved */

    /* --- SUB-CHUNK 1: COLOR_64 (Palette) --- */
    dword_field = 778; /* Sub-chunk size: 6 (head) + 2 (skip/count) + 768 (data) */
    stu_fwrite(&dword_field, 4, 1, file_pointer);

    word_field = 11; /* Type 11: FLI_COLOR (6-bit DAC) */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 1; /* Number of packets */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 0; /* Number of colors to skip */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    /* Get all 256 colors in 4 blocks of 64 */
    for (itr = 0; itr < 4; itr++)
    {
        Get_Palette_Block(itr, (uint8_t *)scanline_buffer);
        stu_fwrite(scanline_buffer, 192, 1, file_pointer); /* 64 colors * 3 bytes (R,G,B) */
    }

    /* --- SUB-CHUNK 2: FLI_COPY (Pixel Data) --- */
    dword_field = 64006; /* Sub-chunk size: 6 (head) + 64000 (data) */
    stu_fwrite(&dword_field, 4, 1, file_pointer);

    word_field = 16; /* Type 16: FLI_COPY (Uncompressed pixels) */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    for (itr = 0; itr < 200; itr++)
    {
        Get_Screen_Row(itr, (char *)scanline_buffer);
        stu_fwrite(scanline_buffer, 320, 1, file_pointer);
    }

    /* --- FINAL EMPTY PREFIX CHUNK (FLI Footer/Padding) --- */
    dword_field = 16; /* Chunk size */
    stu_fwrite(&dword_field, 4, 1, file_pointer);

    word_field = 0xF1FA; /* Prefix chunk type */
    stu_fwrite(&word_field, 2, 1, file_pointer);

    word_field = 0;
    stu_fwrite(&word_field, 2, 1, file_pointer); /* No sub-chunks */

    dword_field = 0;
    stu_fwrite(&dword_field, 4, 1, file_pointer);
    stu_fwrite(&dword_field, 4, 1, file_pointer);

    fclose(file_pointer);

    Restore_Mouse_State();
    Set_Page_Off();

}


// WZD s024p03
static void Get_Palette_Block(int dac_block, uint8_t *buffer)
{
    int start_color;
    int offset;
    if(buffer == NULL) { return; }
    if(dac_block < 0) { dac_block = 0; }
    if(dac_block > 3) { dac_block = 3; }
    start_color = (dac_block << 6);
    offset = (start_color * 3);
    memcpy(buffer, current_palette + offset, (64 * 3));
}


// WZD s024p04
static void Get_Screen_Row(int line, char *scanline_buffer)
{
    int x;
    uint8_t *src;
    if(scanline_buffer == NULL) { return; }
    if((line < 0) || (line >= SCREEN_HEIGHT)) { return; }
    src = current_video_page + (line * SCREEN_WIDTH);
    for(x = 0; x < SCREEN_WIDTH; x++)
    {
        scanline_buffer[x] = (char)src[x];
    }
}

// WZD s024p05
void Release_Version(void)
{
    TRACE_ENTER();
    release_flag = ST_TRUE;
    TRACE_EXIT();
}

// WZD s024p06
int Check_Release_Version(void)
{
    return release_flag;
}

// WZD s024p07
void Screen_Bitmap_Capture(int16_t x1, int16_t y1, int16_t x2, int16_t y2, byte_ptr pict_seg)
{
    int16_t width;
    int16_t height;
    Set_Page_Off();
    width = x2 - x1 + 1;
    height = y2 - y1 + 1;
    if(width < 0) { width = -width; }
    if(height < 0) { height = -height; }
    Create_Blank_Bitmap(width, height, pict_seg);
    Capture_Screen_Block((pict_seg + SZ_PARAGRAPH_B), x1, y1, x2, y2);
}

// WZD s024p08
void Capture_Screen_Block(byte_ptr frame_data, int16_t x1, int16_t y1, int16_t x2, int16_t y2)
{
    byte_ptr buffer;
    byte_ptr screen_page;
    int16_t width;
    int16_t height;
    int16_t itr_width;
    int16_t itr_height;
    width = x2 - x1 + 1;
    height = y2 - y1 + 1;
    buffer = frame_data;
    screen_page = current_video_page + (y1 * SCREEN_WIDTH) + x1;
    for(itr_width = 0; itr_width < width; ++itr_width)
    {
        for(itr_height = 0; itr_height < height; ++itr_height)
        {
            *buffer++ = *(screen_page + (itr_height * SCREEN_WIDTH) + itr_width);
        }
    }
}
