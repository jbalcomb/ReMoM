/*
    YAMAHA.INC v1.02 -- IBM Audio Interface Library XMIDI interpreter for Ad Lib, etc., including YMF262 (aka OPL3) 2-and-4-operator FM
    support (John Miles, Miles Design, Inc.), ported to C; each function names the .INC procedure it ports.
    ext/ail214/YAMAHA.INC is the reference (gitignored; main checkout).

    Ported paths: YMF262 (the SBPRO2 build: LEFT_MASK/RIGHT_MASK of SBPRO2), mono YM3812 (SBSTD / ADLIBSTD) and STEREO_3812 (SBPRO1, PAS:
    two OPL2s, every register written to both except the operator levels, which stereo_register writes per chip from the pan_graph
    levels; driver->synth == XMIDI_SYNTH_YM3812_STEREO).  Not ported: PASOPL, ADLIBG, detect_device (and the SB Pro mixer / PAS reset
    it does), and TVFX (OSI_ALE is FALSE in the release, so TVFX was never assembled).
*/
#include "XMIDI_Internal.h"

#include <string.h>

/* configuration equates */
#define VEL_SENS                1                   /* velocity sensitivity disabled if 0 */
#define VEL_TRUE                0                   /* full velocity sensitivity range if 1 */
#define DEF_PITCH_RANGE         12                  /* default pitch wheel range (semitones) */
#define DEF_AV_DEPTH            0xC0                /* default AM/Vibrato depth */
#define R_PAN_THRESH            27                  /* force right channel if pan <= n */
#define L_PAN_THRESH            100                 /* force left channel if pan >= n */
#define LEFT_MASK               0xDF                /* (SBPRO2) */
#define RIGHT_MASK              0xEF

/* S_status[] phase equates */
#define FREE                    0
#define KEYON                   1
#define KEYOFF                  2
/* S_type[] equates */
#define BNK_INST                0
#define TV_INST                 1
#define TV_EFFECT               2
#define OPL3_INST               3
/* bit mask equates for S_update */
#define U_ALL_REGS              0xF9
#define U_AVEKM                 0x80
#define U_KSLTL                 0x40
#define U_ADSR                  0x20
#define U_WS                    0x10
#define U_FBC                   0x08
#define U_FREQ                  0x01

/* BNK / OPL3BNK STRUC offsets */
#define B_LENGTH                0
#define B_TRANSPOSE             2
#define B_MOD_AVEKM             3
#define B_MOD_KSLTL             4
#define B_MOD_AD                5
#define B_MOD_SR                6
#define B_MOD_WS                7
#define B_FB_C                  8
#define B_CAR_AVEKM             9
#define B_CAR_KSLTL             10
#define B_CAR_AD                11
#define B_CAR_SR                12
#define B_CAR_WS                13
#define SIZE_BNK                14
#define O_MOD_AVEKM             14
#define O_MOD_KSLTL             15
#define O_MOD_AD                16
#define O_MOD_SR                17
#define O_MOD_WS                18
#define O_FB_C                  19
#define O_CAR_AVEKM             20
#define O_CAR_KSLTL             21
#define O_CAR_AD                22
#define O_CAR_SR                23
#define O_CAR_WS                24
#define SIZE_OPL3BNK            25

static const uint16_t freq_table[192] =
{
    0x02b2, 0x02b4, 0x02b7, 0x02b9, 0x02bc, 0x02be, 0x02c1, 0x02c3, 0x02c6, 0x02c9,
    0x02cb, 0x02ce, 0x02d0, 0x02d3, 0x02d6, 0x02d8, 0x02db, 0x02dd, 0x02e0, 0x02e3,
    0x02e5, 0x02e8, 0x02eb, 0x02ed, 0x02f0, 0x02f3, 0x02f6, 0x02f8, 0x02fb, 0x02fe,
    0x0301, 0x0303, 0x0306, 0x0309, 0x030c, 0x030f, 0x0311, 0x0314, 0x0317, 0x031a,
    0x031d, 0x0320, 0x0323, 0x0326, 0x0329, 0x032b, 0x032e, 0x0331, 0x0334, 0x0337,
    0x033a, 0x033d, 0x0340, 0x0343, 0x0346, 0x0349, 0x034c, 0x034f, 0x0352, 0x0356,
    0x0359, 0x035c, 0x035f, 0x0362, 0x0365, 0x0368, 0x036b, 0x036f, 0x0372, 0x0375,
    0x0378, 0x037b, 0x037f, 0x0382, 0x0385, 0x0388, 0x038c, 0x038f, 0x0392, 0x0395,
    0x0399, 0x039c, 0x039f, 0x03a3, 0x03a6, 0x03a9, 0x03ad, 0x03b0, 0x03b4, 0x03b7,
    0x03bb, 0x03be, 0x03c1, 0x03c5, 0x03c8, 0x03cc, 0x03cf, 0x03d3, 0x03d7, 0x03da,
    0x03de, 0x03e1, 0x03e5, 0x03e8, 0x03ec, 0x03f0, 0x03f3, 0x03f7, 0x03fb, 0x03fe,
    0xfe01, 0xfe03, 0xfe05, 0xfe07, 0xfe08, 0xfe0a, 0xfe0c, 0xfe0e, 0xfe10, 0xfe12,
    0xfe14, 0xfe16, 0xfe18, 0xfe1a, 0xfe1c, 0xfe1e, 0xfe20, 0xfe21, 0xfe23, 0xfe25,
    0xfe27, 0xfe29, 0xfe2b, 0xfe2d, 0xfe2f, 0xfe31, 0xfe34, 0xfe36, 0xfe38, 0xfe3a,
    0xfe3c, 0xfe3e, 0xfe40, 0xfe42, 0xfe44, 0xfe46, 0xfe48, 0xfe4a, 0xfe4c, 0xfe4f,
    0xfe51, 0xfe53, 0xfe55, 0xfe57, 0xfe59, 0xfe5c, 0xfe5e, 0xfe60, 0xfe62, 0xfe64,
    0xfe67, 0xfe69, 0xfe6b, 0xfe6d, 0xfe6f, 0xfe72, 0xfe74, 0xfe76, 0xfe79, 0xfe7b,
    0xfe7d, 0xfe7f, 0xfe82, 0xfe84, 0xfe86, 0xfe89, 0xfe8b, 0xfe8d, 0xfe90, 0xfe92,
    0xfe95, 0xfe97, 0xfe99, 0xfe9c, 0xfe9e, 0xfea1, 0xfea3, 0xfea5, 0xfea8, 0xfeaa,
    0xfead, 0xfeaf
};

static const uint8_t note_octave[96] =
{
    0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,
    1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2,2,
    2,2,3,3,3,3,3,3,3,3,3,3,3,3,4,4,4,
    4,4,4,4,4,4,4,4,4,5,5,5,5,5,5,5,5,
    5,5,5,5,6,6,6,6,6,6,6,6,6,6,6,6,7,
    7,7,7,7,7,7,7,7,7,7,7
};

static const uint8_t note_halftone[96] =
{
    0,1,2,3,4,5,6,7,8,9,10,11,0,1,2,3,4,
    5,6,7,8,9,10,11,0,1,2,3,4,5,6,7,8,9,
    10,11,0,1,2,3,4,5,6,7,8,9,10,11,0,1,2,
    3,4,5,6,7,8,9,10,11,0,1,2,3,4,5,6,7,
    8,9,10,11,0,1,2,3,4,5,6,7,8,9,10,11,0,
    1,2,3,4,5,6,7,8,9,10,11
};

