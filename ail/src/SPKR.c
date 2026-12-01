/*
    SPKR.INC v1.00 of 10-Nov-91 -- IBM Audio Interface Library -- internal speaker MIDI interpreter (John Miles, Miles Design, Inc.), the
    IBMPC build, ported to C.  ext/ail214/SPKR.INC is the source; each routine carries the name of its procedure.

    Master of Magic 1.31's speaker driver (SNDDRV.LBX entry 0, 8434 bytes) is not byte-identical to the release PCSPKR.ADV (8377): it has
    serve_synth, the modulation emulation (EMULATE_MOD = 1; the release built it with 0) and the call to it from XMIDI.ASM, and it lacks
    IntToAsc.  The rest matches.  So this is the IBMPC build with EMULATE_MOD on.

    The hardware is Timer 2 and port 61h.  Each change is reported through driver->speaker_fn (the divisor written to 42h, and port 61h); the
    host plays a square wave of SPKR_PIT_HZ / divisor while bits 0 and 1 of port 61h are set.

    The asm's "pushf / cli" around the public procedures is the caller's lock (AIL_Synth.h).
*/
#include "XMIDI_Internal.h"

#include <string.h>

/* SPKR.INC driver-specific configuration equates */
#define DEF_PITCH_RANGE         12                  /* default pitch wheel range (semitones) */
#define LINEAR_PITCH            1                   /* 0 for semitonal pitch wheel response */
#define EMULATE_MOD             1                   /* (Active only w/LINEAR_PITCH = 1): on in Master of Magic's build */
#define MOD_RATE                20                  /* FM simulated at 20 Hz */
#define MOD_DEPTH               5                   /* 5 pitch wheel units/modulation unit */

#define FREE                    0                   /* S_status[] phase equates */
#define KEYON                   1
#define KEYOFF                  2

#define U_ALL_REGS              0x41                /* bit mask equates for S_update */
#define U_KSLTL                 0x40
#define U_FREQ                  0x01

#define DEF_PITCH_L             0x00
#define DEF_PITCH_H             0x40

/* Timer 2 divisors for MIDI notes 24-119 (IBMPC) */
static const uint8_t value_l[96] =
{
    136, 181, 78, 64, 65, 205, 196, 61, 67, 124, 42, 214,
    136, 181, 255, 209, 32, 167, 226, 30, 206, 190, 242, 138,
    68, 65, 127, 232, 144, 99, 99, 143, 231, 95, 1, 189,
    162, 160, 191, 244, 72, 177, 49, 199, 112, 47, 254, 224,
    209, 208, 222, 251, 36, 88, 152, 227, 57, 151, 255, 111,
    232, 104, 239, 125, 17, 172, 76, 241, 156, 75, 255, 183,
    116, 52, 247, 190, 136, 86, 38, 248, 206, 165, 127, 91,
    58, 26, 251, 223, 196, 171, 147, 124, 103, 82, 63, 45
};

static const uint8_t value_h[96] =
{
    142, 134, 253, 240, 226, 213, 201, 190, 179, 169, 160, 150,
    142, 134, 126, 119, 113, 106, 100, 95, 89, 84, 79, 75,
    71, 67, 63, 59, 56, 53, 50, 47, 44, 42, 40, 37,
    35, 33, 31, 29, 28, 26, 25, 23, 22, 21, 19, 18,
    17, 16, 15, 14, 14, 13, 12, 11, 11, 10, 9, 9,
    8, 8, 7, 7, 7, 6, 6, 5, 5, 5, 4, 4,
    4, 4, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2,
    2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};

static void SPKR_Update_Voice(struct s_XMIDI_DRIVER * driver, int16_t slot);
static void SPKR_Note_Off(struct s_XMIDI_DRIVER * driver, uint8_t chan, uint8_t note);

