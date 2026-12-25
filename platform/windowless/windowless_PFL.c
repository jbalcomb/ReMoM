/**
 * windowless_PFL.c — Windowless platform lifecycle, video, input, and mouse.
 *
 * Implements Platform.h functions as no-ops or minimal stubs for windowless
 * operation. No window, no renderer, no audio. Suitable for CI, testing,
 * and replay-driven execution.
 */

#include "../../platform/include/Platform.h"
#include "../../platform/include/Platform_Keys.h"
#include "../../platform/include/Platform_Replay.h"

#include "../../STU/src/STU_LOG.h"

#include <stdio.h>


int Platform_Ask_Yes_No(const char * title, const char * message)
{
    /* No one to ask in windowless mode -- the question goes to stderr and the answer is no. */
    fprintf(stderr, "%s: %s [answered no: windowless]\n", title, message);
    return 0;
}

void Platform_Show_Error(const char * title, const char * message)
{
    /* No GUI in windowless mode -- stderr is the channel DeMoM / CI observes. */
    fprintf(stderr, "%s: %s\n", title, message);
}


/* ========================================================================= */
/*  Synthetic Player Callback                                                */
/* ========================================================================= */

/**
 * Optional per-frame callback for synthetic input injection.
 * Registered by DeMoM via Platform_Register_Frame_Callback().
 * Called once per Platform_Event_Handler() when no replay is active.
 */
static void (*platform_frame_callback)(void) = NULL;

void Platform_Register_Frame_Callback(void (*callback)(void))
{
    platform_frame_callback = callback;
}



/* ========================================================================= */
/*  Lifecycle                                                                */
/* ========================================================================= */

void Startup_Platform(void)
{
    LOG_INFO(LOG_CAT_WINDOWLESS_PFL, "[windowless] Platform started (no display, no audio)");
}

void Shutdown_Platform(void)
{
    LOG_INFO(LOG_CAT_WINDOWLESS_PFL, "[windowless] Platform shutdown");
}

int Platform_Get_Scale(void)
{
    return 1;
}



/* ========================================================================= */
/*  Video (no-ops)                                                           */
/* ========================================================================= */

void Platform_Palette_Update(void)
{
    int itr;

    for (itr = 0; itr < 256; itr++)
    {
        platform_palette_buffer[itr].r = (*(current_palette + (itr * 3) + 0) << 2);
        platform_palette_buffer[itr].g = (*(current_palette + (itr * 3) + 1) << 2);
        platform_palette_buffer[itr].b = (*(current_palette + (itr * 3) + 2) << 2);
        platform_palette_buffer[itr].a = 0xFF;
    }
}

void Platform_Get_Palette_Color(uint8_t index, uint8_t *r, uint8_t *g, uint8_t *b)
{
    *r = platform_palette_buffer[index].r;
    *g = platform_palette_buffer[index].g;
    *b = platform_palette_buffer[index].b;
}

void Platform_Set_Palette_Color(uint8_t index, uint8_t r, uint8_t g, uint8_t b)
{
    platform_palette_buffer[index].r = r;
    platform_palette_buffer[index].g = g;
    platform_palette_buffer[index].b = b;
    platform_palette_buffer[index].a = 255;
}

void Platform_Video_Update(void)
{
    /* No display — framebuffer exists in memory but is never presented. */
}



/* ========================================================================= */
/*  Events / Input                                                           */
/* ========================================================================= */

static int windowless_event_handler_first_call = 1;

void Platform_Event_Handler(void)
{
    /* Log input mode on first call so we can see which path is active. */
    if(windowless_event_handler_first_call)
    {
        windowless_event_handler_first_call = 0;
        if(Platform_Replay_Active())
        {
            LOG_INFO(LOG_CAT_WINDOWLESS_PFL, "[windowless] Platform_Event_Handler: input mode = REPLAY (.RMR)");
        }
        else if(platform_frame_callback != NULL)
        {
            LOG_INFO(LOG_CAT_WINDOWLESS_PFL, "[windowless] Platform_Event_Handler: input mode = SCENARIO (.hms artificial human player)");
        }
        else
        {
            LOG_INFO(LOG_CAT_WINDOWLESS_PFL, "[windowless] Platform_Event_Handler: input mode = NONE (no input source)");
        }
    }

    /* CLAUDE: do NOT reset platform_frame_mouse_buttons here.  For consistency with windowed backends, reset is now done at the END after capture, so any edge flag set by the artificial human player callback accumulates correctly into this frame's capture. */

    /* Replay: inject recorded frame instead of polling OS events. */
    if(Platform_Replay_Active())
    {
        if(Replay_Inject_Frame())
        {
            platform_frame_mouse_buttons = 0;
            return;
        }
        /* Replay ended — fall through (no live input in windowless). */
    }

    /* Artificial human player: inject scripted input when no replay is active. */
    if(platform_frame_callback != NULL)
    {
        platform_frame_callback();
    }

    STU_Log_Pump();

    /* Record: capture input state (including artificial human player actions). */
    if(Platform_Record_Active())
    {
        Replay_Capture_Frame();
    }

    /* CLAUDE: reset AFTER capture so artificial human player edges accumulate into the captured frame. */
    platform_frame_mouse_buttons = 0;
}

