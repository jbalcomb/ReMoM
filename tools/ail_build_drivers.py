"""Rebuild the AIL 2.14 .ADV drivers from ext/ail214 source with Borland C++ 3.1's TASM/TLINK in DOSBox-X, the way AIL.MAK does,
and compare every one byte for byte against the release binary in ext/ail214 and against the entries of assets/SNDDRV.LBX.

    python3 tools/ail_build_drivers.py --ail /c/STU/devel/ReMoM/ext/ail214 --snddrv /c/STU/devel/ReMoM/assets/SNDDRV.LBX         --bc /c/STU/devel/mom131-source-map/tools --dosbox /c/DOSBox-X/dosbox-x.exe --work DIR

    --ail     the AIL 2.14 release folder (ext/ail214 -- gitignored, so it is only in a checkout that has it)
    --snddrv  the game's SNDDRV.LBX (game data, gitignored)
    --bc      the folder that holds BORLANDC (mounted as C:)
    --dosbox  dosbox-x.exe
    --work    an empty scratch folder (mounted as D:); sources are copied into it and the .ADV files are built there

Exit status 0 when every rebuilt driver equals its release binary.
"""
import argparse
import glob
import hashlib
import os
import shutil
import struct
import subprocess
import sys


# (driver, source, defines) -- exactly the AIL.MAK rules
DRIVERS = [
    ('MT32MPU', 'XMIDI', '/dMT32 /dMPU401'),
    ('ADLIB', 'XMIDI', '/dADLIBSTD'),
    ('SBFM', 'XMIDI', '/dSBSTD'),
    ('SBP1FM', 'XMIDI', '/dSBPRO1'),
    ('SBP2FM', 'XMIDI', '/dSBPRO2'),
    ('PASFM', 'XMIDI', '/dPAS'),
    ('PASOPL', 'XMIDI', '/dPASOPL'),
    ('ADLIBG', 'XMIDI', '/dADLIBG'),
    ('TANDY', 'XMIDI', '/dTANDY'),
    ('PCSPKR', 'XMIDI', '/dIBMPC'),
    ('PASDIG', 'DMASOUND', '/dPAS'),
    ('ALGDIG', 'DMASOUND', '/dADLIBG'),
    ('SBDIG', 'DMASOUND', '/dSBSTD'),
    ('SBPDIG', 'DMASOUND', '/dSBPRO'),
]


def lbx_entries(path):
    data = open(path, 'rb').read()
    count = struct.unpack_from('<H', data, 0)[0]
    offsets = [struct.unpack_from('<I', data, 8 + 4 * i)[0] for i in range(count + 1)]
    return [data[offsets[i]:offsets[i + 1]] for i in range(count)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--ail', required=True)
    ap.add_argument('--snddrv', required=True)
    ap.add_argument('--bc', required=True)
    ap.add_argument('--dosbox', required=True)
    ap.add_argument('--work', required=True)
    args = ap.parse_args()

    AIL = os.path.abspath(args.ail)
    work = os.path.abspath(args.work)
    os.makedirs(work, exist_ok=True)
    if os.listdir(work):
        sys.exit('ERROR: --work %s is not empty' % work)
    for pattern in ('*.ASM', '*.INC', '*.MAC', 'EXE2BIN.EXE'):
        for f in glob.glob(os.path.join(AIL, pattern)):
            shutil.copy(f, work)

    lines = ['@echo off']
    for name, src, defines in DRIVERS:
        lines += ['tasm /zi /m /w+ /ml %s %s.asm; >> BUILD.LOG' % (defines, src.lower()),
                  'tlink /c /x %s; >> BUILD.LOG' % src.lower(),
                  'exe2bin %s.exe %s.adv >> BUILD.LOG' % (src.lower(), name.lower()),
                  'del %s.exe' % src.lower(),
                  'del %s.obj' % src.lower()]
    open(os.path.join(work, 'BUILDALL.BAT'), 'w', newline='\r\n').write('\n'.join(lines) + '\n')
    conf = os.path.join(work, 'BUILD.CNF')
    open(conf, 'w').write(
        '[dosbox]\nmemsize=16\n[cpu]\ncycles=max\ncore=normal\n[mixer]\nnosound=true\n[speaker]\npcspeaker=false\n'
        '[sblaster]\nsbtype=none\n[dos]\nxms=true\nems=false\n[autoexec]\nmount c "%s"\nmount d "%s"\nc:\n'
        'set PATH=C:\\BORLANDC\\BIN;D:\\\nd:\ncall BUILDALL.BAT\nexit\n' % (os.path.abspath(args.bc), work))
    subprocess.run([args.dosbox, '-silent', '-fastlaunch', '-nogui', '-conf', conf], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=600)

    snddrv = lbx_entries(args.snddrv)
    failures = 0
    print('%-8s %6s %-8s %-16s %s' % ('driver', 'bytes', 'release', 'SNDDRV.LBX', 'sha256'))
    for name, _, _ in DRIVERS:
        built_path = os.path.join(work, name + '.ADV')
        if not os.path.exists(built_path):
            print('%-8s  NOT BUILT -- see %s' % (name, os.path.join(work, 'BUILD.LOG')))
            failures += 1
            continue
        built = open(built_path, 'rb').read()
        release = open(os.path.join(AIL, name + '.ADV'), 'rb').read()
        same = built == release
        failures += not same
        in_lbx = [str(i) for i, e in enumerate(snddrv) if e == built]
        print('%-8s %6d %-8s %-16s %s' % (name, len(built), 'EQUAL' if same else 'DIFFER', ','.join(in_lbx) or '-', hashlib.sha256(built).hexdigest()))
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main())
