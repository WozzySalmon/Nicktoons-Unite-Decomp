# Unit notes: `game/AGoddardSlotSelect.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9641-L9677 -->
- `game/AGoddardSlotSelect.cpp` (was `game/Unk7F1D78B4.cpp`) has its real source
  but stays NonMatching: the constructor, `OnUpdate` and `OnInsertion` differ
  (109/105, 174/189 and 511/513 instructions; all other 14 functions verify).
  The class is the Goddard save-slot selection state: it opens an input map,
  builds a highlight-bar menu over three save records, fills the per-slot
  property records in `OnInsertion`, and steps through the save-slot dialogs
  in `OnUpdate`. The slot records' answer pointer and memory object are set
  by `Unk7F1D7B78` from `AGoddardSaveState`.
  - Its `.rodata` starts with `bad_alloc`, the `[ERROR] ...` string,
    `"FrontEndInputMap"`, `"HighlightBarMenu"`, `"LivesBg"` and the magic
    double used by the int-to-double percentage conversion. The class's
    inline `UnkStripped()` supplies an empty string; a free stripped
    stand-in was removed as not the original's code. One float (1.0f) has
    to be made early in the constructor to come before the menu's 10.0f.
  - The three-slot record uses byte offsets `m_iSlot * 0x3C + 0xC` into
    `TUnk7F240314_C::m_unk00`; writing it as a `TINT` index makes GCC emit
    `slwi`/`subf` instead of the original's `mulli`/`addi`/`lwzx`. The
    records are real 0x3C-byte `TUnk7F240314_CSlot` objects, reached through
    their members; there is no `Words` operator and no type pun.
    `AGoddardSaveState.h` keeps the size-only placeholder for other units.
    Direct member indexing loses `Unk7F1D8778` to register-allocation
    differences (48/48 instructions, 15 differ), so that function is the
    closest form.
  - The constructor is one instruction from the original length (106 vs
    105) but is still blocked by the store of the input map being scheduled
    after the GUI manager load. OnInsertion now has both record
    initialisations (498 vs 513 instructions) but its register allocation
    still differs throughout.
  - Shared headers extended: `TUnkGUIElement` gained its constructor
    `fn_7F2AC23C`; `TUnk8019565C` gained the pointers at 0x2C/0x3C and the
    colour block at 0x3C; `TUnk801956D8` (the other header of the same
    singleton, used by HUD code) gained `m_pRootElement` at 0xCC as its real
    `TUnkGUIElement *`; the letterbox header keeps its `TGUIDisplayContext *`
    untouched (its callback owner is a different object).
    `AGoddardSaveState.h` gained real members proved by the constructors of
    `TUnk7F0147DC` (writes at 0x5C..0x84, size 0x88) and `TUnk7F00F70C`
    (writes at 0xAC/0xB0, size 0xB4).

