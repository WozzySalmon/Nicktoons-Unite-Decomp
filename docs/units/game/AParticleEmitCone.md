# Unit notes: `game/AParticleEmitCone.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1593-L1609 -->
- `game/AParticleEmitCone.cpp` (was `game/Unk7F22F9FC.cpp`) has its real source
  but stays NonMatching: every function matches except `Unk5` (fn_7F22FB44,
  226 instructions). Its operations, calls, constants and branch conditions are
  the same as the original's, but GCC's register allocation and frame layout
  differ (218 of 226 instructions; the original keeps the emitter in r23 and
  its direction copy in r28, spills f30/f31 and has a 0x148-byte frame, while
  this source gives r22/r30 and a 0x138-byte frame). Keeping `fMinAngle` and
  `fMaxAngle` as named locals reproduces the original's f30/f31 spills and its
  `fsubs`/`fcmpu`/`cror un,eq,gt` sequence; the shorter `fAngle = m_fUnk4`
  form gives 225 differing instructions.
  FRAMEGAP: the 16 extra frame bytes are an unused slot at 0xE0 between
  the two quaternions (an unused `TVector4` there gives the original's
  0x148 frame and 68 off; not written). Left: the original copies the identity into both
  quaternions straight to `r1` offsets (ours through a register holding the
  quaternion's address), keeps 2*pi in f31 from before the random call, and
  passes the emitter direction from a saved register; `TFLOAT fTwoPi`,
  `AsVector3()` and copy-initialised quaternions each made it worse.

<!-- archive: L1610-L1621 -->
- The class uses the real parent declarations: `Unk4(const PProperties*)`
  and `Unk5(AParticleEmitter*, TVector4*, TVector4*)`; the emitter's velocity is
  `a_pEmitter->m_pUnkC->m_vUnk90` and its position is
  `a_pEmitter->m_pUnkC->m_pUnk0->m_vUnk20` (AParticleEmitter.h). The shared headers
  `AParticleEmitStrategy.h`, `AParticleEmitterType.h`, `PPropertyReader.h` and
  `TMath.h` already have those signatures, `GetFloat`, the clamp
  and `Abs`. `TRandom::GetFloat()` is used as it is, on a local `TRandom` (the
  original constructs one at 0x7F22FBA4).
  The "ConeHalfAngle" property is an array of two floats in degrees, converted
  with pi/180 and clamped to pi/2; Unk5 tilts the emitter's direction by a
  random angle in that range and turns it by a random multiple of 2*pi around
  the emitter's direction.

<!-- archive: L1622-L1625 -->
- The implicit destructor of a derived class with no destructor of its own is
  emitted in the derived unit under the derived class's mangled name
  (`_._17AParticleEmitCone`) but stores the *parent's* vtable and calls
  `_._7TObject`; it matches fn_7F22FF64 after that rename.

<!-- archive: L1626-L1630 -->
- The unit's `.rodata` is 0x800A6C80-0x800A6D68 only: the next source file
  (AParticleEmitLine's `"bad_alloc"` block) starts at 0x800A6D68. The four
  constants at 0x800A6CF8-0x800A6D04 are read through extern labels; declaring
  a scalar extern with an `__asm__` name gives ProDG an sda21 reference, while
  an incomplete-array declaration gives the original's `lis`/`@l` pair.

