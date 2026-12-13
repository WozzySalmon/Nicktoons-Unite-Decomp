# Unit notes: `game/Unk7F1EA950.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Unk7F1E8A5C split (invulnerability ripples, the question-mark effect, Vlad's fist attack)

<!-- archive: L12881-L12885 -->
- `game/Unk7F1EA950.cpp` (NonMatching, 8 of 9 verify): `TUnk7F1EA950` (0x110 bytes, AWalker+0x780) is the walker's chains: three "walker_chains_orbit" particles follow three ring matrices around the caught player (`m_pOwner`, an `APlayerEntity`), each ring spun by its speed (`ms_afSpeeds`) and tilted by `g_afChainTilts` (`.bss`, set by the static initialiser to -pi/8, 0, pi/8); the player breaks free after 10 seconds or at once in states 0x81/0xB, and "walker_chains_explosion" plays. `APlayerEntity::Unk7F0A26D0` (sets `m_pUnk4E0`) takes the chains (it was declared with a `TINT`); AWalker passes its `m_iUnkA90` (the player) to `Unk7F1EA9E4`, and APlayerEntity calls `Unk7F1EB01C` as the chains' member.
  - The rings' `TMatrix44::IDENTITY` copy matched only through a reference (`static inline void SetIdentity(TMatrix44 &)`): `oSpin = TMatrix44::IDENTITY` and the copy-initialisation load the source and destination pointers into the other two registers.
  - The fade's `| 0xFFFFFF00` is an `or` with a register (`li r0,-0x100` outside the loop): a literal non-16-bit constant is split into `oris`/`ori`; a `TUINT32` local holding the mask gives the original's form.
  - `fn_7F1EAA50` has 9 differences left, all in state 1's copy of the three speeds (the original has 0.5 in f13 and the index in r11). The original's `.rodata` constants for this function are 0.5, 1.0, 0.0, 255, 10 (the fade's 1.0 before the compare's 0.0); the compiled order is 0.5, 0.0, 10, 1.0, 255 (also with the branches swapped or the fade in an inline helper), so `.rodata` is not assigned yet.

## Near-miss pass (one or two functions a few instructions off), not matched

<!-- archive: L20615-L20618 -->
- `game/Unk7F1EA950.cpp` `Unk7F1EAA50` (9 off: register numbers of the
  speed-copy loop; the original indexes both arrays index-first, as
  through pointers): pointer locals, statement orders and a value local
  don't change it.

## game/Unk7F1EA950, game/Unk7F00E674 (pool order from float colours)

<!-- archive: L20853-L20859 -->
- Both own their `.rodata` once their colours go through
  `Unk7F211480Colour` (toshi/TColor.h): Unk7F1EA950's chain colours
  (`Colour(1, 1, 1, 0)` first pools 1.0 and 0.0 before 255.0), and the
  `TUnk7F1D7E78` record's constructor in `TUnk7F20EFA4.h` (its five default
  colours), which gives Unk7F00E674 the original's `1.0, 0.0, 255.0, 0.5,
  0.9`.

