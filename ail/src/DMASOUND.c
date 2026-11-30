/*
    DMASOUND.ASM -- IBM Audio Interface Library digital sound driver (John Miles, Miles Design, Inc.), the .VOC player, ported to C.
    Each function names the .ASM procedure it ports; see DMASOUND.h for what replaces the DSP / DMA / IRQ hardware.
    ext/ail214/DMASOUND.ASM is the reference (gitignored; main checkout).
*/
#include "DMASOUND.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static const uint8_t pan_graph[128] =
{
    0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30,
    32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62,
    64, 66, 68, 70, 72, 74, 76, 78, 80, 82, 84, 86, 88, 90, 92, 94,
    96, 98, 100, 102, 104, 106, 108, 110, 112, 114, 116, 118, 120, 122, 124, 127,
    127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127,
    127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127,
    127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127,
    127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127, 127
};

static void DMASOUND_Diagnostic(struct s_DMASOUND_DRIVER * driver, const char * format, ...)
{
    char message[256];
    va_list args;

    if(driver->diagnostic_fn == NULL)
    {
        return;
    }
    va_start(args, format);
    vsnprintf(message, sizeof(message), format, args);
    va_end(args);
    driver->diagnostic_fn(driver->user, message);
}

static uint32_t Block_Length(const uint8_t * block)
{
    return (uint32_t)block[1] | ((uint32_t)block[2] << 8) | ((uint32_t)block[3] << 16);
}

/* DMASOUND.ASM block_type */
static int16_t Block_Type(const struct s_DMASOUND_DRIVER * driver)
{
    return driver->block_ptr[0];
}

/* DMASOUND.ASM set_xblk: Set extended .VOC block parms */
static void Set_Xblk(struct s_DMASOUND_DRIVER * driver)
{
    const uint8_t * si = driver->block_ptr;

    if(si[0] != 8)
    {
        return;                                     /* (not an extended block) */
    }
    driver->xblk_tc = si[5];                        /* high byte of TC = normal sample rate */
    driver->xblk_pack = si[6];                      /* pack (AL) and mode (AH) */
    if(si[7] == 1)
    {
        driver->xblk_pack |= 0x80;                  /* stereo? yes, make pack byte negative */
    }
    driver->xblk_status = 1;                        /* flag extended block override */
}

/* DMASOUND.ASM marker_num: Return the block's marker #, -1 if it is not a marker block */
static int16_t Marker_Num(const struct s_DMASOUND_DRIVER * driver)
{
    const uint8_t * si = driver->block_ptr;

    if(si[0] != 4)
    {
        return -1;
    }
    return (int16_t)(si[4] | (si[5] << 8));
}

/* DMASOUND.ASM next_block: Index next block in voice data */
static void Next_Block(struct s_DMASOUND_DRIVER * driver)
{
    driver->block_ptr += 4 + Block_Length(driver->block_ptr);
}

/* DMASOUND.ASM set_sample_rate's "f in Hz. = 1E6 / (256 - SB_Rate)" */
static uint32_t Sample_Rate(uint8_t time_constant)
{
    return (uint32_t)(1000000UL / (uint32_t)(256 - time_constant));
}

/* DMASOUND.ASM DMA_transfer, as the pump: the data the card would be sent */
static void DMA_Transfer(struct s_DMASOUND_DRIVER * driver, const uint8_t * address, uint32_t length)
{
    driver->dma_ptr = address;
    driver->dma_len = length;
    driver->silence_len = 0;
}

