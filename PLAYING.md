# Playing ReMoM

ReMoM is a source-code reconstruction of **Master of Magic** (Simtex, 1994-95).
You need the original game data files to play.

## Quick Start

1. Have your original **Master of Magic v1.31** files.
   A GOG, Steam, or original floppy/CD install all work.

2. Run the game:
   - **Windows:** `ReMoM.exe`
   - **Linux:** see **Which Linux download?** below — the `.deb` to install it
     properly, or the `.AppImage` to just run it.
   - **macOS:** not available yet.

   **ReMoM checks the usual GOG / Steam / CD install locations automatically** —
   if your Master of Magic is installed in one of those, it just works, with no
   setup at all.

3. If ReMoM can't find your data, it shows a dialog saying so. Point it at your
   Master of Magic folder — see **Telling ReMoM where your data is** below.

## Which Linux download?

Three artifacts, in the order most people want them:

| Download | Use it when | How |
|----------|-------------|-----|
| `remom_<ver>_amd64.deb` | You're on Debian, Ubuntu, Mint, Pop!_OS… and want it **installed** — in your application menu, uninstallable, SDL2 handled by the package manager. | `sudo apt install ./remom_<ver>_amd64.deb` |
| `ReMoM-<ver>-x86_64.AppImage` | Any other distro, or you'd rather not install anything. Bundles SDL2, so it runs anywhere. | `chmod +x` it, then run it |
| `ReMoM-<ver>-Linux-*.zip` / `.tar.gz` | You want the bare binary and already have SDL2. | extract, `./ReMoM` |

The `.deb` puts `ReMoM` on your `PATH`, so you can launch it from the menu or
just type `ReMoM`. `apt` pulls in SDL2 for you. To remove it:

```sh
sudo apt remove remom
```

That deletes the program but leaves your saves and settings alone (they live in
your home directory — see below). There is no repository to add yet, so `apt`
won't auto-update it; watch the [Releases](https://github.com/jbalcomb/ReMoM/releases)
page and install the newer `.deb` over the top when one appears.

**The AppImage can sit right in your Master of Magic folder.** Put the `.AppImage` in the
folder with your game files and it uses them. Your settings, saves and logs still go in
the per-user folders below, the same as with the `.deb`.

Older AppImages (0.99.1 and before) kept settings and saves in a `remom_app_dir/` folder
next to the `.AppImage` instead. The first time you run a newer one, it copies them to the
per-user folders, without overwriting anything already there, and leaves a `MOVED.txt` in
`remom_app_dir/` listing what went where. Read it before deleting the folder: a save or setting
that is different from the one already in the per-user folder is not copied, and `MOVED.txt`
marks it "still only here", with both dates, so you can choose which one to keep. When nothing is
marked, `MOVED.txt` says the folder can be deleted.

## Telling ReMoM where your data is

Only needed if auto-detect didn't find your install (e.g. it's in a
non-standard folder). ReMoM searches these places in order and uses the first
one that has the data:

1. the `REMOM_DATA_DIR` environment variable,
2. the `game_data` path in your `ReMoM.ini`,
3. the folder next to `ReMoM`,
4. the usual GOG / Steam / CD install locations (auto-detected),
5. the current working directory.

Pick whichever is easiest:

**`REMOM_DATA_DIR` — quickest.** Point it at the folder that holds your `.LBX`
files:

- **Linux / macOS:** `REMOM_DATA_DIR="/games/Master of Magic" ./ReMoM`
  (add `export REMOM_DATA_DIR="/games/Master of Magic"` to `~/.bashrc` /
  `~/.zshrc` to make it permanent).
- **Windows (PowerShell):** `$env:REMOM_DATA_DIR = "D:\Master of Magic"; .\ReMoM.exe`
- **Windows (cmd):** `set REMOM_DATA_DIR=D:\Master of Magic` then `ReMoM.exe`

**`ReMoM.ini` — permanent, no environment variable.** Open your `ReMoM.ini` (see
*Your settings file* below), find the `game_data` line, remove the `;` in front of it and
put in your folder:

