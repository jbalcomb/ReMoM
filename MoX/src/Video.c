/*
    Video
    VGA

    MAGIC.EXE
        ¿ DNE ?

    WIZARDS.EXE
        seg026
        seg027
        seg028
*/

#include "MOX_DEF.h"
#include "Mouse.h"
#include "Video.h"
#include "Video2.h"

#include "../../platform/include/Platform.h"  /* Platform_Palette_Update(), Platform_Video_Update() */

#include <string.h>     /* memcpy() */

#include "Timer.h"      /* Mark_Time(), Release_Time() */
#include "Graphics.h"   /* Fill() */



/*
video_page_buffer
emulates 256KB of IBM-PC VRAM
[4] of 64KB

*/

// WZD dseg:76EE
int16_t draw_page_num = 0;

uint8_t * current_video_page;
uint8_t * video_memory;
uint8_t * video_page_buffer[4];  // On, Off, Back, ¿ Back2 ? {0A000h,0A400h,0A800h,0AC00h}
uint8_t * draw_page;

/*
optional per-pass delay (ms) for Dissolve_Fade so the mosaic transition is visible on fast hardware / in demos.
Default 0 reproduces the original instant (VRAM-write-paced) behavior.
*/
int16_t g_pageflip_dissolve_pass_delay = 0;



/*
    WIZARDS.EXE  seg026
*/

// seg026:000E 02 02 02 01 01 03 00 03 03 02 00 01 03 03 01 03+Mosaic_Rnd256_Bits db 2, 2, 2, 1, 1, 3, 0, 3, 3, 2, 0, 1, 3, 3, 1, 3, 3, 0, 3, 1, 2, 3, 0, 2, 1, 1, 2, 2, 1, 1, 3, 3, 2, 3, 3, 0, 2, 3, 0, 2, 0, 3, 2, 0, 2, 0, 0, 3, 1, 0, 1, 1, 1, 3, 3, 1, 1, 0, 0, 2, 1, 1, 2, 1, 0, 0, 0, 3, 3, 1, 1, 2, 2, 1, 2, 2, 0, 2, 3, 1, 2, 2, 2, 0, 0
// seg026:000E 03 00 03 01 02 03 00 02 01 01 02 02 01 01 03 03+                                        ; DATA XREF: Dissolve_Fade+CCvr ...
// seg026:000E 02 03 03 00 02 03 00 02 00 03 02 00 02 00 00 03+db 0, 1, 1, 0, 2, 0, 3, 2, 2, 1, 0, 3, 1, 2, 3, 0, 0, 1, 0, 2, 2, 3, 2, 1, 1, 2, 2, 0, 3, 0, 0, 2, 0, 0, 3, 3, 1, 2, 1, 0, 0, 1, 3, 1, 1, 1, 0, 0, 2, 3, 1, 0, 3, 3, 0, 1, 0, 0, 0, 1, 3, 1, 3, 3, 2, 2, 3, 2, 0, 1, 1, 0, 3, 0, 2, 0, 2, 1, 1, 3, 1, 2, 1, 3, 1
// seg026:000E 01 00 01 01 01 03 03 01 01 00 00 02 01 01 02 01+db 0, 1, 3, 3, 1, 1, 3, 2, 3, 2, 3, 1, 1, 2, 0, 2, 3, 3, 2, 2, 0, 2, 3, 3, 3, 2, 2, 0, 2, 0, 1, 0, 1, 3, 2, 1, 2, 2, 0, 1, 0, 2, 1, 1, 3, 0, 3, 3, 3, 0, 3, 0, 2, 1, 1, 0, 0, 2, 1, 2, 3, 3, 1, 0, 1, 3, 0, 2, 3, 0, 2, 1, 2, 3, 0, 2, 2, 0, 2, 3, 1, 0, 3, 3, 3
// seg026:000E 00 00 00 03 03 01 01 02 02 01 02 02 00 02 03 01+db 0
// seg026:010E 00 03 1E 12 1C 16 1D 0C 22 2F 1F 20 07 31 2E 0E+Mosaic_Rnd50_Tbl db 0, 3, 1Eh, 12h, 1Ch, 16h, 1Dh, 0Ch, 22h, 2Fh, 1Fh, 20h, 7, 31h, 2Eh, 0Eh, 26h, 2Bh, 23h, 28h, 0Bh, 9, 24h, 4, 21h, 1Ah, 27h, 0Fh, 5, 15h, 2, 10h, 19h, 0Ah, 30h, 0Dh, 18h, 25h, 11h, 13h, 2Ch, 6, 8, 14h, 1, 17h, 29h, 1Bh, 2Dh, 2Ah
// seg026:010E 26 2B 23 28 0B 09 24 04 21 1A 27 0F 05 15 02 10+                                        ; DATA XREF: Dissolve_Fade+7Evr ...
// seg026:0140 02 09 1E 26 0D 1B 1F 01 13 08 18 24 25 1A 00 0B+Mosaic_Rnd40_Tbl db 2, 9, 1Eh, 26h, 0Dh, 1Bh, 1Fh, 1, 13h, 8, 18h, 24h, 25h, 1Ah, 0, 0Bh, 17h, 20h, 16h, 0Ch, 10h, 14h, 1Dh, 12h, 1Ch, 7, 0Ah, 23h, 0Eh, 19h, 5, 21h, 0Fh, 15h, 4, 11h, 6, 3, 27h, 22h
// seg026:0140 17 20 16 0C 10 14 1D 12 1C 07 0A 23 0E 19 05 21+                                        ; DATA XREF: Dissolve_Fade+B0vr
// seg026:0168 00                                              db    0
// seg026:0169 00                                              db    0
// seg026:016A 00                                              db    0
// seg026:016B 00                                              db    0
// seg026:016C 00 00                                           Mosaic_InitVar dw 0                     ; DATA XREF: Dissolve_Fade+49vw ...
// seg026:016E 00 00                                           Mosaic_Rnd40_Index dw 0                 ; DATA XREF: Dissolve_Fade+6Bvw ...
// seg026:0170 00 00                                           Mosaic_Init64Times dw 0                 ; DATA XREF: Dissolve_Fade+67vw ...
// seg026:0172 00 00                                           Mosaic_Rnd50_Index dw 0                 ; DATA XREF: Dissolve_Fade:loc_1EFD6vw ...
// seg026:0174 00 00                                           VGA_ScanLine_Offset dw 0                ; DATA XREF: RP_VGA_CutRight+3Bvw ...
// seg026:0176 00 00                                           VGA_Write_Map dw 0                      ; DATA XREF: RP_VGA_CutRight:loc_1F2D5vw ...
// seg026:0178 00 00                                           VGA_Read_Map dw 0                       ; DATA XREF: RP_VGA_CutRight+49vw ...
// seg026:017A 00 00                                           VGA_SlideInColumn dw 0                  ; DATA XREF: Interlaced_Fade_In+10vw ...
// seg026:017C 00 00                                           VGA_Line_Count dw 0                     ; DATA XREF: Band_Fade_Out+14vw ...
// seg026:017E 00 00                                           VGA_Start_Offset dw 0                   ; DATA XREF: Band_Fade_Out+Dvw ...
// seg026:0180 00 00                                           db 2 dup(0)
// seg026:0182 00 00                                           VGA_Horz_Slope dw 0                     ; DATA XREF: Copy_Off_To_On_Line+8Dvw ...
// seg026:0184 00 00                                           VGA_Vert_Slope dw 0                     ; DATA XREF: Copy_Off_To_On_Line+75vw ...
// seg026:0186 00 00                                           VGA_Y_Dir dw 0                          ; DATA XREF: Copy_Off_To_On_Line+59vw ...
// seg026:0188 00 00                                           VGA_Line_Length dw 0                    ; DATA XREF: Copy_Off_To_On_Line+70vw ...
// seg026:018A 00 00                                           VGA_Display_Seg dw 0                    ; DATA XREF: Dissolve_Fade+31vw ...
// seg026:018C 00 00                                           VGA_Draw_Seg dw 0                       ; DATA XREF: Dissolve_Fade+3Evw ...
// seg026:018E 00 00                                           VGA_Read_Mask dw 0                      ; DATA XREF: Copy_Off_To_On_Line+102vw ...
// seg026:0190 00 00                                           VGA_Line_Offset dw 0                    ; DATA XREF: Copy_Back_To_Off_Shifted+27vw ...
// seg026:0192 00 00                                           VGA_Origin_Offset dw 0                  ; DATA XREF: Copy_Back_To_Off_Shifted+36vw ...

