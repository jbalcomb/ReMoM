/*
    Video
    VGA

    WIZARDS.EXE
        seg026
        seg027
        seg028
*/

#ifndef VIDEO_H
#define VIDEO_H

#include "MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



extern int16_t draw_page_num;
extern uint8_t * current_video_page;
extern uint8_t * video_memory;
extern uint8_t * video_page_buffer[];
extern uint8_t * draw_page;



/*
    WIZARDS.EXE  seg026
*/


extern int16_t g_pageflip_dissolve_pass_delay;

// WZD s026p01
void Dissolve_Fade(void);

// WZD s026p02
void Slow_Dissolve_Fade(void);

// WZD s026p03
void Wipe_Right_Fade(void);

// WZD s026p04
void Interlaced_Fade_Out(void);

// WZD s026p05
void Interlaced_Fade_In(int16_t column);

// WZD s026p06
void Band_Fade_Out(int16_t start_offset, int16_t line_count);

// WZD s026p07
void Band_Fade_In(int16_t column, int16_t start_offset, int16_t line_count);

// WZD s026p08
void Center_Wipe_Fade(void);

// WZD s026p09
void Copy_Off_To_On_Line(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t double_length);

// WZD s026p10
void Start_Fade(void);

// WZD s026p11
void End_Fade(void);

// WZD s026p12
void Push_Left_Fade_Step(int16_t column);

// WZD s026p13
void Push_Right_Fade_Step(int16_t column);

// WZD s026p14
void Copy_Back_To_Off_Shifted(int16_t x, int16_t y);



/*
    WIZARDS.EXE  seg027
*/

// WZD s027p01
void Shake_Screen(int16_t x, int16_t y);

// WZD s027p02
void Blinds_Fade(void);

// WZD s027p03
void Blocks_Fade(void);

// WZD s027p04
void Blocks_Fade_Step(int16_t left, int16_t top, int16_t inset);

// WZD s027p05
void Interlaced_Fade(void);

// WZD s027p06
void Band_Fade(void);

// WZD s027p07
void Push_Left_Fade(void);

// WZD s027p08
void Push_Right_Fade(void);



/*
    WIZARDS.EXE  seg028
*/

// WZD s028p01
void Set_Page_On(void);

// WZD s028p02
void Set_Page_Off(void);

// WZD s028p03
int16_t Get_Draw_Page_Num(void);

// WZD s028p04
/* PLATFORM */  void Page_Flip(void);

// WZD s028p05
void Copy_On_To_Off(void);

// WZD s028p06
void Copy_On_To_Off_With_Mouse(void);

// WZD s028p07
void Copy_On_To_Off_No_Mouse(void);

// WZD s028p08
void Copy_Off_To_Back(void);

// WZD s028p09
void Copy_Back_To_Off(void);

// WZD s028p10
void Copy_Off_To_Back2(void);

// WZD s028p11
void Copy_Back2_To_Off(void);

// WZD s028p12
void Copy_Planar_Screen_To_Off(uint8_t * picture);



#ifdef __cplusplus
}
#endif

#endif  /* VIDEO_H */
