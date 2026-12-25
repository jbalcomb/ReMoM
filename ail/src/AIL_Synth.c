/*
    AIL_Synth: the XMIDI driver into Nuked-OPL3, or into Munt's MT-32 for XMIDI_SYNTH_MT32, as PCM -- see AIL_Synth.h
    XMIDI_SYNTH_YM3812_STEREO (SB Pro 1, PAS) is two OPL2s: chip plays the left channel and chip_right the right one.  An OPL3 that is not
    in OPL3 mode is an OPL2 with its output on both sides, so each emulated chip gives one side.
*/
#include "AIL_Synth.h"
#include "opl3.h"

#define MT32EMU_API_TYPE 1                          /* Munt's C API */
#include "mt32emu.h"

#include <stdarg.h>
#include <stdio.h>

#include <stdlib.h>
#include <string.h>

struct s_AIL_SYNTH
{
    struct s_XMIDI_DRIVER driver;
    opl3_chip chip;
    opl3_chip chip_right;                           /* XMIDI_SYNTH_YM3812_STEREO: the right OPL2 */
    int16_t right_frames[2 * 256];
    uint32_t speaker_half_period;                   /* XMIDI_SYNTH_SPEAKER: half a square-wave cycle, in 1/65536 frames; 0 when silent */
    uint32_t speaker_phase;
    int16_t speaker_level;
    mt32emu_context mt32;                           /* XMIDI_SYNTH_MT32: the Munt context, NULL for the OPL synths */
    int mt32_open;                                  /* AIL_Synth_Load_MT32_ROMs() opened it */
    uint8_t * mt32_roms;                            /* our copy of the control ROM and PCM ROM: Munt keeps pointers into it (ArrayFile) */
    AIL_Synth_MIDI_Observer_Fn midi_observer_fn;
    void * midi_observer_user;
    AIL_Synth_MIDI_Out_Fn midi_out_fn;              /* General MIDI: whole messages out, instead of Munt */
    void * midi_out_user;
    uint8_t midi_message[512];                      /* the message being assembled for midi_out_fn */
    uint32_t midi_length;
    uint32_t midi_expected;                         /* channel message: its length; system exclusive: 0 (until F7) */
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

    if(ail_synth->driver.synth == XMIDI_SYNTH_YM3812_STEREO)
    {
        if((opl_register & XMIDI_REGISTER_RIGHT) == 0)
        {
            OPL3_WriteRegBuffered(&ail_synth->chip, (uint16_t)(opl_register & 0xFF), value);
        }
        if((opl_register & XMIDI_REGISTER_LEFT) == 0)
        {
            OPL3_WriteRegBuffered(&ail_synth->chip_right, (uint16_t)(opl_register & 0xFF), value);
        }
    }
    else
    {
        OPL3_WriteRegBuffered(&ail_synth->chip, opl_register, value);
    }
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
    if(ail_synth->midi_out_fn != NULL)
    {
        if(data_byte & 0x80)                        /* a status byte starts a message (AIL sends no running status) */
        {
            if(data_byte == 0xF7 && ail_synth->midi_length != 0 && ail_synth->midi_message[0] == 0xF0)
            {
                if(ail_synth->midi_length < sizeof(ail_synth->midi_message))
                {
                    ail_synth->midi_message[ail_synth->midi_length++] = data_byte;
                    ail_synth->midi_out_fn(ail_synth->midi_out_user, ail_synth->midi_message, ail_synth->midi_length);
                }
                ail_synth->midi_length = 0;
                return;
            }
            ail_synth->midi_message[0] = data_byte;
            ail_synth->midi_length = 1;
            ail_synth->midi_expected = (data_byte == 0xF0) ? 0 : (((data_byte & 0xF0) == 0xC0 || (data_byte & 0xF0) == 0xD0) ? 2 : 3);
        }
        else if(ail_synth->midi_length != 0 && ail_synth->midi_length < sizeof(ail_synth->midi_message))
        {
            ail_synth->midi_message[ail_synth->midi_length++] = data_byte;
        }
        if(ail_synth->midi_expected != 0 && ail_synth->midi_length == ail_synth->midi_expected)
        {
            ail_synth->midi_out_fn(ail_synth->midi_out_user, ail_synth->midi_message, ail_synth->midi_length);
            ail_synth->midi_length = 0;
        }
        return;
    }
    if(ail_synth->mt32_open != 0)
    {
        mt32emu_parse_stream(ail_synth->mt32, &data_byte, 1);
    }
}

/* SPKR.INC's OUTs: Timer 2 counts SPKR_PIT_HZ down by the divisor (0 counts as 65536), and the speaker follows its square wave while bits 0
   (the timer's gate) and 1 (the speaker data) of port 61h are set */