int8_t Mosaic_Rnd256_Bits[256] ={
    2, 2, 2, 1, 1, 3, 0, 3, 3, 2, 0, 1, 3, 3, 1, 3,
    3, 0, 3, 1, 2, 3, 0, 2, 1, 1, 2, 2, 1, 1, 3, 3,
    2, 3, 3, 0, 2, 3, 0, 2, 0, 3, 2, 0, 2, 0, 0, 3,
    1, 0, 1, 1, 1, 3, 3, 1, 1, 0, 0, 2, 1, 1, 2, 1,
    0, 0, 0, 3, 3, 1, 1, 2, 2, 1, 2, 2, 0, 2, 3, 1,
    2, 2, 2, 0, 0, 0, 1, 1, 0, 2, 0, 3, 2, 2, 1, 0,
    3, 1, 2, 3, 0, 0, 1, 0, 2, 2, 3, 2, 1, 1, 2, 2,
    0, 3, 0, 0, 2, 0, 0, 3, 3, 1, 2, 1, 0, 0, 1, 3,
    1, 1, 1, 0, 0, 2, 3, 1, 0, 3, 3, 0, 1, 0, 0, 0,
    1, 3, 1, 3, 3, 2, 2, 3, 2, 0, 1, 1, 0, 3, 0, 2,
    0, 2, 1, 1, 3, 1, 2, 1, 3, 1, 0, 1, 3, 3, 1, 1,
    3, 2, 3, 2, 3, 1, 1, 2, 0, 2, 3, 3, 2, 2, 0, 2,
    3, 3, 3, 2, 2, 0, 2, 0, 1, 0, 1, 3, 2, 1, 2, 2,
    0, 1, 0, 2, 1, 1, 3, 0, 3, 3, 3, 0, 3, 0, 2, 1,
    1, 0, 0, 2, 1, 2, 3, 3, 1, 0, 1, 3, 0, 2, 3, 0,
    2, 1, 2, 3, 0, 2, 2, 0, 2, 3, 1, 0, 3, 3, 3, 0
};
int8_t Mosaic_Rnd50_Tbl[50] = {
     0,  3, 30, 18, 28, 22, 29, 12, 34, 47,
    31, 32,  7, 49, 46, 14, 38, 43, 35, 40,
    11,  9, 36,  4, 33, 26, 39, 15,  5, 21,
     2, 16, 25, 10, 48, 13, 24, 37, 17, 19,
    44,  6,  8, 20,  1, 23, 41, 27, 45, 42
};
int8_t Mosaic_Rnd40_Tbl[40] = {
     2,  9, 30, 38, 13, 27, 31,  1, 19,  8,
    24, 36, 37, 26,  0, 11, 23, 32, 22, 12,
    16, 20, 29, 18, 28,  7, 10, 35, 14, 25,
     5, 33, 15, 21,  4, 17,  6,  3, 39, 34
};

