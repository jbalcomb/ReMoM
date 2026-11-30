/*
    ail_render: play one MUSIC.LBX entry through the C port of the AIL 2.14 XMIDI driver, offline, the way Master of Magic 1.31 does it
    (frozen SOUND.C Sound_Init / Sound_Play), and write the OPL register log and, optionally, a WAV rendered with Nuked-OPL3.

        ail_render --music MUSIC.LBX --entry 112 --gtl FAT.OPL [--seconds 60] [--reglog out.txt] [--wav out.wav] [--rate 49716] [--opl2]

    --reglog   one line per register write: "<tick> <register 000-1F5 hex> <value hex>"; tick = number of 1/120 s services before the write
               (0 = written during init / the start of the sequence).  Compare with tests/ail_oracle/ via tools/ail_oracle_compare.py.
    --opl2     the YM3812 (SBSTD) build instead of SBPRO2's YMF262; use FAT.AD with it.

    PLAN-AIL-Port.md Phase 1.
*/
#include "XMIDI.h"
#include "opl3.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SOUND_HEADER_SIZE       16                  /* the LBX sound wrapper: DEAFh, type (1 = XMIDI), ...; SOUND.C does "sound++" (one paragraph) */
#define SOUND_MAGIC             0xDEAF
#define SOUND_TYPE_XMIDI        1
#define GAME_TIMBRE_CACHE_MAX   2000                /* SOUND.C: "the timbre cache: at most 2000 bytes" */

struct s_RENDER
{
    FILE * reglog;
    opl3_chip chip;
    int use_chip;
    uint32_t tick;
    uint32_t writes;
};