/* DMASOUND.ASM process_block: Process current block in voice data (also called at the end-of-block interrupt) */
static void Process_Block(struct s_DMASOUND_DRIVER * driver)
{
    const uint8_t * si;
    uint16_t bx;
    uint16_t ax;
    uint32_t length;
    uint32_t rate;

    for(;;)                                         /* __do_block */
    {
        si = driver->block_ptr;
        switch(Block_Type(driver))
        {
            case 0:                                 /* terminator? */
            case 4:                                 /* marker (end of data?) */
            {
                driver->dac_status = DMASOUND_DAC_DONE;     /* __terminate */
                return;
            } break;
            case 1:                                 /* new voice block? */
            {
                bx = si[4];                         /* __new_voice: initiate output from new voice block */
                ax = si[5];
                if(driver->xblk_status != 0)        /* previous extended block overrides data block values */
                {
                    ax = driver->xblk_pack;
                    bx = driver->xblk_tc;
                    driver->xblk_status = 0;
                }
                driver->pack_byte = (int16_t)ax;    /* __use_vd */
                driver->stereo = (int16_t)(((ax & 0x80) >> 6) & 0x02);
                driver->current_rate = bx;
                if((ax & 0x7F) != 0)
                {
                    DMASOUND_Diagnostic(driver, "DMASOUND: voice block with ADPCM packing %u (decoded by the card's DSP) is not ported -- playback ends", (unsigned)(ax & 0x7F));
                    driver->dac_status = DMASOUND_DAC_DONE;
                    return;
                }
                length = Block_Length(si) - 2;      /* DX:AX = voice len */
                rate = Sample_Rate((uint8_t)driver->current_rate);
                driver->source_rate = (driver->stereo != 0) ? rate / 2 : rate;
                DMA_Transfer(driver, si + 6, length);   /* DS:SI -> start-of-data */
                return;
            } break;
            case 2:                                 /* continued voice block? */
            {
                rate = Sample_Rate((uint8_t)driver->current_rate);  /* __cont_voice: continue output from new voice block */
                driver->source_rate = (driver->stereo != 0) ? rate / 2 : rate;
                DMA_Transfer(driver, si + 4, Block_Length(si));
                return;
            } break;
            case 3:                                 /* silence period? (the SBLASTER builds: DSP command 80h, length+1 samples) */
            {
                driver->dma_len = 0;
                driver->dma_ptr = NULL;
                driver->silence_len = (uint32_t)(si[4] | (si[5] << 8)) + 1;
                driver->source_rate = Sample_Rate(si[6]);
                return;
            } break;
            case 6:                                 /* beginning of repeat loop? */
            {
                driver->loop_cnt = (uint16_t)(si[4] | (si[5] << 8));    /* __rept_loop */
                Next_Block(driver);
                driver->loop_ptr = driver->block_ptr;
                continue;
            } break;
            case 7:                                 /* end of repeat loop? */
            {
                if(driver->loop_cnt == 0)           /* __end_loop */
                {
                    Next_Block(driver);             /* __skip_block */
                    continue;
                }
                driver->block_ptr = driver->loop_ptr;
                if(driver->loop_cnt != 0xFFFF)
                {
                    driver->loop_cnt--;
                }
                continue;
            } break;
            case 8:                                 /* extended block type? */
            {
                Set_Xblk(driver);                   /* __extended */
                Next_Block(driver);
                continue;
            } break;
            default:                                /* else unrecognized block type, skip it */
            {
                Next_Block(driver);                 /* __skip_block */
                continue;
            } break;
        }
    }
}

void DMASOUND_Init_Driver(struct s_DMASOUND_DRIVER * driver, int needs_format, int has_mixer, int16_t default_volume, DMASOUND_Diagnostic_Fn diagnostic_fn, void * user)
{
    memset(driver, 0, sizeof(*driver));
    driver->needs_format = needs_format;
    driver->has_mixer = has_mixer;
    driver->diagnostic_fn = diagnostic_fn;
    driver->user = user;
    driver->panpot = 64;                            /* init_driver: default_pan */
    driver->main_volume = default_volume;           /* default_vol */
    driver->loop_cnt = 0;
    driver->dac_status = DMASOUND_DAC_STOPPED;
}

/* DMASOUND.ASM stop_d_pb */
void DMASOUND_Stop_D_PB(struct s_DMASOUND_DRIVER * driver)
{
    driver->dac_status = DMASOUND_DAC_STOPPED;      /* __stop_DMA */
    driver->dma_len = 0;
    driver->silence_len = 0;
    driver->primed = 0;
}

/* DMASOUND.ASM play_VOC_file: block -1 = the first block, else the block after marker #block */
void DMASOUND_Play_VOC_File(struct s_DMASOUND_DRIVER * driver, const uint8_t * file, int16_t block)
{
    int16_t marker;

    driver->xblk_status = 0;
    DMASOUND_Stop_D_PB(driver);                     /* assert VOC mode */
    driver->dac_status = DMASOUND_DAC_DONE;
    driver->block_ptr = file + (uint16_t)(file[0x14] | (file[0x15] << 8));    /* get offset of data block */
    if(block != -1)                                 /* play 1st block if no marker specified */
    {
        for(;;)                                     /* __find_blk */
        {
            if(Block_Type(driver) == 0)
            {
                return;                             /* terminator block? yes, exit (block not found) */
            }
            Set_Xblk(driver);
            marker = Marker_Num(driver);            /* get marker # (or -1 if non-marker) */
            Next_Block(driver);
            if(marker == block)
            {
                break;
            }
        }
    }
    driver->dac_status = DMASOUND_DAC_STOPPED;      /* __do_it: return w/block_ptr -> 1st file block */
}