/* registers 01-F5 of the first (and the OPL3's second) array */
static const uint8_t array0_init[0xF5] =
{
    0x20,0,0,0x60,0,0,0,0,0,0,0,0,0,0,0,                                /* 01-0f */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* 10-1f */
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,                                    /* 20-2f */
    1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,                                    /* 30-3f */
    63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,                    /* 40-4f */
    63,63,63,63,63,63,0,0,0,0,0,0,0,0,0,0,                              /* 50-5f */
    255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,    /* 60-6f */
    255,255,255,255,255,255,0,0,0,0,0,0,0,0,0,0,                        /* 70-7f */
    15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,                    /* 80-8f */
    15,15,15,15,15,15,0,0,0,0,0,0,0,0,0,0,                              /* 90-9f */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* a0-af */
    0,0,0,0,0,0,0,0,0,0,0,0,0,DEF_AV_DEPTH,0,0,                         /* b0-bf */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* c0-cf */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* d0-df */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* e0-ef */
    0,0,0,0,0,0                                                         /* f0-f5 */
};

static const uint8_t array1_init[0xF5] =
{
    0,0,0,0,0x01,0,0,0,0,0,0,0,0,0,0,                                   /* 01-0f */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* 10-1f */
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,                                    /* 20-2f */
    1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,                                    /* 30-3f */
    63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,63,                    /* 40-4f */
    63,63,63,63,63,63,0,0,0,0,0,0,0,0,0,0,                              /* 50-5f */
    255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,    /* 60-6f */
    255,255,255,255,255,255,0,0,0,0,0,0,0,0,0,0,                        /* 70-7f */
    15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,                    /* 80-8f */
    15,15,15,15,15,15,0,0,0,0,0,0,0,0,0,0,                              /* 90-9f */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* a0-af */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* b0-bf */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* c0-cf */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* d0-df */
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,                                    /* e0-ef */
    0,0,0,0,0,0                                                         /* f0-f5 */
};

static const uint8_t vel_graph[16] = { 82, 85, 88, 91, 94, 97, 100, 103, 106, 109, 112, 115, 118, 121, 124, 127 };

/* IFDEF STEREO_3812 */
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

static const uint8_t op_0[18] = { 0, 1, 2, 6, 7, 8, 12, 13, 14, 18, 19, 20, 24, 25, 26, 30, 31, 32 };
static const uint8_t op_1[18] = { 3, 4, 5, 9, 10, 11, 15, 16, 17, 21, 22, 23, 27, 28, 29, 33, 34, 35 };
static const uint8_t op_index[36] = { 0, 1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 16, 17, 18, 19, 20, 21, 0, 1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 16, 17, 18, 19, 20, 21 };
static const uint8_t op_array[36] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const uint8_t voice_num[18] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 0, 1, 2, 3, 4, 5, 6, 7, 8 };
static const uint8_t voice_array[18] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
static const uint8_t op4_base[18] = { 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0 };
static const int8_t alt_voice[18] = { 3, 4, 5, 0, 1, 2, -1, -1, -1, 12, 13, 14, 9, 10, 11, -1, -1, -1 };
static const int8_t alt_op_0[18] = { 6, 7, 8, 0, 1, 2, -1, -1, -1, 24, 25, 26, 18, 19, 20, -1, -1, -1 };
static const int8_t alt_op_1[18] = { 9, 10, 11, 3, 4, 5, -1, -1, -1, 27, 28, 29, 21, 22, 23, -1, -1, -1 };
static const uint8_t conn_sel[18] = { 1, 2, 4, 1, 2, 4, 0, 0, 0, 8, 16, 32, 8, 16, 32, 0, 0, 0 };
static const uint8_t op4_voice[YAMAHA_NUM_4OP_VOICES] = { 0, 1, 2, 9, 10, 11 };
static const uint8_t carrier_01[4] = { 0x00, 0x01, 0x02, 0x01 };
static const uint8_t carrier_23[4] = { 0x02, 0x02, 0x02, 0x03 };

static void YAMAHA_Note_Off(struct s_XMIDI_DRIVER * driver, uint8_t chan, uint8_t note);


/* ------------------------------------------------------------------------------------------------------------------------------------
    I/O routines
------------------------------------------------------------------------------------------------------------------------------------ */

/* YAMAHA.INC update_reg: Write value CL to register BX (the OUT to the chip; 1xx = the YMF262's second array) */
static void YAMAHA_Update_Reg(struct s_XMIDI_DRIVER * driver, uint16_t bx, uint8_t cl)
{
    if(driver->write_register_fn != NULL)
    {
        driver->write_register_fn(driver->user, bx, cl);
    }
}

/* YAMAHA.INC write_register: Operator 0-35 */
static void YAMAHA_Write_Register(struct s_XMIDI_DRIVER * driver, uint8_t operator_cell, uint8_t base, uint8_t value)
{
    YAMAHA_Update_Reg(driver, (uint16_t)((op_array[operator_cell] << 8) | (uint8_t)(op_index[operator_cell] + base)), value);
}

/* YAMAHA.INC stereo_register: Access 3812 stereo registers -- Base + the operator's offset, RLValues' high byte to the left chip and its low
   byte to the right (IFDEF STEREO_3812) */
static void YAMAHA_Stereo_Register(struct s_XMIDI_DRIVER * driver, uint8_t part, uint8_t base, uint16_t rl_values)
{
    uint16_t bx = (uint8_t)(base + op_index[part]);

    YAMAHA_Update_Reg(driver, (uint16_t)(XMIDI_REGISTER_LEFT | bx), (uint8_t)(rl_values >> 8));     /* write left data */
    YAMAHA_Update_Reg(driver, (uint16_t)(XMIDI_REGISTER_RIGHT | bx), (uint8_t)rl_values);          /* write right data */
}

/* YAMAHA.INC send_byte: Voice 0-17 */
static void YAMAHA_Send_Byte(struct s_XMIDI_DRIVER * driver, uint8_t voice, uint8_t base, uint8_t data)
{
    YAMAHA_Update_Reg(driver, (uint16_t)((voice_array[voice] << 8) | (uint8_t)(voice_num[voice] + base)), data);
}

/* YAMAHA.INC reset_synth: Init regs & register map */
void YAMAHA_Reset_Synth(struct s_XMIDI_DRIVER * driver)
{
    uint16_t bx;

    if(driver->synth == XMIDI_SYNTH_YMF262)
    {
        YAMAHA_Update_Reg(driver, 0x105, 0x01);     /* set OPL3 NEW bit */
        YAMAHA_Update_Reg(driver, 0x104, 0x00);     /* init OPL3 to 18 2-op voices */
        driver->conn_shadow = 0;
    }
    for(bx = 0x01; bx <= 0xF5; bx++)
    {
        YAMAHA_Update_Reg(driver, bx, array0_init[bx - 1]);
    }
    if(driver->synth == XMIDI_SYNTH_YMF262)
    {
        for(bx = 0x101; bx <= 0x1F5; bx++)
        {
            YAMAHA_Update_Reg(driver, bx, array1_init[bx - 0x101]);
        }
    }
}

/* YAMAHA.INC shutdown_synth: Establish Ad Lib compatibility mode */
void YAMAHA_Shutdown_Synth(struct s_XMIDI_DRIVER * driver)
{
    if(driver->synth == XMIDI_SYNTH_YMF262)
    {
        YAMAHA_Update_Reg(driver, 0x105, 0x00);     /* clear OPL3 NEW bit */
    }
}


/* ------------------------------------------------------------------------------------------------------------------------------------
    Timbre cache management / related API calls
------------------------------------------------------------------------------------------------------------------------------------ */

/* YAMAHA.INC index_timbre: Get global timbre's local index (GNum = bank << 8 | num), -1 if not loaded */
static int16_t YAMAHA_Index_Timbre(struct s_XMIDI_DRIVER * driver, uint16_t gnum)
{
    int16_t si;

    for(si = 0; si < YAMAHA_MAX_TIMBS; si++)
    {
        if((driver->timb_attribs[si] & 0x80) == 0)
        {
            continue;                               /* (timbre unused) */
        }
        if(driver->timb_bank[si] == (uint8_t)(gnum >> 8) && driver->timb_num[si] == (uint8_t)gnum)
        {
            return si;
        }
    }
    return -1;                                      /* return -1 if timbre not loaded */
}

/* YAMAHA.INC get_cache_size */
uint16_t YAMAHA_Get_Cache_Size(struct s_XMIDI_DRIVER * driver)
{
    return YAMAHA_DEF_TC_SIZE;
}