static uint8_t * Read_File(const char * path, long * size)
{
    FILE * file = fopen(path, "rb");
    uint8_t * data;

    if(file == NULL)
    {
        fprintf(stderr, "ail_render: ERROR: cannot open %s\n", path);
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    *size = ftell(file);
    fseek(file, 0, SEEK_SET);
    data = (uint8_t *)malloc((size_t)*size);
    if(data == NULL || fread(data, 1, (size_t)*size, file) != (size_t)*size)
    {
        fprintf(stderr, "ail_render: ERROR: cannot read %s (%ld bytes)\n", path, *size);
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

static void Write_Register(void * user, uint16_t opl_register, uint8_t value)
{
    struct s_RENDER * render = (struct s_RENDER *)user;

    if(render->reglog != NULL)
    {
        fprintf(render->reglog, "%u %03X %02X\n", (unsigned)render->tick, (unsigned)opl_register, (unsigned)value);
    }
    if(render->use_chip)
    {
        OPL3_WriteRegBuffered(&render->chip, opl_register, value);
    }
    render->writes++;
}

static void Diagnostic(void * user, const char * message)
{
    struct s_RENDER * render = (struct s_RENDER *)user;

    fprintf(stderr, "ail_render: tick %u: %s\n", (unsigned)render->tick, message);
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

static void Write_WAV_Header(FILE * wav, uint32_t rate, uint32_t frames)
{
    uint32_t data_bytes = frames * 4;
    uint8_t header[44];

    memcpy(header, "RIFF", 4);
    header[4] = (uint8_t)(data_bytes + 36); header[5] = (uint8_t)((data_bytes + 36) >> 8); header[6] = (uint8_t)((data_bytes + 36) >> 16); header[7] = (uint8_t)((data_bytes + 36) >> 24);
    memcpy(header + 8, "WAVEfmt ", 8);
    header[16] = 16; header[17] = 0; header[18] = 0; header[19] = 0;
    header[20] = 1; header[21] = 0;                 /* PCM */
    header[22] = 2; header[23] = 0;                 /* stereo */
    header[24] = (uint8_t)rate; header[25] = (uint8_t)(rate >> 8); header[26] = (uint8_t)(rate >> 16); header[27] = (uint8_t)(rate >> 24);
    header[28] = (uint8_t)(rate * 4); header[29] = (uint8_t)((rate * 4) >> 8); header[30] = (uint8_t)((rate * 4) >> 16); header[31] = (uint8_t)((rate * 4) >> 24);
    header[32] = 4; header[33] = 0;
    header[34] = 16; header[35] = 0;
    memcpy(header + 36, "data", 4);
    header[40] = (uint8_t)data_bytes; header[41] = (uint8_t)(data_bytes >> 8); header[42] = (uint8_t)(data_bytes >> 16); header[43] = (uint8_t)(data_bytes >> 24);
    fwrite(header, 1, sizeof(header), wav);
}

int main(int argc, char * argv[])
{
    const char * music_path = NULL;
    const char * gtl_path = NULL;
    const char * reglog_path = NULL;
    const char * wav_path = NULL;
    long entry = -1;
    double seconds = 60.0;
    uint32_t rate = 49716;
    enum e_XMIDI_SYNTH synth = XMIDI_SYNTH_YMF262;
    uint8_t * lbx;
    long lbx_size;
    uint8_t * gtl;
    long gtl_size;
    uint16_t count;
    uint32_t entry_start;
    uint32_t entry_end;
    const uint8_t * sound;
    struct s_RENDER render;
    struct s_XMIDI_DRIVER * driver;
    struct s_XMIDI_STATE * state;
    uint8_t * cache;
    uint16_t cache_size;
    int16_t sequence;
    uint16_t timbre;
    const uint8_t * timbre_data;
    FILE * wav = NULL;
    uint32_t ticks;
    uint32_t frames = 0;
    uint32_t sample_accum = 0;
    uint32_t frames_this_tick;
    int16_t buffer[2 * 1024];
    int itr;

    for(itr = 1; itr < argc; itr++)
    {
        if(strcmp(argv[itr], "--music") == 0 && itr + 1 < argc) { music_path = argv[++itr]; }
        else if(strcmp(argv[itr], "--entry") == 0 && itr + 1 < argc) { entry = strtol(argv[++itr], NULL, 0); }
        else if(strcmp(argv[itr], "--gtl") == 0 && itr + 1 < argc) { gtl_path = argv[++itr]; }
        else if(strcmp(argv[itr], "--seconds") == 0 && itr + 1 < argc) { seconds = atof(argv[++itr]); }
        else if(strcmp(argv[itr], "--reglog") == 0 && itr + 1 < argc) { reglog_path = argv[++itr]; }
        else if(strcmp(argv[itr], "--wav") == 0 && itr + 1 < argc) { wav_path = argv[++itr]; }
        else if(strcmp(argv[itr], "--rate") == 0 && itr + 1 < argc) { rate = (uint32_t)strtoul(argv[++itr], NULL, 0); }
        else if(strcmp(argv[itr], "--opl2") == 0) { synth = XMIDI_SYNTH_YM3812; }
        else
        {
            fprintf(stderr, "ail_render: ERROR: unknown or incomplete argument %s\n", argv[itr]);
            return 2;
        }
    }
    if(music_path == NULL || gtl_path == NULL || entry < 0)
    {
        fprintf(stderr, "usage: ail_render --music MUSIC.LBX --entry N --gtl FAT.OPL [--seconds S] [--reglog FILE] [--wav FILE] [--rate HZ] [--opl2]\n");
        return 2;
    }

    lbx = Read_File(music_path, &lbx_size);
    gtl = Read_File(gtl_path, &gtl_size);
    if(lbx == NULL || gtl == NULL)
    {
        return 1;
    }
    count = (uint16_t)(lbx[0] | (lbx[1] << 8));
    if(lbx_size < 8 || (lbx[2] | (lbx[3] << 8)) != 0xFEAD || entry >= count)
    {
        fprintf(stderr, "ail_render: ERROR: %s is not an LBX with entry %ld (%u entries)\n", music_path, entry, (unsigned)count);
        return 1;
    }
    entry_start = Read_LE32(lbx + 8 + 4 * entry);
    entry_end = Read_LE32(lbx + 8 + 4 * (entry + 1));
    sound = lbx + entry_start;
    if(entry_end <= entry_start + SOUND_HEADER_SIZE || (sound[0] | (sound[1] << 8)) != SOUND_MAGIC || (sound[2] | (sound[3] << 8)) != SOUND_TYPE_XMIDI)
    {
        fprintf(stderr, "ail_render: ERROR: %s entry %ld is not an XMIDI sound (magic %02X%02X, type %u)\n", music_path, entry, sound[1], sound[0], (unsigned)(sound[2] | (sound[3] << 8)));
        return 1;
    }

    memset(&render, 0, sizeof(render));
    if(reglog_path != NULL)
    {
        render.reglog = fopen(reglog_path, "w");
        if(render.reglog == NULL)
        {
            fprintf(stderr, "ail_render: ERROR: cannot write %s\n", reglog_path);
            return 1;
        }
    }
    if(wav_path != NULL)
    {
        wav = fopen(wav_path, "wb");
        if(wav == NULL)
        {
            fprintf(stderr, "ail_render: ERROR: cannot write %s\n", wav_path);
            return 1;
        }
        Write_WAV_Header(wav, rate, 0);
        render.use_chip = 1;
        OPL3_Reset(&render.chip, rate);
    }

    /* SOUND.C Sound_Init: AIL_init_driver, the state table, the timbre cache (capped at 2000 bytes) */
    driver = (struct s_XMIDI_DRIVER *)malloc(sizeof(*driver));
    state = (struct s_XMIDI_STATE *)malloc(XMIDI_Get_State_Size());
    XMIDI_Driver_Create(driver, synth, Write_Register, Diagnostic, &render);
    XMIDI_Init_Driver(driver);
    cache_size = YAMAHA_Get_Cache_Size(driver);
    if(cache_size > GAME_TIMBRE_CACHE_MAX)
    {
        cache_size = GAME_TIMBRE_CACHE_MAX;
    }
    cache = (uint8_t *)malloc(cache_size);
    YAMAHA_Define_Cache(driver, cache, cache_size);

    /* SOUND.C Sound_Play, XMIDI: register sequence 0, install every requested timbre, start */
    sequence = XMIDI_Register_Seq(driver, sound + SOUND_HEADER_SIZE, 0, state, NULL);
    if(sequence == -1)
    {
        fprintf(stderr, "ail_render: ERROR: AIL_register_sequence failed for %s entry %ld\n", music_path, entry);
        return 1;
    }
    while((timbre = YAMAHA_Get_Request(driver, sequence)) != 0xFFFF)
    {
        timbre_data = Timbre_Load(gtl, gtl_size, (uint8_t)(timbre >> 8), (uint8_t)(timbre & 0xFF));
        if(timbre_data == NULL)
        {
            fprintf(stderr, "ail_render: ERROR: timbre bank %u patch %u not in %s (the game stops with SND_ERR_TIMBRE)\n", (unsigned)(timbre >> 8), (unsigned)(timbre & 0xFF), gtl_path);
            return 1;
        }
        YAMAHA_Install_Timbre(driver, (uint8_t)(timbre >> 8), (uint8_t)(timbre & 0xFF), timbre_data);
    }
    XMIDI_Start_Seq(driver, sequence);

    /* the timer: serve_driver at 120 Hz; between services, rate/120 frames of chip output */
    ticks = (uint32_t)(seconds * XMIDI_QUANT_RATE);
    for(render.tick = 1; render.tick <= ticks; render.tick++)
    {
        XMIDI_Serve_Driver(driver);
        if(wav != NULL)
        {
            sample_accum += rate;
            frames_this_tick = sample_accum / XMIDI_QUANT_RATE;
            sample_accum %= XMIDI_QUANT_RATE;
            while(frames_this_tick != 0)
            {
                uint32_t chunk = (frames_this_tick > 1024) ? 1024 : frames_this_tick;
                OPL3_GenerateStream(&render.chip, buffer, chunk);
                fwrite(buffer, 4, chunk, wav);
                frames += chunk;
                frames_this_tick -= chunk;
            }
        }
        if(XMIDI_Get_Seq_Status(driver, sequence) == XMIDI_SEQ_DONE)
        {
            fprintf(stderr, "ail_render: sequence done at tick %u\n", (unsigned)render.tick);
            break;
        }
    }

    fprintf(stderr, "ail_render: %s entry %ld: %u register writes over %u ticks\n", music_path, entry, (unsigned)render.writes, (unsigned)(render.tick > ticks ? ticks : render.tick));
    if(render.reglog != NULL)
    {
        fclose(render.reglog);
    }
    if(wav != NULL)
    {
        fseek(wav, 0, SEEK_SET);
        Write_WAV_Header(wav, rate, frames);
        fclose(wav);
    }
    free(cache);
    free(state);
    free(driver);
    free(gtl);
    free(lbx);
    return 0;
}