// WZD s026p01
/*
    Mosaic dissolve page-flip transition.

    Reconstruction of the Mode-Y original (disassembly above) for ReMoM's linear 8bpp framebuffer model.
    The original programmed the VGA Graphics Controller (read map select, port 3CEh) and Sequencer (map mask, port 3C4h) to copy one bit-plane of a byte at a time; on a linear
    320x200 buffer each of those plane-selected byte copies collapses to a single pixel copy at x = bytecol*4 + plane.  All the port I/O, the +7999/-4001 quadrant addressing and the
    rep-movsb disappear; what remains is a pseudo-random per-pixel reveal of the freshly-drawn off page onto the visible page.

    Per grid cell (and per pass) the original touches two adjacent Mode-Y bytes (offset O and O+1), each across four 50-row bands (O, O+4000, O+8000, O+12000 => rows r, r+50, r+100,
    r+150).  That yields, per cell+pass, one pixel in the left half and one in the right half of the 8-pixel-wide block, in each of the four bands:
        left  : x = col_idx*8     + Mosaic_Rnd256_Bits[bits_index]
        right : x = col_idx*8 + 4 + Mosaic_Rnd256_Bits[bits_index + 1]
    with bits_index = (col_idx + rnd50_row + init64) & 0xFF.

    Mosaic_Rnd256_Bits has the property that every group of four entries spaced 64 apart is a permutation of {0,1,2,3}; since the four passes use init64 in {0,64,128,192}, each pixel is
    written exactly once across the four passes (4 * 40 * 50 * 8 == 64000 == 320*200) -- a complete, grainy, four-step dissolve.

    The original relied on slow VGA VRAM write latency for pacing and issued no delay; here the visible page is pushed to the window once per pass (Platform_Video_Update), giving the
    four grain steps without any platform-specific timing calls.
*/
void Dissolve_Fade(void)
{
    int16_t pass = 0;
    int16_t init64 = 0;
    int16_t col_step = 0;
    int16_t row_step = 0;
    int16_t rnd50_row = 0;
    int16_t rnd40_col = 0;
    int16_t col_idx = 0;
    uint8_t bits_index = 0;
    int16_t x_left = 0;
    int16_t x_right = 0;
    int16_t band = 0;
    int32_t row_offset = 0;
    uint8_t * src = NULL;   /* freshly-drawn off page */
    uint8_t * dst = NULL;   /* visible page           */

    Start_Fade();

    /* off page -> visible page; dst is the page Platform_Video_Update() presents */
    src = video_page_buffer[1 - draw_page_num];
    dst = video_page_buffer[draw_page_num];

    for(pass = 4; pass >= 1; pass--)                        /* Mosaic_InitVar 4..1 */
    {
        init64 = (pass - 1) << 6;                           /* Mosaic_Init64Times: 192,128,64,0 */

        for(col_step = 39; col_step >= 0; col_step--)       /* Mosaic_Rnd40_Index 39..0 */
        {
            for(row_step = 49; row_step >= 0; row_step--)   /* Mosaic_Rnd50_Index 49..0 */
            {
                rnd50_row = Mosaic_Rnd50_Tbl[row_step];
                rnd40_col = (rnd50_row + col_step) % 40;
                col_idx = Mosaic_Rnd40_Tbl[rnd40_col];

                bits_index = (uint8_t)(col_idx + rnd50_row + init64);
                x_left = col_idx * 8 + Mosaic_Rnd256_Bits[bits_index];
                x_right = col_idx * 8 + 4 + Mosaic_Rnd256_Bits[(uint8_t)(bits_index + 1)];

                for(band = 0; band < 4; band++)             /* the four 50-row bands */
                {
                    row_offset = (int32_t)(rnd50_row + band * 50) * 320;
                    dst[row_offset + x_left] = src[row_offset + x_left];
                    dst[row_offset + x_right] = src[row_offset + x_right];
                }
            }
        }

        Platform_Video_Update();   /* show this pass's grain accumulating */

        /* optional pacing so the 4 grain passes are perceptible; 0 = original behavior */
        if(g_pageflip_dissolve_pass_delay > 0) { Platform_Sleep_Millies(g_pageflip_dissolve_pass_delay); }
    }

    End_Fade();

}


// WZD s026p02
/*
    Dissolve_Fade() with `Mark_Time(); Release_Time(3);` between its four passes; the rest of the asm is the same, instruction for instruction (see Dissolve_Fade()).
*/
/* OGBUG: dead code -- no caller */
void Slow_Dissolve_Fade(void)
{
    int16_t unused_1 = 0;  /* asm: [bp-12h] */
    int16_t unused_2 = 0;  /* asm: [bp-10h] */
    int16_t unused_3 = 0;  /* asm: [bp-0Eh] */
    int16_t unused_4 = 0;  /* asm: [bp-0Ch] */
    int16_t pass = 0;
    int16_t init64 = 0;
    int16_t col_step = 0;
    int16_t row_step = 0;
    int16_t rnd50_row = 0;
    int16_t rnd40_col = 0;
    int16_t col_idx = 0;
    uint8_t bits_index = 0;
    int16_t x_left = 0;
    int16_t x_right = 0;
    int16_t band = 0;
    int32_t row_offset = 0;
    uint8_t * src = NULL;   /* freshly-drawn off page */
    uint8_t * dst = NULL;   /* visible page           */

    Start_Fade();

    /* OGBUG: dead store -- the four frame words are written and never read */
    unused_4 = 0;
    unused_2 = 319;
    unused_3 = 0;
    unused_1 = 49;

    src = video_page_buffer[1 - draw_page_num];
    dst = video_page_buffer[draw_page_num];

    for(pass = 4; pass >= 1; pass--)                        /* Mosaic_InitVar 4..1 */
    {
        init64 = (pass - 1) << 6;                           /* Mosaic_Init64Times: 192,128,64,0 */

        for(col_step = 39; col_step >= 0; col_step--)       /* Mosaic_Rnd40_Index 39..0 */
        {
            for(row_step = 49; row_step >= 0; row_step--)   /* Mosaic_Rnd50_Index 49..0 */
            {
                rnd50_row = Mosaic_Rnd50_Tbl[row_step];
                rnd40_col = (rnd50_row + col_step) % 40;
                col_idx = Mosaic_Rnd40_Tbl[rnd40_col];

                bits_index = (uint8_t)(col_idx + rnd50_row + init64);
                x_left = col_idx * 8 + Mosaic_Rnd256_Bits[bits_index];
                x_right = col_idx * 8 + 4 + Mosaic_Rnd256_Bits[(uint8_t)(bits_index + 1)];

                for(band = 0; band < 4; band++)             /* the four 50-row bands */
                {
                    row_offset = (int32_t)(rnd50_row + band * 50) * 320;
                    dst[row_offset + x_left] = src[row_offset + x_left];
                    dst[row_offset + x_right] = src[row_offset + x_right];
                }
            }
        }

        Platform_Video_Update();  /* show this pass, as Dissolve_Fade() does */

        if(pass > 1)
        {
            Mark_Time();
            Release_Time(3);
        }
    }

    End_Fade();

}