/* YAMAHA.INC define_cache */
void YAMAHA_Define_Cache(struct s_XMIDI_DRIVER * driver, uint8_t * address, uint16_t size)
{
    driver->cache_base = address;
    driver->cache_size = size;
    driver->cache_end = 0;
}

/* YAMAHA.INC get_request: the first TIMB entry not in the local cache, as (bank << 8) | num, or 0xFFFF */
uint16_t YAMAHA_Get_Request(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    const struct s_XMIDI_STATE * state;
    const uint8_t * si;
    uint16_t di;
    uint16_t entry;

    if(sequence == -1)
    {
        return 0xFFFF;
    }
    state = driver->sequence_state[sequence / 4];
    if(state == NULL || state->timb == NULL)
    {
        return 0xFFFF;                              /* no requested timbres, exit */
    }
    si = state->timb;
    if(memcmp(si, "TIMB", 4) != 0)
    {
        return 0xFFFF;                              /* make sure TIMB chunk is present; if not, no requests are possible */
    }
    si += 8;
    di = (uint16_t)(si[0] | (si[1] << 8));          /* get TIMB.cnt */
    do
    {
        si += 2;
        entry = (uint16_t)(si[0] | (si[1] << 8));   /* AL=num, AH=bank */
        if(YAMAHA_Index_Timbre(driver, entry) == -1)
        {
            return entry;                           /* timbre not in local cache, request it */
        }
    } while(--di != 0);
    return 0xFFFF;                                  /* all requested timbres loaded, exit */
}

static void YAMAHA_Release_Voice(struct s_XMIDI_DRIVER * driver, int16_t slot);

/* YAMAHA.INC delete_LRU: Excise LRU timbre from cache, adjust links & references */
static void YAMAHA_Delete_LRU(struct s_XMIDI_DRIVER * driver)
{
    int16_t index = -1;
    uint32_t lowest = 0xFFFFFFFF;
    int16_t si;
    uint16_t toff;
    uint16_t tsize;
    int16_t di;

    for(si = 0; si < YAMAHA_MAX_TIMBS; si++)
    {
        if((driver->timb_attribs[si] & 0x80) == 0)
        {
            continue;                               /* (timbre not installed) */
        }
        if((driver->timb_attribs[si] & 0x40) != 0)
        {
            continue;                               /* (timbre protected) */
        }
        if(driver->timb_hist[si] > lowest)
        {
            continue;                               /* (timbre not least-recently-used) */
        }
        lowest = driver->timb_hist[si];             /* __log_LRU */
        index = si;
    }
    if(index == -1)
    {
        return;
    }

    toff = driver->timb_offsets[index];             /* SI = LRU timbre index */
    tsize = (uint16_t)(driver->cache_base[toff] | (driver->cache_base[toff + 1] << 8));
    memmove(driver->cache_base + toff, driver->cache_base + toff + tsize, (size_t)(driver->cache_end - (toff + tsize)));
    driver->timb_attribs[index] = 0x00;             /* clear attributes of deleted timbre */
    driver->cache_end -= tsize;                     /* adjust end-of-cache pointer */

    for(di = 0; di < XMIDI_NUM_CHANS; di++)         /* invalidate channel references to the deleted timbre */
    {
        if(driver->midi_timbre[di] != -1 && (uint8_t)driver->midi_timbre[di] == index)
        {
            driver->midi_timbre[di] = -1;
        }
    }
    for(di = 0; di < 128; di++)
    {
        if((uint8_t)driver->rbs_timbres[di] == index)
        {
            driver->rbs_timbres[di] = -1;
        }
    }
    for(di = 0; di < YAMAHA_MAX_TIMBS; di++)        /* adjust offset pointers for all timbres after the deleted timbre */
    {
        if((driver->timb_attribs[di] & 0x80) == 0)
        {
            continue;
        }
        if(driver->timb_offsets[di] <= toff)
        {
            continue;
        }
        driver->timb_offsets[di] -= tsize;
    }
    for(si = 0; si < driver->num_slots; si++)       /* adjust pointers to any active timbres */
    {
        if(driver->s_status[si] == FREE)
        {
            continue;
        }
        if(driver->s_timbre_off[si] < toff)
        {
            continue;
        }
        if(driver->s_timbre_off[si] == toff)
        {
            YAMAHA_Release_Voice(driver, si);
            driver->s_status[si] = FREE;
            continue;
        }
        driver->s_timbre_off[si] -= tsize;          /* __move_down */
    }
}

/* YAMAHA.INC install_timbre */
void YAMAHA_Install_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num, const uint8_t * address)
{
    int16_t index;
    int16_t di;
    uint16_t size;
    uint16_t bx;

    index = YAMAHA_Index_Timbre(driver, (uint16_t)((bank << 8) | num));
    if(index == -1)                                 /* if timbre already resident, index it */
    {
        if(address == NULL)
        {
            return;
        }
        for(;;)                                     /* __get_space: find first available timbre slot */
        {
            for(di = 0; di < YAMAHA_MAX_TIMBS; di++)
            {
                if((driver->timb_attribs[di] & 0x80) == 0)
                {
                    break;
                }
            }
            if(di < YAMAHA_MAX_TIMBS)               /* found it.... */
            {
                size = (uint16_t)(address[0] | (address[1] << 8));  /* get new timbre size */
                if((uint32_t)size + driver->cache_end <= driver->cache_size)
                {
                    break;                          /* enough free space in local cache? yes, install it */
                }
            }
            YAMAHA_Delete_LRU(driver);              /* __kill_LRU: get rid of old timbres until the new timbre can be installed */
        }
        bx = driver->cache_end;                     /* __install */
        driver->cache_end = (uint16_t)(bx + size);
        index = di;                                 /* save index of new timbre */
        driver->timb_num[di] = num;                 /* record global # in slot */
        driver->timb_bank[di] = bank;
        driver->timb_attribs[di] = 0x80;            /* mark timbre "in use/unprotected" */
        driver->timb_hist[di] = driver->note_event; /* update timbre's timestamp */
        driver->note_event++;
        driver->timb_offsets[di] = bx;
        memcpy(driver->cache_base + bx, address, size);
    }

    for(di = 0; di < XMIDI_NUM_CHANS; di++)         /* __set_patch: for all channels... */
    {
        if((uint8_t)driver->midi_program[di] == num && driver->midi_bank[di] == bank)  /* if timbre was requested in channel, update channel's timbre index */
        {
            driver->midi_timbre[di] = (int8_t)index;
        }
    }
}


/* ------------------------------------------------------------------------------------------------------------------------------------
    MIDI synthesizer emulation
------------------------------------------------------------------------------------------------------------------------------------ */

/* YAMAHA.INC init_synth */
void YAMAHA_Init_Synth(struct s_XMIDI_DRIVER * driver)
{
    int16_t di;

    driver->note_event = 0;
    for(di = 0; di < YAMAHA_MAX_TIMBS; di++)
    {
        driver->timb_attribs[di] = 0x00;
    }
    for(di = 0; di < XMIDI_NUM_CHANS; di++)
    {
        driver->midi_timbre[di] = -1;
        driver->midi_voices[di] = 0;
        driver->midi_program[di] = -1;
        driver->midi_bank[di] = 0;
    }
    for(di = 0; di < driver->num_slots; di++)
    {
        driver->s_status[di] = FREE;
    }
    for(di = 0; di < driver->num_voices; di++)
    {
        driver->v_channel[di] = -1;
    }
    memset(driver->rbs_timbres, 0xFF, sizeof(driver->rbs_timbres));
    driver->rover_2op = -1;
    driver->rover_4op = -1;
}

static void YAMAHA_Update_Voice(struct s_XMIDI_DRIVER * driver, int16_t slot);
static void YAMAHA_Update_Priority(struct s_XMIDI_DRIVER * driver);

