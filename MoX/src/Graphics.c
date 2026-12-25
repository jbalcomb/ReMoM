/*
    WIZARDS.EXE
        seg014
        seg015
        seg016

MoO2:
Module: graphcis
Module: regions
Module: shear
*/

#include <stdio.h>   /* fwrite(), fflush() for Dos_Print_String() */
#include <string.h>  /* strchr(), strlen() for Dos_Print_String(); memset() for Set_Video_Mode() */

#include "Fonts.h"
#include "MOX_DEF.h"
#include "MOX_TYPE.h"

#include "Graphics.h"
#include "random.h"  /* g_random_call_count for CALL_TRACE */

#include "../../STU/src/STU_LOG.h"  /* CALL_TRACE */



#define Darken_Fill(_x1_,_y1_,_x2_,_y2_) { Tint_Fill((_x1_), (_y1_), (_x2_), (_y2_), 0); }







// WZD dseg:76DA                                                 BEGIN : ovr014
// WZD dseg:76DA                                                 BEGIN : graphics

// WZD dseg:76DA
int16_t screen_window_x1 = SCREEN_XMIN;
// WZD dseg:76DC
int16_t screen_window_y1 = SCREEN_YMIN;
// WZD dseg:76DE
int16_t screen_window_x2 = SCREEN_XMAX;
// WZD dseg:76E0
int16_t screen_window_y2 = SCREEN_YMAX;

// WZD dseg:76E0                                                 END : graphics
// WZD dseg:76E2                                                 ¿ Init ?

// WZD dseg:76F0
/* the Map Mask of a fill's first byte column, by x1 & 3: the planes from x1 to the column's right end */
uint8_t fill_left_edge_masks[4] = { 15, 14, 12, 8 };
// WZD dseg:76F4
/* the Map Mask of a fill's last byte column, by x2 & 3: the planes from the column's left end to x2 */
uint8_t fill_right_edge_masks[4] = { 1, 3, 7, 15 };

// WZD dseg:76FC
/* the colors run up and back down, built by Create_Gradient_Colors() for Horizontal_Gradient_Fill() and Diagonal_Gradient_Fill() */
uint8_t gradient_color_wave[64] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

// WZD dseg:773C
/* 256 random values 0 to 127: the ripple fills' per-pixel jitter, and Noise_Fill()'s plane masks for the second color (low 4 bits) */
uint8_t gradient_random_bytes[256] = {
     41,  36,  63,   5,  98, 109,  87,  47,  83,  17,  74, 114, 114,  60, 106, 108,
     51,  39,  92,  61,   8,  13,  63,  26,  37,  95,  14,  29,   7,  56,  72,  95,
     51,  19,  78,  73,  68,  60,  12,  39,  32,   4,  91, 126,  10,  57,  38,  32,
     93,  85,  76, 125,  23, 118,  70,  60,  20,  14,  10,  11,  29,  92,  47,  51,
     32,  27,  81, 111,  65, 121,  55, 126,  19,  74,  51, 119,  31, 126,  74,  93,
     45,  80,  21, 115,  69,  65, 103,  81, 108,  69,  49,  56,  51,  60,  34,  35,
    118,  35,  18,  30,  98,  12,  32,  91,  49,  75,  26,   3,  58, 115,  30,  74,
     44,   1, 127,  70,  26,  86, 106,   0,  51, 107,  74,  77,  84,  64, 104,  87,
     63,  21,  87, 127,  46,  93,  15, 103,   4, 112,  88,  74,  98, 127, 106,  16,
     97,  78,  82,  31,  30,  29,  23, 115, 115, 103,  30, 113,   5,  80,  75, 120,
      2,  88, 105,  58,  45,  84,  76,  74,  19,  31,  52, 117,  31,  13, 117,  86,
     84,  32,  85,  37,  90, 127,  54,  80,  51,  35, 117,  77,  80,  84,  17,  46,
     72,  84,  16, 118, 103,  90,  30,  43, 102,  65, 120,  44, 121,   2,   8,  69,
     14,  96,  81,   1,  85,  98,  14,  63, 124,   6,  22,   8,  60,  52,   3,  32,
     24, 113,  19,  91, 101,  85,  79,  50,   6,  63, 106,  22, 121,  71, 107,   5,
     22, 116,  15,  90,  23,  48, 104, 105,  85, 120,  75,  75,  81,  88, 105, 119
};





// WZD s014p01
/*  Init.C */  // void Init_Drivers(int input_type, char * font_file);


// WZD s014p02
/* Init.C */  // void Init_Drivers_No_Video(int input_type, int midi_driver, int sound_channels, char * font_file)


// WZD s014p03
/* Fonts.C */  // Load_Font_File()


// WZD s014p04
void Set_Window(int16_t x1, int16_t y1, int16_t x2, int16_t y2)
{
    SETMIN(x1, SCREEN_XMIN);
    SETMIN(y1, SCREEN_YMIN);
    SETMAX(x2, SCREEN_XMAX);
    SETMAX(y2, SCREEN_YMAX);

    if(x1 > x2) { SWAP(x2,x1); }
    if(y1 > y2) { SWAP(y2,y1); }

    screen_window_x1 = x1;
    screen_window_x2 = x2;
    screen_window_y1 = y1;
    screen_window_y2 = y2;
}


// WZD s014p05
void Reset_Window(void)
{
    screen_window_x1 = SCREEN_XMIN;
    screen_window_x2 = SCREEN_XMAX;
    screen_window_y1 = SCREEN_YMIN;
    screen_window_y2 = SCREEN_YMAX;
}


// WZD s014p06
void Clipped_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color)
{

    if(CLIPPED()) { return; }

    SETMIN(x1, screen_window_x1);
    SETMIN(y1, screen_window_y1);
    SETMAX(x2, screen_window_x2);
    SETMAX(y2, screen_window_y2);
    
    Fill(x1, y1, x2, y2, color);
    
}



// WZD s014p07
void Clipped_Dot(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color)
{

    if(CLIPPED()) { return; }

    Dot(x1, y1, color);

}


// WZD s014p08
void Clipped_Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color)
{
    Clip_Line(x1, y1, x2, y2, ST_FALSE, color, ST_NULL, ST_NULL, ST_NULL);
}


