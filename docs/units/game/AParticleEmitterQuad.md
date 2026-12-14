# Unit notes: `game/AParticleEmitterQuad.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6705-L6739 -->
- `game/AParticleEmitterQuad.cpp` (was `game/Unk7F235448.cpp`) stays
  NonMatching. `Unk7` is at 99.6%: the only differences are in the inlined
  `TRandom::RandRaw`. In 6 of its 7 copies the original keeps the decremented
  count in r9 (`subi r9,r9,1` ... `slwi r9,r9,2; lwzx r0,r29,r9`, r29 being
  `&m_pRandrsl` shared by all the calls); ours puts it in r0. Only the first
  copy (where `&m_pRandrsl` is formed afresh) uses r0 in the original.
  AParticleEmitRing (Matching) has the same shape and uses r0 throughout, and
  so do AParticleEmitterMesh, AParticleEmitterSprite, Unk7F2247B0 and
  Unk7F226548's fn_7F228200. In our compile the shifted index (local-alloc)
  takes r0, and the count prefers it (global.c preferences: r0, then r9).
  Spellings of RandRaw (separate decrement, result local, else-return, TINT
  index, `m_uiRndCnt[m_pRandrsl]`) and of the TRandom pointer (reference,
  ARandom pointer) don't change it; pointer arithmetic does, but stops the
  base being shared. `Unk10` matches.
  - No Toshi decomp has this class. Its name is the TClass name string in the
    unit's `.rodata`; the functions keep their parent's slot names or their
    addresses. `Unk7` creates a particle, copies Mesh's basic randomisation,
    then builds an orthonormal basis around the emitter direction (VEC_NEGY
    unless nearly parallel, then VEC_POSZ) and stores the corresponding Euler
    angles in the particle. `Unk10` returns four quad corners: a flat, scaled
    square for flag 1 (using `TUnk7F21D4E8`'s vectors at 0xF0-0x120 and
    `TMath::Lerp(0.7071, 1, 2*abs(angle-0.5))`), otherwise a rotated square,
    transformed by the particle's matrix at 0x6C or by a quaternion built from
    its rotation vector.
  - The shared `Unk10` slot keeps main's declaration: particle, unused `void *`
    (r5 is overwritten by `lwz r5,0x10(r30)` before it is read), four
    `TVector4 &` corners (r6-r9) and a float. The quad's override uses
    `TVector4::AsVector3()` where the original calls the TVector3 functions.
    Main's AParticleEmitterMesh override already has this signature, so no
    header declaration was added to or removed from Mesh.
  - `include/game/AParticleEmitter.h` gains `TUnk7F234660::m_vUnk30`, the
    emitter direction the quad's `Unk7` turns into Euler angles.
    `AParticleEmitterType` gains `m_vUnkC0` and the embedded `m_oUnkD0` at 0xD0
    (now a `T2DList<TUnk7F234350>`; it was the placeholder `TUnk7F2342E4`): the
    emitters call `fn_7F2342E4` and `fn_7F23437C` with `emitterType + 0xD0` in
    r3, so it is an object, not a pointer (as in AParticleEmitterSprite).
    `TUnk7F21D4E8` gains its four corner vectors at 0xF0-0x120.
  - `fn_7F311380`, `fn_7F3115AC` and `fn_7F312088` are declared as
    `TMath::Unk7F...` with `__asm__` labels, since no Toshi decomp names those
    maths functions (acos, atan2 and sqrt in effect).

