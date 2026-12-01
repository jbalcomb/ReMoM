
#include "sdl3_PFL.h"

#include "../../platform/include/Platform_Replay.h"
#include "../../platform/include/Platform_Input_Metrics.h"  /* CLAUDE: Platform-Input Layer 1 metrics */

#include "sdl3_MOM.h"

#include "Platform.h"

#include <SDL3/SDL.h>

#include <stdbool.h>
#include <stdio.h>   /* CLAUDE: debug */
#include "../../STU/src/STU_DBG.h"
#include "../../STU/src/STU_LOG.h"
#include <stdlib.h>
#include <inttypes.h>

/* REMOM_VERSION_STRING comes from the CMake-generated remom_version.h (built from
 * the git tag).  The autotools build doesn't generate it, so fall back to a dev
 * placeholder when the header isn't on the include path. */
#if defined(__has_include)
#  if __has_include("remom_version.h")
#    include "remom_version.h"
#  endif
#endif
#ifndef REMOM_VERSION_STRING
#  define REMOM_VERSION_STRING "0.0.0-dev"
#endif


void Platform_Show_Error(const char * title, const char * message)
{
    /* stderr first so the message survives even when no display is available
       (e.g. a --offscreen run); then the GUI box for interactive players. */
    fprintf(stderr, "%s: %s\n", title, message);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, message, NULL);
}

int Platform_Ask_Yes_No(const char * title, const char * message)
{
    const SDL_MessageBoxButtonData buttons[2] =
    {
        { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "No" },
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Yes" }
    };
    SDL_MessageBoxData data;
    int button_id = 0;

    SDL_zero(data);
    data.flags = SDL_MESSAGEBOX_INFORMATION;
    data.title = title;
    data.message = message;
    data.numbuttons = 2;
    data.buttons = buttons;
    if(!SDL_ShowMessageBox(&data, &button_id))
    {
        LOG_WARN(LOG_CAT_SDL3_PFL, "Platform_Ask_Yes_No: SDL_ShowMessageBox failed (%s); taken as no", SDL_GetError());
        return 0;
    }
    return (button_id == 1) ? 1 : 0;
}


// static SDL_Window * sdl3_window;                    // static SDL_Window *screen;
SDL_Window * sdl3_window;
SDL_Renderer * sdl3_renderer;                // static SDL_Renderer *renderer;
SDL_Surface * sdl3_surface_RGB666 = NULL;    // static SDL_Surface *screenbuffer = NULL;
SDL_Surface * sdl3_surface_ARGB8888 = NULL;  // static SDL_Surface *argbbuffer = NULL;
SDL_Texture * sdl3_texture = NULL;           // static SDL_Texture *texture = NULL;
SDL_Texture * sdl3_texture_upscaled = NULL;  // 

int platform_screen_scale = 4;
int sdl3_window_width  = PLATFORM_SCREEN_WIDTH * 4;
int sdl3_window_height = PLATFORM_SCREEN_HEIGHT * 4;

char sdl3_window_title[] = "(MoM-Rasm) Master of Magic v1.31 - Reassembly (v" REMOM_VERSION_STRING ")";  // static const char *window_title = "";

SDL_Rect sdl3_blit_rect = {0, 0, PLATFORM_SCREEN_WIDTH, PLATFORM_SCREEN_HEIGHT};  // static SDL_Rect blit_rect = { 0, 0, SCREENWIDTH, SCREENHEIGHT};

uint64_t sdl3_ticks_startup;
uint64_t sdl3_frame_count;
uint64_t sdl3_ticks_mark_time;
uint64_t sdl3_ticks_release_time;

uint64_t sdl3_performance_counter;

// MOM_PFL.C  // YNM  int16_t platform_mouse_click_x;
// MOM_PFL.C  // YNM  int16_t platform_mouse_click_y;
// MOM_PFL.C  int platform_mouse_button_status;
// MOM_PFL.C  // left, right, middle, x1, x2; wheel;
// MOM_PFL.C  // MOM_PFL.C  int16_t lock_mouse_button_status_flag = ST_FALSE;

/* Per-frame mouse click flag: set when BUTTON_DOWN occurs this frame, cleared at
   the start of each Platform_Event_Handler() call.  Unlike mouse_buffer_button
   (which is sticky and never clears), this is 1 only on the frame where the
   click actually happened.  Used by Replay_Capture_Frame() for recording. */
int16_t platform_frame_mouse_buttons = 0;

/* Optional per-frame callback for synthetic input injection (DeMoM). */
static void (*platform_frame_callback)(void) = NULL;

void Platform_Register_Frame_Callback(void (*callback)(void))
{
    platform_frame_callback = callback;
}


int Platform_Get_Scale(void)
{
    // return platform_screen_scale;
    return sdl3_viewport.scale;  /* CLAUDE: the viewport's whole-number scale (PLAN-Fullscreen.md phase 7) */
}

uint64_t Platform_Get_Millies(void)
{
    return SDL_GetTicks();
}

/* Microsecond clock for perf instrumentation -- see Platform.h.  SDL_GetTicks() is already
 * QPC-backed on Windows, but it returns milliseconds, which cannot resolve a sub-frame zone. */