```ini
[Paths]
game_data = /games/Master of Magic
```

The path may contain spaces (no quotes needed).

**Copy the files next to `ReMoM`.** Or just drop every `.LBX` file into the
same folder as the executable — no config needed. Copy the `FAT.*` files too
(`FAT.OPL`, `FAT.AD`, `FAT.MT`): they are the instruments the music is played
with, and without them there is no music. (`CONFIG.MOM`, the old DOS sound
config, isn't needed: ReMoM plays as a Sound Blaster Pro 2 whatever it says,
unless you choose otherwise. See *Sound* below.)

## Fullscreen, window and picture

ReMoM starts **fullscreen**: a borderless window covering your whole monitor, taskbar included. Your screen never changes
resolution, and Alt+Tab is instant. (ReMoM has no *exclusive* fullscreen, the old kind that switches the monitor's resolution.)
While you're in fullscreen, the mouse stays on the game picture until you Alt+Tab away.

Press **Alt+Enter** at any time to switch to a normal window, which you can move and resize, and again to go back. The game
itself never sees Alt+Enter, so it can't trigger anything in-game.

To choose how ReMoM **starts**, edit the `[Video]` section of your `ReMoM.ini` (see *Your settings file* below). Remove the `;`
in front of a setting to switch it on:

```ini
[Video]
startup_window = windowed
scale_mode = integer
aspect_ratio = 4:3
```

| Setting | Choices | Default |
|---------|---------|---------|
| `startup_window` | `fullscreen`: the whole monitor, as above.<br>`windowed`: a normal window you can move and resize. | `fullscreen` |
| `scale_mode` | `integer`: the biggest whole-number scale that fits, black bars around it. Every pixel the same size, perfectly crisp.<br>`fit_nearest`: as big as the screen allows. Fills more of it, but some pixel rows and columns come out one screen pixel wider than others.<br>`fit_sharp_bilinear`: the same size as `fit_nearest`, every pixel the same size, with the edges between pixels softened very slightly. | `integer` |
| `aspect_ratio` | `16:10`: square pixels.<br>`4:3`: the shape the game had on a 1994 monitor, each pixel a little taller than wide, so circles come out round. In a window, it opens at 1280x960. | `16:10` |
| `monitor` | `auto`: the monitor your desktop chooses, as for any other program.<br>`0`: the first monitor, `1` the second, and so on (see *Advanced: finding your monitor's number* below). On a Linux Wayland desktop only a fullscreen start follows it, because the desktop places windows itself. | `auto` |

A value ReMoM doesn't understand is ignored, and the default is used, so a typo never stops the game from starting.

## Mouse speed

By default the game's mouse pointer moves exactly as fast as your desktop's pointer: ReMoM shows the normal system pointer.
On a big screen that can feel slow, since the picture is so much bigger than the game's 320x200. To speed it up (or slow
it down), set `mouse_speed` in the `[Mouse]` section of your `ReMoM.ini`, in percent:

```ini
[Mouse]
mouse_speed = 200
```

| Setting | Choices | Default |
|---------|---------|---------|
| `mouse_speed` | A whole number from `10` to `1000`. `100` is your desktop's speed, `200` twice as fast, `50` half as fast. | `100` |

With any speed but `100`, ReMoM moves and draws the pointer itself while the mouse is captured, the way DOSBox does:

- **Fullscreen** captures the mouse as always.
- **In a window**, click in the game to capture the mouse. **Middle-click** lets it go again, and the desktop pointer comes
  back where the game's pointer was.

Your desktop's pointer acceleration (Windows' *Enhance pointer precision*) doesn't apply while the mouse is captured.

## Sound

ReMoM plays the music and sound effects the way Master of Magic did on a Sound Blaster Pro 2: the same
music driver, playing the same instruments on an emulated OPL3 chip, and the same sound-effect player.

To change how loud it is, edit the `[Audio]` section of your `ReMoM.ini`:

```ini
[Audio]
volume = 60
sound_card = sbpro2
```