// WZD s014p09
// ; int __cdecl __far Clipped_Multi_Colored_Line(int x1, int y1, int x2, int y2, char *colortbl@, int colornum, int colorpos)
void Clipped_Multi_Colored_Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t colortbl[], int colornum, int colorpos)
{
    Clip_Line(x1, y1, x2, y2, 1, 0, &colortbl[0], colornum, colorpos);
}


// WZD s014p10
/*
; calculates the arguments for, and calls, either
; Line() or Multi_Colored_Line() in a way that
; obeys any limits set through Set_Window()
*/
/*
    Eh?
        clipped_flag = {F,T}
        swap (y1,y1)
        swap (x1,x2)

*/
void Clip_Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t Patterned, uint8_t color, uint8_t colortbl[], int16_t colornum, int16_t colorpos)
{
    int32_t y_delta = 0;
    int32_t x_delta = 0;
    int16_t P_Off_Cutoff = 0;
    int16_t swap_y = 0;
    int16_t swap_x = 0;
    int16_t clipped_flag = 0;

    clipped_flag = ST_FALSE;

    P_Off_Cutoff = 0;

    if(x1 == x2)  /* vertical line */
    {
        if((x1 < screen_window_x1) || (x2 > screen_window_x2))
        {
            clipped_flag = ST_TRUE;
        }
        else
        {
            if(y2 < y1)
            {
                swap_y = y2;
                y2 = y1;
                y1 = swap_y;
                colorpos = (colornum - 1) - colorpos;  /* the line now runs the other way, so the pattern position is mirrored to keep the colors where they were */
            }
            if((y2 < screen_window_y1) || (y1 > screen_window_y2))
            {
                clipped_flag = ST_TRUE;
            }
            else
            {
                SETMIN(y1, screen_window_y1);
                SETMAX(y2, screen_window_y2);
            }
        }
    }
    else  /* not vertical: clip x here; a horizontal line is finished in the y1 == y2 block below */
    {
        if(x2 < x1)
        {
            swap_x = x2;
            x2 = x1;
            x1 = swap_x;

            swap_y = y2;
            y2 = y1;
            y1 = swap_y;

            colorpos = ((colornum - 1) - colorpos);
        }
        y_delta = y2 - y1;
        x_delta = x2 - x1;
        if(x1 < screen_window_x1)
        {
            P_Off_Cutoff = (screen_window_x1 - x1); // count of pixels clipped from the start of the line
            y1 += (y_delta * (screen_window_x1 - x1)) / x_delta;
            x1 = screen_window_x1;
        }
        if(x1 > x2)
        {
            clipped_flag = ST_TRUE;
        }
        else
        {
            if(x2 > screen_window_x2)
            {

                y2 = y1 + (y_delta * (screen_window_x2 - x1)) / x_delta;
                x2 = screen_window_x2;
            }
            if(x2 < x1) { clipped_flag = ST_TRUE; }
        }
    }

    if(y1 == y2)  /* horizontal line */
    {
        if((y1 < screen_window_y1) || (y2 > screen_window_y2))
        {
            clipped_flag = ST_TRUE;
        }
        else
        {
            if(x2 < x1)
            {
                swap_x = x2;
                x2 = x1;
                x1 = swap_x;
            }
            if((x2 < screen_window_x1) || (x1 > screen_window_x2))
            {
                clipped_flag = ST_TRUE;
            }
            else
            {
                if(x1 < screen_window_x1)
                {
                    P_Off_Cutoff = (screen_window_x1 - x1);
                    x1 = screen_window_x1;
                }
                if(x2 > screen_window_x2) { x2 = screen_window_x2; }
            }
        }
    }
    else  /* NOT vertical line */
    {
        if(y2 < y1)
        {
            swap_y = y2;
            y2 = y1;
            y1 = swap_y;
            swap_x = x2;
            x2 = x1;
            x1 = swap_x;
        }
        x_delta = x2 - x1;
        y_delta = y2 - y1;
        if(y1 < screen_window_y1)
        {
            x1 += (x_delta * (screen_window_y1 - y1)) / y_delta;
            y1 = screen_window_y1;
        }
        if(y1 > y2)
        {
            clipped_flag = ST_TRUE;
        }
        else
        {
            if(y2 > screen_window_y2)
            {
                x2 = x1 + (x_delta * (screen_window_y2 - y1)) / y_delta;
                y2 = screen_window_y2;
            }
            if(y2 < y1) { clipped_flag = ST_TRUE; }
        }
    }

    if(clipped_flag == ST_FALSE)
    {
        if(Patterned == ST_FALSE)
        {
            Line(x1, y1, x2, y2, color);
        }
        else
        {
            Multi_Colored_Line(x1, y1, x2, y2, colortbl, colornum, ((colorpos + P_Off_Cutoff) % colornum));
        }
    }

}


// WZD s014p11
/* COPILOT */
/* OGBUG: dead code -- no caller */
/* Draws the outline of the rectangle (x1, y1)-(x2, y2): top and left edges in color1, bottom and right edges in color2. */
void Shaded_Box(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t color1, int16_t color2)
{
    register int16_t left = 0;
    register int16_t top = 0;

    left = x1;
    top = y1;

    /* Top edge */
    Line(left, top, x2, top, color1);

    /* Left edge */
    Line(left, top, left, y2, color1);

    /* Bottom edge: starts x1+1 to avoid overwriting the bottom-left corner */
    Line(left + 1, y2, x2, y2, color2);

    /* Right edge: starts y1+1 to avoid overwriting the top-right corner */
    Line(x2, top + 1, x2, y2, color2);
}

// WZD s014p12
/* COPILOT */
/* OGBUG: dead code -- no caller */
/* Draws the outline of the width x height rectangle at (x, y) in color. */
void Box(int16_t x, int16_t y, int16_t width, int16_t height, int16_t color)
{
    int16_t bottom = 0;
    int16_t right = 0;
    int16_t left = 0;
    int16_t top = 0;

    left = x;
    top = y;

    right = left + width - 1;
    bottom = top + height - 1;

    /* Top edge: (left, top) to (right, top) */
    Line(left, top, right, top, color);

    /* Left edge: (left, top) to (left, bottom) */
    Line(left, top, left, bottom, color);

    /* Bottom edge: (left + 1, bottom) to (right, bottom) */
    Line(left + 1, bottom, right, bottom, color);

    /* Right edge: (right, top + 1) to (right, bottom) */
    Line(right, top + 1, right, bottom, color);
}


