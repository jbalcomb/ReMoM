
#include "Keyboard.h"  /* Keyboard_Status() */  /* CLAUDE */
#include "Mouse.h"
#include "MOX_DEF.h"
#include "MOX_TYPE.h"
#include "Timer.h"
#include "Video.h"
#include "random.h"  /* g_random_call_count for CALL_TRACE */

#include "../../platform/include/Platform.h"
#include "../../platform/include/Platform_Perf.h"
#include "../../STU/src/STU_LOG.h"  /* CALL_TRACE */

#include <stdbool.h>



void Release_Time_Seconds(uint32_t delay);


/* -------------------------------------------------------------------------- */

#define DELAY_EVENT_HANDLE_LIMIT    12500
#define DELAY_MOUSE_UPDATE_LIMIT    20000

#define RELEASE_TIME_MAX_TICKS      4

static uint64_t delay_start;

static uint64_t timer_ticks_mark_time;
static uint64_t timer_frame_count;

// WZD dseg:71E4
/* OGBUG: nothing writes it -- always 1 */
int16_t wait_ticks_or_input_enabled = 1;

/* -------------------------------------------------------------------------- */


// WZD s002p01
void Mark_Time(void)
{
    TRACE_ENTER();
    timer_ticks_mark_time = Platform_Get_Millies();
    delay_start = Read_System_Clock_Timer();
    TRACE_EXIT();
}

// WZD s002p02
/*
returns the BIOS timer ticks (18.2 Hz) passed since the last Mark_Time(), low word only
OGBUG: dead code -- no caller
*/
int16_t Time_Passed(void)
{
    /* HACK */  /* the BIOS tick count at 0000:046Ch, counted from Platform_Get_Millies() in 55 ms ticks; timer_ticks_mark_time is Mark_Time()'s copy of it */
    return (int16_t)((uint16_t)(Platform_Get_Millies() / PLATFORM_MILLISECONDS_PER_FRAME) - (uint16_t)(timer_ticks_mark_time / PLATFORM_MILLISECONDS_PER_FRAME));
}


// WZD s002p03
/* Original had two loops: a bare busy-wait (no event processing, ~55ms dead time) followed by a frame-cap loop that only ran once. */
/* Replaced with a single loop that processes events and updates the cursor during the wait, so the mouse stays responsive. */
void Release_Time(int ticks)
{
    uint64_t tick_end;
    TRACE_ENTER();
    tick_end = timer_ticks_mark_time + (ticks * PLATFORM_MILLISECONDS_PER_FRAME);  /* ~ IBM-PC - 55 ms per BIOS timer tick */

    /* OGBUG:   the wait also ends once 4 ticks have passed since Mark_Time(), so any wait longer than 4 ticks (~0.22 s) is cut to 4: Call_Lightning_Turn's 12, the diplomacy portrait fade's 30, Screen_Conquest's 6 */
    /* HACK */  /* replicates the OG cap */
    if(tick_end > (timer_ticks_mark_time + (RELEASE_TIME_MAX_TICKS * PLATFORM_MILLISECONDS_PER_FRAME)))
    {
        tick_end = (timer_ticks_mark_time + (RELEASE_TIME_MAX_TICKS * PLATFORM_MILLISECONDS_PER_FRAME));
    }
    { uint64_t perf_wait_begin_ms = Platform_Get_Millies();
    while(Platform_Get_Millies() < tick_end)
    {
        Platform_Pump_Events();  /* pumps events AND refreshes cursor (polls OS position, redraws only if moved) */
        Platform_Sleep_Millies(1);
    }
    /* FR5a tick-aware accounting (doc/@AI_Plans/PRD-Performance-Management.md).
     *
     * MEASUREMENT ONLY -- this reports, it does not change pacing.  The wait above is untouched:
     * same condition, same loop body, same exit.  Two clock reads and one call are added around it.
     *
     * Why it has to be here: Release_Time holds the image for N ticks WITHOUT presenting, so from
     * the outside a 3-tick hold is indistinguishable from one frame that overran by 110 ms.  Only
     * this function knows the difference, so only this function can report it.
     *
     * Both figures are reported.  `ticks` is the nominal advance.  The measured elapsed time is
     * what gets subtracted, because the loop above is `while(now < tick_end)` -- when logic has
     * already overrun past tick_end the body never runs and nothing is waited, while `ticks` is
     * unchanged.  Subtracting a nominal ticks * 55 ms there would invent a hold that never
     * happened and relabel a real overrun as idle.  Measured elapsed is ~0 in that case, which is
     * the truth. */
    Perf_Note_Release_Time(ticks, Platform_Get_Millies() - perf_wait_begin_ms); }
    timer_frame_count += ticks;
    TRACE_EXIT();
}


// WZD s002p04
/*
waits until 'ticks' BIOS timer ticks have passed since Mark_Time(), or a key is pressed, or a mouse button is pressed or was clicked
gives up when the count reads out of range (negative, or 400 ticks / ~22 s or more)
OGBUG: dead code -- no caller
OGBUG: reads the BIOS tick count from segment BX (whatever Mouse_Buffer2() left there) instead of segment 0, so on DOS the count it compares is not the timer
*/
void Release_Time_Or_Input(int16_t ticks)
{
    int32_t ticks_passed = 0;

    if(wait_ticks_or_input_enabled == 0) { return; }

    do
    {
        if(Keyboard_Status() != 0) { return; }

        if((Mouse_Button() != 0) || (Mouse_Buffer2() != 0)) { return; }

        /* HACK */  /* the BIOS tick count at 0000:046Ch, counted from Platform_Get_Millies() in 55 ms ticks; timer_ticks_mark_time is Mark_Time()'s copy of it */
        ticks_passed = (int32_t)((Platform_Get_Millies() / PLATFORM_MILLISECONDS_PER_FRAME) - (timer_ticks_mark_time / PLATFORM_MILLISECONDS_PER_FRAME));

        if(ticks_passed < 0) { return; }

        if((ticks_passed >> 16) != 0) { return; }

        if((int16_t)ticks_passed < 0) { return; }

        if((int16_t)ticks_passed >= 400) { return; }

    } while((int16_t)ticks_passed < ticks);

}