void Platform_Pump_Events(void)
{
    /* No OS event queue to pump. */
}

/* CLAUDE: runtime window title -- see Platform.h.  No window here, so nothing to set.  Defined
 * rather than omitted so the perf layer's live readout links identically against every backend. */
void Platform_Set_Window_Title(const char * title)
{
    (void)title;
}

/* CLAUDE: Stubs for the Win32-only pump entry points referenced from MoX
 * Input.c / Video.c under #ifdef _STU_WIN.  These are needed when MoX is
 * built with _STU_WIN defined (because the windowed backend in this build is
 * Win32) but DeMoM links against the windowless platform — without these the
 * link of DeMoM fails on unresolved Pump_Events / Pump_Paints. */
void Pump_Events(void) { /* no-op */ }
void Pump_Paints(void) { /* no-op */ }

void Platform_Mouse_Input_Enable(void)
{
    platform_mouse_input_enabled = ST_TRUE;
}

void Platform_Mouse_Input_Disable(void)
{
    platform_mouse_input_enabled = ST_FALSE;
}

void Hw_Textinput_Start(void)
{
    /* No IME in windowless mode. */
}

void Hw_Textinput_Stop(void)
{
    /* No IME in windowless mode. */
}



/* ========================================================================= */
/*  Mouse (stubs)                                                            */
/* ========================================================================= */

/* CLAUDE: synthetic (injected) mouse button for HMS/replay click playback — see Platform.h.
   Windowless has no real mouse, so the synthetic press is the only button source. */
static int16_t windowless_synthetic_mouse_button = 0;
static int16_t windowless_synthetic_mouse_button_hold = 0;

void Platform_Set_Synthetic_Mouse_Button(int16_t buttons)
{
    windowless_synthetic_mouse_button = buttons;
    windowless_synthetic_mouse_button_hold = (buttons != 0) ? PLATFORM_SYNTHETIC_MOUSE_HOLD : 0;
}

int16_t Platform_Get_Mouse_Button_State(void)
{
    int16_t l_mouse_button = 0;

    if(windowless_synthetic_mouse_button != 0)
    {
        l_mouse_button |= windowless_synthetic_mouse_button;
        if(windowless_synthetic_mouse_button_hold > 0)
        {
            windowless_synthetic_mouse_button_hold--;
            if(windowless_synthetic_mouse_button_hold == 0)
            {
                windowless_synthetic_mouse_button = 0;
            }
        }
    }

    return l_mouse_button;
}

void Platform_Warp_Mouse(int16_t game_x, int16_t game_y)
{
    pointer_x = game_x;
    pointer_y = game_y;
}

int Platform_Get_Window_Width(void)
{
    /* Windowless has no window.  Return the game's native screen width so that
       User_Mouse_Handler's scale calculation (window_width / SCREEN_WIDTH) comes
       out to 1.  This matches Platform_Get_Scale() == 1 for the windowless backend. */
    return PLATFORM_SCREEN_WIDTH;
}

/* Windowless: window coordinates are game coordinates (scale 1, no bars). */
int16_t Platform_Window_To_Game(int window_x, int window_y, int16_t * game_x, int16_t * game_y)
{
    int16_t on_image = ST_FALSE;
    if(
        (window_x >= PLATFORM_SCREEN_XMIN) &&
        (window_y >= PLATFORM_SCREEN_YMIN) &&
        (window_x <= PLATFORM_SCREEN_XMAX) &&
        (window_y <= PLATFORM_SCREEN_YMAX)
    )
    {
        on_image = ST_TRUE;
    }
    SETRANGE(window_x, PLATFORM_SCREEN_XMIN, PLATFORM_SCREEN_XMAX);
    SETRANGE(window_y, PLATFORM_SCREEN_YMIN, PLATFORM_SCREEN_YMAX);
    *game_x = (int16_t)window_x;
    *game_y = (int16_t)window_y;
    return on_image;
}

void Platform_Game_To_Window(int16_t game_x, int16_t game_y, int * window_x, int * window_y)
{
    *window_x = game_x;
    *window_y = game_y;
}

void Platform_Get_Mouse_Position_XY(int *mx, int *my)
{
    *mx = (int)pointer_x;
    *my = (int)pointer_y;
}

void Platform_Maybe_Move_Mouse(void)
{
    /* No cursor to draw in windowless mode. */
}

/* CLAUDE: HW-cursor prototype interface (Platform-Input follow-on).  MoX's Draw_Mouse_On_Page_Buffer now
   asks the platform whether the OS renders the cursor; windowless has no OS cursor, so it never does. */
int Platform_HW_Cursor_Active(void)
{
    return 0;
}

void Platform_HW_Cursor_Refresh(void)
{
    /* No OS cursor in windowless mode. */
}
