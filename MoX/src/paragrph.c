/*
    WIZARDS.EXE
        seg019

    MoO2
        paragrph
*/

#include "Allocate.h"  /* Allocate_Space() */
#include "MOX_BASE.h"
#include "MOX_BITS.h"
#include "MOX_TYPE.h"



#include "Fields.h"  /* Get_Field_Counter() */
#include "Fonts.h"
#include "paragrph.h"



// dseg:783C                                                 seg017  MoO2 Module: fonts
// dseg:783C 00 00                                           outline_color dw 0                      ; DATA XREF: Set_Outline_Color+6^w ...
// dseg:783E 00 00                                           draw_alias_flag dw 0                    ; DATA XREF: Print_Display+4C^w ...
// dseg:7840
int16_t paragraph_lines_allocated = 0;
/* OGBUG  dead store -- Allocate_Paragraph_Lines() sets it and nothing reads it (one reference in WIZARDS.EXE, the write) */

// dseg:7842
int16_t exclusion_count = 0;

// dseg:7844                                                 seg020  MoO2 Module: palette
// dseg:7844 FF FF                                           cycle_direction_flag dw 0FFFFh          ; DATA XREF: Reset_Cycle_Palette_Color+3^w ...



// WZD dseg:E82A                                                 BEGIN: paragrph

// WZD dseg:E82A
int16_t * paragraph_line_offset;
int16_t * paragraph_line_y_start;
int16_t * paragraph_line_x_end;
int16_t * paragraph_line_x_start;

// WZD dseg:E83A
int16_t paragraph_max_lines;

// WZD dseg:E83C
int16_t exclusion_area_y2[4];

// WZD dseg:E844
int16_t exclusion_area_x2[4];

// WZD dseg:E84C
int16_t exclusion_area_y1[4];

// WZD dseg:E854
int16_t exclusion_area_x1[4];





/*
    WIZARDS.EXE  seg019
*/

// WZD s019p01
/*

    print_type
        0: Print()
        1: Print_Right()
        2: Print_Centered()
        3: Print_Full()
*/
void Print_Paragraph(int16_t x, int16_t y, int16_t max_width, char * string, int16_t print_type)
{
    int16_t itr;

    Mark_Paragraph(x, y, max_width, string);

    for(itr = 0; itr < paragraph_max_lines; itr++)
    {

        switch(print_type)
        {

            case 0:  /* left */
            {
                Print(paragraph_line_x_start[itr], paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]]);
            } break;

            case 1:  /* right */
            {
                /* OGBUG  max_width is pushed as a fourth argument (`add sp, 8`) to the three-parameter Print_Right(); it is never read */
                Print_Right(paragraph_line_x_end[itr], paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]]);
            } break;

            case 2:  /* centered */
            {
                /* OGBUG  max_width is pushed as a fourth argument (`add sp, 8`) to the three-parameter Print_Centered(); it is never read */
                Print_Centered(((paragraph_line_x_start[itr] + paragraph_line_x_end[itr]) / 2), paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]]
                );
            } break;
            
            case 3:  /* justified */
            {

                if((paragraph_max_lines - 1) == itr)  /* last line */
                {

                    Print(
                        paragraph_line_x_start[itr],
                        paragraph_line_y_start[itr],
                        &string[paragraph_line_offset[itr]]
                    );

                }
                else
                {

                    Print_Full(
                        paragraph_line_x_start[itr],
                        paragraph_line_y_start[itr],
                        &string[paragraph_line_offset[itr]],
                        (paragraph_line_x_end[itr] - paragraph_line_x_start[itr])
                    );

                }

            } break;

        }

    }

    Remove_Paragraph_Marks(string);

    exclusion_count = 0;

}

