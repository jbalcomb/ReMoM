# PRD — CRT filter

**Status:** Draft
**Date:** 2026-12-18
**Related:** [PRD-Fullscreen.md](PRD-Fullscreen.md), [PRD-Aspect-Ratio.md](PRD-Aspect-Ratio.md), [PRD-Graphics-Upscale.md](PRD-Graphics-Upscale.md)

---

## Summary

An optional picture filter that makes the game look as it did on a 1994 CRT monitor: visible scanlines, a shadow mask and a little
bloom. It's modelled on Timothy Lottes' CRT shader ("crt-lottes"), which players already know from DOSBox front-ends and
RetroArch. It's switched on with one line in `ReMoM.ini`, it's off by default, and it works the same on all three backends: SDL2,
SDL3 and Win32 GDI.

## Problem

ReMoM draws the 320x200 picture with hard square pixels (`integer`, `fit_nearest`) or slightly softened ones
(`fit_sharp_bilinear`). Players who grew up with the game on a CRT, or who play it in DOSBox with a CRT shader, find that
flat. There's no way in ReMoM to get the CRT look.

## Goals

- `[Video] filter = crt` in `ReMoM.ini` gives a CRT look close to crt-lottes at its usual defaults.
- The same output on SDL2, SDL3 and Win32, from one piece of C.
- It works with every `scale_mode` and both `aspect_ratio`s, in fullscreen and windowed, and follows a window resize or a move
  to another monitor.
- Mouse clicks land exactly where they do without the filter.
- With `filter = none` (the default) nothing changes: same pixels, same speed.
- It fits in the frame budget on a modest machine at 1440x1080 and at 4K.

## Non-goals

- **GPU shaders.** SDL2's renderer can't run custom shaders. SDL3's GPU API can, but only with shaders precompiled per graphics
  API (SPIR-V for Vulkan, DXIL for Direct3D 12, MSL for Metal), which adds a shader toolchain to the build for one backend.
  The Win32 backend stays plain GDI by design. A CPU filter covers all three.
