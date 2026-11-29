/*

    WIZARDS.EXE
    ovr149
    ~== TEXTBOX
    Confirmation, Warn, Selection, Notify, Help

*/
#include "Allocate.h"
#include "FLIC_Draw.h"
#include "Fields.h"
#include "Fonts.h"
#include "GENDRAW.h"
#include "Graphics.h"
#include "LBX_Load.h"
#include "MOX_DAT.h"
#include "MOX_BASE.h"
#include "MOX_TYPE.h"

#include "../../MoX/src/Help.h"
#include "Video.h"
#include "paragrph.h"

#include <string.h>     /* memcpy() memset(), stu_strcat(), stu_strcpy(), stricmp() */



// WZD dseg:7118                                                 BEGIN:  ovr159 - Initialized Data

// WZD dseg:7118
uint8_t COL_HLP_Titles[] = { 185, 47, 47, 47, 47 };

// WZD dseg:711D
uint8_t COL_HLP_Text[] = { 184, 55, 55, 55, 55 }; 

// WZD dseg:7122
char HELP_lbx_file__ovr159[] = "HELP";

// WZD dseg:7127
char help_lbx_file__ovr159[] = "help";

// WZD dseg:7127                                                 END:  ovr159 - Initialized Data




/*
    WIZARDS.EXE  ovr159
*/

