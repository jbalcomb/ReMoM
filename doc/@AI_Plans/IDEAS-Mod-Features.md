# Ideas for the ReMoM mod

Features the original 1.31 doesn't have, which players have asked for or we want. They belong in a mod, never in the engine: the base game stays faithful to the asm. Each entry says where the idea came from, what the original does, and where a mod would hook in.

## Highlight the target square when placing a combat summon

- **Asked for in:** GitHub issue #32.
- **What OG 1.31 does:** nothing. When you place a summon, the only feedback is the animated cast cursor, or the red cross on the wrong half of the field.
  - The square highlight is drawn by `Combat_Screen_Map_Draw` (WZD ovr153), when `frame_scanned_flag` is set for the square under the cursor.
  - While a spell target is being picked, only `Combat_Screen_Assign_Mouse_Images` (WZD o113p01) sets that flag. It sets it only in the branch for a square with a unit on it (`loc_8F5C6`).
  - A summon goes on an empty square, so it never gets the highlight.
- **The mod:** highlight the empty square under the cursor while a summon is being placed, in **light blue**. That's to tell it apart from the highlight you get when moving a unit.
  - The movement highlight isn't a plain colored outline. It's the animated picture `frame_scanned_seg`, set with `Set_Animation_Frame(frame_anim_cycle)`.
  - So "light blue" means one of these:
    - a recolored copy of that picture, made with a remap;
    - an outline drawn around the square with a light-blue palette index.
  - Choose the index from the combat palette once it's on screen; no index has been picked yet.
- **Hook point:** `Combat_Screen_Assign_Mouse_Images`, in the empty-square arms (`loc_8F58E`, `loc_8F5AA`), only when the spell being targeted is a summon. Then the drawing in `Combat_Screen_Map_Draw`.
