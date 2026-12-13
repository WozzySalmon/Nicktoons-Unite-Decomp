# Unit notes: `game/TUnk7F038FFC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Unk7F037D6C.cpp: the animated picture and the menu element base

<!-- archive: L14418-L14428 -->
- `TUnk7F038FFC` (the GUI renderer, game/TUnk7F038FFC.h rewritten from
  the AApplication stand-in: base `TUnk7F2AE894`, the display context at
  0x20 and its sprite shader at 0x24): 14 of 15 functions verify. The
  constructor now takes the `AGUIDisplayContext *` (AApplication passes it
  without the `(TINT)` cast); `TRenderDisplayMode` has its width and height
  ints at 0x0/0x4. `CreateMaterialFromName` keeps the texture in a local
  before `CreateMaterial`; `GetTexture` is `if (p) return p->tex; return
  TNULL;`; `Unk7` and `Unk7F0391F8` need the two scales in locals before
  either store. `SetTransform` is 10 instructions off: the original loads
  the 0.0f and 1.0f constants before the transform's fields (Set, named
  constants and member stores all load them after).

## Unk7F055728: the model manager's visibility pass (fn_7F05A320)

<!-- archive: L17499-L17507 -->
- `game/Unk7F202744.cpp`: the AI editor button's `TUnk7F203068::Tick`
  (fn_7F2032E4) verifies: the pointer position from the GUI screen goes
  through `lbl_80196140->GetUnk00()->Unk7F0391F8`, then the element's
  translation comes out with `T2GUITransform::GetTranslation(vPoint)` into
  the point vector itself (`vPoint.Set(fX, fY)` after the subtraction), and
  the press state is a `switch` (case 0 / case 1). It needed
  game/TUnk7F038FFC.h: a missing class definition only shows as
  "ProDG 3.7 failed:" in fncmp (the error is lost among the unit's
  warnings; compile by hand to see it).

## Unk7F037D6C split into eleven files

<!-- archive: L20460-L20468 -->
- `Unk7F037D6C.cpp` was eleven source files: TUnk7F037D6C.cpp,
  TUnk7F03800C.cpp, TUnk7F038698.cpp, TUnk7F038B90.cpp, TUnk7F038C88.cpp,
  TUnk7F038DD8.cpp, TUnk7F038FAC.cpp, TUnk7F038FFC.cpp, TUnk8019570C.cpp
  (0x7F039648, the sound loader), TUnk80195710.cpp (0x7F039DC4, the music
  manager) and ASoundManager.cpp (0x7F03AE0C). The two data-only files at
  the end stay in ASoundManager's range. Seven link at first (TUnk8019570C
  later): TUnk7F037D6C,
  TUnk7F038698, TUnk7F038B90, TUnk7F038C88, TUnk7F038DD8, TUnk7F038FAC and
  TUnk80195710.

<!-- archive: L20469-L20470 -->
- Not linked: TUnk7F03800C (`Unk7F038550`, 4 instructions),
  TUnk7F038FFC (`SetTransform`, 10) and ASoundManager (5 functions).

