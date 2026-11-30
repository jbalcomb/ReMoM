/*
    STU_XMI_To_MID -- XMIDI to Standard MIDI File.  See STU_XMI_To_MID.h.

    The event conversion is 1oom's (src/fmt_mus.c: xmid_convert_evnt and its helpers, GPLv2+), as ReMoM carried it in sdl2_Audio.c.
    Changed in the move: the header is found by walking the IFF chunks instead of at fixed offsets; every read is checked against the
    end of the data; the output buffer is sized for the worst case instead of 1oom's "about 1.8x" estimate; the failed-realloc check
    tests the realloc result (it tested the old pointer); errors are returned as codes instead of logged.
*/
#include "STU_XMI_To_MID.h"

#include <stdlib.h>
#include <string.h>

#define MID_HEADER_LENGTH       22                  /* MThd chunk (14) + "MTrk" + its length (8) */
#define XMID_TICKS_PER_QUARTER  60
#define NOTEOFF_TABLE_SIZE      32                  /* MOO1 has at most 15 notes pending; MoM fits too */
#define LBX_SOUND_HEADER_LENGTH 16
#define LBX_SOUND_MAGIC         0xDEAF

typedef struct
{
    uint32_t time;                                  /* when the note ends */
    int16_t next;                                   /* the next note-off by time, or -1 */
    uint8_t channel_status;                         /* 0x8n, or 0 when the entry is free */
    uint8_t note;
} s_NOTEOFF;

typedef struct
{
    s_NOTEOFF table[NOTEOFF_TABLE_SIZE];
    int16_t first;                                  /* the note-off due soonest, or -1 */
    int16_t free_hint;                              /* where to start looking for a free entry */
} s_NOTEOFF_QUEUE;