// WZD s014p13
/* COPILOT */
/* OGBUG: dead code -- no caller */
/* Box(), drawn with Clipped_Line() so it is clipped to the window. */
void Clipped_Box(int16_t x, int16_t y, int16_t width, int16_t height, int16_t color)
{
    int16_t bottom = 0;
    int16_t right = 0;
    int16_t left = 0;
    int16_t top = 0;

    left = x;
    top = y;

    right = left + width - 1;
    bottom = top + height - 1;

    /* Top edge: (left, top) to (right, top) */
    Clipped_Line(left, top, right, top, (uint8_t)color);

    /* Left edge: (left, top) to (left, bottom) */
    Clipped_Line(left, top, left, bottom, (uint8_t)color);

    /* Bottom edge: (left + 1, bottom) to (right, bottom) */
    Clipped_Line(left + 1, bottom, right, bottom, (uint8_t)color);

    /* Right edge: (right, top + 1) to (right, bottom) */
    Clipped_Line(right, top + 1, right, bottom, (uint8_t)color);
}

// WZD s014p14
/* COPILOT */
/* OGBUG: dead code -- its only caller, Choice_Box(), has no caller */
/* Two nested outlines: the outer one in color1 (top / left) and color3 (bottom / right), the inner one, 1 pixel in, in color2 and color4. */
void Double_Shaded_Box(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t color1, int16_t color2, int16_t color3, int16_t color4)
{
    int16_t left = 0;
    int16_t top = 0;

    left = x1;
    top = y1;

    /* Draw outer rectangle */
    /* Top edge: (x1, y1) to (x2, y1) */
    Line(left, top, x2, top, color1);
    /* Left edge: (x1, y1) to (x1, y2) */
    Line(left, top, left, y2, color1);
    /* Bottom edge: (x1+1, y2) to (x2, y2) */
    Line(left + 1, y2, x2, y2, color3);
    /* Right edge: (x2, y1+1) to (x2, y2) */
    Line(x2, top + 1, x2, y2, color3);

    /* Shrink coordinates for inner rectangle */
    left++;
    top++;
    x2--;
    y2--;

    /* Draw inner rectangle */
    /* Top edge: (left, top) to (x2, top) */
    Line(left, top, x2, top, color2);
    /* Left edge: (left, top) to (left, y2) */
    Line(left, top, left, y2, color2);
    /* Bottom edge: (left+1, y2) to (x2, y2) */
    Line(left + 1, y2, x2, y2, color4);
    /* Right edge: (x2, top+1) to (x2, y2) */
    Line(x2, top + 1, x2, y2, color4);
}


// WZD s014p15
/*
only called for Field Type 10 
FFFFFFFF ft_StringList        = 0Ah

MoO2  void Gradient_Fill(int x1, int y1, int x2, int y2, int fill_type, int * color_array, int color_count, int ripple_count, int seed)

MoO1  fill_type { 1, 3, 7, 13,     15     }
MoM   fill_type { 1, 3, 7,     14, 15, 16 }
MoO2  fill_type { 1, 3,            15, 16 }

1: 
3: "darken"
7: 
13: 
14: 
15: 
16: Gray_Scale_Fill()

Tint_Fill()
Gray_Scale_Fill()
Fill()

    fill_type 3 and 15 are the same except 3 always uses color block 0 (grayscale?)

seg014/Gradient_Fill.asm declares nine parameters (bp+6…bp+16h). The box fill at asm:35-44 pushes six and cleans with add sp, 0Ch, leaving Slope, Scale and Seed reading the caller's own return address and saved registers. Combat.c:8005 passes ST_NULL ×3.
Not reproducible 1:1 — a short-argument call was legal K&R C and is a constraint violation now. Production's padding is the house form used at every other site. Recorded, not to be changed.

For types 5 and 7, remap_block is a color below 256 and otherwise a near pointer into the data segment to an array of colors (see Create_Gradient_Colors()). ReMoM has no 16-bit data-segment
pointers, so only the color form works here; no ReMoM caller uses types 1, 5, 7, 13 or 16 (every field passes 15).
*/
void Gradient_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t fill_type, int16_t remap_block, int16_t Slope, int16_t Scale, int16_t Seed)
{
    switch(fill_type)
    {
        case 0:
        {
        } break;
        case 1:
        {
            Fill(x1, y1, x2, y2, (uint8_t)remap_block);
        } break;
        case 2:
        {
        } break;
        case 3:
        {
            /* darkens: the same as type 15 with remap block 0 */
            Tint_Fill(x1, y1, x2, y2, 0);
        } break;
        case 4:
        {
        } break;
        case 5:
        {
            Horizontal_Gradient_Fill(x1, y1, x2, y2, (intptr_t)remap_block, Slope, Scale, Seed);
        } break;
        case 6:
        {
        } break;
        case 7:
        {
            Diagonal_Gradient_Fill(x1, y1, x2, y2, (intptr_t)remap_block, Slope, Scale, Seed);
        } break;
        case 8:
        {
        } break;
        case 9:
        {
        } break;
        case 10:
        {
        } break;
        case 11:
        {
        } break;
        case 12:
        {
        } break;
        case 13:
        {
            Noise_Fill(x1, y1, x2, y2, remap_block, Slope, Scale, Seed);
        } break;
        case 14:
        {
        } break;
        case 15:
        {
            Tint_Fill(x1, y1, x2, y2, remap_block);
        } break;
        case 16:
        {
            Gray_Scale_Fill(x1, y1, x2, y2, remap_block);
        } break;
        default:
        {
        } break;
    }
}