uint64_t Platform_Get_Micros(void)
{
    static uint64_t sdl3_micros_startup = 0;
    uint64_t freq = (uint64_t)SDL_GetPerformanceFrequency();
    uint64_t now;

    if(freq == 0) { return SDL_GetTicks() * 1000u; }  /* no perf counter: fall back, coarse but monotonic */

    now = (uint64_t)SDL_GetPerformanceCounter();
    /* Split the division so a long session cannot overflow the numerator. */
    now = (now / freq) * 1000000u + ((now % freq) * 1000000u) / freq;

    if(sdl3_micros_startup == 0)
    {
        sdl3_micros_startup = now;
    }
    return now - sdl3_micros_startup;
}

/* CLAUDE: runtime window title -- see Platform.h.  No-ops before the window exists. */
void Platform_Set_Window_Title(const char * title)
{
    if(sdl3_window == NULL || title == NULL) { return; }
    SDL_SetWindowTitle(sdl3_window, title);
}

void Platform_Sleep_Millies(uint64_t millies)
{
    SDL_Delay((uint32_t)millies);
}

void Platform_Get_Mouse_Position_XY(int * mx, int * my)
{
    float fx, fy;
    SDL_GetMouseState(&fx, &fy);
    *mx = (int)fx;
    *my = (int)fy;
}

/* CLAUDE: Warp guard — after Platform_Warp_Mouse() calls SDL_WarpMouseInWindow(), SDL_GetMouseState()
   may briefly return the OLD position before the warp takes effect.  We skip OS polling for a short
   window after a warp to prevent the cursor from bouncing back to its pre-warp position. */
static uint64_t pfl_warp_guard_until = 0;

void Platform_Set_Warp_Guard(void)
{
    pfl_warp_guard_until = SDL_GetTicks() + 100;
}

/* CLAUDE: the captured mouse (relative mouse mode), as in sdl2_PFL.c. While captured, the game cursor is tracked here from the
   relative motion alone. SDL's absolute position is not used: on Linux it is replaced by wherever the real pointer is (seen on
   GNOME/XWayland with SDL2: the first small move jumped the cursor to the picture's left edge), while the relative motion stays
   right. Moves are scaled from window pixels to game pixels by the picture's size, with the remainders carried so slow movement
   isn't lost. */
static int16_t pfl_captured_x = 158;
static int16_t pfl_captured_y = 100;
static float pfl_captured_remainder_x = 0.0f;
static float pfl_captured_remainder_y = 0.0f;

int sdl3_Mouse_Is_Relative(void)
{
    return (SDL_GetWindowRelativeMouseMode(sdl3_window) == true) ? 1 : 0;
}

void sdl3_Mouse_Relative_Set(int16_t game_x, int16_t game_y)
{
    pfl_captured_x = game_x;
    pfl_captured_y = game_y;
    pfl_captured_remainder_x = 0.0f;
    pfl_captured_remainder_y = 0.0f;
    SDL_GetRelativeMouseState(NULL, NULL);  /* drop motion gathered before this position was set */
}

static void sdl3_Mouse_Relative_Move(float xrel, float yrel)
{
    int image_x = 0;
    int image_y = 0;
    int image_width = 0;
    int image_height = 0;
    int step = 0;
    int position = 0;

    Viewport_Image_Rect_In_Window(&sdl3_viewport, &image_x, &image_y, &image_width, &image_height);
    if((image_width <= 0) || (image_height <= 0))
    {
        return;
    }
    /* CLAUDE: [Mouse] mouse_speed (issue #30); the float remainders below carry what is not moved yet. */
    xrel = (xrel * (float)Platform_Mouse_Speed()) / (float)VIEWPORT_MOUSE_SPEED_DEFAULT;
    yrel = (yrel * (float)Platform_Mouse_Speed()) / (float)VIEWPORT_MOUSE_SPEED_DEFAULT;
    pfl_captured_remainder_x += xrel * (float)PLATFORM_SCREEN_WIDTH;
    step = (int)(pfl_captured_remainder_x / (float)image_width);
    pfl_captured_remainder_x -= (float)(step * image_width);
    position = pfl_captured_x + step;
    SETRANGE(position, 0, PLATFORM_SCREEN_WIDTH - 1);
    pfl_captured_x = (int16_t)position;

    pfl_captured_remainder_y += yrel * (float)PLATFORM_SCREEN_HEIGHT;
    step = (int)(pfl_captured_remainder_y / (float)image_height);
    pfl_captured_remainder_y -= (float)(step * image_height);
    position = pfl_captured_y + step;
    SETRANGE(position, 0, PLATFORM_SCREEN_HEIGHT - 1);
    pfl_captured_y = (int16_t)position;
}

/* Take the relative motion SDL has gathered since the last call. Called at every cursor update -- Platform_Maybe_Move_Mouse() runs
   whenever events are pumped, between game frames too -- so the cursor moves smoothly, not at the game frame rate. Only while the
   real pointer is over the game window: on Wayland the compositor locks the pointer to a window only once the pointer is over it,
   yet the relative motion still arrives; following it then moved the game cursor while the real pointer roamed the desktop. */
static void sdl3_Mouse_Relative_Update(void)
{
    float delta_x = 0.0f;
    float delta_y = 0.0f;
    SDL_GetRelativeMouseState(&delta_x, &delta_y);
    if(SDL_GetMouseFocus() != sdl3_window)
    {
        return;
    }
    if((delta_x != 0.0f) || (delta_y != 0.0f))
    {
        sdl3_Mouse_Relative_Move(delta_x, delta_y);
    }
}

/* The captured game cursor as a window position, for the code that takes window coordinates. */
static void sdl3_Mouse_Relative_Window_Point(int * window_x, int * window_y)
{
    Platform_Game_To_Window(pfl_captured_x, pfl_captured_y, window_x, window_y);
}

