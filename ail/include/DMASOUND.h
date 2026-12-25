/*
    AIL 2.14 digital sound driver (DMASOUND.ASM: SBDIG, SBPDIG, PASDIG, ALGDIG), ported to C -- PLAN-AIL-Port.md Phase 4.

    The .VOC player of DMASOUND.ASM -- play_VOC_file, start_d_pb, stop_d_pb, pause_d_pb, cont_d_pb, get_VOC_status, format_VOC_file and
    the block walk (process_block, next_block, set_xblk, marker_num) -- with the DSP/DMA/IRQ hardware replaced by a sample pump: what a
    DMA transfer would have sent is read straight from the voice data, and the end-of-block interrupt (IRQ_play_VOC: next_block +
    process_block) runs when a block's data runs out.  DMASOUND_Mix() adds the voice into a stereo S16 buffer at the stream's rate,
    resampled linearly from the block's rate (1000000 / (256 - time constant), as set_sample_rate computes it).

    One voice, as AIL 2.x has: a new play_VOC_file stops the old one.  The game's VOCs are all type-1 8-bit PCM blocks (no ADPCM packing,
    no silence, repeat or extended blocks -- surveyed across every LBX); the other block types are ported, ADPCM packing (DSP-decoded on
    the card) is not and ends playback, reported.  Volume and pan follow set_volume's pan_graph x main_volume as a linear gain per side
    (the card's mixer steps are not modelled).  The double-buffer API (register_sb / format_sb) is not ported: MoM does not use it.
*/
#ifndef DMASOUND_H
#define DMASOUND_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* AIL.INC */
#define DMASOUND_DAC_STOPPED    0
#define DMASOUND_DAC_PAUSED     1
#define DMASOUND_DAC_PLAYING    2
#define DMASOUND_DAC_DONE       3

typedef void (*DMASOUND_Diagnostic_Fn)(void * user, const char * message);

struct s_DMASOUND_DRIVER
{
    int needs_format;                               /* NEEDS_FORMAT (the ADLIBG build): format_VOC_file makes 8-bit PCM signed */
    int has_mixer;                                  /* STEREO builds (SBPRO, PAS, ADLIBG): set_volume programs the card's mixer */
    int16_t dac_status;
    int16_t main_volume;                            /* 0-127 */
    int16_t panpot;                                 /* 0-127, 64 = centre */
    const uint8_t * block_ptr;                      /* the current block */
    const uint8_t * loop_ptr;
    uint16_t loop_cnt;
    uint8_t xblk_status;
    uint8_t xblk_tc;
    uint8_t xblk_pack;
    uint16_t current_rate;                          /* the time constant */
    int16_t stereo;
    int16_t pack_byte;
    /* the pump: what the DMA controller was working through */
    const uint8_t * dma_ptr;
    uint32_t dma_len;                               /* bytes left in the transfer */
    uint32_t silence_len;                           /* samples left in a silence block */
    int dma_signed;                                 /* the data was formatted (signed) */
    uint32_t source_rate;                           /* Hz */
    uint64_t phase;                                 /* 32.32 position between cur and next */
    int32_t cur_l;
    int32_t cur_r;
    int32_t next_l;
    int32_t next_r;
    int primed;
    DMASOUND_Diagnostic_Fn diagnostic_fn;
    void * user;
};

/* init_driver; needs_format: the ADLIBG build; has_mixer: a STEREO build; default_volume: 110 (SBPRO), 80 (PAS) or 127 */
void DMASOUND_Init_Driver(struct s_DMASOUND_DRIVER * driver, int needs_format, int has_mixer, int16_t default_volume, DMASOUND_Diagnostic_Fn diagnostic_fn, void * user);
void DMASOUND_Play_VOC_File(struct s_DMASOUND_DRIVER * driver, const uint8_t * file, int16_t block);
void DMASOUND_Format_VOC_File(struct s_DMASOUND_DRIVER * driver, uint8_t * file, int16_t block);
void DMASOUND_Start_D_PB(struct s_DMASOUND_DRIVER * driver);
void DMASOUND_Stop_D_PB(struct s_DMASOUND_DRIVER * driver);
void DMASOUND_Pause_D_PB(struct s_DMASOUND_DRIVER * driver);
void DMASOUND_Cont_D_PB(struct s_DMASOUND_DRIVER * driver);
int16_t DMASOUND_Get_VOC_Status(const struct s_DMASOUND_DRIVER * driver);
void DMASOUND_Set_D_PB_Vol(struct s_DMASOUND_DRIVER * driver, int16_t volume);
int16_t DMASOUND_Get_D_PB_Vol(const struct s_DMASOUND_DRIVER * driver);
void DMASOUND_Set_D_PB_Pan(struct s_DMASOUND_DRIVER * driver, int16_t pan);
int16_t DMASOUND_Get_D_PB_Pan(const struct s_DMASOUND_DRIVER * driver);

/* add frame_count frames of the playing voice to a stereo S16 buffer at output_rate (saturating) */
void DMASOUND_Mix(struct s_DMASOUND_DRIVER * driver, int16_t * frames, uint32_t frame_count, uint32_t output_rate);

#ifdef __cplusplus
}
#endif

#endif /* DMASOUND_H */
