/*
    CLAUDE: the AIL 2.14 API module (AIL.ASM, linked into WIZARDS.EXE / MAGIC.EXE as AIL.OBJ) in C -- PLAN-AIL-Port.md Phase 3.

    The file used to hold empty stubs of the AIL.H prototypes.  The XMIDI and installation services now drive the C port of the drivers
    (ail/: XMIDI.ASM + YAMAHA.INC) and play out of the platform PCM stream (Platform.h Platform_Audio_Stream_*):

      - AIL_register_driver() takes the driver image the game loaded from SNDDRV.LBX and reads its Driver Description Table the way the
        image's own describe_driver does (driver_index -> function 100 -> "mov ax,OFFSET DDT").  The DDT's drvr_type and data_suffix pick
        the C driver: XMIDI "OPL" -> YMF262, "AD" -> YM3812, "MT" (Roland MT-32) -> MT32.INC played by Munt when the MT-32 ROMs are there
        (MT32_CONTROL.ROM, MT32_PCM.ROM: the user-data folder, then the game data), else YMF262 with the suffix "OPL" so FAT.OPL is loaded.  The dual-OPL2 builds (SB Pro 1, PAS 8: "AD" with stereo) and the Ad Lib Gold / PAS 16 OPL3 variants are played by the
        mono YM3812 / the SBPRO2 YMF262 path -- reported in the log.  DSP drivers (type 2) get the C port of DMASOUND.ASM's .VOC player
        (ail/src/DMASOUND.c, Phase 4), mixed into the same stream after the music.
      - The DOS timer (AIL_register_timer, INT 8 at the driver's service_rate) is the stream: AIL_Synth_Render() calls serve_driver
        every 1/120 s of samples on the audio thread.  Every call into the driver here runs under Platform_Audio_Stream_Lock(), which is
        what AIL's "pushf / cli" did.
      - No stream (windowless, no device): the driver is still created and every call works; nothing renders, so a sequence never
        advances or ends.

    The timer services, and the digital double-buffer services (AIL_register_sound_buffer & co., unused by MoM), stay stubs.
*/
#include "AIL.h"

#include "AIL_Synth.h"
#include "DMASOUND.h"
#include "../../platform/include/Platform.h"
#include "../../STU/src/STU_LOG.h"
#include "../../STU/src/STU_GRAF.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AIL_MAX_DRIVERS         16
#define AIL_STREAM_RATE         44100
#define AIL_DESC_DRVR           100                 /* AIL.INC: describe_driver's function number in driver_index */
#define AIL_STREAM_DEFAULT_VOLUME   60              /* percent: ReMoM.ini [Audio] volume's default */
#define AIL_STREAM_CHUNK_FRAMES     1024

enum e_AIL_DRIVER_KIND
{
    AIL_DRIVER_FREE = 0,
    AIL_DRIVER_XMIDI = 1,
    AIL_DRIVER_DSP = 2
};

struct s_AIL_DRIVER
{
    enum e_AIL_DRIVER_KIND kind;
    drvr_desc desc;                                 /* the image's DDT, as AIL.H's struct (its far pointer is wider here than in the image) */
    char device_name[64];
    enum e_XMIDI_SYNTH synth;
    struct s_AIL_SYNTH * ail_synth;                 /* XMIDI: created by AIL_init_driver */
    struct s_DMASOUND_DRIVER dmasound;              /* DSP: set up by AIL_init_driver */
    int dmasound_ready;
};

static struct s_AIL_DRIVER ail_drivers[AIL_MAX_DRIVERS];
static int ail_stream_open = 0;
static uint32_t ail_stream_rate = AIL_STREAM_RATE;
static struct s_AIL_SYNTH * ail_stream_synth = NULL;   /* the XMIDI driver the stream renders */
static struct s_DMASOUND_DRIVER * ail_stream_dmasound = NULL;  /* the DSP driver the stream mixes in */
static volatile int32_t ail_stream_volume_q16 = (AIL_STREAM_DEFAULT_VOLUME * 65536) / 100;  /* the host's volume knob, 1.0 = 65536 */
static int16_t ail_stream_effects[2 * AIL_STREAM_CHUNK_FRAMES];

#define AIL_MT32_CONTROL_ROM    "MT32_CONTROL.ROM"
#define AIL_MT32_PCM_ROM        "MT32_PCM.ROM"
static uint8_t * ail_mt32_control_rom = NULL;      /* the MT-32 ROMs, read once; AIL_Synth keeps its own copy */
static uint32_t ail_mt32_control_rom_size = 0;
static uint8_t * ail_mt32_pcm_rom = NULL;
static uint32_t ail_mt32_pcm_rom_size = 0;

static uint16_t AIL_Read_Word(const uint8_t * p)
{
    return (uint16_t)(p[0] | (p[1] << 8));
}

/* the whole file, from the user-data folder, else from the game data; NULL if neither has it */
static uint8_t * AIL_Read_ROM(const char * name, uint32_t * size)
{
    FILE * file = STU_GRAF_Open_User(name, "rb");
    uint8_t * data = NULL;
    long length = 0;

    *size = 0;
    if(file == NULL)
    {
        file = STU_GRAF_Open_Asset(name, "rb");
    }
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
    }
    fclose(file);
    if(data != NULL)
    {
        *size = (uint32_t)length;
    }
    return data;
}