/* CLAUDE: Cursor refresh — decoupled from the game loop.
 *
 * Previously this function read the stale pointer_x/pointer_y (set only when Platform_Event_Handler
 * ran) and unconditionally did save/draw/present/restore every call — even when the cursor hadn't
 * moved.  This meant the cursor was frozen for 55–125ms+ between game frames.
 *
 * Now it polls SDL_GetMouseState() for the real OS cursor position, converts to game coordinates,
 * and only redraws + presents when the cursor has actually moved.  This matches Win32's pattern
 * (which already polled GetCursorPos directly) and lets the cursor track smoothly even during
 * long game logic frames, as long as Platform_Pump_Events() is called periodically. */
void Platform_Maybe_Move_Mouse(void)
{
    int wx, wy;
    int gx, gy;

    if(Get_Pointer_Image_Number() == 0)  /* crsr_None — no cursor to draw */
    {
        return;
    }

    /* Poll the OS for the current mouse position unless we just warped. */
    if(SDL_GetTicks() < pfl_warp_guard_until)
    {
        /* Warp guard active — use the engine's position (set by the warp caller). */
        gx = pointer_x;
        gy = pointer_y;
    }
    else if(sdl3_Mouse_Is_Relative() != 0)
    {
        /* CLAUDE: captured -- the position tracked from relative motion; it never leaves the picture. */
        sdl3_Mouse_Relative_Update();
        gx = pfl_captured_x;
        gy = pfl_captured_y;
    }
    else
    {
        float fx, fy;
        int16_t game_x = 0;
        int16_t game_y = 0;
        SDL_GetMouseState(&fx, &fy);
        wx = (int)fx;
        wy = (int)fy;
        /* CLAUDE: through the viewport (letterbox, high-DPI); off the image the pointer stays on the nearest edge. */
        Platform_Window_To_Game(wx, wy, &game_x, &game_y);
        sdl3_Mouse_Keep_On_Image(wx, wy);
        gx = game_x;
        gy = game_y;
    }

    /* CLAUDE: metrics -- note every sample (moved or not) so net motion between presents is correct. */
    if(Input_Metrics_Active()) { Input_Metrics_Note_Poll(gx, gy); }

    /* CLAUDE: HW-cursor prototype -- the OS cursor tracks natively, so skip the software redraw/present
       entirely; just keep the engine's pointer position and cursor shape current for hit-testing. */
    if(Platform_HW_Cursor_Active())
    {
        int cursor_moved = ((gx != pointer_x) || (gy != pointer_y));  /* CLAUDE: overlay */
        pointer_x = gx;
        pointer_y = gy;
        if(current_mouse_list_count >= 2) { Check_Mouse_Shape(gx, gy); }
        Platform_HW_Cursor_Refresh();
        /* CLAUDE: captured with the cursor drawn by ReMoM -- present the last frame again with the cursor at its new place, so it
           moves as often as the mouse does, not 18 times a second with the game's frames. */
        if((cursor_moved != 0) && (sdl3_Cursor_Overlay_Active() != 0) && (sdl3_Mouse_Is_Relative() != 0))
        {
            sdl3_Present_Image();
            sdl3_Cursor_Overlay_Draw();
            if(Input_Metrics_Active())
            {
                uint64_t overlay_t0 = (uint64_t)SDL_GetTicks();
                Input_Metrics_Set_Reason("cursor");
                SDL_RenderPresent(sdl3_renderer);
                Input_Metrics_Record_Present(overlay_t0, (uint64_t)SDL_GetTicks());
            }
            else
            {
                SDL_RenderPresent(sdl3_renderer);
            }
        }
        return;
    }

    /* Only redraw if the cursor has actually moved. */
    if(gx == pointer_x && gy == pointer_y)
    {
        return;
    }

#ifdef MOUSE_DEBUG
    MOUSE_LOG("MOUSEt=%llu MAYBE_MOVE ptr=%d,%d -> %d,%d img=%d\n", (unsigned long long)SDL_GetTicks(), pointer_x, pointer_y, gx, gy, Get_Pointer_Image_Number());
#endif

    if(mouse_enabled == ST_TRUE)
    {
        Restore_Mouse_On_Page();
    }
    pointer_x = gx;
    pointer_y = gy;
    if(mouse_enabled == ST_TRUE)
    {
        if(current_mouse_list_count >= 2)
        {
            Check_Mouse_Shape(gx, gy);
        }
        Save_Mouse_On_Page(gx, gy);
        Draw_Mouse_On_Page(gx, gy);
        if(Input_Metrics_Active()) { Input_Metrics_Set_Reason("cursor"); }  /* CLAUDE: tag this present as cursor-driven */
        Platform_Video_Update();
        Restore_Mouse_On_Page();
    }
}




// ./src/hw/sdl/hwsdl_opt.c
int pfl_option_mouse_speed = 100;

// ./src/hw/sdl/2/hwsdl3_video.c
static int pfl_video_get_window_id(void)
{

    return SDL_GetWindowID(sdl3_window);
    
}

// not a MoO1/MoM function
/*
    ...happens in User_Mouse_Handler()
    ...happens in Set_Pointer_Position()
    ¿ ~== Set_Pointer_Position(), w/o Set_Mouse_Position() ?
    ...as used, is effectively equivalent?
*/
static void pfl_mouse_set_xy_from_hw(int mx, int my)
{
    pointer_x = mx;
    pointer_y = my;
}

