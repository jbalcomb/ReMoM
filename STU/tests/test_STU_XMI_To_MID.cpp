// STU_XMI_To_MID: synthetic XMIDI files, converted and compared byte for byte with the Standard MIDI File expected.

#include <gtest/gtest.h>

#include <cstdlib>
#include <cstring>
#include <vector>

extern "C" {
#include "../src/STU_XMI_To_MID.h"
}

namespace {

void Append_BE_32(std::vector<uint8_t> & v, uint32_t value)
{
    v.push_back((uint8_t)(value >> 24));
    v.push_back((uint8_t)(value >> 16));
    v.push_back((uint8_t)(value >> 8));
    v.push_back((uint8_t)value);
}

void Append_Chunk(std::vector<uint8_t> & v, const char * id, const std::vector<uint8_t> & body)
{
    v.insert(v.end(), id, id + 4);
    Append_BE_32(v, (uint32_t)body.size());
    v.insert(v.end(), body.begin(), body.end());
    if(body.size() & 1)
    {
        v.push_back(0);
    }
}

// FORM XDIR { INFO } CAT XMID { FORM XMID { TIMB EVNT } }, as an XMIDI file is laid out
std::vector<uint8_t> Make_XMI(const std::vector<uint8_t> & events, bool lbx_header)
{
    std::vector<uint8_t> info = { 1, 0 };
    std::vector<uint8_t> timb = { 1, 0, 0, 0 };
    std::vector<uint8_t> xdir_body = { 'X', 'D', 'I', 'R' };
    std::vector<uint8_t> form_xmid_body = { 'X', 'M', 'I', 'D' };
    std::vector<uint8_t> form_xmid;
    std::vector<uint8_t> cat_body = { 'X', 'M', 'I', 'D' };
    std::vector<uint8_t> file;

    Append_Chunk(xdir_body, "INFO", info);
    Append_Chunk(form_xmid_body, "TIMB", timb);
    Append_Chunk(form_xmid_body, "EVNT", events);
    Append_Chunk(form_xmid, "FORM", form_xmid_body);
    cat_body.insert(cat_body.end(), form_xmid.begin(), form_xmid.end());

    if(lbx_header)
    {
        std::vector<uint8_t> header = { 0xAF, 0xDE, 0x01, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        file.insert(file.end(), header.begin(), header.end());
    }
    Append_Chunk(file, "FORM", xdir_body);
    Append_Chunk(file, "CAT ", cat_body);
    return file;
}

std::vector<uint8_t> Track_Of(const uint8_t * mid, uint32_t mid_len)
{
    return std::vector<uint8_t>(mid + 22, mid + mid_len);
}

}  // namespace

TEST(STU_XMI_To_MID, HeaderIsFormat0OneTrack60Ticks)
{
    std::vector<uint8_t> xmi = Make_XMI({ 0xFF, 0x2F, 0x00 }, false);
    uint8_t * mid = nullptr;
    uint32_t mid_len = 0;

    ASSERT_EQ(STU_XMI_To_MID(xmi.data(), (uint32_t)xmi.size(), &mid, &mid_len, nullptr), STU_XMI_TO_MID_OK);
    ASSERT_EQ(mid_len, 22u + 4u);
    const uint8_t header[] = { 'M', 'T', 'h', 'd', 0, 0, 0, 6, 0, 0, 0, 1, 0, 60, 'M', 'T', 'r', 'k', 0, 0, 0, 4 };
    EXPECT_EQ(0, memcmp(mid, header, sizeof(header)));
    free(mid);
}

TEST(STU_XMI_To_MID, NoteDurationsBecomeNoteOffs)
{
    const std::vector<uint8_t> events = {
        0xC0, 0x00,                     // program change
        0x90, 0x3C, 0x64, 0x3C,         // note on, 60 ticks
        0x3C,                           // delay 60
        0x90, 0x40, 0x64, 0x0A,         // note on, 10 ticks
        0x14,                           // delay 20
        0xFF, 0x2F, 0x00,               // end of track
    };
    const std::vector<uint8_t> expected = {
        0x00, 0xC0, 0x00,
        0x00, 0x90, 0x3C, 0x64,
        0x3C, 0x80, 0x3C, 0x00,         // the first note ends as the second starts
        0x00, 0x90, 0x40, 0x64,
        0x0A, 0x80, 0x40, 0x00,         // the second ends 10 ticks later
        0x0A, 0xFF, 0x2F, 0x00,         // and the track 10 after that
    };
    std::vector<uint8_t> xmi = Make_XMI(events, true);
    uint8_t * mid = nullptr;
    uint32_t mid_len = 0;
    int loops = -1;

    ASSERT_EQ(STU_XMI_To_MID(xmi.data(), (uint32_t)xmi.size(), &mid, &mid_len, &loops), STU_XMI_TO_MID_OK);
    EXPECT_EQ(Track_Of(mid, mid_len), expected);
    EXPECT_EQ(loops, 0);
    free(mid);
}

TEST(STU_XMI_To_MID, LongDelaysUseMultiByteDeltas)
{
    const std::vector<uint8_t> events = {
        0x90, 0x3C, 0x64, 0x81, 0x00,   // note on, 128 ticks (two-byte duration)
        0x7F, 0x7F, 0x02,               // delay 256
        0xFF, 0x2F, 0x00,
    };
    const std::vector<uint8_t> expected = {
        0x00, 0x90, 0x3C, 0x64,
        0x81, 0x00, 0x80, 0x3C, 0x00,
        0x81, 0x00, 0xFF, 0x2F, 0x00,
    };
    std::vector<uint8_t> xmi = Make_XMI(events, false);
    uint8_t * mid = nullptr;
    uint32_t mid_len = 0;

    ASSERT_EQ(STU_XMI_To_MID(xmi.data(), (uint32_t)xmi.size(), &mid, &mid_len, nullptr), STU_XMI_TO_MID_OK);
    EXPECT_EQ(Track_Of(mid, mid_len), expected);
    free(mid);
}

TEST(STU_XMI_To_MID, AilLoopEndsTheTrackAndReportsLoop)
{
    const std::vector<uint8_t> events = {
        0xB0, 0x74, 0x01,               // FOR (dropped)
        0x90, 0x3C, 0x64, 0x78,         // note on, 120 ticks
        0x3C,                           // delay 60
        0xB0, 0x75, 0x7F,               // NEXT: the track ends here
        0x90, 0x40, 0x64, 0x01,         // never reached
    };
    const std::vector<uint8_t> expected = {
        0x00, 0x90, 0x3C, 0x64,
        0x3C, 0x80, 0x3C, 0x00, 0x00,   // the sounding note is cut at the loop point
        0xFF, 0x2F, 0x00,
    };
    std::vector<uint8_t> xmi = Make_XMI(events, false);
    uint8_t * mid = nullptr;
    uint32_t mid_len = 0;
    int loops = 0;

    ASSERT_EQ(STU_XMI_To_MID(xmi.data(), (uint32_t)xmi.size(), &mid, &mid_len, &loops), STU_XMI_TO_MID_OK);
    EXPECT_EQ(Track_Of(mid, mid_len), expected);
    EXPECT_EQ(loops, 1);
    free(mid);
}

TEST(STU_XMI_To_MID, TempoAndAilControllersAreDropped)
{
    const std::vector<uint8_t> events = {
        0xFF, 0x51, 0x03, 0x07, 0xA1, 0x20,     // set tempo
        0xB0, 0x6E, 0x00,                       // AIL channel lock
        0xB0, 0x07, 0x64,                       // volume: kept
        0xFF, 0x2F, 0x00,
    };
    const std::vector<uint8_t> expected = {
        0x00, 0xB0, 0x07, 0x64,
        0x00, 0xFF, 0x2F, 0x00,
    };
    std::vector<uint8_t> xmi = Make_XMI(events, false);
    uint8_t * mid = nullptr;
    uint32_t mid_len = 0;

    ASSERT_EQ(STU_XMI_To_MID(xmi.data(), (uint32_t)xmi.size(), &mid, &mid_len, nullptr), STU_XMI_TO_MID_OK);
    EXPECT_EQ(Track_Of(mid, mid_len), expected);
    free(mid);
}

TEST(STU_XMI_To_MID, BadInputIsRejected)
{
    uint8_t * mid = (uint8_t *)1;
    uint32_t mid_len = 1;
    const uint8_t not_xmi[32] = { 'R', 'I', 'F', 'F' };

    EXPECT_EQ(STU_XMI_To_MID(not_xmi, sizeof(not_xmi), &mid, &mid_len, nullptr), STU_XMI_TO_MID_BAD_HEADER);
    EXPECT_EQ(mid, nullptr);
    EXPECT_EQ(mid_len, 0u);

    std::vector<uint8_t> note_off = Make_XMI({ 0x80, 0x3C, 0x00 }, false);
    EXPECT_EQ(STU_XMI_To_MID(note_off.data(), (uint32_t)note_off.size(), &mid, &mid_len, nullptr), STU_XMI_TO_MID_BAD_EVENT);

    std::vector<uint8_t> truncated = Make_XMI({ 0x90, 0x3C }, false);
    EXPECT_EQ(STU_XMI_To_MID(truncated.data(), (uint32_t)truncated.size(), &mid, &mid_len, nullptr), STU_XMI_TO_MID_BAD_EVENT);

    std::vector<uint8_t> chord;
    for(int note = 0; note < 33; note++)
    {
        chord.insert(chord.end(), { 0x90, (uint8_t)(0x20 + note), 0x64, 0x10 });
    }
    std::vector<uint8_t> too_many = Make_XMI(chord, false);
    EXPECT_EQ(STU_XMI_To_MID(too_many.data(), (uint32_t)too_many.size(), &mid, &mid_len, nullptr), STU_XMI_TO_MID_TOO_MANY_NOTES);
}
