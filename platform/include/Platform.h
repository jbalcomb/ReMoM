/**
 * Platform.h — The formal contract between the game engine (MoX) and the platform layer.
 *
 * This header defines the complete platform interface. It contains NO platform-specific types
 * (no SDL, no Win32). All platform implementations (SDL3, Win32, windowless) must provide
 * definitions for every function declared here.
 *
 * Include hierarchy:
 *   MoM (game) -> MoX (engine) -> Platform.h (this file) -> platform/sdl3/ (implementation)
 */

#ifndef PLATFORM_H
#define PLATFORM_H

#include <stddef.h>  /* size_t: Platform_Download_File */
#include <stdint.h>



/* ========================================================================= */
/*  Types                                                                    */
/* ========================================================================= */

/**
 * Platform-owned color type.
 * Layout-compatible with SDL_Color (4 bytes: R, G, B, A) so platform
 * implementations can cast directly without conversion.
 */
typedef struct PFL_Color
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
} PFL_Color;



/* ========================================================================= */
/*  Shared Constants (originally from MoX engine headers)                    */
/*                                                                           */
/*  These let platform code use engine conventions without including          */
/*  MoX headers.  Guarded so they don't conflict if engine headers are       */
/*  also visible in the same translation unit.                               */
/* ========================================================================= */

#ifndef ST_TRUE
#define ST_TRUE   1
#endif
#ifndef ST_FALSE
#define ST_FALSE  0
#endif

#define ST_LEFT_BUTTON   1
#define ST_RIGHT_BUTTON  2

/** Game-space screen bounds. */
#define PLATFORM_SCREEN_XMIN  0
#define PLATFORM_SCREEN_YMIN  0
#define PLATFORM_SCREEN_XMAX  (PLATFORM_SCREEN_WIDTH - 1)
#define PLATFORM_SCREEN_YMAX  (PLATFORM_SCREEN_HEIGHT - 1)

/** Clamp-to-max: if b < a, set a = b. */
#ifndef SETMAX
#define SETMAX(a, b) do { if((b) < (a)) { (a) = (b); } } while(0)
#endif

/** Clamp-to-min: if b > a, set a = b. */
#ifndef SETMIN
#define SETMIN(a, b) do { if((b) > (a)) { (a) = (b); } } while(0)
#endif

/** Clamp a into [b, c]. */
#ifndef SETRANGE
#define SETRANGE(a, b, c) do { if(((c) <= (b)) || ((b) > (a))) { (a) = (b); } else if((c) < (a)) { (a) = (c); } } while(0)
#endif



/* ========================================================================= */
/*  Constants                                                                */
/* ========================================================================= */

/** IBM-PC BIOS timer tick interval in milliseconds (~18.2 Hz). */
#define PLATFORM_MILLISECONDS_PER_FRAME  55

#define PLATFORM_MILLISECONDS_PER_SECOND 1000

/** Derived frame rate from BIOS tick interval. */
#define PLATFORM_FRAMES_PER_SECOND  (PLATFORM_MILLISECONDS_PER_SECOND / PLATFORM_MILLISECONDS_PER_FRAME)

/** Original VGA screen dimensions. */
#define PLATFORM_SCREEN_WIDTH   320
#define PLATFORM_SCREEN_HEIGHT  200

/** Default window dimensions (4x scale). */
#define PLATFORM_WINDOW_WIDTH   1280
#define PLATFORM_WINDOW_HEIGHT  800



