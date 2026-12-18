# Unit notes: `game/Unk7F1E3E68.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Effect units 7F1E1E94, 7F1E37D8 (split), 7F1F8024: first sources (all NonMatching, none linked)

<!-- archive: L12657-L12657 -->
- **`game/Unk7F1E37D8.cpp` is now two units.** Its `.rodata` has "bad_alloc" only after the first five functions' floats, so 0x7F1E37D8-0x7F1E3E68 (`TUnk7F1E37D8`, the walker's particle trail, plus the two `T2Vector<AParticleAffector *, 10>` Begin/End instantiations at 0x7F1E3E40/3E54) stays `game/Unk7F1E37D8.cpp` (no `<new>`), and 0x7F1E3E68-0x7F1E4F50 (the fleabot boss's shockwave ring `TUnk7F1E3E68`, its static `TUnk7F1F6E64` at `lbl_8012CFD0` and the static init/destroy functions) is the new `game/Unk7F1E3E68.cpp` (`.ctors`/`.dtors` moved with it). `AWalker.h` shrank its trailing pad (0xB10 to 0xB14) because the trail is 0x44 bytes.

<!-- archive: L12659-L12659 -->
- `TUnk7F1E3E68` (0x60 bytes, four `TRef<AModelInstance>` at 0, a timer, growth speed and radius, a `TUnk7F1F6E64` at 0x1C, a mode at 0x30, the position at 0x40, the owner at 0x50): constructor, destructor (`_._12TUnk7F1E3E68`, no `__asm__` on it: ProDG failed AFleabotBoss's array destruction with one), `fn_7F1E4D84` (gives the models back; the loop must be `for (TINT i = 0; i <= 3; i++)`, a pointer loop adds an entry test) and `fn_7F1E4E2C` verify. `Unk7F1E3FBC` (starts the ring: names the four models lazily, probes the floor with `Unk7F063950`, tilts the matrix, rotates the up and forward rows) now matches, written like `TUnk7F1E7DC8::Unk7F1E7F18`: the model loads in their own blocks, `TVector4(0, 0, 0, 10)` temporaries for the four colour calls with `vHit` declared after them, the collision singleton in a local, and the row swap through `GetBasisVector4`, `Negate3(v)` and `SetBasisVector4`. The original calls model 1's `Unk7F05BBDC` only after the lowered hit has replaced the raised translation, so model 1 never gets the raised one. `fn_7F1E47F4` (the update and the player search, same loop as AWalkerShockwave's slot 11) is written but differs only in register numbers (the original keeps one more value in a saved register and strength-reduces the player index to a byte offset).

<!-- archive: L12660-L12660 -->
- `!(a <= b)`, `!(a >= b)` and `if (a > b)` pick the original's `cror un,eq,..; bso` or `ble/bge`: in 47F4 `!(m_fUnk10 <= 2.0f)` and `!(m_fUnk10 >= 0.5f)` are what the original has (see AParticleScale).

