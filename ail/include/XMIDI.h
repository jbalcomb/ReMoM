/*
    AIL 2.14 XMIDI driver, ported to C from the IBM Audio Interface Library source (John Miles, Miles Design, Inc., 1991-1992;
    released as open-source freeware 2000-05-26 -- see ext/ail214/README.md):
        XMIDI.ASM  v1.10 of 14-Oct-92  -- the XMIDI sequencer        -> ail/src/XMIDI.c
        YAMAHA.INC v1.02 of 13-Nov-92  -- the YM3812/YMF262 synth   -> ail/src/YAMAHA.c
        MT32.INC   v1.01 of 12-Mar-92  -- the Roland MT-32 MIDI interpreter, with MPU401.INC's send_byte -> ail/src/MT32.c
        SPKR.INC   v1.00 of 10-Nov-91  -- the IBM PC internal speaker (IBMPC build, EMULATE_MOD on, as in 1.31) -> ail/src/SPKR.c
    Each routine carries the name of its .ASM procedure.  The .ADV files built from that source are byte-identical to the drivers in
    Master of Magic 1.31's SNDDRV.LBX (tools/ail_build_drivers.py).  doc/@Devel/AIL-Internals.md describes the design.

    Everything that was a global of the loaded driver image is a field of struct s_XMIDI_DRIVER, so several drivers can exist at once
    (a renderer, a test, the game).  OPL register writes leave through write_register_fn -- the one place update_reg() did OUT.

    Build variants (AIL.MAK's /d switches) are a runtime choice: XMIDI_SYNTH_YMF262 (SBPRO2: the OPL3 path), XMIDI_SYNTH_YM3812
    (SBSTD / ADLIBSTD: mono OPL2), XMIDI_SYNTH_YM3812_STEREO (SBPRO1 / PAS: two OPL2s, STEREO_3812) and XMIDI_SYNTH_MT32 (MT32MPU: Roland MT-32 on an MPU-401, its MIDI bytes leaving through
    send_byte_fn -- the one place MPU401.INC's send_byte did OUT).  PASOPL, ADLIBG and the MT-32 on the Sound Blaster MIDI port (SBMIDI) are
    not ported yet.
*/
#ifndef XMIDI_H
#define XMIDI_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* XMIDI.ASM configuration equates */
#define XMIDI_QUANT_RATE        120                 /* QUANT_RATE: service calls per second */
#define XMIDI_QUANT_TIME        8333                /* QUANT_TIME: microseconds per interval */
#define XMIDI_QUANT_TIME_16     0x000208D5          /* QUANT_TIME_16_H:QUANT_TIME_16_L = 16,000,000 / QUANT_RATE */
#define XMIDI_MAX_NOTES         32                  /* MAX_NOTES */
#define XMIDI_FOR_NEST          4                   /* FOR_NEST */
#define XMIDI_NSEQS             8                   /* NSEQS */
#define XMIDI_NUM_CHANS         16                  /* NUM_CHANS */
#define XMIDI_NUM_CONTROLS      9                   /* NUM_CONTROLS = size of logged_ctrls */

/* AIL.INC */
#define XMIDI_SEQ_STOPPED       0
#define XMIDI_SEQ_PLAYING       1
#define XMIDI_SEQ_DONE          2

/* YAMAHA.INC driver-specific configuration equates */
#define YAMAHA_MAX_REC_CHAN     10                  /* MAX_REC_CHAN: max channel recognized by synths (1-based) */
#define YAMAHA_MAX_TRUE_CHAN    9                   /* MAX_TRUE_CHAN: max channel available for locking */
#define YAMAHA_MIN_TRUE_CHAN    2                   /* MIN_TRUE_CHAN: min channel # (1-based) */
#define YAMAHA_DEF_SYNTH_VOL    100                 /* DEF_SYNTH_VOL */
#define YAMAHA_MAX_TIMBS        192                 /* MAX_TIMBS: max # of timbres in local cache */
#define YAMAHA_DEF_TC_SIZE      3584                /* DEF_TC_SIZE */
#define YAMAHA_MAX_VOICES       18                  /* NUM_VOICES: 9 (YM3812) or 18 (YMF262) */
#define YAMAHA_NUM_4OP_VOICES   6                   /* NUM_4OP_VOICES (YMF262) */
#define YAMAHA_MAX_SLOTS        20                  /* NUM_SLOTS: 16 (YM3812) or 20 (YMF262) */