// WZD s002p05
/*
waits out the vertical retrace in progress, if any, then waits for the next one to begin
*/
void Wait_For_Vsync(void)
{
    /* HACK */  /* asm: in al, 3DAh / and al, 8 -- two polls of the VGA input status register (bit 3 = in vertical retrace); stands in as a wait for the start of the next 70.086 Hz retrace period, 14268 microseconds */
    uint64_t next_retrace_micros = 0;

    next_retrace_micros = (((Platform_Get_Micros() / 14268) + 1) * 14268);

    while(Platform_Get_Micros() < next_retrace_micros) { }

}


void Release_Time_Seconds(uint32_t delay)
{
    bool pressed;
    bool handled;
    int mx;
    int my;
    uint32_t mouse_time;
    int32_t diff;
    uint32_t now;
    pressed = false;
    handled = false;
    mx = pointer_x;
    my = pointer_y;
    mouse_time = (uint32_t)Read_System_Clock_Timer();
    while(1)
    {
        now = (uint32_t)Read_System_Clock_Timer();
        diff = (int32_t)(now - delay_start);
        if(
            (diff < 0)
            ||
#pragma warning(suppress : 4018)  // TODO  signed/unsigned mismatch  /* CLAUDE */  /* diff is >= 0 here (the test above), so comparing it with the uint32_t delay is safe */
            (diff >= delay)
        )
        {
            if(!handled) { Platform_Event_Handler(); }
            return;
        }
        if(diff < DELAY_EVENT_HANDLE_LIMIT) { continue; }
        Platform_Event_Handler();
        handled = true;
        if(!pressed)
        {
            if(Mouse_Button()) { pressed = true; }
        }
        else
        {
            if(Mouse_Button()) { return; }
        }
        if(
            ((mx != pointer_x) || (my != pointer_y))  /* mouse moved? pointer_x,y got updated in Platform_Event_Handler() */
            &&
            ((now - mouse_time) > DELAY_MOUSE_UPDATE_LIMIT)
            )
        {
            mouse_time = now;
            End_Fade();
        }
    }
}


/*
    CLAUDE  HACK  GitHub issue #33.  Not in the asm.

    Show_Off_Learned_Spell()'s 45-stage new-spell decode (WZD o118p06) and Turn_Big_Book_Page()'s 4 stages (WZD o118p11) have no Mark_Time() /
    Release_Time() pair.  On the original each of their frames was paced by the VGA retrace waits in the display path: Toggle_Pages_Effect() (pfe_Default) calls
    Refresh_Palette() (WZD s021p01), which waits for a retrace before it looks at any color (cx starts at 0), then Toggle_Pages() |-> Page_Flip() (WZD
    s28p04), which calls Wait_For_Vsync_ (WZD s002p05).  At least two 70.086 Hz retraces per frame.  ReMoM has neither wait, so these loops ran at the
    host's present rate (none at all on Win32 GDI and windowless).

    Putting the waits back in Page_Flip() and Refresh_Palette() paces every screen, not just these two, so for now only these two loops are paced, here:
    Mark_Retrace_Time() at the top of the frame, Release_Retrace_Time(2) after its Toggle_Pages_Effect().  The frame then lasts at least 2 retraces from the
    mark, whatever the host's present took.  The global change is kept as an experiment: doc/@AI_Plans/EXPERIMENT-Wait-For-Vsync.md.
*/
/* VGA 320x200 (Mode Y) refreshes at 25.175 MHz / (800 * 449) = 70.086 Hz, one vertical retrace every 14268 microseconds */
#define VGA_RETRACE_PERIOD_MICROS   14268

static uint64_t retrace_time_mark_micros;

void Mark_Retrace_Time(void)
{
    retrace_time_mark_micros = Platform_Get_Micros();
}

void Release_Retrace_Time(int retraces)
{
    static uint64_t longest_sleep_micros = 1000;  /* the longest a 1 ms sleep has taken; ~15600 where the OS timer runs at its 64 Hz default */
    uint64_t deadline = 0;
    uint64_t now = 0;
    uint64_t sleep_start = 0;

    deadline = (retrace_time_mark_micros + ((uint64_t)retraces * VGA_RETRACE_PERIOD_MICROS));
    now = Platform_Get_Micros();

    while(now < deadline)
    {
        /* sleep only while the sleep cannot overshoot the deadline, and spin the rest */
        if((deadline - now) > (longest_sleep_micros + 1000))
        {
            Platform_Pump_Events();  /* as Release_Time(): events and the cursor keep up during the wait */
            sleep_start = Platform_Get_Micros();
            Platform_Sleep_Millies(1);
            now = Platform_Get_Micros();
            if((now - sleep_start) > longest_sleep_micros) { longest_sleep_micros = (now - sleep_start); }
        }
        else
        {
            now = Platform_Get_Micros();
        }
    }
}
