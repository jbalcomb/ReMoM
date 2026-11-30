/*
    STU_VOC_To_WAV -- Creative Voice File to RIFF WAVE.  See STU_VOC_To_WAV.h.

    Changed in the merge of the old converters (sdl2_Audio.c's Convert_VOC_To_WAV, STU_SND.c's STU_Convert_VOC_To_WAV and
    FUU_Convert_VOC_To_WAV, and Parse_VOC_LBX_Entry):
      - the VOC header's own block offset is used instead of a fixed 26 bytes, and its check code is checked as Parse_VOC_LBX_Entry did;
      - the output is sized from the data instead of fixed 128 KB buffers (a longer VOC overran them);
      - the rate is the first block's (it was the last one's);
      - continuation and silence blocks are read (the old converters stopped, or broke into the debugger);
      - the 16-bit output removes the 8-bit bias ((sample - 128) * 256; FUU_Convert_VOC_To_WAV shifted the unsigned sample, so silence
        came out at full negative) and gives the VOC's own rate (it wrote 44100 Hz over samples it had not resampled);
      - errors are returned instead of logged.
*/
#include "STU_VOC_To_WAV.h"

#include <stdlib.h>
#include <string.h>

#define VOC_SIGNATURE           "Creative Voice File\x1A"
#define VOC_SIGNATURE_LENGTH    20
#define VOC_HEADER_LENGTH       26
#define VOC_CHECK_CODE_BASE     0x1234              /* check code = ~version + 0x1234 */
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

/* writes count samples (8-bit unsigned) to out at sample index position, in the output format */
static void Put_Samples(uint8_t * out, uint32_t position, const uint8_t * samples, uint8_t fill, uint32_t count, int format)
{
    uint32_t itr = 0;

    if(format == STU_WAV_FORMAT_U8_MONO)
    {
        if(samples != NULL)
        {
            memcpy(&out[position], samples, count);
        }
        else
        {
            memset(&out[position], fill, count);
        }
        return;
    }
    for(itr = 0; itr < count; itr++)
    {
        uint8_t sample = (samples != NULL) ? samples[itr] : fill;
        uint16_t value = (uint16_t)((uint16_t)(sample ^ 0x80) << 8);    /* (sample - 128) * 256, as two's complement */
        uint8_t * frame = &out[(position + itr) * 4];
        Write_LE_16(&frame[0], value);
        Write_LE_16(&frame[2], value);
    }
}