/* MT32.INC driver-specific configuration equates (MAX_REC_CHAN, MAX_TRUE_CHAN and MIN_TRUE_CHAN are YAMAHA.INC's: 10, 9, 2) */
#define MT32_DEF_SYNTH_VOL      90                  /* DEF_SYNTH_VOL: init vol=90% (avoid MT-32 distortion) */
#define MT32_SYSEX_SIZE         32                  /* SYSEX_SIZE: controller sysex queue size in bytes */
#define MT32_SYSEX_Q_CNT        3                   /* SYSEX_Q_CNT: # of sysex controller queues */
#define MT32_NUM_TIMBS          64                  /* NUM_TIMBS: # of RAM timbres */
#define MT32_DISPLAY_SIZE       20                  /* display_size: 20 char LCD display (MT-32) */

/* SPKR.INC driver-specific configuration equates (IBMPC) */
#define SPKR_MAX_REC_CHAN       2                   /* MAX_REC_CHAN: max channel recognized by synths */
#define SPKR_MAX_TRUE_CHAN      2                   /* MAX_TRUE_CHAN: max channel available for locking */
#define SPKR_NUM_VOICES         1                   /* NUM_VOICES: # of physical voices available */
#define SPKR_NUM_SLOTS          2                   /* NUM_SLOTS: # of virtual voices available */
#define SPKR_PIT_HZ             1193182             /* the 8253/8254 timer's input clock: Timer 2's output is this / the divisor */

enum e_XMIDI_SYNTH
{
    XMIDI_SYNTH_YM3812 = 0,                         /* SBSTD, ADLIBSTD: one OPL2 */
    XMIDI_SYNTH_YMF262 = 1,                         /* SBPRO2: OPL3 with 4-op voices */
    XMIDI_SYNTH_MT32 = 2,                           /* MT32MPU: Roland MT-32 through an MPU-401 */
    XMIDI_SYNTH_YM3812_STEREO = 3,                  /* SBPRO1, PAS: two OPL2s, left and right (STEREO_3812) */
    XMIDI_SYNTH_SPEAKER = 4                         /* SPKR.INC IBMPC: the PC speaker, one voice on MIDI channel 2 */
};

/* the state table (XMIDI.ASM state_table STRUC); the caller allocates it, size XMIDI_Get_State_Size() */
struct s_XMIDI_STATE
{
    const uint8_t * timb;                           /* TIMB chunk, or NULL */
    const uint8_t * rbrn;                           /* RBRN chunk, or NULL */
    const uint8_t * evnt;                           /* EVNT chunk */
    const uint8_t * evnt_ptr;                       /* the event being interpreted */
    int16_t cur_callback;
    const uint8_t * ctrl_ptr;                       /* the application's controller table (INDIRECT_C_PFX) */
    int16_t seq_handle;
    int16_t seq_started;
    int16_t status;
    int16_t post_release;
    int16_t interval_cnt;
    int16_t note_count;
    int16_t vol_error;
    int16_t vol_percent;
    int16_t vol_target;
    int32_t vol_accum;                              /* vol_accum_h:vol_accum_l */
    int32_t vol_period;
    int16_t tempo_error;
    int16_t tempo_percent;
    int16_t tempo_target;
    int32_t tempo_accum;
    int32_t tempo_period;
    int16_t beat_count;
    int16_t measure_count;
    int16_t time_numerator;
    int32_t time_fraction;
    int32_t beat_fraction;
    int32_t time_per_beat;
    const uint8_t * for_ptrs[XMIDI_FOR_NEST];
    int16_t for_loop_cnt[XMIDI_FOR_NEST];
    int8_t chan_map[XMIDI_NUM_CHANS];
    int8_t chan_program[XMIDI_NUM_CHANS];
    int8_t chan_pitch_l[XMIDI_NUM_CHANS];
    int8_t chan_pitch_h[XMIDI_NUM_CHANS];
    int8_t chan_indirect[XMIDI_NUM_CHANS];
    int8_t chan_controls[XMIDI_NUM_CONTROLS * XMIDI_NUM_CHANS];   /* ctrl_log: PV, MODUL, PAN, EXP, SUS, PBS, C_LOCK, C_PROT, V_PROT */
    int8_t note_chan[XMIDI_MAX_NOTES];
    int8_t note_num[XMIDI_MAX_NOTES];
    int32_t note_time[XMIDI_MAX_NOTES];             /* note_time_h:note_time_l */
};