// WZD s014p16
void Dos_Print_String(char * string)
{
    char * terminator = 0;  // DNE in Dasm
    TRACE_ENTER();
// mov     _SI_string, [bp+string]
// mov     dx, [bp+string]
// mov     ah, 9
// int     21h                             ; DOS - PRINT STRING
//                                         ; DS:DX -> string terminated by "$"
/* PFL: int 21h, ah = 9 writes the string to standard output up to its '$' terminator; this does the same through the C library. OGBUG: dead store -- the asm loads SI from string and never uses it */
    terminator = strchr(string, '$');
    fwrite(string, 1, ((terminator != NULL) ? (size_t)(terminator - string) : strlen(string)), stdout);
    fputc('\n', stdout);                           /* the DOS screen gave way to the game's graphics; a console keeps the line, so end it */
    fflush(stdout);
    TRACE_EXIT();
}



/*
    WZD seg015
*/

// WZD s015p01
/*
    Sets up the VGA for Mode Y: BIOS mode 13h, then unchained (the four planes addressed separately), all of video memory cleared, and the CRTC in byte mode.
    ReMoM has no VGA to program; Init_Video_Drivers() sets up its screen buffers instead and does not call this. Only the clear has a ReMoM counterpart: all four 64 KB planes
    are written, which is the whole of video_memory, so it must not run before Create_Screen_Buffers() has allocated it.
*/
void Set_Video_Mode(void)
{
    /* DOMSDOS  mov ax, 13h / int 10h -- BIOS: set video mode 13h, 320 x 200 in 256 colors */
    /* DOMSDOS  out 3C4h, 4 / in 3C5h / and 0F7h / or 4 / out 3C5h -- Sequencer Memory Mode: chain-4 off, odd/even off */
    memset(video_memory, 0, (256 * 1024));  /* the original writes 32768 zero words to A000:0000 with all four planes enabled */
    /* DOMSDOS  out 3D4h, 14h / in 3D5h / and 0BFh / out 3D5h -- CRTC Underline Location: doubleword mode off */
    /* DOMSDOS  out 3D4h, 17h / in 3D5h / or 40h / out 3D5h -- CRTC Mode Control: byte mode */
    /* DOMSDOS  out 3C4h, 2 -- leaves the Sequencer index on the Map Mask register for the drawing code */
}



/*
    WZD seg016
*/

/*
    The words at the start of seg016's code segment, shared by the plane-by-plane fills.
*/
// WZD seg016:000C
static uint16_t fill_rows = 0;
static uint16_t fill_plane_0_start = 0;
static uint16_t fill_plane_0_width = 0;
static uint16_t fill_plane_1_start = 0;
static uint16_t fill_plane_1_width = 0;
static uint16_t fill_plane_2_start = 0;
static uint16_t fill_plane_2_width = 0;
static uint16_t fill_plane_3_start = 0;
static uint16_t fill_plane_3_width = 0;
static uint16_t fill_row_count = 0;


/*
    Mode Y addressing for the seg016 reconstructions below; not in the original.
    The original writes a byte of VGA memory to the planes chosen by the Sequencer Map Mask (port 3C5h) and reads one plane, chosen by the Graphics Controller Read Map Select
    (port 3CFh). A Mode Y page is four planes of 80-byte rows: byte `offset` of plane `plane` is the linear pixel ((offset / 80) * 320) + ((offset % 80) * 4) + plane.
    A Mode Y page has 16384 bytes per plane (204.8 rows); ReMoM's page holds the 200 visible rows, so a byte past row 199 is skipped.
*/
static void Mode_Y_Store_Byte(uint16_t offset, uint8_t map_mask, uint8_t value)
{
    int16_t plane = 0;
    int32_t pixel = 0;
    for(plane = 0; plane < 4; plane++)
    {
        if((map_mask & (1 << plane)) != 0)
        {
            pixel = (((int32_t)(offset / 80) * SCREEN_WIDTH) + ((offset % 80) * 4) + plane);
            /* HACK */ if(pixel < (SCREEN_WIDTH * SCREEN_HEIGHT)) { current_video_page[pixel] = value; }
        }
    }
}


static uint8_t Mode_Y_Load_Byte(uint16_t offset, int16_t read_map)
{
    int32_t pixel = 0;
    pixel = (((int32_t)(offset / 80) * SCREEN_WIDTH) + ((offset % 80) * 4) + read_map);
    /* HACK */ if(pixel >= (SCREEN_WIDTH * SCREEN_HEIGHT)) { return 0; }
    return current_video_page[pixel];
}


// WZD s016p01
void Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color)
{
    byte_ptr screen_page;
    int16_t width;
    int16_t height;
    uint16_t screen_page_offset;
    uint16_t itr_width;
    uint16_t itr_height;
    width = x2 - x1 + 1;
    height = y2 - y1 + 1;
    screen_page_offset = ((y1 * SCREEN_WIDTH) + x1);
    screen_page = current_video_page + screen_page_offset;
    itr_height = 0;
    while(itr_height < height)
    {
        itr_width = 0;
        while(itr_width < width)
        {
            *(screen_page + (itr_height * SCREEN_WIDTH) + itr_width) = color;
            itr_width++;
        }
        itr_height++;
    }
}


// WZD s016p02
void Dot(int16_t x, int16_t y, uint8_t color)
{
    uint8_t * video_memory;

    video_memory = current_video_page + ((y * SCREEN_WIDTH) + x);

    *video_memory = color;
}


// WZD s016p03
/*
~ Bresenham's Line-Drawing Algorithm  (¿ DDA ?)
always draws left to right  (increasing X direction)
X-Major || Y-Major
¿ *units* of 256 ?
~ single register error accumulation ... optimization to eliminate memory accesses
Per the byte-saving (Assembly) era, allows error conditions to fall through

*/
void Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color)
{
    int16_t temp = 0;
    int16_t x_delta = 0;
    int16_t y_delta = 0;
    int16_t line_increment = 0;
    int16_t length = 0;
    int16_t x_slope = 0;
    int16_t y_slope = 0;
    int16_t x_error = 0;
    int16_t y_error = 0;
    uint8_t * video_memory = 0;  // ES:DI

    if(x2 < x1)
    {
        temp = x2;
        x2 = x1;
        x1 = temp;
        temp = y2;
        y2 = y1;
        y1 = temp;
    }

    x_delta = (x2 - x1);
    y_delta = (y2 - y1);

    line_increment = SCREEN_WIDTH;

    if(y_delta < 0)
    {
        y_delta = -(y_delta);
        line_increment = -(SCREEN_WIDTH);
    }

    if(x_delta < y_delta)
    {
        /* Y Major */
        length = y_delta + 1;
        y_slope = 256;
        if(y_delta != 0)  /* avoid division by zero error condition */
        {
            x_slope = (x_delta * 256) / y_delta;
        }
    }
    else
    {
        /* X Major */
        length = x_delta + 1;
        if(x_delta != 0)  /* avoid division by zero error condition */
        {
            x_slope = 256;
            y_slope = (y_delta * 256) / x_delta;
        }
    }

    video_memory = current_video_page + ((y1 * SCREEN_WIDTH) + x1);

    x_error = 256 / 2;
    y_error = 256 / 2;

    while(length--)
    {
        *video_memory = color;

        x_error += x_slope;

        // if((x_error & 0xFF00) != 0)
        if(x_error >= 256)
        {
            x_error &= 0x00FF;
            video_memory += 1;
        }

        y_error += y_slope;

        // if((y_error & 0xFF00) != 0)
        if(y_error >= 256)
        {
            y_error &= 0x00FF;
            video_memory += line_increment;
        }
    }

}