/* reads the MT-32 ROMs once; 1 if both are there and Munt recognizes them */
static int AIL_Load_MT32_ROMs(void)
{
    const char * control_id = NULL;
    const char * pcm_id = NULL;

    if(ail_mt32_control_rom != NULL && ail_mt32_pcm_rom != NULL)
    {
        return 1;
    }
    ail_mt32_control_rom = AIL_Read_ROM(AIL_MT32_CONTROL_ROM, &ail_mt32_control_rom_size);
    ail_mt32_pcm_rom = AIL_Read_ROM(AIL_MT32_PCM_ROM, &ail_mt32_pcm_rom_size);
    if(ail_mt32_control_rom == NULL || ail_mt32_pcm_rom == NULL)
    {
        LOG_WARN(LOG_CAT_STU_SND, "AIL: no MT-32 ROMs: %s %s, %s %s (the user-data folder, then the game data)", AIL_MT32_CONTROL_ROM, (ail_mt32_control_rom != NULL) ? "found" : "missing", AIL_MT32_PCM_ROM, (ail_mt32_pcm_rom != NULL) ? "found" : "missing");
    }
    else if(AIL_Synth_Identify_MT32_ROMs(ail_mt32_control_rom, ail_mt32_control_rom_size, ail_mt32_pcm_rom, ail_mt32_pcm_rom_size, &control_id, &pcm_id) == 0)
    {
        LOG_WARN(LOG_CAT_STU_SND, "AIL: the MT-32 ROMs are not ones Munt knows: %s (%u bytes) is %s, %s (%u bytes) is %s", AIL_MT32_CONTROL_ROM, (unsigned)ail_mt32_control_rom_size, (control_id != NULL) ? control_id : "not a control ROM", AIL_MT32_PCM_ROM, (unsigned)ail_mt32_pcm_rom_size, (pcm_id != NULL) ? pcm_id : "not a PCM ROM");
    }
    else
    {
        LOG_INFO(LOG_CAT_STU_SND, "AIL: MT-32 ROMs: %s, %s", control_id, pcm_id);
        return 1;
    }
    free(ail_mt32_control_rom);
    free(ail_mt32_pcm_rom);
    ail_mt32_control_rom = NULL;
    ail_mt32_pcm_rom = NULL;
    return 0;
}

/* CLAUDE: not AIL -- see AIL.h */
int AIL_MT32_ROMs_Available(void)
{
    return AIL_Load_MT32_ROMs();
}

static int ail_general_midi = 0;                    /* CLAUDE: not AIL -- the MT-32 driver plays to the system's General MIDI synth */
static int ail_midi_out_open = 0;

void AIL_Set_General_MIDI(int general_midi)
{
    ail_general_midi = (general_midi != 0) ? 1 : 0;
}

int AIL_General_MIDI_Available(void)
{
    return Platform_MIDI_Out_Available();
}

static void AIL_General_MIDI_Send(void * user, const uint8_t * message, uint32_t length)
{
    (void)user;
    Platform_MIDI_Out_Send(message, length);
}

/* CLAUDE: not AIL -- REMOM_MIDI_LOG=FILE writes every MIDI byte the MT-32 driver sends, "<tick> <byte hex>" a line (tick = 1/120 s
   services so far), for comparing with OG 1.31's MIDI output (tools/ail_capture_opl_oracle.py --midi, tools/ail_midi_compare.py) */
static FILE * ail_midi_log = NULL;

static void AIL_MIDI_Log_Byte(void * user, uint32_t tick, uint8_t data_byte)
{
    (void)user;
    fprintf(ail_midi_log, "%u %02X\n", (unsigned)tick, (unsigned)data_byte);
    fflush(ail_midi_log);                           /* a few KB in all; survives the process being stopped */
}

static const char * AIL_Synth_Name(enum e_XMIDI_SYNTH synth)
{
    switch(synth)
    {
        case XMIDI_SYNTH_YMF262: return "YMF262 (OPL3)";
        case XMIDI_SYNTH_YM3812: return "YM3812 (OPL2)";
        case XMIDI_SYNTH_YM3812_STEREO: return "two YM3812s (stereo OPL2)";
        case XMIDI_SYNTH_MT32: return "Roland MT-32 (Munt)";
        case XMIDI_SYNTH_SPEAKER: return "PC speaker";
        default: return "?";
    }
}

static struct s_AIL_DRIVER * AIL_Driver(HDRIVER driver, enum e_AIL_DRIVER_KIND kind)
{
    if(driver < 0 || driver >= AIL_MAX_DRIVERS || ail_drivers[driver].kind != kind)
    {
        return NULL;
    }
    return &ail_drivers[driver];
}

static struct s_XMIDI_DRIVER * AIL_XMIDI(HDRIVER driver)
{
    struct s_AIL_DRIVER * ail_driver = AIL_Driver(driver, AIL_DRIVER_XMIDI);

    if(ail_driver == NULL || ail_driver->ail_synth == NULL)
    {
        return NULL;
    }
    return AIL_Synth_Driver(ail_driver->ail_synth);
}

/* the stream callback: the timer interrupt (music) and the DSP's DMA (the digital voice, mixed on top, as the card's mixer did).
   Then the host's volume knob (ReMoM.ini [Audio] volume): music and voice are each scaled before they are summed, so a loud passage
   under an effect is not clipped before the volume could bring it down. */
