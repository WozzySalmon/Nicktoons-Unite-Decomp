# Unit notes: `game/AParticleEmitRing.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1631-L1636 -->
- `game/AParticleEmitRing.cpp` (was `game/Unk7F230704.cpp`) has its real source but
  stays NonMatching: `fn_7F2307DC` (`Unk5`) still differs (257/260 instructions
  in the closest version; 256 differ with the final `GetFloat()` source). The
  class registration, both create functions, the implicit destructor, `Unk4`,
  the static initialiser and the global ctor/dtors all compare VERIFIED, and the
  unit's `.rodata` bytes match through the class name.

<!-- archive: L1637-L1644 -->
- The ring's single data word at 0x4 is the required "Radius" property
  (`lbl_80196D4C`). `Unk5` takes the emitter and the two output vectors from
  `AParticleEmitStrategy`'s declarations. It builds a matrix from the
  emitter's velocity (`a_pEmitter->m_pUnkC->m_vUnk90`, choosing `VEC_POSZ` or
  `VEC_NEGY` as the up vector when `Abs(dot(VEC_NEGY)) <= 0.9`), puts the
  particle on the matrix's X/Y axes at a random angle scaled by Radius and
  offset by `a_pEmitter->m_pUnkC->m_pUnk0->m_vUnk20`, then writes a random
  direction in [-1, 1) and normalises it.

<!-- archive: L1645-L1647 -->
- The random direction uses only `TRandom::GetFloat()` with local -1.0f/1.0f
  values, like `AParticleEmitSphere::Unk5`; no extra TRandom helper is needed.
  The angle uses `fn_7F28FE58` (sin/cos) with the 2π constant `lbl_801984D0`.

<!-- archive: L1648-L1653 -->
- ProDG's register allocation for `Unk5` still differs (r24..r31 instead of
  r23..r31, and the cached `m_pRandrsl` pointer and the -1.0f/1.0f constants
  are kept in different registers), and its frame is smaller than the
  original's. Several source forms (inline angle, pointer/reference
  parameters, local matrix/pointer variables, `operator+` versus explicit
  component adds, a local min/max helper) were tried without closing the gap.

