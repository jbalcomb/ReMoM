/*
    STU_VOC_To_WAV -- Creative Voice File to RIFF WAVE.  See STU_VOC_To_WAV.h.

    Changed in the move from sdl2_Audio.c's Convert_VOC_To_WAV: the VOC header's own data offset is used instead of a fixed 26 bytes;
    the output is sized from the data instead of a ring of five fixed 128 KB buffers (a longer VOC overran them); the rate is the
    first sound block's (it was the last one's); continuation and silence blocks are read; errors are returned instead of logged.
*/
#include "STU_VOC_To_WAV.h"

#include <stdlib.h>
#include <string.h>

#define VOC_SIGNATURE           "Creative Voice File\x1A"
#define VOC_SIGNATURE_LENGTH    20
#define VOC_HEADER_LENGTH       26
#define WAV_HEADER_LENGTH       44
#define LBX_SOUND_HEADER_LENGTH 16
#define LBX_SOUND_MAGIC         0xDEAF

static uint16_t Read_LE_16(const uint8_t * p)
{
    return (uint16_t)(p[0] | (p[1] << 8));
}

static uint32_t Read_LE_24(const uint8_t * p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16);
}

static void Write_LE_16(uint8_t * p, uint16_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
}

static void Write_LE_32(uint8_t * p, uint32_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
    p[2] = (uint8_t)(value >> 16);
    p[3] = (uint8_t)(value >> 24);
}

/*
    Walks the blocks.  With out == NULL it only counts: *sample_count and *time_constant.  Otherwise it writes the samples to out.
*/
static int Walk_Blocks(const uint8_t * data, uint32_t length, uint8_t * out, uint32_t * sample_count, int * time_constant)
{
    uint32_t position = 0;
    uint32_t samples = 0;

    while(position < length)
    {
        uint8_t type = data[position];
        uint32_t block_length = 0;
        const uint8_t * body = NULL;

        if(type == 0)                               /* terminator */
        {
            break;
        }
        if(length - position < 4)
        {
            return STU_VOC_TO_WAV_BAD_BLOCK;
        }
        block_length = Read_LE_24(&data[position + 1]);
        if(block_length > length - position - 4)
        {
            return STU_VOC_TO_WAV_BAD_BLOCK;
        }
        body = &data[position + 4];

        switch(type)
        {
            case 1:                                 /* sound data: time constant, pack type, samples */
            {
                if(block_length < 2)
                {
                    return STU_VOC_TO_WAV_BAD_BLOCK;
                }
                if(body[1] != 0)
                {
                    return STU_VOC_TO_WAV_UNSUPPORTED;
                }
                if(*time_constant < 0)
                {
                    *time_constant = body[0];
                }
                if(out != NULL)
                {
                    memcpy(&out[samples], &body[2], block_length - 2);
                }
                samples += block_length - 2;
            } break;
            case 2:                                 /* sound continuation: samples */
            {
                if(out != NULL)
                {
                    memcpy(&out[samples], body, block_length);
                }
                samples += block_length;
            } break;
            case 3:                                 /* silence: length - 1, time constant */
            {
                uint32_t silence = 0;
                if(block_length < 3)
                {
                    return STU_VOC_TO_WAV_BAD_BLOCK;
                }
                silence = (uint32_t)Read_LE_16(body) + 1;
                if(*time_constant < 0)
                {
                    *time_constant = body[2];
                }
                if(out != NULL)
                {
                    memset(&out[samples], 0x80, silence);
                }
                samples += silence;
            } break;
            case 4:                                 /* marker */
            case 5:                                 /* text */
            case 6:                                 /* repeat start */
            case 7:                                 /* repeat end */
            {
            } break;
            default:                                /* 8 extended, 9 new sound data, anything else */
            {
                return STU_VOC_TO_WAV_BAD_BLOCK;
            } break;
        }

        position += 4 + block_length;
    }

    *sample_count = samples;
    return STU_VOC_TO_WAV_OK;
}

int STU_VOC_To_WAV(const uint8_t * voc, uint32_t voc_len, uint8_t ** wav_out, uint32_t * wav_len_out)
{
    uint32_t data_offset = 0;
    uint32_t sample_count = 0;
    uint32_t sample_rate = 0;
    int time_constant = -1;
    int result = 0;
    uint8_t * wav = NULL;

    *wav_out = NULL;
    *wav_len_out = 0;

    if(voc == NULL)
    {
        return STU_VOC_TO_WAV_BAD_HEADER;
    }
    if(voc_len >= LBX_SOUND_HEADER_LENGTH && Read_LE_16(voc) == LBX_SOUND_MAGIC)
    {
        voc += LBX_SOUND_HEADER_LENGTH;
        voc_len -= LBX_SOUND_HEADER_LENGTH;
    }
    if(voc_len < VOC_HEADER_LENGTH || memcmp(voc, VOC_SIGNATURE, VOC_SIGNATURE_LENGTH) != 0)
    {
        return STU_VOC_TO_WAV_BAD_HEADER;
    }
    data_offset = Read_LE_16(&voc[20]);
    if(data_offset > voc_len)
    {
        return STU_VOC_TO_WAV_BAD_HEADER;
    }

    result = Walk_Blocks(&voc[data_offset], voc_len - data_offset, NULL, &sample_count, &time_constant);
    if(result != STU_VOC_TO_WAV_OK)
    {
        return result;
    }
    if(time_constant < 0)
    {
        return STU_VOC_TO_WAV_NO_SOUND;
    }
    sample_rate = 1000000u / (uint32_t)(256 - time_constant);

    wav = (uint8_t *)malloc(WAV_HEADER_LENGTH + sample_count + 1);   /* + 1: RIFF pads a chunk to an even length */
    if(wav == NULL)
    {
        return STU_VOC_TO_WAV_NO_MEMORY;
    }
    Walk_Blocks(&voc[data_offset], voc_len - data_offset, &wav[WAV_HEADER_LENGTH], &sample_count, &time_constant);
    if((sample_count & 1) != 0)
    {
        wav[WAV_HEADER_LENGTH + sample_count] = 0;
    }

    memcpy(&wav[0], "RIFF", 4);
    Write_LE_32(&wav[4], WAV_HEADER_LENGTH - 8 + sample_count + (sample_count & 1));
    memcpy(&wav[8], "WAVE", 4);
    memcpy(&wav[12], "fmt ", 4);
    Write_LE_32(&wav[16], 16);
    Write_LE_16(&wav[20], 1);                       /* PCM */
    Write_LE_16(&wav[22], 1);                       /* mono */
    Write_LE_32(&wav[24], sample_rate);
    Write_LE_32(&wav[28], sample_rate);             /* bytes per second: 1 byte per frame */
    Write_LE_16(&wav[32], 1);                       /* block align */
    Write_LE_16(&wav[34], 8);                       /* bits per sample */
    memcpy(&wav[36], "data", 4);
    Write_LE_32(&wav[40], sample_count);

    *wav_out = wav;
    *wav_len_out = WAV_HEADER_LENGTH + sample_count + (sample_count & 1);
    return STU_VOC_TO_WAV_OK;
}
