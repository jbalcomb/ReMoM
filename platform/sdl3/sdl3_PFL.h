#ifndef SDL3_PFL_H
#define SDL3_PFL_H

#include <stdint.h>

#include <inttypes.h>
#include <stdbool.h>

#include <string.h>

#include <SDL3/SDL.h>




/*
    Frames Per Second (FPS)
    Millisconds Per Frame

DELAY_EVENT_HANDLE_LIMIT
DELAY_MOUSE_UPDATE_LIMIT

*/
#define MILLISECONDS_PER_SECOND 1000
#define MILLISECONDS_PER_FRAME 55  // ~ IBM-PC - 55 ms per BIOS timer tick
// #define FRAMES_PER_SECOND 20
#define FRAMES_PER_SECOND (MILLISECONDS_PER_SECOND / MILLISECONDS_PER_FRAME)  // ~== (100 0 / 55) = 18.18___



/*
    BEGIN:  ./src/boolvec.h
*/

#define BOOLVEC_DECLARE(_name_, _fnum_) uint8_t _name_[((_fnum_) + 7) / 8]
#define BOOLVEC_CLEAR(_name_, _fnum_) do { if((_fnum_) <= 8) { (_name_)[0] = 0; } else { memset(&(_name_), 0, sizeof(_name_)); } } while(0)
// #define BOOLVEC_COPY(_named_, _names_, _fnum_) do { if((_fnum_) <= 8) { (_named_)[0] = (_names_)[0]; } else { memcpy(&(_named_), &(_names_), sizeof(_named_)); } } while(0)
// #define BOOLVEC_COMP(_name1_, _name2_, _fnum_) (((_fnum_) <= 8) ? ((_name1_)[0] == (_name2_)[0]) : (memcmp((_name1_), (_name2_), ((_fnum_) + 7) / 8) == 0))
// #define BOOLVEC_PTRPARAMI(_name_) uint8_t *_name_
// #define BOOLVEC_SET0(_name_, _i_) do { int ti = (_i_); _name_[ti / 8] &= ~(1 << (ti & 7)); } while(0)
// #define BOOLVEC_SET1(_name_, _i_) do { int ti = (_i_); _name_[ti / 8] |=  (1 << (ti & 7)); } while(0)
#define BOOLVEC_SET(_name_, _i_, _v_) do { int ti = (_i_); uint8_t *tp = &(_name_[ti / 8]); if((_v_)) { *tp |= (1 << (ti & 7)); } else { *tp &= ~(1 << (ti & 7)); } } while(0)
// #define BOOLVEC_TOGGLE(_name_, _i_) do { int ti = (_i_); _name_[ti / 8] ^=  (1 << (ti & 7)); } while(0)
// #define BOOLVEC_IS0(_name_, _i_) ((_name_[(_i_) / 8] & (1 << ((_i_) & 7))) == 0)
#define BOOLVEC_IS1(_name_, _i_) ((_name_[(_i_) / 8] & (1 << ((_i_) & 7))) != 0)
// #define BOOLVEC_IS_CLEAR(_name_, _fnum_) (((_fnum_) <= 8) ? ((_name_)[0] == 0) : (/*FIXME*/0))
// #define BOOLVEC_ONLY1(_name_, _fnum_) (((_fnum_) <= 8) ? (((_name_)[0] != 0) && (((_name_)[0] & ((_name_)[0] - 1)) == 0)) : (/*FIXME*/0))
//
// #define BOOLVEC_TBL_DECLARE(_name_, _tnum_, _fnum_) uint8_t _name_[(_tnum_)][((_fnum_) + 7) / 8]
// #define BOOLVEC_TBL_PTRPARAMM(_name_, _tnum_) &(_name_[(_tnum_)][0])
// #define BOOLVEC_TBL_CLEAR(_name_, _tnum_, _fnum_) memset(&(_name_), 0, sizeof(_name_))
// #define BOOLVEC_TBL_COPY1(_named_, _names_, _tnum_, _fnum_) BOOLVEC_COPY(_named_[_tnum_], _names_, _fnum_)
// #define BOOLVEC_TBL_SET0(_name_, _tnum_, _i_) BOOLVEC_SET0(_name_[_tnum_], _i_)
// #define BOOLVEC_TBL_SET1(_name_, _tnum_, _i_) BOOLVEC_SET1(_name_[_tnum_], _i_)
// #define BOOLVEC_TBL_SET(_name_, _tnum_, _i_) BOOLVEC_SET(_name_[_tnum_], _i_)
// #define BOOLVEC_TBL_TOGGLE(_name_, _tnum_, _i_) BOOLVEC_TOGGLE(_name_[_tnum_], _i_)
// #define BOOLVEC_TBL_IS0(_name_, _tnum_, _i_) BOOLVEC_IS0(_name_[_tnum_], _i_)
// #define BOOLVEC_TBL_IS1(_name_, _tnum_, _i_) BOOLVEC_IS1(_name_[_tnum_], _i_)

/*
    END:  ./src/boolvec.h
*/



/*
    BEGIN:  ./src/comp.h
*/