static void AIL_Stream(void * user, int16_t * frames, uint32_t frame_count)
{
    int32_t volume_q16 = ail_stream_volume_q16;
    uint32_t done = 0;
    uint32_t chunk = 0;
    uint32_t itr = 0;
    int32_t sample = 0;

    (void)user;
    if(ail_stream_synth == NULL)
    {
        memset(frames, 0, (size_t)frame_count * 4);
    }
    else
    {
        AIL_Synth_Render(ail_stream_synth, frames, frame_count);
    }
    for(itr = 0; itr < frame_count * 2; itr++)
    {
        frames[itr] = (int16_t)((frames[itr] * volume_q16) >> 16);
    }
    if(ail_stream_dmasound == NULL)
    {
        return;
    }
    for(done = 0; done < frame_count; done += chunk)
    {
        chunk = ((frame_count - done) < AIL_STREAM_CHUNK_FRAMES) ? (frame_count - done) : AIL_STREAM_CHUNK_FRAMES;
        memset(ail_stream_effects, 0, (size_t)chunk * 4);
        DMASOUND_Mix(ail_stream_dmasound, ail_stream_effects, chunk, ail_stream_rate);
        for(itr = 0; itr < chunk * 2; itr++)
        {
            sample = frames[(done * 2) + itr] + ((ail_stream_effects[itr] * volume_q16) >> 16);
            frames[(done * 2) + itr] = (int16_t)((sample > 32767) ? 32767 : ((sample < -32768) ? -32768 : sample));
        }
    }
}

/* CLAUDE: not AIL -- the host's volume knob, the speakers' on a 1994 PC.  ReMoM.ini [Audio] volume, 0-100 percent of AIL's output. */
void AIL_Stream_Set_Volume(int percent)
{
    if(percent < 0)
    {
        percent = 0;
    }
    if(percent > 100)
    {
        percent = 100;
    }
    ail_stream_volume_q16 = (percent * 65536) / 100;
}

static void AIL_Diagnostic(void * user, const char * message)
{
    (void)user;
    LOG_WARN(LOG_CAT_STU_SND, "AIL: %s", message);
}

/* the PCM stream, opened by the first AIL_init_driver */
static void AIL_Open_Stream(void)
{
    uint32_t rate = AIL_STREAM_RATE;

    if(ail_stream_open != 0)
    {
        return;
    }
    if(Platform_Audio_Stream_Open(&rate, AIL_Stream, NULL) == 0)
    {
        ail_stream_open = 1;
        ail_stream_rate = rate;
        return;
    }
    LOG_WARN(LOG_CAT_STU_SND, "AIL_init_driver: no audio stream (windowless, or the device would not open) -- music and effects are silent and do not advance");
}

static struct s_DMASOUND_DRIVER * AIL_DSP(HDRIVER driver)
{
    struct s_AIL_DRIVER * ail_driver = AIL_Driver(driver, AIL_DRIVER_DSP);

    if(ail_driver == NULL || ail_driver->dmasound_ready == 0)
    {
        return NULL;
    }
    return &ail_driver->dmasound;
}

/* the driver image's DDT: driver_index (the image's first word) -> describe_driver (function 100) -> its "mov ax,OFFSET DDT" (B8 iw),
   which follows "mov cs:[device_name_s],dx" (2E 89 16 iw).  0 on success. */
static int AIL_Read_DDT(const uint8_t * image, struct s_AIL_DRIVER * ail_driver)
{
    static const char signature[] = "Copyright (C) 1991,1992 Miles Design, Inc.";
    uint16_t driver_index;
    uint16_t entry;
    uint16_t function;
    uint16_t code = 0;
    uint16_t ddt;
    uint16_t name;
    int itr;

    if(memcmp(image + 2, signature, sizeof(signature) - 1) != 0)
    {
        return -1;                                  /* not a Miles driver (the DIGPAK drivers in SNDDRV.LBX) */
    }
    driver_index = AIL_Read_Word(image);
    if(driver_index > 0x100)
    {
        return -1;
    }
    for(entry = 0; entry < 64; entry++)
    {
        function = AIL_Read_Word(image + driver_index + 4 * entry);
        if(function == 0xFFFF)
        {
            break;
        }
        if(function == AIL_DESC_DRVR)
        {
            code = AIL_Read_Word(image + driver_index + 4 * entry + 2);
        }
    }
    if(code == 0 || code > 0x4000)
    {
        return -1;
    }
    for(itr = 0; itr < 24; itr++)
    {
        if(image[code + itr] == 0x2E && image[code + itr + 1] == 0x89 && image[code + itr + 2] == 0x16 && image[code + itr + 5] == 0xB8)
        {
            break;
        }
    }
    if(itr == 24)
    {
        return -1;
    }
    ddt = AIL_Read_Word(image + code + itr + 6);
    if(ddt > 0x400)
    {
        return -1;
    }
    memset(&ail_driver->desc, 0, sizeof(ail_driver->desc));
    ail_driver->desc.min_API_version = AIL_Read_Word(image + ddt + 0);
    ail_driver->desc.drvr_type = AIL_Read_Word(image + ddt + 2);
    memcpy(ail_driver->desc.data_suffix, image + ddt + 4, 4);
    ail_driver->desc.data_suffix[3] = '\0';
    ail_driver->desc.dev_name_table = NULL;
    ail_driver->desc.default_IO = (int16_t)AIL_Read_Word(image + ddt + 12);
    ail_driver->desc.default_IRQ = (int16_t)AIL_Read_Word(image + ddt + 14);
    ail_driver->desc.default_DMA = (int16_t)AIL_Read_Word(image + ddt + 16);
    ail_driver->desc.default_DRQ = (int16_t)AIL_Read_Word(image + ddt + 18);
    ail_driver->desc.service_rate = (int16_t)AIL_Read_Word(image + ddt + 20);
    ail_driver->desc.display_size = AIL_Read_Word(image + ddt + 22);
    name = AIL_Read_Word(image + ddt + 8);
    memset(ail_driver->device_name, 0, sizeof(ail_driver->device_name));
    if(name < 0x400)
    {
        for(itr = 0; itr < (int)sizeof(ail_driver->device_name) - 1 && image[name + itr] != '\0'; itr++)
        {
            ail_driver->device_name[itr] = (char)image[name + itr];
        }
    }
    return 0;
}

