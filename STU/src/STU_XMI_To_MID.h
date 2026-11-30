/*
    STU_XMI_To_MID -- convert an XMIDI (.XMI) sequence to a Standard MIDI File (format 0).

    Moved here from platform/sdl2/sdl2_Audio.c and platform/sdl3/sdl3_Audio.c, where it fed SDL_mixer's MIDI player until the AIL port
    (doc/@AI_Plans/PLAN-AIL-Port.md) replaced that path.  The conversion is 1oom's (src/fmt_mus.c, GPLv2+), by way of those files.

    Self-contained: C99 and the C library only, no ReMoM headers, so it can be lifted into other tools.

    What it does:
      - takes the first sequence of an XMIDI file (FORM XMID, or a bare FORM XDIR/CAT XMID wrapper as SimTex's LBX music entries have);
      - turns XMIDI's note-on-with-duration into a note-on plus a note-off at the right time;
      - drops the AIL-specific controllers (0x20-0x2E, 0x3A-0x3F, 0x6E-0x78) and the tempo meta events;
      - ends the track at the first AIL "NEXT/BREAK" (controller 0x75), and reports through *loops whether a "FOR" (0x74) came before it,
        so the caller can loop the result;
      - writes 60 ticks per quarter note, XMIDI's fixed 120 Hz clock at the default 500000 us per quarter note.

    It does not keep bank changes from the TIMB chunk, nested loops, or sequences after the first.
*/
#ifndef STU_XMI_TO_MID_H
#define STU_XMI_TO_MID_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define STU_XMI_TO_MID_OK               0
#define STU_XMI_TO_MID_BAD_HEADER       1   /* no FORM ... TIMB/EVNT where one was looked for */
#define STU_XMI_TO_MID_BAD_EVENT        2   /* a note-off, an unknown event, or an event running past the end of the data */
#define STU_XMI_TO_MID_TOO_MANY_NOTES   3   /* more notes sounding at once than the note-off table holds (32) */
#define STU_XMI_TO_MID_NO_MEMORY        4

/*
    xmi, xmi_len: the XMIDI data.  It may start with a 16-byte SimTex LBX sound header (0xDEAF, type 1); that is skipped.
    mid_out, mid_len_out: on success, a malloc()ed Standard MIDI File and its length; the caller free()s it.  On failure, NULL and 0.
    loops_out: may be NULL; set to 1 when the sequence ends at an AIL loop (FOR ... NEXT), else 0.
    Returns STU_XMI_TO_MID_OK or one of the errors above.
*/
int STU_XMI_To_MID(const uint8_t * xmi, uint32_t xmi_len, uint8_t ** mid_out, uint32_t * mid_len_out, int * loops_out);

#ifdef __cplusplus
}
#endif

#endif /* STU_XMI_TO_MID_H */
