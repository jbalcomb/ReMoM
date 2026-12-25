/*
    AIL_Synth: the AIL 2.14 XMIDI driver (XMIDI.h) playing into an emulated OPL3 (Nuked-OPL3-fast) or Roland MT-32 (Munt), rendered as PCM.

    This replaces the DOS timer: AIL's INT 8 handler called serve_driver 120 times a second (QUANT_RATE).  Here AIL_Synth_Render() produces
    the samples and calls XMIDI_Serve_Driver() every sample_rate / 120 frames (an exact accumulator, so 44100 Hz gives 367/368-frame ticks),
    so the music's timing is tied to the samples, not to the wall clock.

    Threading: AIL's API procedures run with interrupts off ("pushf / cli").  Whoever calls AIL_Synth_Render() from an audio thread must hold
    the same lock around every call into the driver (Platform_Audio_Stream_Lock() / _Unlock() for the platform stream).
*/
#ifndef AIL_SYNTH_H
#define AIL_SYNTH_H

#include "XMIDI.h"

#ifdef __cplusplus
extern "C" {
#endif

struct s_AIL_SYNTH;

/* optional observer of every OPL register write (the reglog for oracle tests); tick = services so far */
typedef void (*AIL_Synth_Register_Observer_Fn)(void * user, uint32_t tick, uint16_t opl_register, uint8_t value);

/* optional observer of every MIDI byte an XMIDI_SYNTH_MT32 driver sends (the MIDI log for oracle tests); tick = services so far */
typedef void (*AIL_Synth_MIDI_Observer_Fn)(void * user, uint32_t tick, uint8_t data_byte);

struct s_AIL_SYNTH * AIL_Synth_Create(enum e_XMIDI_SYNTH synth, uint32_t sample_rate, AIL_Synth_Register_Observer_Fn observer_fn, XMIDI_Diagnostic_Fn diagnostic_fn, void * user);
void AIL_Synth_Destroy(struct s_AIL_SYNTH * ail_synth);

/* XMIDI_SYNTH_MT32: give Munt the MT-32's control ROM and PCM ROM (copied) and open it; 1 on success, 0 if Munt does not recognize them or
   the synth is not an MT-32.  Until this succeeds the MT-32 renders silence. */
/* whether Munt recognizes control_rom as an MT-32-family control ROM and pcm_rom as a PCM ROM; their Munt ids ("ctrl_mt32_1_07", "pcm_mt32")
   are returned through control_id and pcm_id (static strings, may be NULL) */
int AIL_Synth_Identify_MT32_ROMs(const uint8_t * control_rom, uint32_t control_rom_size, const uint8_t * pcm_rom, uint32_t pcm_rom_size, const char ** control_id, const char ** pcm_id);

/* XMIDI_SYNTH_MT32: send each whole MIDI message (a channel message, or F0 ... F7) to midi_out_fn instead of Munt -- a General MIDI synth
   outside the stream.  The MT-32 then renders silence. */
typedef void (*AIL_Synth_MIDI_Out_Fn)(void * user, const uint8_t * message, uint32_t length);
void AIL_Synth_Set_MIDI_Out(struct s_AIL_SYNTH * ail_synth, AIL_Synth_MIDI_Out_Fn midi_out_fn, void * midi_out_user);

void AIL_Synth_Set_MIDI_Observer(struct s_AIL_SYNTH * ail_synth, AIL_Synth_MIDI_Observer_Fn midi_observer_fn, void * midi_observer_user);

int AIL_Synth_Load_MT32_ROMs(struct s_AIL_SYNTH * ail_synth, const uint8_t * control_rom, uint32_t control_rom_size, const uint8_t * pcm_rom, uint32_t pcm_rom_size);

/* the driver, for the XMIDI_* / XMIDI_Synth_* calls (made under the lock when rendering runs on another thread) */
struct s_XMIDI_DRIVER * AIL_Synth_Driver(struct s_AIL_SYNTH * ail_synth);

/* frame_count stereo frames of signed 16-bit PCM, interleaved L R, at the sample rate given to AIL_Synth_Create() */
void AIL_Synth_Render(struct s_AIL_SYNTH * ail_synth, int16_t * frames, uint32_t frame_count);

/* number of serve_driver calls so far */
uint32_t AIL_Synth_Tick(const struct s_AIL_SYNTH * ail_synth);

/* frames AIL_Synth_Render() produces before it serves the driver again (0: the next render serves first) -- for making a call between
   two particular services, as the game's code runs between two timer interrupts */
uint32_t AIL_Synth_Frames_Until_Tick(const struct s_AIL_SYNTH * ail_synth);

#ifdef __cplusplus
}
#endif

#endif /* AIL_SYNTH_H */