/*
    Walks the blocks.  With out == NULL it only fills info (sample_count, time_constant, block_count).  Otherwise it writes the samples to
    out in the given format.
*/
static int Walk_Blocks(const uint8_t * data, uint32_t length, uint8_t * out, int format, STU_VOC_INFO * info)
{
    uint32_t position = 0;
    uint32_t samples = 0;
    uint32_t blocks = 0;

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
                if(info->time_constant < 0)
                {
                    info->time_constant = body[0];
                }
                if(out != NULL)
                {
                    Put_Samples(out, samples, &body[2], 0, block_length - 2, format);
                }
                samples += block_length - 2;
            } break;
            case 2:                                 /* sound continuation: samples */
            {
                if(out != NULL)
                {
                    Put_Samples(out, samples, body, 0, block_length, format);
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
                if(info->time_constant < 0)
                {
                    info->time_constant = body[2];
                }
                if(out != NULL)
                {
                    Put_Samples(out, samples, NULL, 0x80, silence, format);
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

        blocks++;
        info->sample_count = samples;
        info->block_count = blocks;
        position += 4 + block_length;
    }

    return STU_VOC_TO_WAV_OK;
}

/* the header, then the counting walk; *blocks and *blocks_length are the block data */
static int Read_VOC(const uint8_t * voc, uint32_t voc_len, STU_VOC_INFO * info, const uint8_t ** blocks, uint32_t * blocks_length)
{
    int result = 0;

    memset(info, 0, sizeof(*info));
    info->time_constant = -1;

    if(voc == NULL)
    {
        return STU_VOC_TO_WAV_BAD_HEADER;
    }
    if(voc_len >= LBX_SOUND_HEADER_LENGTH && Read_LE_16(voc) == LBX_SOUND_MAGIC)
    {
        info->lbx_header = 1;
        voc += LBX_SOUND_HEADER_LENGTH;
        voc_len -= LBX_SOUND_HEADER_LENGTH;
    }
    if(voc_len < VOC_HEADER_LENGTH || memcmp(voc, VOC_SIGNATURE, VOC_SIGNATURE_LENGTH) != 0)
    {
        return STU_VOC_TO_WAV_BAD_HEADER;
    }
    info->data_offset = Read_LE_16(&voc[20]);
    info->version = Read_LE_16(&voc[22]);
    info->check_code = Read_LE_16(&voc[24]);
    if(info->check_code != (uint16_t)(~info->version + VOC_CHECK_CODE_BASE))
    {
        return STU_VOC_TO_WAV_BAD_HEADER;
    }
    if(info->data_offset < VOC_HEADER_LENGTH || info->data_offset > voc_len)
    {
        return STU_VOC_TO_WAV_BAD_HEADER;
    }

    *blocks = &voc[info->data_offset];
    *blocks_length = voc_len - info->data_offset;
    result = Walk_Blocks(*blocks, *blocks_length, NULL, STU_WAV_FORMAT_U8_MONO, info);
    if(result == STU_VOC_TO_WAV_OK && info->time_constant >= 0)
    {
        info->sample_rate = 1000000u / (uint32_t)(256 - info->time_constant);
    }
    return result;
}

int STU_VOC_Info(const uint8_t * voc, uint32_t voc_len, STU_VOC_INFO * info)
{
    const uint8_t * blocks = NULL;
    uint32_t blocks_length = 0;

    return Read_VOC(voc, voc_len, info, &blocks, &blocks_length);
}

int STU_VOC_To_WAV_Format(const uint8_t * voc, uint32_t voc_len, int format, uint8_t ** wav_out, uint32_t * wav_len_out)
{
    STU_VOC_INFO info;
    const uint8_t * blocks = NULL;
    uint32_t blocks_length = 0;
    uint16_t channels = 0;
    uint16_t bytes_per_frame = 0;
    uint32_t data_size = 0;
    uint32_t padded_size = 0;
    int result = 0;
    uint8_t * wav = NULL;

    *wav_out = NULL;
    *wav_len_out = 0;

    if(format != STU_WAV_FORMAT_U8_MONO && format != STU_WAV_FORMAT_S16_STEREO)
    {
        return STU_VOC_TO_WAV_BAD_FORMAT;
    }
    result = Read_VOC(voc, voc_len, &info, &blocks, &blocks_length);
    if(result != STU_VOC_TO_WAV_OK)
    {
        return result;
    }
    if(info.time_constant < 0)
    {
        return STU_VOC_TO_WAV_NO_SOUND;
    }

    channels = (format == STU_WAV_FORMAT_U8_MONO) ? 1 : 2;
    bytes_per_frame = (format == STU_WAV_FORMAT_U8_MONO) ? 1 : 4;
    data_size = info.sample_count * bytes_per_frame;
    padded_size = data_size + (data_size & 1);      /* RIFF pads a chunk to an even length */

    wav = (uint8_t *)malloc(WAV_HEADER_LENGTH + padded_size);
    if(wav == NULL)
    {
        return STU_VOC_TO_WAV_NO_MEMORY;
    }
    Walk_Blocks(blocks, blocks_length, &wav[WAV_HEADER_LENGTH], format, &info);
    if(padded_size != data_size)
    {
        wav[WAV_HEADER_LENGTH + data_size] = 0;
    }

    memcpy(&wav[0], "RIFF", 4);
    Write_LE_32(&wav[4], WAV_HEADER_LENGTH - 8 + padded_size);
    memcpy(&wav[8], "WAVE", 4);
    memcpy(&wav[12], "fmt ", 4);
    Write_LE_32(&wav[16], 16);
    Write_LE_16(&wav[20], 1);                       /* PCM */
    Write_LE_16(&wav[22], channels);
    Write_LE_32(&wav[24], info.sample_rate);
    Write_LE_32(&wav[28], info.sample_rate * bytes_per_frame);
    Write_LE_16(&wav[32], bytes_per_frame);         /* block align */
    Write_LE_16(&wav[34], (uint16_t)((format == STU_WAV_FORMAT_U8_MONO) ? 8 : 16));
    memcpy(&wav[36], "data", 4);
    Write_LE_32(&wav[40], data_size);

    *wav_out = wav;
    *wav_len_out = WAV_HEADER_LENGTH + padded_size;
    return STU_VOC_TO_WAV_OK;
}

int STU_VOC_To_WAV(const uint8_t * voc, uint32_t voc_len, uint8_t ** wav_out, uint32_t * wav_len_out)
{
    return STU_VOC_To_WAV_Format(voc, voc_len, STU_WAV_FORMAT_U8_MONO, wav_out, wav_len_out);
}
