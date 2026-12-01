/*
    sdl2_Audio_Stream.c -- the PCM stream (Platform.h Platform_Audio_Stream_*) on SDL2.

    The stream opens an SDL audio device of its own (SDL_OpenAudioDevice, S16 stereo, the rate it asks for or the device's).  Everything
    the game plays is in it: AIL's music and sound effects (MoX/src/AIL.c), so this callback also feeds the demo capture's audio track
    through the tap the capture sets (Platform_Audio_Stream_Set_Tap: exactly what the player hears).  SDL2_mixer used to own the device and the capture tap; the AIL port
    (doc/@AI_Plans/PLAN-AIL-Port.md) left it nothing to do, and it is no longer linked.

    The stream has its own mutex: the callback holds it while it renders, and Platform_Audio_Stream_Lock() takes it.

    REMOM_DISABLE_AUDIO (the DISABLE_AUDIO / nosound presets): no device is opened, as in the windowless build; the game runs silent.
*/
#include "../include/Platform.h"
#include "../../STU/src/STU_LOG.h"

#include <SDL.h>

#include <string.h>

static Platform_Audio_Stream_Fn stream_fn = NULL;
static void * stream_user = NULL;
static SDL_mutex * stream_mutex = NULL;
static SDL_AudioDeviceID stream_device = 0;
static int stream_open = 0;
static uint32_t stream_rate = 0;
static volatile Platform_Audio_Stream_Tap_Fn stream_tap = NULL;

static void SDLCALL sdl2_Audio_Stream_Callback(void * userdata, Uint8 * stream, int len)
{
    (void)userdata;
    SDL_LockMutex(stream_mutex);
    if(stream_fn != NULL)
    {
        stream_fn(stream_user, (int16_t *)stream, (uint32_t)len / 4);
    }
    else
    {
        memset(stream, 0, (size_t)len);
    }
    SDL_UnlockMutex(stream_mutex);
    if(stream_tap != NULL)
    {
        stream_tap(stream, len, stream_rate);
    }
}

void Platform_Audio_Stream_Set_Tap(Platform_Audio_Stream_Tap_Fn tap_fn)
{
    stream_tap = tap_fn;
}

int Platform_Audio_Stream_Open(uint32_t * sample_rate, Platform_Audio_Stream_Fn fn, void * user)
{
#ifdef REMOM_DISABLE_AUDIO
    (void)sample_rate;
    (void)fn;
    (void)user;
    LOG_INFO(LOG_CAT_SDL2_AUDIO, "stream: not opened -- this build has no audio (DISABLE_AUDIO)");
    return -1;
#else
    SDL_AudioSpec want;
    SDL_AudioSpec have;

    if(stream_open != 0)
    {
        LOG_ERROR(LOG_CAT_SDL2_AUDIO, "stream: already open");
        return -1;
    }
    if(SDL_WasInit(SDL_INIT_AUDIO) == 0 && SDL_InitSubSystem(SDL_INIT_AUDIO) != 0)
    {
        LOG_ERROR(LOG_CAT_SDL2_AUDIO, "stream: SDL_InitSubSystem(SDL_INIT_AUDIO) failed: %s", SDL_GetError());
        return -1;
    }
    stream_mutex = SDL_CreateMutex();
    if(stream_mutex == NULL)
    {
        LOG_ERROR(LOG_CAT_SDL2_AUDIO, "stream: SDL_CreateMutex failed: %s", SDL_GetError());
        return -1;
    }
    stream_fn = fn;
    stream_user = user;

    SDL_zero(want);
    want.freq = (int)*sample_rate;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = 1024;
    want.callback = sdl2_Audio_Stream_Callback;
    stream_device = SDL_OpenAudioDevice(NULL, 0, &want, &have, SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
    if(stream_device == 0)
    {
        LOG_ERROR(LOG_CAT_SDL2_AUDIO, "stream: SDL_OpenAudioDevice(%u Hz, S16 stereo) failed: %s", (unsigned)*sample_rate, SDL_GetError());
        SDL_DestroyMutex(stream_mutex);
        stream_mutex = NULL;
        return -1;
    }
    *sample_rate = (uint32_t)have.freq;
    stream_rate = (uint32_t)have.freq;
    stream_open = 1;
    SDL_PauseAudioDevice(stream_device, 0);
    LOG_INFO(LOG_CAT_SDL2_AUDIO, "stream: open on SDL audio device %u, %u Hz", (unsigned)stream_device, (unsigned)*sample_rate);
    return 0;
#endif
}

void Platform_Audio_Stream_Close(void)
{
    if(stream_open == 0)
    {
        return;
    }
    SDL_CloseAudioDevice(stream_device);            /* waits for the callback to return */
    stream_device = 0;
    SDL_DestroyMutex(stream_mutex);
    stream_mutex = NULL;
    stream_fn = NULL;
    stream_user = NULL;
    stream_open = 0;
    LOG_INFO(LOG_CAT_SDL2_AUDIO, "stream: closed");
}

void Platform_Audio_Stream_Lock(void)
{
    if(stream_mutex != NULL)
    {
        SDL_LockMutex(stream_mutex);
    }
}

void Platform_Audio_Stream_Unlock(void)
{
    if(stream_mutex != NULL)
    {
        SDL_UnlockMutex(stream_mutex);
    }
}
