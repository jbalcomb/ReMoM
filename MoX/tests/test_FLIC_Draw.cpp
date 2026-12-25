// test_FLIC_Draw.cpp -- Get_Full_Store_Flag()
//
// A picture header with EMM handle 0 is in conventional memory: the flag is the FRAME_TYPE byte of the header itself.
// A non-zero handle means the picture is in EMS: the flag is the FRAME_TYPE byte of the picture's header there, at (logical page << 14) + page offset.
// ReMoM's only EMS picture is the file animation in _VGAFILEH_seg, so every non-zero handle reads from it.

#include <gtest/gtest.h>
#include <cstring>

extern "C" {
#include "../src/MOX_TYPE.h"
#include "../src/EMS/EMS.h"
#include "../src/FLIC_Draw.h"
#include "../../platform/include/Platform.h"
}

TEST(Get_Full_Store_Flag_test, ConventionalMemory_ReadsHeaderFrameType)
{
    uint8_t header[32];

    memset(header, 0, sizeof(header));
    header[FLIC_HDR_POS_EMM_HANDLE_NUMBER] = 0;
    header[FLIC_HDR_POS_FRAME_TYPE] = 1;
    EXPECT_EQ(Get_Full_Store_Flag(header), 1);

    header[FLIC_HDR_POS_FRAME_TYPE] = 0;
    EXPECT_EQ(Get_Full_Store_Flag(header), 0);
}

TEST(Get_Full_Store_Flag_test, EMS_ReadsFrameTypeAtLogicalPageAndOffset)
{
    uint8_t header[32];
    uint8_t ems_frame_type = 0;
    const uint16_t logical_page = 2;
    const uint16_t page_offset = 256;
    const uint32_t ems_header_offset = (((uint32_t)logical_page << 14) + page_offset);

    if(_VGAFILEH_seg == NULL) { Init_EMS(); }
    ASSERT_NE(_VGAFILEH_seg, (uint8_t *)NULL);

    memset(header, 0, sizeof(header));
    header[FLIC_HDR_POS_EMM_HANDLE_NUMBER] = 1;
    header[FLIC_HDR_POS_EMM_LOGICAL_PAGE_NUMBER] = (uint8_t)logical_page;
    header[FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET] = (uint8_t)(page_offset & 0xFF);
    header[FLIC_HDR_POS_EMM_LOGICAL_PAGE_OFFSET + 1] = (uint8_t)(page_offset >> 8);
    // the header's own FRAME_TYPE must be ignored when the picture is in EMS
    header[FLIC_HDR_POS_FRAME_TYPE] = 0;

    ems_frame_type = 1;
    Copy_Far_To_EMM(0, &ems_frame_type, (ems_header_offset + FLIC_HDR_POS_FRAME_TYPE), 1, _VGAFILEH_seg);
    EXPECT_EQ(Get_Full_Store_Flag(header), 1);

    header[FLIC_HDR_POS_FRAME_TYPE] = 1;
    ems_frame_type = 0;
    Copy_Far_To_EMM(0, &ems_frame_type, (ems_header_offset + FLIC_HDR_POS_FRAME_TYPE), 1, _VGAFILEH_seg);
    EXPECT_EQ(Get_Full_Store_Flag(header), 0);
}
