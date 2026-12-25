/*
    XMIDI.ASM v1.10 -- IBM Audio Interface Library Extended MIDI sound driver shell (John Miles, Miles Design, Inc.)
    ported to C; each function names the .ASM procedure it ports.  ext/ail214/XMIDI.ASM is the reference (gitignored; main checkout).

    Far pointers into the XMIDI image are byte pointers; a sequence handle stays the byte offset into sequence_state[] it was in the
    original (0, 4, ... 28), because callers keep it.  Arithmetic keeps the asm's widths and signedness: words are int16_t/uint16_t,
    dword pairs (_h:_l) are int32_t compared the way the asm's sub/sbb + jcc compares them.
*/
#include "XMIDI_Internal.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* XMIDI.ASM data */
static const uint8_t logged_ctrls[XMIDI_NUM_CONTROLS] = { PART_VOLUME, MODULATION, PANPOT, EXPRESSION, SUSTAIN, PATCH_BANK_SEL, CHAN_LOCK, CHAN_PROTECT, VOICE_PROTECT };
static const int8_t ctrl_default[XMIDI_NUM_CONTROLS] = { 127, 0, 64, 127, 0, 0, 0, 0, 0 };
static const int8_t prg_default[9] = { 68, 48, 95, 78, 41, 3, 110, 122, -1 };   /* (Roland defaults) */

#define DEF_PITCH_L             0x00
#define DEF_PITCH_H             0x40

static void XMIDI_Release_Seq_Internal(struct s_XMIDI_DRIVER * driver, int16_t sequence);


/* ------------------------------------------------------------------------------------------------------------------------------------
    The synth's procedures that XMIDI.ASM calls by name.  The asm INCLUDEs one synth file (YAMAHA.INC or MT32.INC) per build; here the
    build is driver->synth.
------------------------------------------------------------------------------------------------------------------------------------ */

/* send_MIDI_message */
static void Send_MIDI_Message(struct s_XMIDI_DRIVER * driver, uint8_t stat, uint8_t d1, uint8_t d2)
{
    if(driver->synth == XMIDI_SYNTH_MT32)
    {
        MT32_Send_MIDI_Message(driver, stat, d1, d2);
    }
    else if(driver->synth == XMIDI_SYNTH_SPEAKER)
    {
        SPKR_Send_MIDI_Message(driver, stat, d1, d2);
    }
    else
    {
        YAMAHA_Send_MIDI_Message(driver, stat, d1, d2);
    }
}

/* reset_synth */
static void Reset_Synth(struct s_XMIDI_DRIVER * driver)
{
    if(driver->synth == XMIDI_SYNTH_MT32)
    {
        MT32_Reset_Synth(driver);
    }
    else if(driver->synth == XMIDI_SYNTH_SPEAKER)
    {
        SPKR_Reset_Synth(driver);
    }
    else
    {
        YAMAHA_Reset_Synth(driver);
    }
}

/* init_synth */
static void Init_Synth(struct s_XMIDI_DRIVER * driver)
{
    if(driver->synth == XMIDI_SYNTH_MT32)
    {
        MT32_Init_Synth(driver);
    }
    else if(driver->synth == XMIDI_SYNTH_SPEAKER)
    {
        SPKR_Init_Synth(driver);
    }
    else
    {
        YAMAHA_Init_Synth(driver);
    }
}

/* MIN_TRUE_CHAN (2 in every build), MAX_REC_CHAN and MAX_TRUE_CHAN: the synth file's equates, 1-based */
static int16_t Max_Rec_Chan(const struct s_XMIDI_DRIVER * driver)
{
    return (driver->synth == XMIDI_SYNTH_SPEAKER) ? SPKR_MAX_REC_CHAN : YAMAHA_MAX_REC_CHAN;
}

static int16_t Max_True_Chan(const struct s_XMIDI_DRIVER * driver)
{
    return (driver->synth == XMIDI_SYNTH_SPEAKER) ? SPKR_MAX_TRUE_CHAN : YAMAHA_MAX_TRUE_CHAN;
}

/* DEF_SYNTH_VOL */
static int16_t Def_Synth_Vol(const struct s_XMIDI_DRIVER * driver)
{
    return (driver->synth == XMIDI_SYNTH_MT32) ? MT32_DEF_SYNTH_VOL : YAMAHA_DEF_SYNTH_VOL;
}


void XMIDI_Diagnostic(struct s_XMIDI_DRIVER * driver, const char * format, ...)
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

/* sequence_state[] at a handle (a byte offset).  A handle that is not 0, 4, ... 28 makes the asm load a far pointer from outside the
   array ("lds si,sequence_state[si]"); that is reported and treated as an unregistered sequence. */
static struct s_XMIDI_STATE * XMIDI_State(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    if(sequence < 0 || sequence >= XMIDI_NSEQS * 4 || (sequence % 4) != 0)
    {
        XMIDI_Diagnostic(driver, "XMIDI: sequence handle %d is not a sequence_state[] offset; the asm would read a pointer from outside the array", sequence);
        return NULL;
    }
    return driver->sequence_state[sequence / 4];
}

