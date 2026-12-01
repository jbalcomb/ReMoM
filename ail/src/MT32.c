/*
    MT32.INC v1.01 of 12-Mar-92 -- IBM Audio Interface Library -- Roland MT-32-series MIDI interpreter (John Miles, Miles Design, Inc.),
    ported to C.  ext/ail214/MT32.INC is the source; each routine carries the name of its procedure.  Built with XMIDI.ASM as MT32MPU.ADV
    (AIL.MAK: /dMT32 /dMPU401), byte-identical to Master of Magic 1.31's SNDDRV.LBX Roland driver.

    MPU401.INC's send_byte is driver->send_byte_fn: the MIDI byte that went OUT to the MPU-401's data port.  Its handshake (wait for
    clear-to-send, read and drop any incoming byte) has no counterpart.  sysex_wait, which counted vertical retraces on the CRTC status
    port so the MT-32 could digest a System Exclusive message, is driver->sysex_wait_fn, or nothing when that is NULL.

    The asm's "pushf / cli" around each public procedure is the caller's lock (AIL_Synth.h).
*/
#include "XMIDI_Internal.h"

#include <string.h>

/* MT32.INC driver-specific configuration equates */
#define CLEAR_SYNTH             1                   /* TRUE to reset Roland on init/shutdown */
#define ADJUST_PART_RSV         1                   /* TRUE to set AIL partial reserve */

/* AIL.INC: System Exclusive XMIDI controllers (Roland DT1 format), Roland-exclusive and general XMIDI controllers */
#define START_MSB_1             32
#define FINAL_BYTE_1            36
#define RHYTHM_KEY_TIMB         58
#define PATCH_REVERB            59
#define PATCH_BENDER            60
#define REVERB_MODE             61
#define REVERB_TIME             62
#define REVERB_LEVEL            63
#define SEQ_INDEX               120

#define SYSEX_BLK_SIZE          ((FINAL_BYTE_1 - START_MSB_1) + 1)
#define SYSEX_RANGE_BEG         START_MSB_1
#define SYSEX_RANGE_END         (SYSEX_RANGE_BEG + (SYSEX_BLK_SIZE * MT32_SYSEX_Q_CNT) - 1)

/* Default setup values & constants */
static const uint8_t init_reverb[3] = { 0, 3, 2 };                      /* reverb mode = 0, time = 3, level = 2 */
static const uint8_t part_chans[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };     /* default (0-based) chans for each part */
static const uint8_t part_rsv[9] = { 3, 4, 3, 4, 3, 4, 3, 4, 4 };       /* # of reserved AIL partials/channel */


/* MPU401.INC send_byte */
static void Send_Byte(struct s_XMIDI_DRIVER * driver, uint8_t data_byte)
{
    if(driver->send_byte_fn != NULL)
    {
        driver->send_byte_fn(driver->user, data_byte);
    }
}

/* ------------------------------------------------------------------------------------------------------------------------------------
    MIDI interpreter and related procedures
------------------------------------------------------------------------------------------------------------------------------------ */

/* reset_synth */
void MT32_Reset_Synth(struct s_XMIDI_DRIVER * driver)
{
#if CLEAR_SYNTH
    MT32_Send_Sysex_Msg(driver, 0x7F, 0x00, 0x00, part_chans, 1, 12);  /* reset all internal parameters/patches */
#endif
    MT32_Send_Sysex_Msg(driver, 0x10, 0x00, 0x0D, part_chans, 9, 4);   /* init part/channel assignments */
}

/* init_synth */
void MT32_Init_Synth(struct s_XMIDI_DRIVER * driver)
{
    int16_t di;

#if ADJUST_PART_RSV
    MT32_Send_Sysex_Msg(driver, 0x10, 0x00, 0x04, part_rsv, 9, 4);     /* send adjusted partial reserve table to avoid dropout on high channel #s */
#endif
    MT32_Send_Sysex_Msg(driver, 0x10, 0x00, 0x01, init_reverb, 3, 4);

    for(di = 0; di < MT32_SYSEX_Q_CNT; di++)        /* __init_sysex */
    {
        driver->mt32.queue_ptrs[di] = 0;
    }
    driver->mt32.note_event = 0;
    for(di = 0; di < MT32_NUM_TIMBS; di++)          /* __init_tcache */
    {
        driver->mt32.timb_attribs[di] = 0x00;
    }
    for(di = 0; di < XMIDI_NUM_CHANS; di++)         /* __init_tchans */
    {
        driver->mt32.chan_timbs[di] = -1;
        driver->mt32.midi_program[di] = -1;
        driver->mt32.midi_bank[di] = 0;
    }
    for(di = 0; di < 128; di++)                     /* __init_patches */
    {
        driver->mt32.patch_bank[di] = 0;
    }
}

