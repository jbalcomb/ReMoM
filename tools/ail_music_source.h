/*
    ail_music_source: what the AIL tools (ail_render, ail_play) share -- reading a MUSIC.LBX XMIDI entry and a Global Timbre Library, and
    starting a sequence the way Master of Magic 1.31 does (frozen SOUND.C Sound_Init / Sound_Play / Timbre_Load).
*/
#ifndef AIL_MUSIC_SOURCE_H
#define AIL_MUSIC_SOURCE_H

#include "XMIDI.h"

struct s_AIL_MUSIC_SOURCE
{
    uint8_t * lbx;
    long lbx_size;
    uint8_t * gtl;
    long gtl_size;
    const uint8_t * xmidi;                          /* the entry's XMIDI image, after the 16-byte LBX sound header */
    struct s_XMIDI_STATE * state;
    uint8_t * cache;
    int16_t sequence;
};

/* read music_path's entry and gtl_path; 0 on success, else -1 with the reason on stderr */
int AIL_Music_Source_Load(struct s_AIL_MUSIC_SOURCE * source, const char * music_path, long entry, const char * gtl_path);

/* Sound_Init's timbre cache (the driver's size, capped at 2000 bytes) and Sound_Play's register / request-and-install / start;
   the driver is XMIDI_Init_Driver'd already.  0 on success, else -1 with the reason on stderr */
int AIL_Music_Source_Start(struct s_AIL_MUSIC_SOURCE * source, struct s_XMIDI_DRIVER * driver);

/* a track change, as MAGIC.EXE does it from the intro to the main menu (frozen MAGIC.C: Music_Release_Sequence(); Sound_Play(music)):
   stop the sequence if it is playing, release it, then Sound_Play's register / request-and-install / start of entry's XMIDI on the same
   state table and timbre cache.  0 on success, else -1 with the reason on stderr */
int AIL_Music_Source_Change(struct s_AIL_MUSIC_SOURCE * source, struct s_XMIDI_DRIVER * driver, long entry);

void AIL_Music_Source_Free(struct s_AIL_MUSIC_SOURCE * source);

#endif /* AIL_MUSIC_SOURCE_H */
