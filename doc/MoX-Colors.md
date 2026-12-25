# MoX / MoM Colors

What a palette color index means in Master of Magic 1.31 and ReMoM: the palettes, the index ranges the engine treats specially, the main game palette color by color, the glass (remap) blocks, banner and realm colors, font colors, color cycling, and the named constants for all of it.

The older color notes, and what to do with them, are listed under [Other color notes](#other-color-notes).

Facts here come from the code and from `assets/FONTS.LBX` and the screen LBX files (palettes read with a script). RGB values are VGA 6-bit (0-63); the hex column is the same color scaled to 8-bit (`v * 255 / 63`).


## Contents

- [The short version](#the-short-version)
- [The palettes](#the-palettes)
- [Palette entry layout](#palette-entry-layout)
- [Index ranges the engine treats specially](#index-ranges-the-engine-treats-specially)
- [The main game palette (EMPERATO), 0-223](#the-main-game-palette-emperato-0-223)
- [Screen colors, 224-255](#screen-colors-224-255)
- [Glass colors (remap blocks), 232-255](#glass-colors-remap-blocks-232-255)
- [Banner colors](#banner-colors)
- [Realm colors](#realm-colors)
- [Font colors](#font-colors)
- [Color cycling and palette effects](#color-cycling-and-palette-effects)
- [Recoloring pictures](#recoloring-pictures)
- [Named constants](#named-constants)
- [Naming plan](#naming-plan)
- [Other color notes](#other-color-notes)
- [Appendix: EMPERATO 0-223](#appendix-emperato-0-223)


## The short version

- A pixel value is an index into the current 256-color VGA palette. The same index can be a different color on a different screen.
- **0-223** are fixed for the whole game while the main game palette (EMPERATO) is loaded: every screen except the main menu, load/save, and the conquest / spell of mastery / win / lose animations.
- **224-255** are screen colors: each screen's background picture carries its own palette for some or all of 224-255 (Army List: 224-243, Unit View: 244-255, Advisors: 224-255). A literal in this range only means something together with the screen it is drawn on.
- **232-255**, in a picture whose glass flag is set, are not colors at all: pixel value 232 + n draws the pixel already on screen through glass block n (tinted, darkened, brightened).
- **0** is transparent when a picture or bitmap is drawn.
- **198** is the one cycling color (pulsing red on the main, load and combat screens).
- **214-218** in a unit or city picture are the banner shades: they are replaced by the owner's banner colors before drawing.
- Text is drawn through a second level of indirection: a glyph pixel is a font color 0-15, looked up in one of the 16 font color sets.


## The palettes

`FONTS.LBX` holds the font data (entries 0 and 1) and 7 palettes (entries 2-8). [Load_Palette()](../MoX/src/Fonts.c#L2159) takes the palette number and reads LBX entry number + 2. Every call in the game loads the whole palette (`start_color` = `ST_UNDEFINED`).

| Load_Palette | LBX entry | Name in the LBX | Used by |
|---:|---:|---|---|
| 0 | 2 | EMPERATO | main game: every in-game screen ([MOM_SCR.c:274](../MoM/src/MOM_SCR.c#L274), [MOM_SCR.c:423](../MoM/src/MOM_SCR.c#L423), [LoadScr.c:601](../MoM/src/LoadScr.c#L601), [NewGame.c:1677](../MoM/src/NewGame.c#L1677), Hall of Fame, score, after the end animations) |
| 1 | 3 | LOADSAVE | Load/Save screen ([LoadScr.c:314](../MoM/src/LoadScr.c#L314)) |
| 2 | 4 | ARCANUS | Main Menu ([MOM_SCR.c:205](../MoM/src/MOM_SCR.c#L205), [MainMenu.c:341](../MoM/src/MainMenu.c#L341)) |
| 3 | 5 | WIZLAB | Conquest animation ([CONQUEST.c:351](../MoM/src/CONQUEST.c#L351)) |
| 4 | 6 | TEST | Spell of Mastery ([SPLMASTR.c:1793](../MoM/src/SPLMASTR.c#L1793)) |
| 5 | 7 | BACKGRND | Win animation ([CONQUEST.c:728](../MoM/src/CONQUEST.c#L728)) |
| 6 | 8 | LOSE | Lose animation ([CONQUEST.c:893](../MoM/src/CONQUEST.c#L893)) |

Only EMPERATO leaves 224-255 black. The other six fill all 256 and differ from EMPERATO almost everywhere (LOADSAVE keeps some of 0-223; ARCANUS keeps only 0-1), and all six have their own font color sets. So **every color name in this doc is an EMPERATO name**, unless a section says otherwise.

`PALETTE_EMPERATO`, `PALETTE_LOADSAVE` and `PALETTE_ARCANUS` exist in [MOX_DEF.h](../MoX/src/MOX_DEF.h) but every `Load_Palette()` call passes the bare number.


## Palette entry layout

Each palette entry is 5472 bytes. [Load_Palette()](../MoX/src/Fonts.c#L2159) points these globals into it every time it loads one, so a change made with `Set_Font_Colors_15()` or `Set_Alias_Color()` lasts only until the next load.

| Offset | Size | What | Global |
|---:|---:|---|---|
| 0 | 768 | 256 × R, G, B (0-63) | copied into `current_palette` |
| 768 | 256 | 16 font color sets × 16 colors | `font_colors` |
| 1024 | 256 | unused (all zero in all 7 palettes) | `palette_spare` |
| 1280 | 4096 | 16 mouse cursor images, 16×16, column by column; pixel 0 is transparent | `mouse_palette` |
| 5376 | 96 | 24 glass block recipes × (R, G, B, percent) | `remap_colors` |

The source comments call the recipe byte order B, G, R; the code uses byte 0 as red, so the order is R, G, B, percent. All seven palettes have the same 24 recipes.

[Load_Font_File()](../MoX/src/Fonts.c#L191) allocates the working buffers:
- `current_palette`: 1024 bytes, the 768 RGB bytes plus `palette_flags[256]` (one "changed" flag per color, at `PALETTE_FLAGS_OFFSET` = 768). Starts all black, all flags set.
- `glass_remap_colors`: 24 × 256 bytes, one table per glass block.
- `palette_intensity_remap_table`: 1536 bytes, of which `Gray_Scale_Bitmap()` uses 256.

[Apply_Palette()](../MoX/src/Fonts.c#L2714) sends only the flagged colors to the screen. `Set_Palette_Changes(first, last)` / `Clear_Palette_Changes(first, last)` set and clear the flags; the flags also decide which colors the glass tables are built over (see below).


## Index ranges the engine treats specially

| Index | Rule | Where |
|---|---|---|
| 0 | Transparent: skipped by picture and bitmap drawing, kept by the recolor functions, written by `Transparent_Color_Range()` / `Vanish_Bitmap()`. Animation frames get their transparency from skip bytes instead. `Fill()`, `Line()`, `Dot()` draw 0 like any other color. | [Remap_Draw_Picture_ASM()](../MoX/src/FLIC_Draw.c#L4326), [Replace_Color_All()](../MoX/src/FLIC_Draw.c#L1045) |
| 224-255 | A byte ≥ 224 in compressed frame data is a run: repeat the next byte `(b & 31) + 1` times. So 224-255 reach the screen only as a run's payload or in copied bytes. `Outline_Bitmap_Pixels_No_Glass()` also treats ≥ 224 as outside the picture. | [FLIC_Draw.c](../MoX/src/FLIC_Draw.c), [Outline_Bitmap_Pixels_No_Glass()](../MoX/src/FLIC_Draw.c#L2749) |
| 232-255 | Glass: with the picture's glass flag set, value 232 + n draws `glass_remap_colors[n][pixel underneath]`. `ST_REMAP_COLOR` = 232. | [Remap_Draw_Picture_ASM()](../MoX/src/FLIC_Draw.c#L4326) |
| 0-223 / 224-255 | The two ranges callers flag before rebuilding the glass tables, so the tables map "underneath" colors 0-223 only: `Clear_Palette_Changes(0, 255); Set_Palette_Changes(0, 223); Update_Remap_Gray_Palette();` | e.g. [ArmyList.c:456](../MoM/src/ArmyList.c#L456) |
| 198 | The cycling color; kept out of glass rebuilds with `Clear_Palette_Changes(198, 198)`. | [GENDRAW.c:1166](../MoX/src/GENDRAW.c#L1166) |
| 244-254, 247-254 | Rotated by the notify boxes' color slide. | [GENDRAW.c:1203](../MoX/src/GENDRAW.c#L1203) |

The game adds two conventions of its own:
- **214-218** are the banner shades in unit and city pictures (`BANNER_REMAP_COLOR_BASE`, `NUM_BANNER_REMAP_COLORS`).
- **1-16** is the gray ramp that `Gray_Scale_Bitmap(bitmap, 1)` maps a picture into (inactive units, Black Sleep).


## The main game palette (EMPERATO), 0-223

0-223 are laid out as ramps. The full color-by-color table is in the [appendix](#appendix-emperato-0-223).

| Range | Count | Ramp | Runs | Notes |
|---|---:|---|---|---|
| 0 | 1 | transparent | `#000000` | |
| 1-15 | 15 | gray | dark → white (1 `#080404` near black, 15 `#FFFFFF`) | `ST_BLACK` 1, `ST_LIGHT_GRAY` 7, `ST_GRAY` 8, 13 `#E2DAD6`, `ST_WHITE` 15. Font set 0 is white text shaded down this ramp. **This is not the EGA palette**: 13 is near white, not magenta, and 3 is a dark gray. |
| 16-31 | 16 | brown | dark → light | `ST_BROWN` 16; 31 is the NewGame text shadow |
| 32-39 | 8 | rose | light → dark | Death realm 32-36 |
| 40-47 | 8 | red | light → dark | Chaos realm 41-45; 45 is the dark end of the red banner |
| 48-55 | 8 | tan | light → dark | brown banner 48-52; neutral city shades 51-55 |
| 56-63 | 8 | olive | light → dark | |
| 64-71 | 8 | lime | light → dark | Nature realm 64-68 |
| 72-79 | 8 | green | light → dark | green banner 73-77 |
| 80-87 | 8 | sea green | light → dark | |
| 88-95 | 8 | flesh | light → dark | |
| 96-103 | 8 | sky blue | light → dark | Sorcery realm 96-100 |
| 104-111 | 8 | blue | light → dark | blue banner 105-109; road path 108-111 |
| 112-119 | 8 | violet | light → dark | `DEATH_PURPLE` 114 |
| 120-127 | 8 | purple | light → dark | purple banner 121-125 |
| 128-135 | 8 | rose gray | light → dark | 129 Army List / City List upkeep text |
| 136-143 | 8 | green gray | light → dark | `ST_GREEN` 140 (towers on the Cartographer) |
| 144-151 | 8 | blue gray | light → dark | font sets 3 and 9 |
| 152-159 | 8 | steel blue | pale → periwinkle | font sets 3 and 9 |
| 160-167 | 8 | fire | pale yellow → orange → red → dark red | yellow banner 160-162 |
| 168-175 | 8 | ice | pale cyan → blue → navy | `SORCERY_BLUE` / `BANNER_COLOR_BLUE` 172 |
| 176-187 | 12 | gold | light gold → dark brown | title and name text; font set 4 |
| 188-196 | 9 | wood | browns | |
| 197 | 1 | teal | `#55A5A5` | unit view labels |
| 198 | 1 | cycling red | `#C20000` until cycled | see [cycling](#color-cycling-and-palette-effects) |
| 199 | 1 | pink | `#FF89E2` | |
| 200-203 | 4 | bright red | rose → dark red | `ROAD_BUILD_RED` 200; `CHAOS_RED` 201; `DAMAGE_BAR_RED` 202 |
| 204-208 | 5 | bright violet | light → dark | purple city shades 205-209 |
| 209-213 | 5 | bright yellow | light → dark | `DAMAGE_BAR_YELLOW` 211; yellow city shades |
| 214-218 | 5 | bright green | light → dark | `NATURE_GREEN` 216, `DAMAGE_BAR_GREEN` 217; **also the banner shades in unit and city pictures** |
| 219-223 | 5 | bright blue | light → dark | |


## Screen colors, 224-255

A screen sets these by drawing its background picture's palette with `Draw_Palette()` (or by drawing a picture that carries one). In EMPERATO itself they are all black. The pictures read for this doc:

| Screen | Picture | Sets | Colors |
|---|---|---|---|
| Advisors: Powergraph / Status ([AdvsrScr.c:638](../MoM/src/AdvsrScr.c#L638)) | RELOAD 0, 1 | 224-255 | 224-235 browns, 236-254 slate blue (light → dark), 255 white |
| Army List ([ArmyList.c:215](../MoM/src/ArmyList.c#L215)), City List, Item screen | ARMYLIST 1, RELOAD 21, ARMYLIST 5 | 224-243 | 224-231 navy (dark), 232-241 lavender (light → dark), 242-243 dark brown |
| Combat ([Combat.c:1465](../MoM/src/Combat.c#L1465)) | BACKGRND 3 | 224-243 | steel gray, light → dark |
| Lair confirm ([Lair.c:942](../MoM/src/Lair.c#L942)) | RELOAD 9+ | 224-243 | parchment → dark red-brown |
| Unit View, Unit List, Production ([UnitStat.c:373](../MoM/src/UnitStat.c#L373), [ProdScr.c:252](../MoM/src/ProdScr.c#L252)) | UNITVIEW 0, 1, 28 | 244-255 | 244-254 turquoise (light → dark), 255 pale turquoise |
| Summon ([Spells137.c:287](../MoM/src/Spells137.c#L287)) | SPELLSCR 0+ | 224-255 | slate blue and browns |
| Spellbook ([SBookScr.c:164](../MoM/src/SBookScr.c#L164)) | SPECIAL2 34 | 253 | `#B60000` |
| Wizard's lab, Spell of Mastery lose | WIZLAB n, SPELLOSE 28 | 1-255 / 0-255 | a whole palette of their own |

So `Set_Outline_Color(231)` on the Army List is a near-black navy outline (`#100C20`), and `Set_Outline_Color(251)` on the Unit View is a dark teal (`#144444`). The existing `PAL_TURQUOISE_*` constants (244, 248, 251, 255) are Unit View colors, not main palette colors.

The two glass ranges overlap the screen colors: a value in 232-255 is drawn as glass only when the picture's glass flag is set, and as a plain color otherwise. Screens that put text colors in 232-255 (Army List 236-241, Unit View 244-255) are using them as plain colors.


## Glass colors (remap blocks), 232-255

Each of the 24 blocks is a 256-byte table: for every color that could be underneath, the closest palette color to "that color blended with the block's recipe color". Pixel 232 + n in a glass picture uses block n. `Tint_Fill()` / `Gradient_Fill()` take the block number directly.

How a block is built, [Create_Remap_Palette()](../MoX/src/Fonts.c#L3093):
- percent 0: identity (each color maps to itself);
- percent 100: every entry is the closest color to the recipe color;
- otherwise each entry is the closest color to `underneath × (100 - percent)% + recipe × percent%`;
- only flagged colors are rebuilt, which is why callers flag 0-223 first;
- [Find_Closest_Color()](../MoX/src/Fonts.c#L3235) rejects a candidate if any channel differs by `REMAP_THRESHOLD` (21) or more, and falls back to 0.

[Calculate_Remap_Colors()](../MoX/src/Fonts.c#L2244) builds all 24 (block 0 is hard-coded, its recipe in the file is never read); [Update_Remap_Color_Range()](../MoX/src/Fonts.c#L2268) rebuilds a range of blocks; [Update_Remap_Gray_Palette()](../MoX/src/Fonts.c#L2237) rebuilds block 0.

| Block | Pixel value | Recipe | Effect | Used by |
|---:|---:|---|---|---|
| 0 | 232 | black 50% (hard-coded) | darken | `Darken_Fill()`, `Gradient_Fill()` type 3, shadows |
| 1 | 233 | white 25% | ghost | `Replace_Color_All(…, 233)`: invisible units ([Combat.c:6275](../MoM/src/Combat.c#L6275), [MainScr.c:3552](../MoM/src/MainScr.c#L3552)); `Gradient_Fill(…, 15, 1)` on Army List / City List / score |
| 2 | 234 | white 40% | brighten | |
| 3 | 235 | white 60% | brighten | |
| 4 | 236 | white 80% | brighten | |
| 5 | 237 | black 80% | darken | |
| 6 | 238 | black 60% | darken | |
| 7 | 239 | black 40% | darken | `Gradient_Fill(…, 15, 7)` City screen ([CityScr.c:1949](../MoM/src/CityScr.c#L1949)) |
| 8 | 240 | black 20% | darken | `Gradient_Fill(…, 15, 8)` combat message boxes |
| 9 | 241 | blue (0,0,63) 30% | blue tint | |
| 10 | 242 | blue (0,0,63) 70% | blue tint | |
| 11 | 243 | black 15% | darken | |
| 12 | 244 | black 25% | darken | |
| 13 | 245 | azure (0,31,63) 70% | azure tint | |
| 14 | 246 | azure (0,31,63) 30% | azure tint | |
| 15 | 247 | azure (0,31,63) 5% | azure tint | |
| 16 | 248 | white 70% | brighten | |
| 17 | 249 | white 60% | brighten | |
| 18 | 250 | white 50% | brighten | |
| 19 | 251 | white 40% | brighten | |
| 20 | 252 | white 30% | brighten | |
| 21 | 253 | white 20% | brighten | |
| 22 | 254 | dark red (40,0,0) 50% | red tint | |
| 23 | 255 | 0% | none (identity) | |


## Banner colors

A wizard's banner is `e_BANNER_COLOR_ID` ([MOX_DEF.h](../MoX/src/MOX_DEF.h)): `bc_Blue` 0, `bc_Green` 1, `bc_Purple` 2, `bc_Red` 3, `bc_Yellow` 4, `bc_Brown` 5 (neutral player, `NEUTRAL_PLAYER_BANNER_COLOR_IDX`). The game uses several tables of banner colors, and they do not agree with each other:

| Table | Blue | Green | Purple | Red | Yellow | Brown | Used for |
|---|---|---|---|---|---|---|---|
| [banner_remap_colors](../MoX/src/MOM_DAT.c#L221) (5 shades) | 105-109 | 73-77 | 121-125 | 201,165,203,166,45 | 160,161,162,178,180 | 48-52 | replace 214-218 in unit pictures |
| [city_banner_remap_colors](../MoM/src/MainScr_Maps.c#L123) (5 shades) | 96-100 | 72-76 | 205-209 | 201,165,203,166,45 | 209-213 | 29,29,28,28,27 | city pictures on the map (OGBUG: readers subtract 1) |
| [banner_flat_colors](../MoX/src/MOM_DAT.c#L234) | 98 | 216 | 123 | 43 | 179 | 50 | Unit List, Cartographer |
| [minimap_banner_colors](../MoM/src/MainScr_Maps.c#L108) | 171 | 216 | 205 | 201 | 210 | 50 | minimap city dots |
| `BANNER_COLOR_*` in screens | 172 | 216 | 124 | 201 | 211 | 50 | Powergraph, Status, Magic screen, Cartographer |

- Neutral cities are remapped to 51-55 (`NEUTRAL_CITY_REMAP_COLOR_BASE`), not through the tables.
- Towers on the map replace 224-228 with an address instead of a color (an OGBUG noted at [MainScr_Maps.c:2246](../MoM/src/MainScr_Maps.c#L2246)).
- Combat player-name labels use their own per-banner font colors ([Combat.c:212](../MoM/src/Combat.c#L212)).


## Realm colors

| Realm | Outline ramp ([enchantment_outline_colors](../MoM/src/MainScr.c#L411)) | New game text constant |
|---|---|---|
| Chaos | 41-45 (red) | `CHAOS_RED` 201 |
| Death | 32-36 (rose) | `DEATH_PURPLE` 114 |
| Life | 11-15 (gray → white) | `LIFE_WHITE` 13 |
| Nature | 64-68 (lime) | `NATURE_GREEN` 216 |
| Sorcery | 96-100 (sky blue) | `SORCERY_BLUE` 172 |

The outline table cycles each 5-color ramp over 8 animation steps. It is drawn with `Outline_Bitmap_Pixels(…, 255)` followed by `Bitmap_Aura_Pixels()`, which recolors the 255 marker.


## Font colors

**Glyph pixels.** A font glyph pixel holds a font color 0-15. It is drawn as `current_colors[n]`, 16 palette indices held in the font header. Font color 0 is the anti-alias pixel: `Set_Alias_Color(c)` writes it in all 16 sets and in the current, normal, highlight and special colors, and the outline pass skips it.

**Sets.** `font_colors` holds 16 sets of 16 palette indices, from the loaded palette.
- [Set_Font_Style(font, normal, highlight, special)](../MoX/src/Fonts.c#L1559) picks three sets by number (anything ≥ 16 becomes 0).
- Text control codes switch between them: `\x01` normal, `\x02` / `\x04` highlight, `\x03` special.
- The `Set_Font_Style_Shadow_Down` / `_Shadow_Up` / `_Outline` / `_Outline_Heavy` variants draw the outline or shadow pass in the single color from `Set_Outline_Color()`.

EMPERATO's sets (byte 0 of each set is its alias color):

| Set | Colors 0-15 | Reads as |
|---:|---|---|
| 0 | 7 15 15 15 15 15 15 13 7 6 5 4 3 2 1 1 | white, shaded down the gray ramp |
| 1 | all 1 | black |
| 2 | 4 202 203 201 166 165 203 … | red |
| 3 | 5 146 145 144 154 151 152 153 154 155 156 157 0 0 0 0 | blue gray |
| 4 | 180 180 178 176 209 178 180 180 181 182 182 182 183 14 15 28 | gold |
| 5 | 5 49 176 162 178 179 51 180 182 184 185 213 186 0 0 0 | gold / tan |
| 6 | 68 55 47 167 46 46 … | dark red |
| 7 | all 0 | (empty) |
| 8 | 30 × 15, 0 | light brown |
| 9 | 4 15 152 154 156 158 159 146 147 148 149 150 151 0 0 0 | steel blue |
| 10 | 107 109 110 111 117 119 0 … | blue / violet |
| 11 | 197 14 80 80 80 0 … | teal / sea green |
| 12-14 | all 0 | (empty) |
| 15 | all 0 in the file | scratch set for `Set_Font_Colors_15()` |

Most game text uses set 15: the screen fills a `colors[]` array and calls [Set_Font_Colors_15(font, colors)](../MoX/src/Fonts.c#L319), which copies 16 bytes into set 15 and calls `Set_Font_Style(font, 15, 0, 0)`. Of 247 `Set_Font_Style*` calls in MoM, 116 pick normal set 15; the next most used are 4 (gold, 53) and 0 (white, 34). The callers mostly pass shorter arrays (often 5 or 6 bytes), and the copy reads 16.


## Color cycling and palette effects

**[Cycle_Palette_Color(color, r0, g0, b0, r1, g1, b1, step)](../MoX/src/Fonts.c#L2399).** It ping-pongs one color between two RGB values through [Update_Cycle()](../MoX/src/Fonts.c#L2507), writing it straight to the platform palette (not to `current_palette`, so the glass tables never see it). There is one set of cycle state, and every caller cycles **198**:

| Where | From → to (0-63) | Step |
|---|---|---:|
| Main screen, load screen ([MOM_SCR.c:277](../MoM/src/MOM_SCR.c#L277), [MainScr.c:4387](../MoM/src/MainScr.c#L4387), [LoadScr.c:604](../MoM/src/LoadScr.c#L604)) | (40,0,0) → (63,0,0) | 1-3 |
| Combat ([Combat.c:1467](../MoM/src/Combat.c#L1467), [Combat.c:4776](../MoM/src/Combat.c#L4776)) | (0,0,0) → (55,0,0) | 8, 11 |
| Spellbooks ([Spellbook.c:1194](../MoM/src/Spellbook.c#L1194), 1300, 1822, 2089) | four parchment / blue ranges | 2-3 |

198 is what the game uses for "pulsing red": negative income on the summary window, the active combat unit's outline (`Replace_Color(…, 1, 198)` at [Combat.c:6247](../MoM/src/Combat.c#L6247)), and in the spellbooks a highlighted entry.

**[Rotate_Palette_Colors(first, count, shift)](../MoX/src/Fonts.c#L2949).** The notify boxes' color slide rotates 244-254 or 247-254 ([GENDRAW.c:1203](../MoX/src/GENDRAW.c#L1203)); the lair confirm box rotates 247-254 ([Lair.c:1100](../MoM/src/Lair.c#L1100)).

**Whole-palette effects:**
- [Cycle_Palette(percent)](../MoX/src/Fonts.c#L2768) fades the flagged colors toward black; `Fade_Out()` / `Fade_In()` step it by 25.
- [Tint_Palette()](../MoX/src/Fonts.c#L2857) flashes the screen toward a color ([Spells131.c:1009](../MoM/src/Spells131.c#L1009)).


## Recoloring pictures

| Function | Color argument | Effect |
|---|---|---|
| [Replace_Color(pict, old, new)](../MoX/src/FLIC_Draw.c#L4435) | two indices | exact swap (banner shades 214-218 → owner's banner) |
| [Replace_Color_All(pict, c)](../MoX/src/FLIC_Draw.c#L1045) | index | every non-zero pixel becomes c (233: ghost) |
| [Transparent_Color_Range(pict, a, b)](../MoX/src/FLIC_Draw.c#L2251) | range | a..b become 0 |
| [Gray_Scale_Bitmap(pict, base)](../MoX/src/FLIC_Draw.c#L4724) | first of a 16-color ramp | pixel → `base + intensity (0-15)` |
| [Inverse_Gray_Scale_Bitmap(pict, top)](../MoX/src/FLIC_Draw.c#L4790) | last of an 8-color ramp | pixel → `top - intensity (0-7)` |
| [Outline_Bitmap_Pixels(pict, c)](../MoX/src/FLIC_Draw.c#L2652) | index | one-pixel outline in c |
| [Bitmap_Aura_Pixels(pict, c, list)](../MoX/src/FLIC_Draw.c#L2849) | marker + 8 colors | recolors marker c from the list |

Combat figure effects (`Combat_Figure_Effect()`, [Combat.c:6259](../MoM/src/Combat.c#L6259)) are recipes built from these:
- **Black Sleep:** `Transparent_Color_Range(232, 232)`, then `Gray_Scale_Bitmap(ST_BLACK)`, which maps into the 1-16 gray ramp.
- **Effect 2:** `Inverse_Gray_Scale_Bitmap(104)`, which maps into the blue ramp 97-104.
- **Warp Creature:** `Inverse_Gray_Scale_Bitmap(40)`, which maps into 33-40, the end of the rose ramp and the start of the red one.
- **Invisible, revealed:** `Replace_Color_All(233)`, the ghost.
- **Invisible, hidden:** `Transparent_Color_Range(1, 228)` and `Transparent_Color_Range(232, 232)`.


## Named constants

All of these are in [MOX_DEF.h](../MoX/src/MOX_DEF.h), in its `Colors` section, unless noted. The section was rewritten on 2026-12-17 (phase 1 of the [naming plan](#naming-plan)); every constant kept its value.

**Palettes:** `PALETTE_EMPERATO` 0 … `PALETTE_LOSE` 6, the numbers `Load_Palette()` takes (see [The palettes](#the-palettes)). No call site uses them yet.

**Engine colors and ranges:**

| Constant | Value | Meaning |
|---|---:|---|
| `ST_TRANSPARENT` | 0 | skipped when a picture is drawn |
| `ST_BLACK` | 1 | |
| `LAST_SHARED_COLOR` | 223 | 0-223 are the loaded palette's shared colors |
| `FIRST_SCREEN_COLOR`, `NUM_SCREEN_COLORS` | 224, 32 | the screen colors |
| `ST_REMAP_COLOR` | 232 | first glass color |
| `NUM_GLASS_BLOCKS` | 24 | |
| `CYCLING_COLOR` | 198 | |
| `NOTIFY_COLOR_SLIDE_1_FIRST` / `_COUNT` | 244, 11 | |
| `NOTIFY_COLOR_SLIDE_2_FIRST` / `_COUNT` | 247, 8 | |
| `REMAP_THRESHOLD` | 21 | `Find_Closest_Color()` |
| `ST_DARK` | 3 | a `Gradient_Fill()` fill type (darken through block 0), not a color; used by `DARKEN_SCREEN()` |

**Glass blocks:** `enum e_GLASS_BLOCK`, named `gb_<blend color>_<percent>` from the recipe: `gb_Black_50` 0, `gb_White_25` 1 (the ghost), … `gb_Red_50` 22, `gb_None` 23. Blocks 17 and 19 repeat the recipes of 3 and 2, so they are `gb_White_60_2` and `gb_White_40_2`.

**EMPERATO ramps:** `PAL_GRAY` 1, `PAL_BROWN` 16, `PAL_ROSE` 32 … `PAL_BRIGHT_BLUE` 219: one constant per ramp, 31 in all, as in the [ramp table](#the-main-game-palette-emperato-0-223). How to read `ramp + step` is under [Reading a ramp + step](#reading-a-ramp--step).

**EMPERATO font color sets:** `enum e_FONT_COLOR_SET`: `fcs_White` 0, `fcs_Black` 1, `fcs_Red` 2, `fcs_Blue_Gray` 3, `fcs_Gold` 4, `fcs_Gold_Tan` 5, `fcs_Dark_Red` 6, `fcs_Light_Brown` 8, `fcs_Steel_Blue` 9, `fcs_Blue_Violet` 10, `fcs_Teal` 11, `fcs_Custom` 15. The empty sets 7 and 12-14 have no name.

**EMPERATO colors by use**, now defined from the ramps:
- `ST_LIGHT_GRAY` (`PAL_GRAY + 6`), `ST_GRAY` (`+ 7`), `ST_WHITE` (`+ 14`), `ST_BROWN` (`PAL_BROWN + 0`), `ST_GREEN` (`PAL_GREEN_GRAY + 4`);
- `MINIMAP_MARK_COLOR`, `REDUCED_MAP_BOX_COLOR`, `DAMAGE_BAR_*`, `ROAD_BUILD_*`, the realm colors (`SORCERY_BLUE` …), `BANNER_COLOR_BLUE` … `_YELLOW`;
- `NEUTRAL_PLAYER_BANNER_COLOR` (`PAL_TAN + 2`), `BANNER_REMAP_COLOR_BASE` (`PAL_BRIGHT_GREEN`), `NEUTRAL_CITY_REMAP_COLOR_BASE` (`PAL_TAN + 3`);
- the value-suffixed banner names still in use (`BANNER_COLOR_BLUE_171`, `BANNER_COLOR_PURPLE_205`, …) and `PAL_GREY_DARK` / `PAL_GREY_LIGHT`.

**Screen colors:** `PAL_TURQUOISE_LIGHT` / `_DARK` / `_DIM` / `_BRIGHT` (244, 248, 251, 255) are the Unit View palette's colors, and are now in their own subsection that says so. They keep their names until phase 2.

**Removed:**
- `ST_LIGHT_MAGENTA` (13 is near white in MoM; it was named from the EGA palette);
- the second `BANNER_COLOR_RED_201` and the two `BANNER_COLOR_YELLOW_211`;
- the unused `BANNER_COLOR_BROWN`, `_BLUE_172`, `_PURPLE_124`, `_YELLOW_212`, `_YELLOW_213`;
- the EGA color list, which does not describe MoM's palette;
- the `Combat_Figure_Effect()` recipe notes, now in [Recoloring pictures](#recoloring-pictures).

**Left as they were:**
- `EXPERIENCE_LEVEL_*` (empty defines, still an open question);
- `COLOR_SET_HIGHLIGHT` / `_SPECIAL` in [Fonts.h](../MoX/src/Fonts.h), which are values of `current_color_set`, not set numbers, and are unused;
- `FON_COLOR_SET_COUNT` in [STU_FON.h](../STU/src/STU_FON.h).


## Naming plan

Four kinds of constant, each named for what it is:

1. **Engine ranges and glass blocks** (MoX).
2. **EMPERATO ramps:** one constant per ramp start, written at a call site as ramp + step.
3. **Colors by use**, defined from the ramps (`#define DAMAGE_BAR_GREEN (PAL_BRIGHT_GREEN + 3)`), so both the value and its meaning are visible.
4. **Screen colors** (224-255): named per screen, in that screen's code, because the index means a different color on each screen (`#define ARMYLIST_TEXT_OUTLINE 231`).

Phases:
- **Phase 1, done:** the headers.
- **Phase 2:**
  - replace the literal colors at the call sites, about 700 in MoM/src plus the MoX ones;
  - use `PALETTE_*` in the `Load_Palette()` calls;
  - replace the value-suffixed `BANNER_COLOR_*_nnn` and `PAL_GREY_*` names with ramp expressions;
  - rename `PAL_TURQUOISE_*` as Unit View screen colors;
  - name the other screens' 224-255 colors.

Replacing an OG literal with a constant of the same value is naming, not a change to the asm, so it needs no `CLAUDE` marker. Check the argument's meaning at each site: `Gradient_Fill()` and `Tint_Fill()` take a glass block number, `Set_Font_Style*()` takes font color set numbers, `Vanish_Bitmap()` takes a percent. None of those is a color.

### Reading a ramp + step

The step is the shade's place in its ramp: the first shade is + 0. It is not a percent. The ramp's comment in the header gives its length and which way it runs:

- **Most ramps run light to dark**, so a bigger step is darker. `PAL_RED + 0` (40) is the lightest red and `PAL_RED + 7` (47) the darkest.
- **Gray and brown run dark to light.** `PAL_GRAY + 0` (1) is near black and `PAL_GRAY + 14` (15) is white.

The steps are even enough to read as "a bit darker" each time, but they are not equal. Here is the brightness of each shade (luma, 0-100), measured from EMPERATO:

| Ramp | + 0 | + 1 | + 2 | + 3 | + 4 | + 5 | + 6 | + 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `PAL_RED` | 81 | 66 | 55 | 43 | 32 | 24 | 15 | 9 |
| `PAL_GREEN` | 86 | 74 | 63 | 52 | 42 | 33 | 24 | 16 |
| `PAL_BLUE` | 78 | 63 | 49 | 37 | 26 | 18 | 10 | 4 |
| `PAL_FIRE` | 92 | 87 | 78 | 71 | 59 | 31 | 18 | 10 |
| `PAL_BRIGHT_GREEN` | 87 | 72 | 44 | 38 | 29 | | | |
| `PAL_GRAY` (first 8 of 15) | 2 | 12 | 20 | 26 | 33 | 39 | 47 | 53 |

So in an 8-shade ramp each step is roughly 10-15 points darker, and + 3 or + 4 is the middle of the ramp. Fire and ice also change hue along the ramp; their header comments list the hues.


## Other color notes

These older notes cover the same ground. Proposed consolidation: what each one holds, what this doc now covers, and what to do with it. Nothing has been moved or deleted yet.

| Note | What it holds | Covered here | Proposal |
|---|---|---|---|
| [VGA-Colors.md](VGA-Colors.md) | the default EGA 16-color palette | the warning that MoM's 0-15 is a gray ramp, not EGA | delete: it does not describe MoM |
| [MoM-ColorMap.md](MoM-ColorMap.md) | early notes on 0 / 224-255 / 232+, the remap recipe, banner replacement (214-218, towers 224-228), Army List colors (outline 231, alias 236) | all of it: ranges, glass, banners, screen colors | delete |
| [MoX-Palette.md](MoX-Palette.md) | `Load_Font_File()` / `Load_Palette()` allocations | [Palette entry layout](#palette-entry-layout) | delete, or keep only as a pointer here |
| [MoX-Palette_ColorMap.md](MoX-Palette_ColorMap.md) | `Draw_Unit_StatFig()` banner remap, the `banner_remap_colors` table, invisibility recipe, the `Create_Remap_Palette()` derivation, old drake178/MoO2 name notes | the facts (banners, glass blocks, recipes); the old names are not kept, per the reference-comment rule | delete |
| [MoX-PaletteRemap.md](MoX-PaletteRemap.md) | working notes on the blend math in `Create_Remap_Palette()` / `Find_Closest_Color()`, with a 1oom comparison | the rules (percent 0 / 100 / blend, threshold, flagged colors only) | keep the fixed-point walk-through if it is still wanted, otherwise delete; the code comments now carry the rules |
| [Rasm-PaletteManipulation.md](Rasm-PaletteManipulation.md) | the same blend math, worked in numbers, with the 1oom version | as above | merge into MoX-PaletteRemap.md, or delete with it |
| [MoX-Draw-GrayScale.md](MoX-Draw-GrayScale.md) | how `Gray_Scale_Bitmap()` builds its intensity table | the formula and the 1-16 ramp | keep: it is about the drawing code, not about colors; link it from here |
| [STU-MoM-FON_PAL.md](STU-MoM-FON_PAL.md) | the 7 FONTS.LBX palettes by name, `Load_Palette()` code, a plan for exporting palettes to BMP | [The palettes](#the-palettes) | keep only the export plan (it is a tool idea), or move it to the tools docs |
| [font_colors.md](font_colors.md) | a dump of EMPERATO's 16 font color sets in hex | [Font colors](#font-colors), in decimal with names | delete |
| [Set_Font_Colors_15.md](Set_Font_Colors_15.md) | an IDA cross-reference list of `Set_Font_Colors_15()` callers (old drake178 names) | how set 15 works; the list itself is out of date | delete: grep gives the current callers |
| [_Cycle_Palette_Color/](_Cycle_Palette_Color/) | MoO2 debug-symbol locals and Gemini's translations of `Cycle_Palette_Color()` / `Update_Cycle()` from the asm, plus SDL2 notes | what the two functions do and who calls them | delete: both functions are reconstructed in [Fonts.c](../MoX/src/Fonts.c#L2399) |
| [_palette_remap_blocks/](_palette_remap_blocks/) | debug dumps (about 17,000 lines) of the glass tables before and after a fix, from the old STU-MoM_Rasm build, and the 24 recipes | the recipes, in the [glass table](#glass-colors-remap-blocks-232-255) | delete: the dumps were for one past bug, and git keeps them |


## Appendix: EMPERATO 0-223

Ramp names as in the [ramp table](#the-main-game-palette-emperato-0-223); step is the offset from the ramp's first index.

| idx | hex | RGB (0-63) | ramp | step |
|---:|---|---|---|---:|
| 0 | `#000000` | 0,0,0 | transparent | 0 |
| 1 | `#080404` | 2,1,1 | gray | 0 |
| 2 | `#241C18` | 9,7,6 | gray | 1 |
| 3 | `#38302C` | 14,12,11 | gray | 2 |
| 4 | `#48403C` | 18,16,15 | gray | 3 |
| 5 | `#59504C` | 22,20,19 | gray | 4 |
| 6 | `#69615D` | 26,24,23 | gray | 5 |
| 7 | `#7D7571` | 31,29,28 | gray | 6 |
| 8 | `#8D8581` | 35,33,32 | gray | 7 |
| 9 | `#9D9591` | 39,37,36 | gray | 8 |
| 10 | `#AEA5A1` | 43,41,40 | gray | 9 |
| 11 | `#C2BAB6` | 48,46,45 | gray | 10 |
| 12 | `#D2CAC6` | 52,50,49 | gray | 11 |
| 13 | `#E2DAD6` | 56,54,53 | gray | 12 |
| 14 | `#F2EAE6` | 60,58,57 | gray | 13 |
| 15 | `#FFFFFF` | 63,63,63 | gray | 14 |
| 16 | `#38201C` | 14,8,7 | brown | 0 |
| 17 | `#402C24` | 16,11,9 | brown | 1 |
| 18 | `#48342C` | 18,13,11 | brown | 2 |
| 19 | `#503C30` | 20,15,12 | brown | 3 |
| 20 | `#594034` | 22,16,13 | brown | 4 |
| 21 | `#5D4438` | 23,17,14 | brown | 5 |
| 22 | `#61483C` | 24,18,15 | brown | 6 |
| 23 | `#654C3C` | 25,19,15 | brown | 7 |
| 24 | `#695040` | 26,20,16 | brown | 8 |
| 25 | `#715544` | 28,21,17 | brown | 9 |
| 26 | `#795D4C` | 30,23,19 | brown | 10 |
| 27 | `#816550` | 32,25,20 | brown | 11 |
| 28 | `#8D7159` | 35,28,22 | brown | 12 |
| 29 | `#95755D` | 37,29,23 | brown | 13 |
| 30 | `#9D7D65` | 39,31,25 | brown | 14 |
| 31 | `#A58569` | 41,33,26 | brown | 15 |
| 32 | `#EEC2D6` | 59,48,53 | rose | 0 |
| 33 | `#D699B6` | 53,38,45 | rose | 1 |
| 34 | `#BE7595` | 47,29,37 | rose | 2 |
| 35 | `#A5557D` | 41,21,31 | rose | 3 |
| 36 | `#8D3861` | 35,14,24 | rose | 4 |
| 37 | `#75244C` | 29,9,19 | rose | 5 |
| 38 | `#5D1034` | 23,4,13 | rose | 6 |
| 39 | `#440420` | 17,1,8 | rose | 7 |
| 40 | `#EEC2C2` | 59,48,48 | red | 0 |
| 41 | `#D69595` | 53,37,37 | red | 1 |
| 42 | `#BE7575` | 47,29,29 | red | 2 |
| 43 | `#A55555` | 41,21,21 | red | 3 |
| 44 | `#8D3838` | 35,14,14 | red | 4 |
| 45 | `#752424` | 29,9,9 | red | 5 |
| 46 | `#5D1010` | 23,4,4 | red | 6 |
| 47 | `#440404` | 17,1,1 | red | 7 |
| 48 | `#EED6C2` | 59,53,48 | tan | 0 |
| 49 | `#D6B699` | 53,45,38 | tan | 1 |
| 50 | `#BE9975` | 47,38,29 | tan | 2 |
| 51 | `#A57D55` | 41,31,21 | tan | 3 |
| 52 | `#8D6138` | 35,24,14 | tan | 4 |
| 53 | `#754C24` | 29,19,9 | tan | 5 |
| 54 | `#5D3410` | 23,13,4 | tan | 6 |
| 55 | `#442404` | 17,9,1 | tan | 7 |
| 56 | `#EEEEC2` | 59,59,48 | olive | 0 |
| 57 | `#D6D695` | 53,53,37 | olive | 1 |
| 58 | `#BEBE75` | 47,47,29 | olive | 2 |
| 59 | `#A5A555` | 41,41,21 | olive | 3 |
| 60 | `#8D8D38` | 35,35,14 | olive | 4 |
| 61 | `#757524` | 29,29,9 | olive | 5 |
| 62 | `#5D5D10` | 23,23,4 | olive | 6 |
| 63 | `#444404` | 17,17,1 | olive | 7 |
| 64 | `#D6EEBE` | 53,59,47 | lime | 0 |
| 65 | `#BAD699` | 46,53,38 | lime | 1 |
| 66 | `#99BE75` | 38,47,29 | lime | 2 |
| 67 | `#7DA555` | 31,41,21 | lime | 3 |
| 68 | `#618D38` | 24,35,14 | lime | 4 |
| 69 | `#4C7524` | 19,29,9 | lime | 5 |
| 70 | `#385D10` | 14,23,4 | lime | 6 |
| 71 | `#244404` | 9,17,1 | lime | 7 |
| 72 | `#C2EEC2` | 48,59,48 | green | 0 |
| 73 | `#99D699` | 38,53,38 | green | 1 |
| 74 | `#75BE75` | 29,47,29 | green | 2 |
| 75 | `#55A555` | 21,41,21 | green | 3 |
| 76 | `#388D38` | 14,35,14 | green | 4 |
| 77 | `#247524` | 9,29,9 | green | 5 |
| 78 | `#105D10` | 4,23,4 | green | 6 |
| 79 | `#044404` | 1,17,1 | green | 7 |
| 80 | `#C2EEDA` | 48,59,54 | sea green | 0 |
| 81 | `#99D6BA` | 38,53,46 | sea green | 1 |
| 82 | `#75BE99` | 29,47,38 | sea green | 2 |
| 83 | `#55A57D` | 21,41,31 | sea green | 3 |
| 84 | `#388D61` | 14,35,24 | sea green | 4 |
| 85 | `#24754C` | 9,29,19 | sea green | 5 |
| 86 | `#105D38` | 4,23,14 | sea green | 6 |
| 87 | `#044424` | 1,17,9 | sea green | 7 |
| 88 | `#F6C2A1` | 61,48,40 | flesh | 0 |
| 89 | `#E2A185` | 56,40,33 | flesh | 1 |
| 90 | `#CE856D` | 51,33,27 | flesh | 2 |
| 91 | `#CA8D69` | 50,35,26 | flesh | 3 |
| 92 | `#AA7955` | 42,30,21 | flesh | 4 |
| 93 | `#99694C` | 38,26,19 | flesh | 5 |
| 94 | `#8D6144` | 35,24,17 | flesh | 6 |
| 95 | `#7D503C` | 31,20,15 | flesh | 7 |
| 96 | `#C2DAEE` | 48,54,59 | sky blue | 0 |
| 97 | `#95B6D6` | 37,45,53 | sky blue | 1 |
| 98 | `#7199BE` | 28,38,47 | sky blue | 2 |
| 99 | `#557DA5` | 21,31,41 | sky blue | 3 |
| 100 | `#38658D` | 14,25,35 | sky blue | 4 |
| 101 | `#244C75` | 9,19,29 | sky blue | 5 |
| 102 | `#10385D` | 4,14,23 | sky blue | 6 |
| 103 | `#042444` | 1,9,17 | sky blue | 7 |
| 104 | `#C2C2EE` | 48,48,59 | blue | 0 |
| 105 | `#9999D6` | 38,38,53 | blue | 1 |
| 106 | `#7575BE` | 29,29,47 | blue | 2 |
| 107 | `#5555A5` | 21,21,41 | blue | 3 |
| 108 | `#3C388D` | 15,14,35 | blue | 4 |
| 109 | `#242475` | 9,9,29 | blue | 5 |
| 110 | `#10105D` | 4,4,23 | blue | 6 |
| 111 | `#040444` | 1,1,17 | blue | 7 |
| 112 | `#DAC2EE` | 54,48,59 | violet | 0 |
| 113 | `#BA99D6` | 46,38,53 | violet | 1 |
| 114 | `#9975BE` | 38,29,47 | violet | 2 |
| 115 | `#7D55A5` | 31,21,41 | violet | 3 |
| 116 | `#61388D` | 24,14,35 | violet | 4 |
| 117 | `#4C2475` | 19,9,29 | violet | 5 |
| 118 | `#38105D` | 14,4,23 | violet | 6 |
| 119 | `#240444` | 9,1,17 | violet | 7 |
| 120 | `#EEC2EE` | 59,48,59 | purple | 0 |
| 121 | `#D699D6` | 53,38,53 | purple | 1 |
| 122 | `#BE75BE` | 47,29,47 | purple | 2 |
| 123 | `#A555A5` | 41,21,41 | purple | 3 |
| 124 | `#8D388D` | 35,14,35 | purple | 4 |
| 125 | `#752475` | 29,9,29 | purple | 5 |
| 126 | `#5D105D` | 23,4,23 | purple | 6 |
| 127 | `#440444` | 17,1,17 | purple | 7 |
| 128 | `#DAD2D2` | 54,52,52 | rose gray | 0 |
| 129 | `#C2B2B2` | 48,44,44 | rose gray | 1 |
| 130 | `#A59191` | 41,36,36 | rose gray | 2 |
| 131 | `#8D7575` | 35,29,29 | rose gray | 3 |
| 132 | `#795D5D` | 30,23,23 | rose gray | 4 |
| 133 | `#694C4C` | 26,19,19 | rose gray | 5 |
| 134 | `#5D3C3C` | 23,15,15 | rose gray | 6 |
| 135 | `#482C2C` | 18,11,11 | rose gray | 7 |
| 136 | `#D2DAD2` | 52,54,52 | green gray | 0 |
| 137 | `#B2C2B2` | 44,48,44 | green gray | 1 |
| 138 | `#91A591` | 36,41,36 | green gray | 2 |
| 139 | `#758D75` | 29,35,29 | green gray | 3 |
| 140 | `#5D795D` | 23,30,23 | green gray | 4 |
| 141 | `#4C694C` | 19,26,19 | green gray | 5 |
| 142 | `#3C5D3C` | 15,23,15 | green gray | 6 |
| 143 | `#2C482C` | 11,18,11 | green gray | 7 |
| 144 | `#CACAD6` | 50,50,53 | blue gray | 0 |
| 145 | `#B2B2C2` | 44,44,48 | blue gray | 1 |
| 146 | `#9191A5` | 36,36,41 | blue gray | 2 |
| 147 | `#75758D` | 29,29,35 | blue gray | 3 |
| 148 | `#5D5D79` | 23,23,30 | blue gray | 4 |
| 149 | `#4C4C69` | 19,19,26 | blue gray | 5 |
| 150 | `#3C3C5D` | 15,15,23 | blue gray | 6 |
| 151 | `#2C2C48` | 11,11,18 | blue gray | 7 |
| 152 | `#DADEEE` | 54,55,59 | steel blue | 0 |
| 153 | `#CACEDE` | 50,51,55 | steel blue | 1 |
| 154 | `#BAC2D6` | 46,48,53 | steel blue | 2 |
| 155 | `#AABACE` | 42,46,51 | steel blue | 3 |
| 156 | `#9DB2CE` | 39,44,51 | steel blue | 4 |
| 157 | `#95AECE` | 37,43,51 | steel blue | 5 |
| 158 | `#89A5CE` | 34,41,51 | steel blue | 6 |
| 159 | `#8995DE` | 34,37,55 | steel blue | 7 |
| 160 | `#FFF291` | 63,60,36 | fire | 0 |
| 161 | `#FFE661` | 63,57,24 | fire | 1 |
| 162 | `#FFCA24` | 63,50,9 | fire | 2 |
| 163 | `#FFAE0C` | 63,43,3 | fire | 3 |
| 164 | `#FF7910` | 63,30,4 | fire | 4 |
| 165 | `#D21C00` | 52,7,0 | fire | 5 |
| 166 | `#990000` | 38,0,0 | fire | 6 |
| 167 | `#590000` | 22,0,0 | fire | 7 |
| 168 | `#91F2FF` | 36,60,63 | ice | 0 |
| 169 | `#61E6FF` | 24,57,63 | ice | 1 |
| 170 | `#24CAFF` | 9,50,63 | ice | 2 |
| 171 | `#0CAEFF` | 3,43,63 | ice | 3 |
| 172 | `#1079FF` | 4,30,63 | ice | 4 |
| 173 | `#001CD2` | 0,7,52 | ice | 5 |
| 174 | `#000099` | 0,0,38 | ice | 6 |
| 175 | `#000059` | 0,0,22 | ice | 7 |
| 176 | `#FFCA65` | 63,50,25 | gold | 0 |
| 177 | `#FFB62C` | 63,45,11 | gold | 1 |
| 178 | `#EEA524` | 59,41,9 | gold | 2 |
| 179 | `#DE951C` | 55,37,7 | gold | 3 |
| 180 | `#CE8918` | 51,34,6 | gold | 4 |
| 181 | `#BE7D14` | 47,31,5 | gold | 5 |
| 182 | `#A56D1C` | 41,27,7 | gold | 6 |
| 183 | `#8D6124` | 35,24,9 | gold | 7 |
| 184 | `#795524` | 30,21,9 | gold | 8 |
| 185 | `#614424` | 24,17,9 | gold | 9 |
| 186 | `#483824` | 18,14,9 | gold | 10 |
| 187 | `#34281C` | 13,10,7 | gold | 11 |
| 188 | `#916934` | 36,26,13 | wood | 0 |
| 189 | `#91652C` | 36,25,11 | wood | 1 |
| 190 | `#956D34` | 37,27,13 | wood | 2 |
| 191 | `#957140` | 37,28,16 | wood | 3 |
| 192 | `#8D5D24` | 35,23,9 | wood | 4 |
| 193 | `#91652C` | 36,25,11 | wood | 5 |
| 194 | `#916930` | 36,26,12 | wood | 6 |
| 195 | `#99794C` | 38,30,19 | wood | 7 |
| 196 | `#613C2C` | 24,15,11 | wood | 8 |
| 197 | `#55A5A5` | 21,41,41 | teal | 0 |
| 198 | `#C20000` | 48,0,0 | cycling red | 0 |
| 199 | `#FF89E2` | 63,34,56 | pink | 0 |
| 200 | `#FF5985` | 63,22,33 | bright red | 0 |
| 201 | `#F6000C` | 61,0,3 | bright red | 1 |
| 202 | `#D60000` | 53,0,0 | bright red | 2 |
| 203 | `#AE0000` | 43,0,0 | bright red | 3 |
| 204 | `#EAAAFF` | 58,42,63 | bright violet | 0 |
| 205 | `#E27DFF` | 56,31,63 | bright violet | 1 |
| 206 | `#D23CFF` | 52,15,63 | bright violet | 2 |
| 207 | `#C600FF` | 49,0,63 | bright violet | 3 |
| 208 | `#9100BE` | 36,0,47 | bright violet | 4 |
| 209 | `#FFF67D` | 63,61,31 | bright yellow | 0 |
| 210 | `#FFE600` | 63,57,0 | bright yellow | 1 |
| 211 | `#E6D200` | 57,52,0 | bright yellow | 2 |
| 212 | `#A59900` | 41,38,0 | bright yellow | 3 |
| 213 | `#655900` | 25,22,0 | bright yellow | 4 |
| 214 | `#AEFFAA` | 43,63,42 | bright green | 0 |
| 215 | `#75E671` | 29,57,28 | bright green | 1 |
| 216 | `#00BE00` | 0,47,0 | bright green | 2 |
| 217 | `#00A500` | 0,41,0 | bright green | 3 |
| 218 | `#007D00` | 0,31,0 | bright green | 4 |
| 219 | `#AEAAFF` | 43,42,63 | bright blue | 0 |
| 220 | `#817DFF` | 32,31,63 | bright blue | 1 |
| 221 | `#0000FF` | 0,0,63 | bright blue | 2 |
| 222 | `#0000BE` | 0,0,47 | bright blue | 3 |
| 223 | `#00007D` | 0,0,31 | bright blue | 4 |
