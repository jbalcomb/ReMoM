/*
    STU_VOC_To_WAV -- convert a Creative Voice File (.VOC) to a RIFF WAVE file (8-bit unsigned mono PCM).

    Moved here from platform/sdl2/sdl2_Audio.c and platform/sdl3/sdl3_Audio.c, where it fed SDL_mixer's sound-effect player until the AIL
    port (doc/@AI_Plans/PLAN-AIL-Port.md) replaced that path.  The game itself now plays VOCs with the ported AIL digital driver
    (ail/src/DMASOUND.c); this module is for tools and anyone who wants the sounds as ordinary .WAV files.

    Self-contained: C99 and the C library only, no ReMoM headers, so it can be lifted into other tools.

    Blocks read (Creative's VOC format, version 1.10 as SimTex's files are):
      0 terminator; 1 sound data (8-bit unsigned PCM only, codec 0); 2 sound continuation; 3 silence (written as 0x80 samples);
      4 marker, 5 text, 6 repeat start, 7 repeat end: skipped (a repeat is played once);
      8 extended and 9 new sound data: rejected, as are packed (ADPCM) sound blocks.
    The sample rate is the first sound block's, 1000000 / (256 - time constant) as the Sound Blaster has it; a file whose later blocks
    change rate is written at the first rate.  Every one of MoM's VOCs is a single 8-bit PCM block.
*/
#ifndef STU_VOC_TO_WAV_H
#define STU_VOC_TO_WAV_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define STU_VOC_TO_WAV_OK               0
#define STU_VOC_TO_WAV_BAD_HEADER       1   /* no "Creative Voice File" header */
#define STU_VOC_TO_WAV_BAD_BLOCK        2   /* a block running past the end of the data, or one of a type this does not read */
#define STU_VOC_TO_WAV_UNSUPPORTED      3   /* packed (ADPCM) or non-8-bit sound data */
#define STU_VOC_TO_WAV_NO_SOUND         4   /* no sound block at all */
#define STU_VOC_TO_WAV_NO_MEMORY        5

/*
    voc, voc_len: the VOC data.  It may start with a 16-byte SimTex LBX sound header (0xDEAF, type 2); that is skipped.
    wav_out, wav_len_out: on success, a malloc()ed WAVE file and its length; the caller free()s it.  On failure, NULL and 0.
    Returns STU_VOC_TO_WAV_OK or one of the errors above.
*/
int STU_VOC_To_WAV(const uint8_t * voc, uint32_t voc_len, uint8_t ** wav_out, uint32_t * wav_len_out);

#ifdef __cplusplus
}
#endif

#endif /* STU_VOC_TO_WAV_H */