static int pfl_mouse_game_w = 320;
static int pfl_mouse_game_h = 200;

static int pfl_mouse_dx_acc = 0;  // accelerated mouse x
static int pfl_mouse_dy_acc = 0;  // accelerated mouse y
static int pfl_mouse_sx = 1;  // scaled mouse x
static int pfl_mouse_sy = 1;  // scaled mouse y

/* -------------------------------------------------------------------------- */

bool pfl_mouse_grabbed = false;

/* -------------------------------------------------------------------------- */

bool pfl_option_relative_mouse = true;

/* -------------------------------------------------------------------------- */

// hwsdl3_video2.c

// not a MoO1/MoM function
static void pfl_video_input_grab(bool grabbed)
{

    SDL_SetWindowMouseGrab(sdl3_window, grabbed);

    /* CLAUDE: the hardware cursor tracks the real OS cursor, which relative mode would hide and detach -- grab and confine only. */
    // if(pfl_option_relative_mouse && !Platform_HW_Cursor_Active())
    /* CLAUDE: ...unless ReMoM draws the cursor itself while captured (the Linux default, sdl3_Cursor_Overlay_Active()). */
    if(pfl_option_relative_mouse && (!Platform_HW_Cursor_Active() || (sdl3_Cursor_Overlay_Active() != 0)))
    {

        if(grabbed)
        {
            sdl3_Mouse_Relative_Set(pointer_x, pointer_y);  /* CLAUDE: the captured cursor starts where the game cursor is */
        }
        SDL_SetWindowRelativeMouseMode(sdl3_window, grabbed);

        /* CLAUDE: [Mouse] mouse_speed other than 100 (issue #30): the game cursor has gone its own way from the OS pointer, so on
           release the OS pointer comes back where the game cursor is, not where SDL last had it. */
        if((grabbed == false) && (Platform_Mouse_Speed() != VIEWPORT_MOUSE_SPEED_DEFAULT))
        {
            int window_x = 0;
            int window_y = 0;
            sdl3_Mouse_Relative_Window_Point(&window_x, &window_y);
            Platform_Set_Warp_Guard();
            SDL_WarpMouseInWindow(sdl3_window, (float)window_x, (float)window_y);
        }

    }

    sdl3_Mouse_Confine_Update();  /* CLAUDE: captured -> confined to the image, released -> free (PLAN-Fullscreen.md phase 7) */

}

/* While the mouse is captured, confine it to the game image (not just the window), so it can never sit in a black bar where
   the drawn cursor would stick to the edge and clicks would be ignored. Released, the confinement is removed: SDL applies a
   mouse rect whenever the window has mouse focus, so leaving it set would trap the cursor in a windowed game. Called when the
   capture changes and whenever the viewport changes. */
void sdl3_Mouse_Confine_Update(void)
{
    SDL_Rect image_rect = { 0, 0, 0, 0 };

    if(sdl3_window == NULL)
    {
        return;
    }
    if(pfl_mouse_grabbed == false)
    {
        SDL_SetWindowMouseRect(sdl3_window, NULL);
        return;
    }
    Viewport_Image_Rect_In_Window(&sdl3_viewport, &image_rect.x, &image_rect.y, &image_rect.w, &image_rect.h);
    if(SDL_SetWindowMouseRect(sdl3_window, &image_rect) == false)
    {
        LOG_WARN(LOG_CAT_SDL3_PFL, "graphics: could not confine the mouse to the image %d,%d %dx%d: %s", image_rect.x, image_rect.y, image_rect.w, image_rect.h, SDL_GetError());
    }
}

/* While captured, never let the OS mouse position sit off the game image: warp it to the nearest point on the image. SDL's
   mouse rect alone was not enough on SDL2 with relative mode (the OS position still ran into the bars), so both backends do
   this. Called by both mouse polls with the position they just read. */
void sdl3_Mouse_Keep_On_Image(int window_x, int window_y)
{
    int image_x = 0;
    int image_y = 0;
    int image_width = 0;
    int image_height = 0;
    int target_x = window_x;
    int target_y = window_y;

    if((pfl_mouse_grabbed == false) || (sdl3_window == NULL))
    {
        return;
    }
    Viewport_Image_Rect_In_Window(&sdl3_viewport, &image_x, &image_y, &image_width, &image_height);
    SETRANGE(target_x, image_x, image_x + image_width - 1);
    SETRANGE(target_y, image_y, image_y + image_height - 1);
    if((target_x != window_x) || (target_y != window_y))
    {
        SDL_WarpMouseInWindow(sdl3_window, (float)target_x, (float)target_y);
    }
}

/* -------------------------------------------------------------------------- */

// hwsdl_mouse.c

// not a MoO1/MoM function
static void pfl_mouse_grab(void)
{
    /* CLAUDE: the hardware cursor (the default) keeps the OS cursor visible and never uses relative mode -- both would break
       native cursor tracking. Windowed it is never captured (click-to-capture is the software cursor's behaviour); fullscreen
       captures it with a window grab and the image-rect confinement only (PLAN-Fullscreen.md phases 2 and 7). [Mouse] mouse_speed
       other than 100 (issue #30) captures a window on a click too, so the speed applies there (sdl3_Mouse_Speed_Captures_Window). */
    if(Platform_HW_Cursor_Active() && (sdl3_Is_Fullscreen() == 0) && (sdl3_Mouse_Speed_Captures_Window() == 0)) { return; }
    if(!pfl_mouse_grabbed)
    {
        pfl_mouse_grabbed = true;
        if(!Platform_HW_Cursor_Active())
        {
            SDL_HideCursor();
        }
        pfl_video_input_grab(true);
    }
}