/* opl_register: 000-0F5 (both chips of a STEREO_3812 pair), 100-1F5 (the YMF262's second array), or XMIDI_REGISTER_LEFT / _RIGHT
   with 000-0F5: STEREO_3812's stereo_register, one chip of the pair */
#define XMIDI_REGISTER_LEFT     0x200
#define XMIDI_REGISTER_RIGHT    0x400
typedef void (*XMIDI_Write_Register_Fn)(void * user, uint16_t opl_register, uint8_t value);
typedef void (*XMIDI_Diagnostic_Fn)(void * user, const char * message);
typedef void (*XMIDI_Send_Byte_Fn)(void * user, uint8_t data_byte);                /* MPU401.INC send_byte: one MIDI byte out */
typedef void (*XMIDI_Sysex_Wait_Fn)(void * user, uint16_t vertical_retraces);      /* MT32.INC sysex_wait: wait n VBL periods */
/* SPKR.INC's OUTs: Timer 2's divisor (ports 43h/42h) and port 61h (bits 0-1 both set: the speaker sounds the timer's square wave) */
typedef void (*XMIDI_Speaker_Fn)(void * user, uint16_t timer2_divisor, uint8_t port61);

/* the driver's globals: XMIDI.ASM's and YAMAHA.INC's data */
struct s_XMIDI_DRIVER
{
    enum e_XMIDI_SYNTH synth;
    XMIDI_Write_Register_Fn write_register_fn;      /* update_reg()'s OUT; register 000-1F5 (1xx = OPL3 second array) */
    XMIDI_Diagnostic_Fn diagnostic_fn;              /* reconstruction diagnostics: the paths AIL leaves undefined */
    void * user;
    XMIDI_Send_Byte_Fn send_byte_fn;                /* XMIDI_SYNTH_MT32: send_byte()'s OUT to the MPU-401 data port */
    XMIDI_Sysex_Wait_Fn sysex_wait_fn;              /* XMIDI_SYNTH_MT32: sysex_wait(), or NULL not to wait */
    XMIDI_Speaker_Fn speaker_fn;                    /* XMIDI_SYNTH_SPEAKER: the timer and speaker port, after each change */

    /* ---- XMIDI.ASM ---- */
    int8_t ctrl_hash[256];
    struct s_XMIDI_STATE * sequence_state[XMIDI_NSEQS];
    int16_t sequence_count;
    int16_t current_handle;
    int16_t service_active;
    void (*trigger_fn)(void * user, int16_t sequence, int16_t value);
    int8_t global_controls[XMIDI_NUM_CONTROLS * XMIDI_NUM_CHANS];
    int8_t global_program[XMIDI_NUM_CHANS];
    int8_t global_pitch_l[XMIDI_NUM_CHANS];
    int8_t global_pitch_h[XMIDI_NUM_CHANS];
    uint8_t active_notes[XMIDI_NUM_CHANS];
    uint8_t lock_status[XMIDI_NUM_CHANS];           /* bit 7: locked; bit 6: lock-protected */
    int16_t init_ok;