static uint32_t XMIDI_Read_BE32(const uint8_t * p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

/* the variable-length number at *p; *p is left after it (the asm's __calc_VLN loop) */
static uint32_t XMIDI_Read_VLN(const uint8_t ** p)
{
    uint32_t value = 0;
    uint8_t byte;

    for(;;)
    {
        byte = *(*p)++;
        value |= (byte & 0x7F);
        if((byte & 0x80) == 0)
        {
            break;
        }
        value <<= 7;
    }
    return value;
}


/* XMIDI.ASM find_seq: Find FORM SeqNum in IFF CAT/FORM XMID file */
static const uint8_t * XMIDI_Find_Seq(const uint8_t * xmid, int16_t seq_num)
{
    const uint8_t * si = xmid;
    int32_t end_addr;
    uint16_t cx = (uint16_t)(seq_num + 1);         /* look for CXth FORM XMID chunk */

    for(;;)
    {
        if(memcmp(si, "CAT ", 4) != 0 && memcmp(si, "FORM", 4) != 0)
        {
            return NULL;                            /* return failure if not an IFF image */
        }
        if(memcmp(si + 8, "XMID", 4) == 0)
        {
            break;
        }
        si += XMIDI_Read_BE32(si + 4) + 8;          /* find first XMID chunk */
    }

    end_addr = (int32_t)XMIDI_Read_BE32(si + 4) - 5;    /* last byte of all FORMs */

    if(memcmp(si, "FORM", 4) == 0)                 /* if outer header was a FORM, return successfully if CX=1 */
    {
        return (cx == 1) ? si : NULL;
    }

    si += 12;                                       /* index first FORM chunk */
    for(;;)
    {
        if(memcmp(si + 8, "XMID", 4) == 0)         /* is this a FORM XMID? */
        {
            if(--cx == 0)                           /* yes, dec the loop counter... */
            {
                return si;                          /* return pointer to first chunk */
            }
        }
        end_addr -= (int32_t)(XMIDI_Read_BE32(si + 4) + 8);    /* else add length of FORM + 8 and keep looking... */
        if(end_addr < 0)
        {
            return NULL;                            /* ...unless EOF reached */
        }
        si += XMIDI_Read_BE32(si + 4) + 8;
    }
}

/* XMIDI.ASM rewind_seq: Reset sequence pointer and invalidate all state table entries */
static void XMIDI_Rewind_Seq(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    struct s_XMIDI_STATE * si = XMIDI_State(driver, sequence);
    int16_t bx;

    for(bx = 0; bx < XMIDI_FOR_NEST; bx++)
    {
        si->for_loop_cnt[bx] = -1;
    }
    for(bx = XMIDI_NUM_CHANS - 1; bx >= 0; bx--)
    {
        si->chan_map[bx] = (int8_t)bx;
        si->chan_program[bx] = -1;
        si->chan_pitch_l[bx] = -1;
        si->chan_pitch_h[bx] = -1;
        si->chan_indirect[bx] = -1;
    }
    memset(si->chan_controls, 0xFF, sizeof(si->chan_controls));
    for(bx = XMIDI_MAX_NOTES - 1; bx >= 0; bx--)
    {
        si->note_chan[bx] = -1;
    }
    si->cur_callback = -1;
    si->interval_cnt = 0;
    si->note_count = 0;
    si->vol_percent = Def_Synth_Vol(driver);
    si->vol_target = Def_Synth_Vol(driver);
    si->tempo_percent = 100;
    si->tempo_target = 100;
    si->tempo_error = 0;
    si->beat_count = 0;
    si->measure_count = -1;
    si->beat_fraction = 0;
    si->time_fraction = 0;
    si->time_numerator = 4;                         /* default to 4/4 time */
    si->time_per_beat = 0x007A1200;                 /* default to 500000 us/beat*16 (120 beats/min) */
}

/* XMIDI.ASM flush_channel_notes: Turn all sequences' notes off in a given channel */
static void XMIDI_Flush_Channel_Notes(struct s_XMIDI_DRIVER * driver, uint8_t chan)
{
    int16_t handle = 0;
    int16_t seqcnt = driver->sequence_count;
    struct s_XMIDI_STATE * si;
    int16_t bx;
    uint8_t phys;

    while(seqcnt != 0)                              /* for all sequences.... */
    {
        si = XMIDI_State(driver, handle);
        handle += 4;
        if(si == NULL)
        {
            continue;                               /* (sequence not registered) */
        }
        if(si->note_count != 0)                     /* no notes on, don't bother looking */
        {
            for(bx = 0; bx < XMIDI_MAX_NOTES; bx++) /* check note queue for active notes */
            {
                if((uint8_t)si->note_chan[bx] == chan)
                {
                    si->note_chan[bx] = -1;
                    phys = (uint8_t)si->chan_map[chan];    /* translate logical to physical channel */
                    driver->active_notes[phys]--;   /* dec # of active notes in channel */
                    Send_MIDI_Message(driver, (uint8_t)(phys | 0x80), (uint8_t)si->note_num[bx], 0);    /* send MIDI Note Off message */
                    si->note_count--;
                }
            }
        }
        seqcnt--;
    }
}

/* XMIDI.ASM flush_note_queue: Turn all queued notes off */
static void XMIDI_Flush_Note_Queue(struct s_XMIDI_DRIVER * driver, struct s_XMIDI_STATE * si)
{
    int16_t bx;
    uint8_t phys;

    for(bx = 0; bx < XMIDI_MAX_NOTES; bx++)         /* check note queue for active notes */
    {
        if(si->note_chan[bx] == -1)
        {
            continue;
        }
        phys = (uint8_t)si->chan_map[(uint8_t)si->note_chan[bx]];  /* translate logical to physical channel */
        si->note_chan[bx] = -1;
        driver->active_notes[phys]--;               /* dec # of active notes in channel */
        Send_MIDI_Message(driver, (uint8_t)(phys | 0x80), (uint8_t)si->note_num[bx], 0);    /* send MIDI Note Off message */
    }
    si->note_count = 0;
}

/* XMIDI.ASM reset_sequence: Abandon all sequence-owned resources */
static void XMIDI_Reset_Sequence(struct s_XMIDI_DRIVER * driver, struct s_XMIDI_STATE * si)
{
    int16_t di;

    for(di = 0; di < XMIDI_NUM_CHANS; di++)
    {
        if(si->chan_controls[CTRL_LOG_SUS + di] >= 64)
        {
            driver->global_controls[CTRL_LOG_SUS + di] = 0;
            Send_MIDI_Message(driver, (uint8_t)(di | 0xB0), SUSTAIN, 0);
        }
        if(si->chan_controls[CTRL_LOG_C_LOCK + di] >= 64)
        {
            XMIDI_Flush_Channel_Notes(driver, (uint8_t)di);
            XMIDI_Release_Channel(driver, (int16_t)((uint8_t)si->chan_map[di] + 1));
            si->chan_map[di] = (int8_t)di;
        }
        if(si->chan_controls[CTRL_LOG_C_PROT + di] >= 64)
        {
            driver->lock_status[di] &= 0xBF;
        }
        if(si->chan_controls[CTRL_LOG_V_PROT + di] >= 64)
        {
            Send_MIDI_Message(driver, (uint8_t)(di | 0xB0), VOICE_PROTECT, 0);
        }
    }
}

static int16_t XMIDI_Control(struct s_XMIDI_DRIVER * driver, struct s_XMIDI_STATE * si, uint8_t chan, uint8_t con, uint8_t val);

/* XMIDI.ASM restore_sequence: Reassert all "owned" controls */
static void XMIDI_Restore_Sequence(struct s_XMIDI_DRIVER * driver, struct s_XMIDI_STATE * si)
{
    int16_t di;
    int16_t ax;
    int16_t con;
    uint8_t ctrl;
    int16_t index;
    int8_t value;

    for(di = 0; di < XMIDI_NUM_CHANS; di++)         /* re-lock any channels formerly locked by CHAN_LOCK controllers */
    {
        value = si->chan_controls[CTRL_LOG_C_LOCK + di];
        if(value == -1 || value < 64)
        {
            continue;
        }
        ax = (int16_t)(XMIDI_Lock_Channel(driver) - 1);    /* lock new channel and map to current channel in sequence */
        if(ax == -1)
        {
            ax = di;
        }
        si->chan_map[di] = (int8_t)ax;
    }

    for(con = 0; con < XMIDI_NUM_CONTROLS; con++)   /* re-establish all logged controller values */
    {
        ctrl = logged_ctrls[con];
        if(ctrl == CHAN_LOCK)
        {
            continue;                               /* (except channel locks, which were done above) */
        }
        index = (uint8_t)driver->ctrl_hash[ctrl];
        for(di = 0; di < XMIDI_NUM_CHANS; di++)
        {
            value = si->chan_controls[di + index];
            if(value == -1)
            {
                continue;
            }
            XMIDI_Control(driver, si, (uint8_t)di, ctrl, (uint8_t)value);
        }
    }

    for(di = 0; di < XMIDI_NUM_CHANS; di++)         /* restore pitch/program # values */
    {
        if(si->chan_pitch_l[di] != -1 && si->chan_pitch_h[di] != -1)
        {
            Send_MIDI_Message(driver, (uint8_t)((uint8_t)si->chan_map[di] | 0xE0), (uint8_t)si->chan_pitch_l[di], (uint8_t)si->chan_pitch_h[di]);
        }
        if(si->chan_program[di] != -1)
        {
            Send_MIDI_Message(driver, (uint8_t)((uint8_t)si->chan_map[di] | 0xC0), (uint8_t)si->chan_program[di], 0);
        }
    }
}

/* XMIDI.ASM XMIDI_volume: Send updated volume control messages */
static void XMIDI_Volume(struct s_XMIDI_DRIVER * driver, struct s_XMIDI_STATE * si)
{
    int16_t bx;
    uint16_t ax;

    for(bx = 0; bx < XMIDI_NUM_CHANS; bx++)
    {
        if(si->chan_controls[CTRL_LOG_PV + bx] == -1)
        {
            continue;
        }
        ax = (uint16_t)(((uint32_t)(uint8_t)si->chan_controls[CTRL_LOG_PV + bx] * (uint16_t)si->vol_percent) / 100);   /* else get scaled volume value */
        if(ax >= 127)
        {
            ax = 127;
        }
        driver->global_controls[CTRL_LOG_PV + bx] = (int8_t)ax;    /* update global controller shadow */
        if((driver->lock_status[bx] & 0x80) != 0)
        {
            continue;                               /* (logical channel locked) */
        }
        Send_MIDI_Message(driver, (uint8_t)((uint8_t)si->chan_map[bx] | 0xB0), PART_VOLUME, (uint8_t)ax);  /* send the new volume value */
    }
}

/* XMIDI.ASM XMIDI_control: Process XMIDI Control Change message; returns the event size (3) */
static int16_t XMIDI_Control(struct s_XMIDI_DRIVER * driver, struct s_XMIDI_STATE * si, uint8_t chan, uint8_t con, uint8_t val)
{
    uint8_t dl = val;                               /* DX=value */
    int8_t hash;
    int16_t bx;
    int16_t ax;
    uint16_t scaled;

    if(si->chan_indirect[chan] != -1)               /* no indirection pending, continue */
    {
        bx = (uint8_t)si->chan_indirect[chan];
        si->chan_indirect[chan] = -1;
        if(si->ctrl_ptr == NULL)                    /* else get value from controller table */
        {
            XMIDI_Diagnostic(driver, "XMIDI_Control: INDIRECT_C_PFX with no controller table (the asm reads the far pointer 0:0); using 0");
            dl = 0;
        }
        else
        {
            dl = si->ctrl_ptr[bx];
        }
    }

    hash = driver->ctrl_hash[con];
    if(hash != -1)                                  /* (not loggable) */
    {
        bx = (int16_t)((uint8_t)hash + chan);       /* copy controller value to state tables */
        driver->global_controls[bx] = (int8_t)dl;
        si->chan_controls[bx] = (int8_t)dl;
    }

    switch(con)                                     /* handle sequence-specific controllers */
    {
        case PART_VOLUME:                           /* __scale_volume */
        {
            if(si->vol_percent != 100)              /* 100% volume, don't scale */
            {
                scaled = (uint16_t)(((uint32_t)dl * (uint16_t)si->vol_percent) / 100); /* else get scaled volume value */
                if(scaled >= 127)
                {
                    scaled = 127;
                }
                dl = (uint8_t)scaled;
                driver->global_controls[CTRL_LOG_PV + chan] = (int8_t)dl;
            }
        } break;
        case CLEAR_BEAT_BAR:                        /* __clear_cntrs */
        {
            si->beat_count = 0;
            si->measure_count = 0;
            si->beat_fraction = 0;
            si->beat_fraction -= si->time_fraction;
            return 3;
        } break;
        case CALLBACK_TRIG:                         /* __callback */
        {
            si->cur_callback = dl;
            if(driver->trigger_fn != NULL)          /* (callback functions disabled) */
            {
                driver->trigger_fn(driver->user, si->seq_handle, dl);
            }
            return 3;
        } break;
        case FOR_LOOP:                              /* __for_loop: get index of available loop counter */
        {
            for(bx = 0; bx < XMIDI_FOR_NEST; bx++)
            {
                if(si->for_loop_cnt[bx] == -1)
                {
                    si->for_loop_cnt[bx] = dl;
                    si->for_ptrs[bx] = si->evnt_ptr;    /* (NEXT controller will skip FOR) */
                    break;
                }
            }
            return 3;
        } break;
        case NEXT_LOOP:                             /* __next_loop */
        {
            if((int8_t)dl < 64)                     /* BREAK controller (value < 64)? yes, ignore and continue */
            {
                return 3;
            }
            for(bx = XMIDI_FOR_NEST - 1; bx >= 0; bx--)     /* else get index of inner loop counter */
            {
                if(si->for_loop_cnt[bx] != -1)
                {
                    break;
                }
            }
            if(bx < 0)
            {
                return 3;
            }
            if(si->for_loop_cnt[bx] != 0)           /* FOR value 0 = infinite loop */
            {
                if(--si->for_loop_cnt[bx] == 0)
                {
                    si->for_loop_cnt[bx] = -1;      /* remove loop from list if dec'd to 0 */
                    return 3;
                }
            }
            si->evnt_ptr = si->for_ptrs[bx];        /* __do_loop */
            return 3;
        } break;
        case CHAN_PROTECT:                          /* __chan_prot */
        {
            driver->lock_status[chan] |= 0x40;
            if((int8_t)dl < 64)
            {
                driver->lock_status[chan] &= 0xBF;
            }
            return 3;
        } break;
        case CHAN_LOCK:                             /* __chan_lock */
        {
            if((int8_t)dl >= 64)
            {
                ax = (int16_t)(XMIDI_Lock_Channel(driver) - 1);    /* lock new channel and map to current channel in sequence */
                if(ax == -1)
                {
                    ax = chan;
                }
                si->chan_map[chan] = (int8_t)ax;
            }
            else                                    /* __unlock: release and unmap locked channel */
            {
                XMIDI_Flush_Channel_Notes(driver, chan);
                XMIDI_Release_Channel(driver, (int16_t)((uint8_t)si->chan_map[chan] + 1));
                si->chan_map[chan] = (int8_t)chan;
            }
            return 3;
        } break;
        case INDIRECT_C_PFX:                        /* __indirect */
        {
            si->chan_indirect[chan] = (int8_t)dl;
            return 3;
        } break;
        default:
        {
        } break;
    }

    /* __send */
    if((driver->lock_status[chan] & 0x80) == 0)     /* (logical channel locked) */
    {
        Send_MIDI_Message(driver, (uint8_t)((uint8_t)si->chan_map[chan] | 0xB0), con, dl);  /* send the controller value */
    }
    return 3;                                       /* return total event size */
}

/* XMIDI.ASM XMIDI_note_on: Turn XMIDI note on, add to note queue; returns the size of the Note On event */
static int16_t XMIDI_Note_On(struct s_XMIDI_DRIVER * driver, struct s_XMIDI_STATE * si)
{
    const uint8_t * di = si->evnt_ptr;              /* retrieve event data pointer */
    uint8_t chan = di[0] & 0x0F;                    /* AL=channel, AH=note # */
    uint8_t note = di[1];
    uint8_t vel = di[2];                            /* AL=velocity */
    const uint8_t * p = di + 3;
    uint32_t duration;                              /* DX:BX = duration in q-intervals */
    int16_t len;
    int16_t slot;
    uint8_t phys;

    duration = XMIDI_Read_VLN(&p);                  /* get VLN duration value in DX:AX */
    len = (int16_t)(p - di);                        /* get length of entire event */

    if((driver->lock_status[chan] & 0x80) != 0)
    {
        return len;                                 /* (logical channel locked) */
    }

    for(slot = 0; slot < XMIDI_MAX_NOTES; slot++)   /* scan the note queue for an empty slot */
    {
        if(si->note_chan[slot] == -1)
        {
            break;
        }
    }
    if(slot < XMIDI_MAX_NOTES)
    {
        si->note_count++;                           /* else bump note counter... */
    }
    else
    {
        slot = 0;                                   /* overwrite entry 0 if queue full */
        XMIDI_Diagnostic(driver, "XMIDI_Note_On: note queue full; entry 0 (chan %d note %d) overwritten, as AIL does", si->note_chan[0], si->note_num[0]);
    }

    si->note_chan[slot] = (int8_t)chan;             /* log the note's channel and key # */
    si->note_num[slot] = (int8_t)note;
    si->note_time[slot] = (int32_t)(duration - 1);  /* log the note's duration (predecrement: note queue watches for negative durations) */

    phys = (uint8_t)si->chan_map[chan];             /* translate logical to physical channel */
    driver->active_notes[phys]++;                   /* inc # of notes in channel */
    Send_MIDI_Message(driver, (uint8_t)(phys | 0x90), note, vel);   /* turn the note on */

    return len;                                     /* return event length */
}

/* XMIDI.ASM XMIDI_meta: XMIDI meta-event interpreter; returns the total event length */
static int16_t XMIDI_Meta(struct s_XMIDI_DRIVER * driver, struct s_XMIDI_STATE * si)
{
    const uint8_t * bx = si->evnt_ptr;              /* get offset of status byte */
    uint8_t event_type = bx[1];
    const uint8_t * di = bx + 2;                    /* adjust for type and status bytes */
    uint32_t length;
    int16_t event_len;
    int16_t cx;
    uint32_t fraction;

    length = XMIDI_Read_VLN(&di);                   /* get variable-length number */
    event_len = (int16_t)(length + (uint32_t)(di - bx));   /* add size of header to data length to determine overall event length */

    switch(event_type)
    {
        case 0x2F:                                  /* __end_sequence */
        {
            XMIDI_Reset_Sequence(driver, si);
            si->status = XMIDI_SEQ_DONE;
            if(si->post_release != 0)               /* release-on-completion pending? */
            {
                XMIDI_Release_Seq_Internal(driver, driver->current_handle);
            }
        } break;
        case 0x58:                                  /* __time_sig */
        {
            si->time_numerator = di[0];
            cx = (int16_t)(di[1] - 2);
            if(cx < 0)                              /* (jae: the denominator power is 0 or 1) */
            {
                fraction = (uint32_t)XMIDI_QUANT_TIME_16 >> (-cx);
            }
            else                                    /* __do_mult */
            {
                fraction = (uint32_t)XMIDI_QUANT_TIME_16 * (uint32_t)(uint16_t)(1 << cx);
            }
            si->time_fraction = (int32_t)fraction;  /* __end_calc */
            si->beat_fraction = 0;
            si->beat_fraction -= si->time_fraction;
            si->beat_count = 0;
            si->measure_count++;
        } break;
        case 0x51:                                  /* __set_tempo */
        {
            si->time_per_beat = (int32_t)((((uint32_t)di[0] << 16) | ((uint32_t)di[1] << 8) | (uint32_t)di[2]) << 4);
        } break;
        default:
        {
        } break;
    }
    return event_len;                               /* return total event length */
}

/* XMIDI.ASM XMIDI_sysex: XMIDI System Exclusive interpreter (the YAMAHA build defines no send_MIDI_sysex, MT32.INC does); returns the event
   length */
static int16_t XMIDI_Sysex(struct s_XMIDI_DRIVER * driver, struct s_XMIDI_STATE * si)
{
    const uint8_t * bx = si->evnt_ptr;              /* get offset of type byte */
    const uint8_t * di = bx + 1;                    /* adjust for type (F0 | F7) byte */
    uint32_t length;

    length = XMIDI_Read_VLN(&di);                   /* get variable-length number */
    if(driver->synth == XMIDI_SYNTH_MT32)           /* IFDEF send_MIDI_sysex */
    {
        MT32_Send_MIDI_Sysex(driver, di, bx[0], (uint16_t)length);
    }
    return (int16_t)(length + (uint32_t)(di - bx)); /* add size of header (type + len) to data length */
}


/* ------------------------------------------------------------------------------------------------------------------------------------
    Public (API-accessible) procedures
------------------------------------------------------------------------------------------------------------------------------------ */

/* XMIDI.ASM serve_driver: Periodic driver service routine (QUANT_RATE = 120 calls/second) */
void XMIDI_Serve_Driver(struct s_XMIDI_DRIVER * driver)
{
    int16_t seqcnt;
    struct s_XMIDI_STATE * si;
    int16_t ax;
    int32_t fraction;
    int16_t scan;
    int16_t di;
    int16_t count;
    uint8_t status;
    uint8_t channel;
    uint8_t phys;
    uint8_t d1;
    uint8_t d2;
    int32_t accum;
    int16_t percent;
    int16_t target;

    if(driver->service_active != 0)                 /* OK to interrupt foreground process? */
    {
        return;                                     /* no */
    }
    driver->service_active++;                       /* __do_service */

    driver->current_handle = -4;                    /* for all sequences.... */
    seqcnt = driver->sequence_count;

    while(seqcnt != 0)
    {
        driver->current_handle += 4;                /* __for_seq */
        si = XMIDI_State(driver, driver->current_handle);
        if(si == NULL)
        {
            continue;                               /* (sequence not registered) */
        }
        if(si->status == XMIDI_SEQ_PLAYING)         /* (sequence not playing) */
        {
            si->tempo_error = (int16_t)(si->tempo_error + si->tempo_percent);
            ax = (int16_t)(si->tempo_error - 100);
            while(ax >= 0)                          /* __rep_interval */
            {
                si->tempo_error = ax;

                /* __do_queue: check note queue for expired notes */
                if(si->note_count != 0)
                {
                    for(scan = 0; scan < XMIDI_MAX_NOTES; scan++)
                    {
                        if(si->note_chan[scan] == -1)
                        {
                            continue;
                        }
                        si->note_time[scan] -= 1;
                        if(si->note_time[scan] >= 0)
                        {
                            continue;               /* not yet expired, keep searching */
                        }
                        channel = (uint8_t)si->note_chan[scan];    /* else mark note entry as "free" */
                        si->note_chan[scan] = -1;
                        phys = (uint8_t)si->chan_map[channel];      /* translate logical to physical channel */
                        driver->active_notes[phys]--;   /* dec # of active notes in channel */
                        Send_MIDI_Message(driver, (uint8_t)(phys | 0x80), (uint8_t)si->note_num[scan], 0);  /* send MIDI Note Off message */
                        si->note_count--;
                        if(si->note_count == 0)
                        {
                            break;                  /* else return to interval loop */
                        }
                        if(scan == XMIDI_MAX_NOTES - 1)
                        {
                            /* the asm resumes "repe scasb" with CX = 0, which compares nothing and leaves ZF from "dec note_count" (clear), so
                               it treats entry 31 as found a second time: it decrements its time and, the entry now being free (-1), would index
                               chan_map[255] past the channel map.  Not reproduced: reported instead. */
                            XMIDI_Diagnostic(driver, "XMIDI_Serve_Driver: note queue entry 31 expired with notes still queued -- AIL's rescan quirk not reproduced");
                        }
                    }
                }

                /* __end_queue */
                si->interval_cnt--;
                if(si->interval_cnt <= 0)           /* next interval ready, play it */
                {
                    for(;;)                         /* __get_event */
                    {
                        status = si->evnt_ptr[0];   /* AL = channel/status */
                        if(status < 128)            /* XMIDI interval count? */
                        {
                            si->evnt_ptr += 1;      /* __new_interval: yes, store it and continue */
                            si->interval_cnt = status;
                            break;
                        }
                        channel = status & 0x0F;    /* BX = logical channel */
                        d1 = si->evnt_ptr[1];       /* CL = data byte 1 */
                        d2 = si->evnt_ptr[2];       /* DL = data byte 2 */
                        status &= 0xF0;             /* AX = status */

                        if(status >= 0xF0)          /* __sys */
                        {
                            di = (channel == 0x0F) ? XMIDI_Meta(driver, si) : XMIDI_Sysex(driver, si);
                        }
                        else if(status >= 0xE0)     /* __pitch_wheel */
                        {
                            si->chan_pitch_l[channel] = (int8_t)d1;
                            si->chan_pitch_h[channel] = (int8_t)d2;
                            driver->global_pitch_l[channel] = (int8_t)d1;
                            driver->global_pitch_h[channel] = (int8_t)d2;
                            di = 3;
                            if((driver->lock_status[channel] & 0x80) == 0)
                            {
                                Send_MIDI_Message(driver, (uint8_t)(status | (uint8_t)si->chan_map[channel]), d1, d2);
                            }
                        }
                        else if(status >= 0xD0)
                        {
                            di = 2;
                            if((driver->lock_status[channel] & 0x80) == 0)
                            {
                                Send_MIDI_Message(driver, (uint8_t)(status | (uint8_t)si->chan_map[channel]), d1, d2);
                            }
                        }
                        else if(status >= 0xC0)     /* __prg_change */
                        {
                            si->chan_program[channel] = (int8_t)d1;
                            driver->global_program[channel] = (int8_t)d1;
                            di = 2;
                            if((driver->lock_status[channel] & 0x80) == 0)
                            {
                                Send_MIDI_Message(driver, (uint8_t)(status | (uint8_t)si->chan_map[channel]), d1, d2);
                            }
                        }
                        else if(status >= 0xB0)     /* __ctrl_change */
                        {
                            XMIDI_Control(driver, si, channel, d1, d2);
                            di = 3;
                        }
                        else if(status >= 0xA0)
                        {
                            di = 3;
                            if((driver->lock_status[channel] & 0x80) == 0)
                            {
                                Send_MIDI_Message(driver, (uint8_t)(status | (uint8_t)si->chan_map[channel]), d1, d2);
                            }
                        }
                        else
                        {
                            di = XMIDI_Note_On(driver, si);
                        }

                        si->evnt_ptr += di;         /* __end_event */
                        if(si->status != XMIDI_SEQ_PLAYING)
                        {
                            break;
                        }
                    }
                    if(si->status != XMIDI_SEQ_PLAYING)
                    {
                        goto next_seq;              /* __end_sequence: jmp __next_seq */
                    }
                }

                /* __end_events */
                fraction = si->beat_fraction + si->time_fraction;
                if(
                    (int16_t)(fraction >> 16) > (int16_t)(si->time_per_beat >> 16) ||
                    (
                        (int16_t)(fraction >> 16) == (int16_t)(si->time_per_beat >> 16) &&
                        (int16_t)fraction >= (int16_t)si->time_per_beat    /* the low words compare signed: "cmp ax,...l / jge" */
                    )
                )
                {
                    fraction -= si->time_per_beat;  /* __new_beat */
                    si->beat_count++;
                    if((uint16_t)si->beat_count >= (uint16_t)si->time_numerator)
                    {
                        si->beat_count = 0;
                        si->measure_count++;
                    }
                }
                si->beat_fraction = fraction;       /* __same_beat */

                ax = (int16_t)(si->tempo_error - 100);
            }

            /* __chk_t_grad */
            if(si->tempo_percent != si->tempo_target)
            {
                /* __tempo_grad: CX = total tempo change/tick */
                accum = si->tempo_accum + (XMIDI_QUANT_TIME / 100);
                count = -1;
                do
                {
                    count++;
                    si->tempo_accum = accum;
                    accum -= si->tempo_period;
                } while(accum >= 0);
                if(count != 0)                      /* (no change this tick) */
                {
                    target = si->tempo_target;
                    percent = si->tempo_percent;
                    if(percent < target)            /* the flags of "cmp tempo_percent,tempo_target", kept by pushf / POP_F */
                    {
                        percent = (int16_t)(percent + count);   /* __add_tempo */
                        if(percent > target)
                        {
                            percent = target;
                        }
                    }
                    else
                    {
                        percent = (int16_t)(percent - count);
                        if(percent < target)
                        {
                            percent = target;
                        }
                    }
                    si->tempo_percent = percent;    /* __set_tempo */
                }
            }

            /* __chk_v_grad */
            if(si->vol_percent != si->vol_target)
            {
                /* __volume_grad: CX = total vol change/tick */
                accum = si->vol_accum + (XMIDI_QUANT_TIME / 100);
                count = -1;
                do
                {
                    count++;
                    si->vol_accum = accum;
                    accum -= si->vol_period;
                } while(accum >= 0);
                if(count != 0)                      /* (no change this tick) */
                {
                    target = si->vol_target;
                    percent = si->vol_percent;
                    if(percent < target)
                    {
                        percent = (int16_t)(percent + count);   /* __add_vol */
                        if(percent > target)
                        {
                            percent = target;
                        }
                    }
                    else
                    {
                        percent = (int16_t)(percent - count);
                        if(percent < target)
                        {
                            percent = target;
                        }
                    }
                    si->vol_percent = percent;      /* __set_vol */
                    XMIDI_Volume(driver, si);
                }
            }
        }
next_seq:
        seqcnt--;                                   /* __next_seq */
    }

    if(driver->synth == XMIDI_SYNTH_SPEAKER)        /* __end_seqs: IFDEF serve_synth -- only SPKR.INC (EMULATE_MOD) defines one */
    {
        SPKR_Serve_Synth(driver);                   /* update synthesizer hardware regs and time-variant effects, if applicable */
    }
    driver->service_active--;
}

void XMIDI_Driver_Create(struct s_XMIDI_DRIVER * driver, enum e_XMIDI_SYNTH synth, XMIDI_Write_Register_Fn write_register_fn, XMIDI_Diagnostic_Fn diagnostic_fn, void * user)
{
    /* the loaded driver image: its uninitialized ("dup (?)") data assembles to zeros in the .ADV, and the release binaries carry those zeros */
    memset(driver, 0, sizeof(*driver));
    driver->synth = synth;
    driver->write_register_fn = write_register_fn;
    driver->diagnostic_fn = diagnostic_fn;
    driver->user = user;
    driver->num_voices = (synth == XMIDI_SYNTH_YMF262) ? 18 : 9;
    driver->num_slots = (synth == XMIDI_SYNTH_YMF262) ? 20 : 16;
}

void XMIDI_Driver_Set_Speaker_Out(struct s_XMIDI_DRIVER * driver, XMIDI_Speaker_Fn speaker_fn)
{
    driver->speaker_fn = speaker_fn;
}

void XMIDI_Driver_Set_MIDI_Out(struct s_XMIDI_DRIVER * driver, XMIDI_Send_Byte_Fn send_byte_fn, XMIDI_Sysex_Wait_Fn sysex_wait_fn)
{
    driver->send_byte_fn = send_byte_fn;
    driver->sysex_wait_fn = sysex_wait_fn;
}

/* YAMAHA.INC / MT32.INC describe_driver: the DDT's data_suffix -- the Global Timbre Library file is "FAT." plus this */
const char * XMIDI_Describe_Driver_Data_Suffix(const struct s_XMIDI_DRIVER * driver)
{
    if(driver->synth == XMIDI_SYNTH_MT32)
    {
        return "MT";
    }
    if(driver->synth == XMIDI_SYNTH_SPEAKER)
    {
        return "";                                  /* No Global Timbre Library used */
    }
    return (driver->synth == XMIDI_SYNTH_YMF262) ? "OPL" : "AD";
}

/* XMIDI.ASM init_driver */
void XMIDI_Init_Driver(struct s_XMIDI_DRIVER * driver)
{
    int16_t si;
    int16_t di;
    int16_t index;
    uint8_t ctrl;
    int8_t value;

    driver->service_active = 0;
    driver->sequence_count = 0;

    memset(driver->global_controls, 0xFF, sizeof(driver->global_controls));    /* global_shadow: GLOBAL_SIZE bytes of -1 */
    memset(driver->global_program, 0xFF, sizeof(driver->global_program));
    memset(driver->global_pitch_l, 0xFF, sizeof(driver->global_pitch_l));
    memset(driver->global_pitch_h, 0xFF, sizeof(driver->global_pitch_h));
    memset(driver->ctrl_hash, 0xFF, sizeof(driver->ctrl_hash));
    memset(driver->sequence_state, 0, sizeof(driver->sequence_state));
    memset(driver->lock_status, 0, sizeof(driver->lock_status));
    memset(driver->active_notes, 0, sizeof(driver->active_notes));

    for(si = 0; si < XMIDI_NUM_CONTROLS; si++)      /* create fast lookup table for XMIDI controller address offsets */
    {
        driver->ctrl_hash[logged_ctrls[si]] = (int8_t)(si * XMIDI_NUM_CHANS);
    }

    /* set_IO_parms: no I/O ports here */
    /* reset_interface, init_interface (MPU401.INC): MPU-401 commands, not MIDI data -- nothing to send here */
    Reset_Synth(driver);
    Init_Synth(driver);
    driver->trigger_fn = NULL;                      /* cancel_callback */

    for(si = 0; si <= XMIDI_NUM_CONTROLS - 1; si++) /* init MIDI/XMIDI controllers to nominal default values */
    {
        value = ctrl_default[si];
        if(value == -1)
        {
            continue;
        }
        ctrl = logged_ctrls[si];
        index = (uint8_t)driver->ctrl_hash[ctrl];
        for(di = YAMAHA_MIN_TRUE_CHAN - 1; di <= Max_Rec_Chan(driver) - 1; di++)
        {
            driver->global_controls[index + di] = value;
            Send_MIDI_Message(driver, (uint8_t)(di | 0xB0), ctrl, (uint8_t)value);
        }
    }

    if(driver->synth == XMIDI_SYNTH_MT32)           /* IFDEF sysex_wait */
    {
        MT32_Sysex_Wait(driver, 10);                /* wait for FIFO to empty if necessary */
    }

    for(di = YAMAHA_MIN_TRUE_CHAN - 1; di <= Max_Rec_Chan(driver) - 1; di++)    /* init pitch/programs */
    {
        driver->global_pitch_l[di] = DEF_PITCH_L;
        driver->global_pitch_h[di] = DEF_PITCH_H;
        Send_MIDI_Message(driver, (uint8_t)(di | 0xE0), DEF_PITCH_L, DEF_PITCH_H);
        value = prg_default[di - (YAMAHA_MIN_TRUE_CHAN - 1)];
        if(value == -1)
        {
            continue;
        }
        driver->global_program[di] = value;
        Send_MIDI_Message(driver, (uint8_t)(di | 0xC0), (uint8_t)value, 0);
    }

    if(driver->synth == XMIDI_SYNTH_MT32)           /* IFDEF sysex_wait */
    {
        MT32_Sysex_Wait(driver, 10);                /* wait for FIFO to empty if necessary */
    }

    driver->init_ok = 1;
}

/* XMIDI.ASM shutdown_driver */
void XMIDI_Shutdown_Driver(struct s_XMIDI_DRIVER * driver, const char * sign_off)
{
    int16_t handle = 0;
    int16_t seqcnt;
    int16_t di;

    if(driver->init_ok == 0)
    {
        return;
    }
    seqcnt = driver->sequence_count;
    while(seqcnt != 0)                              /* for all sequences.... */
    {
        di = handle;
        handle += 4;
        if(XMIDI_State(driver, di) == NULL)
        {
            continue;                               /* (sequence not registered) */
        }
        XMIDI_Stop_Seq(driver, di);
        XMIDI_Release_Seq(driver, di);
        seqcnt--;
    }
    Reset_Synth(driver);                            /* __shutdown */
    if(driver->synth == XMIDI_SYNTH_MT32)
    {
        MT32_Write_Display(driver, sign_off);       /* IFDEF write_display; reset_interface: an MPU-401 command */
    }
    else if(driver->synth != XMIDI_SYNTH_SPEAKER)   /* (SPKR.INC: no shutdown_synth, no write_display) */
    {
        YAMAHA_Shutdown_Synth(driver);              /* IFDEF shutdown_synth */
    }
    driver->init_ok = 0;
}

/* XMIDI.ASM get_state_size */
uint16_t XMIDI_Get_State_Size(void)
{
    return (uint16_t)sizeof(struct s_XMIDI_STATE);
}

/* XMIDI.ASM register_seq: Initialize sequence state table and return sequence handle */
int16_t XMIDI_Register_Seq(struct s_XMIDI_DRIVER * driver, const uint8_t * xmid, int16_t num, struct s_XMIDI_STATE * state, const uint8_t * ctrl)
{
    int16_t handle;
    const uint8_t * di;
    uint32_t chunk_len;

    for(handle = 0; handle < XMIDI_NSEQS * 4; handle += 4)  /* look for an unused sequence handle */
    {
        if(XMIDI_State(driver, handle) == NULL)
        {
            break;
        }
    }
    if(handle == XMIDI_NSEQS * 4)
    {
        return -1;                                  /* no sequence handles available... return failure */
    }

    di = XMIDI_Find_Seq(xmid, num);
    if(di == NULL)
    {
        return -1;                                  /* sequence not found, exit... */
    }

    driver->sequence_state[handle / 4] = state;
    state->timb = NULL;
    state->rbrn = NULL;
    state->evnt = NULL;

    chunk_len = 12;                                 /* else skip FORM <len> XMID header */
    for(;;)                                         /* __log_chunk */
    {
        di += chunk_len;
        chunk_len = XMIDI_Read_BE32(di + 4) + 8;
        if(memcmp(di, "TIMB", 4) == 0)              /* TIMB = list of required timbres (optional) */
        {
            state->timb = di;
            continue;
        }
        if(memcmp(di, "RBRN", 4) == 0)              /* RBRN = list of branch points (optional) */
        {
            state->rbrn = di;
            continue;
        }
        if(memcmp(di, "EVNT", 4) == 0)              /* EVNT = MIDI event list (mandatory; must be last chunk in sequence) */
        {
            break;
        }
    }

    state->seq_handle = handle;
    state->evnt = di;
    state->ctrl_ptr = ctrl;
    state->post_release = 0;
    state->seq_started = 0;
    state->status = XMIDI_SEQ_STOPPED;
    driver->sequence_count++;
    XMIDI_Rewind_Seq(driver, handle);
    return handle;
}

static void XMIDI_Release_Seq_Internal(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    struct s_XMIDI_STATE * state;

    if(sequence == -1)
    {
        return;
    }
    state = XMIDI_State(driver, sequence);
    if(state == NULL)
    {
        return;
    }
    if(state->status == XMIDI_SEQ_PLAYING)
    {
        state->post_release = 1;
        return;
    }
    driver->sequence_state[sequence / 4] = NULL;    /* __release */
    driver->sequence_count--;
}

/* XMIDI.ASM release_seq */
void XMIDI_Release_Seq(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    XMIDI_Release_Seq_Internal(driver, sequence);
}

/* XMIDI.ASM start_seq */
void XMIDI_Start_Seq(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    struct s_XMIDI_STATE * si;

    if(sequence == -1)
    {
        return;
    }
    si = XMIDI_State(driver, sequence);
    if(si == NULL)
    {
        return;
    }
    if(si->status == XMIDI_SEQ_PLAYING)
    {
        XMIDI_Stop_Seq(driver, sequence);
    }
    XMIDI_Rewind_Seq(driver, sequence);             /* __start */
    si->evnt_ptr = si->evnt + 8;
    si->status = XMIDI_SEQ_PLAYING;
    si->seq_started = 1;
}

/* XMIDI.ASM stop_seq */
void XMIDI_Stop_Seq(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    struct s_XMIDI_STATE * si;

    if(sequence == -1)
    {
        return;
    }
    si = XMIDI_State(driver, sequence);
    if(si == NULL || si->status != XMIDI_SEQ_PLAYING)
    {
        return;
    }
    XMIDI_Flush_Note_Queue(driver, si);
    XMIDI_Reset_Sequence(driver, si);
    si->status = XMIDI_SEQ_STOPPED;
}

/* XMIDI.ASM resume_seq */
void XMIDI_Resume_Seq(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    struct s_XMIDI_STATE * si;

    if(sequence == -1)
    {
        return;
    }
    si = XMIDI_State(driver, sequence);
    if(si == NULL || si->status != XMIDI_SEQ_STOPPED || si->seq_started == 0)
    {
        return;
    }
    XMIDI_Restore_Sequence(driver, si);
    si->status = XMIDI_SEQ_PLAYING;
}

/* XMIDI.ASM get_seq_status */
int16_t XMIDI_Get_Seq_Status(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    struct s_XMIDI_STATE * si;

    if(sequence == -1)
    {
        return -1;
    }
    si = XMIDI_State(driver, sequence);
    return (si == NULL) ? 0 : si->status;
}

/* XMIDI.ASM branch_index */
void XMIDI_Branch_Index(struct s_XMIDI_DRIVER * driver, int16_t sequence, uint8_t marker)
{
    struct s_XMIDI_STATE * si;
    const uint8_t * di;
    uint16_t cx;
    uint32_t offset;
    int16_t bx;

    if(sequence == -1)
    {
        return;
    }
    si = XMIDI_State(driver, sequence);
    if(si->rbrn == NULL)
    {
        return;                                     /* no branch points, exit */
    }
    di = si->rbrn;
    if(memcmp(di, "RBRN", 4) != 0)
    {
        return;                                     /* make sure RBRN chunk is still present; if not, no branching is possible */
    }
    cx = (uint16_t)(di[8] | (di[9] << 8));          /* get RBRN.cnt */
    di += 10;
    while(cx != 0)
    {
        if(di[0] == marker)
        {
            offset = (uint32_t)di[2] | ((uint32_t)di[3] << 8) | ((uint32_t)di[4] << 16) | ((uint32_t)di[5] << 24);  /* get offset of target in EVNT chunk */
            si->evnt_ptr = si->evnt + offset + 8;
            si->interval_cnt = 0;
            XMIDI_Flush_Note_Queue(driver, si);
            for(bx = 0; bx < XMIDI_FOR_NEST; bx++)  /* cancel all FOR...NEXT loops if BRANCH_EXIT is TRUE */
            {
                si->for_loop_cnt[bx] = -1;
            }
            return;
        }
        di += 6;                                    /* sizeof(RBRN.entry) */
        cx--;
    }
}

/* XMIDI.ASM get_rel_tempo */
int16_t XMIDI_Get_Rel_Tempo(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    if(sequence == -1)
    {
        return -1;
    }
    return XMIDI_State(driver, sequence)->tempo_percent;
}

/* XMIDI.ASM get_rel_volume */
int16_t XMIDI_Get_Rel_Volume(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    if(sequence == -1)
    {
        return -1;
    }
    return XMIDI_State(driver, sequence)->vol_percent;
}

/* XMIDI.ASM set_rel_tempo */
void XMIDI_Set_Rel_Tempo(struct s_XMIDI_DRIVER * driver, int16_t sequence, int16_t tempo, uint16_t milliseconds)
{
    struct s_XMIDI_STATE * si;
    int16_t delta;
    uint32_t period;

    if(sequence == -1)
    {
        return;
    }
    si = XMIDI_State(driver, sequence);
    si->tempo_target = tempo;
    if(milliseconds == 0)
    {
        si->tempo_percent = tempo;                  /* __immed */
        return;
    }
    delta = (int16_t)(si->tempo_target - si->tempo_percent);
    if(delta == 0)
    {
        return;                                     /* (no difference specified) */
    }
    if(delta < 0)
    {
        delta = (int16_t)-delta;                    /* CX = tempo delta */
    }
    period = ((uint32_t)10 * milliseconds) / (uint16_t)delta;  /* get # of 100us periods/step */
    if(period == 0)
    {
        period = 1;
    }
    si->tempo_period = (int32_t)period;
    si->tempo_accum = 0;
}

/* XMIDI.ASM set_rel_volume */
void XMIDI_Set_Rel_Volume(struct s_XMIDI_DRIVER * driver, int16_t sequence, int16_t volume, uint16_t milliseconds)
{
    struct s_XMIDI_STATE * si;
    int16_t delta;
    uint32_t period;

    if(sequence == -1)
    {
        return;
    }
    si = XMIDI_State(driver, sequence);
    si->vol_target = volume;
    if(milliseconds == 0)
    {
        si->vol_percent = volume;                   /* __immed */
        XMIDI_Volume(driver, si);
        return;
    }
    delta = (int16_t)(si->vol_target - si->vol_percent);
    if(delta == 0)
    {
        return;                                     /* (no difference specified) */
    }
    if(delta < 0)
    {
        delta = (int16_t)-delta;                    /* CX = vol delta */
    }
    period = ((uint32_t)10 * milliseconds) / (uint16_t)delta;  /* get # of 100us periods/step */
    if(period == 0)
    {
        period = 1;
    }
    si->vol_period = (int32_t)period;
    si->vol_accum = 0;
}

/* XMIDI.ASM lock_channel: return 0 if no channel available for locking, else the 1-based channel */
int16_t XMIDI_Lock_Channel(struct s_XMIDI_DRIVER * driver)
{
    uint8_t cl;
    int16_t si;
    uint8_t mask = 0xC0;                            /* skip locked and protected channels */
    int16_t di;

    for(;;)
    {
        cl = 0xFF;                                  /* find highest channel # w/lowest note activity */
        si = -1;
        for(di = Max_True_Chan(driver) - 1; di >= YAMAHA_MIN_TRUE_CHAN - 1; di--)
        {
            if((driver->lock_status[di] & mask) != 0)
            {
                continue;
            }
            if(driver->active_notes[di] >= cl)
            {
                continue;                           /* 'jae' gives priority to higher chans */
            }
            cl = driver->active_notes[di];
            si = di;
        }
        if(si != -1)
        {
            break;
        }
        if(mask == 0x80)
        {
            return (int16_t)(si + 1);
        }
        mask = 0x80;                                /* if no channels available for locking, ignore lock protection & try again */
    }

    Send_MIDI_Message(driver, (uint8_t)(si | 0xB0), SUSTAIN, 0);   /* __got_channel */
    XMIDI_Flush_Channel_Notes(driver, (uint8_t)si);
    driver->active_notes[si] = 0;
    driver->lock_status[si] |= 0x80;
    return (int16_t)(si + 1);
}

/* XMIDI.ASM release_channel (chan is 1-based) */
void XMIDI_Release_Channel(struct s_XMIDI_DRIVER * driver, int16_t chan)
{
    int16_t si = (int16_t)(chan - 1);
    int16_t bx;
    int16_t di;
    int8_t dl;

    if((driver->lock_status[si] & 0x80) == 0)
    {
        return;                                     /* channel not locked, exit */
    }
    driver->lock_status[si] &= 0x7F;
    driver->active_notes[si] = 0;                   /* silence the channel (caller responsible for housekeeping) */
    Send_MIDI_Message(driver, (uint8_t)(si | 0xB0), SUSTAIN, 0);
    Send_MIDI_Message(driver, (uint8_t)(si | 0xB0), ALL_NOTES_OFF, 0);

    bx = si;                                        /* update channel controller values */
    for(di = 0; di < XMIDI_NUM_CONTROLS; di++)
    {
        dl = driver->global_controls[bx];
        if(dl != -1)                                /* controller value was never set in channel, skip it */
        {
            Send_MIDI_Message(driver, (uint8_t)((bx & 0x0F) | 0xB0), logged_ctrls[di], (uint8_t)dl);    /* else send Control Change message */
        }
        bx += XMIDI_NUM_CHANS;                      /* index next controller value */
    }

    if(driver->global_program[si] != -1)            /* update channel program # */
    {
        Send_MIDI_Message(driver, (uint8_t)(si | 0xC0), (uint8_t)driver->global_program[si], 0);
    }
    if(driver->global_pitch_l[si] != -1 && driver->global_pitch_h[si] != -1)  /* update channel pitch wheel */
    {
        Send_MIDI_Message(driver, (uint8_t)(si | 0xE0), (uint8_t)driver->global_pitch_l[si], (uint8_t)driver->global_pitch_h[si]);
    }
}


/* ------------------------------------------------------------------------------------------------------------------------------------
    The synth's public procedures (driver_index): each build's own
------------------------------------------------------------------------------------------------------------------------------------ */

uint16_t XMIDI_Synth_Get_Cache_Size(struct s_XMIDI_DRIVER * driver)
{
    if(driver->synth == XMIDI_SYNTH_SPEAKER)
    {
        return 0;                                   /* SPKR.INC get_cache_size: DEF_TC_SIZE, no timbres used */
    }
    return (driver->synth == XMIDI_SYNTH_MT32) ? MT32_Get_Cache_Size(driver) : YAMAHA_Get_Cache_Size(driver);
}

void XMIDI_Synth_Define_Cache(struct s_XMIDI_DRIVER * driver, uint8_t * address, uint16_t size)
{
    if(driver->synth == XMIDI_SYNTH_MT32)
    {
        MT32_Define_Cache(driver, address, size);
    }
    else if(driver->synth != XMIDI_SYNTH_SPEAKER)   /* (SPKR.INC define_cache: nothing) */
    {
        YAMAHA_Define_Cache(driver, address, size);
    }
}

uint16_t XMIDI_Synth_Get_Request(struct s_XMIDI_DRIVER * driver, int16_t sequence)
{
    if(driver->synth == XMIDI_SYNTH_SPEAKER)
    {
        return 0xFFFF;                              /* SPKR.INC get_request: no timbres */
    }
    return (driver->synth == XMIDI_SYNTH_MT32) ? MT32_Get_Request(driver, sequence) : YAMAHA_Get_Request(driver, sequence);
}

void XMIDI_Synth_Install_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num, const uint8_t * address)
{
    if(driver->synth == XMIDI_SYNTH_MT32)
    {
        MT32_Install_Timbre(driver, bank, num, address);
    }
    else if(driver->synth != XMIDI_SYNTH_SPEAKER)   /* (SPKR.INC install_timbre: nothing) */
    {
        YAMAHA_Install_Timbre(driver, bank, num, address);
    }
}

/* send_cv_msg: Send an explicit Channel Voice msg */
void XMIDI_Synth_Send_CV_Msg(struct s_XMIDI_DRIVER * driver, uint8_t stat, uint8_t d1, uint8_t d2)
{
    Send_MIDI_Message(driver, stat, d1, d2);
}

void XMIDI_Synth_Send_Sysex_Msg(struct s_XMIDI_DRIVER * driver, uint8_t addr_a, uint8_t addr_b, uint8_t addr_c, const uint8_t * data, uint16_t size, uint16_t wait)
{
    if(driver->synth == XMIDI_SYNTH_MT32)
    {
        MT32_Send_Sysex_Msg(driver, addr_a, addr_b, addr_c, data, size, wait);
    }
}

void XMIDI_Synth_Write_Display(struct s_XMIDI_DRIVER * driver, const char * string)
{
    if(driver->synth == XMIDI_SYNTH_MT32)
    {
        MT32_Write_Display(driver, string);
    }
}