// not a MoO1/MoM function
static void pfl_mouse_ungrab(void)
{
    /* CLAUDE: the hardware cursor is captured only in fullscreen, and its OS cursor was never hidden. */
    if(pfl_mouse_grabbed)
    {
        pfl_mouse_grabbed = false;
        if(!Platform_HW_Cursor_Active())
        {
            SDL_ShowCursor();
        }
        pfl_video_input_grab(false);
    }
}

/* PLAN-Fullscreen.md phases 2, 6 and 7: the window states -- windowed and fullscreen -- and the switch between them. Fullscreen is
   a borderless window covering the whole display the window is on (SDL's desktop fullscreen): no display-mode or refresh-rate
   change. ReMoM has no exclusive fullscreen. Fullscreen captures the mouse; the window releases it. Leaving fullscreen, SDL puts
   the window back where it was and the size it was. SDL3 applies window changes asynchronously, so each switch waits for them
   (SDL_SyncWindow) before the viewport is re-read. */
static int sdl3_window_state = VIEWPORT_WINDOW_STATE_WINDOWED;

void sdl3_Set_Window_State(int window_state)
{
    int from = sdl3_window_state;

    window_state = Viewport_Window_State_Normalize(window_state);
    if((sdl3_window == NULL) || (window_state == from))
    {
        return;
    }

    if(window_state == VIEWPORT_WINDOW_STATE_FULLSCREEN)
    {
        SDL_SetWindowFullscreenMode(sdl3_window, NULL);  /* NULL = desktop fullscreen: no mode change */
        if(SDL_SetWindowFullscreen(sdl3_window, true) == false)
        {
            LOG_ERROR(LOG_CAT_SDL3_PFL, "graphics: entering fullscreen failed: %s", SDL_GetError());
            return;
        }
    }
    else
    {
        if(SDL_SetWindowFullscreen(sdl3_window, false) == false)
        {
            LOG_ERROR(LOG_CAT_SDL3_PFL, "graphics: leaving fullscreen failed: %s", SDL_GetError());
            return;
        }
    }
    SDL_SyncWindow(sdl3_window);

    sdl3_window_state = window_state;
    LOG_INFO(LOG_CAT_SDL3_PFL, "graphics: %s (display %u)", Viewport_Window_State_Name(window_state), (unsigned)SDL_GetDisplayForWindow(sdl3_window));

    sdl3_Viewport_Refresh();
    if(window_state == VIEWPORT_WINDOW_STATE_FULLSCREEN)
    {
        pfl_mouse_grab();
    }
    else
    {
        pfl_mouse_ungrab();
    }
    sdl3_Mouse_Confine_Update();
}

/* Alt+Enter: fullscreen, and back to the window. */
void sdl3_Toggle_Fullscreen(void)
{
    if(sdl3_window_state == VIEWPORT_WINDOW_STATE_FULLSCREEN)
    {
        sdl3_Set_Window_State(VIEWPORT_WINDOW_STATE_WINDOWED);
    }
    else
    {
        sdl3_Set_Window_State(VIEWPORT_WINDOW_STATE_FULLSCREEN);
    }
}

int sdl3_Is_Fullscreen(void)
{
    return ((sdl3_window != NULL) && ((SDL_GetWindowFlags(sdl3_window) & SDL_WINDOW_FULLSCREEN) != 0));
}

// not a MoO1/MoM function
static void pfl_mouse_toggle_grab(void)
{
    if(pfl_mouse_grabbed)
    {
        pfl_mouse_ungrab();
    }
    else
    {
        pfl_mouse_grab();
    }
}

static void pfl_mouse_set_limits(int w, int h)
{
    pfl_mouse_game_w = w;
    pfl_mouse_game_h = h;
}

static void pfl_mouse_set_scale(int w, int h)
{
    int v;
    v = w / pfl_mouse_game_w;
    SETMAX(v, 1);
    v *= 100;
    pfl_mouse_sx = v;
    v = h / pfl_mouse_game_h;
    SETMAX(v, 1);
    v *= 100;
    pfl_mouse_sy = v;
}

static void pfl_mouse_move(int dx, int dy)
{
    int x, y;
    {
        pfl_mouse_dx_acc += dx * pfl_option_mouse_speed;
        dx = pfl_mouse_dx_acc / pfl_mouse_sx;
        pfl_mouse_dx_acc = pfl_mouse_dx_acc % pfl_mouse_sx;
    }
    {
        pfl_mouse_dy_acc += dy * pfl_option_mouse_speed;
        dy = pfl_mouse_dy_acc / pfl_mouse_sy;
        pfl_mouse_dy_acc = pfl_mouse_dy_acc % pfl_mouse_sy;
    }
    if((dx == 0) && (dy == 0))
    {
        return;
    }
    x = pointer_x + dx;
    SETRANGE(x, 0, pfl_mouse_game_w - 1);
    y = pointer_y + dy;
    SETRANGE(y, 0, pfl_mouse_game_h - 1);
    pfl_mouse_set_xy_from_hw(x, y);
}

