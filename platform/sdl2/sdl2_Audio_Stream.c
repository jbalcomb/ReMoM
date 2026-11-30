/*
    sdl2_Audio_Stream.c -- the PCM stream (Platform.h Platform_Audio_Stream_*) on SDL2.

    With SDL2_mixer (the normal build) the device is SDL2_mixer's, opened by sdl2_Audio_Init(); the stream is its music slot
    (Mix_HookMusic), so SDL2_mixer's effect channels still mix on top and its post-mix capture tap still sees everything.  Without it
    (NO_SOUND_LIBRARY: DISABLE_AUDIO presets) the stream opens an SDL audio device of its own.

    SDL2_mixer exposes no lock for its device, so the stream has its own mutex: the callback holds it while it renders, and
    Platform_Audio_Stream_Lock() takes it.
*/
#include "../include/Platform.h"
#include "../../STU/src/STU_LOG.h"

#include <SDL.h>
#ifndef NO_SOUND_LIBRARY
#include <SDL_mixer.h>
#endif

#include <string.h>

static Platform_Audio_Stream_Fn stream_fn = NULL;
static void * stream_user = NULL;
static SDL_mutex * stream_mutex = NULL;
static SDL_AudioDeviceID stream_device = 0;        /* 0: hooked into SDL2_mixer */
static int stream_open = 0;

/* SDL's callback, and SDL2_mixer's music hook: both hand over a byte buffer of S16 stereo */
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
}

int Platform_Audio_Stream_Open(uint32_t * sample_rate, Platform_Audio_Stream_Fn fn, void * user)
{
    SDL_AudioSpec want;
    SDL_AudioSpec have;
#ifndef NO_SOUND_LIBRARY
    int frequency = 0;
    Uint16 format = 0;
    int channels = 0;
#endif

    if(stream_open != 0)
    {
        LOG_ERROR(LOG_CAT_SDL2_AUDIO, "stream: already open");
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

#ifndef NO_SOUND_LIBRARY
    if(Mix_QuerySpec(&frequency, &format, &channels) != 0)     /* SDL2_mixer has the device: take its music slot */
    {
        if(format != AUDIO_S16SYS || channels != 2)
        {
            LOG_ERROR(LOG_CAT_SDL2_AUDIO, "stream: SDL2_mixer runs format 0x%04X, %d channels; the stream needs AUDIO_S16SYS stereo", (unsigned)format, channels);
            SDL_DestroyMutex(stream_mutex);
            stream_mutex = NULL;
            return -1;
        }
        *sample_rate = (uint32_t)frequency;
        stream_device = 0;
        Mix_HookMusic(sdl2_Audio_Stream_Callback, NULL);
        stream_open = 1;
        LOG_INFO(LOG_CAT_SDL2_AUDIO, "stream: open on SDL2_mixer's music hook, %u Hz", (unsigned)*sample_rate);
        return 0;
    }
#endif

    if(SDL_WasInit(SDL_INIT_AUDIO) == 0 && SDL_InitSubSystem(SDL_INIT_AUDIO) != 0)
    {
        LOG_ERROR(LOG_CAT_SDL2_AUDIO, "stream: SDL_InitSubSystem(SDL_INIT_AUDIO) failed: %s", SDL_GetError());
        SDL_DestroyMutex(stream_mutex);
        stream_mutex = NULL;
        return -1;
    }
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
    stream_open = 1;
    SDL_PauseAudioDevice(stream_device, 0);
    LOG_INFO(LOG_CAT_SDL2_AUDIO, "stream: open on its own SDL audio device %u, %u Hz", (unsigned)stream_device, (unsigned)*sample_rate);
    return 0;
}

void Platform_Audio_Stream_Close(void)
{
    if(stream_open == 0)
    {
        return;
    }
    if(stream_device != 0)
    {
        SDL_CloseAudioDevice(stream_device);        /* waits for the callback to return */
        stream_device = 0;
    }
#ifndef NO_SOUND_LIBRARY
    else
    {
        Mix_HookMusic(NULL, NULL);                  /* SDL2_mixer locks its device to swap the hook */
    }
#endif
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