// WZD s016p04
void Multi_Colored_Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t colortbl[], int16_t colornum, int16_t colorpos)
{
    uint8_t * Repeat_Mark = 0;
    int16_t line_increment = 0;
    int16_t x_slope = 0;
    int16_t length = 0;
    int16_t y_slope = 0;

    int16_t x_delta = 0;
    int16_t y_delta = 0;
    int16_t x_error = 0;
    int16_t y_error = 0;
    int16_t temp = 0;
    uint8_t * color_ptr = 0;
    uint8_t * video_memory = 0;  // ES:DI
    uint8_t color = 0;

    if(x2 < x1)
    {
        temp = x2;
        x2 = x1;
        x1 = temp;
        temp = y2;
        y2 = y1;
        y1 = temp;
    }

    x_delta = (x2 - x1);
    y_delta = (y2 - y1);

    line_increment = SCREEN_WIDTH;

    if(y_delta < 0)
    {
        y_delta = -(y_delta);
        line_increment = -(SCREEN_WIDTH);
    }

    if(x_delta < y_delta)
    {
        /* Y Major */
        length = y_delta + 1;
        y_slope = 256;
        if(y_delta != 0)  /* avoid division by zero error condition */
        {
            x_slope = (x_delta * 256) / y_delta;
        }
    }
    else
    {
        /* X Major */
        length = x_delta + 1;
        if(x_delta != 0)  /* avoid division by zero error condition */
        {
            x_slope = 256;
            y_slope = (y_delta * 256) / x_delta;
        }
    }

    color_ptr = &colortbl[colorpos];
    Repeat_Mark = &colortbl[colornum];

    video_memory = current_video_page + ((y1 * SCREEN_WIDTH) + x1);

    x_error = 256 / 2;
    y_error = 256 / 2;

    while(length--)
    {
        // ~ color = colortbl[colorpos]
        color = *color_ptr++;

        if(color != ST_TRANSPARENT) { *video_memory = color; }

        if(color_ptr == Repeat_Mark) { color_ptr = &colortbl[0]; }

        x_error += x_slope;

        // if((x_error & 0xFF00) != 0)
        if(x_error >= 256)
        {
            x_error &= 0x00FF;
            video_memory += 1;
        }

        y_error += y_slope;

        // if((y_error & 0xFF00) != 0)
        if(y_error >= 256)
        {
            y_error &= 0x00FF;
            video_memory += line_increment;
        }
    }

}


// WZD s016p05
/*
    Builds gradient_color_wave: color_count colors and then the same colors in reverse, 2 * color_count in all.
    A color_array below 256 is the first color of a run (color_array, color_array + 1, ...); otherwise it points at an array of color_count colors.
    The original takes them in registers (DX, BX) from Horizontal_Gradient_Fill() and Diagonal_Gradient_Fill(); its 16-bit value is either a color or a near pointer into the data segment,
    so ReMoM passes it as an intptr_t. The buffer holds 64 colors, so color_count goes up to 32.
*/
void Create_Gradient_Colors(intptr_t color_array, int16_t color_count)
{
    uint8_t * destination = 0;
    uint8_t * source = 0;
    uint16_t itr = 0;
    uint8_t color = 0;

    destination = &gradient_color_wave[0];

    if((uintptr_t)color_array >= 256)
    {
        source = (uint8_t *)color_array;
        itr = color_count;
        while(itr != 0)  /* rep movsb */
        {
            *destination++ = *source++;
            itr--;
        }
        source--;
        itr = color_count;
        do
        {
            *destination++ = *source++;
            source -= 2;
        } while(--itr != 0);
        return;
    }

    color = (uint8_t)color_array;
    itr = color_count;
    do
    {
        *destination++ = color;
        color++;
    } while(--itr != 0);
    color--;
    /* OGBUG: dead store -- here and in the loop below the original also steps SI down, as in the copy from an array above; the run has no source to step */
    itr = color_count;
    do
    {
        *destination++ = color;
        color--;
    } while(--itr != 0);
}