/* the OUTs to port 61h and Timer 2, as the host sees them */
static void SPKR_Port_Changed(struct s_XMIDI_DRIVER * driver)
{
    if(driver->speaker_fn != NULL)
    {
        driver->speaker_fn(driver->user, driver->spkr.timer2_divisor, driver->spkr.port61);
    }
}

/* ------------------------------------------------------------------------------------------------------------------------------------
    I/O routines
------------------------------------------------------------------------------------------------------------------------------------ */

/* reset_synth: Init hardware regs */
void SPKR_Reset_Synth(struct s_XMIDI_DRIVER * driver)
{
    driver->spkr.port61 &= 0xFC;                    /* turn the speaker off */
    SPKR_Port_Changed(driver);
}

/* ------------------------------------------------------------------------------------------------------------------------------------
    MIDI interpreter and related procedures
------------------------------------------------------------------------------------------------------------------------------------ */

/* serve_synth: Update simulated modulation -- called once per quantization interval (IF EMULATE_MOD) */
void SPKR_Serve_Synth(struct s_XMIDI_DRIVER * driver)
{
    int16_t si;
    uint16_t ax;

    driver->spkr.mod_accum = (uint16_t)(driver->spkr.mod_accum + MOD_RATE);
    if(driver->spkr.mod_accum < XMIDI_QUANT_RATE)
    {
        return;
    }
    driver->spkr.mod_accum = (uint16_t)(driver->spkr.mod_accum - XMIDI_QUANT_RATE);   /* __do_M_period */
    driver->spkr.mod_sign ^= 1;

    for(si = 0; si < SPKR_NUM_SLOTS; si++)          /* mark appropriate voice parameters as "changed" */
    {
        if(driver->spkr.s_status[si] == FREE)
        {
            continue;
        }
        ax = (uint16_t)(MOD_DEPTH * driver->spkr.midi_mod[driver->spkr.s_channel[si]]);
        if(driver->spkr.mod_sign != 0)
        {
            ax = (uint16_t)(-(int16_t)ax);
        }
        driver->spkr.s_mod_value[si] = (int16_t)ax; /* __store */
        driver->spkr.s_update[si] |= U_FREQ;
        SPKR_Update_Voice(driver, si);              /* update the hardware registers */
    }
}

/* init_synth: Init MIDI synthesizer emulation */
void SPKR_Init_Synth(struct s_XMIDI_DRIVER * driver)
{
    int16_t di;

    for(di = 0; di < XMIDI_NUM_CHANS; di++)         /* __init_chans */
    {
        driver->spkr.midi_voices[di] = 0;
    }
    for(di = 0; di < SPKR_NUM_SLOTS; di++)          /* __init_slots */
    {
        driver->spkr.s_status[di] = FREE;
        driver->spkr.s_mod_value[di] = 0;
    }
    for(di = 0; di < SPKR_NUM_VOICES; di++)         /* __init_voices */
    {
        driver->spkr.v_channel[di] = -1;
    }
    driver->spkr.mod_accum = 0;
    driver->spkr.mod_sign = 0;
    driver->spkr.last_val_l = 0xFF;
    driver->spkr.last_val_h = 0xFF;
}

/* update_priority: Maintain synthesizer voice priority */
static void SPKR_Update_Priority(struct s_XMIDI_DRIVER * driver);

/* assign_voice: Allocate hardware voice to slot */
static void SPKR_Assign_Voice(struct s_XMIDI_DRIVER * driver, int16_t slot)
{
    int16_t bx;

    for(bx = 0; bx < SPKR_NUM_VOICES; bx++)         /* try to find an unassigned voice */
    {
        if(driver->spkr.v_channel[bx] == -1)
        {
            driver->spkr.s_voice[slot] = (int8_t)bx;                /* found free voice, assign it to slot */
            driver->spkr.midi_voices[driver->spkr.s_channel[slot]]++;
            driver->spkr.v_channel[bx] = (int8_t)driver->spkr.s_channel[slot];
            driver->spkr.s_update[slot] = U_ALL_REGS;
            SPKR_Update_Voice(driver, slot);        /* update the hardware */
            return;
        }
    }
    SPKR_Update_Priority(driver);                   /* __seize_voice: (# of active slots > # of voices) assign voice based on priority search */
}

