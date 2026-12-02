#include <gtest/gtest.h>

#include "../src/AIL.h"
#include "../src/SOUND.h"

/*
    BLASTER__board_ID (WZD s38p11) parses the BLASTER environment variable: A (I/O port, hex), I (IRQ), D (DMA), T (board type, clamped to 4).
    ReMoM has no DOS environment, so a HACK inside it supplies the string the configured card would have set: "A220 I7 D1 T4" for SND_SBPro2
    (SB Pro OPL3), otherwise "A220 I7 D1 T2" (SB Pro YM3812).  Audio_Init switches on the returned type.
    Only the type leaves the function: A, I and D land in a function static nothing reads (OGBUG: dead store), so only the return value is checked.
*/

extern "C" {
extern int16_t AIL_mdi_driver;
}

TEST(BLASTER_board_ID_test, SBPro2ReportsType4)
{
    int16_t saved_mdi_driver = AIL_mdi_driver;
    AIL_mdi_driver = SND_SBPro2;
    int16_t board_type = BLASTER__board_ID();
    AIL_mdi_driver = saved_mdi_driver;
    EXPECT_EQ(board_type, 4);
}

TEST(BLASTER_board_ID_test, SBProReportsType2)
{
    int16_t saved_mdi_driver = AIL_mdi_driver;
    AIL_mdi_driver = SND_SBPro;
    int16_t board_type = BLASTER__board_ID();
    AIL_mdi_driver = saved_mdi_driver;
    EXPECT_EQ(board_type, 2);
}
