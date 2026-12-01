/*
    ail_render: play one MUSIC.LBX entry through the C port of the AIL 2.14 XMIDI driver, offline, the way Master of Magic 1.31 does it
    (frozen SOUND.C Sound_Init / Sound_Play), and write the OPL register log and, optionally, a WAV rendered with Nuked-OPL3.

        ail_render --music MUSIC.LBX --entry 112 --gtl FAT.OPL [--seconds 60] [--reglog out.txt] [--wav out.wav] [--rate 49716] [--opl2]

    --reglog   one line per register write: "<tick> <register 000-1F5 hex> <value hex>"; tick = number of 1/120 s services before the write
               (0 = written during init / the start of the sequence).  Compare with tests/ail_oracle/ via tools/ail_oracle_compare.py.
    --opl2     the YM3812 (SBSTD) build instead of SBPRO2's YMF262; use FAT.AD with it.
    --opl2-stereo
               the dual-YM3812 STEREO_3812 build (SBPRO1, PAS); use FAT.AD with it.  The register log marks writes to one chip of the pair
               with 2xx (left) or 4xx (right).
    --speaker  the PC speaker (SPKR.INC IBMPC, EMULATE_MOD on): one voice, MIDI channel 2 only; --gtl is not read.  1.31 itself never plays
               music on the speaker (SOUND.c loads no music driver for it); this is for hearing the driver it carries.
    --mt32 CONTROL.ROM PCM.ROM
               the Roland MT-32 (MT32MPU) build, played by Munt with these ROMs; use FAT.MT with it.  No register log.
    --then ENTRY --then-at TICK
               a track change right after service TICK, as MAGIC.EXE goes from the intro to the main menu (Music_Release_Sequence, then
               Sound_Play): stop, release, register / install / start ENTRY on the same driver, state table and timbre cache.

    PLAN-AIL-Port.md Phase 1.
*/
#include "AIL_Synth.h"
#include "ail_music_source.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the whole file, malloc()ed; NULL if it cannot be read */
static uint8_t * Read_File(const char * path, uint32_t * size)
{
    FILE * file = fopen(path, "rb");
    uint8_t * data = NULL;
    long length;

    *size = 0;
    if(file == NULL)
    {
        return NULL;
    }
    if(fseek(file, 0, SEEK_END) == 0 && (length = ftell(file)) > 0 && fseek(file, 0, SEEK_SET) == 0)
    {
        data = (uint8_t *)malloc((size_t)length);
        if(data != NULL && fread(data, 1, (size_t)length, file) != (size_t)length)
        {
            free(data);
            data = NULL;
        }
        if(data != NULL)
        {
            *size = (uint32_t)length;
        }
    }
    fclose(file);
    return data;
}

struct s_RENDER
{
    FILE * reglog;
    struct s_AIL_SYNTH * ail_synth;
    uint32_t writes;
};

static void Observe_Register(void * user, uint32_t tick, uint16_t opl_register, uint8_t value)
{
    struct s_RENDER * render = (struct s_RENDER *)user;

    if(render->reglog != NULL)
    {
        fprintf(render->reglog, "%u %03X %02X\n", (unsigned)tick, (unsigned)opl_register, (unsigned)value);
    }
    render->writes++;
}