/* YAMAHA.INC assign_voice: Allocate hardware voice to slot */
static void YAMAHA_Assign_Voice(struct s_XMIDI_DRIVER * driver, int16_t slot)
{
    int16_t dx;
    int16_t bx;
    int16_t di;
    uint8_t channel = driver->s_channel[slot];

    if(driver->synth == XMIDI_SYNTH_YMF262 && driver->s_type[slot] == OPL3_INST)
    {
        dx = -1;                                    /* __OPL3: assigning 4-op voice... */
        di = driver->rover_4op;
        for(;;)                                     /* try to find unassigned eligible pair */
        {
            dx++;
            if(dx == YAMAHA_NUM_4OP_VOICES)
            {
                YAMAHA_Update_Priority(driver);     /* __seize_voice: assign voice based on priority search */
                return;
            }
            di++;
            if(di == YAMAHA_NUM_4OP_VOICES)
            {
                di = 0;
            }
            driver->rover_4op = di;
            bx = op4_voice[di];
            if(driver->v_channel[bx] == -1 && driver->v_channel[bx + 3] == -1)
            {
                break;
            }
        }
        driver->s_voice[slot] = (int8_t)bx;
        driver->midi_voices[channel]++;
        driver->v_channel[bx] = (int8_t)channel;
        driver->v_channel[bx + 3] = (int8_t)channel;
    }
    else
    {
        dx = -1;                                    /* try to find an unassigned voice */
        bx = driver->rover_2op;
        for(;;)
        {
            dx++;
            if(dx == driver->num_voices)
            {
                YAMAHA_Update_Priority(driver);     /* __seize_voice: (# of active slots > # of voices) */
                return;
            }
            bx++;
            if(bx == driver->num_voices)            /* CIRC_ASSIGN */
            {
                bx = 0;
            }
            driver->rover_2op = bx;
            if(driver->v_channel[bx] == -1)
            {
                break;
            }
        }
        driver->s_voice[slot] = (int8_t)bx;         /* found free voice, assign it to slot */
        driver->midi_voices[channel]++;
        driver->v_channel[bx] = (int8_t)channel;
    }
    driver->s_update[slot] = U_ALL_REGS;            /* __update */
    YAMAHA_Update_Voice(driver, slot);              /* update the hardware */
}

/* YAMAHA.INC release_voice: Release slot's voice */
static void YAMAHA_Release_Voice(struct s_XMIDI_DRIVER * driver, int16_t slot)
{
    int16_t bx;

    if(driver->s_voice[slot] == -1)
    {
        return;
    }
    driver->s_block[slot] &= 0xDF;
    driver->s_update[slot] |= U_FREQ;               /* force KON = 0... */
    YAMAHA_Update_Voice(driver, slot);              /* ...silence any note... */
    driver->midi_voices[driver->s_channel[slot]]--; /* ...and deallocate the voice */
    bx = (uint8_t)driver->s_voice[slot];
    if(driver->s_type[slot] == OPL3_INST)
    {
        driver->v_channel[bx + 3] = -1;             /* free both "halves" of 4-op OPL3 voice */
    }
    driver->v_channel[bx] = -1;                     /* __free_chan */
    driver->s_voice[slot] = -1;
    if(driver->s_type[slot] == OPL3_INST || driver->s_type[slot] == BNK_INST)
    {
        driver->s_status[slot] = FREE;              /* __release: release any .BNK slots deallocated... otherwise, slot remains active */
    }
}

/* the asm's "cmp al,1 / sbb al,-1": round a nonzero (x*2)/256 up by one */
static uint8_t YAMAHA_Round_Up(uint8_t al)
{
    return (uint8_t)((al < 1) ? al : al + 1);
}