// WZD s016p06
/*
    Fills the rectangle with waves of gradient_color_wave (Create_Gradient_Colors()) running diagonally: in 1/256ths of a color, the wave advances
    (color_count * 128 * ripple_count) / width each column and (color_count * 128 * ripple_count) / height each row, so ripple_count / 4 waves across and ripple_count / 4 down.
    gradient_random_bytes, from the low byte of seed, jitters each pixel by up to a color.
    The original draws a column at a time, one plane each, stepping the Map Mask 1, 2, 4, 8 and then to the next byte column.
*/
void Diagonal_Gradient_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, intptr_t color_array, int16_t color_count, int16_t ripple_count, int16_t seed)
{
    uint16_t wave_length = 0;
    uint8_t random_index = 0;
    uint16_t column_step = 0;
    uint16_t row_step = 0;
    uint16_t column_phase = 0;
    uint16_t row_phase = 0;
    uint16_t column_count = 0;
    uint16_t row_count = 0;
    uint16_t byte_column = 0;
    uint8_t map_mask = 0;
    uint16_t row_offset = 0;
    uint16_t screen_offset = 0;
    uint16_t phase = 0;
    uint16_t wave_index = 0;
    uint16_t itr_height = 0;

    wave_length = (color_count * 2);
    random_index = (uint8_t)seed;

    Create_Gradient_Colors(color_array, color_count);

    /* DOMSDOS  out 3C4h, 2 -- select the Sequencer Map Mask register */

    column_step = (uint16_t)(((uint32_t)(uint16_t)(color_count * 128) * (uint16_t)ripple_count) / (uint16_t)((x2 - x1) + 1));

    row_step = (uint16_t)(((uint32_t)(uint16_t)(color_count * 128) * (uint16_t)ripple_count) / (uint16_t)((y2 - y1) + 1));

    column_phase = 0;

    column_count = ((x2 - x1) + 1);

    row_count = ((y2 - y1) + 1);

    row_offset = (y1 * 80);  /* the original moves ES down to row y1 */

    byte_column = ((uint16_t)x1 >> 2);
    map_mask = 1;
    if((x1 & 3) != 0) { map_mask <<= (x1 & 3); }

    for(;;)
    {
        screen_offset = byte_column;
        /* DOMSDOS  out 3C5h, map_mask -- write to this column's plane */
        column_phase += column_step;
        row_phase = column_phase;
        itr_height = row_count;
        do
        {
            row_phase += row_step;
            phase = row_phase;
            phase += (gradient_random_bytes[random_index++] * 2);
            wave_index = ((phase >> 8) & 63);
            while((int16_t)(wave_index - wave_length) >= 0)
            {
                wave_index -= wave_length;
            }
            Mode_Y_Store_Byte((row_offset + screen_offset), map_mask, gradient_color_wave[wave_index]);
            screen_offset++;
            screen_offset += 79;
        } while(--itr_height != 0);

        if(--column_count == 0) { break; }

        map_mask <<= 1;
        if((int8_t)(map_mask - 9) >= 0)
        {
            map_mask = 1;
            byte_column++;
        }
    }
}


// WZD s016p07
/**
 * Simulates the 16-bit 8-state linear feedback shift register bit-fiddler.
 */
/**
 * Advanced 16-bit LFSR (Linear Feedback Shift Register)
 * Advances the internal state by 8 clock cycles to create pseudo-random entropy.
 */
uint16_t Next_Noise_Seed(uint16_t seed)
{
    int16_t step = 0;
    uint16_t lfsr_state = 0;

    lfsr_state = seed;

    /* Replicate the zero lock-out safety reset tap parameter */
    if(lfsr_state == 0) { lfsr_state = 0x35C8; }

    step = 8;
    do {
        uint16_t feedback_tap = lfsr_state;
        uint16_t working_bits = lfsr_state;

        /* Apply taps using the polynomial characteristic feedback path mask configuration */
        working_bits >>= 1; lfsr_state ^= working_bits; /* Tap Mask #15 */
        working_bits >>= 1; lfsr_state ^= working_bits; /* Tap Mask #14 */
        working_bits >>= 1; 
        working_bits >>= 1; lfsr_state ^= working_bits; /* Tap Mask #12 */
        working_bits >>= 1; 
        working_bits >>= 1; lfsr_state ^= working_bits; /* Tap Mask #10 */
        working_bits >>= 1; 

        /* Tap Mask #5: */
        /* Correctly align high register byte shifts into the lower byte (xor al, bh) */
        lfsr_state ^= ((working_bits >> 8) & 0x00FFU);

        /* Replicate the true x86 Carry flag link between instructions */
        {
            uint16_t carry_flag = lfsr_state & 1; /* shr ax, 1 -> carry flag output */
            
            /* rcr dx, 1 -> captures the carry flag straight into the top bit position */
            feedback_tap = (uint16_t)((feedback_tap >> 1) | (carry_flag << 15));
            
            /* mov ax, dx -> maps the updated state back to the execution register */
            lfsr_state = feedback_tap;
        }

    } while(--step != 0);

    return lfsr_state;
}


// WZD s016p08
void Tint_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t remap_block)
{
    
    byte_ptr screen_page;
    int16_t width;
    int16_t height;
    uint16_t screen_page_offset;
    uint16_t itr_width;
    uint16_t itr_height;
    uint8_t remap_block_index;
    uint8_t remap_color;

    width = x2 - x1 + 1;
    height = y2 - y1 + 1;

    screen_page_offset = ((y1 * SCREEN_WIDTH) + x1);

    screen_page = current_video_page + screen_page_offset;

    itr_height = 0;
    while(itr_height < height)
    {
        itr_width = 0;
        while(itr_width < width)
        {
            remap_block_index = *(screen_page + (itr_height * SCREEN_WIDTH) + itr_width);
            remap_color = *(glass_remap_colors + (remap_block * (16 * 16)) + remap_block_index);
            *(screen_page + (itr_height * SCREEN_WIDTH) + itr_width) = remap_color;
            itr_width++;
        }
        itr_height++;
    }

}