/* CLAUDE: replaced hardcoded /2 with dynamic scale from window/screen dimensions */
static void Platform_Update_Mouse_Position(int l_mx, int l_my)
{
    /* OG: int screen_scale = 2; */
    int16_t game_x = 0;
    int16_t game_y = 0;
    int gx = 0;
    int gy = 0;

    /* CLAUDE: through the viewport (letterbox, high-DPI). Off the image -- a black bar -- the pointer stops on the nearest edge,
       as in the SDL2 backend (PLAN-Fullscreen.md phase 7). */
    Platform_Window_To_Game(l_mx, l_my, &game_x, &game_y);
    sdl3_Mouse_Keep_On_Image(l_mx, l_my);
    gx = game_x;
    gy = game_y;
    pointer_x = gx;
    pointer_y = gy;
    if(Input_Metrics_Active()) { Input_Metrics_Note_Poll(gx, gy); }  /* CLAUDE: metrics poll */
    // ITRY  platform_mouse_button_status = buttons;
    if(mouse_interrupt_active == ST_FALSE)
    {
        mouse_interrupt_active = ST_TRUE;
        // Check_Mouse_Buffer(gx, gy, buttons);
        if(mouse_enabled == ST_TRUE)
        {
            mouse_enabled = ST_FALSE;
            if(current_mouse_list_count >= 2)
            {
                Check_Mouse_Shape(gx, gy);
            }
            Restore_Mouse_On_Page();                     // mouse_background_buffer           ->  video_page_buffer[draw_page_num]
            Save_Mouse_On_Page(gx, gy);                  // video_page_buffer[draw_page_num]  ->  mouse_background_buffer
            Draw_Mouse_On_Page(gx, gy);                  // mouse_palette                     ->  video_page_buffer[draw_page_num]
            mouse_enabled = ST_TRUE;
        }
        mouse_interrupt_active = ST_FALSE;
    }
    /* CLAUDE: HW-cursor prototype -- reflect any shape change from Check_Mouse_Shape above into the OS
       cursor.  Self-gates (no-op when inactive).  The software Draw above is suppressed in Mouse.c. */
    Platform_HW_Cursor_Refresh();
}

void Platform_Window_Event(SDL_Event *sdl3_window_event)
{

    switch(sdl3_window_event->type)
    {

        case SDL_EVENT_WINDOW_RESIZED:
        {
            // hw_video_resize(0, 0);
        } break;

        /* CLAUDE: new window or pixel size, or moved to a display with a different scale: re-fit the image and redraw the bars. */
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        case SDL_EVENT_WINDOW_DISPLAY_CHANGED:
        case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
        {
            Platform_Video_Update();
        } break;

        case SDL_EVENT_WINDOW_EXPOSED:
        {
            Platform_Video_Update();
        } break;

        case SDL_EVENT_WINDOW_FOCUS_GAINED:
        {
            LOG_INFO(LOG_CAT_PFL, "graphics: focus gained");  /* CLAUDE: startup focus diagnosis */
            Platform_Mouse_Input_Enable();
            /* CLAUDE: back from Alt+Tab: fullscreen recaptures the mouse straight away (windowed waits for a click, as before). */
            if(sdl3_Is_Fullscreen() != 0)
            {
                pfl_mouse_grab();
                sdl3_Mouse_Confine_Update();
            }
        } break;

        case SDL_EVENT_WINDOW_MOUSE_ENTER:
        case SDL_EVENT_WINDOW_MOUSE_LEAVE:
        {
            float now_x = 0.0f;
            float now_y = 0.0f;
            SDL_GetMouseState(&now_x, &now_y);
            LOG_DEBUG(LOG_CAT_PFL, "mouse: pointer %s the window; SDL reports %d,%d", (sdl3_window_event->type == SDL_EVENT_WINDOW_MOUSE_ENTER) ? "entered" : "left", (int)now_x, (int)now_y);  /* CLAUDE: pointer-move diagnosis */
        } break;

        case SDL_EVENT_WINDOW_FOCUS_LOST:
        {
            LOG_INFO(LOG_CAT_PFL, "graphics: focus lost");  /* CLAUDE: startup focus diagnosis */
            Platform_Mouse_Input_Disable();
        } break;

        default:
        {
        } break;
    }

}

/* CLAUDE: debug — frame timing and event/call counters */
static uint64_t dbg_frame_start_ticks = 0;
static uint32_t dbg_handler_calls = 0;
static uint32_t dbg_events_key = 0;
static uint32_t dbg_events_mousedown = 0;
static uint32_t dbg_events_mouseup = 0;
static uint32_t dbg_events_mousemotion = 0;
static uint32_t dbg_events_window = 0;
static uint32_t dbg_events_other = 0;
static uint32_t dbg_mouse_updates = 0;
static uint32_t dbg_frame_number = 0;
static uint64_t dbg_prev_handler_ticks = 0;
static uint64_t dbg_max_handler_delta = 0;
static uint64_t dbg_total_handler_delta = 0;

