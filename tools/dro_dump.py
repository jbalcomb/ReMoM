"""Decode a DOSBox raw OPL capture (.dro, DBRAWOPL version 2.0) into one register write per line.

    python3 tools/dro_dump.py FILE.dro [--summary]

Output lines:  <time_ms> <register 000-1FF hex> <value hex>.  Register 1xx is the OPL3's second bank (port 222h/38Ah).
--summary prints the header, the duration, the write count and which special registers were written instead.
"""
import argparse
import collections
import struct
import sys


def read_dro(path):
    data = open(path, 'rb').read()
    if data[:8] != b'DBRAWOPL':
        raise ValueError('%s: not a DBRAWOPL file' % path)
    major, minor = struct.unpack_from('<HH', data, 8)
    if (major, minor) != (2, 0):
        raise ValueError('%s: DRO version %d.%d, only 2.0 is handled' % (path, major, minor))
    pair_count, length_ms, hardware, data_format, compression, short_delay, long_delay, codemap_length = struct.unpack_from('<IIBBBBBB', data, 12)
    codemap = data[26:26 + codemap_length]
    pos = 26 + codemap_length
    header = {'pairs': pair_count, 'length_ms': length_ms, 'hardware': hardware, 'format': data_format, 'compression': compression, 'short_delay': short_delay, 'long_delay': long_delay, 'codemap_length': codemap_length}
    writes = []
    now = 0
    for _ in range(pair_count):
        code, value = data[pos], data[pos + 1]
        pos += 2
        if code == short_delay:
            now += value + 1
        elif code == long_delay:
            now += (value + 1) << 8
        else:
            register = codemap[code & 0x7F] | (0x100 if code & 0x80 else 0)
            writes.append((now, register, value))
    return header, writes


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('dro')
    ap.add_argument('--summary', action='store_true')
    args = ap.parse_args()
    header, writes = read_dro(args.dro)
    if not args.summary:
        out = sys.stdout
        for now, register, value in writes:
            out.write('%d %03X %02X\n' % (now, register, value))
        return 0
    hardware_names = {0: 'OPL2', 1: 'dual OPL2', 2: 'OPL3'}
    print('header      %s (hardware %s)' % (header, hardware_names.get(header['hardware'], '?')))
    print('writes      %d, last at %d ms' % (len(writes), writes[-1][0] if writes else 0))
    by_register = collections.Counter(register for _, register, _ in writes)
    for register in (0x001, 0x008, 0x0BD, 0x104, 0x105):
        values = sorted(set('%02X' % value for _, r, value in writes if r == register))
        print('reg %03X     %5d writes, values %s' % (register, by_register[register], ' '.join(values[:16])))
    key_on = sum(1 for _, register, value in writes if (register & 0xFF) in range(0xB0, 0xB9) and value & 0x20)
    print('key-ons     %d' % key_on)
    print('bank 1      %d writes' % sum(1 for _, register, _ in writes if register & 0x100))
    return 0


if __name__ == '__main__':
    sys.exit(main())