    /* ---- YAMAHA.INC ---- */
    int16_t num_voices;                             /* NUM_VOICES */
    int16_t num_slots;                              /* NUM_SLOTS */
    uint32_t note_event;                            /* note_event_h:note_event_l, for LRU counting */
    uint32_t timb_hist[YAMAHA_MAX_TIMBS];
    uint16_t timb_offsets[YAMAHA_MAX_TIMBS];        /* offsets of resident timbres in the cache */
    uint8_t timb_bank[YAMAHA_MAX_TIMBS];
    uint8_t timb_num[YAMAHA_MAX_TIMBS];
    uint8_t timb_attribs[YAMAHA_MAX_TIMBS];         /* bit 7: in use; bit 6: protected */
    uint8_t * cache_base;
    uint16_t cache_size;
    uint16_t cache_end;
    int16_t rover_2op;
    int16_t rover_4op;
    uint8_t conn_shadow;                            /* OPL3 Connection Select copy */

    uint16_t s_timbre_off[YAMAHA_MAX_SLOTS];        /* the slot's timbre, as an offset into the cache */
    int16_t s_duration[YAMAHA_MAX_SLOTS];
    uint8_t s_status[YAMAHA_MAX_SLOTS];             /* FREE / KEYON / KEYOFF */
    uint8_t s_type[YAMAHA_MAX_SLOTS];               /* BNK_INST / TV_INST / TV_EFFECT / OPL3_INST */
    int8_t s_voice[YAMAHA_MAX_SLOTS];
    uint8_t s_channel[YAMAHA_MAX_SLOTS];
    uint8_t s_note[YAMAHA_MAX_SLOTS];
    uint8_t s_keynum[YAMAHA_MAX_SLOTS];
    int8_t s_transpose[YAMAHA_MAX_SLOTS];
    uint8_t s_velocity[YAMAHA_MAX_SLOTS];
    uint8_t s_sustain[YAMAHA_MAX_SLOTS];
    uint8_t s_update[YAMAHA_MAX_SLOTS];
    uint8_t s_kbf_shadow[YAMAHA_MAX_SLOTS];
    uint8_t s_block[YAMAHA_MAX_SLOTS];
    uint8_t s_fbc[YAMAHA_MAX_SLOTS];
    uint8_t s_ksltl_0[YAMAHA_MAX_SLOTS];
    uint8_t s_ksltl_1[YAMAHA_MAX_SLOTS];
    uint8_t s_avekm_0[YAMAHA_MAX_SLOTS];
    uint8_t s_avekm_1[YAMAHA_MAX_SLOTS];
    uint8_t s_ad_0[YAMAHA_MAX_SLOTS];
    uint8_t s_ad_1[YAMAHA_MAX_SLOTS];
    uint8_t s_sr_0[YAMAHA_MAX_SLOTS];
    uint8_t s_sr_1[YAMAHA_MAX_SLOTS];
    uint8_t s_scale_01[YAMAHA_MAX_SLOTS];
    uint16_t s_ws_val[YAMAHA_MAX_SLOTS];
    uint16_t s_m1_val[YAMAHA_MAX_SLOTS];
    uint16_t s_m0_val[YAMAHA_MAX_SLOTS];
    uint16_t s_fb_val[YAMAHA_MAX_SLOTS];
    uint16_t s_p_val[YAMAHA_MAX_SLOTS];
    uint16_t s_v1_val[YAMAHA_MAX_SLOTS];
    uint16_t s_v0_val[YAMAHA_MAX_SLOTS];
    uint16_t s_f_val[YAMAHA_MAX_SLOTS];
    uint8_t s_ksltl_2[YAMAHA_MAX_SLOTS];
    uint8_t s_ksltl_3[YAMAHA_MAX_SLOTS];
    uint8_t s_avekm_2[YAMAHA_MAX_SLOTS];
    uint8_t s_avekm_3[YAMAHA_MAX_SLOTS];
    uint8_t s_ad_2[YAMAHA_MAX_SLOTS];
    uint8_t s_ad_3[YAMAHA_MAX_SLOTS];
    uint8_t s_sr_2[YAMAHA_MAX_SLOTS];
    uint8_t s_sr_3[YAMAHA_MAX_SLOTS];
    uint16_t s_ws_val_2[YAMAHA_MAX_SLOTS];
    uint16_t s_m3_val[YAMAHA_MAX_SLOTS];
    uint16_t s_m2_val[YAMAHA_MAX_SLOTS];
    uint16_t s_v3_val[YAMAHA_MAX_SLOTS];
    uint16_t s_v2_val[YAMAHA_MAX_SLOTS];
    uint8_t s_scale_23[YAMAHA_MAX_SLOTS];