/********************/
/*                  */
/* Process services */
/*                  */
/********************/

void far cdecl AIL_startup(void)
{
    /* BEGIN:   CLAUDE */
    memset(ail_drivers, 0, sizeof(ail_drivers));
    ail_stream_synth = NULL;
    /* END:     CLAUDE */
}

void far cdecl AIL_shutdown(char far *signoff_msg)
{
    /* BEGIN:   CLAUDE */
    int itr;

    Platform_Audio_Stream_Lock();
    ail_stream_synth = NULL;
    ail_stream_dmasound = NULL;
    for(itr = 0; itr < AIL_MAX_DRIVERS; itr++)
    {
        if(ail_drivers[itr].kind == AIL_DRIVER_XMIDI && ail_drivers[itr].ail_synth != NULL)
        {
            XMIDI_Shutdown_Driver(AIL_Synth_Driver(ail_drivers[itr].ail_synth), (const char *)signoff_msg);  /* MT32.INC writes it to the MT-32 display */
        }
    }
    Platform_Audio_Stream_Unlock();
    if(ail_stream_open != 0)
    {
        Platform_Audio_Stream_Close();
        ail_stream_open = 0;
    }
    if(ail_midi_out_open != 0)                      /* CLAUDE: the General MIDI synth: all notes off, close */
    {
        Platform_MIDI_Out_Close();
        ail_midi_out_open = 0;
    }
    for(itr = 0; itr < AIL_MAX_DRIVERS; itr++)
    {
        if(ail_drivers[itr].ail_synth != NULL)
        {
            AIL_Synth_Destroy(ail_drivers[itr].ail_synth);
        }
    }
    memset(ail_drivers, 0, sizeof(ail_drivers));
    LOG_INFO(LOG_CAT_STU_SND, "AIL: shutdown");
    /* END:     CLAUDE */
}

HTIMER far cdecl AIL_register_timer(void (far cdecl *callback_fn)())
{

    return 0;

}

void far cdecl AIL_set_timer_period(HTIMER timer, unsigned long microseconds)
{

}

void far cdecl AIL_set_timer_frequency(HTIMER timer, unsigned long hertz)
{

}

void far cdecl AIL_set_timer_divisor(HTIMER timer, unsigned PIT_divisor)
{

}

unsigned far cdecl AIL_interrupt_divisor(void)
{

    return 0;

}

void far cdecl AIL_start_timer(HTIMER timer)
{

}

void far cdecl AIL_start_all_timers(void)
{

}

void far cdecl AIL_stop_timer(HTIMER timer)
{

}

void far cdecl AIL_stop_all_timers(void)
{

}

void far cdecl AIL_release_timer_handle(HTIMER timer)
{

}

void far cdecl AIL_release_all_timers(void)
{

}


/*************************/
/*                       */
/* Installation services */
/*                       */
/*************************/