/* YAMAHA.INC update_voice: Update hardware regs for slot (update only requested parameters for speed) */
static void YAMAHA_Update_Voice(struct s_XMIDI_DRIVER * driver, int16_t slot)
{
    uint8_t voice;
    uint8_t voice0;
    uint8_t voice1;
    uint8_t vol = 0;
    uint8_t lvol = 0;                               /* IFDEF STEREO_3812 */
    uint8_t rvol = 0;
    uint8_t bh = 0;
    uint16_t f_num;
    int16_t array;
    uint8_t update_save = 0;
    uint8_t scale_flags;
    uint16_t m0_val;
    uint16_t m1_val;
    uint8_t avekm_0;
    uint8_t avekm_1;
    uint16_t v0_val;
    uint16_t v1_val;
    uint8_t ksltl_0;
    uint8_t ksltl_1;
    uint8_t ad_0;
    uint8_t ad_1;
    uint8_t sr_0;
    uint8_t sr_1;
    uint16_t ws_val;
    uint16_t fb_val;
    uint8_t fbc;
    uint8_t channel;
    uint8_t al;
    uint8_t cl;
    uint8_t dl;
    uint8_t bl;
    uint16_t ax;
    int16_t pitch;
    int16_t note;
    int16_t true_note;
    int16_t index;
    int8_t block;

    if(driver->s_voice[slot] == -1)
    {
        return;                                     /* no hardware voice assigned, exit */
    }
    channel = driver->s_channel[slot] & 0x0F;       /* DI = MIDI channel */

    if((driver->s_update[slot] & U_KSLTL) != 0)     /* skip level calculations if not needed */
    {
        ax = (uint16_t)(driver->midi_vol[channel] * driver->midi_express[channel]);
        al = YAMAHA_Round_Up((uint8_t)((uint16_t)(ax << 1) >> 8));     /* (AX*2)/256 = AX/128 ~= AX/127 (error = 1/127 units; round up if !0) */
        ax = (uint16_t)(al * driver->s_velocity[slot]);
        al = YAMAHA_Round_Up((uint8_t)((uint16_t)(ax << 1) >> 8));
        vol = al;                                   /* AX=composite (vol+expression) volume */
        if(driver->synth == XMIDI_SYNTH_YM3812_STEREO)  /* IFDEF STEREO_3812: interpret panpot for stereo cards */
        {
            ax = (uint16_t)(pan_graph[driver->midi_pan[channel] & 0x7F] * vol);    /* calculate left-channel volume */
            lvol = YAMAHA_Round_Up((uint8_t)((uint16_t)(ax << 1) >> 8));           /* (AX*2)/256 = AX/128 ~= AX/127 */
            ax = (uint16_t)(pan_graph[(uint8_t)(127 - (driver->midi_pan[channel] & 0x7F))] * vol);  /* calculate right-channel volume */
            rvol = YAMAHA_Round_Up((uint8_t)((uint16_t)(ax << 1) >> 8));
        }
    }

    array = (driver->s_type[slot] == OPL3_INST) ? 1 : 0;    /* __chk_type: write 2nd array first if OPL3 4-op */

    if(driver->synth == XMIDI_SYNTH_YMF262)         /* update OPL3 CONN SEL register */
    {
        voice = (uint8_t)driver->s_voice[slot];
        cl = driver->conn_shadow;
        dl = conn_sel[voice];
        if(array != 0)
        {
            cl |= dl;                               /* turning on 4-op voice... */
            if(cl != driver->conn_shadow)           /* CS changed (replacing 2 2-op voices?) */
            {
                driver->conn_shadow = cl;           /* else enable 4-op connection select */
                YAMAHA_Update_Reg(driver, 0x104, cl);
            }
        }
        else
        {
            cl &= (uint8_t)~dl;                     /* __2_op: turning on 2-op voice... */
            if(cl != driver->conn_shadow)           /* CS changed (replacing 1 4-op voice?) */
            {
                driver->conn_shadow = cl;           /* else disable 4-op connection select */
                YAMAHA_Update_Reg(driver, 0x104, cl);
                YAMAHA_Write_Register(driver, (uint8_t)alt_op_0[voice], 0x80, 0x0F);   /* mute "other half" of old 4-op voice: set modulator release = immed */
                YAMAHA_Write_Register(driver, (uint8_t)alt_op_1[voice], 0x80, 0x0F);   /* set carrier release = immed */
                YAMAHA_Send_Byte(driver, (uint8_t)alt_voice[voice], 0xB0, 0);          /* set KON = 0 to force note off */
            }
        }
    }

    for(;;)                                         /* __do_arrays */
    {
        if(array != 0)                              /* the 2nd operator pair, at voice + 3 */
        {
            voice = (uint8_t)(driver->s_voice[slot] + 3);
            voice0 = op_0[voice];                   /* "modulator" operator cell (2nd pair) */
            voice1 = op_1[voice];                   /* "carrier" operator cell (2nd pair) */
            m0_val = driver->s_m2_val[slot];        /* set op0 and op1 parms for 2nd pair... */
            m1_val = driver->s_m3_val[slot];
            avekm_0 = driver->s_avekm_2[slot];
            avekm_1 = driver->s_avekm_3[slot];
            v0_val = driver->s_v2_val[slot];
            v1_val = driver->s_v3_val[slot];
            ksltl_0 = driver->s_ksltl_2[slot];
            ksltl_1 = driver->s_ksltl_3[slot];
            ad_0 = driver->s_ad_2[slot];
            ad_1 = driver->s_ad_3[slot];
            sr_0 = driver->s_sr_2[slot];
            sr_1 = driver->s_sr_3[slot];
            fb_val = 0;
            ws_val = driver->s_ws_val_2[slot];
            fbc = (uint8_t)(driver->s_fbc[slot] >> 1);
            scale_flags = driver->s_scale_23[slot];
            update_save = driver->s_update[slot];   /* save update flags for 2nd op pair */
        }
        else                                        /* __array_0 */
        {
            voice = (uint8_t)driver->s_voice[slot]; /* voice # */
            voice0 = op_0[voice];                   /* "modulator" operator cell */
            voice1 = op_1[voice];                   /* "carrier" operator cell */
            m0_val = driver->s_m0_val[slot];
            m1_val = driver->s_m1_val[slot];
            avekm_0 = driver->s_avekm_0[slot];
            avekm_1 = driver->s_avekm_1[slot];
            v0_val = driver->s_v0_val[slot];
            v1_val = driver->s_v1_val[slot];
            ksltl_0 = driver->s_ksltl_0[slot];
            ksltl_1 = driver->s_ksltl_1[slot];
            ad_0 = driver->s_ad_0[slot];
            ad_1 = driver->s_ad_1[slot];
            sr_0 = driver->s_sr_0[slot];
            sr_1 = driver->s_sr_1[slot];
            fb_val = driver->s_fb_val[slot];
            ws_val = driver->s_ws_val[slot];
            fbc = driver->s_fbc[slot];
            scale_flags = driver->s_scale_01[slot];
        }

        /* __do_array */
        if((driver->s_update[slot] & U_AVEKM) != 0)     /* __AVEKM */
        {
            uint8_t vibrato = (driver->midi_mod[channel] >= 64) ? 0x40 : 0x00;    /* set bit 6 (Vibrato) if MIDI Modulation controller >= 64 */
            YAMAHA_Write_Register(driver, voice0, 0x20, (uint8_t)(((m0_val >> 4) >> 8) | vibrato | avekm_0));  /* multiplier 0 / 4096, AM bit, EG/KSR/VIB bits */
            YAMAHA_Write_Register(driver, voice1, 0x20, (uint8_t)(((m1_val >> 4) >> 8) | vibrato | avekm_1));
            driver->s_update[slot] &= (uint8_t)~U_AVEKM;
        }
        if((driver->s_update[slot] & U_KSLTL) != 0 && driver->synth == XMIDI_SYNTH_YM3812_STEREO)  /* __KSLTL, IFDEF STEREO_3812 */
        {
            bh = (uint8_t)((v0_val >> 2) >> 8);     /* get modulator volume level: divide by 1024 (BL=BH=0-63) */
            bl = bh;
            if((scale_flags & 0x01) != 0)           /* additive operator? */
            {
                bh = (uint8_t)((uint16_t)(bh * lvol) / 127);   /* else scale by composite volume factor */
                bl = (uint8_t)((uint16_t)(bl * rvol) / 127);
            }
            bh = (uint8_t)((~bh & 0x3F) | ksltl_0); /* __mod_vol: BL=right vol, BH=left vol; convert volume to attenuation, merge with KSL bits */
            bl = (uint8_t)((~bl & 0x3F) | ksltl_0);
            YAMAHA_Stereo_Register(driver, voice0, 0x40, (uint16_t)((bh << 8) | bl));
            bh = (uint8_t)((v1_val >> 2) >> 8);     /* get carrier volume level */
            bl = bh;
            if((scale_flags & 0x02) != 0)
            {
                bh = (uint8_t)((uint16_t)(bh * lvol) / 127);
                bl = (uint8_t)((uint16_t)(bl * rvol) / 127);
            }
            bh = (uint8_t)((~bh & 0x3F) | ksltl_1); /* __car_vol */
            bl = (uint8_t)((~bl & 0x3F) | ksltl_1);
            YAMAHA_Stereo_Register(driver, voice1, 0x40, (uint16_t)((bh << 8) | bl));
            driver->s_update[slot] &= (uint8_t)~U_KSLTL;
        }
        if((driver->s_update[slot] & U_KSLTL) != 0)     /* __KSLTL */
        {
            bl = (uint8_t)((v0_val >> 2) >> 8);     /* get modulator volume level: divide by 1024 (BL=BH=0-63) */
            if((scale_flags & 0x01) != 0)           /* additive operator? */
            {
                bl = (uint8_t)((uint16_t)(bl * vol) / 127); /* else scale by composite volume factor */
            }
            bl = (uint8_t)((~bl & 0x3F) | ksltl_0); /* convert volume to attenuation, merge with KSL bits */
            YAMAHA_Write_Register(driver, voice0, 0x40, bl);
            bl = (uint8_t)((v1_val >> 2) >> 8);     /* get carrier volume level */
            if((scale_flags & 0x02) != 0)
            {
                bl = (uint8_t)((uint16_t)(bl * vol) / 127);
            }
            bl = (uint8_t)((~bl & 0x3F) | ksltl_1);
            YAMAHA_Write_Register(driver, voice1, 0x40, bl);
            driver->s_update[slot] &= (uint8_t)~U_KSLTL;
        }
        if((driver->s_update[slot] & U_ADSR) != 0)      /* __ADSR */
        {
            YAMAHA_Write_Register(driver, voice0, 0x60, ad_0);
            YAMAHA_Write_Register(driver, voice1, 0x60, ad_1);
            YAMAHA_Write_Register(driver, voice0, 0x80, sr_0);
            YAMAHA_Write_Register(driver, voice1, 0x80, sr_1);
            driver->s_update[slot] &= (uint8_t)~U_ADSR;
        }
        if((driver->s_update[slot] & U_WS) != 0)        /* __WS */
        {
            YAMAHA_Write_Register(driver, voice1, 0xE0, (uint8_t)ws_val);
            YAMAHA_Write_Register(driver, voice0, 0xE0, (uint8_t)(ws_val >> 8));
            driver->s_update[slot] &= (uint8_t)~U_WS;
        }
        if((driver->s_update[slot] & U_FBC) != 0)       /* __FBC */
        {
            al = (uint8_t)((((fb_val >> 4) >> 8) & 0x0E) | (fbc & 0x01));  /* get feedback: divide by 4096, merge bits 1-3 with C bit */
            if(driver->synth == XMIDI_SYNTH_YMF262)
            {
                al |= 0x30;                         /* assume center channel */
                if(driver->midi_pan[channel] <= R_PAN_THRESH)
                {
                    al &= RIGHT_MASK;               /* __right: <= right threshold, mute left channel */
                }
                else if(driver->midi_pan[channel] >= L_PAN_THRESH)
                {
                    al &= LEFT_MASK;                /* >= left threshold, mute right channel */
                }
            }
            YAMAHA_Send_Byte(driver, voice, 0xC0, al);  /* __write_FBC */
            driver->s_update[slot] &= (uint8_t)~U_FBC;
        }
        if((driver->s_update[slot] & U_FREQ) != 0)      /* __FREQ: (update FREQ's KeyOn bit last) */
        {
            if(array != 1)                          /* (OPL3 freq not used in 2nd array) */
            {
                if((driver->s_block[slot] & 0x20) == 0) /* __MIDI_freq: KON bit = 0 */
                {
                    YAMAHA_Send_Byte(driver, voice, 0xB0, (uint8_t)(driver->s_kbf_shadow[slot] & 0xDF));   /* set KON = 0: turn the note off immediately */
                }
                else                                /* __key_on */
                {
                    pitch = (int16_t)((driver->midi_pitch_h[channel] << 7) | driver->midi_pitch_l[channel]);   /* get signed pitch bend value */
                    pitch = (int16_t)(pitch - 0x2000);
                    pitch = (int16_t)(pitch >> 5);  /* divide by 0x20, preserving sign (range now +0x100 to -0x100) */
                    pitch = (int16_t)(pitch * DEF_PITCH_RANGE); /* normally 12 (+0xc00 to -0xc00) */
                    note = (int16_t)(driver->s_note[slot] + driver->s_transpose[slot]);    /* get key # 12-108, transpose it */
                    note = (int16_t)(note - 24);    /* normalize to 0-95 */
                    do
                    {
                        note = (int16_t)(note + 12);    /* __norm_1 */
                    } while(note < 0);
                    note = (int16_t)(note + 12);
                    do
                    {
                        note = (int16_t)(note - 12);    /* __norm_2 */
                    } while(note > 95);
                    ax = (uint16_t)((uint16_t)pitch + (uint16_t)((uint8_t)note << 8));    /* add computed note offset ("add ah,bl") */
                    ax = (uint16_t)(ax + 8);        /* add 1/32 to round to 1/16 */
                    true_note = (int16_t)((int16_t)ax >> 4);    /* derive true note # (expressed in 1/16 halftones) */
                    true_note = (int16_t)(true_note - (12 * 16));
                    do
                    {
                        true_note = (int16_t)(true_note + (12 * 16));   /* __norm_3 */
                    } while(true_note < 0);
                    true_note = (int16_t)(true_note + (12 * 16));
                    do
                    {
                        true_note = (int16_t)(true_note - (12 * 16));   /* __norm_4 */
                    } while(true_note > (96 * 16) - 1);
                    index = (int16_t)((uint16_t)true_note >> 4);    /* divide by 16 to get physical note #: DX = halftone/octave index */
                    f_num = freq_table[note_halftone[index] * 16 + (true_note & 0x0F)];    /* derive table row and index */
                    block = (int8_t)(note_octave[index] - 1);
                    if((int16_t)f_num < 0)
                    {
                        block++;
                    }
                    if(block < 0)                   /* __bump_block */
                    {
                        block++;
                        f_num = (uint16_t)((int16_t)f_num >> 1);
                    }
                    f_num = (uint16_t)((f_num & 0x03FF) | ((uint16_t)((uint8_t)block << 2) << 8));    /* __set_M_freq: merge F-NUM(H) with block # */

                    YAMAHA_Send_Byte(driver, voice, 0xA0, (uint8_t)f_num);  /* __set_freq: set F-NUMBER(L) */
                    al = (uint8_t)((f_num >> 8) | driver->s_block[slot]);  /* get F-NUMBER(H), merge with KON/BLOCK bits */
                    driver->s_kbf_shadow[slot] = al;    /* track value for quick Note Off later */
                    YAMAHA_Send_Byte(driver, voice, 0xB0, al);
                }
            }
            driver->s_update[slot] &= (uint8_t)~U_FREQ; /* __end_freq */
        }

        /* __FREQ_done */
        if(array == 0)
        {
            return;
        }
        array = 0;
        driver->s_update[slot] = update_save;
    }
}

