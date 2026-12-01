/*
    AIL_Synth: the XMIDI driver into Nuked-OPL3, or into Munt's MT-32 for XMIDI_SYNTH_MT32, as PCM -- see AIL_Synth.h
*/
#include "AIL_Synth.h"
#include "opl3.h"

#define MT32EMU_API_TYPE 1                          /* Munt's C API */
#include "mt32emu.h"

#include <stdlib.h>
#include <string.h>

struct s_AIL_SYNTH
{
    struct s_XMIDI_DRIVER driver;
    opl3_chip chip;
    mt32emu_context mt32;                           /* XMIDI_SYNTH_MT32: the Munt context, NULL for the OPL synths */
    int mt32_open;                                  /* AIL_Synth_Load_MT32_ROMs() opened it */
    uint8_t * mt32_roms;                            /* our copy of the control ROM and PCM ROM: Munt keeps pointers into it (ArrayFile) */
    AIL_Synth_MIDI_Observer_Fn midi_observer_fn;
    void * midi_observer_user;
    uint32_t sample_rate;
    uint32_t frames_to_tick;                        /* frames left before the next serve_driver */
    uint32_t tick_remainder;                        /* the accumulator: sample_rate / QUANT_RATE is not whole */
    uint32_t tick;
    AIL_Synth_Register_Observer_Fn observer_fn;
    XMIDI_Diagnostic_Fn diagnostic_fn;
    void * user;
};

/* YAMAHA.INC update_reg's OUT, as a chip write */
static void AIL_Synth_Write_Register(void * user, uint16_t opl_register, uint8_t value)
{
    struct s_AIL_SYNTH * ail_synth = (struct s_AIL_SYNTH *)user;

    OPL3_WriteRegBuffered(&ail_synth->chip, opl_register, value);
    if(ail_synth->observer_fn != NULL)
    {
        ail_synth->observer_fn(ail_synth->user, ail_synth->tick, opl_register, value);
    }
}

/* MPU401.INC send_byte's OUT, as a byte into the MT-32's MIDI input (Munt's stream parser assembles the messages) */
static void AIL_Synth_Send_Byte(void * user, uint8_t data_byte)
{
    struct s_AIL_SYNTH * ail_synth = (struct s_AIL_SYNTH *)user;

    if(ail_synth->midi_observer_fn != NULL)
    {
        ail_synth->midi_observer_fn(ail_synth->midi_observer_user, ail_synth->tick, data_byte);
    }
    if(ail_synth->mt32_open != 0)
    {
        mt32emu_parse_stream(ail_synth->mt32, &data_byte, 1);
    }
}

static void AIL_Synth_Diagnostic(void * user, const char * message)
{
    struct s_AIL_SYNTH * ail_synth = (struct s_AIL_SYNTH *)user;

    if(ail_synth->diagnostic_fn != NULL)
    {
        ail_synth->diagnostic_fn(ail_synth->user, message);
    }
}

struct s_AIL_SYNTH * AIL_Synth_Create(enum e_XMIDI_SYNTH synth, uint32_t sample_rate, AIL_Synth_Register_Observer_Fn observer_fn, XMIDI_Diagnostic_Fn diagnostic_fn, void * user)
{
    struct s_AIL_SYNTH * ail_synth;

    if(sample_rate == 0)
    {
        return NULL;
    }
    ail_synth = (struct s_AIL_SYNTH *)calloc(1, sizeof(*ail_synth));
    if(ail_synth == NULL)
    {
        return NULL;
    }
    ail_synth->sample_rate = sample_rate;
    ail_synth->observer_fn = observer_fn;
    ail_synth->diagnostic_fn = diagnostic_fn;
    ail_synth->user = user;
    OPL3_Reset(&ail_synth->chip, sample_rate);
    XMIDI_Driver_Create(&ail_synth->driver, synth, AIL_Synth_Write_Register, AIL_Synth_Diagnostic, ail_synth);
    if(synth == XMIDI_SYNTH_MT32)
    {
        mt32emu_report_handler_i no_report_handler = { NULL };
        ail_synth->mt32 = mt32emu_create_context(no_report_handler, NULL);
        if(ail_synth->mt32 == NULL)
        {
            free(ail_synth);
            return NULL;
        }
        /* sysex_wait: Munt takes a System Exclusive message at once, so nothing waits (the real MT-32 needed the time to digest it) */
        XMIDI_Driver_Set_MIDI_Out(&ail_synth->driver, AIL_Synth_Send_Byte, NULL);
    }
    return ail_synth;
}

void AIL_Synth_Set_MIDI_Observer(struct s_AIL_SYNTH * ail_synth, AIL_Synth_MIDI_Observer_Fn midi_observer_fn, void * midi_observer_user)
{
    ail_synth->midi_observer_fn = midi_observer_fn;
    ail_synth->midi_observer_user = midi_observer_user;
}

