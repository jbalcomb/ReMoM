// STU_VOC_To_WAV: synthetic Creative Voice Files, converted and compared byte for byte with the WAVE file expected.

#include <gtest/gtest.h>

#include <cstdlib>
#include <cstring>
#include <vector>

extern "C" {
#include "../src/STU_VOC_To_WAV.h"
}

namespace {

std::vector<uint8_t> Make_VOC(const std::vector<uint8_t> & blocks, bool lbx_header)
{
    std::vector<uint8_t> file;
    const char signature[] = "Creative Voice File\x1A";

    if(lbx_header)
    {
        std::vector<uint8_t> header = { 0xAF, 0xDE, 0x02, 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        file.insert(file.end(), header.begin(), header.end());
    }
    file.insert(file.end(), signature, signature + 20);
    file.insert(file.end(), { 0x1A, 0x00, 0x0A, 0x01, 0x29, 0x11 });
    file.insert(file.end(), blocks.begin(), blocks.end());
    return file;
}

uint32_t LE_32(const uint8_t * p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

}  // namespace

TEST(STU_VOC_To_WAV, SoundSilenceAndContinuationBlocks)
{
    const std::vector<uint8_t> blocks = {
        0x01, 0x05, 0x00, 0x00, 0x9C, 0x00, 0x80, 0x90, 0xA0,  // sound: time constant 156 (10000 Hz), 3 samples
        0x03, 0x03, 0x00, 0x00, 0x01, 0x00, 0x9C,              // silence: 2 samples
        0x05, 0x02, 0x00, 0x00, 'h', 0x00,                     // text: skipped
        0x02, 0x02, 0x00, 0x00, 0x70, 0x60,                    // continuation: 2 samples
        0x00,
    };
    std::vector<uint8_t> voc = Make_VOC(blocks, true);
    uint8_t * wav = nullptr;
    uint32_t wav_len = 0;

    ASSERT_EQ(STU_VOC_To_WAV(voc.data(), (uint32_t)voc.size(), &wav, &wav_len), STU_VOC_TO_WAV_OK);
    ASSERT_EQ(wav_len, 44u + 8u);                              // 7 samples, padded to even

    EXPECT_EQ(0, memcmp(&wav[0], "RIFF", 4));
    EXPECT_EQ(LE_32(&wav[4]), 44u - 8u + 8u);
    EXPECT_EQ(0, memcmp(&wav[8], "WAVEfmt ", 8));
    EXPECT_EQ(LE_32(&wav[16]), 16u);
    EXPECT_EQ(wav[20] | (wav[21] << 8), 1);                    // PCM
    EXPECT_EQ(wav[22] | (wav[23] << 8), 1);                    // mono
    EXPECT_EQ(LE_32(&wav[24]), 10000u);
    EXPECT_EQ(LE_32(&wav[28]), 10000u);
    EXPECT_EQ(wav[32] | (wav[33] << 8), 1);
    EXPECT_EQ(wav[34] | (wav[35] << 8), 8);
    EXPECT_EQ(0, memcmp(&wav[36], "data", 4));
    EXPECT_EQ(LE_32(&wav[40]), 7u);

    const uint8_t samples[] = { 0x80, 0x90, 0xA0, 0x80, 0x80, 0x70, 0x60, 0x00 };
    EXPECT_EQ(0, memcmp(&wav[44], samples, sizeof(samples)));
    free(wav);
}

TEST(STU_VOC_To_WAV, BadInputIsRejected)
{
    uint8_t * wav = (uint8_t *)1;
    uint32_t wav_len = 1;
    const uint8_t not_voc[40] = { 'R', 'I', 'F', 'F' };

    EXPECT_EQ(STU_VOC_To_WAV(not_voc, sizeof(not_voc), &wav, &wav_len), STU_VOC_TO_WAV_BAD_HEADER);
    EXPECT_EQ(wav, nullptr);
    EXPECT_EQ(wav_len, 0u);

    std::vector<uint8_t> packed = Make_VOC({ 0x01, 0x03, 0x00, 0x00, 0x9C, 0x01, 0x80, 0x00 }, false);
    EXPECT_EQ(STU_VOC_To_WAV(packed.data(), (uint32_t)packed.size(), &wav, &wav_len), STU_VOC_TO_WAV_UNSUPPORTED);

    std::vector<uint8_t> overrun = Make_VOC({ 0x01, 0x40, 0x00, 0x00, 0x9C, 0x00, 0x80 }, false);
    EXPECT_EQ(STU_VOC_To_WAV(overrun.data(), (uint32_t)overrun.size(), &wav, &wav_len), STU_VOC_TO_WAV_BAD_BLOCK);

    std::vector<uint8_t> empty = Make_VOC({ 0x00 }, false);
    EXPECT_EQ(STU_VOC_To_WAV(empty.data(), (uint32_t)empty.size(), &wav, &wav_len), STU_VOC_TO_WAV_NO_SOUND);
}