/* YAMAHA.INC update_priority: Maintain synthesizer voice priority */
static void YAMAHA_Update_Priority(struct s_XMIDI_DRIVER * driver)
{
    int16_t slot_cnt = 0;                           /* zero active slot count */
    int16_t low_p = -1;
    int16_t high_p = -1;
    int16_t low_4_p = -1;                           /* LOCALs: uninitialized in the asm; -1 here, and reported if read so */
    int16_t si;
    int16_t di;
    uint16_t ax;
    uint16_t dx;
    uint16_t cx;
    uint16_t priority;
    uint8_t channel;
    uint8_t bl;
    int8_t alt;

    for(si = 0; si < driver->num_slots; si++)       /* build adjusted priority table and reallocate voices if necessary */
    {
        if(driver->s_status[si] == FREE)
        {
            continue;
        }
        slot_cnt++;                                 /* slot active, bump count */
        channel = driver->s_channel[si] & 0x0F;     /* DI = slot's MIDI channel */
        ax = ((int8_t)driver->midi_vprot[channel] >= 64) ? 0xFFFF : driver->s_p_val[si];   /* priority = max if voice protection on */
        cx = driver->midi_voices[channel];          /* AX = slot's base priority */
        ax = (ax < cx) ? 0 : (uint16_t)(ax - cx);   /* priority -= # of voices in channel */
        driver->s_v_priority[si] = ax;
    }

    for(;;)                                         /* __sort_p_list */
    {
        ax = 0;                                     /* set AX = unvoiced highest priority */
        dx = 0xFFFF;                                /* set DX = voiced lowest priority */
        cx = 0xFFFF;                                /* set CX = voiced 4-op lowest priority */
        for(si = 0; si < driver->num_slots; si++)
        {
            if(driver->s_status[si] == FREE)
            {
                continue;
            }
            priority = driver->s_v_priority[si];
            if(driver->s_voice[si] == -1)
            {
                if(priority < ax)
                {
                    continue;
                }
                ax = priority;
                high_p = si;                        /* highest-priority unvoiced slot */
                continue;
            }
            bl = (uint8_t)driver->s_voice[si];
            if(op4_base[bl] != 0 && priority <= cx) /* __chk_low_4 */
            {
                cx = priority;
                low_4_p = si;                       /* lowest-priority voiced 4-op slot */
            }
            if(priority <= dx)                      /* __chk_low */
            {
                dx = priority;
                low_p = si;                         /* lowest-priority voiced slot */
            }
        }

        /* __reassign */
        if(ax < dx)
        {
            return;                                 /* highest unvoiced < lowest voiced? yes, we're done */
        }
        if(ax == 0)
        {
            return;                                 /* if highest unvoiced priority = 0 (or none), bail out */
        }
        si = low_p;                                 /* else steal voice from compatible slot */
        if(driver->synth == XMIDI_SYNTH_YMF262 && driver->s_type[high_p] == OPL3_INST) /* is new voice a 4-op voice? */
        {
            si = low_4_p;                           /* yes, must rob from 4-op slot */
            if(si == -1)
            {
                XMIDI_Diagnostic(driver, "YAMAHA_Update_Priority: a 4-op slot must rob a 4-op voice but none is voiced; the asm reads an uninitialized local");
                return;
            }
            if(driver->s_type[si] != OPL3_INST)     /* 4-op seizes 4-op, continue */
            {
                /* 4-op seizes 2 2-op voices: find slot which owns 2nd half's 2-op voice (if any) and release it.
                   AIL quirk, kept: the asm indexes alt_voice[] with the SLOT number ("mov al,alt_voice[si]", SI = low_4_p), not with the
                   slot's voice */
                if(si < YAMAHA_MAX_VOICES)
                {
                    alt = alt_voice[si];
                }
                else
                {
                    alt = alt_op_0[si - YAMAHA_MAX_VOICES]; /* slots 18-19 read past alt_voice into alt_op_0, the table after it in the image */
                    XMIDI_Diagnostic(driver, "YAMAHA_Update_Priority: alt_voice[%d] read past the table, into alt_op_0[%d] = %d, as the asm does", si, si - YAMAHA_MAX_VOICES, alt);
                }
                for(di = 0; di < driver->num_slots; di++)   /* __kill_alt */
                {
                    if(driver->s_status[di] == FREE)
                    {
                        continue;
                    }
                    if(driver->s_voice[di] != alt)
                    {
                        continue;
                    }
                    YAMAHA_Release_Voice(driver, di);
                    break;
                }
            }
        }

        bl = (uint8_t)driver->s_voice[si];          /* __rob_voice */
        YAMAHA_Release_Voice(driver, si);
        si = high_p;
        driver->s_voice[si] = (int8_t)bl;
        channel = driver->s_channel[si];
        driver->midi_voices[channel]++;
        driver->v_channel[bl] = (int8_t)channel;
        if(driver->s_type[si] == OPL3_INST)
        {
            driver->v_channel[bl + 3] = (int8_t)channel;
        }
        driver->s_update[si] = U_ALL_REGS;          /* __do_update */
        YAMAHA_Update_Voice(driver, si);            /* update the hardware */
        slot_cnt--;
        if(slot_cnt == 0)
        {
            return;                                 /* keep sorting until priorities valid */
        }
    }
}

