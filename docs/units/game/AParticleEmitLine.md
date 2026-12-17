# Unit notes: `game/AParticleEmitLine.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1494-L1520 -->
- `game/AParticleEmitLine.cpp` (was `game/Unk7F22FFEC.cpp`) has its real source
  but stays NonMatching: `Unk5` (fn_7F23015C) is 7 instructions off, all
  register numbers: the 0.0f constant in f11 (original f10) with two
  VEC_ZERO words in r9/r0 swapped. The random counter's register comes from
  `TRandom &rRandom = ...; TRandom *pRandom = &rRandom;` (see
  `docs/prodg/regs_loads_stores.md`, "`r0` or `r9` for an index"; it also
  matched AParticleEmitterQuad's `Unk7`). Declaring the random pointer
  first, after `vResult`, or `vResult(VEC_ZERO)`: no better. Every other function,
  the inline destructor, the static initialiser, `.rodata`
  (0x800A6D68-0x800A6E58) and `.bss` (0x8012D7E4-0x8012D814) match.
  - The class (0x10 bytes, parent AParticleEmitStrategy) emits particles along
    the emitter's velocity. `Unk4` reads "Width" (lbl_80196DE8, required,
    halved into +0xC) and "HalfAngle" (lbl_80196C80, an optional array of two
    values at +4/+8, converted from degrees and clamped to at most pi/2).
    Those two property names are the strings in the TPString8Initialiser table
    that the code's pooled-string pointers refer to. `Unk5` negates the
    emitter's velocity, picks a random angle between the two half-angles with
    a random sign, rotates the velocity around a vector perpendicular to the
    up vector lbl_800E8A70 (VEC_POSX when they are parallel), builds an
    orientation matrix from the result, and offsets the emitter's position
    (+0x20 of the object at +0 of its type at +0xC) along that matrix's first
    row by a random value in [-Width/2, Width/2]. The up vector for the matrix
    is VEC_POSZ when the direction is close to VEC_NEGY (|dot| > 0.9), else
    VEC_NEGY.
  - Added to existing headers: `PPropertyValue::GetFloat()` (fn_7F28B638,
    OpenBarnyard's name), `TMath::Unk7F28FC74` (clamp) and `TMath::Abs` in
    `include/toshi/TMath.h` (GCC emits one `fabs` for `__builtin_fabsf`).

