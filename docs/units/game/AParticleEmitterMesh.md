# Unit notes: `game/AParticleEmitterMesh.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L2082-L2086 -->
- `game/AParticleEmitterMesh.cpp` (was `game/Unk7F234504.cpp`) has its real source but stays NonMatching: `fn_7F234604` (756 vs 698 instructions, 738 differ) and `fn_7F2350EC` (122 vs 151, 143 differ) do not match yet. The other 11 functions, including the TClass setup, VERIFY.
  - AParticleEmitterMesh (0x20 bytes, same size as AParticleEmitter) makes a new particle from random values in the emitter type's ranges (position from an emit strategy or a box, size, velocity, age, rotation, scale, colour), then renders its particle list with a matrix built from each particle's rotation and calls the listeners at `AParticleEmitterType+0xE0`. Its vtable has 11 slots: the five inherited from AParticleEmitter (fn_7F232948, fn_7F2344A8, fn_7F232A70, fn_7F232B60 and the destructor/GetClass/Delete) and five overridden. `Unk8` (returns -1) is the only inline virtual function: the original emits it after the static initialiser, the destructor before it.
  - Both create functions allocate a 0x20-byte object from `lbl_800E86D0[0]`; an `operator new(size, TMemory::MemBlock *)` overload in TMemory.h reproduces the TMalloc arguments. The constructor calls fn_7F232744 and stores the vtable; TDEFINE_CLASS's ordering does not match this unit's function order, so the registration functions are written out in source order.
  - `fn_7F234604` needs many values live across calls: six float registers and eleven GPRs (the eight colour bytes use r21-r28). Keeping the rotation ranges as locals gets the prologue and the `this` register to match, but the pRandom/pRandrsl and vPosition/vDirection addresses still occupy different registers; the frame has one extra 16-byte vector slot. It calls the ordinary TRandom::GetFloat() for every random value. `fn_7F2350EC` needs the particle loop in a stack slot and the render matrix copied from `lbl_8012EE10` per particle (ProDG otherwise hoists the global's address into a saved register).
  - Placeholder headers added: `game/AParticleEmitterMesh.h`, `game/TUnk7F2352D8.h` (the render listener). `game/AParticleEmitter.h` now declares AParticleEmitter as a TObject with its 11 virtual slots, its 0x20-byte layout and the two member functions its emitters call; `game/AParticleEmitterType.h` names the offsets read by the mesh emitter.

## Wrong float constants found by comparing each function's loaded values

<!-- archive: L21593-L21593 -->
  - game/AParticleEmitterMesh `fn_7F2350EC`: a lifetime of -1.0f marks an unused particle (not 1/255).