#ifdef __cplusplus
extern "C" {
#endif



/* ========================================================================= */
/*  Lifecycle                                                                */
/* ========================================================================= */

/**
 * Initialize the platform layer: create window, renderer, audio, input.
 * Must be called once before any other Platform_* function.
 */
void Startup_Platform(void);

/**
 * Set the window title at runtime.  Titles are otherwise fixed at window creation; this exists so
 * the live frame-time readout can show fps and worst-frame in the title bar (PRD FR9).
 *
 * Safe to call before the window exists and on the windowless backend -- both no-op.  Cheap, but it
 * is an OS call, so callers should rate-limit (the perf layer updates ~1 Hz).
 */
void Platform_Set_Window_Title(const char * title);

/**
 * Show a modal error message to the user, then return.  On graphical backends
 * this is a simple message box (safe to call before Startup_Platform / with no
 * window); on the windowless backend it writes to stderr.  Used for fail-soft
 * startup errors such as missing game data.
 */
void Platform_Show_Error(const char * title, const char * message);

/**
 * Ask the player a yes/no question in a modal message box; 1 for yes, 0 for no (or if the box cannot be shown).  Safe before
 * Startup_Platform.  The windowless backend writes the question to stderr and answers no.
 */
int Platform_Ask_Yes_No(const char * title, const char * message);

/**
 * Download url (https only) to the file path, overwriting it.  Windows: WinHTTP, part of the OS.  Elsewhere: the curl program, else
 * wget.  Blocks until done.  error (may be NULL) gets a one-line reason on failure.  Windowed backends only (platform/download/).
 */
#define PLATFORM_DOWNLOAD_OK                0
#define PLATFORM_DOWNLOAD_FAILED            1   /* the download ran and failed: no network, HTTP error, cannot write path */
#define PLATFORM_DOWNLOAD_NO_DOWNLOADER     2   /* neither curl nor wget is installed */
int Platform_Download_File(const char * url, const char * path, char * error, size_t error_size);

/**
 * Shut down the platform layer and release all resources.
 * No Platform_* functions may be called after this.
 */
void Shutdown_Platform(void);

/**
 * Return the current window-to-game scale factor (window_width / SCREEN_WIDTH).
 */
int Platform_Get_Scale(void);



/* ========================================================================= */
/*  Shared State                                                             */
/*                                                                           */
/*  These globals are DEFINED in the platform library and EXTERN'd here.     */
/*  The engine reads them; the platform layer writes them.                   */
/* ========================================================================= */

/** Set to non-zero by the platform when the user requests quit (e.g., window close). */
extern int quit_game_flag;

/** Non-zero when a key is available in the keyboard buffer. */
extern int8_t key_pressed;

/** Combined scan code (high byte) and character code (low byte) of the last key press. */
extern uint16_t scan_code_char_code;

/** When non-zero, mouse button status updates are suppressed. */
extern int lock_mouse_button_status_flag;

/** When non-zero, mouse input events are processed by the platform. */
extern int platform_mouse_input_enabled;

/** Per-frame mouse click flag: set when BUTTON_DOWN occurs this frame, cleared
 *  at the start of each Platform_Event_Handler() call.  Unlike mouse_buffer_button
 *  (which is sticky and never clears), this is non-zero only on the frame where
 *  the click actually happened.  Bit 0 = left, bit 1 = right. */
extern int16_t platform_frame_mouse_buttons;

/** Shadow palette: 256 colors in platform-neutral RGBA format. */
extern PFL_Color platform_palette_buffer[256];



/* ========================================================================= */
/*  Engine State (defined in MoX, read/written by platform)                  */
/*                                                                           */
/*  These globals are DEFINED in the engine (MoX) and EXTERN'd here so       */
/*  the platform layer can access them without including engine headers.      */
/* ========================================================================= */

/** Video page buffers — the engine's 8-bit framebuffers (320x200). */
extern uint8_t *video_page_buffer[];

/** Index of the current draw page (0 or 1). */
extern int16_t draw_page_num;

/** Actual pixel dimensions of the game screen (typically 320x200). */
extern int screen_pixel_width;
extern int screen_pixel_height;

/** 256-color palette: 768 bytes (256 * 3, 6-bit VGA DAC values). */
extern uint8_t *current_palette;

/** The VGAFILEH EMM handle (5 pages) — opened by MoX's Init_EMS(). */
extern uint8_t *_VGAFILEH_seg;

/** Mouse cursor position in game coordinates. */
extern int16_t pointer_x;
extern int16_t pointer_y;

/** Non-zero when cursor drawing is enabled. */
extern int16_t mouse_enabled;

/** Non-zero when the mouse interrupt handler is active (re-entrancy guard). */
extern int16_t mouse_interrupt_active;

/** Number of entries in the current mouse cursor region list. */
extern int16_t current_mouse_list_count;

/* CLAUDE: cursor sprite bank (MoX Fonts.h `byte_ptr mouse_palette`) -- 16 images of
   CURSOR_WIDTH*CURSOR_HEIGHT indices, column-major, index 0 = transparent.  Exposed here for the
   hardware-cursor path to build an SDL cursor from the current sprite. */
extern uint8_t * mouse_palette;

/** Mouse buffer coordinates (click location). */
extern int16_t mouse_buffer_x;
extern int16_t mouse_buffer_y;

/** Input field count (used by replay to iterate field rectangles). */
extern int16_t fields_count;



/* ========================================================================= */
/*  Engine Callbacks (platform calls into engine)                            */
/*                                                                           */
/*  These functions are DEFINED in the engine (MoX) and CALLED by the        */
/*  platform layer for cursor rendering, mouse handling, etc.                */
/* ========================================================================= */

/** Return the current cursor image number (0 = none/hidden). */
int16_t Get_Pointer_Image_Number(void);

/** Save the background under the cursor at (x, y) on the draw page. */
void Save_Mouse_On_Page(int16_t x, int16_t y);

/** Draw the cursor sprite at (x, y) on the draw page. */
void Draw_Mouse_On_Page(int16_t x, int16_t y);

/** Restore the background previously saved by Save_Mouse_On_Page(). */
void Restore_Mouse_On_Page(void);

/** Update cursor shape if(x, y) falls in a different mouse region. */
void Check_Mouse_Shape(int16_t x, int16_t y);


/* ========================================================================= */
/*  Hardware-cursor prototype (Platform-Input follow-on)                     */
/*                                                                           */
/*  The software cursor is drawn into the framebuffer and only reaches the   */
/*  screen at the ~18 fps present cadence, so a moving cursor lurches.  This  */
/*  restores the DOS hardware-sprite behaviour: an SDL cursor built from the  */
/*  current game sprite that the compositor tracks at native rate.  Opt-in    */
/*  via REMOM_HW_CURSOR=1; when off, every hook is a single branch.          */
/*  See doc/@AI_Plans/PLAN-Platform-Input.md.                                */
/* ========================================================================= */

/** Non-zero when the hardware-cursor prototype is enabled (REMOM_HW_CURSOR). Cheap gate. */
int Platform_HW_Cursor_Active(void);

/** Rebuild + set the SDL cursor if the game cursor shape changed. No-op when inactive. */
void Platform_HW_Cursor_Refresh(void);

/** Mouse interrupt handler: process a button event at window coordinates. */
void User_Mouse_Handler(int16_t buttons, int16_t mx, int16_t my);



/* ========================================================================= */
/*  Video                                                                    */
/* ========================================================================= */

/**
 * Synchronize the engine's software palette (256 x 3-byte RGB in MoX)
 * to the platform's palette buffer and apply it to the rendering surface.
 */
void Platform_Palette_Update(void);

/**
 * Update a single entry in the platform's hardware palette.
 * Used by palette cycling effects that need immediate per-color updates.
 * @param index  Palette index (0..255).
 * @param r      Red component (0..255).
 * @param g      Green component (0..255).
 * @param b      Blue component (0..255).
 */
void Platform_Set_Palette_Color(uint8_t index, uint8_t r, uint8_t g, uint8_t b);

/**
 * Read back a single entry from the platform's hardware palette.
 * @param index  Palette index (0..255).
 * @param r      [out] Red component (0..255).
 * @param g      [out] Green component (0..255).
 * @param b      [out] Blue component (0..255).
 */
void Platform_Get_Palette_Color(uint8_t index, uint8_t *r, uint8_t *g, uint8_t *b);

/**
 * Blit the engine's 8-bit draw page to the platform's display surface,
 * convert to the display pixel format, and present to the window.
 */
void Platform_Video_Update(void);



/* ========================================================================= */
/*  Events / Input                                                           */
/* ========================================================================= */

/**
 * Process all pending platform events (keyboard, mouse, window, quit).
 * Updates the shared state globals above. Called once per frame from Get_Input().
 *
 * During replay: reads the next Input_Frame instead of polling the OS.
 * During recording: captures the current input state after processing.
 */
void Platform_Event_Handler(void);

/**
 * Pump the platform event queue without processing events.
 * Keeps the OS from thinking the application is unresponsive during busy-waits.
 */
void Platform_Pump_Events(void);

/** Enable mouse input processing. */
void Platform_Mouse_Input_Enable(void);

/** Disable mouse input processing. */
void Platform_Mouse_Input_Disable(void);

/** Clear all pending entries in the keyboard buffer. */
void Platform_Keyboard_Buffer_Clear(void);

/**
 * Add a key press to the keyboard buffer.
 * @param mox_key      The MOX_KEY_* value (from Platform_Keys.h).
 * @param mox_mod      Modifier bitmask (MOX_MOD_SHIFT, MOX_MOD_ALT, etc.).
 * @param mox_character The ASCII character, or 0 for non-printable keys.
 */
void Platform_Keyboard_Buffer_Add_Key_Press(int mox_key, uint32_t mox_mod, char mox_character);

/**
 * Return the number of unread keys in the keyboard buffer.
 */
int Platform_Keyboard_Buffer_Pending_Count(void);

/**
 * Peek at the most recently written packed_key value without consuming it.
 * Returns 0 if the buffer is empty.
 */
uint32_t Platform_Keyboard_Buffer_Peek_Latest(void);

/** Begin accepting text input events (e.g., enable IME). */
void Hw_Textinput_Start(void);

/** Stop accepting text input events. */
void Hw_Textinput_Stop(void);



/* ========================================================================= */
/*  EMS — the LIM EMS manager (WIZARDS.EXE seg012)                           */
/*                                                                           */
/*  The routines that call int 67h, emulated in platform/ems/PFL_EMS.c and   */
/*  shared by every backend.  An EMM handle is the address of its pages; a   */
/*  handle number is what the EMM driver would have handed out.               */
/* ========================================================================= */

/** The page frame: the first of the 4 logical pages last mapped. */
extern uint8_t * EMS_PFBA;

int16_t Test_For_EMM(void);
int16_t Get_Open_EMM_Handle_Count(void);
int16_t Get_Remaining_EMM_Blocks(void);
int16_t Get_EMM_Handle_Blocks(uint8_t * emm_handle);
uint8_t * Allocate_EMM_Space(int16_t pages, const char * name);
int16_t Get_EMM_Handle_Name(char * dest, int16_t handle_number);
void Release_EMM_Handle(uint8_t * handle);
void Copy_EMM_To_Far(uint16_t target_offset, uint8_t * target_seg, uint32_t emm_data_offset, uint16_t byte_count, uint8_t * emm_handle);
void Copy_Far_To_EMM(uint16_t target_offset, uint8_t * target_seg, uint32_t emm_data_offset, uint16_t byte_count, uint8_t * emm_handle);
uint8_t * Get_EMM_Frame_Seg(void);
void Map_EMM_Frame(uint8_t * emm_handle, uint16_t emm_first);
void Fast_Map_EMM_Frame(int16_t emm_first, uint8_t * emm_handle);

/** The handle with handle number handle_number, or NULL if there is none. */
uint8_t * Platform_EMM_Handle_Address(int16_t handle_number);

/** The handle number of emm_handle, or 0 if it is not an open handle. */
int16_t Platform_EMM_Handle_Number(uint8_t * emm_handle);



/* ========================================================================= */
/*  Mouse                                                                    */
/* ========================================================================= */

/**
 * Query the current mouse button state from the platform.
 * @return  ST_LEFT_BUTTON if left is pressed, ST_RIGHT_BUTTON if right is pressed, 0 if neither.
 */
int16_t Platform_Get_Mouse_Button_State(void);

/**
 * Synthetic (injected) mouse button for HMS/replay click playback.
 *
 * Interpret_Mouse_Input polls Platform_Get_Mouse_Button_State() (the real OS button),
 * so a scripted click — which warps the cursor but presses no real button — is invisible
 * to polling input paths (e.g. tactical combat). Set_Synthetic_Mouse_Button lets the
 * injection drive a synthetic press that Platform_Get_Mouse_Button_State() OR-s in,
 * mirroring how the cursor warp drives SDL_GetMouseState().
 *
 * The press is held for a few button reads (Interpret_Mouse_Input reads it several times to
 * detect a click) then auto-released, so the release spin-wait `while(Mouse_Button()==X)`
 * exits instead of hanging. Call with 0 to clear immediately.
 */
#define PLATFORM_SYNTHETIC_MOUSE_HOLD 4
void Platform_Set_Synthetic_Mouse_Button(int16_t buttons);

/**
 * Warp (move) the mouse cursor to a position given in game coordinates.
 * The platform handles scaling to window coordinates.
 * @param game_x  X in game coordinates (0..319).
 * @param game_y  Y in game coordinates (0..199).
 */
void Platform_Warp_Mouse(int16_t game_x, int16_t game_y);

/**
 * Return the current window width in pixels.
 * Used by engine code that needs to convert between window and game coordinates.
 */
int Platform_Get_Window_Width(void);

/**
 * Window coordinates -> game coordinates (0..319, 0..199), through wherever the backend shows the game image (letterbox,
 * high-DPI). The outputs are clamped to the game area. Returns ST_TRUE if the point is on the game image, ST_FALSE if it is
 * outside it (a black bar, or outside the window). User_Mouse_Handler() ignores points that are not on the image.
 */
int16_t Platform_Window_To_Game(int window_x, int window_y, int16_t * game_x, int16_t * game_y);

/**
 * Game coordinates -> the window coordinates of the middle of that game pixel. The inverse of Platform_Window_To_Game():
 * for injected input (replay, Automation Driver) that has to go through User_Mouse_Handler().
 */
void Platform_Game_To_Window(int16_t game_x, int16_t game_y, int * window_x, int * window_y);

/**
 * The [Video] settings from ReMoM.ini: the window state to start in (VIEWPORT_WINDOW_STATE_* in Platform_Viewport.h), the
 * scale mode (VIEWPORT_SCALE_MODE_*), and the pixel aspect (VIEWPORT_PIXEL_ASPECT_*, from aspect_ratio).
 * Set by the application before Startup_Platform(); the windowed backend reads them. Defaults: windowed, integer, 16:10 (square).
 */
void Platform_Set_Video_Settings(int startup_window, int scale_mode, int pixel_aspect);  /* VIEWPORT_WINDOW_STATE_*, VIEWPORT_SCALE_MODE_*, VIEWPORT_PIXEL_ASPECT_* */
int Platform_Video_Startup_Window(void);
int Platform_Video_Scale_Mode(void);
int Platform_Video_Pixel_Aspect(void);
/* [Video] monitor in ReMoM.ini (GitHub issue #31): the display to start on, numbered as SDL numbers them (0 = the first; the log's
   "display [N]" lines), or PLATFORM_VIDEO_MONITOR_AUTO (the default) to let the desktop choose. Set before Startup_Platform(). */
#define PLATFORM_VIDEO_MONITOR_AUTO  -1
void Platform_Set_Video_Monitor(int monitor);
int Platform_Video_Monitor(void);

/**
 * The [Mouse] mouse_speed setting from ReMoM.ini, in percent (VIEWPORT_MOUSE_SPEED_* in Platform_Viewport.h; a value out of
 * range is taken as the default, 100). Set by the application before Startup_Platform(). At 100 nothing changes. At any other
 * speed the backend moves the captured cursor itself, from the mouse's raw movement: SDL2 and SDL3 from relative mouse mode,
 * drawing the cursor over the picture; Win32 from WM_INPUT, holding the OS pointer with a 1x1 ClipCursor. All of them capture the
 * mouse in a window too, on a click (a middle-click releases it), so the speed applies there as well.
 */
void Platform_Set_Mouse_Speed(int speed_percent);
int Platform_Mouse_Speed(void);

/**
 * Query the current mouse position from the platform.
 * @param mx  Output: mouse X coordinate (0..319 in game space).
 * @param my  Output: mouse Y coordinate (0..199 in game space).
 */
void Platform_Get_Mouse_Position_XY(int *mx, int *my);

/**
 * If the mouse has moved since the last call, save/restore the background
 * under the cursor and redraw the cursor at the new position.
 */
void Platform_Maybe_Move_Mouse(void);



/* ========================================================================= */
/*  Timer                                                                    */
/* ========================================================================= */

/**
 * Return the number of milliseconds since platform startup.
 */
uint64_t Platform_Get_Millies(void);

/**
 * Return the number of MICROseconds since platform startup, from the highest-resolution monotonic
 * counter the backend has (QueryPerformanceCounter / clock_gettime / SDL_GetPerformanceCounter).
 *
 * Why this exists alongside Platform_Get_Millies(): the windowless and Win32 backends implement
 * Platform_Get_Millies() with GetTickCount64(), whose resolution is the system timer interval
 * (~15.6 ms by default).  That is adequate for pacing a 55 ms frame but useless for timing a
 * sub-frame perf zone -- a 3 ms stage reads as 0 or 15 ms.  Perf instrumentation therefore
 * timestamps in microseconds; frame pacing keeps using the millisecond clock unchanged.
 *
 * The epoch is the same startup instant as Platform_Get_Millies(), but the two are read from
 * different counters -- do not mix them in one subtraction.
 */
uint64_t Platform_Get_Micros(void);

/**
 * Sleep for the specified number of milliseconds.
 */
void Platform_Sleep_Millies(uint64_t ms);

/**
 * Read the system clock timer as a BIOS-style tick count (~18.2 Hz).
 * Used by Randomize() and the timing system.
 */
uint64_t Read_System_Clock_Timer(void);



/* ========================================================================= */
/*  Audio                                                                    */
/* ========================================================================= */

/**
 * The PCM stream: one stereo, signed 16-bit, interleaved output that the backend pulls from a callback on its audio thread.  The AIL port
 * (ail/include/AIL_Synth.h) renders into it -- the 120 Hz serve_driver tick runs inside the callback (PLAN-AIL-Port.md Phase 2).
 *
 * The callback fills frame_count frames (2 * frame_count int16_t).  It runs with the stream's lock held; the main thread takes the same
 * lock (Platform_Audio_Stream_Lock / _Unlock) around everything it does to state the callback reads -- AIL's "pushf / cli".
 */
typedef void (*Platform_Audio_Stream_Fn)(void * user, int16_t * frames, uint32_t frame_count);

/**
 * Open the stream and start pulling.  *sample_rate is the rate asked for and, on return, the rate the device runs at (render at that).
 * Only one stream is open at a time.
 * @return  0 on success; -1 when this backend has no audio output (windowless) or the device could not be opened (logged).
 */
int Platform_Audio_Stream_Open(uint32_t * sample_rate, Platform_Audio_Stream_Fn stream_fn, void * user);

/** Stop pulling and close the stream; afterwards the callback is never called.  Safe when no stream is open. */
void Platform_Audio_Stream_Close(void);

/** Hold off the callback (or wait for it to return).  Not recursive.  No-ops when no stream is open. */
void Platform_Audio_Stream_Lock(void);
void Platform_Audio_Stream_Unlock(void);

/* A tap on the stream: called (on the audio thread) with every buffer the stream plays, S16 stereo, and the stream's sample rate.  The
   demo capture (platform/capture) sets it while a capture runs; NULL removes it.  It may be set before the stream opens. */
typedef void (*Platform_Audio_Stream_Tap_Fn)(const uint8_t * stream, int len, uint32_t sample_rate);
void Platform_Audio_Stream_Set_Tap(Platform_Audio_Stream_Tap_Fn tap_fn);

/* The system's MIDI synth, for the game's General MIDI choice (platform/midi/PFL_MIDI_Out.c): Windows' MIDI mapper; nothing elsewhere and on
   the windowless backend.  Send takes one whole message (a channel message, or F0 ... F7). */
int Platform_MIDI_Out_Available(void);                  /* 1 if there is a synth to open */
int Platform_MIDI_Out_Open(void);                       /* 0 on success */
void Platform_MIDI_Out_Send(const uint8_t * message, uint32_t length);
void Platform_MIDI_Out_Close(void);



/* ========================================================================= */
/*  Frame Callback (for synthetic input injection)                           */
/* ========================================================================= */

/**
 * Register an optional per-frame callback for simulated input injection.
 * Called once per Platform_Event_Handler() when no replay is active.
 * Used by the artificial human player to inject scripted actions.
 * @param callback  Function to call each frame, or NULL to unregister.
 */
void Platform_Register_Frame_Callback(void (*callback)(void));



/* ========================================================================= */
/*  Win32 Legacy                                                             */
/* ========================================================================= */

#ifdef _STU_WIN
void Pump_Events(void);
void Pump_Paints(void);
void MWA_Set_Mouse_Position(int16_t x, int16_t y);
void MWA_Exit_With_Message(char *string);
#endif



#ifdef __cplusplus
}
#endif



/* ========================================================================= */
/*  Mouse Debug Log                                                          */
/*                                                                           */
/*  When MOUSE_DEBUG is defined, all MOUSE_LOG() calls write to              */
/*  mouse_debug.log in the working directory (not stderr, which gets         */
/*  redirected to CON on Win32 debug builds).                                */
/* ========================================================================= */

#ifdef MOUSE_DEBUG
#include <stdio.h>

static FILE *mouse_dbg_log_file = NULL;

static FILE *Mouse_Dbg_Log(void)
{
    if(mouse_dbg_log_file == NULL)
    {
        mouse_dbg_log_file = fopen("mouse_debug.log", "w");
        if(mouse_dbg_log_file != NULL) { setvbuf(mouse_dbg_log_file, NULL, _IONBF, 0); }
    }
    return (mouse_dbg_log_file != NULL) ? mouse_dbg_log_file : stderr;
}

#define MOUSE_LOG(...) fprintf(Mouse_Dbg_Log(), __VA_ARGS__)
#endif

#endif /* PLATFORM_H */
