# Unit notes: `game/Unk7F1E28BC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Effect units, second round: 7F1E1E94 and 7F1F8024 split, 7F1E37D8 trail

<!-- archive: L12715-L12715 -->
- **Shrink ray (`game/Unk7F1E28BC.cpp`, `TUnk7F1E28BC`, 0x2E8 bytes)**: four `TUnk7F1E30B4` beams (0xB0 each: a **member** `TUnk7F1DE9D0` at 0, plus an int at 0xA0 and the character at 0xA4; as a base class the array destruction passes 0 instead of the original's 2), the beam count at 0x2C0, state at 0x2C4, two times at 0x2C8/0x2CC, the target at 0x2D0 and the weapon at 0x2E0. Verify: both constructors, destructor, `Unk7F1E2990` (start), `Unk7F1E2B10` (timer), `Unk7F1E2F08`, `Unk7F1E2F14` (needs a separate `pTo = &m_aoBeams[pBeam->m_iUnkA0]` for the second lookup), `Unk7F1E3000`. `Unk7F1E29F0` (update) has one pointer in the original for the beam; mine splits the vector copy into a second giv (72 vs 72, 24 differ with a field-wise copy). `Unk7F1E2B98` (target search, 0x370 bytes) is 219 vs 220: the original keeps `1` in a register (`li r18,1; slw r0,r18,r26; and.`) where mine turns the test into `sraw; andi.`.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20777-L20786 -->
- `game/Unk7F1E28BC.cpp` `fn_7F1E29F0` (24 off): the original's frame is
  16 bytes smaller because both vectors are temporaries in one slot
  (`m_vUnk40 = Unk7F1E3000(i)` copied as words, then
  `Unk7F1DF154(Unk7F1E2F14(i), dt)`). That source gets the frame but 74
  vs 72: the struct copy's destination address (`pBeam + 0x40`) becomes a
  second loop pointer, because `move_by_pieces` copies an address into a
  register for copies of more than two words and `pBeam` itself is also
  needed as `this`. The original has one pointer (stores at 0x40(r31)).
  A reference, an index, a pointer stepped by the loop, a beam pointer
  and an inline setter all keep two.

<!-- archive: L20787-L20801 -->
- TGUI components: `TGUIHorizontalTripletComponent`,
  `TGUIVerticalTripletComponent`, `TGUIIconComponent`,
  `TGUIStretch1x5Component` and `TGUIStretch5x1Component` are now
  **Matching**. Their last `Paint` difference (the alpha read with `lwz`
  instead of `lbz 0x43(r1)`) goes away with a `TUINT8 uiAlpha` local between
  `ComputeAlphaFunction` and the colour. Linking needed: the two helpers
  moved to `TGUIComponent` (new `toshi/TGUIComponentFunctions.h`), since
  as inline members of each component they were emitted with its vtable and
  left a `255.0f` after it; a fifth word `m_iUnk28` in `TGUIComponentInfo`
  (every component's static info is 0x2C bytes; `TGUITextComponent`'s
  derived-class workaround is gone); and the 5x1 stretch's functions in the
  original order (`GetComponentInfo` after `CreateTObjectInPlace`, `Clone`
  after `DeinitialiseClass`, `Paint` before `CalculateDimensions`).
  `TGUIFrameComponent`'s `Paint` verifies too; its `CalculateDimensions`
  and `CalculateOptimisedSize` still differ.

