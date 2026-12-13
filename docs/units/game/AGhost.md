# Unit notes: `game/AGhost.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11354-L11403 -->
- `game/AGhost.cpp` (was `game/Unk7F0D6434.cpp`) has real source for
  `AGhost`, the shared base of the ghost enemies, but stays NonMatching: 42
  of its 55 functions verify. Its vtables are `_vt.6AGhost` (stored at 0x24),
  `_vt.6AGhost.7TObject` (0x28) and `_vt.6AGhost.12TUnk7F13ED24` (0x2F4).
  - `include/game/AGhost.h` now declares the members from 0x400 to 0x46F
    from the unit's own loads and stores. The word at 0x408 is an integer
    (the constructor stores 0 with `stw`); AGhostBehaviour reads it as a
    float through its own view of the owner. The float at 0x418 and the
    ribbon effect at 0x460 are new.
  - Shared slots changed from AGhost's code: slot 112 (`Unk7F07FC00`) takes
    a `TINT` (AGhost reads r4 and passes it to AEnemy's), slot 155
    (`Unk7F0C0834`) an `ANTWorldEntity *`, and slot 176 (`Unk7F0BD6E0`)
    returns a `TINT`.
  - Most of the overrides call the slots on `this`, not on the
    `ANTCharEntity` base: the vtable is loaded from 0x24 of the ghost and
    the this-adjustment starts from `this + 0x10`. A stored member of the
    base (`m_iUnk174`, `m_pUnk16C`) is written through `this` too.
  - `TUnk80195B28`'s two records are not one class: AGhost copies the
    word at 0 of `m_pUnk0` as an integer, and AGhostBehaviour reads the
    words at 0x10-0x1C of `m_pUnk4` both as floats and as integers (unions
    in `TUnk80195B28Inner`).
  - Every function is now written. Slot 16 (`Unk7F084610`) takes the
    `TUnk7F068444 *` that AAIPathFinder passes (`m_pProbe->m_pUnk20`); its
    bit test is `(m_iUnk38 ^ 0x10) & 0x10` (`xori` then `andi.`).
    `Unk7F0D8158` takes the entity its caller passes in r4 and hands it to
    `AGhostBehaviour::Unk7F0DAB34`. AGhostBehaviour's slot 67
    (`Unk7F0DA0C4`) takes AGhost slot 179's three arguments and ignores them.
  - AEnemy's slot 173 (`Unk7F0C00D4`) is
    `(const TVector4 &a_rDirection, TFLOAT, TFLOAT, TINT, TINT, TVector4)`:
    every caller passes Unk7F084050's result first (never an entity), and
    the vector last is a by-value copy (the caller copies `VEC_ZERO` to the
    stack). Of the 30 orders of the five later parameters, only this one
    schedules all four checked callers like the original. With it,
    ADoomsdayTrooper's `Unk7F0CF304` and APhaseSoldier's slot 11 match.
  - The temporaries of a condition live until the end of the `if`, so a
    call whose temporary arguments' stack slots are reused afterwards was a
    separate statement (`pHit = ...; if (pHit == TNULL)`), as in
    `Unk7F0D8904` and AGhostPirate's `Unk7F0DD3C4`.
  - `Unk7F0D7B20`'s cases each take their own `ANTCharEntity *` local
    (fields through it, virtual calls through `GHOST_CHAR`).
  - Near misses: `Unk7F0C0834` and `Unk7F0D71A4` (the original computes all
    three differences of a vector subtraction before storing any; see the
    prodg_notes.md, "Findings from AGhost"), `Unk7F084650` (`lwzu` on the flag
    word, the other character's `subi` before its vtable load),
    `Unk7F0D7B20` (one register copy in case 6), `Unk7F0D65B0` (registers), `Unk7F080534` (the subtraction's
    pointer registers), `Unk7F0D71A4` (one register copy; its two state
    tests stay separate only through the inline `GetUnk430()`).
  - Older near misses: the constructor (the same 16 stores in another
    order), `Unk7F080490` (the original returns without loading f1 again)
    and `Unk7F08048C` (one register copy).

## AGhost Unk7F0D8EE0 (verified)

<!-- archive: L19112-L19114 -->
- The effect type name is a local (`const TCHAR *szType =
  "bone_ribbon_particles"`); passing the literal directly schedules the
  `lis` after the singleton load.

<!-- archive: L19115-L19118 -->
- `m_fUnk60 = 1.0f / fHalf` goes through the inline
  `TUnk800A6170Effect::SetLifetime` (age rate = one over the lifetime); written
  in place, the two constants load in the other order.

## AWalker `Unk7F0F370C` (state change) verified

<!-- archive: L19416-L19427 -->
- AGhost constructor, `Unk7F0D65B0` and slot 106 (`Unk7F084650`) verified.
  - Constructor: every scalar member goes in the initialiser list; with
    some in the body the scheduler hoists four body stores (source order of
    body stores made no difference).
  - `Unk7F0D65B0`: `Unk7F1D947C` takes `GHOST_CHAR`, not the `pOwner` copy.
  - Slot 106: the state switch lists `case 6: case 7:` before
    `case 0x68: case 0x8C:` (that order also lets CSE reuse `this+0x10` for
    the `Unk7F0803B8()` call). The Danny test is a nested `if` with an
    `ANTCharEntity *pOther` local (`subi r3,r28,0x18` before the vtable
    load). The flag flip is the new `TBitField::Toggle(0)` followed by
    `IsSet(0)`; the old pointer helpers (`ToggleFlag`/`IsFlagSet`) merged
    the two stores and were removed.

<!-- archive: L19428-L19439 -->
- AGhost: `Unk7F0D7B20`, the breakpoint handler, `Unk7F0D7840`,
  `Unk7F08048C`, `Unk7F0C0834` and `Unk7F0D71A4` verified (52/55).
  - Vector differences use `GetTranslation()` on both sides.
  - Case 6 of `Unk7F0D7B20` and the start of `Unk7F0D71A4`: the TRef block
    has its own `pChar`, and a second `pChar` is declared after it.
  - `Unk7F0D7840`: `fDistance` is computed before the navigator lookup, and
    the target is `GetTranslation() + vDirection * fDistance` in one line.
  - `Unk7F08048C`: the final `Unk7F07B1D0()` call goes through `GHOST_CHAR`.
  - `Unk7F0D71A4`: the components reference is taken after the player loop.
  - `Unk7F0D76A4` stays one instruction off: with a second `pOwner` pointer
    for the flag word and speed, the motor still loads through pOwner
    (0x9C) instead of `this` (0xAC); every other form tried was 7+ off.

## Near-miss pass (one or two functions a few instructions off), not matched

<!-- archive: L20580-L20585 -->
- `game/AGhost.cpp` `Unk7F0D76A4` (1 off): the original reads the motor as
  `this + 0xAC` (through `GHOST_CHAR`) but schedules it like ours reads it
  from the `pOwner` local. `GHOST_CHAR->m_oComponents.m_pMotor`,
  `GetMotor()`, a motor local, `pChar`/`GHOST_CHAR` everywhere: 7 or more
  off. The file also writes an extra `GetUnk430` copy and its `.rodata`
  differs a lot.