/* add_sysex_addr: Add value to 21-bit address; returns AL = LSB, AH = KSB, DL = MSB as *lsb, *ksb, *msb */
static void Add_Sysex_Addr(uint16_t addend, uint8_t msb_in, uint8_t ksb_in, uint8_t lsb_in, uint8_t * msb, uint8_t * ksb, uint8_t * lsb)
{
    uint16_t ax = (uint16_t)lsb_in;
    uint16_t bx = (uint16_t)ksb_in;
    uint16_t cx = (uint16_t)msb_in;

    ax = (uint16_t)(ax + addend);
    while(ax >= 0x80)                               /* __chk_l */
    {
        ax -= 0x80;
        bx++;
    }
    while(bx >= 0x80)                               /* __chk_k */
    {
        bx -= 0x80;
        cx++;
    }
    *lsb = (uint8_t)ax;                             /* __store_sum */
    *ksb = (uint8_t)bx;
    *msb = (uint8_t)cx;
}

/* send_MIDI_sysex: Send MIDI System Exclusive message (an XMIDI sequence's F0 / F7 event) */
void MT32_Send_MIDI_Sysex(struct s_XMIDI_DRIVER * driver, const uint8_t * src, uint8_t type, uint16_t len)
{
    uint16_t cx;

    if(type == 0xF0)                                /* F0 type? */
    {
        Send_Byte(driver, 0xF0);                    /* (no, don't send explicit F0) */
    }
    for(cx = 0; cx < len; cx++)                     /* __get_msg_len, __send_bytes */
    {
        Send_Byte(driver, src[cx]);
    }
}

/* sysex_wait: Delay after System Exclusive message transmissions -- wait n VBL periods (14 ms/period min) */
void MT32_Sysex_Wait(struct s_XMIDI_DRIVER * driver, uint16_t delay)
{
    if(delay == 0)
    {
        return;
    }
    if(driver->sysex_wait_fn != NULL)
    {
        driver->sysex_wait_fn(driver->user, delay);
    }
}

/* write_system: Write value to System area (Warning: No delay!) */
static void Write_System(struct s_XMIDI_DRIVER * driver, uint8_t index, uint8_t value)
{
    MT32_Send_Sysex_Msg(driver, 0x10, 0x00, index, &value, 1, 0);
}

/* write_rhythm_setup: Write value to Rhythm Setup area */
static void Write_Rhythm_Setup(struct s_XMIDI_DRIVER * driver, uint8_t keynum, uint16_t offset, uint8_t value)
{
    uint8_t msb;
    uint8_t ksb;
    uint8_t lsb;
    uint16_t ax;

    ax = (uint16_t)(((uint16_t)keynum - 24) << 2);
    ax = (uint16_t)(ax + offset);
    Add_Sysex_Addr(ax, 3, 1, 16, &msb, &ksb, &lsb);
    MT32_Send_Sysex_Msg(driver, msb, ksb, lsb, &value, 1, 4);
}

/* write_patch: Write byte or word to Patch area; value holds Size bytes, low byte first */
static void Write_Patch(struct s_XMIDI_DRIVER * driver, uint8_t patch, uint16_t index, uint16_t value, uint16_t size)
{
    uint8_t msb;
    uint8_t ksb;
    uint8_t lsb;
    uint8_t bytes[2];

    Add_Sysex_Addr((uint16_t)(((uint16_t)patch << 3) + index), 5, 0, 0, &msb, &ksb, &lsb);
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> 8);
    MT32_Send_Sysex_Msg(driver, msb, ksb, lsb, bytes, size, 2);
}

/* index_timbre: Get global timbre's local index 0-63; gnum = AH bank, AL number; -1 if timbre not loaded */
static int16_t Index_Timbre(struct s_XMIDI_DRIVER * driver, uint16_t gnum)
{
    int16_t si;

    for(si = 0; si < MT32_NUM_TIMBS; si++)          /* __find_gnum */
    {
        if((driver->mt32.timb_attribs[si] & 0x80) == 0)
        {
            continue;                               /* (timbre unused) */
        }
        if(driver->mt32.timb_bank[si] != (uint8_t)(gnum >> 8))
        {
            continue;
        }
        if(driver->mt32.timb_num[si] == (uint8_t)gnum)
        {
            return si;                              /* __found */
        }
    }
    return -1;                                      /* return -1 if timbre not loaded */
}