HDRIVER far cdecl AIL_register_driver(void far *driver_base_addr)
{
    /* BEGIN:   CLAUDE */
    struct s_AIL_DRIVER * ail_driver;
    HDRIVER handle;

    for(handle = 0; handle < AIL_MAX_DRIVERS; handle++)
    {
        if(ail_drivers[handle].kind == AIL_DRIVER_FREE)
        {
            break;
        }
    }
    if(handle == AIL_MAX_DRIVERS || driver_base_addr == NULL)
    {
        LOG_ERROR(LOG_CAT_STU_SND, "AIL_register_driver: %s", driver_base_addr == NULL ? "no driver image" : "no free driver handle");
        return -1;
    }
    ail_driver = &ail_drivers[handle];
    memset(ail_driver, 0, sizeof(*ail_driver));

    if(AIL_Read_DDT((const uint8_t *)driver_base_addr, ail_driver) != 0)
    {
        /* SNDDRV.LBX's non-Miles entries are John Ratcliff's DIGPAK digital drivers, which AIL 2.14 drives through its DIGPAK support */
        ail_driver->kind = AIL_DRIVER_DSP;
        ail_driver->desc.min_API_version = 200;
        ail_driver->desc.drvr_type = DSP_DRVR;
        memcpy(ail_driver->desc.data_suffix, "VOC", 4);
        ail_driver->desc.default_IO = -1;
        ail_driver->desc.default_IRQ = -1;
        ail_driver->desc.default_DMA = -1;
        ail_driver->desc.default_DRQ = -1;
        ail_driver->desc.service_rate = -1;
        strcpy(ail_driver->device_name, "DIGPAK digital driver");
        LOG_INFO(LOG_CAT_STU_SND, "AIL_register_driver: handle %d: not a Miles driver -- taken as a DIGPAK digital driver", handle);
        return handle;
    }

    if(ail_driver->desc.drvr_type == DSP_DRVR)
    {
        ail_driver->kind = AIL_DRIVER_DSP;
    }
    else if(ail_driver->desc.drvr_type == XMIDI_DRVR)
    {
        ail_driver->kind = AIL_DRIVER_XMIDI;
        if(strcmp(ail_driver->desc.data_suffix, "OPL") == 0)
        {
            ail_driver->synth = XMIDI_SYNTH_YMF262;
            if(strstr(ail_driver->device_name, "Sound Blaster Pro") == NULL)
            {
                LOG_WARN(LOG_CAT_STU_SND, "AIL_register_driver: \"%s\" is an OPL3 driver other than SBP2FM; played by the SBP2FM build", ail_driver->device_name);
            }
        }
        else if(strcmp(ail_driver->desc.data_suffix, "AD") == 0)
        {
            /* the AD drivers with "Pro" in the device name are the dual-OPL2 STEREO_3812 builds: SBP1FM, PASFM */
            ail_driver->synth = (strstr(ail_driver->device_name, "Pro") != NULL) ? XMIDI_SYNTH_YM3812_STEREO : XMIDI_SYNTH_YM3812;
        }
        else if(ail_driver->desc.data_suffix[0] == '\0' && strstr(ail_driver->device_name, "speaker") != NULL)
        {
            ail_driver->synth = XMIDI_SYNTH_SPEAKER;   /* SPKR.INC IBMPC: no timbre file */
        }
        else if(strcmp(ail_driver->desc.data_suffix, "MT") == 0 && ail_general_midi != 0)
        {
            ail_driver->synth = XMIDI_SYNTH_MT32;    /* General MIDI: the MT-32 driver, to the system's synth (no timbres: SOUND.c skips them) */
        }
        else if(strcmp(ail_driver->desc.data_suffix, "MT") == 0 && AIL_Load_MT32_ROMs() != 0)
        {
            ail_driver->synth = XMIDI_SYNTH_MT32;
        }
        else
        {
            ail_driver->synth = XMIDI_SYNTH_YMF262;
            LOG_WARN(LOG_CAT_STU_SND, "AIL_register_driver: \"%s\" (timbre file FAT.%s) is not ported or has no ROMs; played by the SBP2FM OPL3 build with FAT.OPL", ail_driver->device_name, ail_driver->desc.data_suffix);
            memcpy(ail_driver->desc.data_suffix, "OPL", 4);
        }
    }
    else
    {
        LOG_ERROR(LOG_CAT_STU_SND, "AIL_register_driver: driver type %u is neither XMIDI nor DSP", (unsigned)ail_driver->desc.drvr_type);
        memset(ail_driver, 0, sizeof(*ail_driver));
        return -1;
    }
    LOG_INFO(LOG_CAT_STU_SND, "AIL_register_driver: handle %d: type %u, timbres FAT.%s, \"%s\"", handle, (unsigned)ail_driver->desc.drvr_type, ail_driver->desc.data_suffix, ail_driver->device_name);
    return handle;
    /* END:     CLAUDE */
}

void far cdecl AIL_release_driver_handle(HDRIVER driver)
{

}

drvr_desc far * cdecl far AIL_describe_driver(HDRIVER driver)
{
    /* BEGIN:   CLAUDE */
    if(driver < 0 || driver >= AIL_MAX_DRIVERS || ail_drivers[driver].kind == AIL_DRIVER_FREE)
    {
        return NULL;
    }
    return &ail_drivers[driver].desc;
    /* END:     CLAUDE */
}

unsigned far cdecl AIL_detect_device(HDRIVER driver, unsigned IO_addr, unsigned IRQ, unsigned DMA, unsigned DRQ)
{
    /* BEGIN:   CLAUDE */
    /* the emulated card is always there */
    return (driver >= 0 && driver < AIL_MAX_DRIVERS && ail_drivers[driver].kind != AIL_DRIVER_FREE) ? 1 : 0;
    /* END:     CLAUDE */
}