void DBG_Frame_Reset(void)
{
    uint64_t now = SDL_GetTicks();
    uint64_t frametime = now - dbg_frame_start_ticks;
    if(dbg_frame_start_ticks != 0 && (dbg_frame_number % 60) == 0)
    {
        uint64_t avg_delta = (dbg_handler_calls > 0) ? (dbg_total_handler_delta / dbg_handler_calls) : 0;
#ifdef STU_DEBUG
        LOG_TRACE(LOG_CAT_PFL, "DBG frame=%u  frametime=%llu ms  handler_calls=%u  max_delta=%llu ms  avg_delta=%llu ms  events: key=%u mdown=%u mup=%u mmove=%u win=%u other=%u  mouse_updates=%u", dbg_frame_number, (unsigned long long)frametime, dbg_handler_calls, (unsigned long long)dbg_max_handler_delta, (unsigned long long)avg_delta, dbg_events_key, dbg_events_mousedown, dbg_events_mouseup, dbg_events_mousemotion, dbg_events_window, dbg_events_other, dbg_mouse_updates);
#endif
    }
    dbg_frame_start_ticks = now;
    dbg_handler_calls = 0;
    dbg_max_handler_delta = 0;
    dbg_total_handler_delta = 0;
    dbg_events_key = 0;
    dbg_events_mousedown = 0;
    dbg_events_mouseup = 0;
    dbg_events_mousemotion = 0;
    dbg_events_window = 0;
    dbg_events_other = 0;
    dbg_mouse_updates = 0;
    dbg_frame_number++;
}
/* CLAUDE: end debug */

/* CLAUDE: Pump events AND refresh cursor.  Any busy-wait that calls this (Release_Time, animation
   loops, etc.) now gets automatic cursor tracking without needing a separate Platform_Maybe_Move_Mouse()
   call.  The cursor refresh polls the OS position and only redraws when moved, so the cost is negligible
   when the mouse is stationary. */
void Platform_Pump_Events(void)
{
    if(Input_Metrics_Active()) { Input_Metrics_Note_Tick((uint64_t)SDL_GetTicks()); }  /* CLAUDE: metrics tick */
    SDL_PumpEvents();
    Platform_Maybe_Move_Mouse();
}

