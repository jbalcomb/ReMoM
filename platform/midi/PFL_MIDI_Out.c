/*
    Platform_MIDI_Out_* -- see Platform.h.  The system's MIDI synth, for the game's General MIDI choice (MoX/src/AIL.c).

    Windows: winmm's MIDI mapper (MIDI_MAPPER: normally the Microsoft GS Wavetable Synth that comes with Windows).  Short messages go out
    with midiOutShortMsg; system exclusive with midiOutLongMsg, waited on until the synth has taken it.
    Elsewhere there is no synth every system has (Linux needs a running software synth on ALSA's sequencer, macOS an Audio Unit), so
    Platform_MIDI_Out_Available() says no and the game plays the Sound Blaster Pro 2's music instead.
*/
#include "../include/Platform.h"
#include "../../STU/src/STU_LOG.h"

#if defined(_WIN32)

#include <windows.h>
#include <mmsystem.h>

static HMIDIOUT midi_out = NULL;

int Platform_MIDI_Out_Available(void)
{
    return (midiOutGetNumDevs() > 0) ? 1 : 0;
}

int Platform_MIDI_Out_Open(void)
{
    MMRESULT result;

    if(midi_out != NULL)
    {
        return 0;
    }
    result = midiOutOpen(&midi_out, MIDI_MAPPER, 0, 0, CALLBACK_NULL);
    if(result != MMSYSERR_NOERROR)
    {
        LOG_ERROR(LOG_CAT_PFL, "MIDI out: midiOutOpen(MIDI_MAPPER) failed: MMRESULT %u", (unsigned)result);
        midi_out = NULL;
        return -1;
    }
    LOG_INFO(LOG_CAT_PFL, "MIDI out: open on the MIDI mapper (%u device(s))", (unsigned)midiOutGetNumDevs());
    return 0;
}

void Platform_MIDI_Out_Send(const uint8_t * message, uint32_t length)
{
    MIDIHDR header;
    DWORD packed;
    int spins;

    if(midi_out == NULL || message == NULL || length == 0)
    {
        return;
    }
    if(message[0] != 0xF0)
    {
        packed = (DWORD)message[0] | ((length > 1) ? ((DWORD)message[1] << 8) : 0) | ((length > 2) ? ((DWORD)message[2] << 16) : 0);
        midiOutShortMsg(midi_out, packed);
        return;
    }
    memset(&header, 0, sizeof(header));
    header.lpData = (LPSTR)message;
    header.dwBufferLength = length;
    header.dwBytesRecorded = length;
    if(midiOutPrepareHeader(midi_out, &header, sizeof(header)) != MMSYSERR_NOERROR)
    {
        return;
    }
    if(midiOutLongMsg(midi_out, &header, sizeof(header)) == MMSYSERR_NOERROR)
    {
        for(spins = 0; spins < 200 && (header.dwFlags & MHDR_DONE) == 0; spins++)     /* the synth takes it at once; give up after ~200 ms */
        {
            Sleep(1);
        }
    }
    midiOutUnprepareHeader(midi_out, &header, sizeof(header));
}

void Platform_MIDI_Out_Close(void)
{
    if(midi_out == NULL)
    {
        return;
    }
    midiOutReset(midi_out);                         /* all notes off */
    midiOutClose(midi_out);
    midi_out = NULL;
    LOG_INFO(LOG_CAT_PFL, "MIDI out: closed");
}

#else

int Platform_MIDI_Out_Available(void)
{
    return 0;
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

#endif
