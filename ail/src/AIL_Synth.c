/*
    AIL_Synth: the XMIDI driver into Nuked-OPL3, as PCM -- see AIL_Synth.h
*/
#include "AIL_Synth.h"
#include "opl3.h"

#include <stdlib.h>
#include <string.h>

struct s_AIL_SYNTH
{
    struct s_XMIDI_DRIVER driver;
    opl3_chip chip;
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
    return ail_synth;
}

void AIL_Synth_Destroy(struct s_AIL_SYNTH * ail_synth)
{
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
        OPL3_GenerateStream(&ail_synth->chip, frames, chunk);
        frames += 2 * chunk;
        frame_count -= chunk;
        ail_synth->frames_to_tick -= chunk;
    }
}