void far cdecl AIL_init_driver(HDRIVER driver, unsigned IO_addr, unsigned IRQ, unsigned DMA, unsigned DRQ)
{
    /* BEGIN:   CLAUDE */
    struct s_AIL_DRIVER * ail_driver = AIL_Driver(driver, AIL_DRIVER_XMIDI);
    struct s_AIL_DRIVER * dsp_driver = AIL_Driver(driver, AIL_DRIVER_DSP);
    int needs_format;
    int has_mixer;
    int16_t default_volume;

    if(dsp_driver != NULL)
    {
        if(dsp_driver->dmasound_ready != 0)
        {
            return;
        }
        /* DMASOUND.ASM's build switches, from the device name in the DDT: ADLIBG needs_format; SBPRO / PAS / ADLIBG are STEREO (a mixer);
           default_vol 110 (SBPRO), 80 (PAS), else 127.  A DIGPAK driver is taken as the plain Sound Blaster. */
        needs_format = (strstr(dsp_driver->device_name, "Ad Lib") != NULL) ? 1 : 0;
        has_mixer = (strstr(dsp_driver->device_name, "Pro") != NULL || needs_format != 0) ? 1 : 0;
        default_volume = (strstr(dsp_driver->device_name, "Sound Blaster Pro") != NULL) ? 110 : ((strstr(dsp_driver->device_name, "Pro Audio") != NULL) ? 80 : 127);
        AIL_Open_Stream();
        Platform_Audio_Stream_Lock();
        DMASOUND_Init_Driver(&dsp_driver->dmasound, needs_format, has_mixer, default_volume, AIL_Diagnostic, NULL);
        dsp_driver->dmasound_ready = 1;
        if(ail_stream_dmasound == NULL)
        {
            ail_stream_dmasound = &dsp_driver->dmasound;
        }
        Platform_Audio_Stream_Unlock();
        LOG_INFO(LOG_CAT_STU_SND, "AIL_init_driver: handle %d: digital, volume %d%s%s", driver, (int)default_volume, has_mixer ? ", mixer" : "", needs_format ? ", signed PCM" : "");
        return;
    }
    if(ail_driver == NULL || ail_driver->ail_synth != NULL)
    {
        return;
    }
    AIL_Open_Stream();
    ail_driver->ail_synth = AIL_Synth_Create(ail_driver->synth, ail_stream_rate, NULL, AIL_Diagnostic, NULL);
    if(ail_driver->ail_synth == NULL)
    {
        LOG_ERROR(LOG_CAT_STU_SND, "AIL_init_driver: AIL_Synth_Create failed (rate %u)", (unsigned)ail_stream_rate);
        return;
    }
    if(ail_driver->synth == XMIDI_SYNTH_MT32 && getenv("REMOM_MIDI_LOG") != NULL && ail_midi_log == NULL)
    {
        ail_midi_log = fopen(getenv("REMOM_MIDI_LOG"), "w");
        if(ail_midi_log != NULL)
        {
            AIL_Synth_Set_MIDI_Observer(ail_driver->ail_synth, AIL_MIDI_Log_Byte, NULL);
            LOG_INFO(LOG_CAT_STU_SND, "AIL_init_driver: MIDI log: %s", getenv("REMOM_MIDI_LOG"));
        }
        else
        {
            LOG_WARN(LOG_CAT_STU_SND, "AIL_init_driver: cannot write the MIDI log %s", getenv("REMOM_MIDI_LOG"));
        }
    }
    if(ail_driver->synth == XMIDI_SYNTH_MT32 && ail_general_midi != 0)
    {
        if(Platform_MIDI_Out_Open() == 0)
        {
            ail_midi_out_open = 1;
            AIL_Synth_Set_MIDI_Out(ail_driver->ail_synth, AIL_General_MIDI_Send, NULL);
            LOG_INFO(LOG_CAT_STU_SND, "AIL_init_driver: handle %d: General MIDI on the system's MIDI synth", driver);
        }
        else
        {
            LOG_ERROR(LOG_CAT_STU_SND, "AIL_init_driver: handle %d: the system's MIDI synth would not open -- the music is silent", driver);
        }
    }
    else if(ail_driver->synth == XMIDI_SYNTH_MT32 && AIL_Synth_Load_MT32_ROMs(ail_driver->ail_synth, ail_mt32_control_rom, ail_mt32_control_rom_size, ail_mt32_pcm_rom, ail_mt32_pcm_rom_size) == 0)
    {
        LOG_ERROR(LOG_CAT_STU_SND, "AIL_init_driver: handle %d: Munt would not open with the MT-32 ROMs it recognized -- the music is silent", driver);
    }
    Platform_Audio_Stream_Lock();
    XMIDI_Init_Driver(AIL_Synth_Driver(ail_driver->ail_synth));
    if(ail_stream_synth == NULL)
    {
        ail_stream_synth = ail_driver->ail_synth;
    }
    Platform_Audio_Stream_Unlock();
    LOG_INFO(LOG_CAT_STU_SND, "AIL_init_driver: handle %d: %s, %u Hz", driver, (ail_driver->synth == XMIDI_SYNTH_MT32 && ail_general_midi != 0) ? "General MIDI (the system's MIDI synth)" : AIL_Synth_Name(ail_driver->synth), (unsigned)ail_stream_rate);
    /* END:     CLAUDE */
}

void far cdecl AIL_shutdown_driver(HDRIVER driver, char far *signoff_msg)
{

}


/********************************/
/*                              */
/* Digital performance services */
/*                              */
/********************************/

unsigned far cdecl AIL_index_VOC_block(HDRIVER driver, void far *VOC_file, unsigned block_marker, sound_buff far *buff)
{

    return 0;

}

void far cdecl AIL_register_sound_buffer(HDRIVER driver, unsigned buffer_num, sound_buff far *buff)
{

}

void far cdecl AIL_format_sound_buffer(HDRIVER driver, sound_buff far *buff)
{

}

unsigned far cdecl AIL_sound_buffer_status(HDRIVER driver, unsigned buffer_num)
{

    return 0;

}

