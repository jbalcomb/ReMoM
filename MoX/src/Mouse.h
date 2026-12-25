#ifndef MOUSE_H
#define MOUSE_H

#include "MOX_TYPE.h"



#define MOUSE_BUTTON_MASK_LEFT  1
#define MOUSE_BUTTON_MASK_RIGHT 2

#define ST_LEFT_BUTTON  1
#define ST_RIGHT_BUTTON 2



#ifdef __cplusplus
extern "C" {
#endif



// "cursor image"
enum e_Cursor_Image
{
    crsr_None        =  0,
    crsr_Finger      =  1,
    crsr_CastBase    =  2,
    crsr_RedCross    =  3,
    crsr_Ranged      =  4,
    crsr_Melee       =  5,
    crsr_Hourglass   =  6,
    crsr_WingedBoot  =  7,
    crsr_Empty       =  8,
    crsr_CastAnim1   =  9,
    crsr_CastAnim2   = 10,
    crsr_CastAnim3   = 11,
    crsr_CastAnim4   = 12,
    crsr_CastAnim5   = 13
};


// sizeof: 12
struct s_mouse_list
{
    int16_t image_num;  /* 2-byte, signed */
    int16_t center_offset;
    int16_t x1;
    int16_t y1;
    int16_t x2;
    int16_t y2;
};


// WZD dseg:00EE    mouse_list_default s_MOUSE_LIST <crsr_Finger, 0, 0, 0, 319, 199>
extern struct s_mouse_list mouse_list_default[];
extern struct s_mouse_list mouse_list_none[];
// WZD dseg:0106    mouse_list_hourglass s_MOUSE_LIST <crsr_Hourglass, 0, 0, 0, 319, 199>
// WZD dseg:0112    NIU_mouse_list_normal s_MOUSE_LIST <crsr_Finger, 0, 0, 0, 319, 199>
// WZD dseg:011E    NIU_mouse_list_boot s_MOUSE_LIST <crsr_WingedBoot, 4, 0, 0, 319, 158> ; ? 158 is main map width ?


/* BEGIN: Initialized Data [Data Segment - DSEG]*/
// ...
// dseg:78B8                                                 BEGIN: Fields, Input, Mouse, Keyboard

// WZD dseg:78B8 current_pointer_image_number dw 0
// WZD dseg:78BA previous_pointer_image_number dw 0

// WZD dseg:78BC
extern int16_t mouse_enabled;

// WZD dseg:78BE
extern int16_t mouse_driver_installed;

// WZD dseg:78C0 MOUSE_Usable dw 0
extern int16_t mouse_usable;

// WZD dseg:78C2
extern int16_t pointer_x;
// WZD dseg:78C4
extern int16_t pointer_y;

// WZD dseg:78C6
extern int16_t current_mouse_list_count;

// WZD dseg:78C8
// DNE in MoO2 uses s_mouse_list.center_offset
extern int16_t current_pointer_offset;

// WZD dseg:78CA
extern int16_t mouse_buffer_flag;
// WZD dseg:78CC
extern int16_t mouse_buffer_x;
// WZD dseg:78CE
extern int16_t mouse_buffer_y;
// WZD dseg:78D0
extern int16_t mouse_buffer_button;
// WZD dseg:78D2
extern int16_t mouse_buffer_flag2;

// WZD dseg:78D4
extern int16_t mouse_interrupt_active;


// ...
/* END: Initialized Data [Data Segment - DSEG]*/



/*
    WZD  seg035
    MGC  seg033
*/


// WZD s035p01
void Set_Mouse_List(int16_t count, struct s_mouse_list * list);

// WZD s035p02
void Check_Mouse_Shape(int16_t x, int16_t y);

// WZD s035p03
int16_t Get_Pointer_Image_Number(void);

// WZD s035p04
int16_t Get_Pointer_Offset(void);

// WZD s035p05
int16_t Mouse_Button(void);

// WZD s035p06
void Mouse_Wait(void);

// WZD s035p07
int16_t Init_Mouse_Driver(void);

// WZD s035p08
void Enable_Mouse(void);

// WZD s035p09
void Reset_System_Mouse(void);

// WZD s035p10
void Mouse_Movement_Handler(void);

// WZD s035p11
void Mouse_Button_Handler(void);

// WZD s035p12
// void User_Mouse_Handler(int16_t max, int16_t buttons, int16_t mcx, int16_t mdx);;
/* PLATFORM */  void User_Mouse_Handler(int16_t buttons, int16_t mx, int16_t my);

// WZD s035p13
void Save_Mouse_State(void);

// WZD s035p14
void Restore_Mouse_State(void);

// WZD s035p15
int16_t Mouse_Active(void);


// WZD s035p18
int16_t Pointer_X(void);

// WZD s035p19
int16_t Pointer_Y(void);

// WZD s035p20
// MD_MoveCursor
void Set_Pointer_Position(int16_t x, int16_t y);

// WZD s035p21
void Set_Mouse_Position(int16_t x, int16_t y);



// WZD s035p22
int16_t Mouse_Buffer_X(void);

// WZD s035p23
int16_t Mouse_Buffer_Y(void);

// WZD s035p24
int16_t Mouse_Buffer_Button(void);

// WZD s035p25
int16_t Mouse_Buffer(void);

// WZD s035p26
int16_t Mouse_Buffer2(void);

// WZD s035p27
void Set_Buffer_2(int16_t x, int16_t y);

// WZD s035p28
void Set_Mouse_Buffer(int16_t x, int16_t y, int16_t buttons);

// WZD s035p29
void Check_Mouse_Buffer(int16_t x, int16_t y, int16_t buttons);


// WZD s035p30  Save_Mouse_On_Page()
// WZD s035p31  Save_Mouse_Off_Page()
// WZD s035p32  Save_Mouse_On_Page2()

/*
    [draw_page_num -> mouse_background_buffer
*/
void Save_Mouse_On_Page(int16_t x, int16_t y);

/*
    [1 - draw_page_num] -> mouse_off_page_buffer
*/
void Save_Mouse_Off_Page(int16_t x, int16_t y);

/*
    [draw_page_num -> mouse_background_buffer
    nearly same as Save_Mouse_On_Page(), without none/save check
*/
void Save_Mouse_On_Page2(int16_t x, int16_t y);


// WZD s035p33
/*
    mouse_off_page_buffer -> mouse_background_buffer
*/
void Copy_Mouse_Off_To_On(void);


// WZD s035p34  Restore_Mouse_On_Page()
// WZD s035p35  Restore_Mouse_Off_Page()
// WZD s035p36  Restore_Mouse_Back_Page()

/*
    mouse_background_buffer -> [draw_page_num]
*/
void Restore_Mouse_On_Page(void);

/*
    mouse_background_buffer -> [1 - draw_page_num]
*/
void Restore_Mouse_Off_Page(void);

/*
    mouse_background_buffer -> [2]  (the back page)
*/
void Restore_Mouse_Back_Page(void);


// WZD s035p37  Draw_Mouse_On_Page()
// WZD s035p38  Draw_Mouse_Off_Page()
// WZD s035p39  Draw_Mouse_On_Page_Buffer()
// WZD s035p40  Draw_Mouse_Off_Page_Buffer()

/*
    mouse_palette -> [draw_page_num]
*/
void Draw_Mouse_On_Page(int16_t x, int16_t y);

/*
    mouse_palette -> [1 - draw_page_num]
*/
void Draw_Mouse_Off_Page(int16_t x, int16_t y);

/*
    mouse_palette -> [draw_page_num]
*/
void Draw_Mouse_On_Page_Buffer(int16_t x, int16_t y);

/*
    mouse_palette -> [1 - draw_page_num]
*/
void Draw_Mouse_Off_Page_Buffer(int16_t x, int16_t y);

/* (defined in Fields.c) */
extern int16_t click_record_offset;
extern int16_t click_playback_offset;
extern int16_t click_buffer_active;
extern SAMB_ptr click_buffer_seg;
extern int16_t click_buffer_count;

// WZD s035p41
void Clear_Click_Buffer(void);

// WZD s035p42
void Rewind_Click_Playback(void);

// WZD s035p43
void Activate_Click_Buffer(void);

// WZD s035p44
void End_Click_Buffer(void);

// WZD s035p45
int16_t Find_Click_Buffer_End(void);

// WZD s035p46
int16_t Click_Buffer_Active(void);

// WZD s035p47
void Record_Click(int16_t x, int16_t y, int16_t buttons);

// WZD s035p48
void Play_Click(void);



#ifdef __cplusplus
}
#endif

#endif  /* MOUSE_H */
