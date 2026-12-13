# Unit notes: `game/AShieldBob.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9813-L9853 -->
- `game/AShieldBob.cpp` (was `game/Unk7F1F0768.cpp`, 0x7F1F0768-0x7F1F1AF4) has
  its real source but stays NonMatching. It holds the SpongeBob shield
  `AShieldBob` (0x1A0 bytes; replaces AShield's slots 1, 11, 14, 81, 82 and 83;
  main vtable `lbl_8009DF58`, TObject vtable `lbl_8009E218`), the 8-byte
  "fx_dpshieldghost" model helper `TUnk7F1F0768` that AShieldDanny, AShieldVlad
  and AShieldCalamitousVlad also use, and the "fx_dpshieldimpact" effect
  `TUnk7F1F0CBC`. The class registration, slots 82 and 14, the effect's
  constructor and destructor, the static initialiser and the small helper
  methods verify; the destructor, slot 11 and slot 83 (3 instructions off)
  still differ.
  - The unit's `.rodata` is 0x8009DE50-0x8009E250 and `.bss` 0x8012D124-0x8012D154.
    The original data before it belongs to earlier source files: the ghost
    helper's string and floats (0x8009DDB0) and the impact effect's string and
    vtable (0x8009DDF0). Their bytes are not linked from this unit, and the
    source refers to them by their original names. All AShieldBob constants are
    literals (`-0.65f`, `0.775f`, `0.5f`; the five random values come from
    `ARandom::ms_pSingleton->m_oRandom.GetFloat()`), except `lbl_801984CC`,
    which is in `.sdata2` (0x801984CC), not this unit's `.rodata`, so it stays an
    extern from ACameraCollisionEdge.h.
  - `TUnk7F1F0CBC` derives from `TUnk7F1ED53C` with a virtual destructor, so
    its constructor's vptr store and the destructor's base call are
    compiler-generated (both VERIFIED). A hand-stored vtable pointer made both
    functions non-matching.
  - Counted models are `TRef<AModelInstance>` members (`TUnk7F1F0768::m_pModel0`,
    `AShieldBob::m_aModel[2]` at 0x180/0x184): no hand-written
    `IncRefCount`/`DecRefCount` remains. `TUnk7F1F0768` has a real constructor
    and destructor, and `TUnk7F1F0768.h` declares the helpers once, with no
    `fn_` labels; their `symbols.txt` names are the compiled `TUnk7F1F0768`
    names. The hand-written constructor/destructor loops were removed from
    AShieldDanny.cpp and AShieldVlad.cpp; the compiler-generated array loops
    match.
  - The helper's destructor and `Unk7F1F0978` VERIFY once the old model is
    copied, the `TRef` is nulled inside an `if`, and only then handed back to
    `lbl_801958A0->Unk7F05F410`. Scoping `TString8` before the model calls made
    the helper constructor VERIFY too. Scoping the model `TRef`s as an array
    keeps the loops of slots 81/82 matching. `lbl_8012EE10` is
    `TMatrix44::IDENTITY`.
  - Slot 83 is main's `Unk7F1ECD24(const TVector4 &, const TVector4 &)`
    (`Unk7F1ECD24__10AShieldBobRC8TVector4T1` in `symbols.txt`);
    `AWeaponWaterSprayImpl.h`'s `m_iUnkA8` at 0xA8 is passed to `fn_7F233DBC`.
    The `_GLOBAL_.I/.D` names follow the file's first global function.

## Model-release fixes (AShieldBob, AFleabotBoss, AProjectileVlad, TUnk7F1DC898Beam)

<!-- archive: L15834-L15837 -->
- `_._10AShieldBob`, `_._12AFleabotBoss`, `Unk06__15AProjectileVlad` and
  `_._16TUnk7F1DC898Beam` match once each release is written
  `if (ref) { AModelInstance *p = ref.Get(); ref = TNULL; mgr->Unk7F05F410(p); }`
  (test the TRef itself, not a pointer copied out of it first).

<!-- archive: L15838-L15841 -->
- ~AFleabotBoss had a hand-written loop calling `Unk7F1E4E2C` on its three legs;
  the original has no such call. GCC's own array destruction (`_._12TUnk7F1E3E68`)
  is all there is, so the loop was removed.

## AJellyFishHarvester (2026-12-07)

<!-- archive: L18873-L18879 -->
- AShieldBob `Unk7F1ECAC4` verified: the timer is
  `pRandom->GetFloatMinMax(0.45f, 0.65f)` through a `TRandom *pRandom` local
  (the constant-folded `0.2f * GetFloat() + 0.45f` the draft had, and the
  call through `ARandom::...->m_oRandom` without the local, give other
  registers), and the model's TRef is a temporary. `Unk7F1F18F4` and
  `TUnk7F1F0768::Unk7F1F0C58` are still off: the original keeps the field
  in `f1` (the return register) from the load on.

## AFloatHudElement, ABarHudElement, AShieldBob, AGoddardSaveState: split by "bad_alloc"

<!-- archive: L20315-L20323 -->
- `AFloatHudElement.cpp` was six source files (six "bad_alloc" blocks,
  0x80046690-0x80046CA0): TUnk7F018898.cpp, TUnk7F019BD4.cpp,
  TUnk801959B8.cpp, TUnk7F01B184.cpp, TUnk7F01B398.cpp and
  AFloatHudElement.cpp. Each needs `toshi/TRenderName.h` right after `<new>`
  (`""` then the 8-aligned "[ERROR]"). All five helper files' `.rodata`
  matches; TUnk7F019BD4 links. Its `Update` writes `m_fUnkC4 =
  (TFLOAT)m_iUnkD8` before the two `0.0f` stores: the same code, but the
  int-to-float double then comes before `0.0f` in the pool, as in the
  original. `fn_7F019B70` (TUnk7F01C4FC) is in TUnk7F018898.cpp.

<!-- archive: L20324-L20328 -->
- `ABarHudElement.cpp`: TUnk7F015BD8.cpp and TUnk7F015E8C.cpp link. Their
  `.rodata` has constants of removed functions (`""`, -5.0f, 1.0f, 0.0f; and
  "Jimmy", "Timmy", "Bob", "Danny", 1.0f, 0.0f, 2.0f) supplied by TSTRIPPED
  stand-ins defined in each `.cpp`. In a header they come out after the
  vtable, the original has them before it.

<!-- archive: L20329-L20330 -->
- `AShieldBob.cpp`: TUnk7F1F0768.cpp and TUnk7F1F0CBC.cpp link; their zero
  word after "bad_alloc" is `AShieldDanny.h`'s stripped `""`.

<!-- archive: L20331-L20335 -->
- `AGoddardSaveState.cpp`: TUnk7F1D7108.cpp links. The zero word after
  "bad_alloc" in it, AGoddardSaveState.cpp and AGoddardSlotSelect.cpp is
  `TUnk7F20EFA4.h`'s `L""`; `AGoddardSlotSelect.h`'s `""` stand-in was
  removed (two zero words pushed the vtable 8 bytes down).

