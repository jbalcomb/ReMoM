# PLAN — Port the Audio Interface Library (AIL 2.14) to C

**Status:** Draft
**Date:** 2026-11-28
**Related:** [PRD-Native-Win32-Audio.md](PRD-Native-Win32-Audio.md), [BRA-Native-Win32-Audio.md](BRA-Native-Win32-Audio.md) (WildMIDI decision; this plan proposes a different path, see §2)

## 1. Goal

Play Master of Magic's music and sound effects the way 1.31 did. The XMIDI sequences are interpreted by the same sequencer and voiced on an emulated OPL chip by the same Yamaha driver logic that SimTex shipped. Effects play through AIL's digital-sound semantics. A single engine serves all three backends (SDL2, SDL3, Win32), and windowless DeMoM can render the output.

## 2. Why this replaces the WildMIDI route

The BRA chose a forked WildMIDI and then found ([BRA §6.1](BRA-Native-Win32-Audio.md)) that WildMIDI's only patch store is GENMIDI-shaped. Reaching fidelity with it needs three invasive changes to someone else's library: a generalized patch model, a GTL loader and a 4-operator synth. All three are things AIL already does, and we have AIL's source:

| Fact | Evidence |
|---|---|
| 15 of 22 entries in `SNDDRV.LBX` are **byte-identical** to the AIL 2.14 release drivers: ADLIB, SBFM, SBDIG, SBP1FM, SBPDIG, SBP2FM, PASFM, PASDIG, PASOPL, ADLIBG, ALGDIG, MT32MPU | compared this session: `assets/SNDDRV.LBX` against [ext/ail214/*.ADV](../../ext/ail214/) |
| Those drivers are built from [XMIDI.ASM](../../ext/ail214/XMIDI.ASM) + [YAMAHA.INC](../../ext/ail214/YAMAHA.INC) (or [MT32.INC](../../ext/ail214/MT32.INC)) by `/d` switches | [AIL.MAK](../../ext/ail214/AIL.MAK) |
| The API module MoM links (`AIL.OBJ`) is already proven: TASM 3.1 rebuilds it byte for byte | [frozen/bin-mom-v131/src/ail/README.txt](../../frozen/bin-mom-v131/src/ail/README.txt); the three frozen files equal the release copies apart from line endings (checked this session) |
| YAMAHA.INC implements OPL3 4-op voices, the voice priority and stealing, the timbre cache and the TIMB requests: everything WildMIDI lacks | [YAMAHA.INC:1365](../../ext/ail214/YAMAHA.INC#L1365) `assign_voice`, [:1975](../../ext/ail214/YAMAHA.INC#L1975) `update_priority`, [:2094](../../ext/ail214/YAMAHA.INC#L2094) `OPL_phase`, [:1079](../../ext/ail214/YAMAHA.INC#L1079) `get_request` |
| The game uses about 25 AIL calls | [frozen SOUND.C:40-62](../../frozen/bin-mom-v131/src/wizards/SOUND.C#L40-L62) |

Porting AIL gives exact 1.31 behaviour at the level of OPL register writes. That covers loops (`IFOR`/`INEXT`), the 1000 ms fade-out in [frozen SOUND.C:481](../../frozen/bin-mom-v131/src/wizards/SOUND.C#L481), percussion keys 82-87, 4-op timbres and relative volume. There is no XMI→MIDI conversion and no soundfont, and it removes FluidSynth on Linux and the SDL3 no-MIDI problem along the way.

What remains external is **one OPL chip emulator** (§5.2).

## 3. What AIL is, in the pieces we need

```
SOUND.C (game)  ──AIL_* calls──▶  AIL API module (AIL.ASM)  ──fn table──▶  driver (.ADV from SNDDRV.LBX)
                                   timer (INT 8, PIT)  ── 120 Hz ──▶ serve_driver
                                                                         │
                                       XMIDI.ASM: sequencer (events, loops, branches, callbacks, volume/tempo ramps, note queue)
                                       YAMAHA.INC: voice allocator + OPL register writer + timbre cache
                                       DMASOUND.ASM: VOC block player (digital drivers)
```

| Piece | Source | Port? |
|---|---|---|
| API module: dispatch, driver registration, timer services | [AIL.ASM](../../ext/ail214/AIL.ASM) (2697 lines) | Thin. Dispatch becomes direct calls. The PIT/INT 8 timer becomes "advance 1/120 s" inside the audio render loop |
| XMIDI sequencer | [XMIDI.ASM](../../ext/ail214/XMIDI.ASM) (2284 lines, `QUANT_RATE equ 120` at [:52](../../ext/ail214/XMIDI.ASM#L52)) | Full, procedure for procedure |
| OPL synth driver (OPL2 / dual-OPL2 / OPL3 variants by define) | [YAMAHA.INC](../../ext/ail214/YAMAHA.INC) (2640 lines) | Full, procedure for procedure; the variants become a runtime mode |
| MT-32 / General MIDI driver | [MT32.INC](../../ext/ail214/MT32.INC) | Later (§7, phase 6). It only emits MIDI bytes |
| Digital (VOC) driver | [DMASOUND.ASM](../../ext/ail214/DMASOUND.ASM) (2770 lines) | Only the VOC block semantics; the DMA/IRQ hardware code has no modern counterpart |
| Global Timbre Library builder | [GLIB.C](../../ext/ail214/GLIB.C) | Reference only; it answers [BRA §10 Q1](BRA-Native-Win32-Audio.md) on the mode byte |

## 4. What we need to learn / figure out

1. **The source is the shipped driver.** The release `.ADV` binaries match `SNDDRV.LBX`. We will port from the *source*, so first prove that the source builds those binaries: assemble SBP2FM, SBFM and SBDIG per [AIL.MAK](../../ext/ail214/AIL.MAK) with TASM 3.1 and compare bytes. This is the same proof that was done for `AIL.OBJ`.
2. **The XMIDI format as AIL reads it:** `FORM XDIR` / `CAT XMID` / `FORM XMID`, the `TIMB` and `RBRN` chunks, `EVNT` with in-event note durations, interval counts, and the AIL controllers (loops 116/117, callback, branch index, channel lock). Ground truth is [XMIDI.ASM:305](../../ext/ail214/XMIDI.ASM#L305) `find_seq` through [:1166](../../ext/ail214/XMIDI.ASM#L1166) `serve_driver`.
3. **The OPL2/OPL3 register model as YAMAHA.INC drives it:** 2-op `BNK` against 4-op `OPL` timbres, register `104h`, dual-OPL2 stereo for SB Pro 1 ([:607](../../ext/ail214/YAMAHA.INC#L607) `stereo_register`), and the Ad Lib Gold `IO_wait`.
4. **Timing.** A 120 Hz service tick drives both the sequencer and the synth. Tempo arithmetic is at [XMIDI.ASM:986-999](../../ext/ail214/XMIDI.ASM#L986-L999). The renderer produces `rate/120` samples per tick, which is fractional at 44100 Hz, so it needs an exact accumulator.
5. **Driver to timbre file to chip.** Which `SNDDRV.LBX` entry the game loads ([SOUND.c:478](../../MoX/src/SOUND.c#L478)), which `FAT.<suffix>` it then opens ([frozen SOUND.C:321](../../frozen/bin-mom-v131/src/wizards/SOUND.C#L321)), and which chip each driver targets (OPL2 → `FAT.AD`, OPL3 → `FAT.OPL`, MT-32 → `FAT.MT`). The suffix comes from the driver descriptor; check it per driver.
6. **The digital path.** AIL 2.x has **one** digital voice. A new effect stops the playing one ([frozen SOUND.C:403-410](../../frozen/bin-mom-v131/src/wizards/SOUND.C#L403-L410)), which answers [BRA §10 Q5](BRA-Native-Win32-Audio.md). We still need the VOC block types, the time-constant to sample-rate conversion, and what `AIL_format_VOC_file` writes (`DEADh` at +4, see [frozen SOUND.C:5](../../frozen/bin-mom-v131/src/wizards/SOUND.C#L5)).
7. **Drivers with no source.** The PC-speaker music driver (entry 0, 8434 bytes) does not match `PCSPKR.ADV` (8377 bytes). Entries 1/3/17/19 are John Ratcliff's DIGPAK digital drivers, which are not in the package. Entries 20/21 are an XMIDI MT-32 init sequence. All of these are low priority; they only matter for the speaker, AdLib-digital and Roland choices.

## 5. What we need to install / obtain

| Item | Have it? | Tier | Note |
|---|---|---|---|
| TASM 3.1 + TLINK | yes: `/c/STU/devel/mom131-source-map/tools/BORLANDC/BIN/` | C | only for the proof in §4.1 |
| EXE2BIN | yes: [ext/ail214/EXE2BIN.EXE](../../ext/ail214/EXE2BIN.EXE) | C | " |
| DOSBox to run them, plus OG 1.31 for the oracle | yes: STU-DOSBox, DOSBox-X | C | |
| OPL register-write capture in DOSBox | stock DOSBox 0.74 has raw-OPL `.dro` capture (Ctrl+Alt+F7). **Not verified here**: the STU-DOSBox tree in STU-Extras holds only modified files | C | for tick-exact comparison we may want STU-DOSBox to log `(PIT tick, port, value)` instead |
| **OPL3 emulator** | no | **A** (ships) | candidates: Nuked OPL3 (LGPL-2.1+, cycle-accurate, used by DOSBox Staging), ymfm (BSD-3). Vet per [Dependency-Vetting.md](../@Devel/Dependency-Vetting.md) before choosing |

Not needed: WildMIDI, FluidSynth, soundfonts, SDL_mixer's MIDI decoders.

## 6. Verification strategy (the oracle)

Comparing audio is fuzzy; comparing register writes is exact. So the test is on **register writes**:

1. Run OG 1.31 in DOSBox with the SB Pro 2 driver, start a known track (and the fade), and capture every OPL port write.
2. Run the C port on the same `MUSIC.LBX` entry with `FAT.OPL`, and log `(tick, register, value)`.
3. Diff the two. Once the streams match, any audible difference can only come from the chip emulator, which is a separate, swappable piece.

The port's register log is deterministic, so it gives CI goldens for an offline render tool and for DeMoM (run all `DeMoM_` tests together, as usual).

## 7. Phases (tracer bullets)

**Phase 0 — Prove and learn (no ReMoM code).**
Assemble SBP2FM/SBFM/SBDIG from source and compare bytes with `SNDDRV.LBX` (§4.1). Write `doc/@Devel/AIL-Internals.md`: the driver model, XMIDI events, voice allocation, timing, the GTL/BNK/OPL timbre layouts. Capture oracle register logs for about three tracks plus a fade.
*Exit:* source proven to be the shipped drivers, and oracle logs on disk.

*Progress (2026-11-29):*
- **Source proven.** [tools/ail_build_drivers.py](../../tools/ail_build_drivers.py) assembles all 14 `AIL.MAK` drivers with TASM 3.1 / TLINK 5.1 (Borland C++ 3.1) in DOSBox-X. Every one is byte-identical to its release `.ADV`, with no errors or warnings apart from TLINK's expected "No stack". The rebuilt binaries equal `SNDDRV.LBX` entries 2, 4-16 and 18, which are all 15 of the Miles entries. TANDY and PCSPKR are not in `SNDDRV.LBX`, and entry 0 (the speaker driver MoM ships) is a different build.
- **OPL emulator vendored.** [ext/Nuked-OPL3-fast/](../../ext/Nuked-OPL3-fast/) is pinned at `v1.8-fast.3`, with its vetting record in `VETTING.md`. It compiles with MSVC `/W4` with no warnings.
- **Oracle captured.** [tests/ail_oracle/](../../tests/ail_oracle/) holds OG 1.31's OPL3 register writes for the intro and the main-menu music (SB Pro 2), taken with [tools/ail_capture_opl_oracle.py](../../tools/ail_capture_opl_oracle.py) in DOSBox-X and decoded by [tools/dro_dump.py](../../tools/dro_dump.py). The write sequence repeats exactly from run to run. Still to capture: a fade, and a track change inside WIZARDS.EXE.
- **Internals written.** [doc/@Devel/AIL-Internals.md](../@Devel/AIL-Internals.md) covers the sequencer and the OPL driver, read in full. It records that YAMAHA.INC has no per-tick synth work, so register writes follow from events alone. It also answers BRA open question 1: the timbre's first byte is a transpose. DMASOUND.ASM (digital) is not read yet; that is Phase 4.

**Phase 0 is done**, apart from the fade capture. That one needs scripted input to leave the main menu.

**Phase 1 — Offline renderer.** `tools/ail_render`: `MUSIC.LBX` entry + `FAT.OPL` → register log + WAV. Port XMIDI.ASM + YAMAHA.INC (OPL3 mode first). Link the vetted OPL emulator.
*Exit:* register logs match the oracle for the Phase 0 tracks, and the WAV sounds like 1.31.

*Progress (2026-11-29): **Phase 1 done.***
- **The port.** [ail/](../../ail/) holds the C port of XMIDI.ASM ([ail/src/XMIDI.c](../../ail/src/XMIDI.c)) and of YAMAHA.INC's YMF262 and mono-YM3812 paths ([ail/src/YAMAHA.c](../../ail/src/YAMAHA.c)), one function per procedure. It is in CMake and `Makefile.am`.
- **The renderer.** [tools/ail_render.c](../../tools/ail_render.c) drives the port the way `Sound_Play` does (2000-byte timbre cache, the TIMB request loop, sequence 0) and writes a register log and a WAV.
- **Exact match against OG 1.31.** `ctest -L ail` passes: the intro (`MUSIC.LBX` 112) from its first note and from 3.68 s on, and the main menu (104), match every OPL3 register write DOSBox-X recorded from OG 1.31. That is 799 + 3619 + 4223 writes, plus the chip state where each capture began. [tests/ail_oracle/README.md](../../tests/ail_oracle/README.md) has the details.
- **Not ported yet:** the dual-OPL2 STEREO_3812 builds (SBPRO1, PAS), PASOPL, ADLIBG, MT-32 and detect_device.
- **Where AIL's behaviour is undefined, the port does not guess:** the queue-slot-31 rescan, `alt_voice` read with a slot index, and a bad sequence handle. Each of these reports through the diagnostic callback. None fired on these tracks.
- **Not yet listened to:** the WAVs (Nuked-OPL3, 49716 Hz). The register match makes them the 1.31 music on an OPL3, but nobody has heard them.

**Phase 2 — A PCM stream on each backend.** One pull-callback platform API (`Platform_Audio_Open_Stream(rate, callback)` or similar) replaces how music is played today. SDL2 uses `Mix_HookMusic`, SDL3 an `SDL_AudioStream`, Win32 `waveOut` (lifting `NO_SOUND_LIBRARY` on the default MSVC presets), and windowless writes a null or WAV sink. The 120 Hz tick runs inside the callback.
*Exit:* a hard-wired track plays on all three backends.

*Progress (2026-11-29): **Phase 2 done**, apart from listening.*
- **The engine.** [ail/src/AIL_Synth.c](../../ail/src/AIL_Synth.c) holds the driver and the OPL3 chip, and renders PCM. It serves the driver every exact 1/120 s of samples, so the music's timing is tied to the samples. `ail_render` now runs on it, and `ctest -L ail` still passes, so the engine the game will use is the one matched against 1.31.
- **The stream.** [Platform.h](../../platform/include/Platform.h) `Platform_Audio_Stream_Open/_Close/_Lock/_Unlock`: stereo S16, pulled from a callback on the audio thread. Each backend's lock is a mutex of the stream's own, the modern "pushf / cli".
  - **SDL2:** [sdl2_Audio_Stream.c](../../platform/sdl2/sdl2_Audio_Stream.c) uses SDL2_mixer's music hook when the mixer has the device, or its own SDL device otherwise.
  - **SDL3:** [sdl3_Audio_Stream.c](../../platform/sdl3/sdl3_Audio_Stream.c) uses SDL3's own `SDL_AudioStream`, with no SDL3_mixer, so it is in the nosound presets too.
  - **Win32:** [win_Audio.c](../../platform/win32/win_Audio.c) uses `waveOut`, 4 x 1024 frames, with a refill thread.
  - **Windowless:** returns -1.
- **The check.** [tools/ail_play.c](../../tools/ail_play.c) plays a track live. It checks that the callback delivered non-silent audio and that the services match the frames, and it reports how fast the device actually consumed. Results on this machine (`MUSIC.LBX` 104, 6 s):

  | Backend (preset) | Device consumed | Services / expected |
  |---|---|---|
  | Win32 (`MSVC-win32-debug`) | 44330 frames/s (100.5%) | 792 / 791.3 |
  | SDL3 (`MSVC-sdl3-nosound-debug`) | 42593 frames/s (96.6%) | 700 / 699.4 |
  | SDL2 (`MSVC-debug`), DirectSound | 38162 frames/s (86.5%) | 627 / 626.9 |

  **The SDL2 shortfall is this machine's SDL2, not ReMoM.** A minimal SDL2 program with a callback that only counts frames pulls 33992 frames/s at "44100 Hz" on DirectSound, and SDL2's WASAPI fails to open ("A device attached to the system is not functioning"). SDL3 and `waveOut` on the same output run at speed. The game's current SDL2 music (SDL2_mixer) uses the same SDL2 device, so it likely plays slow here too. That needs checking.
- **Not covered yet:**
  - The SDL2 music-hook path. `ail_play` has no SDL2_mixer open, so it took SDL2's own-device path; the hook path is exercised once the game opens the mixer (Phase 3).
  - Listening on any backend.
  - Linux and macOS builds of the new stream files: `Makefile.am` lists them, but they were not compiled there.

**Phase 3 — The AIL API in C, wired to the game.** Implement the about 25 `AIL_*` calls the game uses. `AIL_register_driver` receives the loaded `SNDDRV.LBX` image and recognizes it (by descriptor or hash) to select OPL2, dual-OPL2 or OPL3 mode, or to reject it. [SOUND.c](../../MoX/src/SOUND.c) then calls `AIL_*` the way the asm does, which can restore fidelity in `Audio_Init`, `Play_Sound` and the volume/fade/stop stubs (REBUG where the reconstruction differs). Honour the driver chosen in the game's sound configuration, as 1.31 did.
*Exit:* in-game music, track changes and fades match 1.31, with a DeMoM register-log test.

*Progress (2026-11-29): **the music path is wired; the exit test is not written yet.***

**Decisions** (the maintainer's):
- A missing or all-zero `CONFIG.MOM` is taken as INSTALL's Sound Blaster Pro 2 choice ([src/ReMoM_Init.c](../../src/ReMoM_Init.c), marked CLAUDE).
- VOC effects stay on the platform's old player until Phase 4: a `/* HACK */` in the `Play_Sound` glue. So SDL2 has effects and Win32 and SDL3 have none yet.

**The API module.** [MoX/src/AIL.c](../../MoX/src/AIL.c) turns the old empty stubs into the AIL 2.14 services the game uses, on the port and the stream.
- `AIL_register_driver` reads the loaded `SNDDRV.LBX` image's DDT through its own `describe_driver`; all 15 Miles drivers parse. The DDT picks the synth:
  - `OPL` → YMF262;
  - `AD` → YM3812;
  - MT-32 → OPL3 with `FAT.OPL`, with a warning;
  - the DIGPAK digital drivers → DSP.
- Every driver call is made under the stream lock.

**Game side, checked against the 1.31 asm** (`WIZARDS.asm` seg038 and `Init_Drivers`), with every changed line marked:
- `Init_Drivers` calls `Audio_Init` again on both branches (REBUG).
- `Audio_Init`, all REBUG unless noted:
  - the driver-count order (the speaker test first);
  - the digital driver-type check reads the digital descriptor;
  - digital detect error codes 7 and 8 un-swapped;
  - the timbre cache is sized from the cache size, and skipped when 0;
  - the Roland and General MIDI init sequences, each waiting inside its own block;
  - the BLASTER switch on `type - 1`;
  - `BLASTER__board_ID` stays a HACK that reports the configured card;
  - a NULL music or digital descriptor is never dereferenced (CLAUDE: the asm reads `0:2` / `0:4`).
- `load_global_timbre`: reads the 6-byte packed index record, and uses the static `timb_ptr` instead of a leaking `malloc` (REBUG).
- `Play_Sound`: General MIDI starts its sequence, and the digital-only path marks the sound header rather than the VOC data (REBUG).
- `Stop_Music`, `Stop_All_Sounds` (the 1000 ms fade), `Audio_Uninit` (`||`, not `&&`) and `Set_` / `Get_Music_Volume` do what the asm does (REBUG).
- `Play_Sound` is the one-argument function of the asm (the `Play_Sound__MSDOS` body; the glue and its size parameter are gone, 2026-12-02). A missing timbre file means no music, logged once, instead of the asm's "Timbre not found" exit; Audio_Init keeps that exit for the Roland timbre file.

**Checked:**
- **Builds:** `MSVC-debug`, `MSVC-win32-debug` and `MSVC-sdl3-nosound-debug` build in full, with no warnings.
- **Tests:** `ctest -R DeMoM_` passes 41 of 41. DeMoM now runs `Audio_Init` and finds no stream and no root `FAT.OPL`. `ctest -L ail` passes 6 of 6.
- **The real game, SDL2:** ReMoM captured with `--capture`, 20 s of the intro. The capture's envelope correlates 1.000, at zero lag, with `ail_render` of `MUSIC.LBX` 112, so the game plays the port's output.
- **Win32 and SDL3:** the log shows the stream open and the driver started. Their output is not captured, because only the SDL backends feed the capture tap.

**Open:**
- The exit test: a DeMoM register log of track changes and a fade, against an oracle capture of 1.31 doing the same. It needs DeMoM to tick the driver without a stream, and the fade capture still to be made.
- **Volume.** The port's output is full scale, and `opt_music_volume` (SDL2 only, 64) no longer applies. SDL2_mixer's effects mix on top, and the capture peaked at 32472, close to clipping.
- **Dev assets.** `assets/__FAT/` keeps the timbre files out of the data root, so dev runs and DeMoM have no music unless `FAT.OPL` is copied next to the LBX files. [PLAYING.md](../../PLAYING.md) now tells players to copy the `FAT.*` files.
- A Roland or General MIDI `CONFIG.MOM` under windowless DeMoM would wait for ever on its init sequence, because no stream means no ticks.
- Not listened to.

**Phase 4 — Digital effects through AIL semantics.** `AIL_format_VOC_file` / `AIL_play_VOC_file` / start / stop: one voice, VOC blocks per DMASOUND.ASM, mixed into the same stream. This retires `Convert_VOC_To_WAV`.
*Exit:* effects interrupt each other as in 1.31.

*Progress (2026-11-30): **Phase 3's track change matches 1.31, and Phase 4 is done**, apart from listening and an oracle for the digital output.*

**Phase 3, the track change.** `AIL_Oracle_IntroToMainMenu` ([tests/ail_oracle/README.md](../../tests/ail_oracle/README.md)) renders the intro, then MAGIC.EXE's change to the main menu after service 8070: `Music_Release_Sequence`, then `Sound_Play(104)`. It matches every one of the 30866 OPL3 writes OG 1.31 made over 4 minutes. That covers the stop, the release, the second track's timbre installs into the warm 2000-byte LRU cache, and the menu music on the driver state the intro left behind. What is still not covered by an oracle is a fade that is heard: in `Play_Background_Music` the 1000 ms fade is cut short at once by the next track's `Stop_Music`.

**Dev assets.** `copy_assets` stages `assets/__FAT/FAT.*` next to the LBX files. The game finds the timbre file through the data-folder search (`STU_GRAF_Open_Asset`), as it finds the LBX files, rather than relative to the working directory. That fixes `REMOM_DATA_DIR` and GOG installs too; a ReMoM run from another folder was checked.

**Phase 4, the digital driver.** [ail/src/DMASOUND.c](../../ail/src/DMASOUND.c) ports DMASOUND.ASM's .VOC player: `play_VOC_file`, `start_d_pb` / `stop_d_pb` / `pause_d_pb` / `cont_d_pb`, `get_VOC_status`, the block walk (`process_block`, `next_block`, `set_xblk`, `marker_num`) and `format_VOC_file`.
- **What replaces the hardware:** the DSP/DMA/IRQ hardware becomes a sample pump, and the end-of-block interrupt runs `next_block` + `process_block` when a block's data runs out.
- **What the game's sounds use:** a survey of every LBX found 154 VOCs, all type-1 8-bit PCM blocks at 5525-11111 Hz. ADPCM packing is not ported; it is reported and ends playback.
- **Build differences:**
  - `format_VOC_file` does nothing except in the Ad Lib Gold build (`NEEDS_FORMAT`), as in AIL.
  - The volume is `set_volume`'s `pan_graph × main_volume` as a linear gain, with SB Pro's default 110 and pan 64.
- **In the game:** `MoX/src/AIL.c` gives DSP drivers this player and mixes it into the stream after the music. `Play_Sound` sends VOCs down the faithful path, so the Phase 3 HACK bridge to the platform's own VOC player is gone. Win32 and SDL3 now have effects too.

**Checked:**
- **Effects in the game.** A 60 s SDL2 `--capture` of the intro, minus `ail_render` of its music, is exactly zero for the first 16 s. After that the residual is `SOUNDFX.LBX` 115, linearly resampled from 11111 Hz with the SB Pro gain: a fitted scale of 0.86609 against 0.86614 expected, and at most 2 LSB of error over 178000 frames.
- **Tests:** `ctest -R "DeMoM_|AIL_"` passes 49 of 49.
- **Win32 and SDL3:** both build, and both start the digital driver next to OPL3.

**Open:**
- No oracle for the digital output (DOSBox captures OPL writes, not the DSP's samples). The "interrupt each other" exit rests on `play_VOC_file`'s stop, which is ported as written; it is not checked against 1.31.
- Not listened to.

**Phase 5 — Retire the old path.** Remove (or keep as an option, see §8) the XMI→MIDI converter, SDL_mixer MIDI, and the Linux soundfont search in `platform/sdl2/sdl2_Audio.c`.

*Progress (2026-11-30): **Phase 5 done**, apart from listening.*

- **The converters moved to STU** as two self-contained modules, C99 and the C library only, for anyone who wants the game's music as `.mid` or its effects as `.wav`:
  - [STU/src/STU_XMI_To_MID.c](../../STU/src/STU_XMI_To_MID.c): 1oom's XMIDI conversion, with every read bounds-checked and the header found by walking the IFF chunks.
  - [STU/src/STU_VOC_To_WAV.c](../../STU/src/STU_VOC_To_WAV.c): reads block types 0-7 and sizes its output from the data. The old ring of five 128 KB buffers is gone.
    It also absorbed `STU/src/STU_SND.c`, which is deleted. From there it took the header check of `Parse_VOC_LBX_Entry`, which is now `STU_VOC_Info`, and the 16-bit stereo output of `FUU_Convert_VOC_To_WAV`, which is now `STU_WAV_FORMAT_S16_STEREO`. That output now removes the 8-bit bias and gives the VOC's own rate.
  - Unit tests: [STU/tests/test_STU_XMI_To_MID.cpp](../../STU/tests/test_STU_XMI_To_MID.cpp) and [STU/tests/test_STU_VOC_To_WAV.cpp](../../STU/tests/test_STU_VOC_To_WAV.cpp).
  - Checked against the old code on all 274 music and sound entries in the game's LBX files: the output is the same, apart from the RIFF pad byte the new code adds to an odd-length WAV.
- **Removed from SDL2:** the MIDI music player, the VOC effect player, the FluidSynth log filter, the Linux soundfont search and `Platform_Audio_Play_Sound` (from every backend). [platform/sdl2/sdl2_Audio.c](../../platform/sdl2/sdl2_Audio.c) only opens SDL2_mixer's device, for the stream's music hook and the `--capture` post-mix tap.
- **SDL3 no longer uses SDL3_mixer.** `sdl3_Audio.c` never compiled against the released SDL3_mixer 3.x. The stream plays on SDL3's own audio, so the SDL3 build no longer looks for SDL3_mixer (CMake and `configure.ac`).
- **Volume:** ReMoM.ini `[Audio] volume`, 0-100, default 60. It is applied in `AIL_Stream` ([MoX/src/AIL.c](../../MoX/src/AIL.c)). Music and effects are each scaled before they are summed, so the sum doesn't clip before the volume is applied. An SDL2 `--capture` of the intro matches `ail_render` × 39321/65536 on every sample of the music-only first 15 s.
- **Docs:** BUILDING.md (SDL3, the nosound presets, Win32), PLAYING.md (*Sound*, troubleshooting) and README.md (settings table).

**Open:**
- SDL2_mixer remains only as the device opener and the capture tap. Dropping it would mean moving the capture tap into the stream callback and changing the release workflows, which bundle SDL2_mixer and its FluidSynth dependencies.
- The SDL3 presets keep their `nosound` names, although sound now plays in them.

**Phase 6 — Optional.** The MT-32/GM driver (MT32.INC → OS MIDI out, or Munt with user-supplied ROMs), the OPL2 (`FAT.AD`) and SB Pro 1 modes for listening comparisons, and the PC speaker.

Phase 6 progress (2026-11-30), the MT-32:
- `ail/src/MT32.c` ports MT32.INC (MT32MPU: MPU-401). `XMIDI.c` calls the synth's procedures through dispatchers named after XMIDI.ASM's calls (`send_MIDI_message`, `reset_synth`, `init_synth`), and its `IFDEF send_MIDI_sysex` / `sysex_wait` / `write_display` blocks run for the MT-32. The MIDI bytes leave through `send_byte_fn`; `sysex_wait` is not waited (Munt takes a message at once).
- Munt's libmt32emu 2.8.6 is vendored in `ext/munt-mt32emu/` (LGPL-2.1+, record in its VETTING.md; the maintainer decided to use it on 2026-12-01). `AIL_Synth` feeds it the bytes and renders it at the stream's rate.
- `[Audio] sound_card = mt32`: Roland music (card 49, 330h) with SB Pro 2 effects. `AIL.c` looks for `MT32_CONTROL.ROM` and `MT32_PCM.ROM` (user-data folder, then game data) and checks them with Munt. Without usable ROMs, `ReMoM_Init.c` gives the music to the SB Pro 2 before the game picks its driver: the Roland start-up sequence asks for timbres `FAT.OPL` lacks, and the game stopped on `SND_Timbre_Missing` (this also covers a Roland `CONFIG.MOM` under `config_mom`).
- Before the sound setup, `src/MT32_ROM_Download.c` asks the player (a native yes/no box) whether to download the v1.07 ROMs from archive.org, checks their pinned SHA-256 and saves them in the user-data folder; on failure, or with neither curl nor wget, it shows the links and the folder. `Platform_Download_File` (`platform/download/`): WinHTTP on Windows, the curl / wget programs elsewhere. Later: the replicated INSTALL screen and the launcher take over the question.
- Verified: `test_MT32` (6 tests: DT1 messages and checksums, program change, sysex controllers, timbre install); `ail_render --mt32`; in the game, offscreen with the ROMs (Munt opens, the Roland start-up completes, the intro music plays); windowed, Yes downloads both files with the pinned hashes and starts the MT-32, No falls back to the OPL3. The failure box (links, folder, reason) on Windows. On Linux (WSL): the `clang-nosound-debug` and autotools builds, 79 tests, and `Platform_Download_File` with curl, with wget only, and with neither. Against OG 1.31: `tests/ail_oracle/oracle_startup_intro_mt32.mid`, all 588 MIDI messages byte for byte (277 sysex, 57 note-ons), timing within 2.7 ms from the first note (`tools/ail_midi_compare.py`; README there). macOS is built by the community: same POSIX code as Linux.

Phase 6 progress (2026-12-01), the rest:
- **Stereo OPL2** (`XMIDI_SYNTH_YM3812_STEREO`): YAMAHA.INC's STEREO_3812 build (SBP1FM, PASFM). `stereo_register` writes the operator levels (40h) per chip from `pan_graph` and the MIDI pan; every other register goes to both. `AIL_Synth` runs two Nuked chips, left and right. `sound_card = sbpro`; `ail_render --opl2-stereo`.
- **The PC speaker** (`XMIDI_SYNTH_SPEAKER`, `ail/src/SPKR.c`): SPKR.INC's IBMPC build. 1.31's driver (SNDDRV.LBX entry 0) is that build with `EMULATE_MOD` on (it has `serve_synth` and the call to it; the release PCSPKR.ADV has neither) and without `IntToAsc`, so the port has `EMULATE_MOD` on. Timer 2 and port 61h go to `speaker_fn`; `AIL_Synth` plays the square wave. 1.31 itself loads no music driver for the speaker (`SOUND.c`: only `AIL_mdi_driver > SND_Speaker`), so in the game `sound_card = speaker` is sound effects only, as it was; `ail_render --speaker` plays the music on it.
- **General MIDI**: the game's GM choice loads SNDDRV.LBX entry 18, which is MT32MPU.ADV again; SOUND.c only skips the timbres and plays entry 21. `AIL_Set_General_MIDI` (from `ReMoM_Init`) sends that driver's MIDI, as whole messages, to `Platform_MIDI_Out_*`: winmm's MIDI mapper on Windows (the Microsoft GS Wavetable Synth). Linux and macOS have no synth every system has, so there `sound_card = gm` falls back to the SB Pro 2. `sound_card = adlib` (mono OPL2) is there too.
- **SDL2_mixer is gone.** SDL2's stream opens its own device; `--capture` gets its audio from a tap on the stream (`Platform_Audio_Stream_Set_Tap`), on SDL2 and SDL3 alike. `DISABLE_AUDIO` / `--disable-audio` now means no audio at all (`REMOM_DISABLE_AUDIO`: no device opened). The SDL3 presets are `MSVC-sdl3-debug`, `MSVC-sdl3-release` and `clang-sdl3-debug` (they were `*-sdl3-nosound-*`). The release workflows no longer fetch or install SDL2_mixer, and fail if the `.deb` comes to depend on it.
- **Not done: a 1.31 reference for a heard fade and for the sound effects.** Every fade 1.31 lets you hear is inside a game (the 1000 ms ramp in `Stop_All_Sounds` with no new track after it). The way: record one short session in STU-DOSBox (its Lua input recording and deterministic replay, `STU-Extras/STU-DOSBox/HOWTO-Record_Lua.md`) that loads a save and does something that fades the music out, replay it with DOSBox's OPL (and WAV) capture, and replay the same input in ReMoM with the Automation Driver; compare with `ail_oracle_compare.py`, and the effects by cross-correlation (DOSBox records the mixed output, not the DSP's samples).

## 8. Decisions for the maintainer

1. **Port style.** Recommended: a hand port, procedure for procedure, in C, keeping AIL's procedure names and `; ` asm comments so that register-log diffs map back to source lines. The alternative is a small 8086 interpreter that runs the real `.ADV` bytes and traps `OUT`. It is exact by construction, but it puts an emulator in the shipping binary and gives no readable code. It is better kept, if at all, as an offline oracle.
2. **How the hard fidelity rule applies.** AIL is not SimTex code, but it is in the 1.31 binary (`AIL.OBJ`) and on its disks (the drivers). Recommended: treat the port as faithful to the AIL source (no deleting, `/* CLAUDE */` marks on deviations), the same as game code.
3. **Where it lives.** Name it by function, not by consumer. A new `ail/` library (CMake + `Makefile.am`) beside `MoX/`.
4. **OPL emulator:** decided 2026-11-29: Nuked-OPL3-fast, vetted ([ext/Nuked-OPL3-fast/VETTING.md](../../ext/Nuked-OPL3-fast/VETTING.md)). The licence question is settled: ReMoM is GPLv3 (`LICENSE.md`, 2026-10-25), and LGPL-2.1-or-later code fits it. The same holds for Munt (Phase 6).
5. **The WildMIDI PRD/BRA.** Done 2026-11-30: [PRD-Native-Win32-Audio.md](PRD-Native-Win32-Audio.md) and [BRA-Native-Win32-Audio.md](BRA-Native-Win32-Audio.md) are marked superseded by this plan. Their Phase 1 (one shared VOC/XMI converter) became `STU_VOC_To_WAV` and `STU_XMI_To_MID` in Phase 5.
6. **The default chip when no game config is present:** OPL3 with `FAT.OPL` (SB Pro 2 / SB16 owners in 1994) or OPL2 with `FAT.AD` (plain Sound Blaster). This answers [BRA §10 Q2](BRA-Native-Win32-Audio.md) by configuration rather than by guess.
