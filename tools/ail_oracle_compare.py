"""Compare the C AIL port's OPL register log with an OG 1.31 DOSBox capture (tests/ail_oracle/*.dro).

    python3 tools/ail_oracle_compare.py REGLOG.txt ORACLE.dro [--context 6]

REGLOG.txt is ail_render's --reglog ("<tick> <register hex> <value hex>" per write).  DOSBox-X opens the .dro at the first key-on (a write
to B0-B8 / 1B0-1B8 with bit 5 set) after its capture is armed -- not necessarily the song's first note -- and first writes its copy of the
chip's registers, all at 0 ms, ending with that key-on.  So the oracle is anchored at its first key-on, and the port log is searched for the
earliest write from which the next --align writes equal the oracle's from its anchor:
  1. snapshot: the port's register file just before that point vs the .dro's writes before its anchor
     (registers 002-004, the timers the game's detect_device programs, are not compared: the port does no detection);
  2. sequence: every (register, value) write from the anchor on, in order.
DOSBox's capture leaves out every write that does not change the register's value (seen in the captures; DOSBox's source was not read),
so the port log is filtered the same way before comparing: a running register file, starting at 0, and only writes that change it.
Exit status 0 when the sequence matches for the whole overlap and the snapshot agrees.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dro_dump import read_dro  # noqa: E402

TIMER_REGISTERS = {0x002, 0x003, 0x004}

# the registers that exist on the chip: DOSBox's register dump holds only these (reset_synth also writes the gaps, e.g. 026h-027h)
OPERATOR_OFFSETS = [0, 1, 2, 3, 4, 5, 8, 9, 10, 11, 12, 13, 16, 17, 18, 19, 20, 21]
REAL_REGISTERS = set()
for bank in (0x000, 0x100):
    for base in (0x20, 0x40, 0x60, 0x80, 0xE0):
        REAL_REGISTERS.update(bank + base + offset for offset in OPERATOR_OFFSETS)
    for base in (0xA0, 0xB0, 0xC0):
        REAL_REGISTERS.update(bank + base + channel for channel in range(9))
REAL_REGISTERS.update({0x001, 0x008, 0x0BD, 0x104, 0x105})


def snapshot_value(register, value):
    """DOSBox's dump writes B0-B8 with the key-on bit cleared, so a restore can't start notes"""
    return value & ~0x20 if 0xB0 <= (register & 0xFF) <= 0xB8 else value


def is_key_on(register, value):
    return 0xB0 <= (register & 0xFF) <= 0xB8 and (value & 0x20) != 0


def first_key_on(writes):
    for index, (_, register, value) in enumerate(writes):
        if is_key_on(register, value):
            return index
    return None


def read_reglog(path):
    writes = []
    for line in open(path, encoding='ascii'):
        tick, register, value = line.split()
        writes.append((int(tick), int(register, 16), int(value, 16)))
    return writes


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('reglog')
    ap.add_argument('dro')
    ap.add_argument('--context', type=int, default=6)
    ap.add_argument('--align', type=int, default=32, help='writes that must agree to fix the alignment')
    args = ap.parse_args()

    port_raw = read_reglog(args.reglog)
    port = []
    registers = {}
    for tick, register, value in port_raw:
        if registers.get(register, 0) != value:     # DOSBox records only writes that change the register
            port.append((tick, register, value))
        registers[register] = value
    print('port log    : %d writes, %d of them change a register (the ones DOSBox would record)' % (len(port_raw), len(port)))
    _, oracle = read_dro(args.dro)
    oracle_start = first_key_on(oracle)
    if oracle_start is None:
        print('no key-on in the oracle')
        return 1
    want = [(r, v) for _, r, v in oracle[oracle_start:oracle_start + args.align]]
    pairs = [(r, v) for _, r, v in port]
    port_start = next((i for i in range(len(pairs) - len(want) + 1) if pairs[i:i + len(want)] == want), None)
    if port_start is None:
        port_start = first_key_on(port)
        print('alignment   : the first %d oracle writes from its first key-on are nowhere in the port log; aligning first key-on to first key-on' % len(want))
        if port_start is None:
            print('no key-on in the port log')
            return 1
    else:
        print('alignment   : oracle key-on %03X %02X = port write %d (tick %d, %.2f s)' % (oracle[oracle_start][1], oracle[oracle_start][2], port_start, port[port_start][0], port[port_start][0] / 120.0))

    # 1. snapshot
    port_regs = {}
    for _, register, value in port[:port_start]:
        port_regs[register] = value
    oracle_regs = {}
    for _, register, value in oracle[:oracle_start]:
        oracle_regs[register] = value
    snapshot_diffs = []
    for register in sorted(set(port_regs) | set(oracle_regs)):
        if register in TIMER_REGISTERS or register not in REAL_REGISTERS:
            continue
        a = snapshot_value(register, port_regs.get(register, 0))
        b = snapshot_value(register, oracle_regs.get(register, 0))
        if a != b:
            snapshot_diffs.append((register, a, b))
    print('snapshot    : %d registers before the first key-on in the oracle, %d differ from the port%s' % (len(oracle_regs), len(snapshot_diffs), '' if not snapshot_diffs else ':'))
    for register, a, b in snapshot_diffs[:20]:
        print('              %03X port %02X oracle %02X' % (register, a, b))

    # 2. sequence
    a = [(r, v) for _, r, v in port[port_start:]]
    b = [(r, v) for _, r, v in oracle[oracle_start:]]
    overlap = min(len(a), len(b))
    mismatch = next((i for i in range(overlap) if a[i] != b[i]), None)
    if mismatch is None:
        print('sequence    : MATCH -- all %d writes of the overlap agree (port %d, oracle %d from the first key-on)' % (overlap, len(a), len(b)))
        return 0 if not snapshot_diffs else 1
    print('sequence    : MISMATCH at write %d of %d (port %d, oracle %d from the first key-on)' % (mismatch, overlap, len(a), len(b)))
    low = max(0, mismatch - args.context)
    high = min(overlap, mismatch + args.context + 1)
    print('              #      port (tick reg val)     oracle (ms reg val)')
    for i in range(low, high):
        pt, pr, pv = port[port_start + i]
        ot, orr, ov = oracle[oracle_start + i]
        print('              %-6d %6d %03X %02X          %6d %03X %02X   %s' % (i, pt, pr, pv, ot, orr, ov, '<--' if (pr, pv) != (orr, ov) else ''))
    return 1


if __name__ == '__main__':
    sys.exit(main())
