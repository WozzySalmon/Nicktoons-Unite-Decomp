# Unit notes: `game/AParticleEmitterQuad.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6705-L6739 -->
- `game/AParticleEmitterQuad.cpp` (was `game/Unk7F235448.cpp`) has its real
  source but stays NonMatching: `Unk7__20AParticleEmitterQuadf` and
  `Unk10__20AParticleEmitterQuadP9AParticlePvR8TVector4N33f` have the right
  calls, constants and data, but ProDG allocates the live pointers and floats
  differently (908 vs 982 and 284 vs 381 instructions; `fncmp` reports 969 and
  367 differing instructions). The other 9 functions are VERIFIED, the vtable,
  `.rodata` (0x800A7360-0x800A7488) and `.bss` (0x8012D934-0x8012D964) match;
  the two `_GLOBAL_` functions are UNVERIFIED as usual. The four function
  renames are in `symbols.txt`; the unit is linked NonMatching.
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