/* setup_patch: Establish patch's timbre setting */
static void Setup_Patch(struct s_XMIDI_DRIVER * driver, uint8_t patch, uint8_t bank)
{
    int16_t index;
    uint8_t al;
    uint8_t ah;

    driver->mt32.patch_bank[patch] = bank;          /* log timbre bank # for patch */

    if(bank != 0)                                   /* bank 0 = built-in Roland timbres */
    {
        index = Index_Timbre(driver, (uint16_t)(((uint16_t)bank << 8) | patch));   /* see if timbre loaded */
        if(index != -1)                             /* timbre not loaded, use default */
        {
            ah = (uint8_t)index;                    /* select TIMBRE NUMBER 0-63 */
            al = 2;                                 /* select MEMORY (timbre group 2) */
            Write_Patch(driver, patch, 0, (uint16_t)(((uint16_t)ah << 8) | al), 2);   /* __send */
            return;
        }
    }
    ah = patch;                                     /* __bank_0: restore default Roland timbre... */
    al = (uint8_t)((patch < 64) ? 0 : 1);           /* set GROUP A if patch # < 64, GROUP B if patch # >= 64 (cmp ah,64 / sbb al,-1) */
    ah &= 63;                                       /* set TIMBRE NUMBER 0-63 */
    Write_Patch(driver, patch, 0, (uint16_t)(((uint16_t)ah << 8) | al), 2);   /* __send */
}