// WZD s016p09
/*
    Turns the rectangle gray. First builds palette_intensity_remap_table from current_palette: each color's brightness, (red + red / 2 + green + green / 2 + blue) / 16, plus
    color_start. Then replaces each pixel of the rectangle with its entry.
    The original does it a plane at a time: for each of the four planes, the byte columns of the rectangle that hold a pixel in that plane, fill_plane_N_start and
    fill_plane_N_width, set from x1 & 3 and x2 & 3.
*/
void Gray_Scale_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t color_start)
{
    uint8_t * palette = 0;
    uint8_t * remap_table = 0;
    uint16_t intensity = 0;
    uint8_t color_component = 0;
    uint16_t itr = 0;
    uint16_t row_offset = 0;
    uint16_t screen_offset = 0;
    uint16_t column_count = 0;
    uint16_t itr_width = 0;
    uint8_t map_mask = 0;
    int16_t read_map = 0;
    uint8_t pixel = 0;

    palette = current_palette;
    remap_table = palette_intensity_remap_table;
    itr = 256;
    do
    {
        intensity = 0;
        color_component = *palette++;
        intensity += color_component;
        color_component >>= 1;
        intensity += color_component;
        color_component = *palette++;
        intensity += color_component;
        color_component >>= 1;
        intensity += color_component;
        color_component = *palette++;
        intensity += color_component;
        intensity >>= 4;
        intensity += color_start;
        *remap_table++ = (uint8_t)intensity;
    } while(--itr != 0);

    fill_plane_0_width = ((((uint16_t)x2 >> 2) - ((uint16_t)x1 >> 2)) + 1);
    fill_plane_1_width = fill_plane_0_width;
    fill_plane_2_width = fill_plane_0_width;
    fill_plane_3_width = fill_plane_0_width;

    fill_plane_0_start = ((uint16_t)x1 >> 2);
    fill_plane_1_start = fill_plane_0_start;
    fill_plane_2_start = fill_plane_0_start;
    fill_plane_3_start = fill_plane_0_start;

    /* the first byte column holds no pixel of the planes left of x1 */
    if((x1 & 3) != 0)
    {
        if((x1 & 3) != 1)
        {
            if((x1 & 3) != 2)
            {
                fill_plane_2_start++;
                fill_plane_2_width--;
            }
            fill_plane_1_start++;
            fill_plane_1_width--;
        }
        fill_plane_0_start++;
        fill_plane_0_width--;
    }

    /* the last byte column holds no pixel of the planes right of x2 */
    if((x2 & 3) != 3)
    {
        if((x2 & 3) != 2)
        {
            if((x2 & 3) != 1)
            {
                fill_plane_1_width--;
            }
            fill_plane_2_width--;
        }
        fill_plane_3_width--;
    }

    /* OGBUG: dead store -- the original computes the row count, y2 + 1 - y1, into CX here; every plane's loop loads its own count before using CX */

    row_offset = (y1 * 80);  /* the original moves ES down to row y1 */

    fill_rows = ((y2 - y1) + 1);

    remap_table = palette_intensity_remap_table;

    /* DOMSDOS  out 3C4h, 2 / out 3C5h, 1 -- write plane 0; out 3CEh, 4 / out 3CFh, 0 -- read plane 0 */
    map_mask = 1;
    read_map = 0;
    screen_offset = fill_plane_0_start;  /* DI and SI, which stay equal */
    column_count = fill_plane_0_width;
    if(column_count != 0)
    {
        fill_row_count = fill_rows;
        do
        {
            itr_width = column_count;
            do
            {
                pixel = Mode_Y_Load_Byte((row_offset + screen_offset), read_map);
                Mode_Y_Store_Byte((row_offset + screen_offset), map_mask, remap_table[pixel]);
                screen_offset++;
            } while(--itr_width != 0);
            screen_offset += (80 - column_count);
        } while(--fill_row_count != 0);
    }

    /* OGBUG: dead store -- the original loads fill_plane_1_width into AX here and overwrites it unread */

    /* DOMSDOS  out 3C4h, 2 / out 3C5h, 2 -- write plane 1; out 3CEh, 4 / out 3CFh, 1 -- read plane 1 */
    map_mask = 2;
    read_map = 1;
    screen_offset = fill_plane_1_start;
    column_count = fill_plane_1_width;
    if(column_count != 0)
    {
        fill_row_count = fill_rows;
        do
        {
            itr_width = column_count;
            do
            {
                pixel = Mode_Y_Load_Byte((row_offset + screen_offset), read_map);
                Mode_Y_Store_Byte((row_offset + screen_offset), map_mask, remap_table[pixel]);
                screen_offset++;
            } while(--itr_width != 0);
            screen_offset += (80 - column_count);
        } while(--fill_row_count != 0);
    }

    /* DOMSDOS  out 3C4h, 2 / out 3C5h, 4 -- write plane 2; out 3CEh, 4 / out 3CFh, 2 -- read plane 2 */
    map_mask = 4;
    read_map = 2;
    screen_offset = fill_plane_2_start;
    column_count = fill_plane_2_width;
    if(column_count != 0)
    {
        fill_row_count = fill_rows;
        do
        {
            itr_width = column_count;
            do
            {
                pixel = Mode_Y_Load_Byte((row_offset + screen_offset), read_map);
                Mode_Y_Store_Byte((row_offset + screen_offset), map_mask, remap_table[pixel]);
                screen_offset++;
            } while(--itr_width != 0);
            screen_offset += (80 - column_count);
        } while(--fill_row_count != 0);
    }

    /* DOMSDOS  out 3C4h, 2 / out 3C5h, 8 -- write plane 3; out 3CEh, 4 / out 3CFh, 3 -- read plane 3 */
    map_mask = 8;
    read_map = 3;
    screen_offset = fill_plane_3_start;
    column_count = fill_plane_3_width;
    if(column_count != 0)
    {
        fill_row_count = fill_rows;
        do
        {
            itr_width = column_count;
            do
            {
                pixel = Mode_Y_Load_Byte((row_offset + screen_offset), read_map);
                Mode_Y_Store_Byte((row_offset + screen_offset), map_mask, remap_table[pixel]);
                screen_offset++;
            } while(--itr_width != 0);
            screen_offset += (80 - column_count);
        } while(--fill_row_count != 0);
    }
}


