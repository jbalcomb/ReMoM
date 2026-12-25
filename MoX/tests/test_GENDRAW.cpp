// test_GENDRAW.cpp -- Save_Screen_Seg() / Restore_Screen_Seg()
//
// Save_Screen_Seg() maps logical pages 1-4 of the VGAFILEH handle (Map_VGA_File()) and copies the first 64 KB of _screen_seg into that page frame;
// Restore_Screen_Seg() maps them again and copies them back.

#include <gtest/gtest.h>
#include <cstring>

extern "C" {
#include "../src/MOX_TYPE.h"
#include "../src/EMS/EMS.h"
#include "../src/GENDRAW.h"
#include "../../platform/include/Platform.h"
extern SAMB_ptr _screen_seg;
}

static const int SCREEN_SEG_SAVE_BYTES = 65536;
static const int EMM_PAGE_BYTES = 16384;

class ScreenSegTest : public ::testing::Test
{
protected:
    static uint8_t screen[SCREEN_SEG_SAVE_BYTES];
    static uint8_t expected[SCREEN_SEG_SAVE_BYTES];
    SAMB_ptr saved_screen_seg = nullptr;

    void SetUp() override
    {
        if(_VGAFILEH_seg == NULL) { Init_EMS(); }
        ASSERT_NE(_VGAFILEH_seg, (uint8_t *)NULL);
        saved_screen_seg = _screen_seg;
        _screen_seg = screen;
        for(int itr = 0; itr < SCREEN_SEG_SAVE_BYTES; itr++) { screen[itr] = (uint8_t)((itr * 13) + (itr >> 8)); }
        memcpy(expected, screen, sizeof(expected));
    }

    void TearDown() override
    {
        _screen_seg = saved_screen_seg;
    }
};

uint8_t ScreenSegTest::screen[SCREEN_SEG_SAVE_BYTES];
uint8_t ScreenSegTest::expected[SCREEN_SEG_SAVE_BYTES];

TEST_F(ScreenSegTest, Save_ScreenSeg_CopiesIntoVGAFILEHFromLogicalPage1)
{
    static uint8_t saved[SCREEN_SEG_SAVE_BYTES];

    Save_Screen_Seg();

    // read back through the page frame: the handle's own pages are only up to date once their mapped copies are written back
    Copy_EMM_To_Far(0, saved, EMM_PAGE_BYTES, (SCREEN_SEG_SAVE_BYTES / 2), _VGAFILEH_seg);
    Copy_EMM_To_Far(0, (saved + (SCREEN_SEG_SAVE_BYTES / 2)), (EMM_PAGE_BYTES + (SCREEN_SEG_SAVE_BYTES / 2)), (SCREEN_SEG_SAVE_BYTES / 2), _VGAFILEH_seg);

    EXPECT_EQ(memcmp(saved, expected, SCREEN_SEG_SAVE_BYTES), 0);
}

TEST_F(ScreenSegTest, Restore_ScreenSeg_BringsBackWhatWasSaved)
{
    Save_Screen_Seg();

    memset(screen, 0x5A, sizeof(screen));
    Restore_Screen_Seg();

    EXPECT_EQ(memcmp(screen, expected, SCREEN_SEG_SAVE_BYTES), 0);
}
