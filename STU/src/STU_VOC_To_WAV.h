/*
    STU_VOC_To_WAV -- read a Creative Voice File (.VOC): describe it, or convert it to a RIFF WAVE file.

    One home for ReMoM's VOC readers, which used to be four:
      - Convert_VOC_To_WAV in platform/sdl2/sdl2_Audio.c and platform/sdl3/sdl3_Audio.c, which fed SDL_mixer's sound-effect player until
        the AIL port (doc/@AI_Plans/PLAN-AIL-Port.md) replaced that path;
      - STU_SND.c's STU_Convert_VOC_To_WAV (the same 8-bit mono conversion), FUU_Convert_VOC_To_WAV (16-bit stereo) and
        Parse_VOC_LBX_Entry (the header checks and a block walk that logged what it found).
    The game itself plays VOCs with the ported AIL digital driver (ail/src/DMASOUND.c); this module is for tools and anyone who wants the
    sounds as ordinary .WAV files.

    Self-contained: C99 and the C library only, no ReMoM headers, so it can be lifted into other tools.

    The header: "Creative Voice File" 0x1A, the offset of the first block, the version, and a check code that must be ~version + 0x1234
    (SimTex's files: version 1.10, 0x010A, check code 0x1129).
    Blocks read:
      0 terminator; 1 sound data (8-bit unsigned PCM only, codec 0); 2 sound continuation; 3 silence;
      4 marker, 5 text, 6 repeat start, 7 repeat end: skipped (a repeat is played once);
      8 extended and 9 new sound data: rejected, as are packed (ADPCM) sound blocks.
    The sample rate is the first sound or silence block's, 1000000 / (256 - time constant) as the Sound Blaster has it; a file whose later
    blocks change rate is written at the first rate.  Every one of MoM's VOCs is a single 8-bit PCM block.  No resampling is done.
*/
#ifndef STU_VOC_TO_WAV_H
#define STU_VOC_TO_WAV_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define STU_VOC_TO_WAV_OK               0
#define STU_VOC_TO_WAV_BAD_HEADER       1   /* no "Creative Voice File" header, or its check code does not match its version */
#define STU_VOC_TO_WAV_BAD_BLOCK        2   /* a block running past the end of the data, or one of a type this does not read */
#define STU_VOC_TO_WAV_UNSUPPORTED      3   /* packed (ADPCM) or non-8-bit sound data */
#define STU_VOC_TO_WAV_NO_SOUND         4   /* no sound block at all */
#define STU_VOC_TO_WAV_NO_MEMORY        5
#define STU_VOC_TO_WAV_BAD_FORMAT       6   /* an output format not listed below */

/* the WAVE file's sample format */
#define STU_WAV_FORMAT_U8_MONO          0   /* the VOC's own samples, as they are: 8-bit unsigned, one channel */
#define STU_WAV_FORMAT_S16_STEREO       1   /* 16-bit signed, the sample on both channels: (sample - 128) * 256 */

typedef struct
{
    int lbx_header;                         /* 1 if a SimTex LBX sound header came first (and was skipped) */
    uint16_t data_offset;                   /* where the first block starts, from the VOC header */
    uint16_t version;                       /* 0x010A for version 1.10 */
    uint16_t check_code;
    int time_constant;                      /* the first sound or silence block's, or -1 if there is none */
    uint32_t sample_rate;                   /* Hz, from time_constant; 0 if there is none */
    uint32_t sample_count;                  /* sound and silence samples, all blocks */
    uint32_t block_count;                   /* blocks before the terminator (or the end of the data) */
} STU_VOC_INFO;

/*
    Reads the header and walks the blocks without converting anything.  voc, voc_len as for STU_VOC_To_WAV.
    Returns STU_VOC_TO_WAV_OK or one of the errors above; info is filled as far as the walk got.
*/
int STU_VOC_Info(const uint8_t * voc, uint32_t voc_len, STU_VOC_INFO * info);

/*
    voc, voc_len: the VOC data.  It may start with a 16-byte SimTex LBX sound header (0xDEAF, type 2); that is skipped.
    format: STU_WAV_FORMAT_U8_MONO or STU_WAV_FORMAT_S16_STEREO.
    wav_out, wav_len_out: on success, a malloc()ed WAVE file and its length; the caller free()s it.  On failure, NULL and 0.
    Returns STU_VOC_TO_WAV_OK or one of the errors above.
*/
int STU_VOC_To_WAV_Format(const uint8_t * voc, uint32_t voc_len, int format, uint8_t ** wav_out, uint32_t * wav_len_out);

/* STU_VOC_To_WAV_Format(..., STU_WAV_FORMAT_U8_MONO, ...) */
int STU_VOC_To_WAV(const uint8_t * voc, uint32_t voc_len, uint8_t ** wav_out, uint32_t * wav_len_out);

#ifdef __cplusplus
}
#endif

#endif /* STU_VOC_TO_WAV_H */
