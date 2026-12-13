# Unit notes: `game/ACrocker.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11243-L11268 -->
- `game/ACrocker.cpp` (was `game/Unk7F10AF08.cpp`) has its real source but stays
  NonMatching: 43 of 83 functions verify, with the class registration and the
  static initialiser. ACrocker is the 0x690-byte wand boss (an `AEnemyBoss`):
  the stage at 0x410, the animation state at 0x414, the aim and strafe
  vectors at 0x600-0x650 and the waypoint records at 0x678/0x67C.
  - Not decompiled yet (empty bodies with the original's size): the
    constructor past its base call (0xB80 bytes), the destructor (0x3C0) and
    35 more functions.
  - Near misses: `Unk7F07C86C` (this and the ANTCharEntity part swap
    registers), `Unk7F10EA24` (the original reads `m_iUnk17C` after loading
    the slot) and `Unk7F10F0B0` (the vector difference's loads are ordered
    differently, as in ACalamitous's `Unk7F118E68`).
  - Its vtables are `_vt.8ACrocker` (0x80070498), `_vt.8ACrocker.7TObject`
    (0x80070A40) and `_vt.8ACrocker.12TUnk7F13ED24` (0x80070478).
  - The helper objects in `include/game/TUnk7F110914.h` have constructors
    in this unit: `TUnk7F110914` (an empty 12-step loop for its `TVector4`
    array), `TUnk7F110AD4` (two null pointers, then its index list) and
    `TUnk7F111074` (count 0). The record's positions start at 0x10.
  - The other helpers are written as free functions that take the helper
    object; the code can't show whether the
    originals were member functions.
  - `Unk7F110F54` walks the four players with `TUnk80195D14::GetPlayer`.
  - `fn_7F110F00` calls `AFadeTransitionState`'s destructor on
    `TUnk7F110EBC`, so that class probably derives from it.
  - `Unk7F110898` reads the stage at 0x410; ACrockerSchedule declares it as
    its own member and now calls it by the name it has here.

## ACrocker, APlankton (bosses), APropDoor and the prop switches linked

<!-- archive: L12902-L12905 -->
- **ACrocker** (73 verified): the per-frame update verifies with per-case
  `TVector4 vMove` locals, `case 2: case 0x9D: break;`, `!(x <= K)` compares
  and a `const TVector4 &rcOffset` reference. Its function-local static
  data symbols still have address names.

<!-- archive: L12906-L12914 -->
- **APlankton** (42 verified): the constructor verifies (the beam loop calls
  `TUnk7F1DC898Beam::SetOwner`, the transform's doubled float is the w of
  the matrix's second row through `AsBasisVector4`). Near misses with notes:
  the per-frame update (323 vs 325: the beam end copy), Unk7F084654,
  Unk7F07C86C, Unk7F108DEC, Unk7F084810. Layout facts: the bone ints at
  0x410..0x424, floor points `m_avUnk470[6]`, pulse grenades
  `m_apUnk4E8[4]`, beams `m_aUnk510[2]` (TUnk7F1DC898Beam, the six
  `fn_7F1DC898..7F1DD880` functions renamed), shockwave rings at 0x6B0,
  `TUnk80195B1C::m_fUnk78` is the beam length.

<!-- archive: L12915-L12921 -->
- **TUnk7F0247A4::m_pNamedAnimationSet is a `TRef<ANamedAnimationSet>`**
  with `GetNamedAnimationSet()` returning a copy. Its destructor's release
  is the member's own (still verifies). With it the "build the named
  animations" functions of APropDoor, APropBreakable, APickupMega,
  APropSwitchTarget, APropSwitchSlam(Repeating), APropSwitchQuarterBackSmash,
  APropSwitchPressure, APropLever, APropValve, APropTrampPlatform and
  ATimmyWeapon verify (model refs as call temporaries).

<!-- archive: L12922-L12925 -->
- **Linked:** APropDoor (two stripped members for its unused `0.0f` and
  `-1.0f`), APropSwitchTarget, APropSwitchQuarterBackSmash, APropValve,
  APropSwitchPressure, APropLever, APropSwitchSlam,
  APropSwitchSlamRepeating, APropTrampPlatform, ATimmyWeapon.

<!-- archive: L12926-L12930 -->
- **ATimmyWeapon's unit starts at GetClass (0x7F18AE9C).** The "PowerupData"
  TRB loader (`fn_7F18ADD0`, `fn_7F18AE60`) is game/Unk7F18ADD0.cpp with
  `.rodata` 0x8008C848 and `.sdata` 0x80195C30..0x80195C38; the next
  `"bad_alloc"` (0x8008C860) and 8 zero bytes of `.sdata` (0x80195C38) are a
  code-less unit, game/Unk8008C860.cpp.

<!-- archive: L12931-L12933 -->
- **APropPlatform** slots 86 and 88 keep their symbols.txt names through
  `__asm__` until their parameter types verify (APropTrampPlatform's linked
  vtable needs them).

## Small fixes from the one-instruction-longer list

<!-- archive: L17969-L17971 -->
- `ACrocker::Unk7F10F0B0` tests `(m_vUnk610 - m_vUnk640).MagnitudeSq() <
  0.3f` (the old source had `>= 0.01f`: `extrwi r3,r3,1,28` is the
  less-than bit, and `lbl_8007026C` is 0.3). VERIFIED.

## game/ACrocker (.rodata matches)

<!-- archive: L20932-L20932 -->
- Definitions are in original order (one-piece `tools/splitunit.py`).

<!-- archive: L20933-L20937 -->
- The cut-scene state is a real class, `TUnk7F110EBC : AFadeTransitionState`
  (include/game/TUnk7F110914.h): constructor, destructor, OnUpdate,
  OnInsertion, Unk28, Unk29 all verify; its vtable is `_vt.12TUnk7F110EBC`
  (was the `g_aCrockerStateVtable` stand-in). It is defined after
  TUnk7F110C64 so its vtable comes first.

<!-- archive: L20938-L20940 -->
- `ACrocker::ms_oClass` is defined before the TPString8Statics ("ACrocker"
  is the first static-initialiser string); a trailing -1.0f stand-in, and
  two inline `TSTRIPPED` members for the 0.9f/0.5f at the very end.

<!-- archive: L20941-L20942 -->
- Still open: the deferred order of Unk145 and TUnk80070460::Unk7F110CF4.

## GetTranslation() sweep (closer only)

<!-- archive: L21717-L21722 -->
- `tools/trysub.py` tried the inline `GetTranslation()` for `m_vTranslation`
  reads in 88 units. `p->m_vTranslation` never improved; a bare
  `m_vTranslation` (on `this`) did in 6 files (AJellyFish 69 -> 40,
  ADoomsdayTrooper 41 -> 25, AJellyFishHarvester 2848 -> 2685, ACrocker,
  AMiniFleabot, APropGeneratorMain). No new matches.

