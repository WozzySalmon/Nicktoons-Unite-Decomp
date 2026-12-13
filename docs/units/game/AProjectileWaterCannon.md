# Unit notes: `game/AProjectileWaterCannon.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8914-L8920 -->
- `game/AProjectileWaterCannon.cpp` (was `game/Unk7F1896A4.cpp`) has its real
  source but stays NonMatching. It is a 0x60-byte AProjectile with a state at
  0x54: state 1 traces a line with fn_7F063540, skips jellyfish harvesters and
  Calamitous, and calls the hit helper; state 2 shrinks the water spray's scale
  as its lifetime counts down. The effect at 0x44 is released with
  fn_7F22CF48(0, 1); the model at 0x48 is a `TRef<AModelInstance>`, released by
  assigning TNULL and unregistered with fn_7F05F410.

<!-- archive: L8921-L8925 -->
- 10 of 16 functions verify: the five class functions, the constructor, Unk07,
  Unk05, Unk7F18A24C and the static initialiser. Unk03 and the hit helper
  fn_7F189BE0 differ in local stack/register allocation; Unk06 and the
  deleting destructor differ only in when main's TRef null pointer is
  materialised (4 and 8 instructions respectively).

<!-- archive: L8926-L8932 -->
- The newest main headers are used unchanged: AJellyFishHarvester from
  AWeaponShrinkGunTargets.h, TMatrix44::IDENTITY, main's TRef and
  AModelInstance::Unk7F05BBDC(const TMatrix44 &), main's TUnk7F0649HitArray,
  main's seven-argument AEntityHash::Unk7F075B94, the pointer-returning
  TUnk801958E8::Unk7F063540 and its five-argument Unk7F063950. The hit target is
  `TUnk7F063540Hit::m_pUnk34` at +0x34; no extra target member or forward
  declaration was needed.

<!-- archive: L8933-L8937 -->
- fn_7F063950's asm reads only r4..r8: r9/r10 in the original are leftovers
  from the four-word copy of vStart into a stack vector immediately before
  the call. The source now makes that copy as a normal `TVector4 vPosition(vStart)`
  and passes its address; the two int pun arguments and the derived search
  view are gone.

<!-- archive: L8938-L8942 -->
- The pooled strings lbl_80197078/lbl_80197080 are declared in this unit's
  header with their address labels. The empty string in .rodata comes from
  TRenderName.h's inline SetName (via TTextureFactory.h) and the -1.0f at
  0x8008C628 is Unk03's hit-record initialiser, so the class needs no
  UnkStripped stand-ins.

<!-- archive: L8943-L8946 -->
- Both TUnk80195B1CObject and TUnk7F0F5E48Object (main's object at +0xC) have
  a real TFLOAT m_fUnk30 at offset 0x30: main's m_aUnk20 is split into 0x10
  bytes, the float and four bytes of padding. No union or cast is used, and
  all other units still build with these additions.

<!-- archive: L8947-L8950 -->
- No reinterpret_cast, type-punning union or __builtin_memcpy remains in this
  unit's source. The projectile's TObject at +8 is `&m_vUnk10`, the player
  entity uses static_cast, the const vector argument uses const_cast, and the
  effect pointer is TUnk7F22CF48Obj * with m_vUnk20/m_vUnk30 members.

## Model release: test the reference first

<!-- archive: L15810-L15817 -->
- The original releases a model held in a `TRef<AModelInstance>` as
  `if (ref) { AModelInstance *p = ref.Get(); ref = TNULL; mgr->Unk7F05F410(p); }`.
  Drafts wrote it without the test, or with the test on `Get()`'s result;
  both give different code. With the test first, these destructors match:
  AProjectileWaterCannon, APropPortal, ASyndicateGruntW,
  AProjectileGhostWail, APropPrismMain, AWeaponFreezeRay,
  APickupInvulnerability, and AProjectileGhostRageVortex (which also reads
  the manager inside its loop instead of once before it).

<!-- archive: L15818-L15824 -->
- Applied across all model-releasing code (kept only where nothing got
  worse): `~AProjectileAirBlastVortex`, `~AWeaponAirBlaster`,
  `~APropCalamitousBarrier`, `~AProjectilePopperMine` and the `Unk06`
  deactivation of AProjectileCrockerSpawnGrunt, AProjectileCrockerToyBlast
  and AProjectileWaterCannon now match; `~APropShieldGenerator`,
  `~AWeaponFoamGloves` and AProjectilePopperMine's `Unk06` moved closer.

## game/AProjectileWaterCannon (.rodata matches)

<!-- archive: L21585-L21585 -->
- The constants in `Unk03` and `Unk7F189BE0` had been read one label off. The original: `Unk03` sets `m_vUnk20` to (0, 0, 0, 1); `Unk7F189BE0` probes 3.0 down, rejects a hit when `fabs(normal . VEC_POSZ) >= 0.9f`, moves the hit point by `vHit.y += -0.02f` and uses it as the matrix translation, calls `Unk7F05C5A0(0.0f)`, sets `m_fUnk4C = 1.0f - fDistance * 0.33333334f` and `m_fUnk50 = 0.0f`.

<!-- archive: L21586-L21587 -->
- No `game/TUnk7F20EFA4.h` (its `L""`), and a `TSTRIPPED` -1.0f stand-in before the vtable: the pool matches word for word (+100, the constructor). Both functions are still far off in structure.

## Wrong float constants found by comparing each function's loaded values

<!-- archive: L21597-L21598 -->
  - game/AProjectileWaterCannon and TUnk7F057970: see their own entries.

