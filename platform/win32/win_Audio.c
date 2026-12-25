/*
    win_Audio.c -- the PCM stream (Platform.h Platform_Audio_Stream_*) on the native Win32 backend: waveOut (winmm), no SDL.

    WAVE_BUFFER_COUNT buffers of WAVE_BUFFER_FRAMES frames go round: a refill thread waits on the waveOut event (CALLBACK_EVENT), renders
    each finished buffer through the stream callback and writes it back.  At 44100 Hz that is 4 x 23 ms of queued audio -- MoM is turn-based
    (BRA-Native-Win32-Audio.md: low latency is not a goal).  The platform lock is a CRITICAL_SECTION the refill thread holds while it renders.
*/
#include "../include/Platform.h"
#include "../../STU/src/STU_LOG.h"

#include <windows.h>
#include <mmsystem.h>

#include <string.h>

#define WAVE_BUFFER_COUNT       4
#define WAVE_BUFFER_FRAMES      1024

static Platform_Audio_Stream_Fn stream_fn = NULL;
static void * stream_user = NULL;
static CRITICAL_SECTION stream_lock;
static HWAVEOUT wave_out = NULL;
static HANDLE wave_event = NULL;
static HANDLE wave_thread = NULL;
static volatile LONG wave_stop = 0;
static WAVEHDR wave_headers[WAVE_BUFFER_COUNT];
static int16_t wave_buffers[WAVE_BUFFER_COUNT][2 * WAVE_BUFFER_FRAMES];
static uint32_t wave_rate = 0;
static volatile Platform_Audio_Stream_Tap_Fn stream_tap = NULL;

void Platform_Audio_Stream_Set_Tap(Platform_Audio_Stream_Tap_Fn tap_fn)
{
    stream_tap = tap_fn;
}

static void win_Audio_Fill(WAVEHDR * header)
{
    EnterCriticalSection(&stream_lock);
    if(stream_fn != NULL)
    {
        stream_fn(stream_user, (int16_t *)header->lpData, WAVE_BUFFER_FRAMES);
    }
    else
    {
        memset(header->lpData, 0, header->dwBufferLength);
    }
    LeaveCriticalSection(&stream_lock);
    if(stream_tap != NULL)
    {
        stream_tap((const uint8_t *)header->lpData, (int)header->dwBufferLength, wave_rate);
    }
}

static DWORD WINAPI win_Audio_Thread(LPVOID parameter)
{
    int itr;
    MMRESULT result;

    (void)parameter;
    while(InterlockedCompareExchange(&wave_stop, 0, 0) == 0)
    {
        WaitForSingleObject(wave_event, INFINITE);
        for(itr = 0; itr < WAVE_BUFFER_COUNT; itr++)
        {
            if(InterlockedCompareExchange(&wave_stop, 0, 0) != 0)
            {
                break;
            }
            if((wave_headers[itr].dwFlags & WHDR_DONE) == 0)
            {
                continue;
            }
            win_Audio_Fill(&wave_headers[itr]);
            result = waveOutWrite(wave_out, &wave_headers[itr], sizeof(WAVEHDR));
            if(result != MMSYSERR_NOERROR)
            {
                LOG_ERROR(LOG_CAT_WIN_PFL, "audio: waveOutWrite(buffer %d) failed: MMRESULT %u", itr, (unsigned)result);
            }
        }
    }
    return 0;
}