// WZD s026p03
/*
    Left-to-right wipe page-flip transition (Toggle_Pages_Effect() case pfe_WipeRight); nothing in the game sets that effect.

    Reconstruction of the Mode Y original for ReMoM's linear 8bpp page model, as for Dissolve_Fade().
    The original walks the 80 byte columns of a Mode Y scanline (code-segment variable VGA_ScanLine_Offset, seg026:0174) and, in each, the four planes: VGA_Read_Map 0..3 (Graphics
    Controller read map, port 3CEh index 4) and VGA_Write_Map 1, 2, 4, 8 (Sequencer map mask, port 3C4h index 2). Each step copies that plane's byte from the off page (DS =
    VGA_Draw_Seg) to the visible page (ES = VGA_Display_Seg = A000h + (draw_page_num << 10)) on all 200 rows (movsb / add si, 79 / add di, 79). On a linear page that is one pixel
    column, x = byte_column * 4 + plane, so the new frame is revealed one pixel column at a time, left to right.
    After each plane the original busy-waits (mov cx, 1000 / nop / loop). ReMoM has no equivalent; it pushes the visible page to the window once per byte column instead.
*/
void Wipe_Right_Fade(void)
{
    int16_t niu_frame_word = 0;
    int16_t byte_column = 0;
    int16_t plane_mask = 0;
    int16_t plane = 0;
    int16_t row = 0;
    int32_t pixel_offset = 0;
    uint8_t * src = 0;
    uint8_t * dst = 0;

    Start_Fade();

    /* off page -> visible page; dst is the page Platform_Video_Update() presents */
    src = video_page_buffer[1 - draw_page_num];
    dst = video_page_buffer[draw_page_num];

    byte_column = 0;
    do
    {
        plane_mask = 1;
        plane = 0;
        do
        {
            for(row = 0; row < SCREEN_HEIGHT; row++)
            {
                pixel_offset = (row * SCREEN_WIDTH) + (byte_column * 4) + plane;
                dst[pixel_offset] = src[pixel_offset];
            }
            plane++;
            plane_mask <<= 1;
        } while(plane_mask != 16);
        Platform_Video_Update();  /* stands in for the original's per-plane busy-wait as the pacing */
        byte_column++;
    } while(byte_column != 80);

    End_Fade();
}


/*
    Mode Y addressing for the seg026 / seg027 reconstructions below; not in the original.
    A Mode Y page is four planes of 80-byte rows: byte `offset` of plane `plane` is the linear pixel ((offset / 80) * 320) + ((offset % 80) * 4) + plane.
    Each `movsb` of the original is one ModeY_Copy_Byte(), each `movsw` two, with the same offsets, in the same order, so in-place shifts come out the same.
    A Mode Y page has 16384 bytes per plane (204.8 rows); ReMoM's page holds the 200 visible rows, so a byte past row 199 is skipped.
*/
static void ModeY_Copy_Byte(uint8_t * dst_page, uint16_t dst_offset, uint8_t * src_page, uint16_t src_offset, int16_t plane)
{
    int32_t dst_pixel = 0;
    int32_t src_pixel = 0;
    dst_pixel = (((int32_t)(dst_offset / 80) * SCREEN_WIDTH) + ((dst_offset % 80) * 4) + plane);
    src_pixel = (((int32_t)(src_offset / 80) * SCREEN_WIDTH) + ((src_offset % 80) * 4) + plane);
    /* HACK */ if((dst_pixel >= (SCREEN_WIDTH * SCREEN_HEIGHT)) || (src_pixel >= (SCREEN_WIDTH * SCREEN_HEIGHT))) { return; }
    dst_page[dst_pixel] = src_page[src_pixel];
}

static void ModeY_Copy_Word(uint8_t * dst_page, uint16_t * dst_offset, uint8_t * src_page, uint16_t * src_offset, int16_t plane)
{
    ModeY_Copy_Byte(dst_page, *dst_offset, src_page, *src_offset, plane);
    ModeY_Copy_Byte(dst_page, (uint16_t)(*dst_offset + 1), src_page, (uint16_t)(*src_offset + 1), plane);
    *dst_offset += 2;
    *src_offset += 2;
}


// WZD s026p04
/*
    On the visible page, shifts the odd rows 8 pixels (2 bytes per plane) left and the even rows 8 pixels right; the step before Interlaced_Fade_In() in Interlaced_Fade().
*/
/* OGBUG: dead code -- its only caller, Interlaced_Fade(), has no caller */
void Interlaced_Fade_Out(void)
{
    uint8_t * page = NULL;
    int16_t plane = 0;
    int16_t rows = 0;
    int16_t words = 0;
    uint16_t si = 0;
    uint16_t di = 0;

    page = video_page_buffer[draw_page_num];

    for(plane = 0; plane < 4; plane++)
    {
        /* odd rows: rep movsw, 39 words, 2 bytes left */
        si = 82;
        di = 80;
        for(rows = 100; rows > 0; rows--)
        {
            for(words = 39; words > 0; words--) { ModeY_Copy_Word(page, &di, page, &si, plane); }
            si += 82;
            di += 82;
        }
        /* even rows: movsw / sub si, 4 / sub di, 4, right to left, 2 bytes right */
        si = 76;
        di = 78;
        for(rows = 100; rows > 0; rows--)
        {
            for(words = 39; words > 0; words--)
            {
                ModeY_Copy_Word(page, &di, page, &si, plane);
                si -= 4;
                di -= 4;
            }
            si += 238;
            di += 238;
        }
    }
}


// WZD s026p05
/*
    Fills the edges Interlaced_Fade_Out() opened: on the even rows the 8 pixels at x 0..7 from the off page at x (312 - 8 * column), on the odd rows the 8 pixels at x 312..319
    from the off page at x (8 * column).
*/
/* OGBUG: dead code -- its only caller, Interlaced_Fade(), has no caller */
void Interlaced_Fade_In(int16_t column)
{
    uint8_t * dst = NULL;
    uint8_t * src = NULL;
    int16_t plane = 0;
    int16_t rows = 0;
    uint16_t si = 0;
    uint16_t di = 0;

    column *= 2;

    dst = video_page_buffer[draw_page_num];
    src = video_page_buffer[1 - draw_page_num];

    for(plane = 0; plane < 4; plane++)
    {
        di = 0;
        si = (uint16_t)(78 - column);
        for(rows = 100; rows > 0; rows--)
        {
            ModeY_Copy_Word(dst, &di, src, &si, plane);
            si += 158;
            di += 158;
        }
        di = 158;
        si = (uint16_t)(80 + column);
        for(rows = 100; rows > 0; rows--)
        {
            ModeY_Copy_Word(dst, &di, src, &si, plane);
            si += 158;
            di += 158;
        }
    }
}


