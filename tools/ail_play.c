/*
    ail_play: play one MUSIC.LBX entry through the C port of AIL 2.14 out of the platform PCM stream (Platform_Audio_Stream_*), live, on
    whichever windowed backend this build has (SDL2, SDL3 or Win32) -- PLAN-AIL-Port.md Phase 2's "a hard-wired track plays".

        ail_play --music MUSIC.LBX --entry 104 --gtl FAT.OPL [--seconds 20] [--rate 44100] [--opl2]

    Besides playing it, it counts what the stream callback delivered: frames, the peak sample, and the 120 Hz services.  Exit status 0 when
    the callback delivered audio that was not silent and the services match the frames (one per rate / 120).  The rate the device actually
    consumed (frames / wall-clock seconds) is reported, not judged: it is the device's, and a device that runs slow plays the music slow.
    Whether it SOUNDS right needs ears.
*/
#include "AIL_Synth.h"
#include "Platform.h"
#include "ail_music_source.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
static void Sleep_Milliseconds(unsigned milliseconds) { Sleep(milliseconds); }
static double Seconds_Now(void)
{
    LARGE_INTEGER counter;
    LARGE_INTEGER frequency;

    QueryPerformanceCounter(&counter);
    QueryPerformanceFrequency(&frequency);
    return (double)counter.QuadPart / (double)frequency.QuadPart;
}
#else
#include <time.h>
static void Sleep_Milliseconds(unsigned milliseconds)
{
    struct timespec delay;

    delay.tv_sec = milliseconds / 1000;
    delay.tv_nsec = (long)(milliseconds % 1000) * 1000000L;
    nanosleep(&delay, NULL);
}
static double Seconds_Now(void)
{
    struct timespec now;

    clock_gettime(CLOCK_MONOTONIC, &now);
    return (double)now.tv_sec + (double)now.tv_nsec / 1e9;
}
#endif

struct s_PLAY
{
    struct s_AIL_SYNTH * ail_synth;                 /* NULL until the stream is open (the callback plays silence) */
    uint64_t frames;
    int32_t peak;
};

static struct s_PLAY play;

/* the stream callback: runs on the backend's audio thread, under Platform_Audio_Stream_Lock */
static void Play_Stream(void * user, int16_t * frames, uint32_t frame_count)
{
    uint32_t itr;
    int32_t sample;

    (void)user;
    if(play.ail_synth == NULL)
    {
        memset(frames, 0, (size_t)frame_count * 4);
        return;
    }
    AIL_Synth_Render(play.ail_synth, frames, frame_count);
    for(itr = 0; itr < 2 * frame_count; itr++)
    {
        sample = frames[itr] < 0 ? -(int32_t)frames[itr] : frames[itr];
        if(sample > play.peak)
        {
            play.peak = sample;
        }
    }
    play.frames += frame_count;
}

static void Diagnostic(void * user, const char * message)
{
    (void)user;
    fprintf(stderr, "ail_play: %s\n", message);     /* the audio thread: stderr only */
}