void far cdecl AIL_format_VOC_file(HDRIVER driver, void far *VOC_file, int block_marker)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);

    if(dsp == NULL || VOC_file == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    DMASOUND_Format_VOC_File(dsp, (uint8_t *)VOC_file, (int16_t)block_marker);   /* a no-op except for the ADLIBG build, as in AIL */
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

void far cdecl AIL_play_VOC_file(HDRIVER driver, void far *VOC_file, int block_marker)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);

    if(dsp == NULL || VOC_file == NULL)
    {
        return;
    }
    {
        /* names the sample for the logs and the DeMoM tests: AIL is handed a bare VOC, so the first data block's type and
           length stand in for the LBX entry (VOC header: the word at 20 is the offset of the first block; a block is a
           type byte and a 3-byte length) */
        const uint8_t * voc = (const uint8_t *)VOC_file;
        uint16_t first_block_offset = (uint16_t)(voc[20] | (voc[21] << 8));
        const uint8_t * block = voc + first_block_offset;
        uint32_t block_length = (uint32_t)block[1] | ((uint32_t)block[2] << 8) | ((uint32_t)block[3] << 16);
        LOG_INFO(LOG_CAT_STU_SND, "AIL: play VOC first block type %u length %u", (unsigned)block[0], (unsigned)block_length);
    }
    Platform_Audio_Stream_Lock();
    DMASOUND_Play_VOC_File(dsp, (const uint8_t *)VOC_file, (int16_t)block_marker);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

unsigned far cdecl AIL_VOC_playback_status(HDRIVER driver)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);
    int16_t status;

    if(dsp == NULL)
    {
        return DAC_DONE;
    }
    Platform_Audio_Stream_Lock();
    status = DMASOUND_Get_VOC_Status(dsp);
    Platform_Audio_Stream_Unlock();
    return (uint16_t)status;
    /* END:     CLAUDE */
}


void far cdecl AIL_start_digital_playback(HDRIVER driver)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);

    if(dsp == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    DMASOUND_Start_D_PB(dsp);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

void far cdecl AIL_stop_digital_playback(HDRIVER driver)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);

    if(dsp == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    DMASOUND_Stop_D_PB(dsp);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

void far cdecl AIL_pause_digital_playback(HDRIVER driver)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);

    if(dsp == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    DMASOUND_Pause_D_PB(dsp);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

void far cdecl AIL_resume_digital_playback(HDRIVER driver)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);

    if(dsp == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    DMASOUND_Cont_D_PB(dsp);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

void far cdecl AIL_set_digital_playback_volume(HDRIVER driver, unsigned volume)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);

    if(dsp == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    DMASOUND_Set_D_PB_Vol(dsp, (int16_t)volume);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

unsigned far cdecl AIL_digital_playback_volume(HDRIVER driver)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);

    return (dsp == NULL) ? 0 : (uint16_t)DMASOUND_Get_D_PB_Vol(dsp);
    /* END:     CLAUDE */
}

void far cdecl AIL_set_digital_playback_panpot(HDRIVER driver, unsigned panpot)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);

    if(dsp == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    DMASOUND_Set_D_PB_Pan(dsp, (int16_t)panpot);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

unsigned far cdecl AIL_digital_playback_panpot(HDRIVER driver)
{
    /* BEGIN:   CLAUDE */
    struct s_DMASOUND_DRIVER * dsp = AIL_DSP(driver);

    return (dsp == NULL) ? 0 : (uint16_t)DMASOUND_Get_D_PB_Pan(dsp);
    /* END:     CLAUDE */
}


/******************************/
/*                            */
/* XMIDI performance services */
/*                            */
/******************************/

unsigned far cdecl AIL_state_table_size(HDRIVER driver)
{
    /* BEGIN:   CLAUDE */
    return XMIDI_Get_State_Size();
    /* END:     CLAUDE */
}

HSEQUENCE far cdecl AIL_register_sequence(HDRIVER driver, void far *FORM_XMID, unsigned sequence_num, void far *state_table, void far *controller_table)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);
    HSEQUENCE sequence;

    if(xmidi == NULL || FORM_XMID == NULL || state_table == NULL)
    {
        return -1;
    }
    Platform_Audio_Stream_Lock();
    sequence = XMIDI_Register_Seq(xmidi, (const uint8_t *)FORM_XMID, (int16_t)sequence_num, (struct s_XMIDI_STATE *)state_table, (const uint8_t *)controller_table);
    Platform_Audio_Stream_Unlock();
    return sequence;
    /* END:     CLAUDE */
}

void far cdecl AIL_release_sequence_handle(HDRIVER driver, HSEQUENCE sequence)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);

    if(xmidi == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    XMIDI_Release_Seq(xmidi, (int16_t)sequence);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}


unsigned far cdecl AIL_default_timbre_cache_size(HDRIVER driver)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);

    return (xmidi == NULL) ? 0 : XMIDI_Synth_Get_Cache_Size(xmidi);
    /* END:     CLAUDE */
}

void far cdecl AIL_define_timbre_cache(HDRIVER driver, void far *cache_addr, unsigned cache_size)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);

    if(xmidi == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    XMIDI_Synth_Define_Cache(xmidi, (uint8_t *)cache_addr, (uint16_t)cache_size);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

unsigned far cdecl AIL_timbre_request(HDRIVER driver, HSEQUENCE sequence)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);
    uint16_t request;

    if(xmidi == NULL)
    {
        return 0xFFFF;
    }
    Platform_Audio_Stream_Lock();
    request = XMIDI_Synth_Get_Request(xmidi, (int16_t)sequence);
    Platform_Audio_Stream_Unlock();
    return request;                                 /* 16 bits, as the asm returns it: 0xFFFF = no request */
    /* END:     CLAUDE */
}

unsigned far cdecl AIL_timbre_status(HDRIVER driver, int bank, int patch)
{

    return 0;

}