/* YAMAHA.INC BNK_phase: Set up BNK slot parameters */
static void YAMAHA_BNK_Phase(struct s_XMIDI_DRIVER * driver, int16_t slot)
{
    const uint8_t * di = driver->cache_base + driver->s_timbre_off[slot];

    driver->s_block[slot] = 0x20;                   /* set KON, clear BLOCK mask */
    driver->s_type[slot] = BNK_INST;
    driver->s_duration[slot] = -1;
    driver->s_p_val[slot] = 32767;                  /* BNK instrument priority = average */
    driver->s_fbc[slot] = di[B_FB_C] & 0x01;        /* copy feedback/connection values */
    driver->s_fb_val[slot] = (uint16_t)(di[B_FB_C] << 12);
    driver->s_ksltl_0[slot] = di[B_MOD_KSLTL] & 0xC0;   /* copy key scale/total level values */
    driver->s_v0_val[slot] = (uint16_t)((~di[B_MOD_KSLTL] & 0x3F) << 10);
    driver->s_ksltl_1[slot] = di[B_CAR_KSLTL] & 0xC0;
    driver->s_v1_val[slot] = (uint16_t)((~di[B_CAR_KSLTL] & 0x3F) << 10);
    driver->s_avekm_0[slot] = di[B_MOD_AVEKM] & 0xF0;   /* copy AM/Vib/EG/KSR/Multi bits */
    driver->s_m0_val[slot] = (uint16_t)(di[B_MOD_AVEKM] << 12);
    driver->s_avekm_1[slot] = di[B_CAR_AVEKM] & 0xF0;
    driver->s_m1_val[slot] = (uint16_t)(di[B_CAR_AVEKM] << 12);
    driver->s_ad_0[slot] = di[B_MOD_AD];            /* copy envelope parms */
    driver->s_sr_0[slot] = di[B_MOD_SR];
    driver->s_ad_1[slot] = di[B_CAR_AD];
    driver->s_sr_1[slot] = di[B_CAR_SR];
    driver->s_ws_val[slot] = (uint16_t)((di[B_MOD_WS] << 8) | di[B_CAR_WS]);    /* copy wave select values */
    driver->s_scale_01[slot] = (uint8_t)(driver->s_fbc[slot] | 0x02);  /* get C-bit (1=additive, 0=FM) (2-op carrier always scaled) */
    driver->s_update[slot] = U_ALL_REGS;            /* flag all registers "dirty" */
}

/* YAMAHA.INC OPL_phase: Set up 4-op slot parameters */
static void YAMAHA_OPL_Phase(struct s_XMIDI_DRIVER * driver, int16_t slot)
{
    const uint8_t * di;

    YAMAHA_BNK_Phase(driver, slot);
    di = driver->cache_base + driver->s_timbre_off[slot];
    driver->s_type[slot] = OPL3_INST;
    driver->s_fbc[slot] |= (uint8_t)((di[B_FB_C] & 0x80) >> 6);    /* move 2nd connection bit to S_FBC: bit 7 of the FIRST fb_c ([di].B_fb_c) */
    driver->s_scale_01[slot] = carrier_01[driver->s_fbc[slot]];    /* set scaling flags for additive operators, based on voice's algorithm (0-3) */
    driver->s_scale_23[slot] = carrier_23[driver->s_fbc[slot]];
    driver->s_ksltl_2[slot] = di[O_MOD_KSLTL] & 0xC0;   /* copy key scale/total level values */
    driver->s_v2_val[slot] = (uint16_t)((~di[O_MOD_KSLTL] & 0x3F) << 10);
    driver->s_ksltl_3[slot] = di[O_CAR_KSLTL] & 0xC0;
    driver->s_v3_val[slot] = (uint16_t)((~di[O_CAR_KSLTL] & 0x3F) << 10);
    driver->s_avekm_2[slot] = di[O_MOD_AVEKM] & 0xF0;   /* copy AM/Vib/EG/KSR/Multi bits */
    driver->s_m2_val[slot] = (uint16_t)(di[O_MOD_AVEKM] << 12);
    driver->s_avekm_3[slot] = di[O_CAR_AVEKM] & 0xF0;
    driver->s_m3_val[slot] = (uint16_t)(di[O_CAR_AVEKM] << 12);
    driver->s_ad_2[slot] = di[O_MOD_AD];            /* copy envelope parms */
    driver->s_sr_2[slot] = di[O_MOD_SR];
    driver->s_ad_3[slot] = di[O_CAR_AD];
    driver->s_sr_3[slot] = di[O_CAR_SR];
    driver->s_ws_val_2[slot] = (uint16_t)((di[O_MOD_WS] << 8) | di[O_CAR_WS]);  /* copy wave select values */
}

/* YAMAHA.INC note_off: Turn MIDI note off */
static void YAMAHA_Note_Off(struct s_XMIDI_DRIVER * driver, uint8_t chan, uint8_t note)
{
    int16_t si;

    for(si = 0; si < driver->num_slots; si++)       /* find all slots in which note is playing */
    {
        if(driver->s_status[si] != KEYON || driver->s_keynum[si] != note || driver->s_channel[si] != chan)
        {
            continue;
        }
        if((int8_t)driver->midi_sus[chan] >= 64)
        {
            driver->s_sustain[si] = 1;              /* __sustained */
            continue;
        }
        if(driver->s_type[si] == OPL3_INST || driver->s_type[si] == BNK_INST)
        {
            YAMAHA_Release_Voice(driver, si);       /* __release_it: release the slot's voice */
            driver->s_status[si] = FREE;
            continue;
        }
        driver->s_duration[si] = 1;                 /* __TV_note_off: set duration to last cycle */
    }
}