- **Screen curvature (crt-lottes' `warpX` / `warpY`).** A curved picture moves every pixel away from where the mouse mapping puts
  it, so clicks would need mapping through the curve as well. Left out, and not planned.
- **A shader library** (crt-geom, crt-royale, NTSC artifacts and so on). One filter, done well.
- **Filtering the mouse cursor.** The hardware/OS cursor is drawn by the OS on top of the picture and stays sharp. The software
  cursor (`REMOM_HW_CURSOR=0`, and the overlay used while the mouse is captured) is drawn into the frame, so it gets filtered
  with the rest of the picture.
- **A hotkey to switch the filter while playing.** The settings in `ReMoM.ini` are enough.
- **DeMoM / windowless.** It never presents a frame, so the filter never runs there.

## What players see

```ini
[Video]
filter = crt
crt_scanlines = 60
crt_mask = 50
```

| Setting | Choices | Default |
|---------|---------|---------|
| `filter` | `none`: the picture as it is now.<br>`crt`: scanlines, shadow mask and bloom. | `none` |
| `crt_scanlines` | How dark the gaps between scanlines are, `0` (no scanlines) to `100` (black gaps). | `60` |
| `crt_mask` | How strong the shadow mask (the fine pattern of red, green and blue phosphors) is, `0` (none) to `100`. | `50` |

Like every setting, they arrive commented out in `ReMoM.ini`, with their explanation (`src/Settings_Ini.c`). A value ReMoM doesn't
understand is ignored and the default is used. The defaults are a starting point, and get settled by eye in phase 4.

How it combines with the other settings:

- **`scale_mode`** still decides where the picture goes and how big it is. The filter fills that same rectangle. At small sizes,
  under about 3 screen pixels per game row, scanlines can't be drawn clearly, so the filter keeps only the mask and bloom and logs
  that once.
- **`aspect_ratio`** stays a separate setting: `filter = crt` doesn't change it. With `4:3` the filter works as it is: it works
  per screen pixel, so the 1.2x taller game rows just get taller scanlines.

## Design

### One pure-C module

`platform/viewport/PFL_CRT_Filter.c` / `platform/include/PFL_CRT_Filter.h`, next to [PFL_Viewport.c](../../platform/viewport/PFL_Viewport.c)
and in the same style: no SDL, no OS calls, no globals the backends can see. It takes:

- the 320x200 frame as 32-bit ARGB, which all three backends already have:
  - SDL2: `sdl2_surface_ARGB8888` ([sdl2_Init.c](../../platform/sdl2/sdl2_Init.c));
  - SDL3: `sdl3_surface_ARGB8888`;
  - Win32: its 32-bit top-down DIB ([win_PFL.cpp](../../platform/win32/win_PFL.cpp));
- the viewport's rect size (`rect_width` x `rect_height`, from `s_VIEWPORT`);
- the settings.

It writes an ARGB image of exactly the rect's size. Each backend then draws that image 1:1 into the rect, so the filter decides
every screen pixel.

### Backend changes (small)

- **SDL2 and SDL3:** a second streaming texture at the rect's size, rebuilt when the rect changes. In `sdl2_Present_Image`
  ([sdl2_Video.c](../../platform/sdl2/sdl2_Video.c)) and its SDL3 twin, a `filter = crt` branch locks that texture, runs the
  filter into it, and copies it 1:1 into the rect. Same structure and same fall-back-and-log-once handling as the existing
  `fit_sharp_bilinear` branch.
- **Win32:** a 32-bit DIB section at the rect's size, rebuilt when the rect changes. The filter writes into it, then
  `SetDIBitsToDevice` (or a 1:1 `StretchDIBits`) puts it on screen. That's plain GDI, with no change in kind from what the
  backend does today.

### The filter

It follows crt-lottes' structure: work in linear light, blur each scanline horizontally, mix the nearest scanlines vertically
with a falloff that leaves dark gaps, apply a shadow-mask pattern, and add a little bloom. Without curvature, that splits into
cheap passes:

1. **Linearise through the palette.** The game picture has at most 256 colours a frame, so the sRGB-to-linear step is a
   256-entry table rebuilt when the palette changes. That's no `pow()` per pixel.
2. **Horizontal pass, once per game row** (200 rows): for each output column, a few weighted taps from the game row. The tap
   positions and weights depend only on the column, so they're computed once per rect size.
3. **Vertical pass, once per output row:** mix the 2 or 3 nearest horizontally-filtered game rows with per-row scanline weights.
   These are also computed once per rect size.
4. **Mask and bloom, per output pixel:** a repeating mask pattern indexed by `x mod n` and `y mod m`, plus a wide, faint copy of
   the image for bloom.
5. **Back to sRGB** through a table, and pack into ARGB.

The port follows the published crt-lottes maths: the parameter names `hardScan`, `hardPix`, `maskDark`, `maskLight`,
`shadowMask`, `brightBoost` and the bloom terms, as they appear in its source. `crt_scanlines` and `crt_mask` map onto
`hardScan` and `maskDark`/`maskLight`, and the rest keep crt-lottes' defaults. All of this gets checked against the source when
it's ported, not taken from this document.

### Only redraw what changed

Most screens stay the same between inputs. The filter keeps a copy of the last 320x200 frame and the last palette, and skips the
work when both match and the rect hasn't changed: a 64 KB `memcmp`. The backend then presents the image it already has.

### Mouse

There's no curvature, so the filter fills the same rect with the same scale. The mouse mapping
([Platform_Viewport.h](../../platform/include/Platform_Viewport.h)) doesn't change, and neither does the cursor confinement from
#30 or the 1x1 `ClipCursor` on Win32.

## Licence and provenance

This ships to players, so it's tier A under [Dependency-Vetting.md](../@Devel/Dependency-Vetting.md).

- The original shader's header declares it public domain ("PUBLIC DOMAIN CRT STYLED SCAN-LINE SHADER", Timothy Lottes). That has
  to be confirmed from the original source before any code is written, and the source URL and the commit or date it was read at
  recorded in the module's header comment.
- The filter is written in C from the published maths, not vendored as a file.
- If the header turns out not to be public domain, stop and decide again before porting.

## Performance

There's no GPU, so the cost is the CPU's. A rough count at 1440x1080:

- the horizontal pass: about 200 x 1440 x 3 taps, around 0.9 M multiply-adds;
- the vertical pass: about 1440 x 1080 x 3, around 4.7 M;
- the mask and pack: 1.5 M pixels.

That's single-digit milliseconds on a current CPU, and maybe 4x that at 4K. **That's an estimate, not a measurement.** Phase 3
measures it:

- `REMOM_INPUT_METRICS=1` `dt_ms` percentiles, `filter = none` against `crt`, on the main map, a city screen, combat and the
  spellbook, at 1440x1080 and 3840x2160 ([GUIDE-Frame-Rate-Performance.md](GUIDE-Frame-Rate-Performance.md));
- the target is p95 frame time with `crt` within 5 ms of `none` at 1440x1080;
- if 4K misses that, split the vertical pass across 2-4 threads by row band, which is simple because the rows don't depend on each
  other.

## Testing

**Automated** (gtest in `platform/tests/`, pure C, no window):

- the output is exactly the rect's size and has no pixels outside it;
- a black frame stays black, and a white frame gives bright rows at the scanline centres and darker ones between, in the ratio
  `crt_scanlines` asks for;
- `crt_scanlines = 0` and `crt_mask = 0` give no scanline or mask pattern;
- a frame with one coloured pixel lights up only nearby output pixels, so nothing wraps or reads outside the frame;
- the same frame twice gives identical output, and the second call is skipped (redraw only on change);
- a golden hash for a small fixed frame at two rect sizes, to catch accidental changes;
- a timing test that reports the time per call at 1440x1080 and 3840x2160, for information, not as a pass/fail gate.

**By hand** (the tests can't judge how it looks):

- SDL2, SDL3 and Win32, in fullscreen and windowed, with each `scale_mode`, with `aspect_ratio` at 16:10 and at 4:3;
- Alt+Enter, a window resize, a drag to another monitor;
- clicks land on buttons exactly as without the filter, including near the picture's edges;
- side by side with a DOSBox CRT shader, to settle the defaults.

## Phases

1. **The module and its tests:** `PFL_CRT_Filter.c/.h` with all the automated tests passing. No backend change yet.
2. **SDL2:** the setting, the texture and the present branch, plus the `ReMoM.ini` entries and their [PLAYING.md](../../PLAYING.md)
   rows.
3. **Measure:** frame times as above, threading only if the numbers need it.
4. **Tune by eye:** settle `crt_scanlines` and `crt_mask` defaults with the user.
5. **Win32 and SDL3:** the same branch in each.

Each phase is its own commit, and the feature is off by default throughout.

## Later

- **More mask types**, the aperture grille, slot mask and so on that crt-lottes offers, as `crt_mask_type`.
- **A GPU path for SDL3**, if the CPU cost ever matters at very high resolutions.
