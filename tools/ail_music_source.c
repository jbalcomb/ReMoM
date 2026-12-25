/*
    ail_music_source -- see ail_music_source.h
*/
#include "ail_music_source.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SOUND_HEADER_SIZE       16                  /* the LBX sound wrapper: DEAFh, type (1 = XMIDI), ...; SOUND.C does "sound++" (one paragraph) */
#define SOUND_MAGIC             0xDEAF
#define SOUND_TYPE_XMIDI        1
#define GAME_TIMBRE_CACHE_MAX   2000                /* SOUND.C: "the timbre cache: at most 2000 bytes" */

static uint8_t * Read_File(const char * path, long * size)
{
    FILE * file = fopen(path, "rb");
    uint8_t * data;

    if(file == NULL)
    {
        fprintf(stderr, "ail: ERROR: cannot open %s\n", path);
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    *size = ftell(file);
    fseek(file, 0, SEEK_SET);
    data = (uint8_t *)malloc((size_t)*size);
    if(data == NULL || fread(data, 1, (size_t)*size, file) != (size_t)*size)
    {
        fprintf(stderr, "ail: ERROR: cannot read %s (%ld bytes)\n", path, *size);
        fclose(file);
        free(data);
        return NULL;
    }
    fclose(file);
    return data;
}

static uint32_t Read_LE32(const uint8_t * p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* SOUND.C Timbre_Load: walk the GTL index ({char patch; char bank; long offset;}, bank -1 ends it); the timbre is a word length, then data */
static const uint8_t * Timbre_Load(const uint8_t * gtl, long gtl_size, uint8_t bank, uint8_t patch)
{
    long pos;
    uint32_t offset;

    for(pos = 0; pos + 6 <= gtl_size; pos += 6)
    {
        if((int8_t)gtl[pos + 1] == -1)
        {
            return NULL;
        }
        if(gtl[pos + 1] == bank && gtl[pos] == patch)
        {
            offset = Read_LE32(gtl + pos + 2);
            if((long)offset + 2 > gtl_size)
            {
                return NULL;
            }
            return gtl + offset;
        }
    }
    return NULL;
}

/* entry's XMIDI image (after the 16-byte LBX sound header), or NULL with the reason on stderr */
static const uint8_t * Find_XMIDI(const struct s_AIL_MUSIC_SOURCE * source, long entry)
{
    uint16_t count;
    uint32_t entry_start;
    uint32_t entry_end;
    const uint8_t * sound;

    count = (uint16_t)(source->lbx[0] | (source->lbx[1] << 8));
    if(source->lbx_size < 8 || (source->lbx[2] | (source->lbx[3] << 8)) != 0xFEAD || entry < 0 || entry >= count)
    {
        fprintf(stderr, "ail: ERROR: not an LBX with entry %ld (%u entries)\n", entry, (unsigned)count);
        return NULL;
    }
    entry_start = Read_LE32(source->lbx + 8 + 4 * entry);
    entry_end = Read_LE32(source->lbx + 8 + 4 * (entry + 1));
    sound = source->lbx + entry_start;
    if(entry_end <= entry_start + SOUND_HEADER_SIZE || (long)entry_end > source->lbx_size || (sound[0] | (sound[1] << 8)) != SOUND_MAGIC || (sound[2] | (sound[3] << 8)) != SOUND_TYPE_XMIDI)
    {
        fprintf(stderr, "ail: ERROR: entry %ld is not an XMIDI sound (magic %02X%02X, type %u)\n", entry, sound[1], sound[0], (unsigned)(sound[2] | (sound[3] << 8)));
        return NULL;
    }
    return sound + SOUND_HEADER_SIZE;
}

int AIL_Music_Source_Load(struct s_AIL_MUSIC_SOURCE * source, const char * music_path, long entry, const char * gtl_path)
{
    memset(source, 0, sizeof(*source));
    source->sequence = -1;
    source->lbx = Read_File(music_path, &source->lbx_size);
    source->gtl = Read_File(gtl_path, &source->gtl_size);
    if(source->lbx == NULL || source->gtl == NULL)
    {
        return -1;
    }
    source->xmidi = Find_XMIDI(source, entry);
    return (source->xmidi == NULL) ? -1 : 0;
}

/* Sound_Play, XMIDI: register sequence 0, install every requested timbre, start */
static int Register_And_Start(struct s_AIL_MUSIC_SOURCE * source, struct s_XMIDI_DRIVER * driver)
{
    uint16_t timbre;
    const uint8_t * timbre_data;

    source->sequence = XMIDI_Register_Seq(driver, source->xmidi, 0, source->state, NULL);
    if(source->sequence == -1)
    {
        fprintf(stderr, "ail: ERROR: AIL_register_sequence failed\n");
        return -1;
    }
    while((timbre = XMIDI_Synth_Get_Request(driver, source->sequence)) != 0xFFFF)
    {
        timbre_data = Timbre_Load(source->gtl, source->gtl_size, (uint8_t)(timbre >> 8), (uint8_t)(timbre & 0xFF));
        if(timbre_data == NULL)
        {
            fprintf(stderr, "ail: ERROR: timbre bank %u patch %u not in the timbre file (the game stops with SND_ERR_TIMBRE)\n", (unsigned)(timbre >> 8), (unsigned)(timbre & 0xFF));
            return -1;
        }
        XMIDI_Synth_Install_Timbre(driver, (uint8_t)(timbre >> 8), (uint8_t)(timbre & 0xFF), timbre_data);
    }
    XMIDI_Start_Seq(driver, source->sequence);
    return 0;
}

int AIL_Music_Source_Change(struct s_AIL_MUSIC_SOURCE * source, struct s_XMIDI_DRIVER * driver, long entry)
{
    const uint8_t * xmidi = Find_XMIDI(source, entry);

    if(xmidi == NULL)
    {
        return -1;
    }
    /* SOUND.C Music_Release_Sequence: AIL_sequence_status == 1 -> AIL_stop_sequence; AIL_release_sequence_handle */
    if(source->sequence != -1)
    {
        if(XMIDI_Get_Seq_Status(driver, source->sequence) == XMIDI_SEQ_PLAYING)
        {
            XMIDI_Stop_Seq(driver, source->sequence);
        }
        XMIDI_Release_Seq(driver, source->sequence);
        source->sequence = -1;
    }
    source->xmidi = xmidi;
    return Register_And_Start(source, driver);
}

int AIL_Music_Source_Start(struct s_AIL_MUSIC_SOURCE * source, struct s_XMIDI_DRIVER * driver)
{
    uint16_t cache_size;

    /* Sound_Init: the state table, the timbre cache (capped at 2000 bytes) */
    source->state = (struct s_XMIDI_STATE *)malloc(XMIDI_Get_State_Size());
    cache_size = XMIDI_Synth_Get_Cache_Size(driver);
    if(cache_size > GAME_TIMBRE_CACHE_MAX)
    {
        cache_size = GAME_TIMBRE_CACHE_MAX;
    }
    source->cache = (uint8_t *)malloc(cache_size);
    if(source->state == NULL || source->cache == NULL)
    {
        fprintf(stderr, "ail: ERROR: out of memory for the state table / timbre cache\n");
        return -1;
    }
    XMIDI_Synth_Define_Cache(driver, source->cache, cache_size);

    return Register_And_Start(source, driver);
}

void AIL_Music_Source_Free(struct s_AIL_MUSIC_SOURCE * source)
{
    free(source->cache);
    free(source->state);
    free(source->gtl);
    free(source->lbx);
    memset(source, 0, sizeof(*source));
}