/* YAMAHA.INC note_on: Turn MIDI note on */
static void YAMAHA_Note_On(struct s_XMIDI_DRIVER * driver, uint8_t chan, uint8_t note, uint8_t velocity)
{
    int16_t bx;
    int16_t si;
    const uint8_t * di;
    uint16_t length;
    uint8_t transpose;

    bx = driver->midi_timbre[chan];                 /* get timbre used in channel */
    if(chan == 9)                                   /* channel under RBS control? */
    {
        bx = driver->rbs_timbres[note];             /* else see if RBS entry is valid for this note */
        if(bx == -1)                                /* it's not -- validate RBS entry first */
        {
            bx = YAMAHA_Index_Timbre(driver, (uint16_t)((127 << 8) | note));   /* bank 127 reserved for RBS timbres */
            driver->rbs_timbres[note] = (int8_t)bx;
        }
    }
    if(bx == -1)
    {
        return;                                     /* timbre not loaded, exit */
    }
    bx = (uint8_t)bx;
    di = driver->cache_base + driver->timb_offsets[bx];    /* else get address of timbre */
    driver->note_event++;                           /* update timbre cache LRU counters */
    driver->timb_hist[bx] = driver->note_event;

    for(si = 0; si < driver->num_slots; si++)       /* find a free virtual voice slot */
    {
        if(driver->s_status[si] == FREE)
        {
            break;
        }
    }
    if(si == driver->num_slots)
    {
        return;                                     /* exit if no virtual voice available */
    }

    driver->s_channel[si] = chan;                   /* __slot_found: establish MIDI channel */
    driver->s_keynum[si] = note;                    /* save MIDI key # */
    transpose = di[B_TRANSPOSE];                    /* establish MIDI note/transposition (for all channels except 10) */
    if(chan == 9)
    {
        driver->s_note[si] = transpose;
        driver->s_transpose[si] = 0;
    }
    else
    {
        driver->s_note[si] = note;
        driver->s_transpose[si] = (int8_t)transpose;
    }

#if VEL_SENS
#if !VEL_TRUE
    driver->s_velocity[si] = vel_graph[(uint8_t)(velocity >> 3)];  /* scale back velocity sensitivity to reduce perceived playback noise */
#else
    driver->s_velocity[si] = velocity;
#endif
#else
    driver->s_velocity[si] = 127;                   /* default velocity = 127 */
#endif

    driver->s_timbre_off[si] = (uint16_t)(di - driver->cache_base);    /* copy timbre address */
    driver->s_status[si] = KEYON;                   /* flag note "on" in slot */
    driver->s_sustain[si] = 0;                      /* init sustained flag */
    length = (uint16_t)(di[B_LENGTH] | (di[B_LENGTH + 1] << 8));   /* derive timbre type based on size */
    if(length == SIZE_OPL3BNK && driver->synth == XMIDI_SYNTH_YMF262)
    {
        YAMAHA_OPL_Phase(driver, si);
    }
    else if(length == SIZE_BNK)
    {
        YAMAHA_BNK_Phase(driver, si);               /* set up BNK timbre in slot */
    }
    else if(length == SIZE_OPL3BNK)
    {
        /* YM3812 build: "__OPL3BNK: IFDEF YMF262 call OPL_phase ENDIF / jmp __get_voice" -- the voice is assigned with no phase set up, so the
           slot plays with whatever its registers images last held */
        XMIDI_Diagnostic(driver, "YAMAHA_Note_On: an OPL3BNK timbre on the YM3812 driver; slot %d voiced with no phase set up, as the asm does", si);
    }
    else
    {
        XMIDI_Diagnostic(driver, "YAMAHA_Note_On: timbre length %u is neither BNK nor OPL3BNK (TVFX is not assembled); slot %d left KEYON with no voice, as AIL does", length, si);
        return;                                     /* __TVFX_timbre: jmp __exit */
    }
    driver->s_voice[si] = -1;                       /* __get_voice */
    YAMAHA_Assign_Voice(driver, si);                /* assign hardware voice to slot */
}

/* YAMAHA.INC release_sustain.  AIL quirk, kept: it passes S_note, not S_keynum, to note_off, which matches on S_keynum -- on channel 10
   (S_note = the timbre's note) a sustained percussion slot is not released.  The asm takes the channel from the caller's DI; both callers
   (send_MIDI_message's SUSTAIN and RESET_ALL_CTRLS) hold the channel there. */
static void YAMAHA_Release_Sustain(struct s_XMIDI_DRIVER * driver, uint8_t chan)
{
    int16_t si;

    for(si = 0; si < driver->num_slots; si++)
    {
        if(driver->s_status[si] == FREE || driver->s_channel[si] != chan || driver->s_sustain[si] == 0)
        {
            continue;
        }
        YAMAHA_Note_Off(driver, chan, driver->s_note[si]);
    }
}

/* YAMAHA.INC send_MIDI_message: Send MIDI Channel Voice message */
void YAMAHA_Send_MIDI_Message(struct s_XMIDI_DRIVER * driver, uint8_t stat, uint8_t d1, uint8_t d2)
{
    uint8_t di = stat & 0x0F;                       /* DI=channel */
    uint8_t status = stat & 0xF0;                   /* AX=status */
    uint8_t flags;
    uint8_t * shadow;
    int16_t si;
    int16_t bx;

    switch(status)
    {
        case 0x90:
        {
            if(di < YAMAHA_MIN_TRUE_CHAN - 1 || di > YAMAHA_MAX_REC_CHAN - 1)
            {
                return;
            }
            if(d2 == 0)
            {
                YAMAHA_Note_Off(driver, di, d1);    /* implicit Note Off if velocity==0 */
                return;
            }
            YAMAHA_Note_On(driver, di, d1, d2);
            return;
        } break;
        case 0x80:                                  /* __note_off */
        {
            YAMAHA_Note_Off(driver, di, d1);
            return;
        } break;
        case 0xE0:                                  /* __pitch */
        {
            driver->midi_pitch_l[di] = d1;
            driver->midi_pitch_h[di] = d2;
            flags = U_FREQ;
        } break;
        case 0xC0:                                  /* __program */
        {
            driver->midi_program[di] = (int8_t)d1;
            driver->midi_timbre[di] = (int8_t)YAMAHA_Index_Timbre(driver, (uint16_t)((driver->midi_bank[di] << 8) | d1));    /* record timbre # used by channel (-1 if timbre not in local cache) */
            return;
        } break;
        case 0xB0:                                  /* __ctrl_change */
        {
            switch(d1)
            {
                case PATCH_BANK_SEL:                /* __t_bank */
                {
                    driver->midi_bank[di] = d2;
                    return;
                } break;
                case VOICE_PROTECT:                 /* __vprot */
                {
                    driver->midi_vprot[di] = d2;
                    return;
                } break;
                case TIMBRE_PROTECT:
                {
                    bx = driver->midi_timbre[di];
                    if(bx == -1)
                    {
                        return;
                    }
                    bx = (uint8_t)bx;
                    driver->timb_attribs[bx] = (uint8_t)((driver->timb_attribs[bx] & 0xBF) | (((int8_t)d2 >= 64) ? 0x40 : 0x00));    /* __tprot */
                    return;
                } break;
                case MODULATION:                    /* __MIDI: Emulate MIDI controllers */
                {
                    flags = U_AVEKM;
                    shadow = driver->midi_mod;
                } break;
                case PART_VOLUME:
                {
                    flags = U_KSLTL;
                    shadow = driver->midi_vol;
                } break;
                case EXPRESSION:
                {
                    flags = U_KSLTL;
                    shadow = driver->midi_express;
                } break;
                case PANPOT:                        /* FBC registers control stereo on OPL3 */
                {
                    flags = (driver->synth == XMIDI_SYNTH_YMF262) ? U_FBC : U_KSLTL;
                    shadow = driver->midi_pan;
                } break;
                case SUSTAIN:                       /* __MIDI_sus: log sustain value */
                {
                    driver->midi_sus[di] = d2;
                    if((int8_t)d2 < 64)             /* releasing sustain controller? */
                    {
                        YAMAHA_Release_Sustain(driver, di);    /* yes, turn off any sustained notes */
                    }
                    return;
                } break;
                case RESET_ALL_CTRLS:               /* __MIDI_rac: emulate Roland LAPC-1 RAC message */
                {
                    driver->midi_sus[di] = 0;
                    YAMAHA_Release_Sustain(driver, di);
                    driver->midi_mod[di] = 0;
                    driver->midi_express[di] = 127;
                    driver->midi_pitch_l[di] = 0x00;
                    driver->midi_pitch_h[di] = 0x40;
                    flags = U_AVEKM | U_KSLTL | U_FREQ;
                    shadow = NULL;
                } break;
                case ALL_NOTES_OFF:                 /* __MIDI_ano: turn off all notes playing in channel (S_note: see release_sustain) */
                {
                    for(si = 0; si < driver->num_slots; si++)
                    {
                        if(driver->s_status[si] == KEYON && driver->s_channel[si] == di)
                        {
                            YAMAHA_Note_Off(driver, di, driver->s_note[si]);
                        }
                    }
                    return;
                } break;
                default:
                {
                    return;
                } break;
            }
            if(shadow != NULL)
            {
                shadow[di] = d2;                    /* __MIDI_set: save shadowed controller value */
            }
        } break;
        default:
        {
            return;
        } break;
    }

    for(si = 0; si < driver->num_slots; si++)       /* __flag_updates: mark appropriate voice parameters as "changed" */
    {
        if(driver->s_status[si] == FREE || driver->s_channel[si] != di)
        {
            continue;
        }
        driver->s_update[si] |= flags;
        YAMAHA_Update_Voice(driver, si);            /* update the hardware registers */
    }
}