    uint8_t midi_vol[XMIDI_NUM_CHANS];
    uint8_t midi_pan[XMIDI_NUM_CHANS];
    uint8_t midi_pitch_l[XMIDI_NUM_CHANS];
    uint8_t midi_pitch_h[XMIDI_NUM_CHANS];
    uint8_t midi_express[XMIDI_NUM_CHANS];
    uint8_t midi_mod[XMIDI_NUM_CHANS];
    uint8_t midi_sus[XMIDI_NUM_CHANS];
    uint8_t midi_vprot[XMIDI_NUM_CHANS];
    int8_t midi_timbre[XMIDI_NUM_CHANS];            /* timbre cache index for each channel, -1 none */
    uint8_t midi_bank[XMIDI_NUM_CHANS];
    int8_t midi_program[XMIDI_NUM_CHANS];
    int8_t rbs_timbres[128];
    uint8_t midi_voices[XMIDI_NUM_CHANS];
    int8_t v_channel[YAMAHA_MAX_VOICES];
    uint16_t s_v_priority[YAMAHA_MAX_SLOTS];

    /* ---- MT32.INC ---- */
    struct
    {
        uint8_t patch_bank[128];
        uint16_t chksum;
        uint8_t string_buf[32];
        uint8_t sysex_queues[MT32_SYSEX_SIZE * MT32_SYSEX_Q_CNT];
        uint8_t m_ad[MT32_SYSEX_Q_CNT];
        uint8_t k_ad[MT32_SYSEX_Q_CNT];
        uint8_t l_ad[MT32_SYSEX_Q_CNT];
        uint8_t queue_ptrs[MT32_SYSEX_Q_CNT];
        uint32_t note_event;                        /* note_event_h:note_event_l, used for LRU counting */
        uint32_t timb_hist[MT32_NUM_TIMBS];         /* last note event count for LRU */
        uint8_t timb_bank[MT32_NUM_TIMBS];          /* GTR bank */
        uint8_t timb_num[MT32_NUM_TIMBS];           /* GTR # */
        uint8_t timb_attribs[MT32_NUM_TIMBS];       /* bit 7=in use 6=protected */
        int8_t chan_timbs[XMIDI_NUM_CHANS];         /* indexes used by channels 1-16 (-1 if internal/uninit'd) */
        uint8_t midi_bank[XMIDI_NUM_CHANS];         /* Patch Bank Select values */
        int8_t midi_program[XMIDI_NUM_CHANS];       /* program change # / channel */
    } mt32;

