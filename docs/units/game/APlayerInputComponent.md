# Unit notes: `game/APlayerInputComponent.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6059-L6097 -->
- `game/APlayerInputComponent.cpp` (was `game/Unk7F0BB4EC.cpp`) has its real
  source but stays NonMatching: the class registration, both create functions,
  the implicit destructor, `Unk6`, `Unk7`, `Unk9`'s slot-25 helper,
  `Unk7F0BBC9C`, `Unk10` and the static initialiser verify; the constructor,
  `Unk9`, `Unk7F0BBC78`, the free `Unk7F0BBCA8`, `Unk7F0BBD40` and
  `Unk7F0BC4B0` do not. The class is a 0xA0-byte ANTEntityComponent that
  drives a player entity from controller events: `Unk9` normalises the
  stick/owner state and calls the motor component's slot 28; `Unk7F0BBD40`
  maps doodads to player camera, weapon and respawn functions.
  - Main's `APlayerEntity.h` declares slots 150-152, 155 and 157 without
    arguments and slot 106/155 without results; the original passes arguments
    to those slots and tests slot 106/155. The calls were adapted to main's
    declarations (the slot calls and their result tests are missing), which
    costs the `Unk7F0BC4B0` match. Main's `m_pUnk318` is a TINT; `m_iUnk310`
    and `m_pUnk4E0` were split out of main's pads at their original offsets.
    The 0x10/0x30 camera vectors were added to `TUnk7F01F518` in
    `ASBL1SandyEscortState.h` instead of using byte casts.
  - Main's `ANTCharEntity.h` already has `m_fUnk158` and a `TBOOL` slot 106;
    `ANTWorldEntity.h` keeps the `TINT Unk7F082CE0` return the code proves.
  - `lbl_8005C3D4` is 40.0f (`0x42200000`), not 32.0f; the speed scale in
    `Unk9` uses the original's bytes.
  - ProDG assigns different GPRs when a `TVector2` is copied from the static
    `TVector2::VEC_ZERO` (and splits its symbol differently): the original
    uses `lis r9` for the vtable / `lis r11`+`addi r9` for VEC_ZERO and word
    loads, this compiler uses `lis r11`+`addi r9` and one base register for
    both word loads. The store order matches; only register allocation
    differs. Accessing VEC_ZERO's fields separately gives the original
    address pattern but float loads, not word loads.
  - `Unk7F0BBD40` saves CR (`mfcr`) as the original does once the four
    0x10..0x13 cases are written out separately, but ProDG allocates the
    parameters to `r27/r30/r26` instead of `r28/r29/r27`; it also emits a
    `cror`/`bns` for the `m_vUnk1C.MagnitudeSq() >= lbl_801984F0` branch
    where the original has a plain `blt`.
  - Entity slot 95 is called with an icon in r4 in `Unk9`; the shared
    declaration is `Unk7F0803DC(TINT a_iState)`. The icon lookup is kept as
    a separate call.
  - A member declaration spelling a nested class before its outer class is
    declared (`class TInputInterface::InputEvent *`) makes ProDG 3.7 emit an
    empty object with no diagnostics; include the outer header instead.