static void AIL_Synth_Speaker(void * user, uint16_t timer2_divisor, uint8_t port61)
{
    struct s_AIL_SYNTH * ail_synth = (struct s_AIL_SYNTH *)user;
    uint32_t divisor = (timer2_divisor == 0) ? 65536u : (uint32_t)timer2_divisor;

    if((port61 & 0x03) != 0x03)
    {
        ail_synth->speaker_half_period = 0;
        return;
    }
    /* half a cycle = sample_rate * divisor / (2 * SPKR_PIT_HZ) frames, kept in 1/65536 frames */
    ail_synth->speaker_half_period = (uint32_t)(((uint64_t)ail_synth->sample_rate * divisor * 65536u) / (2u * SPKR_PIT_HZ));
    if(ail_synth->speaker_half_period == 0)
    {
        ail_synth->speaker_half_period = 1;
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

/* Munt's reports, to the diagnostic callback instead of its default, the console.  Among them: the MT-32 ignoring bytes past the end of a
   memory area, which 1.31's own Roland start-up sequence sends (10 00 16, two bytes: the master volume and one more), and the LCD text
   the driver writes at shutdown. */
static mt32emu_report_handler_version MT32EMU_C_CALL AIL_Synth_Munt_Version(mt32emu_report_handler_i report_handler)
{
    (void)report_handler;
    return MT32EMU_REPORT_HANDLER_VERSION_0;
}

static void MT32EMU_C_CALL AIL_Synth_Munt_Debug(void * instance_data, const char * fmt, va_list list)
{
    char message[256];
    char line[272];

    vsnprintf(message, sizeof(message), fmt, list);
    snprintf(line, sizeof(line), "Munt: %s", message);
    AIL_Synth_Diagnostic(instance_data, line);
}

static void MT32EMU_C_CALL AIL_Synth_Munt_LCD(void * instance_data, const char * lcd_message)
{
    char line[96];

    snprintf(line, sizeof(line), "Munt: MT-32 display: %s", lcd_message);
    AIL_Synth_Diagnostic(instance_data, line);
}

static const mt32emu_report_handler_i_v0 ail_synth_munt_reports =
{
    AIL_Synth_Munt_Version,                         /* getVersionID */
    AIL_Synth_Munt_Debug,                           /* printDebug */
    NULL,                                           /* onErrorControlROM */
    NULL,                                           /* onErrorPCMROM */
    AIL_Synth_Munt_LCD,                             /* showLCDMessage */
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};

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
    OPL3_Reset(&ail_synth->chip_right, sample_rate);
    XMIDI_Driver_Create(&ail_synth->driver, synth, AIL_Synth_Write_Register, AIL_Synth_Diagnostic, ail_synth);
    if(synth == XMIDI_SYNTH_SPEAKER)
    {
        ail_synth->speaker_level = 8192;            /* the speaker's swing, in 16-bit samples: on or off, there is no volume */
        XMIDI_Driver_Set_Speaker_Out(&ail_synth->driver, AIL_Synth_Speaker);
    }
    if(synth == XMIDI_SYNTH_MT32)
    {
        mt32emu_report_handler_i report_handler;
        report_handler.v0 = &ail_synth_munt_reports;
        ail_synth->mt32 = mt32emu_create_context(report_handler, ail_synth);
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

void AIL_Synth_Set_MIDI_Out(struct s_AIL_SYNTH * ail_synth, AIL_Synth_MIDI_Out_Fn midi_out_fn, void * midi_out_user)
{
    ail_synth->midi_out_fn = midi_out_fn;
    ail_synth->midi_out_user = midi_out_user;
    ail_synth->midi_length = 0;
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
        else if(ail_synth->driver.synth == XMIDI_SYNTH_SPEAKER)
        {
            uint32_t itr;
            int16_t value;

            for(itr = 0; itr < chunk; itr++)        /* a square wave, the same on both sides */
            {
                value = 0;
                if(ail_synth->speaker_half_period != 0)
                {
                    value = ((ail_synth->speaker_phase / ail_synth->speaker_half_period) & 1) ? (int16_t)-ail_synth->speaker_level : ail_synth->speaker_level;
                    ail_synth->speaker_phase += 65536u;
                    if(ail_synth->speaker_phase >= 2u * ail_synth->speaker_half_period)
                    {
                        ail_synth->speaker_phase -= 2u * ail_synth->speaker_half_period;
                    }
                }
                frames[2 * itr] = value;
                frames[2 * itr + 1] = value;
            }
        }
        else if(ail_synth->driver.synth == XMIDI_SYNTH_YM3812_STEREO)
        {
            uint32_t done;
            uint32_t piece;
            uint32_t itr;

            OPL3_GenerateStream(&ail_synth->chip, frames, chunk);
            for(done = 0; done < chunk; done += piece)    /* the right channel is the right chip's */
            {
                piece = ((chunk - done) < 256) ? (chunk - done) : 256;
                OPL3_GenerateStream(&ail_synth->chip_right, ail_synth->right_frames, piece);
                for(itr = 0; itr < piece; itr++)
                {
                    frames[2 * (done + itr) + 1] = ail_synth->right_frames[2 * itr];
                }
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