// WZD s016p10
/*
    Fills the rectangle with vertical bands of gradient_color_wave (Create_Gradient_Colors()): in 1/256ths of a color, the wave advances (color_count * 256 * ripple_count) / width
    each column, so ripple_count / 2 waves across. gradient_random_bytes, from the low byte of seed, jitters each pixel by up to a color.
    The original draws a column at a time, one plane each, stepping the Map Mask 1, 2, 4, 8 and then to the next byte column.
*/
void Horizontal_Gradient_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, intptr_t color_array, int16_t color_count, int16_t ripple_count, int16_t seed)
{
    uint16_t wave_length = 0;
    uint8_t random_index = 0;
    uint16_t column_step = 0;
    uint16_t column_phase = 0;
    uint16_t column_count = 0;
    uint16_t row_count = 0;
    uint16_t byte_column = 0;
    uint8_t map_mask = 0;
    uint16_t row_offset = 0;
    uint16_t screen_offset = 0;
    uint16_t phase = 0;
    uint16_t wave_index = 0;
    uint16_t itr_height = 0;

    wave_length = (color_count * 2);
    random_index = (uint8_t)seed;

    Create_Gradient_Colors(color_array, color_count);

    /* DOMSDOS  out 3C4h, 2 -- select the Sequencer Map Mask register */

    column_step = (uint16_t)(((uint32_t)(uint16_t)(color_count * 256) * (uint16_t)ripple_count) / (uint16_t)((x2 - x1) + 1));

    column_phase = 0;

    column_count = ((x2 - x1) + 1);

    row_count = ((y2 - y1) + 1);

    row_offset = (y1 * 80);  /* the original moves ES down to row y1 */

    byte_column = ((uint16_t)x1 >> 2);
    map_mask = 1;
    if((x1 & 3) != 0) { map_mask <<= (x1 & 3); }

    for(;;)
    {
        screen_offset = byte_column;
        /* DOMSDOS  out 3C5h, map_mask -- write to this column's plane */
        column_phase += column_step;
        phase = column_phase;
        itr_height = row_count;
        do
        {
            wave_index = ((((gradient_random_bytes[random_index++] * 2) + phase) >> 8) & 63);
            while((int16_t)(wave_index - wave_length) >= 0)
            {
                wave_index -= wave_length;
            }
            Mode_Y_Store_Byte((row_offset + screen_offset), map_mask, gradient_color_wave[wave_index]);
            screen_offset++;
            screen_offset += 79;
        } while(--itr_height != 0);

        if(--column_count == 0) { break; }

        map_mask <<= 1;
        if((int8_t)(map_mask - 9) >= 0)
        {
            map_mask = 1;
            byte_column++;
        }
    }
}


// WZD s016p11
/*
    Fills the rectangle with a random dither of color1 and color2: each pixel gets color1, and then color2 where the low 4 bits of gradient_random_bytes pick its plane.
    The random index starts from Next_Noise_Seed(seed) for the first byte column, again for the last, and again for each row of the byte columns between.
    A rectangle inside a single byte column gets only color1.
    OGBUG: unused -- ripple_count, the seventh argument that Gradient_Fill() passes to all three wave fills, is never read
*/
void Noise_Fill(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t color1, int16_t color2, int16_t ripple_count, int16_t seed)
{
    uint16_t scramble_seed = 0;
    uint16_t row_count = 0;
    uint16_t row_skip = 0;
    uint16_t middle_width = 0;
    uint16_t row_offset = 0;
    uint16_t screen_offset = 0;
    uint8_t edge_mask = 0;
    uint8_t random_index = 0;
    uint16_t itr_height = 0;
    uint16_t itr_width = 0;

    scramble_seed = Next_Noise_Seed(seed);

    /* DOMSDOS  out 3C4h, 2 -- select the Sequencer Map Mask register */

    if(((uint16_t)x2 >> 2) == ((uint16_t)x1 >> 2))
    {
        screen_offset = ((uint16_t)x2 >> 2);
        edge_mask = fill_left_edge_masks[(x1 & 3)];
        edge_mask &= fill_right_edge_masks[(x2 & 3)];
        /* DOMSDOS  out 3C5h, edge_mask -- write to the planes from x1 to x2 */
        itr_height = ((y2 + 1) - y1);
        row_offset = (y1 * 80);  /* the original moves ES down to row y1 */
        do
        {
            Mode_Y_Store_Byte((row_offset + screen_offset), edge_mask, (uint8_t)color1);
            screen_offset++;
            screen_offset += 79;
        } while(--itr_height != 0);
        return;
    }

    row_count = ((y2 - y1) + 1);

    row_offset = (y1 * 80);  /* the original moves ES down to row y1 */

    /* the first byte column */
    screen_offset = ((uint16_t)x1 >> 2);
    edge_mask = fill_left_edge_masks[(x1 & 3)];
    random_index = (uint8_t)scramble_seed;
    itr_height = row_count;
    do
    {
        /* DOMSDOS  out 3C5h, edge_mask */
        Mode_Y_Store_Byte((row_offset + screen_offset), edge_mask, (uint8_t)color1);
        /* DOMSDOS  out 3C5h, (random byte & edge_mask) */
        Mode_Y_Store_Byte((row_offset + screen_offset), (gradient_random_bytes[random_index] & edge_mask), (uint8_t)color2);
        screen_offset++;
        screen_offset += 79;
        random_index++;
    } while(--itr_height != 0);

    scramble_seed = Next_Noise_Seed(scramble_seed);

    /* the last byte column */
    screen_offset = ((uint16_t)x2 >> 2);
    edge_mask = fill_right_edge_masks[(x2 & 3)];
    random_index = (uint8_t)scramble_seed;
    itr_height = row_count;
    do
    {
        /* DOMSDOS  out 3C5h, edge_mask */
        Mode_Y_Store_Byte((row_offset + screen_offset), edge_mask, (uint8_t)color1);
        /* DOMSDOS  out 3C5h, (random byte & edge_mask) */
        Mode_Y_Store_Byte((row_offset + screen_offset), (gradient_random_bytes[random_index] & edge_mask), (uint8_t)color2);
        screen_offset++;
        screen_offset += 79;
        random_index++;
    } while(--itr_height != 0);

    scramble_seed = Next_Noise_Seed(scramble_seed);

    /* the byte columns between */
    middle_width = ((((uint16_t)x2 >> 2) - ((uint16_t)x1 >> 2)) - 1);
    if(middle_width == 0) { return; }
    screen_offset = (((uint16_t)x1 >> 2) + 1);
    row_skip = (80 - middle_width);
    random_index = (uint8_t)scramble_seed;
    itr_height = row_count;
    do
    {
        itr_width = middle_width;
        do
        {
            /* DOMSDOS  out 3C5h, 0Fh */
            Mode_Y_Store_Byte((row_offset + screen_offset), 15, (uint8_t)color1);
            /* DOMSDOS  out 3C5h, (random byte & 0Fh) */
            Mode_Y_Store_Byte((row_offset + screen_offset), (gradient_random_bytes[random_index] & 15), (uint8_t)color2);
            screen_offset++;
            random_index++;
        } while(--itr_width != 0);
        screen_offset += row_skip;
        scramble_seed = Next_Noise_Seed(scramble_seed);
        random_index = (uint8_t)scramble_seed;
    } while(--itr_height != 0);
}