// WZD s026p06
/*
    Interlaced_Fade_Out() on line_count row pairs from start_offset (a Mode Y byte offset; 160 per row pair): the odd row of each pair 8 pixels left, the even row 8 pixels right.
*/
/* OGBUG: dead code -- its only caller, Band_Fade(), has no caller */
void Band_Fade_Out(int16_t start_offset, int16_t line_count)
{
    uint8_t * page = NULL;
    int16_t plane = 0;
    int16_t rows = 0;
    int16_t words = 0;
    uint16_t si = 0;
    uint16_t di = 0;

    page = video_page_buffer[draw_page_num];

    for(plane = 0; plane < 4; plane++)
    {
        si = (uint16_t)(start_offset + 82);
        di = (uint16_t)(start_offset + 80);
        for(rows = line_count; rows > 0; rows--)
        {
            for(words = 39; words > 0; words--) { ModeY_Copy_Word(page, &di, page, &si, plane); }
            si += 82;
            di += 82;
        }
        si = (uint16_t)(start_offset + 76);
        di = (uint16_t)(start_offset + 78);
        for(rows = line_count; rows > 0; rows--)
        {
            for(words = 39; words > 0; words--)
            {
                ModeY_Copy_Word(page, &di, page, &si, plane);
                si -= 4;
                di -= 4;
            }
            si += 238;
            di += 238;
        }
    }
}


// WZD s026p07
/*
    Interlaced_Fade_In() on line_count row pairs from start_offset, with the source moving 2 bytes (8 pixels) per row pair: right on the even rows, left on the odd rows,
    so the new frame comes in on a diagonal.
*/
/* OGBUG: dead code -- its only caller, Band_Fade(), has no caller */
void Band_Fade_In(int16_t column, int16_t start_offset, int16_t line_count)
{
    uint8_t * dst = NULL;
    uint8_t * src = NULL;
    int16_t plane = 0;
    int16_t rows = 0;
    uint16_t si = 0;
    uint16_t di = 0;

    column *= 2;

    dst = video_page_buffer[draw_page_num];
    src = video_page_buffer[1 - draw_page_num];

    for(plane = 0; plane < 4; plane++)
    {
        di = (uint16_t)start_offset;
        si = (uint16_t)(start_offset + 78 - column);
        for(rows = line_count; rows > 0; rows--)
        {
            ModeY_Copy_Word(dst, &di, src, &si, plane);
            si += 158;
            di += 158;
            si += 2;
        }
        di = (uint16_t)(start_offset + 158);
        si = (uint16_t)(start_offset + 80 + column);
        for(rows = line_count; rows > 0; rows--)
        {
            ModeY_Copy_Word(dst, &di, src, &si, plane);
            si += 158;
            di += 158;
            si -= 2;
        }
    }
}


// WZD s026p08
/*
    Page-flip transition that reveals the off page from the middle out: byte columns 40..79 and, with each, its mirror 79 - column, four planes each (one pixel column per plane).
    After each plane the original busy-waits (mov cx, 2000 / nop / loop); ReMoM pushes the visible page to the window once per byte column instead, as Wipe_Right_Fade() does.
*/
/* OGBUG: dead code -- no caller */
void Center_Wipe_Fade(void)
{
    int16_t niu_frame_word = 0;
    uint8_t * dst = NULL;
    uint8_t * src = NULL;
    int16_t byte_column = 0;
    int16_t plane = 0;
    int16_t rows = 0;
    uint16_t si = 0;
    uint16_t di = 0;

    Start_Fade();

    dst = video_page_buffer[draw_page_num];
    src = video_page_buffer[1 - draw_page_num];

    byte_column = 40;
    do
    {
        for(plane = 0; plane < 4; plane++)
        {
            si = (uint16_t)byte_column;
            di = (uint16_t)byte_column;
            for(rows = 200; rows > 0; rows--)
            {
                ModeY_Copy_Byte(dst, di, src, si, plane);
                si += 80;  /* asm: movsb / add si, 4Fh */
                di += 80;
            }
            si = (uint16_t)(39 - (byte_column - 40));
            di = (uint16_t)(39 - (byte_column - 40));
            for(rows = 200; rows > 0; rows--)
            {
                ModeY_Copy_Byte(dst, di, src, si, plane);
                si += 80;
                di += 80;
            }
        }
        Platform_Video_Update();  /* stands in for the per-plane busy-wait */
        byte_column++;
    } while(byte_column != 80);

    End_Fade();
}


// WZD s026p09
/*
    Copies the line (x1, y1)-(x2, y2) from the off page to the visible page, one pixel per step along the longer axis, with 8.8 fixed-point slopes for the other axis
    (both accumulators start at 128). With double_length set it takes twice as many steps at half the slopes, so each pixel is copied about twice.
    The slopes are code-segment variables (VGA_Horz_Slope / VGA_Vert_Slope): a one-pixel line (x1 == x2 on a flat line) leaves them as the last call set them; it copies one pixel and stops.
*/
/* OGBUG: dead code -- its callers, Blinds_Fade() and Blocks_Fade_Step(), have no callers */
void Copy_Off_To_On_Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t double_length)
{
    static uint16_t horz_slope = 0;
    static uint16_t vert_slope = 0;
    int16_t niu_frame_word = 0;
    uint8_t * dst = NULL;
    uint8_t * src = NULL;
    int16_t swap = 0;
    int16_t delta_x = 0;
    int16_t delta_y = 0;
    int16_t y_dir = 0;
    uint16_t line_length = 0;
    uint16_t horz_accumulator = 0;
    uint16_t vert_accumulator = 0;
    int16_t x = 0;
    int16_t y = 0;
    int32_t pixel = 0;

    dst = video_page_buffer[draw_page_num];
    src = video_page_buffer[1 - draw_page_num];

    if(x2 < x1)
    {
        swap = x2;
        x2 = x1;
        x1 = swap;
        swap = y2;
        y2 = y1;
        y1 = swap;
    }

    delta_x = (x2 - x1);
    delta_y = (y2 - y1);
    y_dir = 1;
    if(delta_y < 0)
    {
        delta_y = -delta_y;
        y_dir = -1;
    }

    if(delta_x < delta_y)
    {
        line_length = (uint16_t)(delta_y + 1);
        vert_slope = 256;
        if(delta_y != 0) { horz_slope = (uint16_t)(((uint32_t)delta_x << 8) / (uint16_t)delta_y); }
    }
    else
    {
        line_length = (uint16_t)(delta_x + 1);
        if(delta_x != 0)
        {
            horz_slope = 256;
            vert_slope = (uint16_t)(((uint32_t)delta_y << 8) / (uint16_t)delta_x);
        }
    }

    if(double_length != 0)
    {
        line_length <<= 1;
        horz_slope >>= 1;
        vert_slope >>= 1;
    }

    x = x1;
    y = y1;
    horz_accumulator = 128;
    vert_accumulator = 128;

    while(1)
    {
        pixel = ((int32_t)y * SCREEN_WIDTH) + x;
        /* HACK */ if((pixel >= 0) && (pixel < (SCREEN_WIDTH * SCREEN_HEIGHT))) { dst[pixel] = src[pixel]; }  /* asm: movsb -- Mode Y has no bounds */
        line_length--;
        if(line_length == 0) { break; }
        horz_accumulator += horz_slope;
        if((horz_accumulator >> 8) != 0)
        {
            horz_accumulator &= 255;
            x++;
        }
        vert_accumulator += vert_slope;
        if((vert_accumulator >> 8) != 0)
        {
            vert_accumulator &= 255;
            y += y_dir;
        }
    }
}