int AIL_Synth_Identify_MT32_ROMs(const uint8_t * control_rom, uint32_t control_rom_size, const uint8_t * pcm_rom, uint32_t pcm_rom_size, const char ** control_id, const char ** pcm_id)
{
    mt32emu_rom_info control_info;
    mt32emu_rom_info pcm_info;

    memset(&control_info, 0, sizeof(control_info));
    memset(&pcm_info, 0, sizeof(pcm_info));
    if(control_rom != NULL)
    {
        mt32emu_identify_rom_data(&control_info, control_rom, control_rom_size, NULL);
    }
    if(pcm_rom != NULL)
    {
        mt32emu_identify_rom_data(&pcm_info, pcm_rom, pcm_rom_size, NULL);
    }
    if(control_id != NULL)
    {
        *control_id = control_info.control_rom_id;
    }
    if(pcm_id != NULL)
    {
        *pcm_id = pcm_info.pcm_rom_id;
    }
    return (control_info.control_rom_id != NULL && pcm_info.pcm_rom_id != NULL) ? 1 : 0;
}

int AIL_Synth_Load_MT32_ROMs(struct s_AIL_SYNTH * ail_synth, const uint8_t * control_rom, uint32_t control_rom_size, const uint8_t * pcm_rom, uint32_t pcm_rom_size)
{
    if(ail_synth->mt32 == NULL || ail_synth->mt32_open != 0 || ail_synth->mt32_roms != NULL)
    {
        return 0;
    }
    ail_synth->mt32_roms = (uint8_t *)malloc((size_t)control_rom_size + pcm_rom_size);
    if(ail_synth->mt32_roms == NULL)
    {
        return 0;
    }
    memcpy(ail_synth->mt32_roms, control_rom, control_rom_size);
    memcpy(ail_synth->mt32_roms + control_rom_size, pcm_rom, pcm_rom_size);
    if(mt32emu_add_rom_data(ail_synth->mt32, ail_synth->mt32_roms, control_rom_size, NULL) != MT32EMU_RC_ADDED_CONTROL_ROM)
    {
        return 0;
    }
    if(mt32emu_add_rom_data(ail_synth->mt32, ail_synth->mt32_roms + control_rom_size, pcm_rom_size, NULL) != MT32EMU_RC_ADDED_PCM_ROM)
    {
        return 0;
    }
    mt32emu_set_stereo_output_samplerate(ail_synth->mt32, (double)ail_synth->sample_rate);
    if(mt32emu_open_synth(ail_synth->mt32) != MT32EMU_RC_OK)
    {
        return 0;
    }
    ail_synth->mt32_open = 1;
    return 1;
}

void AIL_Synth_Destroy(struct s_AIL_SYNTH * ail_synth)
{
    if(ail_synth == NULL)
    {
        return;
    }
    if(ail_synth->mt32 != NULL)
    {
        if(ail_synth->mt32_open != 0)
        {
            mt32emu_close_synth(ail_synth->mt32);
        }
        mt32emu_free_context(ail_synth->mt32);
    }
    free(ail_synth->mt32_roms);
    free(ail_synth);
}

struct s_XMIDI_DRIVER * AIL_Synth_Driver(struct s_AIL_SYNTH * ail_synth)
{
    return &ail_synth->driver;
}

uint32_t AIL_Synth_Tick(const struct s_AIL_SYNTH * ail_synth)
{
    return ail_synth->tick;
}

uint32_t AIL_Synth_Frames_Until_Tick(const struct s_AIL_SYNTH * ail_synth)
{
    return ail_synth->frames_to_tick;
}

void AIL_Synth_Render(struct s_AIL_SYNTH * ail_synth, int16_t * frames, uint32_t frame_count)
{
    uint32_t chunk;

    while(frame_count != 0)
    {
        if(ail_synth->frames_to_tick == 0)          /* the timer interrupt: serve the driver, then the next 1/120 s of samples */
        {
            ail_synth->tick++;
            XMIDI_Serve_Driver(&ail_synth->driver);
            ail_synth->tick_remainder += ail_synth->sample_rate;
            ail_synth->frames_to_tick = ail_synth->tick_remainder / XMIDI_QUANT_RATE;
            ail_synth->tick_remainder %= XMIDI_QUANT_RATE;
            continue;
        }
        chunk = (frame_count < ail_synth->frames_to_tick) ? frame_count : ail_synth->frames_to_tick;
        if(ail_synth->mt32 != NULL)
        {
            if(ail_synth->mt32_open != 0)
            {
                mt32emu_render_bit16s(ail_synth->mt32, frames, chunk);
            }
            else
            {
                memset(frames, 0, (size_t)chunk * 2 * sizeof(int16_t));
            }
        }
        else
        {
            OPL3_GenerateStream(&ail_synth->chip, frames, chunk);
        }
        frames += 2 * chunk;
        frame_count -= chunk;
        ail_synth->frames_to_tick -= chunk;
    }
}
