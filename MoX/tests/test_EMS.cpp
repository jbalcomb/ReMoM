// test_EMS.cpp -- Copy_Far_To_EMM() / Copy_EMM_To_Far() on the VGAFILEH buffer
//
// Init_EMS() opens _VGAFILEH_seg as a reserved 5-page EMM handle, Open_EMM_Handle(5, "VGAFILEH", 1), so a write and a read-back
// through Copy_Far_To_EMM() / Copy_EMM_To_Far() round-trip (Zoom_Fade() parks its 64000-byte bitmap there in two 32000-byte halves).

#include <gtest/gtest.h>
#include <cstring>

extern "C" {
#include "../src/MOX_TYPE.h"
#include "../src/EMS/EMS.h"
#include "../../platform/include/Platform.h"
}

TEST(EMS_VGAFILEH_test, MapnWriteThenMapnReadRoundTrips)
{
    static uint8_t source[64000];
    static uint8_t target[64000];
    int itr = 0;

    if(_VGAFILEH_seg == NULL) { Init_EMS(); }
    ASSERT_NE(_VGAFILEH_seg, (uint8_t *)NULL);

    for(itr = 0; itr < 64000; itr++) { source[itr] = (uint8_t)(itr * 7); }
    memset(target, 0, sizeof(target));

    Copy_Far_To_EMM(0, source, 0, 32000, _VGAFILEH_seg);
    Copy_Far_To_EMM(0, (source + 32000), 32000, 32000, _VGAFILEH_seg);

    Copy_EMM_To_Far(0, target, 0, 32000, _VGAFILEH_seg);
    Copy_EMM_To_Far(0, (target + 32000), 32000, 32000, _VGAFILEH_seg);

    EXPECT_EQ(memcmp(source, target, sizeof(source)), 0);
}

TEST(EMS_VGAFILEH_test, HandleHasFivePages)
{
    if(_VGAFILEH_seg == NULL) { Init_EMS(); }
    ASSERT_NE(_VGAFILEH_seg, (uint8_t *)NULL);

    EXPECT_EQ(Get_EMM_Handle_Blocks(_VGAFILEH_seg), 5);
}
