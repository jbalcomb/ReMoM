"""Capture OG Master of Magic's OPL register writes in DOSBox-X (its DBRAWOPL .dro capture), as the oracle for the AIL port.

    python3 tools/ail_capture_opl_oracle.py --dosbox /c/DOSBox-X/dosbox-x.exe --game DIR --capture DIR --seconds 90 [--command MAGIC.EXE]

    --game     a SCRATCH copy of an official 1.31 install, with a CONFIG.MOM for the Sound Blaster Pro 2 (music and digital driver 32,
               port 220h, IRQ 7, DMA 1). Never point this at a folder holding saves you care about.
    --capture  an empty folder for the .dro (DOSBox-X's 'captures' directory)

DOSBox-X runs windowed (the menu is how the capture is started), with an OPL3 at 388h/220h and Nuked as its OPL emulator.  The
capture is started from the window's native menu ("Record FM (OPL) output") by posting WM_COMMAND, before the game makes a sound
(DOSBox-X begins the file at the first note), and stopped the same way after --seconds.  Windows only.

    --midi ROMDIR
               capture the MIDI output instead (the Roland MT-32 driver): an intelligent-mode MPU-401 at 330h playing into DOSBox-X's own
               MT-32 with the ROMs in ROMDIR (MT32_CONTROL.ROM, MT32_PCM.ROM), recorded with the "Record MIDI output" menu item as a
               Standard MIDI File.  The game's CONFIG.MOM must choose the Roland (music driver 49, port 330h).  Compare with
               tools/ail_midi_compare.py.
"""
import argparse
import ctypes
import ctypes.wintypes as wt
import os
import subprocess
import sys
import time

user32 = ctypes.WinDLL('user32', use_last_error=True)
WM_COMMAND = 0x0111
MF_BYPOSITION = 0x400

EnumWindowsProc = ctypes.WINFUNCTYPE(wt.BOOL, wt.HWND, wt.LPARAM)
user32.GetMenu.restype = wt.HMENU
user32.GetSubMenu.restype = wt.HMENU
user32.GetSubMenu.argtypes = [wt.HMENU, ctypes.c_int]
user32.GetMenuItemCount.argtypes = [wt.HMENU]
user32.GetMenuItemID.argtypes = [wt.HMENU, ctypes.c_int]
user32.GetMenuItemID.restype = wt.UINT
user32.GetMenuStringW.argtypes = [wt.HMENU, wt.UINT, wt.LPWSTR, ctypes.c_int, wt.UINT]


def find_main_window(pid):
    found = []

    def callback(hwnd, _):
        window_pid = wt.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(window_pid))
        if window_pid.value == pid and user32.IsWindowVisible(hwnd) and user32.GetMenu(hwnd):
            found.append(hwnd)
        return True

    user32.EnumWindows(EnumWindowsProc(callback), 0)
    return found[0] if found else None


def walk_menu(menu, depth=0, out=None):
    out = [] if out is None else out
    for position in range(user32.GetMenuItemCount(menu)):
        buffer = ctypes.create_unicode_buffer(256)
        user32.GetMenuStringW(menu, position, buffer, 256, MF_BYPOSITION)
        sub = user32.GetSubMenu(menu, position)
        out.append((depth, buffer.value, user32.GetMenuItemID(menu, position)))
        if sub:
            walk_menu(sub, depth + 1, out)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dosbox', required=True)
    ap.add_argument('--game', required=True)
    ap.add_argument('--capture', required=True)
    ap.add_argument('--seconds', type=float, default=90)
    ap.add_argument('--command', default='MAGIC.EXE')
    ap.add_argument('--arm-delay', type=float, default=1.0, help='seconds between the window appearing and arming the capture')
    ap.add_argument('--midi', metavar='ROMDIR', help='capture the MIDI output to an MT-32 with these ROMs, instead of the OPL')
    args = ap.parse_args()

    game = os.path.abspath(args.game)
    capture = os.path.abspath(args.capture)
    os.makedirs(capture, exist_ok=True)
    if os.listdir(capture):
        sys.exit('ERROR: --capture %s is not empty' % capture)
    conf = os.path.join(capture, 'oracle.conf')
    open(conf, 'w').write(
        '[sdl]\nautolock=false\n[dosbox]\nmemsize=16\ncaptures=%s\n[cpu]\ncore=normal\ncycles=max\n'
        '[sblaster]\nsbtype=sbpro2\nsbbase=220\nirq=7\ndma=1\nhdma=5\noplmode=opl3\noplemu=nuked\noplrate=49716\n'
        '%s'
        '[log]\nlogfile=%s\n[dos]\nxms=true\nems=true\n[autoexec]\nmount c "%s"\nc:\n%s\n' % (capture,
            '' if args.midi is None else '[midi]\nmpu401=intelligent\nmpubase=330\nmididevice=mt32\n[mt32]\nromdir=%s\n' % os.path.abspath(args.midi),
            os.path.join(capture, 'dosbox.log'), game, args.command))

    proc = subprocess.Popen([args.dosbox, '-fastlaunch', '-conf', conf], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    hwnd = None
    for _ in range(100):
        hwnd = find_main_window(proc.pid)
        if hwnd:
            break
        time.sleep(0.1)
    if not hwnd:
        proc.kill()
        sys.exit('ERROR: no DOSBox-X window with a menu for pid %d' % proc.pid)

    items = walk_menu(user32.GetMenu(hwnd))
    what = 'OPL' if args.midi is None else 'MIDI'
    record = [item for item in items if what in item[1] and 'Record' in item[1]]
    if not record:
        proc.kill()
        for depth, text, item_id in items:
            print('%s%s  [%d]' % ('  ' * depth, text, item_id))
        sys.exit('ERROR: no "Record ... %s" item in the menu (tree above)' % what)
    record_id = record[0][2]
    print('menu item: %r id %d' % (record[0][1], record_id))

    time.sleep(args.arm_delay)
    user32.PostMessageW(hwnd, WM_COMMAND, record_id, 0)
    print('capture armed; running %s for %.0f s' % (args.command, args.seconds))
    time.sleep(args.seconds)
    user32.PostMessageW(hwnd, WM_COMMAND, record_id, 0)
    time.sleep(2)
    proc.kill()
    proc.wait()
    for name in sorted(os.listdir(capture)):
        print('%10d  %s' % (os.path.getsize(os.path.join(capture, name)), name))
    return 0


if __name__ == '__main__':
    sys.exit(main())
