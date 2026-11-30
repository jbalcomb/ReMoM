/*
    sdl2_Audio.c -- the SDL2 audio device.

    The game's music and sound effects are AIL's (MoX/src/AIL.c on the ail/ library), mixed into one PCM stream (sdl2_Audio_Stream.c).
    This file only opens the device, with SDL2_mixer, so the stream can ride its music hook and the demo capture can tap its post-mix.

    Until the AIL port (doc/@AI_Plans/PLAN-AIL-Port.md, Phase 5) it also played the game's sounds itself: XMIDI music converted to MIDI
    for SDL2_mixer's MIDI player (FluidSynth on Linux, with a soundfont search), and VOC effects converted to WAV.  The converters live
    on in STU/src/STU_XMI_To_MID.c and STU/src/STU_VOC_To_WAV.c; the rest is in git history.
*/
#ifndef NO_SOUND_LIBRARY

#include "../../STU/src/STU_LOG.h"

#include <SDL_mixer.h>

#include "sdl2_Audio.h"
#include "../include/Platform_Capture.h"

/* CLAUDE: demo A/V capture -- defined below, called from sdl2_Audio_Init() above the definition. */
static void sdl2_Capture_Install_Audio_Tap(void);

void sdl2_Audio_Init(void)
{
    if(Mix_OpenAudio(44100, AUDIO_S16SYS, 2, 1024) < 0)
    {
        LOG_ERROR(LOG_CAT_SDL2_AUDIO, "Mix_OpenAudio() failed, so no sound: %s", Mix_GetError());
        return;
    }
    LOG_INFO(LOG_CAT_SDL2_AUDIO, "Mix_OpenAudio(): device open");

    /* CLAUDE: install the demo-capture post-mix tap now that the device is open. */
    sdl2_Capture_Install_Audio_Tap();
}

void sdl2_Audio_Deinit(void)
{
    Mix_CloseAudio();
    Mix_Quit();
}

/* CLAUDE: demo A/V capture -- SDL_mixer post-mix tap.  Mix_SetPostMix hands us the FINAL mixed
   device stream (music + all SFX channels), i.e. exactly what the player hears, already summed and
   already in the device format.  Writing that gives an audio track that lines up with the captured
   video by construction.  Costs nothing when no capture is running.
   See doc/@AI_Plans/PRD-Scripted-Demo-Capture.md. */
static void sdl2_Capture_PostMix(void * userdata, uint8_t * stream, int len)
{
    (void)userdata;

    if(Platform_Capture_Active())
    {
        Platform_Capture_Audio(stream, len);
    }
}

/* CLAUDE: declare the opened device's real format to the capture module and install the tap.  Called
   right after the mixer is open, so a capture started later already has a correct WAV header. */
static void sdl2_Capture_Install_Audio_Tap(void)
{
    int frequency = 0;
    int channels = 0;
    uint16_t format = 0;

    if(Mix_QuerySpec(&frequency, &format, &channels) == 0)
    {
        LOG_INFO(LOG_CAT_SDL2_AUDIO, "capture: Mix_QuerySpec failed; demo audio capture unavailable");
        return;
    }

    /* CLAUDE: use SDL's own accessors -- do NOT hand-roll this bitfield.  An earlier version tested
       0x8000 for "is float", but in SDL that bit is SDL_AUDIO_MASK_SIGNED; float is 0x100.  The
       result was every capture labelling signed 16-bit PCM as IEEE_FLOAT in the WAV header, which
       ffmpeg then reported as codec_name=unknown. */
    Platform_Capture_Set_Audio_Format(frequency, channels, (int)SDL_AUDIO_BITSIZE(format), SDL_AUDIO_ISFLOAT(format) ? 1 : 0);

    Mix_SetPostMix(sdl2_Capture_PostMix, NULL);
}

#endif