// #ifndef MIN
// #define MIN(a, b) (((a) <= (b)) ? (a) : (b))
// #endif
// #ifndef MAX
// #define MAX(a, b) (((a) >= (b)) ? (a) : (b))
// #endif
// #ifndef SETMIN
// #define SETMIN(a, b) do { if((b) < (a)) { (a) = (b); }} while(0)
// #endif
// #ifndef SETMAX
// #define SETMAX(a, b) do { if((b) > (a)) { (a) = (b); }} while(0)
// #endif
#ifndef SETRANGE
#define SETRANGE(a, b, c) do { if(((c) <= (b)) || ((b) > (a))) { (a) = (b); } else if((c) < (a)) { (a) = (c); } } while(0)
#endif
// #define ADDSATT(_v_, _n_, _top_) do { int _t_; _t_ = (_v_) + (_n_); SETMIN(_t_, (_top_)); (_v_) = _t_; } while(0)
// #define SUBSATT(_v_, _n_, _bot_) do { int _t_; _t_ = (_v_) - (_n_); SETMAX(_t_, (_bot_)); (_v_) = _t_; } while(0)
// #define SUBSAT0(_v_, _n_) SUBSATT(_v_, _n_, 0)
// #define TBLLEN(_t_) (sizeof((_t_)) / sizeof((_t_)[0]))
//
// #define SWAP(x, y) (x ^= y ^= x ^= y)

/*
    END:  ./src/comp.h
*/


#ifdef __cplusplus
extern "C" {
#endif

// ¿ C++ Name Mangled  extern SDL_Window * sdl3_window; ?
extern SDL_Window * sdl3_window;
extern SDL_Renderer * sdl3_renderer;
extern SDL_Surface * sdl3_surface_RGB666;
extern SDL_Surface * sdl3_surface_ARGB8888;
extern SDL_Texture * sdl3_texture;
extern SDL_Texture * sdl3_texture_upscaled;

extern char sdl3_window_title[];

extern SDL_Rect sdl3_blit_rect;

extern uint64_t sdl3_ticks_startup;
extern uint64_t sdl3_frame_count;
extern uint64_t sdl3_ticks_mark_time;
extern uint64_t sdl3_ticks_release_time;

extern uint64_t sdl3_performance_counter;


// MOM_PFL.H  extern SDL_Color platform_palette_buffer[256];
// extern bool sdl3_1oom_palette_to_set;

extern int sdl3_window_width;
extern int sdl3_window_height;

/* Viewport: where the game image is shown in the window, and the window <-> game mouse mapping (sdl3_Video.c).
   PLAN-Fullscreen.md phase 7 -- the SDL3 port of the SDL2 backend's phases 1-6. */
#include "../include/Platform_Viewport.h"
extern struct s_VIEWPORT sdl3_viewport;
/* Re-read the window and drawable sizes and recompute sdl3_viewport. Returns 1 if it changed (and logs the new one). */
int sdl3_Viewport_Refresh(void);
void sdl3_Viewport_Log(void);  /* one INFO line describing sdl3_viewport (and the same to the input metrics, if on) */
void sdl3_Viewport_Note_Metrics(void);  /* CLAUDE: a #viewport line into the input metrics .fwv; no-op when they are off */
void sdl3_Present_Image(void);  /* the frame into the viewport rect, per scale mode (sdl3_Video.c) */

/* Window states, fullscreen and mouse capture (sdl3_PFL.c). */
void sdl3_Set_Window_State(int window_state);  /* VIEWPORT_WINDOW_STATE_* */
int sdl3_Mouse_Is_Relative(void);  /* CLAUDE: captured in relative mode: the game cursor is tracked from relative motion */
void sdl3_Mouse_Relative_Set(int16_t game_x, int16_t game_y);  /* CLAUDE: move the captured game cursor (a warp, or the capture starting) */
int sdl3_Cursor_Overlay_Active(void);  /* CLAUDE: Linux default -- while captured, ReMoM draws the cursor over the picture (sdl3_MD.c) */
int sdl3_Mouse_Speed_Captures_Window(void);  /* CLAUDE: [Mouse] mouse_speed other than 100 -- a click captures the mouse in a window too (sdl3_MD.c) */
void sdl3_Cursor_Overlay_Draw(void);  /* CLAUDE: draw it over the frame just rendered, if captured */
void sdl3_Toggle_Fullscreen(void);  /* Alt+Enter: fullscreen <-> the window */
int sdl3_Is_Fullscreen(void);
void sdl3_Mouse_Confine_Update(void);  /* confine a captured mouse to the image rect; free it when released */
void sdl3_Mouse_Keep_On_Image(int window_x, int window_y);  /* captured: warp an off-image OS position back onto the image */



// MOM_PFL.H  extern int platform_mouse_button_status;



extern int pfl_option_mouse_speed;  // ./src/hw/sdl/hwsdl_opt.h





uint64_t Platform_Get_Millies(void);
void Platform_Sleep_Millies(uint64_t millies);

void Platform_Get_Mouse_Position_XY(int * mx, int * my);

void Platform_Maybe_Move_Mouse(void);
void Platform_Set_Warp_Guard(void);  /* CLAUDE: prevents SDL_GetMouseState/SDL_WarpMouseInWindow race */



void Platform_Event_Handler(void);
void DBG_Frame_Reset(void);  /* CLAUDE: debug */

void Platform_Window_Event(SDL_Event *sdl3_window_event);



/*
    sdl3_KD.C
*/
void Hw_Textinput_Start(void);
void Hw_Textinput_Stop(void);



#ifdef __cplusplus
}
#endif

#endif  /* #define SDL3_PFL_H */
