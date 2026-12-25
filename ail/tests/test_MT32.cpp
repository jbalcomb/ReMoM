// MT32.c (the port of AIL 2.14's MT32.INC): the MIDI bytes it sends, checked against Roland's DT1 format by hand.
// A DT1 message is F0 41 10 16 12, three address bytes, the data, a checksum, F7; the checksum makes the address and data bytes sum to 0 mod 128.

#include <gtest/gtest.h>

#include <cstring>
#include <vector>

extern "C" {
#include "XMIDI.h"
}

namespace {

std::vector<uint8_t> sent;

void Capture_Byte(void * user, uint8_t data_byte)
{
    (void)user;
    sent.push_back(data_byte);
}

std::vector<uint8_t> DT1(uint8_t a, uint8_t b, uint8_t c, const std::vector<uint8_t> & data)
{
    std::vector<uint8_t> message = { 0xF0, 0x41, 0x10, 0x16, 0x12, a, b, c };
    unsigned sum = a + b + c;
    for(uint8_t value : data)
    {
        message.push_back(value);
        sum += value;
    }
    message.push_back((uint8_t)((128 - (sum & 0x7F)) & 0x7F));
    message.push_back(0xF7);
    return message;
}

void Append(std::vector<uint8_t> & to, const std::vector<uint8_t> & what)
{
    to.insert(to.end(), what.begin(), what.end());
}

struct MT32_Driver : ::testing::Test
{
    struct s_XMIDI_DRIVER driver;

    void SetUp() override
    {
        XMIDI_Driver_Create(&driver, XMIDI_SYNTH_MT32, nullptr, nullptr, nullptr);
        XMIDI_Driver_Set_MIDI_Out(&driver, Capture_Byte, nullptr);
        sent.clear();
    }
};

}  // namespace

TEST_F(MT32_Driver, DescribesItsTimbreFile)
{
    EXPECT_STREQ(XMIDI_Describe_Driver_Data_Suffix(&driver), "MT");
    EXPECT_EQ(XMIDI_Synth_Get_Cache_Size(&driver), 0);
}

TEST_F(MT32_Driver, InitSendsResetPartsReserveAndReverbFirst)
{
    XMIDI_Init_Driver(&driver);

    std::vector<uint8_t> expected;
    Append(expected, DT1(0x7F, 0x00, 0x00, { 1 }));                                  // reset_synth: reset all
    Append(expected, DT1(0x10, 0x00, 0x0D, { 1, 2, 3, 4, 5, 6, 7, 8, 9 }));           // part/channel assignments
    Append(expected, DT1(0x10, 0x00, 0x04, { 3, 4, 3, 4, 3, 4, 3, 4, 4 }));           // init_synth: partial reserve
    Append(expected, DT1(0x10, 0x00, 0x01, { 0, 3, 2 }));                             // reverb mode, time, level
    ASSERT_GE(sent.size(), expected.size());
    EXPECT_EQ(std::vector<uint8_t>(sent.begin(), sent.begin() + (long)expected.size()), expected);
    EXPECT_EQ(expected[expected.size() - 2], 0x6A);                                    // the reverb message's checksum
}

TEST_F(MT32_Driver, ProgramChangeInBankZeroSendsOnlyTheMessage)
{
    XMIDI_Init_Driver(&driver);
    sent.clear();

    XMIDI_Synth_Send_CV_Msg(&driver, 0xC1, 70, 0);
    EXPECT_EQ(sent, (std::vector<uint8_t>{ 0xC1, 70 }));
}

TEST_F(MT32_Driver, ProgramChangeInAnotherBankPointsThePatchAtItsTimbre)
{
    XMIDI_Init_Driver(&driver);
    sent.clear();

    XMIDI_Synth_Send_CV_Msg(&driver, 0xB1, 114, 1);                                    // PATCH_BANK_SEL: bank 1, nothing sent
    EXPECT_TRUE(sent.empty());
    XMIDI_Synth_Send_CV_Msg(&driver, 0xC1, 70, 0);

    // bank 1 timbre 70 is not loaded, so the patch is set to the built-in timbre: group B (70 >= 64), number 70 & 63 = 6;
    // patch 70's address is 05 00 00 + 70 * 8 = 05 04 30
    std::vector<uint8_t> expected = DT1(0x05, 0x04, 0x30, { 1, 6 });
    Append(expected, { 0xC1, 70 });
    EXPECT_EQ(sent, expected);
}

TEST_F(MT32_Driver, SysexControllersQueueThenSendAtTheFinalByte)
{
    XMIDI_Init_Driver(&driver);
    sent.clear();

    XMIDI_Synth_Send_CV_Msg(&driver, 0xB1, 32, 0x10);                                  // START_MSB_1
    XMIDI_Synth_Send_CV_Msg(&driver, 0xB1, 33, 0x00);                                  // START_KSB_1
    XMIDI_Synth_Send_CV_Msg(&driver, 0xB1, 34, 0x01);                                  // START_LSB_1
    XMIDI_Synth_Send_CV_Msg(&driver, 0xB1, 35, 0x05);                                  // DATA_BYTE_1
    EXPECT_TRUE(sent.empty());
    XMIDI_Synth_Send_CV_Msg(&driver, 0xB1, 36, 0x07);                                  // FINAL_BYTE_1
    EXPECT_EQ(sent, DT1(0x10, 0x00, 0x01, { 0x05, 0x07 }));

    // the address moves on by (length - 1), so a further Final Byte rewrites the last byte
    sent.clear();
    XMIDI_Synth_Send_CV_Msg(&driver, 0xB1, 36, 0x09);
    EXPECT_EQ(sent, DT1(0x10, 0x00, 0x02, { 0x09 }));
}

TEST_F(MT32_Driver, InstallTimbreDumpsItIntoTimbreMemoryAndSetsThePatch)
{
    XMIDI_Init_Driver(&driver);
    sent.clear();

    std::vector<uint8_t> timbre(2 + 0x0E + 4 * 0x3A);
    timbre[0] = 0xF6;
    for(size_t itr = 2; itr < timbre.size(); itr++)
    {
        timbre[itr] = (uint8_t)(itr & 0x3F);
    }
    XMIDI_Synth_Install_Timbre(&driver, 1, 5, timbre.data());

    const uint8_t * body = timbre.data() + 2;
    std::vector<uint8_t> expected;
    Append(expected, DT1(0x08, 0x00, 0x00, std::vector<uint8_t>(body, body + 0x0E)));                              // common parameter
    Append(expected, DT1(0x08, 0x00, 0x0E, std::vector<uint8_t>(body + 0x0E, body + 0x0E + 0x3A)));                // partial 1
    Append(expected, DT1(0x08, 0x00, 0x48, std::vector<uint8_t>(body + 0x48, body + 0x48 + 0x3A)));                // partial 2
    Append(expected, DT1(0x08, 0x01, 0x02, std::vector<uint8_t>(body + 0x82, body + 0x82 + 0x3A)));                // partial 3
    Append(expected, DT1(0x08, 0x01, 0x3C, std::vector<uint8_t>(body + 0xBC, body + 0xBC + 0x3A)));                // partial 4
    Append(expected, DT1(0x05, 0x00, 0x28, { 2, 0 }));                                 // patch 5: memory timbre (group 2) number 0
    EXPECT_EQ(sent, expected);

    // resident now: the sequence would not request it again, and a second install only sets the patch
    sent.clear();
    XMIDI_Synth_Install_Timbre(&driver, 1, 5, timbre.data());
    EXPECT_EQ(sent, DT1(0x05, 0x00, 0x28, { 2, 0 }));
}