    /* ---- SPKR.INC (IBMPC) ---- */
    struct
    {
        uint8_t s_status[SPKR_NUM_SLOTS];           /* 2=key on, 1=key off, 0=slot free */
        int8_t s_voice[SPKR_NUM_SLOTS];             /* Voice # or -1 assigned to slot */
        uint8_t s_channel[SPKR_NUM_SLOTS];          /* MIDI channel owning slot */
        uint8_t s_note[SPKR_NUM_SLOTS];             /* MIDI note # for slot's voice */
        uint8_t s_keynum[SPKR_NUM_SLOTS];           /* MIDI key # before RBS translation */
        int8_t s_transpose[SPKR_NUM_SLOTS];         /* MIDI note transposition for slot */
        uint8_t s_velocity[SPKR_NUM_SLOTS];         /* keyon velocity for note */
        uint8_t s_sustain[SPKR_NUM_SLOTS];          /* note sustained if nonzero */
        uint8_t s_update[SPKR_NUM_SLOTS];           /* bit mask for register updates */
        uint8_t s_block[SPKR_NUM_SLOTS];            /* KON/BLOCK values */
        uint16_t s_p_val[SPKR_NUM_SLOTS];
        int16_t s_mod_value[SPKR_NUM_SLOTS];        /* instantaneous pitch for mod emulation */
        uint8_t midi_vol[XMIDI_NUM_CHANS];
        uint8_t midi_pitch_l[XMIDI_NUM_CHANS];
        uint8_t midi_pitch_h[XMIDI_NUM_CHANS];
        uint8_t midi_express[XMIDI_NUM_CHANS];
        uint8_t midi_sus[XMIDI_NUM_CHANS];
        uint8_t midi_mod[XMIDI_NUM_CHANS];
        uint8_t midi_vprot[XMIDI_NUM_CHANS];
        uint8_t midi_voices[XMIDI_NUM_CHANS];       /* # of voices assigned to channel */
        int8_t v_channel[SPKR_NUM_VOICES];          /* voice assigned to MIDI channel n or -1 */
        uint16_t s_v_priority[SPKR_NUM_SLOTS];      /* adjusted voice priorities */
        uint16_t mod_accum;                         /* DDA accumulator for modulation timing */
        uint16_t mod_sign;                          /* sign (+/-) for modulation */
        uint8_t last_val_l;
        uint8_t last_val_h;
        uint16_t timer2_divisor;                    /* the emulated hardware: what was written to 42h, and port 61h */
        uint8_t port61;
    } spkr;
};

/* the driver's public procedures (XMIDI.ASM driver_index); a sequence handle is a byte offset into sequence_state (0, 4, ... 28), -1 none */
void XMIDI_Driver_Create(struct s_XMIDI_DRIVER * driver, enum e_XMIDI_SYNTH synth, XMIDI_Write_Register_Fn write_register_fn, XMIDI_Diagnostic_Fn diagnostic_fn, void * user);
/* XMIDI_SYNTH_MT32: where its MIDI bytes go, and who waits for sysex_wait (NULL: no wait) */
void XMIDI_Driver_Set_MIDI_Out(struct s_XMIDI_DRIVER * driver, XMIDI_Send_Byte_Fn send_byte_fn, XMIDI_Sysex_Wait_Fn sysex_wait_fn);
/* XMIDI_SYNTH_SPEAKER: who hears the timer and the speaker port */
void XMIDI_Driver_Set_Speaker_Out(struct s_XMIDI_DRIVER * driver, XMIDI_Speaker_Fn speaker_fn);
const char * XMIDI_Describe_Driver_Data_Suffix(const struct s_XMIDI_DRIVER * driver);
void XMIDI_Init_Driver(struct s_XMIDI_DRIVER * driver);
void XMIDI_Serve_Driver(struct s_XMIDI_DRIVER * driver);
void XMIDI_Shutdown_Driver(struct s_XMIDI_DRIVER * driver, const char * sign_off);  /* sign_off: write_display's string, or NULL */
uint16_t XMIDI_Get_State_Size(void);
int16_t XMIDI_Register_Seq(struct s_XMIDI_DRIVER * driver, const uint8_t * xmid, int16_t num, struct s_XMIDI_STATE * state, const uint8_t * ctrl);
void XMIDI_Release_Seq(struct s_XMIDI_DRIVER * driver, int16_t sequence);
void XMIDI_Start_Seq(struct s_XMIDI_DRIVER * driver, int16_t sequence);
void XMIDI_Stop_Seq(struct s_XMIDI_DRIVER * driver, int16_t sequence);
void XMIDI_Resume_Seq(struct s_XMIDI_DRIVER * driver, int16_t sequence);
int16_t XMIDI_Get_Seq_Status(struct s_XMIDI_DRIVER * driver, int16_t sequence);
int16_t XMIDI_Get_Rel_Volume(struct s_XMIDI_DRIVER * driver, int16_t sequence);
void XMIDI_Set_Rel_Volume(struct s_XMIDI_DRIVER * driver, int16_t sequence, int16_t volume, uint16_t milliseconds);
int16_t XMIDI_Get_Rel_Tempo(struct s_XMIDI_DRIVER * driver, int16_t sequence);
void XMIDI_Set_Rel_Tempo(struct s_XMIDI_DRIVER * driver, int16_t sequence, int16_t tempo, uint16_t milliseconds);
void XMIDI_Branch_Index(struct s_XMIDI_DRIVER * driver, int16_t sequence, uint8_t marker);
int16_t XMIDI_Lock_Channel(struct s_XMIDI_DRIVER * driver);
void XMIDI_Release_Channel(struct s_XMIDI_DRIVER * driver, int16_t chan);