static void Diagnostic(void * user, const char * message)
{
    struct s_RENDER * render = (struct s_RENDER *)user;

    fprintf(stderr, "ail_render: tick %u: %s\n", (unsigned)AIL_Synth_Tick(render->ail_synth), message);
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
    struct s_AIL_MUSIC_SOURCE source;
    struct s_RENDER render;
    struct s_XMIDI_DRIVER * driver;
    FILE * wav = NULL;
    uint32_t ticks;
    uint32_t frames = 0;
    int16_t buffer[2 * 256];
    long then_entry = -1;
    uint32_t then_at = 0;
    int changed = 0;
    uint32_t chunk;
    const char * mt32_control_path = NULL;
    const char * mt32_pcm_path = NULL;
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
        else if(strcmp(argv[itr], "--opl2-stereo") == 0) { synth = XMIDI_SYNTH_YM3812_STEREO; }
        else if(strcmp(argv[itr], "--speaker") == 0) { synth = XMIDI_SYNTH_SPEAKER; }
        else if(strcmp(argv[itr], "--mt32") == 0 && itr + 2 < argc) { synth = XMIDI_SYNTH_MT32; mt32_control_path = argv[++itr]; mt32_pcm_path = argv[++itr]; }
        else if(strcmp(argv[itr], "--then") == 0 && itr + 1 < argc) { then_entry = strtol(argv[++itr], NULL, 0); }
        else if(strcmp(argv[itr], "--then-at") == 0 && itr + 1 < argc) { then_at = (uint32_t)strtoul(argv[++itr], NULL, 0); }
        else
        {
            fprintf(stderr, "ail_render: ERROR: unknown or incomplete argument %s\n", argv[itr]);
            return 2;
        }
    }
    if(music_path == NULL || gtl_path == NULL || entry < 0)
    {
        fprintf(stderr, "usage: ail_render --music MUSIC.LBX --entry N --gtl FAT.OPL [--seconds S] [--reglog FILE] [--wav FILE] [--rate HZ] [--opl2 | --mt32 CONTROL.ROM PCM.ROM]\n");
        return 2;
    }
    if(AIL_Music_Source_Load(&source, music_path, entry, gtl_path) != 0)
    {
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
    }

    render.ail_synth = AIL_Synth_Create(synth, rate, Observe_Register, Diagnostic, &render);
    if(render.ail_synth == NULL)
    {
        fprintf(stderr, "ail_render: ERROR: AIL_Synth_Create failed (rate %u)\n", (unsigned)rate);
        return 1;
    }
    if(synth == XMIDI_SYNTH_MT32)
    {
        uint32_t control_size;
        uint32_t pcm_size;
        uint8_t * control_rom = Read_File(mt32_control_path, &control_size);
        uint8_t * pcm_rom = Read_File(mt32_pcm_path, &pcm_size);

        if(control_rom == NULL || pcm_rom == NULL)
        {
            fprintf(stderr, "ail_render: ERROR: cannot read the MT-32 ROMs %s, %s\n", mt32_control_path, mt32_pcm_path);
            return 1;
        }
        if(AIL_Synth_Load_MT32_ROMs(render.ail_synth, control_rom, control_size, pcm_rom, pcm_size) == 0)
        {
            fprintf(stderr, "ail_render: ERROR: Munt did not accept the MT-32 ROMs %s (%u bytes), %s (%u bytes)\n", mt32_control_path, (unsigned)control_size, mt32_pcm_path, (unsigned)pcm_size);
            return 1;
        }
        free(control_rom);
        free(pcm_rom);
    }
    driver = AIL_Synth_Driver(render.ail_synth);
    XMIDI_Init_Driver(driver);                      /* SOUND.C Sound_Init: AIL_init_driver */
    if(AIL_Music_Source_Start(&source, driver) != 0)
    {
        return 1;
    }

    /* AIL_Synth_Render is the timer: it serves the driver every rate/120 frames */
    ticks = (uint32_t)(seconds * XMIDI_QUANT_RATE);
    while(AIL_Synth_Tick(render.ail_synth) < ticks)
    {
        /* never across a service, so a track change lands exactly between two of them */
        chunk = AIL_Synth_Frames_Until_Tick(render.ail_synth);
        chunk = (chunk == 0) ? 1 : ((chunk > 256) ? 256 : chunk);
        AIL_Synth_Render(render.ail_synth, buffer, chunk);
        if(wav != NULL)
        {
            fwrite(buffer, 4, chunk, wav);
            frames += chunk;
        }
        if(then_entry >= 0 && changed == 0 && AIL_Synth_Tick(render.ail_synth) == then_at)
        {
            if(AIL_Music_Source_Change(&source, driver, then_entry) != 0)
            {
                return 1;
            }
            changed = 1;
            fprintf(stderr, "ail_render: changed to entry %ld after service %u\n", then_entry, (unsigned)then_at);
        }
        if(XMIDI_Get_Seq_Status(driver, source.sequence) == XMIDI_SEQ_DONE)
        {
            fprintf(stderr, "ail_render: sequence done at tick %u\n", (unsigned)AIL_Synth_Tick(render.ail_synth));
            break;
        }
    }

    fprintf(stderr, "ail_render: %s entry %ld: %u register writes over %u ticks\n", music_path, entry, (unsigned)render.writes, (unsigned)AIL_Synth_Tick(render.ail_synth));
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
    AIL_Synth_Destroy(render.ail_synth);
    AIL_Music_Source_Free(&source);
    return 0;
}
