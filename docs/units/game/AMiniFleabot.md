# Unit notes: `game/AMiniFleabot.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11440-L11472 -->
- `game/AMiniFleabot.cpp` (was `game/Unk7F0FAB60.cpp`) has real source for
  `AMiniFleabot`, the small flying fleabot enemy, but stays NonMatching:
  every function is written and 21 of its 31 verify. Its vtables are
  `_vt.12AMiniFleabot`, `_vt.12AMiniFleabot.12TUnk7F13ED24` and
  `_vt.12AMiniFleabot.7TObject`.
  - The class is 0x510 bytes: the members end with the shockwave effect
    (`TUnk7F1E6E18`, 0x4B0..0x507) and 8 bytes of padding.
  - The projectile at 0x478 is an `AProjectileFleabotBomb` (type 0x18 of
    the projectile manager): `Unk7F07C2F0` sets its owner (0x40), bone
    (0x54) and follow flag (0x50, an integer, through the inline
    `FollowBone`, whose two stores come out in reverse source order);
    `Unk7F0FBA10` releases it through slot 7 of its TObject vtable.
  - `Unk7F0FB6CC` (slot 179) takes the delta time: its caller leaves f1
    alone. It casts the planned path with two rays and is 24 instructions
    off (register choice: the original keeps `this+0x10` in a register for
    `m_fUnk80` and `m_pUnk20`).
  - `Unk7F07C2F0`'s switch needs a fifth, empty `case 0x61: break;` for the
    original's tree (`cmpwi 0x62` at the root). Its bone reads go through a
    file-local inline `GetModelRef(ANTWorldEntityAnimated *)`, which gives
    the original's `addi r9,r31,0x10 ... mr r28,r9`.
  - `Unk7F080534` is 2 instructions off (the order of `li r0,0` and the
    animated object's load before the reference count).
  - Near misses written in full: the constructor (register choice around the
    two component searches), `Unk7F082B5C` (one `li r30,0` the original
    loads before the flag test), `Unk7F0FC574` (the jump-target search,
    630 of 631 instructions, register choice), `Unk7F0FD650` (the shockwave
    damage: the original hoists the class addresses out of the loop).
  - `Unk7F0FD15C` (the shockwave placement) matches: the distance is a
    variable, the filter and the collision singleton are read into locals
    before the start vector, and the two swapped rows are declared first
    and filled with `GetBasisVector4`.
  - Slot 126 (`Unk7F07BE88`) copies a function-local static vector that is
    zeroed with `memset` before its four floats are stored; a `static
    TVector4` with a constructor gives the same stores without the
    `memset`, so it is a near miss.

## game/AMiniFleabot — Unk7F07BE88 (0 differ, unverified labels only)

<!-- archive: L18155-L18159 -->
- The function-local static is a plain four-float aggregate with a brace initialiser
  whose first member is the variable `lbl_801984C8`: the guarded initialiser clears it
  with `memset` and then stores the members; the result is copied word by word into
  the `TVector4`. A `TFLOAT[4]` static or a static `TVector4` gives different code.

## AMiniFleabot Unk7F080534 (2 off)

<!-- archive: L19124-L19127 -->
- `lwz m_pAnimD0` is scheduled before the TRef's null store in the original.
  The helper, `pChar->m_pAnimD0->GetModelRef()`, `=` initialisation and a
  temporary call all give the same 2-instruction swap.

## AMiniFleabot constructor (verified)

<!-- archive: L19218-L19221 -->
- The setup calls go through `this`; `pChar` is declared after
  `FindComponent<AAIPathFinder>()` (declared before it, it merges with the
  calls' conversion and the copy into r28 disappears); the health is
  `pChar->m_iUnk17C = ...; m_iUnk180 = pChar->m_iUnk17C;`.

<!-- archive: L19222-L19223 -->
- The bone lookups copy the model reference (`GetModelRef()`, not the
  explicit `TRef(GetModelInstance())`).

<!-- archive: L19224-L19227 -->
- The last flag write clears bits 1 and 2 of m_oUnk300
  (`rlwinm 0,31,28`: two `Set(n, TFALSE)` calls merged); the draft cleared
  bit 3.

## GetTranslation() sweep (closer only)

<!-- archive: L21717-L21722 -->
- `tools/trysub.py` tried the inline `GetTranslation()` for `m_vTranslation`
  reads in 88 units. `p->m_vTranslation` never improved; a bare
  `m_vTranslation` (on `this`) did in 6 files (AJellyFish 69 -> 40,
  ADoomsdayTrooper 41 -> 25, AJellyFishHarvester 2848 -> 2685, ACrocker,
  AMiniFleabot, APropGeneratorMain). No new matches.

## FRAMEGAP sweep (padding locals removed)

<!-- archive: L21770-L21774 -->
- Already near misses, now marked too: AJellyFishHarvester `Unk7F0E4AA8`
  (64 bytes), AMiniFleabot and AFleabotBoss `Unk7F080534`, AWalker
  `Unk7F082B5C` and `Unk7F080534`, Unk7F064A8C `fn_7F065644`,
  `fn_7F065F5C`, `fn_7F065CCC` (32 bytes: neither its `vWorld` nor the
  padding vector was ever used).