void far cdecl AIL_install_timbre(HDRIVER driver, int bank, int patch, void far *src_addr)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);

    if(xmidi == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    XMIDI_Synth_Install_Timbre(xmidi, (uint8_t)bank, (uint8_t)patch, (const uint8_t *)src_addr);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

void far cdecl AIL_protect_timbre(HDRIVER driver, int bank, int patch)
{

}

void far cdecl AIL_unprotect_timbre(HDRIVER driver, int bank, int patch)
{

}


void far cdecl AIL_start_sequence(HDRIVER driver, HSEQUENCE sequence)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);

    if(xmidi == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    XMIDI_Start_Seq(xmidi, (int16_t)sequence);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

void far cdecl AIL_stop_sequence(HDRIVER driver, HSEQUENCE sequence)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);

    if(xmidi == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    XMIDI_Stop_Seq(xmidi, (int16_t)sequence);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

void far cdecl AIL_resume_sequence(HDRIVER driver, HSEQUENCE sequence)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);

    if(xmidi == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    XMIDI_Resume_Seq(xmidi, (int16_t)sequence);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

unsigned far cdecl AIL_sequence_status(HDRIVER driver, HSEQUENCE sequence)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);
    int16_t status;

    if(xmidi == NULL)
    {
        return SEQ_DONE;
    }
    Platform_Audio_Stream_Lock();
    status = XMIDI_Get_Seq_Status(xmidi, (int16_t)sequence);
    Platform_Audio_Stream_Unlock();
    return (uint16_t)status;
    /* END:     CLAUDE */
}

unsigned far cdecl AIL_relative_volume(HDRIVER driver, HSEQUENCE sequence)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);
    int16_t volume;

    if(xmidi == NULL)
    {
        return 0;
    }
    Platform_Audio_Stream_Lock();
    volume = XMIDI_Get_Rel_Volume(xmidi, (int16_t)sequence);
    Platform_Audio_Stream_Unlock();
    return (uint16_t)volume;
    /* END:     CLAUDE */
}

unsigned far cdecl AIL_relative_tempo(HDRIVER driver, HSEQUENCE sequence)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);
    int16_t tempo;

    if(xmidi == NULL)
    {
        return 0;
    }
    Platform_Audio_Stream_Lock();
    tempo = XMIDI_Get_Rel_Tempo(xmidi, (int16_t)sequence);
    Platform_Audio_Stream_Unlock();
    return (uint16_t)tempo;
    /* END:     CLAUDE */
}

void far cdecl AIL_set_relative_volume(HDRIVER driver, HSEQUENCE sequence, unsigned percent, unsigned milliseconds)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);

    if(xmidi == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    XMIDI_Set_Rel_Volume(xmidi, (int16_t)sequence, (int16_t)percent, (uint16_t)milliseconds);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

void far cdecl AIL_set_relative_tempo(HDRIVER driver, HSEQUENCE sequence, unsigned percent, unsigned milliseconds)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);

    if(xmidi == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    XMIDI_Set_Rel_Tempo(xmidi, (int16_t)sequence, (int16_t)percent, (uint16_t)milliseconds);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}

int far cdecl AIL_controller_value(HDRIVER driver, HSEQUENCE sequence, unsigned channel, unsigned controller_num)
{

    return 0;

}

void far cdecl AIL_set_controller_value(HDRIVER driver, HSEQUENCE sequence, unsigned channel, unsigned controller_num, unsigned value)
{

}

unsigned far cdecl AIL_channel_notes(HDRIVER driver, HSEQUENCE sequence, unsigned channel)
{

    return 0;

}

unsigned far cdecl AIL_beat_count(HDRIVER driver, HSEQUENCE sequence)
{

    return 0;

}

unsigned far cdecl AIL_measure_count(HDRIVER driver, HSEQUENCE sequence)
{

    return 0;

}

void far cdecl AIL_branch_index(HDRIVER driver, HSEQUENCE sequence, unsigned marker_number)
{
    /* BEGIN:   CLAUDE */
    struct s_XMIDI_DRIVER * xmidi = AIL_XMIDI(driver);

    if(xmidi == NULL)
    {
        return;
    }
    Platform_Audio_Stream_Lock();
    XMIDI_Branch_Index(xmidi, (int16_t)sequence, (uint8_t)marker_number);
    Platform_Audio_Stream_Unlock();
    /* END:     CLAUDE */
}


void far cdecl AIL_send_channel_voice_message(HDRIVER driver, unsigned status, unsigned data_1, unsigned data_2)
{

}

void far cdecl AIL_send_sysex_message(HDRIVER driver, unsigned addr_a, unsigned addr_b, unsigned addr_c, void far *data, unsigned size, unsigned delay)
{

}

void far cdecl AIL_write_display(HDRIVER driver, char far *string)
{

}

void far cdecl AIL_install_callback(HDRIVER driver, void (far cdecl *callback_fn)())
{

}

void far cdecl AIL_cancel_callback(HDRIVER driver)
{

}


unsigned far cdecl AIL_lock_channel(HDRIVER driver)
{

    return 0;

}

void far cdecl AIL_map_sequence_channel(HDRIVER driver, HSEQUENCE sequence, unsigned sequence_channel, unsigned physical_channel)
{

}

unsigned far cdecl AIL_true_sequence_channel(HDRIVER driver, HSEQUENCE sequence, unsigned sequence_channel)
{

    return 0;

}

void far cdecl AIL_release_channel(HDRIVER driver, unsigned channel)
{

}