// WZD o159p01
// drake178: GUI_Help_RedrawFn()
// MoO2  Module: TEXTBOX  Draw_Help_Entry_()
/*
MoO2
Module: TEXTBOX
    code (0 bytes) Draw_Help_Entry_
    Address: 01:000A59A1
        Locals:
*/
void Draw_Help_Entry(int16_t help_entry_idx)
{
    SAMB_ptr help_pict_segs[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    SAMB_ptr help_pict_seg = 0;
    int16_t image_start_top = 0;
    int16_t old_fields_count = 0;
    int16_t pict_width = 0;
    int16_t pict_height = 0;
    int16_t current_entry_idx = 0;
    SAMB_ptr near_buffer_save = 0;
    int16_t title_font_height = 0;
    int16_t pict_y1 = 0;
    int16_t pict_x1 = 0;
    int16_t max_height = 0;
    int16_t max_width = 0;
    int16_t include_entry = 0;
    int16_t title_height = 0;
    int16_t title_top = 0;
    int16_t title_indent = 0;
    int16_t entry_count = 0;
    int16_t window_max_y = 0;
    int16_t scroll_top = 0;
    int16_t scroll_left = 0;
    int16_t bottom_roll_height = 0;
    int16_t top_roll_height = 0;
    int16_t itr_entries = 0;
    SAMB_ptr EMS_PFBA = 0;  /* CLAUDE: the asm's EMM_PageFrame.  Not renamed: SAVE_SCREEN_SEG / RESTORE_SCREEN_SEG (GENDRAW.h) write EMS_PFBA, and this local shadows the global of that name. */
    int16_t total_text_height = 0;
    SAMB_ptr scroll_bottom_seg = 0;
    SAMB_ptr scroll_body_seg = 0;
    int16_t entry_idx = 0;  // _DI_
    int16_t text_y = 0;  // _SI_
    Copy_On_To_Off_Page();
    Set_Mouse_List(1, mouse_list_default);
    /*
        BEGIN:  Text Box Startup
    */
    SAVE_SCREEN_SEG
    old_fields_count = fields_count;
    fields_count = 0;
    near_buffer_save = Allocate_First_Block(_screen_seg, 252);  // 252 * 16 = 4032 bytes ... 4000 / 16 + 1 + 1
    memcpy(&near_buffer_save[0], &near_buffer[0], 4000);
    help_pict_seg = Allocate_Next_Block(_screen_seg, 250);  // 250 * 16 = 4000 bytes
    Near_Allocate_Mark();
    help_data_near_buffer = (struct s_HELP_DATA *)Near_Allocate_First(sizeof(struct s_HELP_DATA));
    /*
        END:  Text Box Startup
    */
    entry_count = 0;
    include_entry = 1;
    max_width = 0;
    max_height = 0;
    entry_idx = help_entry_idx;
    while(include_entry != 0)
    {
        LBX_Load_Data_Static(HELP_lbx_file__ovr159, 2, (SAMB_ptr)help_data_near_buffer, entry_idx, 1, sizeof(struct s_HELP_DATA));
        include_entry = help_data_near_buffer->Include_Entry;
        if(include_entry == ST_UNDEFINED)
        {
            entry_idx++;
        }
        else
        {
            entry_idx = include_entry;
        }
        if(help_data_near_buffer->lbx_name[0] == ST_NULL)
        {
            help_pict_segs[entry_count] = ST_NULL;
        }
        else
        {
            help_pict_segs[entry_count] = LBX_Reload_Next(help_data_near_buffer->lbx_name, help_data_near_buffer->lbx_entry, _screen_seg);
            Reset_Animation_Frame(help_pict_segs[entry_count]);
            Draw_Picture_To_Bitmap(help_pict_segs[entry_count], help_pict_seg);
            Get_Bitmap_Actual_Size(help_pict_seg, &pict_x1, &pict_y1, &pict_width, &pict_height);
            if(pict_width > max_width)
            {
                max_width = pict_width;
            }
            if(pict_height > max_height)
            {
                max_height = pict_height;
            }
        }
        entry_count++;
    }
    if(max_width != 0)
    {
        max_width += 6;
    }
    title_font_height = 9;
    if(max_height > title_font_height)
    {
        title_top = ((max_height - title_font_height) / 2);
        pict_y1 = 0;
        title_height = (max_height + 2);
    }
    else
    {
        pict_y1 = ((title_font_height - max_height) / 2);
        title_top = 0;
        title_height = (title_font_height + 2);
    }
    title_indent = max_width;
    scroll_body_seg = LBX_Reload_Next(help_lbx_file__ovr159, 0, _screen_seg);
    scroll_bottom_seg = LBX_Reload_Next(help_lbx_file__ovr159, 1, _screen_seg);
    text_y = 2;
    entry_idx = help_entry_idx;
    for(itr_entries = 0; itr_entries < entry_count; itr_entries++)
    {
        Set_Font_Colors_15(1, &COL_HLP_Text[0]);
        LBX_Load_Data_Static(help_lbx_file__ovr159, 2, (SAMB_ptr)&help_data_near_buffer[0], entry_idx, 1, sizeof(struct s_HELP_DATA));
        if(help_data_near_buffer->help_text[0] == '\0')
        {
            text_y += (title_height + 4);
        }
        else
        {
            text_y += (title_height + Get_Paragraph_Max_Height(180, help_data_near_buffer->help_text) + 6);
        }
        include_entry = help_data_near_buffer->Include_Entry;
        if(include_entry == ST_UNDEFINED)
        {
            entry_idx++;
        }
        else
        {
            entry_idx = include_entry;
        }
    }
    total_text_height = (text_y - 5);
    top_roll_height = 24;
    bottom_roll_height = 24;
    scroll_left = 50;
    scroll_top = (100 - ((total_text_height + top_roll_height + bottom_roll_height) / 2));
    window_max_y = (scroll_top + top_roll_height + total_text_height - 1);
    Set_Page_Off();
    Set_Window(0, 0, SCREEN_XMAX, window_max_y);
    Clipped_Draw(scroll_left, scroll_top, scroll_body_seg);
    Reset_Window();
    Clipped_Draw(scroll_left, (scroll_top + top_roll_height + total_text_height), scroll_bottom_seg);
    Reset_Window();
    text_y = (scroll_top + top_roll_height + 2);
    entry_idx = help_entry_idx;
    for(itr_entries = 0; itr_entries < entry_count; itr_entries++)
    {
        current_entry_idx = entry_idx;
        LBX_Load_Data_Static(help_lbx_file__ovr159, 2, (SAMB_ptr)&help_data_near_buffer[0], entry_idx, 1, sizeof(struct s_HELP_DATA));
        include_entry = help_data_near_buffer->Include_Entry;
        if(include_entry == ST_UNDEFINED)
        {
            entry_idx++;
        }
        else
        {
            entry_idx = include_entry;
        }
        /* OGBUG: redundant -- the images are already loaded.  LBX_Reload_Next() appends to _screen_seg, so the pointers from the first loop are still valid */
        if(help_pict_segs[itr_entries] != ST_NULL)
        {
            help_pict_segs[itr_entries] = LBX_Reload_Next(help_data_near_buffer->lbx_name, help_data_near_buffer->lbx_entry, _screen_seg);
            Reset_Animation_Frame(help_pict_segs[itr_entries]);
            Draw_Picture_To_Bitmap(help_pict_segs[itr_entries], help_pict_seg);
            Get_Bitmap_Actual_Size(help_pict_seg, &pict_x1, &image_start_top, &pict_width, &pict_height);
            if(current_entry_idx < HLP_CITY_NAME)
            {
                FLIC_Set_LoopFrame_1(help_pict_seg);
            }
            Draw_Picture((((max_width - pict_width - 6) / 2) + scroll_left + 20 - pict_x1), (text_y + pict_y1 - image_start_top), help_pict_seg);
        }
        Set_Font_Colors_15(4, &COL_HLP_Titles[0]);
        Print((title_indent + scroll_left + 18), (text_y + title_top), help_data_near_buffer->title);
        Set_Font_Colors_15(1, &COL_HLP_Text[0]);
        text_y += title_height;
        Print_Paragraph((scroll_left + 20), text_y, 180, help_data_near_buffer->help_text, 0);
        if(help_data_near_buffer->help_text[0] == '\0')
        {
            text_y += 4;
        }
        else
        {
            text_y += (Get_Paragraph_Max_Height(180, help_data_near_buffer->help_text) + 6);
        }
    }
    text_y -= 5;  /* OGBUG  dead store -- asm: sub _SI_IDK, 5; nothing reads SI again before it is popped */
    Toggle_Pages();
    Copy_On_To_Off_Page();
    Save_Auto_Function();
    Assign_Auto_Function(Draw_Help_Entry_Draw, 1);
    Wait_For_Input();
    /*
        BEGIN:  Text Box Cleanup
    */
    Restore_Auto_Function();
    memcpy(&near_buffer[0], near_buffer_save, 4000);
    Near_Allocate_Undo();
    RESTORE_SCREEN_SEG
    fields_count = old_fields_count;
    /*
        END:  Text Box Cleanup
    */
}


// WZD o159p02
// drake178: GUI_Help_RedrawFn()
/*
an empty redraw function, as the only action that
can be taken is to move the mouse, clicking or
pressing a button will end the help display
*/
void Draw_Help_Entry_Draw(void)
{
    // NOTE: Empty, on purpose!! Also, IDGI.
    /*
        CLAUDE: asm is just push bp / mov bp, sp / pop bp / retf (WZD o159p02, MGC Draw_Help_Dummy_AF).  Why it exists: Draw_Help_Entry() draws the scroll once, onto both
        pages (Toggle_Pages() + Copy_On_To_Off_Page()), then sits in Wait_For_Input(), whose loop runs Call_Auto_Function() -> Invoke_Auto_Function() + Toggle_Pages().
        Left in place, the caller's auto function would redraw its own screen over the scroll; Save_Auto_Function() + Assign_Auto_Function(Draw_Help_Entry_Draw, 1)
        swap in this do-nothing one, so the page flips keep showing the scroll, and Restore_Auto_Function() puts the caller's back afterwards.
    */
}


// WZD o159p03
// drake178: EMM_Map_VGAFILEH1_5()
/*
    IDK. IDGI.
~ hard-coded to VGAFILEH, pages 1-4
What happens after this?
elsewhere, *only* used by 'file animation? page 0 is header, pages 1-4 are data?

XREF:
    Draw_Help_Entry()
    Draw_Help_Entry()
    j_EMM_Map4Pages_VGAFILEH1234()
        Save_ScreenSeg()
        Restore_ScreenSeg()

*/
/*
    CLAUDE: answers to the notes above (asm: WZD o159p03, MGC Draw_Help_Map_VGAFILEH).
    Maps logical pages 1-4 of the VGAFILEH handle into the EMS page frame (EMM_MapMulti4(1, _VGAFILEH_seg)) and returns the page frame, EMS_PFBA.  drake178's "1_5" is
    off by one: EMM_MapMulti4() maps four pages, first..first+3, so 4 * 16 KB = 64 KB.
    What happens after: every caller is SAVE_SCREEN_SEG / RESTORE_SCREEN_SEG (GENDRAW.h), which copy the first 64 KB of _screen_seg into / back out of that page frame.
    So it is not only used by file animation: Draw_Help_Entry() and Save_ScreenSeg() / Restore_ScreenSeg() (GENDRAW.c) use it to park _screen_seg around a pop-up.
*/
SAMB_ptr EMM_Map4Pages_VGAFILEH1234(void)
{
    EMM_MapMulti4(1, _VGAFILEH_seg);
    return EMS_PFBA;
}
