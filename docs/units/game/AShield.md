# Unit notes: `game/AShield.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L4179-L4183 -->
- `AShield` needed its construction helper declared as a base constructor, and
  the members at 0x160/0x168/0x170/0x174 that the shields use (the pad to
  0x180 is 8 bytes at 0x178). The slot-14 call with a `TVector4 *` in slot 81
  is a virtual slot-18 call (`Unk7F08461C(1)`) followed by a slot-14 call that
  leaves the vector in r4; the parent's declarations were left alone.

<!-- archive: L4184-L4189 -->
- `TUnk7F1ED9E0` is slot 1 of the shield effect and takes three arguments
  (position, vector, word); the old zero-argument declaration was wrong as
  proved by AShieldDoomsday's call. Slot 81's model is held by the real
  `TRef<AModelInstance>` from `AAnimatableObject + 0x3C`; the hand-written
  counted-pointer view previously used here was removed. `Unk7F05C5A0` is
  declared on the real `AModelInstance` class.

<!-- archive: L4190-L4193 -->
- `include/game/TUnk7F0247A4.h` had 0x14 trailing bytes, which put the model
  reference at 0x40; the original reads it at 0x3C (and the header's own
  comment says 0x18..0x3B), so the trailing pad is 0x10. No linked unit
  changed.

<!-- archive: L4194-L4201 -->
- The three `.rodata` floats are emitted in function order: 1.25 from the
  constructor, 1.25 from slot 33, then -1.0f from a `TSTRIPPED` member defined
  after slot 33 (not `inline`, or GCC appends its constant after the class
  name). The 0.5f used by slot 81 is `lbl_80198398` in sdata2, not a local
  literal. The effect class in `TUnk7F1F31EC.h` has eight bytes of padding at
  0x38 so `new TUnk7F1F31EC` uses `<new>`'s inline global `operator new` and
  allocates 0x40; a class-specific `operator new` in that shared header made
  the sibling unit emit an extra copy and broke the OK check.

<!-- archive: L4202-L4204 -->
- The constructor is declared without an `fn_` label and renamed from
  `fn_7F1F2D00` to `__15AShieldDoomsdayPv` in `symbols.txt`; the other six
  functions' renames and both vtables are there too.

<!-- archive: L6827-L6860 -->
- `game/AShield.cpp` (was `game/Unk7F1EC14C.cpp`) is linked as NonMatching: 20 of
  27 functions verify, 2 are UNVERIFIED only because their names are local
  (`_GLOBAL_.I`/`.D`), and 5 still differ (the constructor, destructor,
  `Unk7F1EC8E0`, slot 33 and `Unk7F1ED36C`). The class is the 0x180-byte base of
  the shields: it owns the collision filter, a named animation, up to three impact
  effects at 0x150, a counted glow model at 0x168 and a sound handle; its slot 33
  applies a hit to the owner and scales damage for players.

  - The original calls slot 77 of the owner with a `TVector4` written through
    r4 (a by-value return). `ADoomsdayTrooper.h` declares that shared slot with
    no arguments, so changing `ANTWorldEntityAnimated.h`'s declaration to take
    a vector made a new virtual slot and shifted the vtables of every derived
    unit. The shared declaration was kept; this function cannot match without
    changing the shared slot.
  - Slot 3 of `TUnk7F1ED53C` (`fn_7F1EDCD8`) takes the frame time in f1 and slot 4
    (`fn_7F1ED944`) takes the position in r4; `TUnk7F1ED53C.h` declares both that
    way.
  - Slot 83 takes the hit position and direction (`main`'s `AShield.h` has
    that declaration); the base ignores them but its slot-33 caller passes both.
    Calling the owner's inherited `GetClass()` on the typed `m_pUnk160`
    member removes the null check that a reference cast to its `TObject` base
    generated.
  - Current main's `TRef` destructor (`*this = TNULL`) makes the counted-model
    release blocks in the constructor and destructor match; what remains there
    is register allocation and field-store order.
  - The constructor, destructor, `Unk7F1EC8E0`, slot 33 and slot 14 still
    differ in register allocation and in the order of the loop counters;
    slot 14's loop uses `addic.` where the original uses `subic.`.
  - The file includes `TTextureFactory.h` so that the unused inline HAL-name
    strings and TRenderName's message land in this unit's `.rodata` range
    before the vtables, as in the original.
  - The static initialiser's compiled name is
    `_GLOBAL_.I.GetClass__C7AShield`, the same as the original: the class
    registration macro is the first global definition in the file.