static uint32_t Read_BE_32(const uint8_t * p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static void Write_BE_32(uint8_t * p, uint32_t value)
{
    p[0] = (uint8_t)(value >> 24);
    p[1] = (uint8_t)(value >> 16);
    p[2] = (uint8_t)(value >> 8);
    p[3] = (uint8_t)value;
}

static int Noteoff_Queue_Add(s_NOTEOFF_QUEUE * queue, uint8_t note_on_status, uint8_t note, uint32_t time)
{
    int16_t free_index = -1;
    int16_t itr = 0;
    int16_t previous = -1;
    int16_t current = 0;

    for(itr = 0; itr < NOTEOFF_TABLE_SIZE; itr++)
    {
        int16_t candidate = (int16_t)((queue->free_hint + 1 + itr) % NOTEOFF_TABLE_SIZE);
        if(queue->table[candidate].channel_status == 0)
        {
            free_index = candidate;
            queue->free_hint = candidate;
            break;
        }
    }
    if(free_index < 0)
    {
        return 0;
    }

    queue->table[free_index].time = time;
    queue->table[free_index].channel_status = (uint8_t)(note_on_status & 0x8F);   /* 9n -> 8n */
    queue->table[free_index].note = note;

    /* insert after every note-off due at or before this one, so equal times keep their order */
    current = queue->first;
    while(current >= 0 && time >= queue->table[current].time)
    {
        previous = current;
        current = queue->table[current].next;
    }
    queue->table[free_index].next = current;
    if(previous < 0)
    {
        queue->first = free_index;
    }
    else
    {
        queue->table[previous].next = free_index;
    }
    return 1;
}

static uint32_t Write_Variable_Length(uint8_t * out, uint32_t value)
{
    uint8_t reversed[5] = { 0, 0, 0, 0, 0 };
    uint32_t count = 0;
    uint32_t itr = 0;

    do
    {
        reversed[count++] = (uint8_t)(value & 0x7F);
        value >>= 7;
    } while(value != 0);

    for(itr = 0; itr < count; itr++)
    {
        out[itr] = (uint8_t)(reversed[count - 1 - itr] | ((itr + 1 < count) ? 0x80 : 0x00));
    }
    return count;
}

/* returns the bytes written to out, or -(error code) */
static int32_t Convert_Events(const uint8_t * in, uint32_t in_len, uint8_t * out, int * loops)
{
    s_NOTEOFF_QUEUE queue;
    const uint8_t * in_end = in + in_len;
    uint8_t * out_start = out;
    uint32_t time_now = 0;                          /* the time of the last event written */
    uint32_t delta_time = 0;                        /* XMIDI ticks since then */
    int note_ons = 0;
    int loop_point = -1;
    int end_found = 0;

    memset(&queue, 0, sizeof(queue));
    queue.first = -1;
    *loops = 0;

    while(in < in_end && end_found == 0)
    {
        uint32_t event_length = 0;                  /* bytes copied from in to out */
        uint32_t skip_length = 0;                   /* bytes of in dropped after that */
        uint8_t extra[3] = { 0, 0, 0 };
        uint32_t extra_length = 0;                  /* bytes written before the event */
        int add_event = 1;
        uint8_t status = in[0];

        switch(status & 0xF0)
        {
            case 0x90:
            {
                /* note on, then the duration as a variable-length number */
                uint32_t duration = 0;
                uint8_t byte = 0;
                if(in_end - in < 4)
                {
                    return -STU_XMI_TO_MID_BAD_EVENT;
                }
                skip_length = 1;
                while(((byte = in[2 + skip_length]) & 0x80) != 0)
                {
                    duration = (duration | (byte & 0x7F)) << 7;
                    skip_length++;
                    if(in + 3 + skip_length > in_end)
                    {
                        return -STU_XMI_TO_MID_BAD_EVENT;
                    }
                }
                duration |= byte;
                if(Noteoff_Queue_Add(&queue, status, in[1], time_now + delta_time + duration) == 0)
                {
                    return -STU_XMI_TO_MID_TOO_MANY_NOTES;
                }
                note_ons++;
                event_length = 3;
            } break;
            case 0xB0:
            {
                uint8_t controller = 0;
                event_length = 3;
                if(in_end - in < 3)
                {
                    return -STU_XMI_TO_MID_BAD_EVENT;
                }
                controller = in[1];
                if(
                    (controller >= 0x20 && controller <= 0x2E) ||
                    (controller >= 0x3A && controller <= 0x3F) ||
                    (controller >= 0x6E && controller <= 0x78)
                )
                {
                    /* AIL's own controllers mean nothing to a MIDI player */
                    add_event = 0;
                    event_length = 0;
                    skip_length = 3;
                }
                if(controller == 0x74)              /* AIL loop: FOR */
                {
                    if(loop_point < 0)
                    {
                        loop_point = note_ons;
                    }
                }
                else if(controller == 0x75)         /* AIL loop: NEXT/BREAK -- end the track here */
                {
                    if(loop_point >= 0)
                    {
                        *loops = 1;
                    }
                    end_found = 1;
                    add_event = 1;
                    event_length = 0;
                    extra[0] = 0xFF;
                    extra[1] = 0x2F;
                    extra[2] = 0x00;
                    extra_length = 3;
                }
            } break;
            case 0xA0:
            case 0xE0:
            {
                event_length = 3;
            } break;
            case 0xC0:
            case 0xD0:
            {
                event_length = 2;
            } break;
            case 0x80:
            {
                return -STU_XMI_TO_MID_BAD_EVENT;   /* XMIDI has no note-offs */
            } break;
            case 0xF0:
            {
                switch(status & 0x0F)
                {
                    case 0x08:
                    case 0x0A:
                    case 0x0B:
                    case 0x0C:
                    {
                        event_length = 1;
                    } break;
                    case 0x0F:
                    {
                        if(in_end - in < 3)
                        {
                            return -STU_XMI_TO_MID_BAD_EVENT;
                        }
                        event_length = 3 + (uint32_t)in[2];
                        if(in[1] == 0x2F)
                        {
                            end_found = 1;
                        }
                        else if(in[1] == 0x51)
                        {
                            /* 1oom: MOO1 ignores tempo events; keeping them gives the wrong tempo (its tune 0x0A) */
                            add_event = 0;
                            skip_length = event_length;
                            event_length = 0;
                        }
                    } break;
                    default:
                    {
                        return -STU_XMI_TO_MID_BAD_EVENT;
                    } break;
                }
            } break;
            default:
            {
                /* 0x00-0x7F: XMIDI delay bytes, summed */
                add_event = 0;
                while(in < in_end && (*in & 0x80) == 0)
                {
                    delta_time += *in++;
                }
            } break;
        }

        if(in + event_length + skip_length > in_end)
        {
            return -STU_XMI_TO_MID_BAD_EVENT;
        }

        if(add_event != 0)
        {
            /* the note-offs due before this event */
            while(queue.first >= 0 && (time_now + delta_time) >= queue.table[queue.first].time)
            {
                s_NOTEOFF * noteoff = &queue.table[queue.first];
                uint32_t delay = noteoff->time - time_now;
                out += Write_Variable_Length(out, delay);
                *out++ = noteoff->channel_status;
                *out++ = noteoff->note;
                *out++ = 0x00;
                delta_time -= delay;
                time_now += delay;
                noteoff->channel_status = 0;
                queue.first = noteoff->next;
            }
            time_now += delta_time;
            out += Write_Variable_Length(out, delta_time);
            delta_time = 0;

            if(end_found != 0)
            {
                /* the last event: every note still sounding ends now */
                while(queue.first >= 0)
                {
                    s_NOTEOFF * noteoff = &queue.table[queue.first];
                    *out++ = noteoff->channel_status;
                    *out++ = noteoff->note;
                    *out++ = 0x00;
                    *out++ = 0x00;                  /* delta time 0 to the next */
                    noteoff->channel_status = 0;
                    queue.first = noteoff->next;
                }
            }

            memcpy(out, extra, extra_length);
            out += extra_length;
            memcpy(out, in, event_length);
            out += event_length;
            in += event_length;
        }

        in += skip_length;
    }

    return (int32_t)(out - out_start);
}

/* the TIMB and EVNT chunks of the first FORM XMID; returns 0 if there is none */
static int Find_Event_Chunk(const uint8_t * data, uint32_t length, const uint8_t ** events, uint32_t * events_length)
{
    uint32_t position = 0;

    /* skip the FORM XDIR / CAT XMID wrappers by searching for the first FORM whose type is XMID */
    while(position + 12 <= length)
    {
        if(memcmp(&data[position], "FORM", 4) == 0 && memcmp(&data[position + 8], "XMID", 4) == 0)
        {
            uint32_t form_end = position + 8 + Read_BE_32(&data[position + 4]);
            uint32_t chunk = position + 12;
            if(form_end > length)
            {
                form_end = length;
            }
            while(chunk + 8 <= form_end)
            {
                uint32_t chunk_length = Read_BE_32(&data[chunk + 4]);
                if(chunk_length > form_end - chunk - 8)
                {
                    return 0;
                }
                if(memcmp(&data[chunk], "EVNT", 4) == 0)
                {
                    *events = &data[chunk + 8];
                    *events_length = chunk_length;
                    return 1;
                }
                chunk += 8 + chunk_length + (chunk_length & 1);
            }
            return 0;
        }
        position++;
    }
    return 0;
}

int STU_XMI_To_MID(const uint8_t * xmi, uint32_t xmi_len, uint8_t ** mid_out, uint32_t * mid_len_out, int * loops_out)
{
    const uint8_t * events = NULL;
    uint32_t events_length = 0;
    uint8_t * mid = NULL;
    uint8_t * shrunk = NULL;
    uint32_t capacity = 0;
    int32_t track_length = 0;
    int loops = 0;

    *mid_out = NULL;
    *mid_len_out = 0;
    if(loops_out != NULL)
    {
        *loops_out = 0;
    }

    if(xmi == NULL)
    {
        return STU_XMI_TO_MID_BAD_HEADER;
    }
    if(xmi_len >= LBX_SOUND_HEADER_LENGTH && (xmi[0] | (xmi[1] << 8)) == LBX_SOUND_MAGIC)
    {
        xmi += LBX_SOUND_HEADER_LENGTH;
        xmi_len -= LBX_SOUND_HEADER_LENGTH;
    }
    if(Find_Event_Chunk(xmi, xmi_len, &events, &events_length) == 0)
    {
        return STU_XMI_TO_MID_BAD_HEADER;
    }

    /*
        Worst case per input byte: a note-on is at least 4 bytes in (status, note, velocity, duration) and at most 3 + 4 (delta) out,
        plus its note-off, 3 + 4 (delta) -- 14 bytes for 4, so 4x; the end adds at most 32 note-offs of 4 bytes and an end-of-track.
    */
    capacity = MID_HEADER_LENGTH + events_length * 4 + NOTEOFF_TABLE_SIZE * 4 + 16;
    mid = (uint8_t *)malloc(capacity);
    if(mid == NULL)
    {
        return STU_XMI_TO_MID_NO_MEMORY;
    }

    memcpy(&mid[0], "MThd", 4);
    Write_BE_32(&mid[4], 6);
    mid[8] = 0;                                     /* format 0 */
    mid[9] = 0;
    mid[10] = 0;                                    /* one track */
    mid[11] = 1;
    mid[12] = (XMID_TICKS_PER_QUARTER >> 8) & 0xFF;
    mid[13] = XMID_TICKS_PER_QUARTER & 0xFF;
    memcpy(&mid[14], "MTrk", 4);

    track_length = Convert_Events(events, events_length, &mid[MID_HEADER_LENGTH], &loops);
    if(track_length < 0)
    {
        free(mid);
        return (int)-track_length;
    }
    Write_BE_32(&mid[18], (uint32_t)track_length);

    shrunk = (uint8_t *)realloc(mid, MID_HEADER_LENGTH + (uint32_t)track_length);
    if(shrunk != NULL)
    {
        mid = shrunk;
    }

    *mid_out = mid;
    *mid_len_out = MID_HEADER_LENGTH + (uint32_t)track_length;
    if(loops_out != NULL)
    {
        *loops_out = loops;
    }
    return STU_XMI_TO_MID_OK;
}