int Platform_Audio_Stream_Open(uint32_t * sample_rate, Platform_Audio_Stream_Fn fn, void * user)
{
    WAVEFORMATEX format;
    MMRESULT result;
    int itr;

#ifdef REMOM_DISABLE_AUDIO
    (void)sample_rate;
    (void)fn;
    (void)user;
    (void)format;
    (void)result;
    (void)itr;
    LOG_INFO(LOG_CAT_WIN_PFL, "audio: stream not opened -- this build has no audio (DISABLE_AUDIO)");
    return -1;
#endif
    if(wave_out != NULL)
    {
        LOG_ERROR(LOG_CAT_WIN_PFL, "audio: stream already open");
        return -1;
    }
    InitializeCriticalSection(&stream_lock);
    stream_fn = fn;
    stream_user = user;
    wave_event = CreateEventA(NULL, FALSE, FALSE, NULL);
    if(wave_event == NULL)
    {
        LOG_ERROR(LOG_CAT_WIN_PFL, "audio: CreateEvent failed (error %lu)", (unsigned long)GetLastError());
        DeleteCriticalSection(&stream_lock);
        return -1;
    }

    memset(&format, 0, sizeof(format));
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 2;
    format.nSamplesPerSec = *sample_rate;
    format.wBitsPerSample = 16;
    format.nBlockAlign = 4;
    format.nAvgBytesPerSec = *sample_rate * 4;
    wave_rate = *sample_rate;
    result = waveOutOpen(&wave_out, WAVE_MAPPER, &format, (DWORD_PTR)wave_event, 0, CALLBACK_EVENT);
    if(result != MMSYSERR_NOERROR)
    {
        LOG_ERROR(LOG_CAT_WIN_PFL, "audio: waveOutOpen(%u Hz, 16-bit stereo) failed: MMRESULT %u", (unsigned)*sample_rate, (unsigned)result);
        wave_out = NULL;
        CloseHandle(wave_event);
        wave_event = NULL;
        DeleteCriticalSection(&stream_lock);
        return -1;
    }

    for(itr = 0; itr < WAVE_BUFFER_COUNT; itr++)
    {
        memset(&wave_headers[itr], 0, sizeof(WAVEHDR));
        wave_headers[itr].lpData = (LPSTR)wave_buffers[itr];
        wave_headers[itr].dwBufferLength = sizeof(wave_buffers[itr]);
        waveOutPrepareHeader(wave_out, &wave_headers[itr], sizeof(WAVEHDR));
        wave_headers[itr].dwFlags |= WHDR_DONE;     /* the refill thread fills every DONE buffer: all of them, the first time */
    }
    InterlockedExchange(&wave_stop, 0);
    wave_thread = CreateThread(NULL, 0, win_Audio_Thread, NULL, 0, NULL);
    if(wave_thread == NULL)
    {
        LOG_ERROR(LOG_CAT_WIN_PFL, "audio: CreateThread failed (error %lu)", (unsigned long)GetLastError());
        Platform_Audio_Stream_Close();
        return -1;
    }
    SetThreadPriority(wave_thread, THREAD_PRIORITY_TIME_CRITICAL);
    SetEvent(wave_event);                           /* start: fill and queue all buffers */
    LOG_INFO(LOG_CAT_WIN_PFL, "audio: stream open (waveOut), %u Hz, %d x %d frames", (unsigned)*sample_rate, WAVE_BUFFER_COUNT, WAVE_BUFFER_FRAMES);
    return 0;
}

void Platform_Audio_Stream_Close(void)
{
    int itr;

    if(wave_out == NULL)
    {
        return;
    }
    InterlockedExchange(&wave_stop, 1);
    if(wave_thread != NULL)
    {
        SetEvent(wave_event);
        WaitForSingleObject(wave_thread, INFINITE);
        CloseHandle(wave_thread);
        wave_thread = NULL;
    }
    waveOutReset(wave_out);                         /* returns every queued buffer as done */
    for(itr = 0; itr < WAVE_BUFFER_COUNT; itr++)
    {
        waveOutUnprepareHeader(wave_out, &wave_headers[itr], sizeof(WAVEHDR));
    }
    waveOutClose(wave_out);
    wave_out = NULL;
    CloseHandle(wave_event);
    wave_event = NULL;
    DeleteCriticalSection(&stream_lock);
    stream_fn = NULL;
    stream_user = NULL;
    LOG_INFO(LOG_CAT_WIN_PFL, "audio: stream closed");
}

void Platform_Audio_Stream_Lock(void)
{
    if(wave_out != NULL)
    {
        EnterCriticalSection(&stream_lock);
    }
}

void Platform_Audio_Stream_Unlock(void)
{
    if(wave_out != NULL)
    {
        LeaveCriticalSection(&stream_lock);
    }
}