/* release_voice: Release slot's voice */
static void SPKR_Release_Voice(struct s_XMIDI_DRIVER * driver, int16_t slot)
{
    if(driver->spkr.s_voice[slot] == -1)
    {
        return;
    }
    driver->spkr.s_block[slot] &= 0xDF;
    driver->spkr.s_update[slot] |= U_FREQ;          /* force KON = 0... */
    SPKR_Update_Voice(driver, slot);                /* ...silence any note... */
    driver->spkr.midi_voices[driver->spkr.s_channel[slot]]--;     /* ...and deallocate the voice */
    driver->spkr.v_channel[(uint8_t)driver->spkr.s_voice[slot]] = -1;
    driver->spkr.s_voice[slot] = -1;
}

/* update_voice: Update hardware regs for slot (IBMPC: there is no volume, so __KSLTL only clears its flag) */
static void SPKR_Update_Voice(struct s_XMIDI_DRIVER * driver, int16_t slot)
{
    uint16_t pitch;
    int16_t notenum;
    int16_t bx;
    int16_t low_value;
    int16_t high_value;
    int16_t mid_val;
    int16_t dx;
    int16_t ax;
    int32_t product;
    uint8_t val_l;
    uint8_t val_h;

    if(driver->spkr.s_voice[slot] == -1)
    {
        return;                                     /* no hardware voice assigned, exit */
    }
    if((driver->spkr.s_update[slot] & U_KSLTL) != 0)    /* __KSLTL: IFDEF IBMPC (nothing) */
    {
        driver->spkr.s_update[slot] &= (uint8_t)~U_KSLTL;
    }
    if((driver->spkr.s_update[slot] & U_FREQ) == 0) /* (update FREQ's KeyOn bit last) */
    {
        return;
    }

    if((driver->spkr.s_block[slot] & 0x20) == 0)    /* __FREQ: KON bit = 0: turn IBM speaker off */
    {
        driver->spkr.port61 &= 0xFC;
        SPKR_Port_Changed(driver);
        driver->spkr.s_update[slot] &= (uint8_t)~U_FREQ;     /* __end_freq */
        return;
    }

    /* __key_on: get pitch bend word value */
    pitch = (uint16_t)(((uint16_t)driver->spkr.midi_pitch_h[driver->spkr.s_channel[slot]] << 7) | driver->spkr.midi_pitch_l[driver->spkr.s_channel[slot]]);

    bx = (int16_t)(driver->spkr.s_note[slot] + driver->spkr.s_transpose[slot]);      /* get key # 12-108 */
    bx = (int16_t)(bx - 24);                        /* normalize to 0-95 */
    do                                              /* __norm_1 */
    {
        bx = (int16_t)(bx + 12);
    } while(bx < 0);
    bx = (int16_t)(bx + 12);
    do                                              /* __norm_2 */
    {
        bx = (int16_t)(bx - 12);
    } while(bx > 95);
    notenum = bx;

#if LINEAR_PITCH
    bx = (int16_t)(notenum - DEF_PITCH_RANGE);      /* get upper and lower note value bounds */
    if(bx <= 0)
    {
        bx = 0;
    }
    low_value = (int16_t)((value_h[bx] << 8) | value_l[bx]);    /* SI=low value */
    bx = (int16_t)(notenum + DEF_PITCH_RANGE);
    if(bx >= 95)
    {
        bx = 95;
    }
    high_value = (int16_t)((value_h[bx] << 8) | value_l[bx]);   /* DI=high value */
    mid_val = (int16_t)((value_h[notenum] << 8) | value_l[notenum]);   /* DX=0 value */

    ax = (int16_t)((uint16_t)(pitch - 0x2000) + (uint16_t)driver->spkr.s_mod_value[slot]);   /* E000=min 0=none 1FFF=max */
    if(ax < 0)
    {
        dx = (int16_t)(mid_val - low_value);        /* __neg: negative bend: DX = maximum */
    }
    else
    {
        dx = (int16_t)(high_value - mid_val);       /* positive bend: DX = maximum */
    }
    product = (int32_t)ax * (int32_t)dx;            /* __set: imul dx */
    ax = (int16_t)(product / 0x2000);               /* idiv cx (truncates toward zero) */
    ax = (int16_t)(ax + mid_val);
    val_l = (uint8_t)ax;
    val_h = (uint8_t)((uint16_t)ax >> 8);
#endif

    /* avoid redundant timer resets to reduce clicks */
    if(val_l != driver->spkr.last_val_l || val_h != driver->spkr.last_val_h)
    {
        driver->spkr.timer2_divisor = (uint16_t)((val_h << 8) | val_l);   /* __set_freq: program speaker frequency on Timer 2 (43h: B6h; 42h: L, H) */
        driver->spkr.last_val_l = val_l;
        driver->spkr.last_val_h = val_h;
    }
    driver->spkr.port61 |= 0x03;                    /* __on: turn the PC speaker on */
    SPKR_Port_Changed(driver);

    driver->spkr.s_update[slot] &= (uint8_t)~U_FREQ;     /* __end_freq */
}

