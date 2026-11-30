# AIL port oracle: OG 1.31 OPL register writes

These are captures of what official Master of Magic 1.31 wrote to the OPL3, used as the reference the C port of AIL 2.14 must reproduce ([PLAN-AIL-Port.md](../../doc/@AI_Plans/PLAN-AIL-Port.md) §6).

| File | What | Writes | Key-ons | Span | SHA256 |
|---|---|---|---|---|---|
| `oracle_intro_sbpro2.dro` | `MAGIC.EXE`, intro music, from the first note | 3792 | 221 | 35.1 s | `e0244b94f6f8eddc40f15edcc31d5be631c598b64ae847fa099da8e29b36281f` |
| `oracle_mainmenu_sbpro2.dro` | `MAGIC.EXE JENNY` (skips the intro), main-menu music | 4393 | 296 | 40.6 s | `36cf735ec6c38605ba5f28841d5cac1e1caf1fd0d4d4dc7a25e85fe5cde84842` |

Decode with `python3 tools/dro_dump.py FILE.dro` (one `<ms> <register> <value>` per line) or `--summary`.

## How they were made (2026-11-29)

- **Game:** a scratch copy of `J:\STU_WD\MoM131CP_v131` (MAGIC.EXE md5 `aabf5c93…`, WIZARDS.EXE `4123a5e1…`). Two files were changed:
  - `CONFIG.MOM` = `20 02 20 00 07 00 20 02 20 00 07 00 01 00 00 00 00 00 00 00`: music and digital driver 32 (Sound Blaster Pro 2), port 220h, IRQ 7, DMA 1. The game maps this to SNDDRV.LBX entries 8 (SBP2FM.ADV) and 9, and to `FAT.OPL`.
  - `MAGIC.SET`: the first three words (Sound Effects, Background Music, Event Music) were set to 1. The shipped copy has them at 0, which plays nothing.
- **Emulator:** DOSBox-X 2026.10.01 (`b6abbd5`, SDL2 64-bit), with `sbtype=sbpro2 oplmode=opl3 oplemu=nuked cycles=max`. `oracle_dosbox_x.conf` is the exact config; its paths point at the scratch folders used.
- **Capture:** `python3 tools/ail_capture_opl_oracle.py`, using DOSBox-X's "Record FM (OPL) output" (DBRAWOPL 2.0). DOSBox-X opens the file at the first note, and its first writes, all at 0 ms, are its dump of the chip's current registers, not writes the driver made in that order.

## What is and isn't stable

- **The register/value sequence is deterministic.** Two intro captures agreed write for write: the 3667 writes of the shorter run are an exact prefix of the longer run's 3792.
- **The millisecond timings are not.** `cycles=max` lets emulation speed vary. Compare sequences, and treat time only as ordering.
