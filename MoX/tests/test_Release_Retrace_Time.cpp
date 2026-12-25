#include <gtest/gtest.h>

#include "../src/Timer.h"
#include "../../platform/include/Platform.h"

#include <cstdio>

/*
    GitHub issue #33: the spellbook new-spell decode (Show_Off_Learned_Spell, WZD o118p06) and page turn (Turn_Big_Book_Page, WZD o118p11) ran at host speed.
    On the original each of their frames lasted at least two 70.086 Hz VGA retraces (Refresh_Palette's wait + Page_Flip's Wait_For_Vsync_).  ReMoM paces
    just those two loops with Mark_Retrace_Time() / Release_Retrace_Time(2).  MOX_tests run windowless, where nothing presents, so without the pacing a
    frame takes microseconds.
*/

static const uint64_t retrace_period_us = 14268;

// A frame that does no work lasts two retraces from the mark.
TEST(Release_Retrace_Time_test, EmptyFrameLastsTwoRetraces)
{
    Mark_Retrace_Time();
    uint64_t t0 = Platform_Get_Micros();
    Release_Retrace_Time(2);
    uint64_t t1 = Platform_Get_Micros();
    std::printf("Release_Retrace_Time(2), empty frame: %llu us\n", (unsigned long long)(t1 - t0));
    EXPECT_GE(t1 - t0, (2 * retrace_period_us) - 100);
    EXPECT_LT(t1 - t0, (2 * retrace_period_us) + 20000);  // generous: a loaded test box can oversleep
}

// The decode loop: 45 frames, about 1.28 s, not ~1 ms.
TEST(Release_Retrace_Time_test, FortyFiveFramesTakeNinetyRetraces)
{
    const int stages = 45;
    uint64_t t0 = Platform_Get_Micros();
    for(int stage = 0; stage < stages; stage++)
    {
        Mark_Retrace_Time();
        Release_Retrace_Time(2);
    }
    uint64_t t1 = Platform_Get_Micros();
    std::printf("45 paced frames: %llu ms\n", (unsigned long long)((t1 - t0) / 1000));
    EXPECT_GE(t1 - t0, (uint64_t)stages * 2 * retrace_period_us - 1000);
}

// A frame whose work already took longer than two retraces is not held any longer: the wait is measured from the mark, so it absorbs the host's present.
TEST(Release_Retrace_Time_test, SlowFrameIsNotHeldLonger)
{
    Mark_Retrace_Time();
    uint64_t busy_until = Platform_Get_Micros() + (3 * retrace_period_us);
    while(Platform_Get_Micros() < busy_until)
    {
    }
    uint64_t t0 = Platform_Get_Micros();
    Release_Retrace_Time(2);
    uint64_t t1 = Platform_Get_Micros();
    std::printf("Release_Retrace_Time(2) after a 3-retrace frame: %llu us\n", (unsigned long long)(t1 - t0));
    EXPECT_LT(t1 - t0, 2000);
}