static void SPKR_Update_Priority(struct s_XMIDI_DRIVER * driver)
{
    uint16_t vcount;
    int16_t low_p = 0;
    int16_t high_p = 0;
    uint16_t dx = 0;                                /* zero active slot count */
    uint16_t ax;
    uint16_t di;
    uint8_t bl;
    int16_t si;
    uint8_t channel;

    for(si = 0; si < SPKR_NUM_SLOTS; si++)          /* build adjusted priority table and reallocate voices if necessary */
    {
        if(driver->spkr.s_status[si] == FREE)
        {
            continue;
        }
        dx++;                                       /* slot active, bump count */
        channel = driver->spkr.s_channel[si] & 0x0F;    /* DI = slot's MIDI channel */
        ax = 0xFFFF;
        if((int8_t)driver->spkr.midi_vprot[channel] < 64)   /* priority = max if voice protection on */
        {
            ax = driver->spkr.s_p_val[si];
        }
        if(ax < driver->spkr.midi_voices[channel])  /* __adj_priority: priority -= # of voices in channel */
        {
            ax = 0;
        }
        else
        {
            ax = (uint16_t)(ax - driver->spkr.midi_voices[channel]);
        }
        driver->spkr.s_v_priority[si] = ax;         /* __set_priority */
    }

    if(dx <= SPKR_NUM_VOICES)                       /* __chk_demand: more active slots than voices? */
    {
        return;
    }
    vcount = dx;

    do                                              /* __sort_p_list */
    {
        ax = 0;                                     /* set AX = unvoiced highest priority */
        dx = 0xFFFF;                                /* set DX = voiced lowest priority */
        for(si = 0; si < SPKR_NUM_SLOTS; si++)      /* __for_slot */
        {
            if(driver->spkr.s_status[si] == FREE)
            {
                continue;
            }
            di = driver->spkr.s_v_priority[si];
            if(driver->spkr.s_voice[si] == -1)
            {
                if(di < ax)
                {
                    continue;
                }
                ax = di;
                high_p = si;                        /* highest-priority unvoiced slot index */
            }
            else
            {
                if(di > dx)                         /* __chk_low */
                {
                    continue;
                }
                dx = di;
                low_p = si;                         /* lowest-priority voiced slot index */
            }
        }
        if(ax < dx)                                 /* __reassign: highest unvoiced < lowest voiced? */
        {
            return;                                 /* yes, we're done */
        }
        bl = (uint8_t)driver->spkr.s_voice[low_p];
        SPKR_Release_Voice(driver, low_p);
        driver->spkr.s_status[low_p] = FREE;        /* release any slots deallocated... */

        driver->spkr.s_voice[high_p] = (int8_t)bl;
        driver->spkr.midi_voices[driver->spkr.s_channel[high_p]]++;
        driver->spkr.v_channel[bl] = (int8_t)driver->spkr.s_channel[high_p];
        driver->spkr.s_update[high_p] = U_ALL_REGS;
        SPKR_Update_Voice(driver, high_p);          /* update the hardware */
    } while(--vcount != 0);                         /* keep sorting until priorities valid */
}