| Setting | Choices | Default |
|---------|---------|---------|
| `volume` | `0` (silent) to `100`: how loud the music and sound effects are, in percent. `100` is the full level the original's sound card put out, which can be loud. | `60` |
| `sound_card` | Which of the sound cards the original's INSTALL program offered ReMoM plays as, whatever your `CONFIG.MOM` says:<br>`sbpro2`: Sound Blaster Pro 2: music on an emulated OPL3 chip, and the digital sound effects.<br>`mt32`: Roland MT-32 music, on an emulated MT-32, with the Sound Blaster Pro 2's sound effects. It needs the MT-32's ROMs (see *Roland MT-32 music* below).<br>`sbpro`: the first Sound Blaster Pro: stereo music on two OPL2 chips, and the sound effects.<br>`adlib`: Ad Lib: mono OPL2 music and no sound effects.<br>`speaker`: the PC speaker: sound effects only. The original played no music on the speaker either.<br>`gm`: General MIDI music on your system's MIDI synth, with the Sound Blaster Pro 2's sound effects. Windows only (it uses Windows' own synth); elsewhere the music is the Sound Blaster Pro 2's. ReMoM's volume setting doesn't reach that synth: use the system's volume for it.<br>`config_mom`: use the sound card chosen in `CONFIG.MOM`. | `sbpro2` |

### Roland MT-32 music

Master of Magic's music was also written for the Roland MT-32. ReMoM plays it on an emulated MT-32 (Munt), which needs the MT-32's
two ROM files. ReMoM doesn't include them. When you set `sound_card = mt32` and they're missing, ReMoM asks at start-up whether to
download them from archive.org (576 KB). If you say yes, it downloads them, checks that they are exactly the files expected, and saves
them in your ReMoM user folder, the one that holds your saved games. If you say no, or the download fails, the music plays as the Sound Blaster Pro 2's
that time. To stop the question, set `sound_card = sbpro2`.

You can also download them yourself and put them in that folder:

- `MT32_CONTROL.ROM`: https://archive.org/download/mame-versioned-roland-mt-32-and-cm-32l-rom-files/MT-32_v1.07_legacy_ROM_files.zip/MT32_CONTROL.ROM
- `MT32_PCM.ROM`: https://archive.org/download/mame-versioned-roland-mt-32-and-cm-32l-rom-files/MT-32_v1.07_legacy_ROM_files.zip/MT32_PCM.ROM

On Windows ReMoM downloads with the system's own web client; on Linux and macOS it needs the `curl` or `wget` program. If neither
is installed, ReMoM shows these links and the folder instead.

## Your settings file

ReMoM makes `ReMoM.ini` the first time you start it, with every setting in it switched off (a `;` at the start of the line)
and explained, so the defaults are used until you change one:

| OS | Location of `ReMoM.ini` |
|----|-------------------------|
| Windows | `%APPDATA%\ReMoM\ReMoM.ini` (paste `%APPDATA%\ReMoM` into the Explorer address bar) |
| Linux | `~/.config/ReMoM/ReMoM.ini` |

- **`ReMoM_example.ini`**, in the same folder, shows every setting at its default. ReMoM never reads it, and each new
  version replaces it.
- **When a new version adds settings**, they're added to your `ReMoM.ini`, switched off, with their explanation. Your file
  as it was is kept beside it as `ReMoM_backup_<date and time>.ini`. Nothing you wrote is changed.
- **A `ReMoM.ini` next to the program** (next to `ReMoM.exe`, or next to the `.AppImage` file) is used instead, if you make
  one: that whole file, and nothing from the one above. It gets new settings, a backup and an example file the same way.
  That's handy for a copy kept on a USB stick.

To see which file ReMoM used, look for the `settings: using` line near the top of its log.

## Where ReMoM keeps your saves and settings

ReMoM never writes into your original Master of Magic folder — it keeps its own
working copies of `CONFIG.MOM`, `MAGIC.SET`, and your save games in a per-user
data folder:

