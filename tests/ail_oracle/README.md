# AIL port oracle: OG 1.31 OPL register writes

These are captures of what official Master of Magic 1.31 wrote to the OPL3, used as the reference the C port of AIL 2.14 must reproduce ([PLAN-AIL-Port.md](../../doc/@AI_Plans/PLAN-AIL-Port.md) §6).

| File | What | Writes | Key-ons | Span | SHA256 |
|---|---|---|---|---|---|
| `oracle_intro_start_sbpro2.dro` | `MAGIC.EXE`, intro music, from its first note (capture armed at once) | 953 | 57 | 18.1 s | `2729b3dac1e0bcbb0a7b2fa72cd0f3b866ee3463c83639e5912458c07a002b32` |
| `oracle_intro_sbpro2.dro` | `MAGIC.EXE`, intro music, from 3.68 s in (armed 1 s after the window opened) | 3792 | 221 | 35.1 s | `e0244b94f6f8eddc40f15edcc31d5be631c598b64ae847fa099da8e29b36281f` |
| `oracle_mainmenu_sbpro2.dro` | `MAGIC.EXE JENNY` (skips the intro), main-menu music | 4393 | 296 | 40.6 s | `36cf735ec6c38605ba5f28841d5cac1e1caf1fd0d4d4dc7a25e85fe5cde84842` |
| `oracle_intro_to_mainmenu_sbpro2.dro` | `MAGIC.EXE` left alone: the intro, then the track change to the main menu (`Music_Release_Sequence`, `Sound_Play(104)`) at 67.2 s, then the menu music on the same driver | 31020 | 2034 | 238.6 s | `a4958917a94e7baaf31b5f163b883a6e4982dfa12942ab9aafebe2355cba87e2` |

Decode with `python3 tools/dro_dump.py FILE.dro` (one `<ms> <register> <value>` per line) or `--summary`.

## How they were made (2026-11-29)

- **Game:** a scratch copy of `J:\STU_WD\MoM131CP_v131` (MAGIC.EXE md5 `aabf5c93…`, WIZARDS.EXE `4123a5e1…`). Two files were changed:
  - `CONFIG.MOM` = `20 02 20 00 07 00 20 02 20 00 07 00 01 00 00 00 00 00 00 00`: music and digital driver 32 (Sound Blaster Pro 2), port 220h, IRQ 7, DMA 1. The game maps this to SNDDRV.LBX entries 8 (SBP2FM.ADV) and 9, and to `FAT.OPL`.
  - `MAGIC.SET`: the first three words (Sound Effects, Background Music, Event Music) were set to 1. The shipped copy has them at 0, which plays nothing.
- **Emulator:** DOSBox-X 2026.10.01 (`b6abbd5`, SDL2 64-bit), with `sbtype=sbpro2 oplmode=opl3 oplemu=nuked cycles=max`. `oracle_dosbox_x.conf` is the exact config; its paths point at the scratch folders used.
- **Capture:** `python3 tools/ail_capture_opl_oracle.py`, using DOSBox-X's "Record FM (OPL) output" (DBRAWOPL 2.0). See the next section for where a capture starts and what it records.

## Where a capture starts, and what it leaves out

- **DOSBox-X opens the file at the first key-on after the capture is armed**, which is not necessarily the song's first note. With `cycles=max` the game reaches its first note within a second, so a 1 s `--arm-delay` started the intro capture 3.68 s into the song (port tick 442). `--arm-delay 0` catches the first note (tick 1).
- **The 0 ms block is DOSBox's dump of the chip**, not the driver's writes:
  - it has only real registers, so not the operator gaps 06h-07h / 0Eh-0Fh that `reset_synth` also writes;
  - B0-B8 are written with the key-on bit cleared;
  - its last write is the key-on that started the capture.
- **Writes that don't change a register are not recorded**, and neither are the timer registers. This is what the captures show, for example the port's `1ED 00` and `1EA 00` to registers already at 00 are absent. DOSBox's source (`adlib.cpp`) was not read, because the STU-DOSBox tree holds only modified files.

`tools/ail_oracle_compare.py` accounts for all three. It filters the port log to the writes that change a register, searches for the oracle's anchor, compares the snapshot on real registers with key-on masked, then compares the whole sequence.

## Results (2026-11-29)

`ctest -L ail` (`AIL_Oracle_*`) renders each track with `ail_render` and compares:

| Test | Alignment | Snapshot | Sequence |
|---|---|---|---|
| `AIL_Oracle_IntroStart` | port tick 1 | 154 registers agree | all 799 writes match |
| `AIL_Oracle_Intro` | port tick 442 | 173 registers agree | all 3619 writes match |
| `AIL_Oracle_MainMenu` | port tick 271 | 170 registers agree | all 4223 writes match |
| `AIL_Oracle_IntroToMainMenu` | port tick 1, change after service 8070 | 154 registers agree | all 30866 writes match |

`AIL_Oracle_IntroToMainMenu` is the track change: the intro's notes flushed by `stop_seq`, the menu track registered on the same state table, its timbres requested and installed into the 2000-byte cache that the intro's timbres already fill (LRU eviction), and the menu music played on the voice rovers and 104h the intro left behind. The change tick is not in the capture (DOSBox records milliseconds, not services), so it was found by trying 8066-8076: 8068-8074 match, since no register writes fall between them, and 8066-8067 and 8075-8076 do not.

## What is and isn't stable

- **The register/value sequence is deterministic.** Two intro captures agreed write for write: the 3667 writes of the shorter run are an exact prefix of the longer run's 3792.
- **The millisecond timings are not.** `cycles=max` lets emulation speed vary. Compare sequences, and treat time only as ordering.

## The Roland MT-32: OG 1.31's MIDI output (2026-11-30)

`oracle_startup_intro_mt32.mid` (14646 bytes, SHA256 `7f309d9df921c2419bb4decb688d9ab8599095914791bed54083c2153fb71c96`) is every MIDI byte `MAGIC.EXE` sent through the MPU-401 for its first 40 s with the Roland MT-32 driver: the driver's reset and set-up, the Roland start-up sequence (`SNDDRV.LBX` entry 20), the timbre uploads from `FAT.MT`, and the first 13 s of the intro music. 588 messages, 277 of them system exclusive, 57 note-ons.

- **Game:** the same 1.31 copy, with `CONFIG.MOM` = `30 03 31 00 02 00 20 02 20 00 07 00 01 00 00 00 00 00 00 00` (music driver 49, Roland, at 330h; digital driver 32, Sound Blaster Pro 2) and the same `MAGIC.SET` change.
- **Capture:** `python3 tools/ail_capture_opl_oracle.py --midi ROMDIR --arm-delay 0 --seconds 40`, DOSBox-X's "Record MIDI output" (a Standard MIDI File). DOSBox-X did not find the ROMs in `romdir` and played through its default MIDI device, which does not change what it records: the bytes the game sent.
- **Port:** ReMoM with `[Audio] sound_card = mt32`, the ROMs in the user-data folder, `REMOM_MIDI_LOG=FILE`, `--offscreen` for 40 s.
- **Result:** `python3 tools/ail_midi_compare.py --oracle oracle_startup_intro_mt32.mid --port FILE --align-note`: all 588 messages match byte for byte; timed from the first note-on, the largest difference is 2.7 ms. The time from start-up to the first note differs (11.5 s here) because it is the game loading and the logos, not the driver.

Not a ctest: the port's side needs the MT-32 ROMs, which are not in the repository.