/* DMASOUND.ASM format_block: 8-bit PCM unsigned -> signed */
static void Format_Block(uint8_t * data, uint32_t length)
{
    uint32_t itr;

    for(itr = 0; itr < length; itr++)
    {
        data[itr] = (uint8_t)(data[itr] - 0x80);
    }
}

/* DMASOUND.ASM format_VOC_file -- only in the NEEDS_FORMAT build (ADLIBG); the other builds have no such entry in driver_index, so the API
   call does nothing */
void DMASOUND_Format_VOC_File(struct s_DMASOUND_DRIVER * driver, uint8_t * file, int16_t block)
{
    uint8_t * si;
    int16_t pack = -1;
    int16_t marker;
    uint32_t length;

    if(driver->needs_format == 0)
    {
        return;
    }
    si = file + (uint16_t)(file[0x14] | (file[0x15] << 8));    /* get offset of data block */
    if(block != -1)                                 /* format 1st blk if no marker specified */
    {
        for(;;)                                     /* __form_find */
        {
            if(si[0] == 0)
            {
                return;                             /* terminator block? yes, exit (block not found) */
            }
            marker = (si[0] == 4) ? (int16_t)(si[4] | (si[5] << 8)) : (int16_t)-1;
            si += 4 + Block_Length(si);
            if(marker == block)
            {
                break;
            }
        }
    }
    for(;;)                                         /* __preform_blk */
    {
        if(si[0] == 0)
        {
            return;
        }
        if(si[0] == 1)
        {
            pack = si[5] & 0x0F;
            length = Block_Length(si) - 2;          /* voice data len = BLKLEN - 2 */
            if(pack == 0)                           /* preformat only 8-bit PCM data */
            {
                Format_Block(si + 6, length);
            }
        }
        else if(si[0] == 2)
        {
            length = Block_Length(si);
            if(pack == 0)
            {
                Format_Block(si + 4, length);
            }
        }
        si += 4 + Block_Length(si);                 /* __preform_next */
    }
}

/* DMASOUND.ASM start_d_pb (VOC_MODE) */
void DMASOUND_Start_D_PB(struct s_DMASOUND_DRIVER * driver)
{
    if(driver->dac_status != DMASOUND_DAC_STOPPED)
    {
        return;
    }
    driver->dac_status = DMASOUND_DAC_PLAYING;
    driver->primed = 0;
    Process_Block(driver);
}

/* DMASOUND.ASM pause_d_pb */
void DMASOUND_Pause_D_PB(struct s_DMASOUND_DRIVER * driver)
{
    if(driver->dac_status == DMASOUND_DAC_PLAYING)
    {
        driver->dac_status = DMASOUND_DAC_PAUSED;
    }
}

/* DMASOUND.ASM cont_d_pb */
void DMASOUND_Cont_D_PB(struct s_DMASOUND_DRIVER * driver)
{
    if(driver->dac_status == DMASOUND_DAC_PAUSED)
    {
        driver->dac_status = DMASOUND_DAC_PLAYING;
    }
}

/* DMASOUND.ASM get_VOC_status */
int16_t DMASOUND_Get_VOC_Status(const struct s_DMASOUND_DRIVER * driver)
{
    return driver->dac_status;
}

/* DMASOUND.ASM set_d_pb_vol / get_d_pb_vol / set_d_pb_pan / get_d_pb_pan */
void DMASOUND_Set_D_PB_Vol(struct s_DMASOUND_DRIVER * driver, int16_t volume)
{
    driver->main_volume = volume;
}

int16_t DMASOUND_Get_D_PB_Vol(const struct s_DMASOUND_DRIVER * driver)
{
    return driver->main_volume;
}

void DMASOUND_Set_D_PB_Pan(struct s_DMASOUND_DRIVER * driver, int16_t pan)
{
    driver->panpot = pan;
}

int16_t DMASOUND_Get_D_PB_Pan(const struct s_DMASOUND_DRIVER * driver)
{
    return driver->panpot;
}

