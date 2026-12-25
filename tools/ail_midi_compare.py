"""Compare the MIDI bytes ReMoM's MT-32 driver sent with OG Master of Magic 1.31's, as DOSBox-X recorded them.

    python3 tools/ail_midi_compare.py --oracle magic_000.mid --port remom_midi.log [--messages N] [--tolerance-ms MS]

    --oracle   DOSBox-X's "Record MIDI output" Standard MIDI File (tools/ail_capture_opl_oracle.py --midi)
    --port     ReMoM's REMOM_MIDI_LOG file: "<tick> <byte hex>" a line, tick = 1/120 s services (MoX/src/AIL.c)
    --messages compare only the first N messages of the shorter capture (default: all of it)
    --align-note
               time the messages from the first note-on instead of the first message: the time from start-up to the first note
               depends on how fast the game loads (DOSBox's cycles, the logos), not on the driver

Both are cut into MIDI messages (channel messages with their data bytes; system exclusive from F0 to F7) and compared in order,
byte for byte.  Timing is compared after aligning the first message of each: each message's time from the first, in milliseconds, must
agree within --tolerance-ms (default 20: one 1/120 s service is 8.3 ms, and DOSBox's capture is stamped in real time).  Prints the first
mismatch with the messages around it.  Exit 0 if everything compared matches.
"""
import argparse
import struct
import sys


def read_vln(data, pos):
    value = 0
    while True:
        byte = data[pos]
        pos += 1
        value = (value << 7) | (byte & 0x7F)
        if byte < 0x80:
            return value, pos


def channel_length(status):
    return 1 if (status & 0xF0) in (0xC0, 0xD0) else 2


def read_smf(path):
    """[(ms, bytes)] for every MIDI message in every track, in time order (meta events are skipped)."""
    data = open(path, 'rb').read()
    if data[:4] != b'MThd':
        sys.exit('ERROR: %s is not a Standard MIDI File' % path)
    header_length = struct.unpack('>I', data[4:8])[0]
    _, tracks, division = struct.unpack('>HHH', data[8:14])
    if division & 0x8000:
        frames = 256 - (division >> 8)
        ticks_per_frame = division & 0xFF
        tick_us = lambda tempo: 1000000.0 / (frames * ticks_per_frame)
    else:
        tick_us = lambda tempo: tempo / float(division)
    pos = 8 + header_length
    messages = []
    for _ in range(tracks):
        if data[pos:pos + 4] != b'MTrk':
            sys.exit('ERROR: %s: no MTrk at %d' % (path, pos))
        length = struct.unpack('>I', data[pos + 4:pos + 8])[0]
        pos += 8
        end = pos + length
        tempo = 500000
        us = 0.0
        running = None
        while pos < end:
            delta, pos = read_vln(data, pos)
            us += delta * tick_us(tempo)
            status = data[pos]
            if status == 0xFF:
                kind = data[pos + 1]
                size, pos = read_vln(data, pos + 2)
                if kind == 0x51:
                    tempo = (data[pos] << 16) | (data[pos + 1] << 8) | data[pos + 2]
                pos += size
                continue
            if status in (0xF0, 0xF7):
                size, body = read_vln(data, pos + 1)
                chunk = data[body:body + size]
                message = (bytes([0xF0]) + chunk) if status == 0xF0 else bytes(chunk)
                messages.append((us / 1000.0, message))
                pos = body + size
                continue
            if status & 0x80:
                running = status
                pos += 1
            message = bytes([running]) + data[pos:pos + channel_length(running)]
            pos += channel_length(running)
            messages.append((us / 1000.0, message))
        pos = end
    messages.sort(key=lambda item: item[0])
    return messages


def read_port_log(path):
    """[(ms, bytes)] from REMOM_MIDI_LOG, cut into messages the way an MPU-401 in UART mode passes them on."""
    stream = []
    for line in open(path, encoding='ascii'):
        tick, value = line.split()
        stream.append((int(tick), int(value, 16)))
    messages = []
    pos = 0
    while pos < len(stream):
        tick, status = stream[pos]
        if status == 0xF0:
            end = pos
            while end < len(stream) and stream[end][1] != 0xF7:
                end += 1
            messages.append((tick * 1000.0 / 120.0, bytes(value for _, value in stream[pos:end + 1])))
            pos = end + 1
            continue
        if status < 0x80:
            sys.exit('ERROR: %s: data byte %02X without a status at byte %d' % (path, status, pos))
        size = channel_length(status)
        messages.append((tick * 1000.0 / 120.0, bytes(value for _, value in stream[pos:pos + 1 + size])))
        pos += 1 + size
    return messages


def show(message):
    return ' '.join('%02X' % byte for byte in message)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--oracle', required=True)
    ap.add_argument('--port', required=True)
    ap.add_argument('--messages', type=int, default=0)
    ap.add_argument('--tolerance-ms', type=float, default=20.0)
    ap.add_argument('--align-note', action='store_true')
    args = ap.parse_args()

    oracle = read_smf(args.oracle)
    port = read_port_log(args.port)
    count = min(len(oracle), len(port))
    if args.messages > 0:
        count = min(count, args.messages)
    print('oracle: %d messages over %.1f s; port: %d messages over %.1f s; comparing %d' % (
        len(oracle), (oracle[-1][0] - oracle[0][0]) / 1000.0 if oracle else 0, len(port), (port[-1][0] - port[0][0]) / 1000.0 if port else 0, count))

    sysex = sum(1 for _, message in oracle[:count] if message[0] == 0xF0)
    notes = sum(1 for _, message in oracle[:count] if (message[0] & 0xF0) == 0x90 and len(message) > 2 and message[2] != 0)
    for index in range(count):
        if oracle[index][1] != port[index][1]:
            print('MISMATCH at message %d:' % index)
            for around in range(max(0, index - 3), min(count, index + 4)):
                print('  %s %5d  oracle %8.1f ms  %-40s  port %8.1f ms  %s' % ('>' if around == index else ' ', around, oracle[around][0] - oracle[0][0], show(oracle[around][1])[:40], port[around][0] - port[0][0], show(port[around][1])[:40]))
            return 1
    print('bytes: all %d messages match (%d system exclusive, %d note-ons)' % (count, sysex, notes))

    anchor = 0
    if args.align_note:
        anchor = next((index for index in range(count) if (oracle[index][1][0] & 0xF0) == 0x90 and len(oracle[index][1]) > 2 and oracle[index][1][2] != 0), 0)
        print('timing: aligned at message %d, the first note-on (%s)' % (anchor, show(oracle[anchor][1])))
    worst = 0.0
    worst_index = anchor
    for index in range(anchor, count):
        difference = abs((oracle[index][0] - oracle[anchor][0]) - (port[index][0] - port[anchor][0]))
        if difference > worst:
            worst = difference
            worst_index = index
    print('timing: largest difference %.1f ms, at message %d (%s)' % (worst, worst_index, show(oracle[worst_index][1])[:40]))
    if worst > args.tolerance_ms:
        print('TIMING beyond %.1f ms' % args.tolerance_ms)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
