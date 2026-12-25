/*
    WIZARDS.EXE
        seg014

MoO2  Module: init
MoO2  Module: graphics  Set_Window(), Reset_Window(), Fill(), 
MoO2  Module: fonts     Load_Font_File()

¿ MoO2  Module: INITGAME ?
¿ MoO2  Module: INITSHIP ?
¿ MoO2  Module: initargv ?
¿ MoO2  Module: initfile ?

*/

#include "Init.h"

#include "../../MoX/src/EMS/EMS.h"  /* Init_EMS() */
#include "../../MoX/src/EXIT.h"  /* Open_Error_Log() */
#include "../../MoX/src/Fonts.h"
#include "../../MoX/src/Graphics.h"  /* Set_Video_Mode() */  /* CLAUDE */
#include "../../MoX/src/Input.h"
#include "../../MoX/src/MOX_DEF.h"
#include "../../MoX/src/SOUND.h"
#include "../../MoX/src/random.h"
#include "../../MoX/src/MOX2.h"
#include "../../STU/src/STU_LOG.h"  /* CALL_TRACE */
#include "../../platform/include/Platform.h"
#include "../../MoX/src/Video2.h"

#include "../../ext/stu_compat.h"



char DEFAULT_FONT_FILE[] = "FONTS.LBX";
/* CLAUDE */  /* the two TODOs below: the asm uses the literal (push 1 / call Init_Mouse_Keyboard) and ReMoM takes the video mode from VIDEO_MODE (MOX_DEF.h); open style task */
// TODO  #define DEFAULT_INPUT_TYPE  1  // Keyboard & Mouse
// TODO  #define DEFAULT_VIDEO_MODE  3  // vm_Mode_Y


// WZD s014p01
void Init_Drivers(int16_t input_type, int16_t sound_channels, char * font_file, int16_t midi_driver, int16_t midi_io, int16_t midi_irq, int16_t midi_dma, int16_t digi_driver, int16_t digi_io, int16_t digi_irq, int16_t digi_dma)
{
    TRACE_ENTER();
    Open_Error_Log();
    Init_EMS();
    /* HACK */ Init_Video_Drivers(VIDEO_MODE);  /* ReMoM's screen buffers; Set_Video_Mode() clears video_memory, so this comes first */
    Set_Video_Mode();
    if(input_type == ST_UNDEFINED)
    {
        Load_Font_File(DEFAULT_FONT_FILE);
        // Audio_Init(0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1);
        /* OGBUG  passes 11 arguments; Audio_Init() takes 9, so the last two are never read */
        /* HACK */ Audio_Init(0, 0, -1, -1, -1, -1, -1, -1, -1);
        Init_Mouse_Keyboard(1);  /* 1: mouse and keyboard */
    }
    else
    {
        Load_Font_File(font_file);
        Audio_Init(midi_driver, sound_channels, midi_io, midi_irq, midi_dma, digi_driver, digi_io, digi_irq, digi_dma);
        Init_Mouse_Keyboard(input_type);
    }
    Randomize();
    /* --seed1 (_cmd_line_seed) is layered AFTER the OG Randomize(), so it overrides the timer seed without replacing the call */
    if(_cmd_line_seed != 0)
    {
        Set_Random_Seed((uint32_t)_cmd_line_seed);
    }
    Set_Page_Off();  // initializes `current_video_page`
    TRACE_EXIT();
}


// WZD s014p02
/*
    Init_Drivers() without Set_Video_Mode() or Set_Page_Off(), and with a 2-argument Audio_Init() call
    also in MoO1, where it is also unused
*/
/* OGBUG: dead code -- no caller */
void Init_Drivers_No_Video(int16_t input_type, int16_t midi_driver, int16_t sound_channels, char * font_file)
{
    TRACE_ENTER();
    Open_Error_Log();
    Init_EMS();
    if(input_type == ST_UNDEFINED)
    {
        Load_Font_File(DEFAULT_FONT_FILE);
        // Audio_Init(2, 2);
        /* OGBUG  passes 2 of Audio_Init()'s 9 arguments, so the other 7 are whatever is on the stack; left out, as C can't call it that way */
        Init_Mouse_Keyboard(1);  /* 1: mouse and keyboard */
    }
    else
    {
        Load_Font_File(font_file);
        // Audio_Init(midi_driver, sound_channels);
        /* OGBUG  passes 2 of Audio_Init()'s 9 arguments, as above; left out */
        Init_Mouse_Keyboard(input_type);
    }
    Randomize();
    /* --seed1 (_cmd_line_seed) is layered AFTER the OG Randomize(), so it overrides the timer seed without replacing the call */
    if(_cmd_line_seed != 0)
    {
        Set_Random_Seed((uint32_t)_cmd_line_seed);
    }
    TRACE_EXIT();
}