/* send_MIDI_message: Send MIDI Channel Voice message */
void MT32_Send_MIDI_Message(struct s_XMIDI_DRIVER * driver, uint8_t stat, uint8_t d1, uint8_t d2)
{
    uint16_t si = d1;                               /* SI=data 1 / controller # */
    uint16_t di = (uint16_t)(stat & 0x0F);          /* DI=channel */
    uint16_t ax = (uint16_t)(stat & 0xF0);          /* AX=status */
    uint16_t op;
    uint16_t bx;
    uint16_t len;
    int16_t index;
    uint8_t msb;
    uint8_t ksb;
    uint8_t lsb;
    uint8_t program;

    if(ax == 0xB0)
    {
        goto ctrl_change;                           /* __go_cc */
    }
    if(ax == 0xC0)
    {
        goto prg_change;
    }
    if(ax == 0x90)                                  /* Note On (or Note Off)? */
    {
        driver->mt32.note_event++;                  /* yes, update timbre cache LRU counters */
        if(driver->mt32.chan_timbs[di] != -1)
        {
            driver->mt32.timb_hist[(uint8_t)driver->mt32.chan_timbs[di]] = driver->mt32.note_event;
        }
    }

send:                                               /* __send */
    Send_Byte(driver, stat);
    Send_Byte(driver, (uint8_t)si);
    if((stat & 0xF0) == 0xC0 || (stat & 0xF0) == 0xD0)
    {
        return;
    }
    Send_Byte(driver, d2);
    return;                                         /* __exit */

prg_change:                                         /* __prg_change: log current patch for channel */
    driver->mt32.midi_program[di] = (int8_t)si;
    if(driver->mt32.midi_bank[di] != driver->mt32.patch_bank[si])   /* changing patch's timbre bank? */
    {
        Setup_Patch(driver, (uint8_t)si, driver->mt32.midi_bank[di]);   /* else send sysex message to associate patch with timbre */
    }
    index = Index_Timbre(driver, (uint16_t)(((uint16_t)driver->mt32.midi_bank[di] << 8) | si));   /* __set_index */
    driver->mt32.chan_timbs[di] = (int8_t)index;
    goto send;

ctrl_change:                                        /* __ctrl_change */
    if(si < SYSEX_RANGE_BEG)
    {
        goto send;
    }
    if(si <= SYSEX_RANGE_END)
    {
        goto sysex;
    }
    switch(si)
    {
        case PATCH_REVERB:                          /* __p_rev */
        case PATCH_BENDER:                          /* __p_b_range */
        {
            if(driver->mt32.midi_program[di] == -1)
            {
                return;
            }
            program = (uint8_t)driver->mt32.midi_program[di];
            Write_Patch(driver, program, (uint16_t)((si == PATCH_REVERB) ? 6 : 4), d2, 1);
            Send_Byte(driver, (uint8_t)(di | 0xC0));
            Send_Byte(driver, program);
            return;
        }
        case REVERB_MODE:                           /* __rev_mode */
        {
            Write_System(driver, 1, d2);
            return;
        }
        case REVERB_TIME:                           /* __rev_time */
        {
            Write_System(driver, 2, d2);
            return;
        }
        case REVERB_LEVEL:                          /* __rev_lvl */
        {
            Write_System(driver, 3, d2);
            return;
        }
        case PATCH_BANK_SEL:                        /* __t_bank */
        {
            driver->mt32.midi_bank[di] = d2;
            return;
        }
        case RHYTHM_KEY_TIMB:                       /* __r_t_sel */
        {
            if(driver->mt32.chan_timbs[di] == -1)
            {
                return;
            }
            Write_Rhythm_Setup(driver, d2, 0, (uint8_t)driver->mt32.chan_timbs[di]);
            return;
        }
        case TIMBRE_PROTECT:                        /* __t_prot */
        {
            if(driver->mt32.chan_timbs[di] == -1)
            {
                return;
            }
            bx = (uint8_t)driver->mt32.chan_timbs[di];
            driver->mt32.timb_attribs[bx] &= 0xBF;
            if((int8_t)d2 >= 64)
            {
                driver->mt32.timb_attribs[bx] |= 0x40;
            }
            return;
        }
        default:
        {
        } break;
    }
    if(si < CHAN_LOCK)                              /* (lowest XMIDI control #) */
    {
        goto send;
    }
    if(si > SEQ_INDEX)                              /* (highest XMIDI control #) */
    {
        goto send;
    }
    return;                                         /* keep XMIDI controls out of MIDI data stream for speed */

sysex:                                              /* __sysex */
    si = (uint16_t)(si - SYSEX_RANGE_BEG);
    bx = (uint16_t)(si / SYSEX_BLK_SIZE);           /* BX=queue #, AL=data, DX=operation */
    op = (uint16_t)(si % SYSEX_BLK_SIZE);
    if(op == 0)
    {
        driver->mt32.m_ad[bx] = d2;                 /* __set_MSB */
        return;
    }
    if(op == 1)
    {
        driver->mt32.k_ad[bx] = d2;                 /* __set_KSB */
        return;
    }
    if(op == 2)
    {
        driver->mt32.l_ad[bx] = d2;                 /* __set_LSB */
        return;
    }
    driver->mt32.sysex_queues[bx * MT32_SYSEX_SIZE + driver->mt32.queue_ptrs[bx]] = d2;   /* DI = base queue address, SI = pointer to last byte */
    if(op == 3)
    {
        goto bump_ptr;                              /* inc ptr and exit if not final byte */
    }

send_queue:                                         /* __send_queue: else send message */
    len = (uint16_t)(driver->mt32.queue_ptrs[bx] + 1);   /* SI = len */
    MT32_Send_Sysex_Msg(driver, driver->mt32.m_ad[bx], driver->mt32.k_ad[bx], driver->mt32.l_ad[bx], &driver->mt32.sysex_queues[bx * MT32_SYSEX_SIZE], len, 0);
    if(op == 3)                                     /* was this an overflow dump? */
    {
        MT32_Sysex_Wait(driver, 4);                 /* yes, do an automatic wait of 4 VBL intervals */
    }
    else
    {
        len--;                                      /* __address_byte: SI=len-1 */
    }
    Add_Sysex_Addr(len, driver->mt32.m_ad[bx], driver->mt32.k_ad[bx], driver->mt32.l_ad[bx], &msb, &ksb, &lsb);   /* __overflowed */
    driver->mt32.l_ad[bx] = lsb;                    /* add (qlen-1) to sysex start address, so future Final Byte controllers will */
    driver->mt32.k_ad[bx] = ksb;                    /* address same byte (unless overflowed) */
    driver->mt32.m_ad[bx] = msb;
    driver->mt32.queue_ptrs[bx] = 0;                /* flush queue */
    return;

bump_ptr:                                           /* __bump_ptr */
    if(driver->mt32.queue_ptrs[bx] >= MT32_SYSEX_SIZE - 1)
    {
        goto send_queue;                            /* dump queue if overflow occurs */
    }
    driver->mt32.queue_ptrs[bx]++;
}

/* ------------------------------------------------------------------------------------------------------------------------------------
    Public (API-accessible) procedures
------------------------------------------------------------------------------------------------------------------------------------ */

