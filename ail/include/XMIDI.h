/*
    AIL 2.14 XMIDI driver, ported to C from the IBM Audio Interface Library source (John Miles, Miles Design, Inc., 1991-1992;
    released as open-source freeware 2000-05-26 -- see ext/ail214/README.md):
        XMIDI.ASM  v1.10 of 14-Oct-92  -- the XMIDI sequencer        -> ail/src/XMIDI.c
        YAMAHA.INC v1.02 of 13-Nov-92  -- the YM3812/YMF262 synth   -> ail/src/YAMAHA.c
    Each routine carries the name of its .ASM procedure.  The .ADV files built from that source are byte-identical to the drivers in
    Master of Magic 1.31's SNDDRV.LBX (tools/ail_build_drivers.py).  doc/@Devel/AIL-Internals.md describes the design.

    Everything that was a global of the loaded driver image is a field of struct s_XMIDI_DRIVER, so several drivers can exist at once
    (a renderer, a test, the game).  OPL register writes leave through write_register_fn -- the one place update_reg() did OUT.

    Build variants (AIL.MAK's /d switches) are a runtime choice: XMIDI_SYNTH_YMF262 (SBPRO2: the OPL3 path) and XMIDI_SYNTH_YM3812
    (SBSTD / ADLIBSTD: mono OPL2).  The dual-OPL2 STEREO_3812 builds (SBPRO1, PAS), PASOPL and ADLIBG are not ported yet.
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

enum e_XMIDI_SYNTH
{
    XMIDI_SYNTH_YM3812 = 0,                         /* SBSTD, ADLIBSTD: one OPL2 */
    XMIDI_SYNTH_YMF262 = 1                          /* SBPRO2: OPL3 with 4-op voices */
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

typedef void (*XMIDI_Write_Register_Fn)(void * user, uint16_t opl_register, uint8_t value);
typedef void (*XMIDI_Diagnostic_Fn)(void * user, const char * message);

/* the driver's globals: XMIDI.ASM's and YAMAHA.INC's data */
struct s_XMIDI_DRIVER
{
    enum e_XMIDI_SYNTH synth;
    XMIDI_Write_Register_Fn write_register_fn;      /* update_reg()'s OUT; register 000-1F5 (1xx = OPL3 second array) */
    XMIDI_Diagnostic_Fn diagnostic_fn;              /* reconstruction diagnostics: the paths AIL leaves undefined */
    void * user;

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
};

/* the driver's public procedures (XMIDI.ASM driver_index); a sequence handle is a byte offset into sequence_state (0, 4, ... 28), -1 none */
void XMIDI_Driver_Create(struct s_XMIDI_DRIVER * driver, enum e_XMIDI_SYNTH synth, XMIDI_Write_Register_Fn write_register_fn, XMIDI_Diagnostic_Fn diagnostic_fn, void * user);
const char * XMIDI_Describe_Driver_Data_Suffix(const struct s_XMIDI_DRIVER * driver);
void XMIDI_Init_Driver(struct s_XMIDI_DRIVER * driver);
void XMIDI_Serve_Driver(struct s_XMIDI_DRIVER * driver);
void XMIDI_Shutdown_Driver(struct s_XMIDI_DRIVER * driver);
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

uint16_t YAMAHA_Get_Cache_Size(struct s_XMIDI_DRIVER * driver);
void YAMAHA_Define_Cache(struct s_XMIDI_DRIVER * driver, uint8_t * address, uint16_t size);
uint16_t YAMAHA_Get_Request(struct s_XMIDI_DRIVER * driver, int16_t sequence);
void YAMAHA_Install_Timbre(struct s_XMIDI_DRIVER * driver, uint8_t bank, uint8_t num, const uint8_t * address);
void YAMAHA_Send_MIDI_Message(struct s_XMIDI_DRIVER * driver, uint8_t stat, uint8_t d1, uint8_t d2);

#ifdef __cplusplus
}
#endif

#endif /* XMIDI_H */
