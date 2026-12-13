# Unit notes: `game/APickup2.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7746-L7791 -->
- `game/APickup2.cpp` (was `game/Unk7F142168.cpp`) has its real source but stays
  NonMatching: 20 of 26 functions verify, but the constructor, the reset in slot
  77, the slot-11 update and the movement function do not. The unit is linked
  with its `.rodata` 0x8007C090-0x8007C428 and `.bss` 0x8012A880-0x8012A8B0.
  - The class is the 0x180-byte base of the pickups. Slots 72-79 are the pickup
    state machine: timer/movement, respawn and the entity/player interaction.
    Slot 34 reads the "Respawn" float property; slot 79 now follows main's
    `Unk7F142E48(TINT)` declaration and verifies.
  - `TUnk7F068444`'s `m_iUnk38` is cleared by the constructor; the constructor
    also sets `lbl_80195BC0` to the square of `TUnk8019599C::m_pUnk2C->m_fUnk04`
    (the nearest-player search radius). The pickup's own `Unk7F0847A8()` (slot
    29) supplies the origin of the OPCODE trace in slot 11, not the player's.
  - Slot 74 is now written from the asm: it stores the r4 object at 0x170,
    sets state 2 and adds r5.x/y/z to `m_vUnk120`. Main's declaration had no
    arguments, so `APickupSolid.h/.cpp` had to forward the two arguments too;
    `Unk7F1429D8__12APickupSolid` was renamed accordingly. Those two changes
    are outside this unit but are required by the original's shared slot.
  - The `TSTRIPPED` stand-ins are gone. The -1.0f at 0x8007C140 is emitted by
    a real out-of-line member `Unk7F142F58()` placed after `Unk7F142A1C`; the
    four bytes at 0x144 are the vtable's 8-byte alignment padding.
  - The four bytes at 0x8007C140 are a stripped -1.0f and the four at 0x144 a
    stripped empty string, emitted by two `TSTRIPPED` statics after
    `Unk7F142A1C`; without them every vtable in the range is eight bytes early.
  - The TUnk7F13ED24 base, the player's TObject subobject and the entity's
    TObject subobject are reached with static_cast, not byte arithmetic.

  - Main's four-argument slot 32 declaration is used; the compiled symbol is
    `Unk7F0836B8__8APickup2R7TObjectP8TVector4PvT3` (GCC reuses T3 for the
    second void *). The player-failure helper now verifies: the slot-45 test
    must be `if (slot45 == 0) return;` inside the slot-81 success branch.

  - `Unk7F068608` is a member of TUnk7F068444 (r3 is the component), not a free
    function. Unk7F063110's real call takes the slot-28 filter vector in r5, the
    entity to skip in r10, and four stack words: owner, flags, mask and 0x27;
    its declaration in TUnk801958E8.h was corrected and the other caller in
    src/game/AEntityAnimUnitTest.cpp still builds.

  - Main's declarations are used for `TUnk80195870::Unk7F059F60`,
    `TUnk801958E8::Unk7F063110`, the player searches, the model functions and
    `TMatrix44::IDENTITY`. The narrower `Unk7F059F60` declaration (no pooled
    name) changes the constructor's register allocation, so it is still the
    largest single difference.
  - ProDG's register allocation in the constructor and in the two movement
    functions did not match after trying local pointers for the model object,
    the translation and the temporaries, alternate statement orders and the
    inline/out-of-line forms of the vector arithmetic.

## APickup2 (partial)

<!-- archive: L16374-L16374 -->
- `Unk7F142384` (slot 77, the reset) verifies. Its eight constant stores come out of the scheduler as [last, first, seventh, second to sixth] of the source order. The source therefore lists 0x16C, 0x130, 0x134, 0x150, 0x158, 0x164, 0x170, 0x168.

<!-- archive: L16375-L16376 -->
- `Unk7F082B5C`: state 4 ends with slot 77 (the reset), not slot 75. The homing step builds the direction straight from the target's slot 29 result. It uses the velocity `dir * m_fUnk168` both for the step and for the collision query. The query's seventh argument is an `int` out-value (`fn_7F068608`'s parameter is now `TINT *`, as `Unk7F062D44` already passed). The move calls `APickup2::Unk7F084118` directly (the original's `bl`, not slot 14). Still 193 vs 194: the original's frame is 16 bytes larger (a separate slot for the new position).

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20627-L20633 -->
- `game/APickup2.cpp` `Unk7F082B5C` (51 -> 37 off): the move after the
  floor test is the `else` of `if (Unk7F068608(...))`, not code after an
  early `return`, which gives the original's frame size. Left: `vVelocity`
  gets the stack slot at 0x20 (the original 0x30) and the first
  `Multiply` temporary a new slot 0x40. Tried `=` initialisation, a named
  target vector, declare-then-assign, `m_vTranslation` vs
  `GetTranslation()`.

<!-- archive: L20634-L20639 -->
- `game/APickup2.cpp` `Unk7F142A1C` (57 -> 8 off): the start vector is a
  temporary passed straight to `Unk7F063110`; the dot product is computed
  before `vResult` is copied; the last line reads `GetTranslation()`.
  Left: `vPush` gets slot 0x68 (operator+'s local) instead of 0x38 (the
  argument temporary). Named start, named offset, a reference, a block and
  declare-then-assign don't fix it.