| OS | ReMoM data folder |
|----|-------------------|
| Linux | `~/.local/share/ReMoM/` |
| Windows | `%APPDATA%\ReMoM\` |
| macOS | `~/Library/Application Support/ReMoM/` |

On first run it copies those files (including any existing `SAVE1.GAM`–`SAVE9.GAM`
that sit next to your game data) into that folder; from then on it reads and
writes only its own copies, so your originals stay put.

To **reset ReMoM's working files from your original data** — for example after
replacing your game files — run:

```sh
ReMoM --orig-files
```

This re-copies `CONFIG.MOM`, `MAGIC.SET`, and `SAVE1-9.GAM` from your original
Master of Magic folder, first moving the current copies into a timestamped
`backup-YYYYMMDD-HHMMSS/` folder inside the ReMoM data folder (so nothing is
lost).

## Troubleshooting

- **"ReMoM could not find your Master of Magic game data"** — the `.LBX` files
  aren't where ReMoM looked. Either copy them next to `ReMoM`, or point ReMoM
  at them with `REMOM_DATA_DIR` or `ReMoM.ini` (see *Telling ReMoM where your
  data is* above). The dialog lists which files are missing.

- **Black screen on launch** — try resizing or alt-tabbing. Some systems
  need a moment for the SDL window to initialize.

- **Mouse cursor looks wrong or disappears** — ReMoM draws the cursor as a
  hardware/OS cursor for smoothness. If it misbehaves on your GPU or driver, fall
  back to the old software cursor by setting `REMOM_HW_CURSOR=0` (same way you'd
  set `REMOM_DATA_DIR` above).

- **No music** — check that the `FAT.OPL` file from your Master of Magic folder is next to the
  `.LBX` files (see *Telling ReMoM where your data is*). ReMoM plays the music the way the
  original's Sound Blaster did, with the instruments in that file, so nothing else needs to be
  installed. ReMoM's log says `no music` when it can't find the file.

- **Too loud or too quiet** — set `volume` in the `[Audio]` section of your `ReMoM.ini`
  (see *Sound* above).

## Advanced: finding your monitor's number

With more than one monitor, `monitor = N` in the `[Video]` section of your `ReMoM.ini` picks the one ReMoM starts on. The
numbers are ReMoM's own and start at 0. They don't always match the numbers your desktop's display settings show, so look
them up in ReMoM's log:

1. Start ReMoM once and quit.
2. Open the log, `remom_log_new.txt`:

   | OS | Log folder |
   |----|------------|
   | Windows | `%LOCALAPPDATA%\ReMoM\logs\` (paste it into the Explorer address bar) |
   | Linux | `~/.local/state/ReMoM/` |

3. Near the top, ReMoM lists every monitor it found, with its number, name, resolution and refresh rate:

   ```
   graphics:   display [0] DELL U2720Q = 3840x2160 @ 60 Hz
   graphics:   display [1] LG ULTRAGEAR = 2560x1440 @ 144 Hz
   ```

4. Put the number of the one you want in `ReMoM.ini`, without the `;` in front:

   ```ini
   [Video]
   monitor = 1
   ```

The order of the list:

- **Windows:** `0` is your main display (Settings, System, Display, "Make this my main display"). The others follow in the order
  Windows reports them, which isn't always the order of the 1, 2, 3 labels in Display settings.
- **Linux, X11:** `0` is the primary output (the one `xrandr` marks `primary`), then the rest.
- **Linux, Wayland** (GNOME, KDE Plasma and most current desktops): in the order your desktop announces the monitors, which has
  nothing to do with which one is on the left or which is primary.

If two monitors have the same name and resolution, try `monitor = 0`, then `monitor = 1`, and see where the game opens. The
log also says where it went: look for `graphics: fullscreen (display N)`. A number with no monitor behind it (a monitor
that's unplugged, say) is logged and ignored, and ReMoM starts as if you'd written `auto`.

On a Linux Wayland desktop, `monitor` only applies when ReMoM starts fullscreen (the default). In a window, your desktop
chooses where the window goes, as it does for every program.

## Links

- Project page: https://github.com/jbalcomb/ReMoM
- Discord: [#mom-reverse-engineering](https://discord.gg/kSNA8bE6Wt)
  on the "Master of Magic - Fans" server