/* slot_phase: Set up slot parameters */
static void SPKR_Slot_Phase(struct s_XMIDI_DRIVER * driver, int16_t slot)
{
    driver->spkr.s_block[slot] = 0x20;              /* set KON, clear BLOCK mask */
    driver->spkr.s_p_val[slot] = 32767;             /* instrument priority = average */
    driver->spkr.s_update[slot] = U_ALL_REGS;       /* flag all registers "dirty" */
}

/* note_off: Turn MIDI note off */
static void SPKR_Note_Off(struct s_XMIDI_DRIVER * driver, uint8_t chan, uint8_t note)
{
    int16_t si;

    for(si = 0; si < SPKR_NUM_SLOTS; si++)          /* find all slots in which note is playing */
    {
        if(driver->spkr.s_status[si] != KEYON || driver->spkr.s_keynum[si] != note || driver->spkr.s_channel[si] != chan)
        {
            continue;
        }
        if((int8_t)driver->spkr.midi_sus[chan] >= 64)
        {
            driver->spkr.s_sustain[si] = 1;         /* __sustained */
            continue;
        }
        SPKR_Release_Voice(driver, si);             /* release the slot's voice */
        driver->spkr.s_status[si] = FREE;
    }
}

/* note_on: Turn MIDI note on */
static void SPKR_Note_On(struct s_XMIDI_DRIVER * driver, uint8_t chan, uint8_t note, uint8_t velocity)
{
    int16_t si;

    for(si = 0; si < SPKR_NUM_SLOTS; si++)          /* find a free virtual voice slot */
    {
        if(driver->spkr.s_status[si] == FREE)
        {
            break;
        }
    }
    if(si == SPKR_NUM_SLOTS)
    {
        return;                                     /* exit if no virtual voice available */
    }
    driver->spkr.s_channel[si] = chan;              /* __slot_found: establish MIDI channel */
    driver->spkr.s_keynum[si] = note;               /* save MIDI key # */
    driver->spkr.s_note[si] = note;
    driver->spkr.s_transpose[si] = 0;               /* (no transposition) */
    driver->spkr.s_velocity[si] = velocity;         /* establish note velocity (VEL_SENS, VEL_TRUE) */
    driver->spkr.s_status[si] = KEYON;              /* flag note "on" in slot */
    driver->spkr.s_sustain[si] = 0;                 /* init sustained flag */
    SPKR_Slot_Phase(driver, si);                    /* set up BNK timbre in slot */
    driver->spkr.s_voice[si] = -1;
    SPKR_Assign_Voice(driver, si);                  /* assign hardware voice to slot */
}

/* release_sustain */
static void SPKR_Release_Sustain(struct s_XMIDI_DRIVER * driver, uint8_t chan)
{
    int16_t si;

    for(si = 0; si < SPKR_NUM_SLOTS; si++)
    {
        if(driver->spkr.s_status[si] == FREE || driver->spkr.s_channel[si] != chan || driver->spkr.s_sustain[si] == 0)
        {
            continue;
        }
        SPKR_Note_Off(driver, chan, driver->spkr.s_note[si]);
    }
}

