# Unit notes: `game/Unk7F1ED53C.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9496-L9533 -->
- `game/AShieldJimmy.cpp` (was `game/Unk7F1ED53C.cpp`) has its real source
  but stays NonMatching; only its destructor still differs, in register
  allocation. The old unit held three source files and is now three units: the
  shield-effect base `game/Unk7F1ED53C.cpp` and the impact effect
  `game/Unk7F1EDF54.cpp` (no source yet, linked from the original bytes), and
  this one (0x7F1EDFF8-0x7F1EE4F8, `.rodata` 0x8009D118-0x8009D498, `.bss`
  0x8012D094-0x8012D0C4). Its `.rodata` has `bad_alloc`, the TRenderName and
  TTextureFactory strings, `fx_jnshieldglow`, the vtable and the class name.
  - Jimmy's shield is 0x1B0 bytes (TClass parent AShield). Its constructor adds
    three 0x10-byte `TUnk7F1EE708` effects at 0x180 (their implicit array
    constructors are the loop in the original), three `TUnk7F1EDF54` impact
    effects at 0x150 and sets m_iUnk170 to 0x40; slots 81/82/11/14/83 forward
    to the three glow effects. Slot 83 (`Unk7F1ECD24`) takes both vectors and
    calls the particle manager with the pooled effect name `lbl_80197204`;
    `AWeaponWaterSprayImpl.h` gives the particle object `m_iUnkA8` at 0xA8,
    which `Unk7F233DBC(TINT)` receives.
  - The constructor and destructor must not store the effect vtables by hand:
    with real virtual destructors on the effect classes GCC writes the
    vtables itself. In one translation unit it would place both effect vtables
    after AShieldJimmy's, whereas the original has them before its
    `bad_alloc`; that is why the effect classes are separate units.
  - Putting an `_._12TUnk7F1ED53C` asm label on any declaration makes ProDG
    emit an **empty object** with no diagnostics. Stripping the differing
    functions so the binary uses the original bytes also fails: ProDG's
    objcopy refuses a stripped function that a kept function or an emitted
    vtable still references.
  - Matching tricks that worked: `m_fUnk4 <= 0.0f` (not `!(> 0)`) emits the
    original's `cror`/`bso`; `__builtin_fabsf(dot) <= 0.9f` inside a negated
    test keeps the matrix branch order; `v.y += lbl_80198384` (not `v.w`)
    matches slots 81 and 14; in-place `fRadius = fRadius * m_fUnk30` plus a
    separate `const TFLOAT fOne` matches slot 3 exactly. The destructor's
    `while (i--)` loop over the three effects cut its differences to
    register allocation. The constructor matches only without explicit vtable
    stores.
  - A compatibility `#define` for a renamed member (the old `m_aUnk180`) leaked
    into later headers (AShieldVlad.h and others) and broke their member
    declarations. The macro is gone; `m_aUnk180` is a plain
    `TUnk7F1EE708 m_aUnk180[3]`.

## Unk7F1ED53C (linked NonMatching; 5 of 8 functions verify)

<!-- archive: L12599-L12600 -->
`src/game/Unk7F1ED53C.cpp` is the shield-effect base `TUnk7F1ED53C` (not yet in configure.py or linked). Constructor (needs the member-initialiser list `m_fUnk4(0), m_iUnk8(0), m_iUnkC(-1), m_iUnk14(0), m_fUnk30(a_fUnk)` for the original store order; the second model is `lbl_801958A0->Unk7F05F25C(TString8("fx_shieldflash", 0))` in one expression), destructor, slots 2 and 3 (float tests are `!(t < c)`; the stop call is the qualified `TUnk7F1ED53C::Unk7F1EDC80()`) and `Unk7F1EDF00` verify. Still differing: `Unk7F1ED944` (only f11/f12 register numbers), `Unk7F1ED9E0` (original keeps the addresses of `vDir` and `vPosition` in two extra callee-saved registers), `Unk7F1EDE8C` (the member is kept in f1 in the original). `.rodata` is 0x8009CF90-0x8009D0B8: the file's own block starts with `<new>`, `TRenderName.h` and `TTextureFactory.h` strings (lbl_8009CF80 split: its first 0x10 is an empty file's "bad_alloc"). The "bad_alloc" after the vtable (0x8009D0B8) is the next file's, not this one's.

