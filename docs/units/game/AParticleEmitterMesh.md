# Unit notes: `game/AParticleEmitterMesh.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

- Everything but `Unk7` (`fn_7F234604`, 92.7%) VERIFIES; `Unk9` (the mesh
  render, was `fn_7F2350EC`) matches.
- `fn_7F234604` needs many values live across calls: six float registers
  and eleven GPRs (the eight colour bytes use r21-r28). The pRandom/pRandrsl
  and vPosition/vDirection addresses still sit in different registers; the
  frame has one extra 16-byte vector slot. It calls the ordinary
  `TRandom::GetFloat()` for every random value.

## Wrong float constants found by comparing each function's loaded values

<!-- archive: L21593-L21593 -->
  - game/AParticleEmitterMesh `fn_7F2350EC`: a lifetime of -1.0f marks an unused particle (not 1/255).