// WZD s026p10
void Start_Fade(void)
{
// mov     ax, ds
// mov     [GUI_DS_Save], ax
    Save_Mouse_State();
}


// WZD s026p11
/*
exchanges the current draw and display frames by resetting the VGA read start address, and swaps cursors between the two images
requires a prior call to Start_Fade
same as Toggle_Pages(), except doesn't call Draw_Visible_Fields()
*/
void End_Fade(void)
{
    int16_t mx;  // DNE in Dasm
    int16_t my;  // DNE in Dasm
// mov     ax, seg dseg
// mov     ds, ax
// mov     ax, [GUI_DS_Save]
// mov     ds, ax
    my = Pointer_Y();
    mx = Pointer_X();
    Check_Mouse_Shape(mx, my);
    Save_Mouse_Off_Page(mx, my);
    Draw_Mouse_Off_Page(mx, my);
    Page_Flip();
    Restore_Mouse_Off_Page();
    Copy_Mouse_Off_To_On();
    Restore_Mouse_State();
}


// WZD s026p12
/*
    One step of Push_Left_Fade(): on the visible page, shifts each row 8 pixels left and puts the off page's pixels at x (8 * column) .. +7 in at x 312..319.
*/
/* OGBUG: dead code -- its only caller, Push_Left_Fade(), has no caller */
void Push_Left_Fade_Step(int16_t column)
{
    uint8_t * dst = NULL;
    uint8_t * src = NULL;
    int16_t plane = 0;
    int16_t rows = 0;
    int16_t words = 0;
    uint16_t si = 0;
    uint16_t di = 0;

    column *= 2;

    dst = video_page_buffer[draw_page_num];
    src = video_page_buffer[1 - draw_page_num];

    for(plane = 0; plane < 4; plane++)
    {
        /* OGBUG: starts at offset 80, row 1, so row 0 is never moved and the last of the 200 rows is past the visible page */
        si = 82;
        di = 80;
        for(rows = 200; rows > 0; rows--)
        {
            for(words = 39; words > 0; words--) { ModeY_Copy_Word(dst, &di, dst, &si, plane); }
            si += 2;
            di += 2;
        }
        di = 158;
        si = (uint16_t)(80 + column);
        for(rows = 200; rows > 0; rows--)
        {
            ModeY_Copy_Word(dst, &di, src, &si, plane);
            si += 78;
            di += 78;
        }
    }
}


// WZD s026p13
/*
    One step of Push_Right_Fade(): on the visible page, shifts each row 8 pixels right and puts the off page's pixels at x (312 - 8 * column) .. +7 in at x 0..7.
*/
/* OGBUG: dead code -- its only caller, Push_Right_Fade(), has no caller */
void Push_Right_Fade_Step(int16_t column)
{
    uint8_t * dst = NULL;
    uint8_t * src = NULL;
    int16_t plane = 0;
    int16_t rows = 0;
    int16_t words = 0;
    uint16_t si = 0;
    uint16_t di = 0;

    column *= 2;

    dst = video_page_buffer[draw_page_num];
    src = video_page_buffer[1 - draw_page_num];

    for(plane = 0; plane < 4; plane++)
    {
        si = 76;
        di = 78;
        for(rows = 200; rows > 0; rows--)
        {
            for(words = 39; words > 0; words--)
            {
                ModeY_Copy_Word(dst, &di, dst, &si, plane);
                si -= 4;
                di -= 4;
            }
            si += 158;
            di += 158;
        }
        di = 0;
        si = (uint16_t)(78 - column);
        for(rows = 200; rows > 0; rows--)
        {
            ModeY_Copy_Word(dst, &di, src, &si, plane);
            si += 78;
            di += 78;
        }
    }
}


// WZD s026p14
/*
    Copies the back page (VGA page 3, 0A800h, video_page_buffer[2]) into the off page shifted right x and down y pixels. Per plane: 16000 - y * 80 bytes from byte 0 of the
    source plane, written from byte y * 80 + x / 4 of the destination, with the destination plane x & 3 on from the source's (wrapping to plane 0 one byte further on).
    So the right x pixels of each row land at the left of the next row; Shake_Screen() then clears the left and top edges.
*/
void Copy_Back_To_Off_Shifted(int16_t x, int16_t y)
{
    uint8_t * dst = NULL;
    uint8_t * src = NULL;
    uint16_t line_offset = 0;
    uint16_t origin_offset = 0;
    uint8_t read_map = 0;
    uint8_t write_mask = 0;
    uint8_t dst_plane = 0;
    uint16_t byte_count = 0;
    uint16_t itr = 0;
    int32_t dst_pixel = 0;
    int32_t src_pixel = 0;
    dst = video_page_buffer[1 - draw_page_num];
    src = video_page_buffer[2];
    line_offset = (uint16_t)(y * 80);
    origin_offset = (uint16_t)(line_offset + ((uint16_t)x >> 2));
    write_mask = (uint8_t)(1 << (x & 3));
    read_map = 0;
    do
    {
        byte_count = (uint16_t)((8000 - (line_offset >> 1)) * 2);
        dst_plane = (uint8_t)((write_mask == 1) ? 0 : ((write_mask == 2) ? 1 : ((write_mask == 4) ? 2 : 3)));
        for(itr = 0; itr < byte_count; itr++)
        {
            src_pixel = ((((int32_t)itr / 80) * SCREEN_WIDTH) + ((itr % 80) * 4) + read_map);
            dst_pixel = (((((int32_t)origin_offset + itr) / 80) * SCREEN_WIDTH) + (((origin_offset + itr) % 80) * 4) + dst_plane);
            /* HACK */ if(dst_pixel < (SCREEN_WIDTH * SCREEN_HEIGHT)) { dst[dst_pixel] = src[src_pixel]; }  /* the Mode Y page runs on past row 199 */
        }
        read_map++;
        write_mask <<= 1;
        if(write_mask >= 9)
        {
            write_mask = 1;
            origin_offset++;
        }
    } while(read_map != 4);
}