/* the next frame of the voice as 16-bit signed; 0 when nothing is left (DONE, STOPPED) -- the end-of-block interrupt (IRQ_play_VOC:
   next_block + process_block) runs here when a block's data runs out */
static int Fetch_Frame(struct s_DMASOUND_DRIVER * driver, int32_t * left, int32_t * right)
{
    uint32_t frame_bytes;

    for(;;)
    {
        if(driver->dac_status != DMASOUND_DAC_PLAYING)
        {
            return 0;
        }
        if(driver->silence_len != 0)
        {
            driver->silence_len--;
            *left = 0;
            *right = 0;
            return 1;
        }
        frame_bytes = (driver->stereo != 0) ? 2 : 1;
        if(driver->dma_len >= frame_bytes)
        {
            if(driver->needs_format != 0)
            {
                *left = (int32_t)(int8_t)driver->dma_ptr[0] * 256;
                *right = (int32_t)(int8_t)driver->dma_ptr[frame_bytes - 1] * 256;
            }
            else
            {
                *left = ((int32_t)driver->dma_ptr[0] - 128) * 256;
                *right = ((int32_t)driver->dma_ptr[frame_bytes - 1] - 128) * 256;
            }
            driver->dma_ptr += frame_bytes;
            driver->dma_len -= frame_bytes;
            return 1;
        }
        driver->dma_len = 0;                        /* __end_of_block: go on to next block in chain */
        Next_Block(driver);
        Process_Block(driver);
    }
}

void DMASOUND_Mix(struct s_DMASOUND_DRIVER * driver, int16_t * frames, uint32_t frame_count, uint32_t output_rate)
{
    uint32_t itr;
    int32_t gain_l = 16129;
    int32_t gain_r = 16129;
    int32_t left;
    int32_t right;
    int64_t frac;
    int32_t value;
    uint64_t step;

    if(driver->dac_status != DMASOUND_DAC_PLAYING || output_rate == 0)
    {
        return;                                     /* PAUSED holds its place; STOPPED / DONE play nothing */
    }
    if(driver->has_mixer != 0)                      /* set_volume: left = pan_graph[panpot] x vol, right = pan_graph[127 - panpot] x vol (0-16129) */
    {
        gain_l = pan_graph[driver->panpot & 0x7F] * (driver->main_volume & 0x7F);
        gain_r = pan_graph[(127 - driver->panpot) & 0x7F] * (driver->main_volume & 0x7F);
    }
    if(driver->primed == 0)
    {
        if(Fetch_Frame(driver, &driver->cur_l, &driver->cur_r) == 0)
        {
            return;
        }
        if(Fetch_Frame(driver, &driver->next_l, &driver->next_r) == 0)
        {
            driver->next_l = driver->cur_l;
            driver->next_r = driver->cur_r;
        }
        driver->phase = 0;
        driver->primed = 1;
    }
    for(itr = 0; itr < frame_count; itr++)
    {
        frac = (int64_t)(driver->phase >> 16);      /* 0..65535 */
        left = driver->cur_l + (int32_t)(((int64_t)(driver->next_l - driver->cur_l) * frac) >> 16);
        right = driver->cur_r + (int32_t)(((int64_t)(driver->next_r - driver->cur_r) * frac) >> 16);
        left = (int32_t)(((int64_t)left * gain_l) / 16129);
        right = (int32_t)(((int64_t)right * gain_r) / 16129);
        value = frames[2 * itr] + left;
        frames[2 * itr] = (int16_t)((value > 32767) ? 32767 : ((value < -32768) ? -32768 : value));
        value = frames[2 * itr + 1] + right;
        frames[2 * itr + 1] = (int16_t)((value > 32767) ? 32767 : ((value < -32768) ? -32768 : value));

        step = ((uint64_t)driver->source_rate << 32) / output_rate;
        driver->phase += step;
        while(driver->phase >= ((uint64_t)1 << 32))
        {
            driver->phase -= ((uint64_t)1 << 32);
            driver->cur_l = driver->next_l;
            driver->cur_r = driver->next_r;
            if(Fetch_Frame(driver, &driver->next_l, &driver->next_r) == 0)
            {
                if(driver->dac_status != DMASOUND_DAC_PLAYING)
                {
                    driver->primed = 0;             /* the voice is over: the last sample has gone out */
                    return;
                }
                driver->next_l = driver->cur_l;
                driver->next_r = driver->cur_r;
            }
        }
    }
}
