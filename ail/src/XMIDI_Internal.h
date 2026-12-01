/*
    the procedures XMIDI.ASM and YAMAHA.INC share inside one driver image (XMIDI.ASM INCLUDEs YAMAHA.INC)
*/
#ifndef XMIDI_INTERNAL_H
#define XMIDI_INTERNAL_H

#include "XMIDI.h"

/* AIL.INC controllers */
#define CHAN_LOCK               110
#define CHAN_PROTECT            111
#define VOICE_PROTECT           112
#define TIMBRE_PROTECT          113
#define PATCH_BANK_SEL          114
#define INDIRECT_C_PFX          115
#define FOR_LOOP                116
#define NEXT_LOOP               117
#define CLEAR_BEAT_BAR          118
#define CALLBACK_TRIG           119
#define MODULATION              1
#define PART_VOLUME             7
#define PANPOT                  10
#define EXPRESSION              11
#define SUSTAIN                 64
#define RESET_ALL_CTRLS         121
#define ALL_NOTES_OFF           123

/* XMIDI.ASM ctrl_log field offsets (each field is NUM_CHANS bytes) */
#define CTRL_LOG_PV             (0 * XMIDI_NUM_CHANS)
#define CTRL_LOG_MODUL          (1 * XMIDI_NUM_CHANS)
#define CTRL_LOG_PAN            (2 * XMIDI_NUM_CHANS)
#define CTRL_LOG_EXP            (3 * XMIDI_NUM_CHANS)
#define CTRL_LOG_SUS            (4 * XMIDI_NUM_CHANS)
#define CTRL_LOG_PBS            (5 * XMIDI_NUM_CHANS)
#define CTRL_LOG_C_LOCK         (6 * XMIDI_NUM_CHANS)
#define CTRL_LOG_C_PROT         (7 * XMIDI_NUM_CHANS)
#define CTRL_LOG_V_PROT         (8 * XMIDI_NUM_CHANS)

void XMIDI_Diagnostic(struct s_XMIDI_DRIVER * driver, const char * format, ...);

/* YAMAHA.INC, called from XMIDI.ASM */
void YAMAHA_Reset_Synth(struct s_XMIDI_DRIVER * driver);
void YAMAHA_Shutdown_Synth(struct s_XMIDI_DRIVER * driver);
void YAMAHA_Init_Synth(struct s_XMIDI_DRIVER * driver);

/* MT32.INC, called from XMIDI.ASM */
void MT32_Reset_Synth(struct s_XMIDI_DRIVER * driver);
void MT32_Init_Synth(struct s_XMIDI_DRIVER * driver);
void MT32_Send_MIDI_Sysex(struct s_XMIDI_DRIVER * driver, const uint8_t * src, uint8_t type, uint16_t len);
void MT32_Sysex_Wait(struct s_XMIDI_DRIVER * driver, uint16_t delay);

/* SPKR.INC, called from XMIDI.ASM */
void SPKR_Reset_Synth(struct s_XMIDI_DRIVER * driver);
void SPKR_Init_Synth(struct s_XMIDI_DRIVER * driver);
void SPKR_Serve_Synth(struct s_XMIDI_DRIVER * driver);
void SPKR_Send_MIDI_Message(struct s_XMIDI_DRIVER * driver, uint8_t stat, uint8_t d1, uint8_t d2);

#endif /* XMIDI_INTERNAL_H */
