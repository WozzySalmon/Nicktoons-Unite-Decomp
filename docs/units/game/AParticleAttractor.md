# Unit notes: `game/AParticleAttractor.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1012-L1020 -->
- `game/AParticleAttractor.cpp` (was `game/Unk7F22D7C4.cpp`) has its real
  source but stays NonMatching: `Apply` (fn_7F22D8F4, 292 instructions)
  has the same instructions in another register allocation. The original
  keeps `&TVector4::VEC_NEGY` in r24 for both its uses, saves r22-r31
  (ours r21-r31) and has a 0xF0-byte frame (ours 0xF8: 8 bytes more of
  locals). Reading the emitter pointer (the particle's 0x50, then 0xC)
  before the matrix copy puts its first load where the original has it.
  Everything else matches. The position flag is the emitter type's 0xDC
  (`AParticleEmitterType.h`).