/* the synth's own public procedures (driver_index), for whichever synth the driver was created with */
uint16_t XMIDI_Synth_Get_Cache_Size(struct s_XMIDI_DRIVER * driver);
void XMIDI_Synth_Define_Cache(struct s_XMIDI_DRIVER * driver, uint8_t * address, uint16_t size);
uint16_t XMIDI_Synth_Get_Request(struct s_XMIDI_DRIVER * driver, int16_t sequence);
void XMIDI_Synth_Install_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num, const uint8_t * address);
void XMIDI_Synth_Send_CV_Msg(struct s_XMIDI_DRIVER * driver, uint8_t stat, uint8_t d1, uint8_t d2);
/* MT32.INC only (nothing for the YAMAHA builds, which have no such procedures) */
void XMIDI_Synth_Send_Sysex_Msg(struct s_XMIDI_DRIVER * driver, uint8_t addr_a, uint8_t addr_b, uint8_t addr_c, const uint8_t * data, uint16_t size, uint16_t wait);
void XMIDI_Synth_Write_Display(struct s_XMIDI_DRIVER * driver, const char * string);

uint16_t YAMAHA_Get_Cache_Size(struct s_XMIDI_DRIVER * driver);
void YAMAHA_Define_Cache(struct s_XMIDI_DRIVER * driver, uint8_t * address, uint16_t size);
uint16_t YAMAHA_Get_Request(struct s_XMIDI_DRIVER * driver, int16_t sequence);
void YAMAHA_Install_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num, const uint8_t * address);
void YAMAHA_Send_MIDI_Message(struct s_XMIDI_DRIVER * driver, uint8_t stat, uint8_t d1, uint8_t d2);

uint16_t MT32_Get_Cache_Size(struct s_XMIDI_DRIVER * driver);
void MT32_Define_Cache(struct s_XMIDI_DRIVER * driver, uint8_t * address, uint16_t size);
uint16_t MT32_Get_Request(struct s_XMIDI_DRIVER * driver, int16_t sequence);
void MT32_Install_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num, const uint8_t * address);
void MT32_Send_MIDI_Message(struct s_XMIDI_DRIVER * driver, uint8_t stat, uint8_t d1, uint8_t d2);
void MT32_Send_Sysex_Msg(struct s_XMIDI_DRIVER * driver, uint8_t addr_a, uint8_t addr_b, uint8_t addr_c, const uint8_t * data, uint16_t size, uint16_t wait);
void MT32_Write_Display(struct s_XMIDI_DRIVER * driver, const char * string);
void MT32_Protect_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num);
void MT32_Unprotect_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num);
uint16_t MT32_Timbre_Status(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num);

#ifdef __cplusplus
}
#endif

#endif /* XMIDI_H */
