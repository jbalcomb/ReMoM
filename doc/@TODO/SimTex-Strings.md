## Status (updated 2026-12-21)

**The earlier recommendation below ("Put the literal in the call, as SimTex did") is superseded and wrong for ReMoM.** The claim at the bottom (*"I checked the conversion is safe: nothing in ReMoM writes into these strings or takes their sizeof"*) missed multiple in-place string writers in [MoX/src/](../../MoX/src/).

**ReMoM's rule (see [AGENTS.md](../../AGENTS.md)):** strings used by game code are writable module-level `char[]` arrays, one per string per module, declared under their `dseg` address — never literals at the call site.

### In-place string writers found in [MoX/src/](../../MoX/src/)

1. **`Strip_File_Extension()`** ([LBX_Load.c:767-776](../../MoX/src/LBX_Load.c#L767-L776)) — upper-cases and truncates at `'.'` in place. Reached by `Farload_Library()`, `Farload_Library_Data()`, `Farload_Data_Static()`, `Open_Farload_Entry()`, and `Load_LBX_Into_EMM()` ([EMS.c:244](../../MoX/src/EMS/EMS.c#L244), called by `Load_LBX_Into_Reserved_EMM()`).
2. **`Mark_Paragraph()` / `Remove_Paragraph_Marks()`** ([paragrph.c:640](../../MoX/src/paragrph.c#L640), [paragrph.c:792-804](../../MoX/src/paragrph.c#L792-L804)) — overwrites `' '` with `0x15`, then writes `0x20` back. Reached by `Print_Paragraph()`, `Clipped_Print_Paragraph()`, `Add_Paragraph_Fields()`, **`Get_Paragraph_Max_Height()`**, **`Get_Paragraph_Max_Width()`**, and `Print_Paragraph_To_Bitmap()`. Notably, `Confirmation_Box()` ([GENDRAW.c:350-377](../../MoX/src/GENDRAW.c#L350-L377)) passes its `text_string` directly to `Get_Paragraph_Max_Height()` and `Print_Paragraph()` without copying it first.
3. **`Trim()`** ([Fonts.c:1204-1228](../../MoX/src/Fonts.c#L1204-L1228)) — `memmove()` + writes `'\0'`.
4. **`String_To_Upper()` / `String_To_Lower()`** ([Util.c:171-199](../../MoX/src/Util.c#L171-L199)) — case-converts in place.

*(Note: because MSVC Release, GCC, and Clang place string literals in read-only memory, calling any of the above on a literal crashes. Even measuring text via `Get_Paragraph_Max_Height()` or `Get_Paragraph_Max_Width()` mutates its input.)*

### Watch out for BCC `-d` tail-merging when declaring `char[]` arrays

- `"MAINSCR"` in `MGC seg001` was tail-merged with `hotkey_N` (`'N', 0`) to form `"MAINSCRN"` — copying just `"MAINSCR"` into a standalone `char[]` breaks loading `MAINSCRN.LBX`.
- `&str_TaxPerPopulation[19]` in `AdvsrScr.c` reused the trailing `' ', 0` of `" Tax Per Population "` — give standalone strings like `" "` their own `char[]` array instead of indexing into another string.

---

## Original investigation (kept for historical context)

Q: Could SimTex have used manifest constants for its in-code strings, rather than string literals?
A: 



I'll check what ReMoM does with strings now and what the OG data segment shows, then look at the period sources.

I'm checking whether the string literals in the OG data segment are shared tails of longer strings, which would mean BCC 3.1 emitted literals rather than named arrays.

Confirmed that BCC 3.1 with -d pools a module's literals at the end of its data and shares tails,
 so the original game passed literals at the call sites rather than named arrays.

Next I'm checking cross-module consistency and what the MoO2 material shows.

SimTex already stores its long text (help, diplomacy, spells, buildings, events, messages and item names) in data files. I'm checking next whether the strings repeated across several places are consistent enough to justify a shared header.



I have to take back what I said last time: SimTex didn't use a strings header. MoM's short strings were typed by hand at each call site, so Newgame_Screen_0_Draw's option names were most likely typed into the function too.

What MoM's compiled strings show about SimTex's style
They wrote literals in the calls, not named string arrays. I tested this with BCC 3.1:

It puts all of a file's string literals in one block after its other data, in the order the code first uses them.
With -d it lets a short literal reuse the end of a longer one.
NEWGAME and the settings screen both have that layout, with shared endings. " picks" is the end of "You have already made all your picks", and "" is the closing zero of "WIZARDS.EXE". A named char x[] = "..." gets its own storage and never shares. So ReMoM's char cnst_Wiz_Select[] = "Select Wizard"; at NewGame.c:1003 is not the original form; Print_Centered(242, 1, "Select Wizard") is.

They typed them by hand. A shared #define would give identical bytes everywhere, and these aren't:

One LBX file name is spelled SPECFX, Specfx and specfx inside a single WIZARDS overlay, and SpEcFx in another.
hlpentry and hlpentry.lbx both appear.
NEWGAME has two local tables of realm names, in two different functions, in two different orders. Those are the same kind of table as the option names.
Long text went in data files: HELP.LBX (1.7 MB), DIPLOMSG, DESC, BUILDESC, EVENTMSG, MESSAGE and ITEMDATA.

By MoO2 they had changed approach. SimTex's own MoO2 function names include:

Set_Mox_Language and Load_Mox_Global_Strings in MOX2.C
Load_E_Strings in ESTRINGS.C
Load_Russ_Strings in RUSS.C
That means strings loaded when the game runs, with a language setting. The files named after people (ERIC.C, RUSS.C) hint that the strings were split by programmer. I couldn't see what those functions load, because there's no MoO2 game data on disk.

Side result: 
Devel-Borland-Codegen-Test.md says -d can't be checked from the asm. 
It can: without -d, BCC 3.1 never shares endings (I compiled it both ways), and the OG does share them.

How other projects did it
id Software used #define headers, chosen when compiling.
Wolfenstein 3D's FOREIGN.H has entries like STR_NG "New Game" and STR_SD "Sound".
Doom's d_englsh.h has entries like GOTARMOR and PD_BLUEK. Its dstrings.h includes d_french.h or d_englsh.h depending on #ifdef FRENCH, so each language needed its own EXE.
Wolf3D's two-letter names are exactly the "chase down the name" problem you want to avoid.
SimTex's MoO2 loaded string tables at run time, as above.
## Superseded recommendation (do not follow — kept for context)

The original note below proposed putting string literals directly in calls. **Do not do this in ReMoM:** follow [AGENTS.md](../../AGENTS.md) (module-level `char[]` arrays) instead, for safety with the in-place writers listed at the top of this file and for easier modding later.

- ~~Put the literal in the call, as SimTex did, and skip the header.~~ (Unsafe against `Strip_File_Extension()`, `Mark_Paragraph()` / `Remove_Paragraph_Marks()`, `Trim()`, and `String_To_Upper()` / `String_To_Lower()` in modern Release builds unless those APIs copy to scratch buffers and enforce `const char *`.)
- ~~Nothing in ReMoM writes into these strings or takes their sizeof.~~ (False — see the four [MoX/src/](../../MoX/src/) writers listed above.)
- One point from the original note still holds: **escape control bytes as octal** (`"\035Q"`, not `"\x1D..."`, because `\x` greedily consumes following hex digits).

The compiler test is C:/Users/jbalcomb/AppData/Local/Temp/claude/c00932cd21261fca/b8775e42-472b-43e5-a9eb-08f89368ed55/scratchpad/bcc9/LIT.C.