void Platform_Event_Handler(void)
{
    SDL_Event sdl3_event;

    /* CLAUDE */  {
        uint64_t dbg_now = SDL_GetTicks();
        if(dbg_prev_handler_ticks != 0)
        {
            uint64_t delta = dbg_now - dbg_prev_handler_ticks;
            dbg_total_handler_delta += delta;
            if(delta > dbg_max_handler_delta) { dbg_max_handler_delta = delta; }
        }
        dbg_prev_handler_ticks = dbg_now;
        dbg_handler_calls++;
        if(Input_Metrics_Active()) { Input_Metrics_Note_Tick(dbg_now); }  /* CLAUDE: metrics tick */
#ifdef MOUSE_DEBUG
        MOUSE_LOG("MOUSEt=%llu HANDLER_START ptr=%d,%d\n", (unsigned long long)dbg_now, pointer_x, pointer_y);
#endif
    }

    /* CLAUDE: do NOT reset platform_frame_mouse_buttons here.  Clicks that arrive during Release_Time's Platform_Pump_Events spin-wait are OR'd into this flag between frames.  Resetting at the top would clobber them before Replay_Capture_Frame could read them.  Reset is now done at the END of this function, after capture. */

    /* CLAUDE: Replay — if replaying, inject recorded frame instead of polling OS events. */
    /* CLAUDE: If the user presses a key or clicks the mouse during replay, cancel it. */
    if(Platform_Replay_Active())
    {
        SDL_Event peek_event;
        SDL_PumpEvents();
        while(SDL_PeepEvents(&peek_event, 1, SDL_PEEKEVENT, SDL_EVENT_FIRST, SDL_EVENT_LAST) > 0)
        {
            if(peek_event.type == SDL_EVENT_KEY_DOWN || peek_event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
            {
                LOG_INFO(LOG_CAT_SDL3_PFL, "REPLAY: cancelled by user input");
                Platform_Replay_Stop();
                /* Flush the event that cancelled so it doesn't trigger a game action. */
                SDL_PollEvent(&peek_event);
                return;
            }
            else if(peek_event.type == SDL_EVENT_QUIT)
            {
                /* Let the quit event through normally. */
                Platform_Replay_Stop();
                break;
            }
            else
            {
                /* Discard non-input events (window focus, mouse motion, etc.) during replay. */
                SDL_PollEvent(&peek_event);
            }
        }

        if(Platform_Replay_Active())
        {
            if(!Replay_Inject_Frame())
            {
                /* Replay ended — fall through to live input. */
            }
            else
            {
                return;
            }
        }
    }

    SDL_PumpEvents();

    while(SDL_PollEvent(&sdl3_event))
    {

        switch(sdl3_event.type)
        {

            case SDL_EVENT_KEY_DOWN:
            case SDL_EVENT_KEY_UP:
            case SDL_EVENT_TEXT_INPUT:
            {
                /* CLAUDE */  dbg_events_key++;
                Platform_Keyboard_Event(&sdl3_event);
            } break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            {
                /* CLAUDE */  dbg_events_mousedown++;
#ifdef MOUSE_DEBUG
                MOUSE_LOG("MOUSEt=%llu BTN_DOWN btn=%d wx=%d wy=%d\n", (unsigned long long)SDL_GetTicks(), (int)sdl3_event.button.button, (int)sdl3_event.button.x, (int)sdl3_event.button.y);
#endif
                if(sdl3_event.button.down)
                {
                    if(platform_mouse_input_enabled)
                    {
                        pfl_mouse_grab();
                    }
                }
                /* CLAUDE: captured -- the click is where the captured game cursor is, not SDL's absolute position */
                {
                    int click_x = (int)sdl3_event.button.x;
                    int click_y = (int)sdl3_event.button.y;
                    if(sdl3_Mouse_Is_Relative() != 0)
                    {
                        sdl3_Mouse_Relative_Window_Point(&click_x, &click_y);
                    }
                    // if(SDL_BUTTON(e.button.button) == SDL_BUTTON_LEFT)
                    if(sdl3_event.button.button == SDL_BUTTON_LEFT)
                    {
                        platform_frame_mouse_buttons |= 1;
                        // User_Mouse_Handler(1 /*0b00000001*/, (int16_t)sdl3_event.button.x, (int16_t)sdl3_event.button.y);
                        User_Mouse_Handler(1 /*0b00000001*/, (int16_t)click_x, (int16_t)click_y);
                    }
                    // if(SDL_BUTTON(e.button.button) == SDL_BUTTON_RIGHT)
                    if(sdl3_event.button.button == SDL_BUTTON_RIGHT)
                    {
                        platform_frame_mouse_buttons |= 2;
                        // User_Mouse_Handler(2 /*0b00000010*/, (int16_t)sdl3_event.button.x, (int16_t)sdl3_event.button.y);
                        User_Mouse_Handler(2 /*0b00000010*/, (int16_t)click_x, (int16_t)click_y);
                    }
                }
                if(sdl3_event.button.button == SDL_BUTTON_MIDDLE)
                {
                    pfl_mouse_ungrab();
                }
            } break;

            case SDL_EVENT_MOUSE_BUTTON_UP:
            {
                /* CLAUDE */  dbg_events_mouseup++;
                // platform_mouse_button_status = 0;
                /* NOTE: don't clear platform_frame_mouse_buttons here.
                   It's a per-frame "was clicked" flag, cleared at the
                   start of each Platform_Event_Handler() call.  BUTTON_UP
                   in the same frame as BUTTON_DOWN should still record btn=1. */
            } break;

            case SDL_EVENT_MOUSE_MOTION:
            {
                /* CLAUDE */  dbg_events_mousemotion++;
            } break;

            case SDL_EVENT_QUIT:
            {
                // hw_audio_shutdown_pre();
                exit(EXIT_SUCCESS);
            } break;

            case SDL_EVENT_WINDOW_RESIZED:
            case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:     /* CLAUDE: PLAN-Fullscreen.md phase 7 */
            case SDL_EVENT_WINDOW_DISPLAY_CHANGED:        /* CLAUDE */
            case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:  /* CLAUDE */
            case SDL_EVENT_WINDOW_EXPOSED:
            case SDL_EVENT_WINDOW_FOCUS_GAINED:
            case SDL_EVENT_WINDOW_FOCUS_LOST:
            case SDL_EVENT_WINDOW_MOUSE_ENTER:  /* CLAUDE: pointer-move diagnosis */
            case SDL_EVENT_WINDOW_MOUSE_LEAVE:  /* CLAUDE: pointer-move diagnosis */
            {
                /* CLAUDE */  dbg_events_window++;
                if(sdl3_event.window.windowID == pfl_video_get_window_id())
                {
                    Platform_Window_Event(&sdl3_event);
                }
            } break;

            default:
            {
                /* CLAUDE */  dbg_events_other++;
            } break;

        }
    }

    // ¿ ~== MWA WM_MOUSEMOVE ?
    if(platform_mouse_input_enabled)
    {
        float fx;
        float fy;
        int x;
        int y;
        SDL_GetMouseState(&fx, &fy);
        x = (int)fx;
        y = (int)fy;
        if(sdl3_Mouse_Is_Relative() != 0)
        {
            sdl3_Mouse_Relative_Update();
            sdl3_Mouse_Relative_Window_Point(&x, &y);  /* CLAUDE: captured -- the tracked position, not SDL's absolute one */
        }
        if((x != 0) || (y != 0))
        {
            // // // // // hw_mouse_move(x, y);
            // // // // pfl_mouse_move(x, y);
            // // // User_Mouse_Handler(0, x, y);
            // // Platform_Update_Mouse_Position(x, y);
            // // User_Mouse_Handler(platform_mouse_button_status, (pointer_x + x), (pointer_y + y));
            // // pfl_mouse_move(x, y);
            // User_Mouse_Handler(platform_mouse_button_status, x, y);
            Platform_Update_Mouse_Position(x, y);
            /* CLAUDE */  dbg_mouse_updates++;
#ifdef MOUSE_DEBUG
            MOUSE_LOG("MOUSEt=%llu POLL wx=%d wy=%d gx=%d gy=%d\n", (unsigned long long)SDL_GetTicks(), x, y, pointer_x, pointer_y);
#endif
        }
    }

    // if(hw_audio_check_process()) {
    //     exit(EXIT_FAILURE);
    // }

    /* CLAUDE */  /* Dasm: SDL_Delay(10) removed; vsync (SDL_RENDERER_PRESENTVSYNC) already provides frame pacing via SDL_RenderPresent(); the delay here stacked on every call to Platform_Event_Handler() (multiple times per frame from Get_Input and Mouse_Button), adding 30-50ms of cumulative lag per frame */

    /* Artificial human player: inject scripted input. */
    if(platform_frame_callback != NULL)
    {
        platform_frame_callback();
    }

    STU_Log_Pump();

    /* CLAUDE: Record — capture input state after processing OS events. */
    if(Platform_Record_Active())
    {
        Replay_Capture_Frame();
    }

    /* CLAUDE: reset per-frame click edge AFTER capture so clicks arriving during the next spin-wait accumulate into the following frame's edge. */
    platform_frame_mouse_buttons = 0;
}
