# Unit notes: `game/Unk7F1C8B04.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F1C84DC.cpp split into six files (in-game menu screens, AInGameMainMenuState)

<!-- archive: L13818-L13848 -->
- **game/Unk7F1C8B04.cpp** (NonMatching, 10 of 12) and
  **game/Unk7F1C9628.cpp** (Matching): the message screens. TUnk7F1C8B04
  (0x39C bytes) keeps the opening command at 0x124 and its text at 0x134
  (300 characters); TUnk7F1C9628 fills the text from the command (4: text
  1000 with the player number, 6: text 1001). Matching details:
  - `.rodata`: file 3 has `"bad_alloc"`, the menu header's 4-byte `L""`
    in its padding, then the `[ERROR]` text and the floats with no `""`:
    include `game/TUnk7F1C84DC.h` and then `toshi/TSkeleton.h` (not
    `TRenderName.h`, whose `""` lands after the error text). File 4 has
    only `"bad_alloc"` (its `L""` hides in the padding).
  - The text box's text element is reached through an inline
    `TUnk7F038DD8::GetText()` pointer: the original calls its
    `GetDimensions` through the vtable and stores the layout width's flag
    first. The box colours are locals set at the top (saved registers).
  - `IsA` through `TObject::IsA` (class address in a saved register);
    Unk06's two tests are nested `if`s.
  - Left: Unk07 copies the command for the new screen with the words in a
    different order (loads 0, C, 8, 4 in the original); Unk7F1C9470 copies
    the last queued command through two temporaries (frame 0x58, one copy
    stored twice) that no form tried gives.
  - Signatures fixed on the way (both units NonMatching, no function got
    worse): `TUnk801956B4::Unk7F02E498/E58C/E7E8` take the command by value
    (the callers copy it; mangled `G11TUnkCommand`),
    `TUnk801956A0::Unk7F027E24` takes an unused first int (the menu passes
    the command's second word in r4, the function reads r5),
    `TUnk7F1CAEC0::Unk07` takes the `void *` its caller passes, and
    ACamera.h's TUnk7F038C88 slot 16 is `SetEnabled(TBOOL)`.
  - `TUnk7F02F0BCArray::IsEmpty`/`Back` are fn_7F006238/fn_7F006248 (inline
    accessors kept out of line in AApplication's unit); `ClearCommand`
    moved to TUnk801956A0.h.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20683-L20687 -->
- `game/Unk7F1C8B04.cpp` `Unk07` (5 off: the copy order of the
  `TUnkCommand` passed by value) and `Unk7F1C9470` (103 vs 110: the
  original has one more 16-byte temporary; `(TUnkCommand)Back()` goes to
  a temporary, then `oNext`, then another copy of `oNext`, then the
  argument copy).