/*
    WIZARDS.EXE  seg027
*/

// WZD s027p01
void Shake_Screen(int16_t x, int16_t y)
{
    Copy_Back_To_Off_Shifted(x,y);
    if(x != 0) { Fill(SCREEN_XMIN, SCREEN_YMIN, (x - 1), SCREEN_YMAX, ST_TRANSPARENT); }
    if(y != 0) { Fill(SCREEN_XMIN, SCREEN_YMIN, SCREEN_XMAX, (y - 1), ST_TRANSPARENT); }
}


// WZD s027p02
/*
    Page-flip transition in horizontal slices: copies every 20th row of the off page to the visible page, starting from row offset 19 and going down to 0.
    Copies to the visible page only: there is no Page_Flip().
*/
/* OGBUG: dead code -- no caller */
void Blinds_Fade(void)
{
    int16_t row_in_slice = 0;
    int16_t slice_top = 0;
    for(row_in_slice = 19; row_in_slice >= 0; row_in_slice--)
    {
        for(slice_top = 0; slice_top < 200; slice_top += 20)
        {
            Copy_Off_To_On_Line(0, (slice_top + row_in_slice), 319, (slice_top + row_in_slice), 0);
        }
        Platform_Video_Update();  /* ReMoM shows the visible page only on an update */
    }
    Save_Mouse_On_Page(Pointer_X(), Pointer_Y());
}


// WZD s027p03
/*
    Page-flip transition in 20 x 20 squares: copies the outline of every square, 10 times, each one pixel further in, from the off page to the visible page.
    Copies to the visible page only: there is no Page_Flip().
*/
/* OGBUG: dead code -- no caller */
void Blocks_Fade(void)
{
    int16_t inset = 0;  /* asm: Loop_Var */
    int16_t left = 0;
    int16_t top = 0;
    for(inset = 0; inset < 10; inset++)
    {
        for(left = 0; left < 320; left += 20)
        {
            for(top = 0; top < 200; top += 20)
            {
                Blocks_Fade_Step(left, top, inset);
            }
        }
        Platform_Video_Update();  /* ReMoM shows the visible page only on an update */
    }
    Save_Mouse_On_Page(Pointer_X(), Pointer_Y());
}


// WZD s027p04
/*
    Copies the outline of the 20 x 20 square at (left, top), inset pixels in, from the off page to the visible page.
*/
/* OGBUG: dead code -- its only caller, Blocks_Fade(), has no caller */
void Blocks_Fade_Step(int16_t left, int16_t top, int16_t inset)
{
    int16_t bottom = 0;
    int16_t right = 0;
    right = left + 19;
    bottom = top + 19;
    left += inset;
    top += inset;
    right -= inset;
    bottom -= inset;
    Copy_Off_To_On_Line(left, top, right, top, 0);
    Copy_Off_To_On_Line(left, top, left, bottom, 0);
    Copy_Off_To_On_Line(left, bottom, right, bottom, 0);
    Copy_Off_To_On_Line(right, top, right, bottom, 0);
}


// WZD s027p05
/*
    Page-flip transition: 40 times, Interlaced_Fade_Out() then Interlaced_Fade_In(), so the old frame slides out (odd rows left, even rows right) and the new one slides in behind it.
*/
/* OGBUG: dead code -- no caller */
void Interlaced_Fade(void)
{
    int16_t itr = 0;
    for(itr = 0; itr < 40; itr++)
    {
        Interlaced_Fade_Out();
        Interlaced_Fade_In(itr);
        Platform_Video_Update();  /* ReMoM shows the visible page only on an update */
    }
    Page_Flip();
    Save_Mouse_On_Page(Pointer_X(), Pointer_Y());
}


// WZD s027p06
/*
    Page-flip transition: Interlaced_Fade() on a band of row pairs that grows from the top for 40 steps, then moves down the page, so the new frame comes in on a diagonal.
*/
/* OGBUG: dead code -- no caller */
void Band_Fade(void)
{
    int16_t columns_in = 0;
    int16_t line_count = 0;
    int16_t itr = 0;
    int16_t first_row_pair = 0;
    for(itr = 0; itr < 139; itr++)
    {
        if(itr < 40)
        {
            first_row_pair = 0;
            line_count = (itr + 1);
            columns_in = itr;
        }
        else
        {
            columns_in = 39;
            first_row_pair = (itr - 39);
            if(first_row_pair < 60) { line_count = 40; } else { line_count = (100 - first_row_pair); }
        }
        Band_Fade_Out((first_row_pair * 160), line_count);
        Band_Fade_In(columns_in, (first_row_pair * 160), line_count);
        Platform_Video_Update();  /* ReMoM shows the visible page only on an update */
    }
    Page_Flip();
    Save_Mouse_On_Page(Pointer_X(), Pointer_Y());
}


// WZD s027p07
/*
    Page-flip transition: 40 Push_Left_Fade_Step()s, so the new frame pushes the old one off to the left.
*/
/* OGBUG: dead code -- no caller */
void Push_Left_Fade(void)
{
    int16_t itr = 0;
    for(itr = 0; itr < 40; itr++)
    {
        Push_Left_Fade_Step(itr);
        Platform_Video_Update();  /* ReMoM shows the visible page only on an update */
    }
    Page_Flip();
    Save_Mouse_On_Page(Pointer_X(), Pointer_Y());
}


// WZD s027p08
/*
    Page-flip transition: 40 Push_Right_Fade_Step()s, so the new frame pushes the old one off to the right.
*/
/* OGBUG: dead code -- no caller */
void Push_Right_Fade(void)
{
    int16_t itr = 0;
    for(itr = 0; itr < 40; itr++)
    {
        Push_Right_Fade_Step(itr);
        Platform_Video_Update();  /* ReMoM shows the visible page only on an update */
    }
    Page_Flip();
    Save_Mouse_On_Page(Pointer_X(), Pointer_Y());
}



/*
    WIZARDS.EXE  seg028
*/

// WZD s028p01
void Set_Page_On(void)
{
    current_video_page = video_page_buffer[(draw_page_num)];
}