/* send_sysex_msg: transmit a Roland MT-32 DT1 message (header, 3 address bytes, data, checksum, EOX), then wait */
void MT32_Send_Sysex_Msg(struct s_XMIDI_DRIVER * driver, uint8_t addr_a, uint8_t addr_b, uint8_t addr_c, const uint8_t * data, uint16_t size, uint16_t wait)
{
    uint16_t si;

    Send_Byte(driver, 0xF0);                        /* transmit Roland MT-32 header */
    Send_Byte(driver, 0x41);
    Send_Byte(driver, 0x10);
    Send_Byte(driver, 0x16);
    Send_Byte(driver, 0x12);

    Send_Byte(driver, addr_a);
    Send_Byte(driver, addr_b);
    Send_Byte(driver, addr_c);

    driver->mt32.chksum = (uint16_t)((uint16_t)addr_a + addr_b + addr_c);   /* init checksum */

    for(si = 0; si < size; si++)                    /* send each message byte */
    {
        driver->mt32.chksum = (uint16_t)(driver->mt32.chksum + data[si]);
        Send_Byte(driver, data[si]);
    }

    Send_Byte(driver, (uint8_t)((uint8_t)(-(uint8_t)((driver->mt32.chksum & 0x7F) - 0x80)) & 0x7F));  /* __send_chksum: send the checksum byte */
    Send_Byte(driver, 0xF7);                        /* send EOX terminator */

    MT32_Sysex_Wait(driver, wait);
}

/* write_display: Write string to display (unless NULL) */
void MT32_Write_Display(struct s_XMIDI_DRIVER * driver, const char * string)
{
    uint16_t cx;

    if(string == NULL)
    {
        return;                                     /* bail out if null string */
    }
    memset(driver->mt32.string_buf, ' ', MT32_DISPLAY_SIZE);   /* pad string with spaces */
    for(cx = 0; cx < MT32_DISPLAY_SIZE; cx++)       /* write up to /display_size/ characters */
    {
        if(string[cx] == '\0')
        {
            break;
        }
        driver->mt32.string_buf[cx] = (uint8_t)string[cx];
    }
    MT32_Send_Sysex_Msg(driver, 0x20, 0x00, 0x00, driver->mt32.string_buf, MT32_DISPLAY_SIZE, 4);  /* __show_it */
}

/* protect_timbre: Protect a timbre from replacement (bank, num -1, -1: all of them) */
void MT32_Protect_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num)
{
    int16_t index;
    int16_t bx;

    if(bank == 0xFF && num == 0xFF)
    {
        for(bx = 0; bx < MT32_NUM_TIMBS; bx++)      /* __prot_all */
        {
            driver->mt32.timb_attribs[bx] |= 0x40;
        }
        return;
    }
    index = Index_Timbre(driver, (uint16_t)(((uint16_t)bank << 8) | num));
    if(index == -1)
    {
        return;                                     /* timbre not loaded, can't protect it */
    }
    driver->mt32.timb_attribs[index] |= 0x40;
}

/* unprotect_timbre: Allow a timbre to be replaced (bank, num -1, -1: all of them) */
void MT32_Unprotect_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num)
{
    int16_t index;
    int16_t bx;

    if(bank == 0xFF && num == 0xFF)
    {
        for(bx = 0; bx < MT32_NUM_TIMBS; bx++)      /* __unprot_all */
        {
            driver->mt32.timb_attribs[bx] &= 0xBF;
        }
        return;
    }
    index = Index_Timbre(driver, (uint16_t)(((uint16_t)bank << 8) | num));
    if(index == -1)
    {
        return;                                     /* timbre not loaded, can't unprotect it */
    }
    driver->mt32.timb_attribs[index] &= 0xBF;
}

/* timbre_status: Return 0 if timbre not resident */
uint16_t MT32_Timbre_Status(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num)
{
    uint16_t ax = (uint16_t)(((uint16_t)bank << 8) | num);

    if(bank != 0 && bank != 127)                    /* Roland driver reports all bank 0 (default) and bank 127 (rhythm) timbres present */
    {
        ax = (uint16_t)Index_Timbre(driver, ax);
    }
    return (uint16_t)(ax + 1);                      /* __OK: 0 if -1, else local cache index (+1) */
}

/* get_cache_size: no resident cache for MT-32 */
uint16_t MT32_Get_Cache_Size(struct s_XMIDI_DRIVER * driver)
{
    (void)driver;
    return 0;
}

/* define_cache */
void MT32_Define_Cache(struct s_XMIDI_DRIVER * driver, uint8_t * address, uint16_t size)
{
    (void)driver;
    (void)address;
    (void)size;
}

