/*
    sdl3_Audio_Stream.c -- the PCM stream (Platform.h Platform_Audio_Stream_*) on SDL3.

    SDL3's own audio: an SDL_AudioStream bound to the default playback device (SDL_OpenAudioDeviceStream), fed from its "more data"
    callback.  No SDL3_mixer.  SDL3 converts the rate if the device runs another.  The callback also feeds the demo capture's audio track,
    through the tap the capture sets (Platform_Audio_Stream_Set_Tap).  REMOM_DISABLE_AUDIO (DISABLE_AUDIO): no device is opened; the game runs silent.

    The callback runs with SDL's stream lock held; the platform lock is a mutex of the stream's own, taken inside it, so the main thread
    never needs SDL's lock (one order: SDL's lock, then this one).
*/
#include "../include/Platform.h"
#include "../../STU/src/STU_LOG.h"

#include <SDL3/SDL.h>

#define STREAM_CHUNK_FRAMES     1024

static Platform_Audio_Stream_Fn stream_fn = NULL;
static void * stream_user = NULL;
static SDL_Mutex * stream_mutex = NULL;
static SDL_AudioStream * stream = NULL;
static int16_t stream_chunk[2 * STREAM_CHUNK_FRAMES];
static uint32_t stream_rate = 0;
static volatile Platform_Audio_Stream_Tap_Fn stream_tap = NULL;

void Platform_Audio_Stream_Set_Tap(Platform_Audio_Stream_Tap_Fn tap_fn)
{
    stream_tap = tap_fn;
}

static void SDLCALL sdl3_Audio_Stream_Callback(void * userdata, SDL_AudioStream * audio_stream, int additional_amount, int total_amount)
{
    uint32_t frames_wanted = (uint32_t)additional_amount / 4;
    uint32_t chunk;

    (void)userdata;
    (void)total_amount;
    while(frames_wanted != 0)
    {
        chunk = (frames_wanted < STREAM_CHUNK_FRAMES) ? frames_wanted : STREAM_CHUNK_FRAMES;
        SDL_LockMutex(stream_mutex);
        if(stream_fn != NULL)
        {
            stream_fn(stream_user, stream_chunk, chunk);
        }
        else
        {
            SDL_memset(stream_chunk, 0, chunk * 4);
        }
        SDL_UnlockMutex(stream_mutex);
        SDL_PutAudioStreamData(audio_stream, stream_chunk, (int)(chunk * 4));
        if(stream_tap != NULL)
        {
            stream_tap((const uint8_t *)stream_chunk, (int)(chunk * 4), stream_rate);
        }
        frames_wanted -= chunk;
    }
}

int Platform_Audio_Stream_Open(uint32_t * sample_rate, Platform_Audio_Stream_Fn fn, void * user)
{
    SDL_AudioSpec spec;

#ifdef REMOM_DISABLE_AUDIO
    (void)sample_rate;
    (void)fn;
    (void)user;
    (void)spec;
    LOG_INFO(LOG_CAT_SDL3_AUDIO, "stream: not opened -- this build has no audio (DISABLE_AUDIO)");
    return -1;
#endif
    if(stream != NULL)
    {
        LOG_ERROR(LOG_CAT_SDL3_AUDIO, "stream: already open");
        return -1;
    }
    if(SDL_WasInit(SDL_INIT_AUDIO) == 0 && !SDL_InitSubSystem(SDL_INIT_AUDIO))
    {
        LOG_ERROR(LOG_CAT_SDL3_AUDIO, "stream: SDL_InitSubSystem(SDL_INIT_AUDIO) failed: %s", SDL_GetError());
        return -1;
    }
    stream_mutex = SDL_CreateMutex();
    if(stream_mutex == NULL)
    {
        LOG_ERROR(LOG_CAT_SDL3_AUDIO, "stream: SDL_CreateMutex failed: %s", SDL_GetError());
        return -1;
    }
    stream_fn = fn;
    stream_user = user;
    spec.format = SDL_AUDIO_S16;
    spec.channels = 2;
    spec.freq = (int)*sample_rate;
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, sdl3_Audio_Stream_Callback, NULL);
    if(stream == NULL)
    {
        LOG_ERROR(LOG_CAT_SDL3_AUDIO, "stream: SDL_OpenAudioDeviceStream(%u Hz, S16 stereo) failed: %s", (unsigned)*sample_rate, SDL_GetError());
        SDL_DestroyMutex(stream_mutex);
        stream_mutex = NULL;
        return -1;
    }
    if(!SDL_ResumeAudioStreamDevice(stream))
    {
        LOG_ERROR(LOG_CAT_SDL3_AUDIO, "stream: SDL_ResumeAudioStreamDevice failed: %s", SDL_GetError());
        SDL_DestroyAudioStream(stream);
        stream = NULL;
        SDL_DestroyMutex(stream_mutex);
        stream_mutex = NULL;
        return -1;
    }
    stream_rate = *sample_rate;
    LOG_INFO(LOG_CAT_SDL3_AUDIO, "stream: open, %u Hz (SDL converts to the device rate)", (unsigned)*sample_rate);
    return 0;
}

void Platform_Audio_Stream_Close(void)
{
    if(stream == NULL)
    {
        return;
    }
    SDL_DestroyAudioStream(stream);                 /* unbinds it from the device; the callback is not called again */
    stream = NULL;
    SDL_DestroyMutex(stream_mutex);
    stream_mutex = NULL;
    stream_fn = NULL;
    stream_user = NULL;
    LOG_INFO(LOG_CAT_SDL3_AUDIO, "stream: closed");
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
