/**
 * windowless_Audio.c — Audio stub (windowless).
 *
 * No audio output in windowless mode.
 */

#include "../../platform/include/Platform.h"



int16_t Platform_Audio_Play_Sound(void *sound_buffer, uint32_t sound_buffer_size)
{
    (void)sound_buffer;
    (void)sound_buffer_size;
    return -1;
}

/* the PCM stream (Platform.h): windowless has no audio output */
int Platform_Audio_Stream_Open(uint32_t * sample_rate, Platform_Audio_Stream_Fn stream_fn, void * user)
{
    (void)sample_rate;
    (void)stream_fn;
    (void)user;
    return -1;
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