// WZD s019p02
/*
OGBUG: dead code -- nothing in WIZARDS.EXE calls it
Mark_Paragraph() string into width at (x, y), then prints every line left-aligned (align 0), right-aligned (1) or centered (2)
*/
void Clipped_Print_Paragraph(int16_t x, int16_t y, int16_t width, char * string, int16_t align)
{
    int16_t itr = 0;

    Mark_Paragraph(x, y, width, string);

    for(itr = 0; itr < paragraph_max_lines; itr++)
    {

        switch(align)
        {

            case 0:
            {

                Clipped_Print(paragraph_line_x_start[itr], paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]]);

            } break;

            case 1:
            {

                Clipped_Print_Right(paragraph_line_x_end[itr], paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]]);  /* NOTE  the asm also pushes width (add sp, 8); Clipped_Print_Right() reads only x, y, string */

            } break;

            case 2:
            {

                Clipped_Print_Centered(((paragraph_line_x_start[itr] + paragraph_line_x_end[itr]) / 2), paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]]);  /* NOTE  the asm also pushes width (add sp, 8); Clipped_Print_Centered() reads only x, y, string */

            } break;

        }

    }

    Remove_Paragraph_Marks(string);

    exclusion_count = 0;

}


// WZD s019p03
/*
OGBUG: dead code -- nothing in WIZARDS.EXE calls it
Mark_Paragraph() string into width at (x, y) and adds a field for each link in it - the text between a pair of char 4 marks - that sets *variable to the link's number (1, 2, ...)
    align 0 left, 1 right, 2 centered, 3 justified (the last line left-aligned): the link x positions follow the same layout
*/
void Add_Paragraph_Fields(int16_t x, int16_t y, int16_t width, char * string, int16_t align, int16_t * variable, char * hotkey, int16_t help)
{
    int16_t link_x2[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    int16_t link_x1[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    uint8_t * font_widths = 0;
    int16_t line_string_width = 0;
    int16_t space_extension = 0;
    int16_t line_space_count = 0;
    int16_t spread_pixels = 0;
    int16_t spaces_drawn = 0;
    int16_t link_on = 0;
    int16_t link_count = 0;
    int16_t link_number = 0;
    int16_t first_field_idx = 0;
    int16_t line_char = 0;
    int16_t justify_width = 0;
    int16_t line_char_idx = 0;
    int16_t line_x = 0;
    int16_t font_spacing = 0;
    int16_t font_height = 0;
    int16_t itr_chars = 0;
    int16_t itr_lines = 0;

    font_widths = (uint8_t *)(font_style_data + FONT_HDR_POS_CURRENT_FONT_WIDTHS);

    font_height = Far_Peek_Byte(font_style_data, FONT_HDR_POS_HEIGHT);

    font_spacing = Far_Peek_Byte(font_style_data, FONT_HDR_POS_CURRENT_HORIZONTAL_SPACING);

    first_field_idx = Get_Field_Counter();

    link_number = 1;

    Mark_Paragraph(x, y, width, string);

    justify_width = 0;

    for(itr_lines = 0; itr_lines < paragraph_max_lines; itr_lines++)
    {

        line_string_width = Get_String_Width(&string[paragraph_line_offset[itr_lines]]);

        if(((paragraph_max_lines - 1) == itr_lines) && (align == 3))
        {

            align = 0;

        }

        switch(align)
        {

            case 0:
            {

                line_x = paragraph_line_x_start[itr_lines];

            } break;

            case 1:
            {

                line_x = (paragraph_line_x_end[itr_lines] - line_string_width);

            } break;

            case 2:
            {

                line_x = (((paragraph_line_x_start[itr_lines] + paragraph_line_x_end[itr_lines]) / 2) - (line_string_width / 2));

            } break;

            case 3:
            {

                line_x = paragraph_line_x_start[itr_lines];

                justify_width = (paragraph_line_x_end[itr_lines] - line_x);

                if(justify_width < 0)
                {

                    justify_width = 0;

                }

                if(justify_width != 0)
                {

                    spaces_drawn = 0;

                    spread_pixels = 0;

                    itr_chars = paragraph_line_offset[itr_lines];

                    line_space_count = 0;

                    /* OGBUG  the last test compares the INDEX with 29 (asm: cmp si, 1Dh), not string[itr_chars] - every other end-of-line code is tested on the character */
                    while(
                        (string[itr_chars] != 0)
                        &&
                        (string[itr_chars] != 13)
                        &&
                        (string[itr_chars] != 20)
                        &&
                        (string[itr_chars] != 25)
                        &&
                        (string[itr_chars] != 21)
                        &&
                        (itr_chars != 29)
                    )
                    {

                        if(string[itr_chars] == ' ')
                        {

                            line_space_count++;

                        }

                        itr_chars++;

                    }

                    if(line_space_count == 0)
                    {

                        justify_width = 0;

                    }

                    justify_width -= line_string_width;

                    if(justify_width <= 0)
                    {

                        justify_width = 0;

                    }
                    else
                    {

                        spread_pixels = (justify_width % line_space_count);

                        space_extension = (justify_width / line_space_count);

                    }

                }

            } break;

        }

        line_char_idx = paragraph_line_offset[itr_lines];

        link_count = 0;

        link_on = ST_FALSE;

        while(1)
        {

            line_char = string[line_char_idx];  /* asm: mov al, [bx] / cbw - a signed char */

            /* end-of-line codes: 0, 21, 13, 20, 25, 29 */
            if((line_char == 0) || (line_char == 21) || (line_char == 13) || (line_char == 20) || (line_char == 25) || (line_char == 29))
            {

                break;

            }

            if(line_char == 4)
            {

                if(link_on == ST_FALSE)
                {

                    link_on = ST_TRUE;

                    link_x1[link_count] = line_x;

                }
                else
                {

                    link_on = ST_FALSE;

                    link_x2[link_count] = line_x;

                    link_count++;

                }

            }

            if(line_char >= ' ')
            {

                line_x += (font_widths[(line_char - ' ')] + font_spacing);

                if((justify_width != 0) && (line_char == ' '))
                {

                    line_x += space_extension;

                    if(spaces_drawn < spread_pixels)
                    {

                        line_x++;

                    }

                    spaces_drawn++;

                }

            }

            line_char_idx++;

        }

        for(itr_chars = 0; itr_chars < link_count; itr_chars++)
        {

            Add_Hidden_Value_Field(first_field_idx, variable, link_number, (link_x1[itr_chars] - 1), (paragraph_line_y_start[itr_lines] - 1), link_x2[itr_chars], (paragraph_line_y_start[itr_lines] + font_height), hotkey, help);

            link_number++;

        }

    }

    Remove_Paragraph_Marks(string);

}


// WZD s019p04
/*


    initialized and never changed:
        x
        y
        full_width
        string
        font_height
        spacing
        line_feed

    string_widths is just a pointer to the current font widths

*/
void Mark_Paragraph(int16_t x, int16_t y, int16_t full_width, char * string)
{
    uint8_t * string_widths;
    int16_t x_override;
    int16_t Line_Width;
    int16_t DrawPos_Override;
    char character;
    int16_t blank_pos;
    int16_t skip_flag;
    int16_t xmax;
    int16_t ypos;
    int16_t xmin;
    int16_t tab;
    int16_t line_feed;
    int16_t spacing;
    int16_t font_height;
    int16_t str_ptr;
    int16_t itr_exclusion_count;
    int16_t temp_ptr;

    str_ptr = 0;
    paragraph_max_lines = 0; // ; the amount of elements in the VGA_TextLine_ arrays
    x_override = -1;
    string_widths = (uint8_t *)(font_style_data + FONT_HDR_POS_CURRENT_FONT_WIDTHS);

    font_height = Far_Peek_Byte(font_style_data, FONT_HDR_POS_HEIGHT);
    spacing = Far_Peek_Byte(font_style_data, FONT_HDR_POS_CURRENT_HORIZONTAL_SPACING);
    line_feed = Far_Peek_Byte(font_style_data, FONT_HDR_POS_CURRENT_BASE_HEIGHT);
    ypos = y;

    xmin = 0;  // DNE in Dasm
    xmax = 0;  // DNE in Dasm
    Line_Width = 0;  // DNE in Dasm

    while(string[str_ptr] != '\0')
    {

        skip_flag = 0;

        if(x_override == -1)
        {
            xmin = x;
            xmax = x + full_width - 1;
        }
        else
        {
            xmin = x_override;
            xmax = x + full_width - 1;
            x_override = -1;
        }

        /*
            BEGIN:  Line Limits / Exclusion Areas
        */
        {
            for(itr_exclusion_count = 0; (itr_exclusion_count < exclusion_count) && (skip_flag == ST_FALSE); itr_exclusion_count++)
            {
                if(
                    (
                        (exclusion_area_y1[itr_exclusion_count] <= ypos)
                        &&
                        (exclusion_area_y2[itr_exclusion_count] >= ypos)
                    )
                    ||
                    (
                        (exclusion_area_y1[itr_exclusion_count] <= (ypos + line_feed))
                        &&
                        (exclusion_area_y2[itr_exclusion_count] >= (ypos + font_height))
                    )
                )
                {
                    if((exclusion_area_x2[itr_exclusion_count] > xmin) && (exclusion_area_x1[itr_exclusion_count] < xmax))
                    {
                        if(exclusion_area_x1[itr_exclusion_count] > xmin) { xmax = (exclusion_area_x1[itr_exclusion_count] - 1); }
                        else { xmin = (exclusion_area_x2[itr_exclusion_count] + 1); }
                    }
                    if(xmin >= xmax) { skip_flag = ST_TRUE; }
                }
            }
        }
        /*
            END:  Line Limits / Exclusion Areas
        */

        if(skip_flag == ST_FALSE)
        {

            if((ypos + font_height) >= SCREEN_HEIGHT)
            {

                goto Error;

            }

            Line_Width = xmax - xmin + 1;  // we just didn't skip, so (xmin <= xmax)

            blank_pos = -1;

            tab = -1;

            temp_ptr = str_ptr;

            while( -(spacing) <= Line_Width )
            {

                character = string[temp_ptr];

                if(character >= 0x20)
                {

                    Line_Width -= string_widths[(character - 32)] + spacing;

                    if(character == 0x20) { blank_pos = temp_ptr; }
                }
                else  /* LT ASCII SPACE ∴ Non-Printable ∴ Control Character */
                {

                    if(
                        character == 0x14   /*  ASCII  14h  20d  DC4 (device control 4)      */
                        ||
                        character == 0x0D   /*  ASCII  0Dh  13d  CR  (carriage return)       */
                        ||
                        character == 0x00   /*  ASCII  00h  00d  NUL (null)                  */
                        ||
                        character == 0x19   /*  ASCII  19h  25d  EM  (end of medium)         */
                        ||
                        character == 0x1D   /*  ASCII  1Dh  29d  GS  (group separator)       */
                    )
                    {
                        Line_Width = (-(spacing) - 1);  // ¿ this makes it take the other branch at the top of the loop ?
                        tab = character;
                    }
                }
                
                temp_ptr++;
            }  /* while( -(spacing) <= Line_Width ) */

            if(tab == 0) { temp_ptr -= 1; }
        
            if(tab != -1)  /* the current character in the string IS NOT a control-character */
            {
                paragraph_line_x_start[paragraph_max_lines] = xmin;
                paragraph_line_x_end[paragraph_max_lines] = xmax;
                paragraph_line_y_start[paragraph_max_lines] = ypos;
                paragraph_line_offset[paragraph_max_lines] = str_ptr;
                paragraph_max_lines++;

                if(tab == 0x19)  /*  ASCII  19h  25d  EM (end of medium)          */
                {
                    // HERE: the *character* in the string is the byte after the control-character that we just previously matched and set up for process
                    /* OGBUG  both digits are read from string[temp_ptr]: the first digit is used twice ("42" gives 44, always 11 x the first digit), the second digit is never read */
                    DrawPos_Override =  ((string[temp_ptr] + -48) * 10);
                    DrawPos_Override +=  (string[temp_ptr] + -48);

                    ypos = DrawPos_Override - line_feed;

                    temp_ptr += 2;
                }
                if(tab == 0x1D)  /*  ASCII  1Dh  29d  GS (group separator)        */
                {
                    /* OGBUG  same as the 19h code: the first digit is read twice */
                    DrawPos_Override =  ((string[temp_ptr] + -48) * 10);
                    DrawPos_Override +=  (string[temp_ptr] + -48);

                    ypos -= line_feed;  // ; negate the new line that follows

                    x_override = DrawPos_Override;  // ; entirely independent of the current draw locations!

                    temp_ptr += 2;
                }

                str_ptr = temp_ptr;
            }
            else  /* if(tab != -1) */
            {
                paragraph_line_x_start[paragraph_max_lines] = xmin;
                paragraph_line_x_end[paragraph_max_lines] = xmax;
                paragraph_line_y_start[paragraph_max_lines] = ypos;
                paragraph_line_offset[paragraph_max_lines] = str_ptr;
                paragraph_max_lines++;

                // BTB, Remove_Paragraph_Marks() goes back through the string and replaces these with  ASCII SPACE  0x20  32
                if(blank_pos != -1)
                {
                    string[blank_pos] = 0x15;  /*  ASCII  19h  25d  EM (end of medium)          */
                    str_ptr = blank_pos + 1;
                }

            }

        }  /* if(skip_flag == ST_FALSE) */

        // @@StringLoopTail
        if( (x + full_width - 1) <= xmax) { ypos += line_feed; }
        else { x_override = (xmax + 1); }

    }  /* while(string[str_ptr] != '\0') */


goto Done;


Error:
    paragraph_max_lines = 0;
    goto Done;


Done:

    return;  // DNE in Dasm - VSBS
}

// WZD s019p05
int16_t Get_Paragraph_Max_Height(int16_t max_width, char * string)
{
    int16_t ymax;
    int16_t font_height;
    font_height = Far_Peek_Byte(font_style_data, FONT_HDR_POS_HEIGHT);
    Mark_Paragraph(0, 0, max_width, string);
    if(paragraph_max_lines >= 1)
    {
        ymax = (paragraph_line_y_start[(paragraph_max_lines - 1)] + font_height);
        Remove_Paragraph_Marks(string);
    }
    else
    {
        ymax = 0;
    }
    return ymax;
}


// WZD s019p06
int16_t Get_Paragraph_Max_Width(int16_t max_width, char * string, int16_t print_type)
{
    int16_t x2max = 0;
    int16_t x1min = 0;
    int16_t width = 0;
    int16_t xc = 0;
    int16_t x2 = 0;
    int16_t xmax = 0;
    int16_t itr = 0;
    int16_t x1 = 0;

    Mark_Paragraph(0, 0, max_width, string);

    x1min = 1000;
    x2max = 0;

    for(itr = 0; itr < paragraph_max_lines; itr++)
    {
        width = Get_String_Width(&string[paragraph_line_offset[itr]]);

        switch(print_type)
        {
            case 0:  /* left */
            {
                x1 = paragraph_line_x_start[itr];
                x2 = (x1 + width);
            } break;
            case 1:  /* right */
            {
                x2 = paragraph_line_x_end[itr];
                x1 = (x2 - width);
            } break;
            case 2:  /* centered */
            {
                xc = ((paragraph_line_x_end[itr] + paragraph_line_x_start[itr]) / 2);
                x1 = (xc - (width / 2));
                x2 = (xc + (width / 2));
            } break;
            case 3:  /* justified */
            {
                x1 = paragraph_line_x_start[itr];
                x2 = paragraph_line_x_end[itr];
            } break;
        }

        if(x1 < x1min) { x1min = x1; }
        if(x2 > x2max) { x2max = x2; }

    }

    Remove_Paragraph_Marks(string);

    xmax = ((x2max - x1min) + 1);

    return xmax;
}


// WZD s019p07
void Reset_Paragraph_Exclusions(void)
{
    exclusion_count = 0;
}


// WZD s019p08
void Set_Paragraph_Exclusion_Area(int16_t x1, int16_t y1, int16_t x2, int16_t y2)
{
    if(exclusion_count < 4)
    {
        exclusion_area_x1[exclusion_count] = x1;
        exclusion_area_y1[exclusion_count] = y1;
        exclusion_area_x2[exclusion_count] = x2;
        exclusion_area_y2[exclusion_count] = y2;
        
        exclusion_count++;
    }
}


// WZD s019p09
/* OGBUG: dead code -- no caller */
/*
    Set_Paragraph_Exclusion_Area() for the rectangle a picture covers with its top left at (x1, y1), its width and height from the picture's header.
*/
void Set_Paragraph_Exclusion_Picture(int16_t x1, int16_t y1, SAMB_ptr picture)
{
    int16_t width = 0;
    int16_t height = 0;
    width = Far_Peek_Word(picture, FLIC_HDR_POS_WIDTH);
    height = Far_Peek_Word(picture, FLIC_HDR_POS_HEIGHT);
    if(exclusion_count < 4)
    {
        exclusion_area_x1[exclusion_count] = x1;
        exclusion_area_y1[exclusion_count] = y1;
        exclusion_area_x2[exclusion_count] = (x1 + width - 1);
        exclusion_area_y2[exclusion_count] = (y1 + height - 1);
        exclusion_count++;
    }
}


// WZD s019p10
void Remove_Paragraph_Marks(char * string)
{
    int16_t itr;
    itr = 0;
    while(string[itr] != '\0')
    {
        if(string[itr] == 0x15)  /*  ASCII  19h  25d  EM (end of medium)          */
        {
            string[itr] = 0x20;  /*  ASCII  20h  32d  SPACE                       */
        }
        itr++;
    }
}


// WZD s019p11
// Get_Font_Height()


// WZD s019p12
// Get_Font_Max_Width()  (Fonts.c)


// WZD s019p13
/*
Mark_Paragraph() string into max_width at (x, y) and draws its lines into bitmap, then removes the paragraph marks and clears the exclusion areas (exclusion_count = 0)
    print_type 0 left, 1 right, 2 centered, 3 justified (the last line left-aligned)
    if any line would reach SCREEN_HEIGHT, Mark_Paragraph() keeps no lines and nothing is drawn: the limit is the screen's height, not the bitmap's
*/
void Print_Paragraph_To_Bitmap(int16_t x, int16_t y, int16_t max_width, char * string, int16_t print_type, SAMB_ptr bitmap)
{
    int16_t itr;
    Mark_Paragraph(x, y, max_width, string);
    for(itr = 0; itr < paragraph_max_lines; itr++)
    {
        switch(print_type)
        {
            case 0:  /* left */
            {
                Print_To_Bitmap(paragraph_line_x_start[itr], paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]], bitmap);
            } break;
            case 1:  /* right */
            {
                /* OGBUG  max_width is pushed as an extra argument before bitmap (x, y, string, max_width, bitmap; `add sp, 0Ah`), as Print_Paragraph() passes it to Print_Right(), where it
                   is never read. Print_Right_To_Bitmap() takes (x, y, string, bitmap), so here max_width is read as the bitmap segment and the real bitmap is not: the text would go into the
                   low-memory segment numbered max_width. Unreachable: both callers pass print_type 0. ReMoM passes bitmap */
                /* HACK */ Print_Right_To_Bitmap(paragraph_line_x_end[itr], paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]], bitmap);
            } break;
            case 2:  /* centered */
            {
                /* OGBUG  max_width is pushed as an extra argument before bitmap (x, y, string, max_width, bitmap; `add sp, 0Ah`), as Print_Paragraph() passes it to Print_Centered(), where
                   it is never read. Print_Centered_To_Bitmap() takes (x, y, string, bitmap), so here max_width is read as the bitmap segment and the real bitmap is not: the text would go
                   into the low-memory segment numbered max_width. Unreachable: both callers pass print_type 0. ReMoM passes bitmap */
                /* HACK */ Print_Centered_To_Bitmap(((paragraph_line_x_start[itr] + paragraph_line_x_end[itr]) / 2), paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]], bitmap);
            } break;
            case 3:  /* justified */
            {
                if((paragraph_max_lines - 1) != itr)
                {
                    Print_Full_To_Bitmap(paragraph_line_x_start[itr], paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]], (paragraph_line_x_end[itr] - paragraph_line_x_start[itr]), bitmap);
                }
                else  /* last line */
                {
                    Print_To_Bitmap(paragraph_line_x_start[itr], paragraph_line_y_start[itr], &string[paragraph_line_offset[itr]], bitmap);
                }

            } break;
        }
    }
    Remove_Paragraph_Marks(string);
    exclusion_count = 0;
}


// WZD s019p14
void Allocate_Paragraph_Lines(void)
{
    paragraph_lines_allocated = ST_TRUE;
    paragraph_line_x_start = (int16_t *)Allocate_Space(8);  /* 8 PR, 128 B */
    paragraph_line_x_end = (int16_t *)Allocate_Space(8);
    paragraph_line_y_start = (int16_t *)Allocate_Space(8);
    paragraph_line_offset = (int16_t *)Allocate_Space(8);
}
