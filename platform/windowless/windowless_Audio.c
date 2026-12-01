/**
 * windowless_Audio.c — Audio stub (windowless).
 *
 * No audio output in windowless mode.
 */

#include "../../platform/include/Platform.h"



/* the PCM stream (Platform.h): windowless has no audio output */
int Platform_Audio_Stream_Open(uint32_t * sample_rate, Platform_Audio_Stream_Fn stream_fn, void * user)
{
    (void)sample_rate;
    (void)stream_fn;
    (void)user;
    return -1;
}

void Platform_Audio_Stream_Set_Tap(Platform_Audio_Stream_Tap_Fn tap_fn)
{
    (void)tap_fn;                                   /* no stream, so nothing to tap */
}

int Platform_MIDI_Out_Available(void)
{
    return 0;                                       /* no MIDI synth in windowless mode */
}

int Platform_MIDI_Out_Open(void)
{
    return -1;
}

void Platform_MIDI_Out_Send(const uint8_t * message, uint32_t length)
{
    (void)message;
    (void)length;
}

void Platform_MIDI_Out_Close(void)
{
}

void Platform_Audio_Stream_Close(void)
{
}

void Platform_Audio_Stream_Lock(void)
{
}

void Platform_Audio_Stream_Unlock(void)
{
}