/* get_request: the first timbre the sequence's TIMB chunk names that is not resident (AL=num, AH=bank), or 0xFFFF */
uint16_t MT32_Get_Request(struct s_XMIDI_DRIVER * driver, int16_t sequence)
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
    do                                              /* __chk_index */
    {
        si += 2;
        entry = (uint16_t)(si[0] | (si[1] << 8));
        if((entry >> 8) == 0)
        {
            continue;                               /* bank 0 reserved for Roland built-in timbres.... don't request */
        }
        if((entry >> 8) == 127)
        {
            continue;                               /* bank 127 reserved for melodic-mode rhythm sounds.... don't request */
        }
        if(Index_Timbre(driver, entry) == -1)       /* timbre in local cache? */
        {
            return entry;                           /* __request: no, request it (AL=num, AH=bank) */
        }
    } while(--di != 0);                             /* __next_index */
    return 0xFFFF;                                  /* all requested timbres loaded, exit */
}

/* install_timbre: the timbre's data is its length prefix (normally $F6) and the MT-32 timbre: the common parameter, then four partials */
void MT32_Install_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num, const uint8_t * address)
{
    int16_t si;
    int16_t cx;
    uint32_t lowest;
    uint32_t stamp;
    const uint8_t * di;
    uint8_t sys_dest;

    if(bank == 0)                                   /* bank 0 reserved for built-in default timbres -- restore normal patch */
    {
        Setup_Patch(driver, num, bank);
        return;
    }
    if(bank == 127)                                 /* bank 127 reserved for melodic mode rhythm sounds -- don't install */
    {
        return;
    }
    if(Index_Timbre(driver, (uint16_t)(((uint16_t)bank << 8) | num)) != -1)
    {
        Setup_Patch(driver, num, bank);             /* timbre already resident, index it */
        return;
    }
    if(address == NULL)
    {
        return;
    }

    for(si = 0; si < MT32_NUM_TIMBS; si++)          /* else look for an empty timbre slot */
    {
        if((driver->mt32.timb_attribs[si] & 0x80) == 0)
        {
            break;
        }
    }
    if(si == MT32_NUM_TIMBS)                        /* no free timbre slots, replace least-recently-used unprotected timbre */
    {
        cx = -1;
        lowest = 0xFFFFFFFF;
        for(si = 0; si < MT32_NUM_TIMBS; si++)      /* __find_LRU */
        {
            if((driver->mt32.timb_attribs[si] & 0x40) != 0)
            {
                continue;                           /* (timbre protected) */
            }
            if(driver->mt32.timb_hist[si] > lowest)
            {
                continue;
            }
            lowest = driver->mt32.timb_hist[si];    /* __log_LRU */
            cx = si;
        }
        if(cx == -1)
        {
            return;                                 /* if no unprotected timbre slots, exit without installing new timbre */
        }
        si = cx;                                    /* else SI = LRU timbre index */
    }

    stamp = driver->mt32.note_event;                /* __found: found free/LRU timbre, update its timestamp and replace it */
    driver->mt32.note_event++;
    driver->mt32.timb_hist[si] = stamp;

    driver->mt32.timb_num[si] = num;                /* record global # in slot */
    driver->mt32.timb_bank[si] = bank;              /* mark timbre "in use/unprotected" */
    driver->mt32.timb_attribs[si] = 0x80;

    di = address + 2;                               /* skip timbre length prefix (norm. $F6) */
    sys_dest = (uint8_t)(si << 1);                  /* set up to send timbre dump to Roland: 8,AX,00 = MT-32 address MSB,KSB,LSB */
    MT32_Send_Sysex_Msg(driver, 0x08, sys_dest, 0x00, di, 0x0E, 3);    /* send common parameter */
    di += 0x0E;
    MT32_Send_Sysex_Msg(driver, 0x08, sys_dest, 0x0E, di, 0x3A, 3);    /* send partial parameter #1 */
    di += 0x3A;
    MT32_Send_Sysex_Msg(driver, 0x08, sys_dest, 0x48, di, 0x3A, 3);    /* send partial parameter #2 */
    di += 0x3A;
    sys_dest++;
    MT32_Send_Sysex_Msg(driver, 0x08, sys_dest, 0x02, di, 0x3A, 3);    /* send partial parameter #3 */
    di += 0x3A;
    MT32_Send_Sysex_Msg(driver, 0x08, sys_dest, 0x3C, di, 0x3A, 3);    /* send partial parameter #4 */

    Setup_Patch(driver, num, bank);                 /* __set_patch */
}
