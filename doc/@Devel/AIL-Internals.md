# AIL 2.14 internals: what Master of Magic's music driver actually does

Reference for porting the Audio Interface Library to C ([PLAN-AIL-Port.md](../@AI_Plans/PLAN-AIL-Port.md)). Read from the source in `ext/ail214/` (gitignored; it is in the main checkout). Every `.ADV` built from that source is byte-identical to the release and to `SNDDRV.LBX` ([tools/ail_build_drivers.py](../../tools/ail_build_drivers.py)), so the source is the code 1.31 ran. Line numbers below are in [XMIDI.ASM](../../ext/ail214/XMIDI.ASM) and [YAMAHA.INC](../../ext/ail214/YAMAHA.INC).

## 1. Shape

- **API module** (`AIL.ASM`, linked into WIZARDS.EXE and MAGIC.EXE as `AIL.OBJ`): loads drivers, dispatches calls through each driver's function table, and runs the timer (INT 8) that calls the driver's `serve_driver` at the rate the driver asks for.
- **XMIDI driver** (`.ADV`, `XMIDI.ASM` + one synth include): the sequencer, plus the synth layer behind the single entry point `send_MIDI_message(status, d1, d2)`. The sequencer never touches hardware itself.
- **Synth include for OPL cards** (`YAMAHA.INC`): MIDI → OPL voice emulation. Assembled as `YM3812` (OPL2: SBSTD, ADLIBSTD, PAS, SBPRO1) or `YMF262` (OPL3: SBPRO2, PASOPL, ADLIBG). `STEREO` = PAS, SBPRO1 (dual OPL2) and the OPL3 builds.
- **Timing:** `service_rate dw QUANT_RATE` = **120 calls per second** ([YAMAHA.INC:134](../../ext/ail214/YAMAHA.INC#L134), [XMIDI.ASM:52](../../ext/ail214/XMIDI.ASM#L52)).
- **YAMAHA.INC defines no `serve_synth`** (`OSI_ALE equ FALSE`, TVFX off), so [XMIDI.ASM:1242](../../ext/ail214/XMIDI.ASM#L1242) calls nothing. Every OPL write is a direct consequence of a MIDI message from the sequencer or of an API call. The register stream is a pure function of (sequence data, timbres, API calls, tick count).

## 2. Driver description and timbre file

`describe_driver` returns the DDT ([YAMAHA.INC:106-136](../../ext/ail214/YAMAHA.INC#L106-L136)): `drvr_type 3` (XMIDI), and `data_suffix` = `'OPL'` for YMF262 builds, `'AD'` for YM3812 builds. The game appends the suffix to `"FAT."` to open the Global Timbre Library, so SBP2FM → `FAT.OPL`, SBFM/ADLIB/SBP1FM/PASFM → `FAT.AD`. Default I/O: 220h for SB builds (OPL at base+0 for SBPRO2, base+8 for SBSTD), 388h for Ad Lib.

## 3. The sequencer (XMIDI.ASM)

### Sequence handles

`NSEQS equ 8` handles. **A handle is a byte offset into `sequence_state[]` (0, 4, 8, … 28), not an index**, and −1 is failure. The game stores these values, so the port returns the same ones.

### State table (`state_table` STRUC, [:229-277](../../ext/ail214/XMIDI.ASM#L229-L277))

Allocated by the caller, size from `AIL_state_table_size`. Holds the TIMB/RBRN/EVNT chunk pointers, the event pointer, status (`SEQ_STOPPED`/`PLAYING`/`DONE`), `post_release`, `interval_cnt`, the volume and tempo percent/target/accumulator/period, beat and bar counters, 4 FOR-loop slots, `chan_map[16]`, `chan_program`, `chan_pitch_l/h`, `chan_indirect`, the logged controllers, and a **32-entry note queue** (`MAX_NOTES`): channel, key and 32-bit remaining duration.

### `register_seq` ([:1617](../../ext/ail214/XMIDI.ASM#L1617))

`find_seq` locates the Nth `FORM XMID` inside a `CAT ` or a lone `FORM`. Chunk lengths are big-endian. The routine then walks the chunks after `FORM <len> XMID`, records `TIMB` and `RBRN` (both optional) and `EVNT` (mandatory, last), then calls `rewind_seq`. Status becomes `SEQ_STOPPED`.

`rewind_seq` ([:384](../../ext/ail214/XMIDI.ASM#L384)) sets: identity `chan_map`, everything else −1, `vol_percent = vol_target = DEF_SYNTH_VOL (100)`, tempo 100%, 4/4, 500000 µs/beat ×16, `measure_count = −1`.

### Event stream

The event pointer starts at `EVNT + 8`.

- **A byte < 128 is an interval count.** It is stored in `interval_cnt` ([:1286](../../ext/ail214/XMIDI.ASM#L1286)). This is how XMIDI encodes delta time.
- **Note on (9n)** ([:856](../../ext/ail214/XMIDI.ASM#L856)): `9n key vel <VLN duration>`. Duration is a variable-length count of intervals. The note goes into the first free queue slot. If the queue is full it **overwrites slot 0** without bumping `note_count`. The duration is stored pre-decremented.
- **Bn controller** → `XMIDI_control` ([:672](../../ext/ail214/XMIDI.ASM#L672)), described below.
- **Cn program / En pitch** are logged per sequence and globally, then sent. **An / Dn** are sent unchanged.
- **F0/F7 sysex** is skipped. The OPL build defines no `send_MIDI_sysex`.
- **FF meta** ([:929](../../ext/ail214/XMIDI.ASM#L929)):
  - `2F` end of track: `reset_sequence`, status `SEQ_DONE`, and `release_seq` if `post_release` is set.
  - `58` time signature: numerator and beat length.
  - `51` tempo: µs/beat ×16 → `time_per_beat`. **Tempo affects only beat and bar counting, not playback speed.** XMIDI's interval counts are already in 1/120 s.
- Channels locked by another owner (`lock_status` bit 7) drop notes, controllers and other channel messages.

### `serve_driver` — one call per 1/120 s ([:1166](../../ext/ail214/XMIDI.ASM#L1166))

For each `SEQ_PLAYING` sequence:
1. `tempo_error += tempo_percent`. Then, for every 100 accumulated, run one *interval* (exactly one at 100%):
   - every queued note's duration is decremented, and a note that goes negative is sent `8n key 0`;
   - `--interval_cnt`; at ≤ 0, events are read until the next interval byte;
   - the beat fraction is advanced.
2. Step the tempo ramp, then the volume ramp ([:1365-1420](../../ext/ail214/XMIDI.ASM#L1365-L1420)). Each tick adds `QUANT_TIME/100 = 83` to an accumulator and moves the percent by the number of whole `period`s that fit, clamped at the target. A volume step calls `XMIDI_volume`, which resends every logged channel's volume scaled by `vol_percent`.

`set_rel_volume(seq, volume, ms)` ([:2058](../../ext/ail214/XMIDI.ASM#L2058)) with `ms = 0` applies the volume at once. Otherwise `period = 10·ms / |delta|`, minimum 1. The game's 1000 ms fade from 100 to 0 gives period 100, so it takes about 120 ticks.

### Controllers (`XMIDI_control`)

Logged controllers (`logged_ctrls`, [:213](../../ext/ail214/XMIDI.ASM#L213)) are PART_VOLUME, MODULATION, PANPOT, EXPRESSION, SUSTAIN, PATCH_BANK_SEL, CHAN_LOCK, CHAN_PROTECT and VOICE_PROTECT. Each is copied into both the sequence log and `global_controls` before it is interpreted. Special cases:
- PART_VOLUME is scaled by `vol_percent` (unless it is 100) and clamped to 127.
- FOR_LOOP takes a free loop slot, with the count = value (0 = forever) and the pointer at the event *after* the FOR.
- NEXT_LOOP with value ≥ 64 jumps back to the innermost active loop. Below 64 it is a BREAK, which is ignored. A finite loop frees its slot when its count reaches 0.
- CLEAR_BEAT_BAR, CALLBACK_TRIG (the OPL build calls the callback only if one is installed), CHAN_PROTECT, CHAN_LOCK (`lock_channel` / `release_channel`) and INDIRECT_C_PFX (the next controller's value comes from the caller's control table).
- Everything else is sent to the synth.

### Other entry points

- `start_seq` stops the sequence if it is playing, rewinds it and plays.
- `stop_seq` sends a note-off for every queued note, then `reset_sequence`: it releases held sustains, locks and voice protects.
- `resume_seq` restores the logged state and plays.
- `release_seq` on a playing sequence only sets `post_release`.
- `get_seq_status` returns 0, 1 or 2 (stopped, playing, done). The game's `SEQ_DONE` check reads that 2.

`init_driver` ([:1425](../../ext/ail214/XMIDI.ASM#L1425)) runs `reset_synth` and `init_synth`, then sends the controller defaults (127, 0, 64, 127, 0, 0, …) and pitch 2000h to channels `MIN_TRUE_CHAN-1 .. MAX_REC_CHAN-1`. Each of those channels also gets a program change from `prg_default` (68, 48, 95, 78, 41, 3, 110, 122, −1). **These initial writes are in the oracle's register stream.**

## 4. The OPL synth (YAMAHA.INC)

### Limits

| | YM3812 | YMF262 |
|---|---|---|
| hardware voices `NUM_VOICES` | 9 | 18 |
| 4-op pairs `NUM_4OP_VOICES` | — | 6 (`op4_voice` = 0,1,2,9,10,11, each paired with +3) |
| virtual slots `NUM_SLOTS` | 16 | 20 |

**Only channel indices 1-9 (MIDI channels 2-10) make sound**: `send_MIDI_message` drops note-ons outside `MIN_TRUE_CHAN-1 .. MAX_REC_CHAN-1` ([:2445](../../ext/ail214/YAMAHA.INC#L2445)). Index 9 (MIDI 10) is the rhythm channel.

### Register writes

Every write goes through `update_reg(BX = register 000-1F5, CL = value)` ([:545](../../ext/ail214/YAMAHA.INC#L545)). Registers 1xx are the OPL3 second bank (port base+2), and STEREO_3812 writes left and right OPL2s together. `write_register(operator 0-35, base, value)` and `send_byte(voice 0-17, base, value)` map through `op_index`/`op_array` and `voice_num`/`voice_array`. **The port's register log hooks `update_reg`.** This matches what the DOSBox capture records, except that DOSBox records the two OPL2s of SBPRO1 per chip.

`reset_synth` ([:873](../../ext/ail214/YAMAHA.INC#L873)), for YMF262: 105h ← 01 (NEW), 104h ← 00, then registers 001-0F5 from `array0_init` and 101-1F5 from `array1_init`. Bank 0 has 01 ← 20h (waveform select enable) and BD ← C0h (`DEF_AV_DEPTH`).

### Timbres

`AIL_install_timbre` copies a timbre into the local cache (`DEF_TC_SIZE 3584` bytes, `MAX_TIMBS 192`), evicting LRU unprotected timbres when it needs room. **The timbre's type comes from its first word, the length**: 14 = `BNK` (2-op), 25 = `OPL3BNK` (4-op). Anything else is TVFX, which isn't assembled, so the note is dropped ([:2399-2417](../../ext/ail214/YAMAHA.INC#L2399-L2417)).

Layout after the length word ([:326-355](../../ext/ail214/YAMAHA.INC#L326-L355)):
- **`B_transpose`**, which is what the BRA called the "mode byte" (open question 1). It is a signed note offset. On the rhythm channel it is the note to play.
- Then modulator AVEKM, KSLTL, AD, SR, WS; `fb_c`; and carrier AVEKM, KSLTL, AD, SR, WS.
- `OPL3BNK` adds the same 11 bytes for operators 2-3. The second connection bit is bit 7 of the **first** `fb_c` (`OPL_phase` reads `[di].B_fb_c`). The second pair's feedback is always 0, and `O_fb_c` is never read.

`get_request` ([:1079](../../ext/ail214/YAMAHA.INC#L1079)) walks `TIMB` and returns the first `(bank << 8) | patch` that isn't cached, or FFFFh. The game loops on it, loading each request from `FAT.*` through `AIL_install_timbre`.

Program change → `MIDI_timbre[ch] = index_timbre(bank, program)`, which is −1 if the timbre isn't cached. The bank comes from PATCH_BANK_SEL. On the rhythm channel the timbre is `(bank 127, patch = key)`, cached in `RBS_timbres[]`.

### Note on ([:2315](../../ext/ail214/YAMAHA.INC#L2315))

1. The note needs a cached timbre; otherwise it is dropped.
2. Take the first free slot of `NUM_SLOTS`; with none free, drop the note.
3. Set the note and transpose. On the rhythm channel `S_note = B_transpose` and transpose = 0. Elsewhere `S_note = key` and transpose = `B_transpose`.
4. Velocity = `vel_graph[vel >> 3]` (82…127).
5. `BNK_phase` or `OPL_phase` loads the slot's register images. 2-op priority is `S_p_val = 32767`.
6. `assign_voice` ([:1365](../../ext/ail214/YAMAHA.INC#L1365)) searches circularly from `rover_2op`/`rover_4op` for a free voice (for 4-op, both halves must be free), or else calls `update_priority`.

`update_priority` ([:1975](../../ext/ail214/YAMAHA.INC#L1975)) steals voices:
- priority = `S_p_val − MIDI_voices[ch]`, or FFFFh under VOICE_PROTECT;
- the highest unvoiced slot takes the lowest voiced slot's voice;
- a 4-op slot may only rob a 4-op-capable voice, and if that voice held a 2-op slot, the slot owning the other half is released too;
- it repeats until the priorities are consistent.

### `update_voice` ([:1469](../../ext/ail214/YAMAHA.INC#L1469))

Writes only the register groups flagged in `S_update` (AVEKM 20h, KSLTL 40h, ADSR 60h/80h, WS E0h, FBC C0h, FREQ A0h/B0h). FREQ comes last, so key-on is the final write. For a 4-op slot the second pair (voice+3) is written first, without FREQ.

**Connection select 104h** is shadowed in `conn_shadow`:
- A 4-op note ORs in `conn_sel[voice]`.
- A 2-op note on a voice that was 4-op clears its bit, then mutes the other half: release = immediate on `alt_op_0` and `alt_op_1`, and key-off on `alt_voice`.

**Level (40h):**
- `vol = ceil(MIDI_vol · express / 128)`, then `ceil(vol · velocity / 128)`.
- Additive ("carrier") operators get `TL = ~(level · vol / 127) & 3F`. Which operators are additive: `S_scale_01/23` from the connection bits (`carrier_01`/`carrier_23`); for 2-op the carrier is always additive.
- STEREO_3812 splits the volume through `pan_graph` into left and right chips.

**Pan on OPL3 (C0h bits 4-5):** both by default. Pan ≤ 27 → right only, pan ≥ 100 → left only. `LEFT_MASK`/`RIGHT_MASK` are swapped for ADLIBG.

**Modulation ≥ 64** sets the vibrato bit (20h bit 6).

**Pitch:**
- bend = `((msb << 7 | lsb) − 2000h) >> 5`, times `DEF_PITCH_RANGE (12)`;
- note = `key + transpose`, folded into 0-95;
- the result in 1/16 semitones indexes `freq_table`, with octave and block from `note_octave`/`note_halftone`.

### Note off, sustain, controllers

- `note_off(ch, key)` ([:2270](../../ext/ail214/YAMAHA.INC#L2270)) finds every KEYON slot with that `S_keynum` and channel. Under SUSTAIN ≥ 64 it only marks the slot sustained; otherwise it releases the voice and frees the slot.
- **AIL quirk, which the port must keep:** `release_sustain` ([:2425](../../ext/ail214/YAMAHA.INC#L2425)) and ALL_NOTES_OFF call `note_off(ch, S_note)`, but `note_off` matches on `S_keynum`. On the rhythm channel `S_note` is the timbre's note, not the key, so those slots are not released by it. `release_sustain` also takes the channel from the caller's `DI`, not from its own argument. Both callers have `DI` = channel, so it works.
- `send_MIDI_message` controllers:
  - MODULATION, PART_VOLUME, EXPRESSION and PANPOT (FBC on OPL3) update the shadow and immediately call `update_voice` for every active slot on the channel;
  - SUSTAIN < 64 releases sustained notes;
  - RESET_ALL_CTRLS emulates the LAPC-1;
  - PATCH_BANK_SEL, VOICE_PROTECT and TIMBRE_PROTECT set state only;
  - a note-on with velocity 0 is a note off.

## 5. Digital sound (DMASOUND.ASM)

Not yet read for the port. From the game side ([frozen SOUND.C:403-410](../../frozen/bin-mom-v131/src/wizards/SOUND.C#L403-L410)): one voice. A new effect calls `AIL_stop_digital_playback` if one is playing, then `AIL_format_VOC_file` (which marks the block `DEADh`), `AIL_play_VOC_file` and `AIL_start_digital_playback`.

## 6. Checked against the oracle

`tests/ail_oracle/oracle_*_sbpro2.dro` show 105h ← 01, 001h ← 20h, BDh ← C0h and 104h toggled through 0F/1F/3F, which matches `reset_synth` and 4-op allocation on pairs 0-2 (`conn_sel` 1, 2, 4 then 8, 16, 32 on the second bank). The capture starts at the first note, so the init writes appear only as DOSBox's register snapshot at 0 ms.