int main(int argc, char * argv[])
{
    const char * music_path = NULL;
    const char * gtl_path = NULL;
    long entry = -1;
    double seconds = 20.0;
    uint32_t rate = 44100;
    enum e_XMIDI_SYNTH synth = XMIDI_SYNTH_YMF262;
    struct s_AIL_MUSIC_SOURCE source;
    struct s_AIL_SYNTH * ail_synth;
    unsigned elapsed;
    unsigned total_ms;
    uint64_t frames;
    int32_t peak;
    uint32_t ticks;
    int16_t status;
    double started;
    double wall;
    double device_rate;
    double expected_services;
    int result;
    int itr;

    for(itr = 1; itr < argc; itr++)
    {
        if(strcmp(argv[itr], "--music") == 0 && itr + 1 < argc) { music_path = argv[++itr]; }
        else if(strcmp(argv[itr], "--entry") == 0 && itr + 1 < argc) { entry = strtol(argv[++itr], NULL, 0); }
        else if(strcmp(argv[itr], "--gtl") == 0 && itr + 1 < argc) { gtl_path = argv[++itr]; }
        else if(strcmp(argv[itr], "--seconds") == 0 && itr + 1 < argc) { seconds = atof(argv[++itr]); }
        else if(strcmp(argv[itr], "--rate") == 0 && itr + 1 < argc) { rate = (uint32_t)strtoul(argv[++itr], NULL, 0); }
        else if(strcmp(argv[itr], "--opl2") == 0) { synth = XMIDI_SYNTH_YM3812; }
        else
        {
            fprintf(stderr, "ail_play: ERROR: unknown or incomplete argument %s\n", argv[itr]);
            return 2;
        }
    }
    if(music_path == NULL || gtl_path == NULL || entry < 0)
    {
        fprintf(stderr, "usage: ail_play --music MUSIC.LBX --entry N --gtl FAT.OPL [--seconds S] [--rate HZ] [--opl2]\n");
        return 2;
    }
    if(AIL_Music_Source_Load(&source, music_path, entry, gtl_path) != 0)
    {
        return 1;
    }

    memset(&play, 0, sizeof(play));
    if(Platform_Audio_Stream_Open(&rate, Play_Stream, NULL) != 0)
    {
        fprintf(stderr, "ail_play: ERROR: Platform_Audio_Stream_Open failed (this backend has no audio output, or the device would not open; see the log)\n");
        return 1;
    }
    fprintf(stderr, "ail_play: stream open at %u Hz\n", (unsigned)rate);

    ail_synth = AIL_Synth_Create(synth, rate, NULL, Diagnostic, NULL);
    if(ail_synth == NULL)
    {
        fprintf(stderr, "ail_play: ERROR: AIL_Synth_Create failed (rate %u)\n", (unsigned)rate);
        Platform_Audio_Stream_Close();
        return 1;
    }
    Platform_Audio_Stream_Lock();                   /* the driver's API, "pushf / cli" */
    XMIDI_Init_Driver(AIL_Synth_Driver(ail_synth));
    result = AIL_Music_Source_Start(&source, AIL_Synth_Driver(ail_synth));
    if(result == 0)
    {
        play.ail_synth = ail_synth;
    }
    Platform_Audio_Stream_Unlock();
    if(result != 0)
    {
        Platform_Audio_Stream_Close();
        return 1;
    }

    started = Seconds_Now();
    total_ms = (unsigned)(seconds * 1000.0);
    for(elapsed = 0; elapsed < total_ms; elapsed += 100)
    {
        Sleep_Milliseconds(100);
        if((elapsed + 100) % 2000 == 0)
        {
            Platform_Audio_Stream_Lock();
            frames = play.frames;
            peak = play.peak;
            ticks = AIL_Synth_Tick(ail_synth);
            status = XMIDI_Get_Seq_Status(AIL_Synth_Driver(ail_synth), source.sequence);
            Platform_Audio_Stream_Unlock();
            fprintf(stderr, "ail_play: %5.1f s  frames %llu  services %u  peak %d  sequence status %d\n", (elapsed + 100) / 1000.0, (unsigned long long)frames, (unsigned)ticks, (int)peak, (int)status);
        }
    }

    Platform_Audio_Stream_Lock();
    frames = play.frames;
    peak = play.peak;
    ticks = AIL_Synth_Tick(ail_synth);
    play.ail_synth = NULL;
    Platform_Audio_Stream_Unlock();
    wall = Seconds_Now() - started;
    Platform_Audio_Stream_Close();
    AIL_Synth_Destroy(ail_synth);
    AIL_Music_Source_Free(&source);

    device_rate = (double)frames / wall;
    expected_services = (double)frames * XMIDI_QUANT_RATE / rate;
    fprintf(stderr, "ail_play: delivered %llu frames in %.2f s of wall clock: the device consumed %.0f frames/s (opened at %u Hz)\n", (unsigned long long)frames, wall, device_rate, (unsigned)rate);
    fprintf(stderr, "ail_play: %u services for %.1f expected from the frames; peak sample %d\n", (unsigned)ticks, expected_services, (int)peak);
    if(device_rate < 0.95 * rate || device_rate > 1.05 * rate)
    {
        fprintf(stderr, "ail_play: WARNING: the device consumed %.1f%% of its rate, so the music plays at that speed -- check the output device\n", 100.0 * device_rate / rate);
    }
    if(frames == 0 || peak < 256 || (double)ticks < expected_services - 1.0 || (double)ticks > expected_services + 1.0)
    {
        fprintf(stderr, "ail_play: FAIL -- %s\n", frames == 0 ? "the stream callback was never called" : (peak < 256 ? "the output was silent" : "the services do not match the frames"));
        return 1;
    }
    fprintf(stderr, "ail_play: OK (listen: did it sound like the 1.31 music?)\n");
    return 0;
}