/* the slots of the channel get the update flags, and their hardware is updated */
static void SPKR_Flag_Updates(struct s_XMIDI_DRIVER * driver, uint8_t chan, uint8_t flags)
{
    int16_t si;

    for(si = 0; si < SPKR_NUM_SLOTS; si++)          /* __flag_updates: mark appropriate voice parameters as "changed" */
    {
        if(driver->spkr.s_status[si] == FREE || driver->spkr.s_channel[si] != chan)
        {
            continue;
        }
        driver->spkr.s_update[si] |= flags;
        SPKR_Update_Voice(driver, si);              /* update the hardware registers */
    }
}

/* send_MIDI_message: Send MIDI Channel Voice message */
void SPKR_Send_MIDI_Message(struct s_XMIDI_DRIVER * driver, uint8_t stat, uint8_t d1, uint8_t d2)
{
    uint8_t di = (uint8_t)(stat & 0x0F);            /* DI=channel */
    uint8_t ax = (uint8_t)(stat & 0xF0);            /* AX=status */
    int16_t si;

    switch(ax)
    {
        case 0xB0:                                  /* __ctrl_change */
        {
            switch(d1)
            {
                case VOICE_PROTECT: driver->spkr.midi_vprot[di] = d2; return;   /* __vprot */
                case MODULATION: driver->spkr.midi_mod[di] = d2; SPKR_Flag_Updates(driver, di, 0); return;
                case PART_VOLUME: driver->spkr.midi_vol[di] = d2; SPKR_Flag_Updates(driver, di, U_KSLTL); return;
                case EXPRESSION: driver->spkr.midi_express[di] = d2; SPKR_Flag_Updates(driver, di, U_KSLTL); return;
                case SUSTAIN:                       /* __MIDI_sus: log sustain value */
                {
                    driver->spkr.midi_sus[di] = d2;
                    if((int8_t)d2 < 64)             /* releasing sustain controller? */
                    {
                        SPKR_Release_Sustain(driver, di);   /* yes, turn off any sustained notes */
                    }
                    return;
                }
                case RESET_ALL_CTRLS:               /* __MIDI_rac */
                {
                    driver->spkr.midi_sus[di] = 0;
                    SPKR_Release_Sustain(driver, di);
                    driver->spkr.midi_mod[di] = 0;
                    driver->spkr.midi_express[di] = 127;    /* emulate Roland LAPC-1 RAC message */
                    driver->spkr.midi_pitch_l[di] = DEF_PITCH_L;
                    driver->spkr.midi_pitch_h[di] = DEF_PITCH_H;
                    SPKR_Flag_Updates(driver, di, U_KSLTL | U_FREQ);
                    return;
                }
                case ALL_NOTES_OFF:                 /* __MIDI_ano: turn off all notes playing in channel */
                {
                    for(si = 0; si < SPKR_NUM_SLOTS; si++)
                    {
                        if(driver->spkr.s_status[si] == KEYON && driver->spkr.s_channel[si] == di)
                        {
                            SPKR_Note_Off(driver, di, driver->spkr.s_note[si]);
                        }
                    }
                    return;
                }
                default:
                {
                    return;
                }
            }
        }
        case 0xE0:                                  /* __pitch */
        {
            driver->spkr.midi_pitch_l[di] = d1;
            driver->spkr.midi_pitch_h[di] = d2;
            SPKR_Flag_Updates(driver, di, U_FREQ);
            return;
        }
        case 0x80:
        {
            SPKR_Note_Off(driver, di, d1);          /* __note_off */
            return;
        }
        case 0x90:
        {
            if(di < YAMAHA_MIN_TRUE_CHAN - 1 || di > SPKR_MAX_REC_CHAN - 1)    /* MIN_TRUE_CHAN-1 .. MAX_REC_CHAN-1 */
            {
                return;
            }
            if(d2 == 0)
            {
                SPKR_Note_Off(driver, di, d1);      /* implicit Note Off if velocity==0 */
                return;
            }
            SPKR_Note_On(driver, di, d1, d2);
            return;
        }
        default:
        {
            return;
        }
    }
}