// WZD s028p02
void Set_Page_Off(void)
{
    current_video_page = video_page_buffer[(1 - draw_page_num)];
}


// WZD s028p03
int16_t Get_Draw_Page_Num(void)
{
    if(current_video_page == video_page_buffer[0]) { return 0; }
    return 1;
}


// WZD s028p04
/*
    switch on/off video memory page
    ...update what is displayer to the user

MS-DOS/IBM-PC: next hardware video refresh reads from different hardware video memory
MS Win: next WM_PAINT event, blit different video back buffer  (manually generate a WM_PAINT event)
SDL2: manually or next SDL_WINDOWEVENT_EXPOSED, blit, copy, and render different video back buffer

*/
void Page_Flip(void)
{

    // MS-DOS & IBM-PC VGA
        // CRT Controller - Address
        // VGA_WaitSync();
    // MS Windows
        // pointer to buffer to render/present
    draw_page_num = (1 - draw_page_num);  // NOTE: this is the only code that changes 'draw_page_num'
    draw_page = video_page_buffer[draw_page_num];
    // DOMSDOS  VGA_WaitSync()
    Set_Page_Off();
    // HERE: what was drawn should now be displayed
#ifdef _STU_DOS

#endif
#ifdef _STU_LIN

#endif
#ifdef _STU_MAC

#endif
// #ifdef _STU_SDL2
    Platform_Palette_Update();
    Platform_Video_Update();
// #endif
#ifdef _STU_WIN
    Pump_Paints();
#endif


}



// WZD s028p05
void Copy_On_To_Off(void)
{
    if(Get_Pointer_Image_Number() != crsr_None) { Copy_On_To_Off_With_Mouse(); }
    else { Copy_On_To_Off_No_Mouse(); }
}

// WZD s028p06
void Copy_On_To_Off_With_Mouse(void)
{
    int16_t mouse_x;
    int16_t mouse_y;
    uint8_t * src;
    uint8_t * dst;
    int16_t itr;
    int16_t itr_rep_movsb;
    int16_t tmp_mouse_x;
    int16_t tmp_mouse_y;
    Save_Mouse_State();
    mouse_x = Pointer_X();
    mouse_y = Pointer_Y();
    src = (uint8_t *)video_page_buffer[draw_page_num];
    dst = (uint8_t *)video_page_buffer[1 - draw_page_num];
    itr = 0;
    while(itr++ < (screen_pixel_size / (screen_pixel_size / 4)))
    {
        itr_rep_movsb = 0;
        while(itr_rep_movsb++ < (screen_pixel_size / 4))
        {
            *dst++ = *src++;
        }
        Restore_Mouse_Off_Page();
        tmp_mouse_x = Pointer_X();
        tmp_mouse_y = Pointer_Y();
        if( (tmp_mouse_x != mouse_x) || (tmp_mouse_y != mouse_y) )
        {
            Check_Mouse_Shape(tmp_mouse_x, tmp_mouse_y);
            Restore_Mouse_On_Page();
            Save_Mouse_On_Page(tmp_mouse_x, tmp_mouse_y);
            Check_Mouse_Shape(tmp_mouse_x, tmp_mouse_y);
            Draw_Mouse_On_Page(tmp_mouse_x, tmp_mouse_y);
            Set_Pointer_Position(tmp_mouse_x, tmp_mouse_y);
        }
    }
    Restore_Mouse_Off_Page();
    Restore_Mouse_State();
}

// WZD s028p07
void Copy_On_To_Off_No_Mouse(void)
{
    uint8_t * src;
    uint8_t * dst;
    uint16_t itr;
    Save_Mouse_State();
    src = (uint8_t *)video_page_buffer[draw_page_num];
    dst = (uint8_t *)video_page_buffer[1 - draw_page_num];
    itr = 0;
    while(itr++ < screen_pixel_size)
    {
        *dst++ = *src++;
    }
    Restore_Mouse_State();
}

// WZD s028p08
void Copy_Off_To_Back(void)
{
    uint16_t * src;
    uint16_t * dst;
    int16_t itr;
    src = (uint16_t *)video_page_buffer[1 - draw_page_num];
    dst = (uint16_t *)video_page_buffer[2];
    itr = 0;
    while(itr++ < (screen_pixel_size / 2))
    {
        *dst++ = *src++;
    }
}

// WZD s028p09
void Copy_Back_To_Off(void)
{
    uint16_t * src;
    uint16_t * dst;
    int16_t itr;
    src = (uint16_t *)video_page_buffer[2];
    dst = (uint16_t *)video_page_buffer[1 - draw_page_num];
    itr = 0;
    while(itr++ < (screen_pixel_size / 2))
    {
        *dst++ = *src++;
    }
}

// WZD s028p10
void Copy_Off_To_Back2(void)
{
    uint16_t * src;
    uint16_t * dst;
    int16_t itr;
    src = (uint16_t *)video_page_buffer[1 - draw_page_num];
    dst = (uint16_t *)video_page_buffer[3];
    itr = 0;
    while(itr++ < (screen_pixel_size / 2))
    {
        *dst++ = *src++;
    }
}

// WZD s028p11
void Copy_Back2_To_Off(void)
{
    uint16_t * src;
    uint16_t * dst;
    int16_t itr;
    src = (uint16_t *)video_page_buffer[3];
    dst = (uint16_t *)video_page_buffer[1 - draw_page_num];
    itr = 0;
    while(itr++ < (screen_pixel_size / 2))
    {
        *dst++ = *src++;
    }
}

// WZD s028p12
/*
    Copies a full screen held plane by plane (16000 bytes of plane 0, then plane 1, 2, 3) to the current draw page. The original selects each plane with the Sequencer map mask
    (out 3C5h, 1 / 2 / 4 / 8) and copies 8000 words to offset 0; the source keeps going across planes. On ReMoM's linear page, plane byte o of plane p is pixel ((o / 80) * 320) + ((o % 80) * 4) + p.
*/
/* OGBUG: dead code -- no caller */
void Copy_Planar_Screen_To_Off(uint8_t * picture)
{
    uint8_t * src = 0;
    int16_t plane = 0;
    uint16_t offset = 0;
    src = picture;
    for(plane = 0; plane < 4; plane++)
    {
        for(offset = 0; offset < 16000; offset++)  /* asm: mov cx, 8000 / rep movsw */
        {
            current_video_page[((offset / 80) * SCREEN_WIDTH) + ((offset % 80) * 4) + plane] = *src++;
        }
    }
}
