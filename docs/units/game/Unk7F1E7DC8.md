# Unit notes: `game/Unk7F1E7DC8.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Unk7F1E7DC8 (linked NonMatching; 9 of 10 functions verify)

<!-- archive: L12679-L12679 -->
`TUnk7F1E7DC8` (include/game/TUnk7F1E7DC8.h, 0x50 bytes; APlankton keeps two) is the plankton boss's shockwave: two `TRef<AModelInstance>` ("fx_planktonbossshockwave" and its `add` twin), a time at 0x8, a growth speed at 0xC, a radius at 0x10, a `TUnk7F1F6E64` at 0x14 (`.rodata` 0x8009C460-0x8009C560, `.bss` 0x8012D014 holds the static `TUnk7F1F6E64(0, -0.5f)` the update reads).

<!-- archive: L12680-L12680 -->
- Verify: constructor (member init list `m_fUnk08(0), m_fUnk0C(0), m_fUnk10(0), m_oUnk14(0.25f, 0.0f)`), destructor (`Release()`, then the members' destructors), `Release` (`for (TINT i = 0; i < 2; i++)`: a signed index gives the original's `cmpw`/`ble` do-while; a pointer loop does not), `IsActive`, the static's update helper and the static initialiser.

<!-- archive: L12681-L12681 -->
- `Unk7F1E7F18` (start: finds the floor with `Unk7F063950`, lays both models on it with the matrix of the normal; UP = -FORWARD and FORWARD = the old UP) now matches: the collision singleton is read into a local before `vFrom`, `vOld` and `vNeg` are declared before they are filled with `GetBasisVector4` (so `vOld` reuses the `operator+` temporary's slot at 0x48), `vNeg.Negate3(vNeg)`, and the three member stores at the end go 0x8, 0xC, 0x10.
- Not matching: `Unk7F1E8444` (update: alpha 2t up to 0.5 then falling, radius += speed*dt, pushes players inside the ring through their shield or directly with `Unk7F084650(sender, 0x57, ...)`). Written from the whole asm; what differs is the frame layout (aggregates get stack slots in declaration order from 0x8 up and scalars whose address is taken come last; sibling blocks share slots, but the original's `vHit`/scale vector sharing at 0x8 was not found) and one extra FP register for the `0.0f` literal of `TMath::Max`.

<!-- archive: L12682-L12682 -->
- `TUnk80195B1CObject::m_aUnk54` was split to name the float at 0x60 (`m_fUnk60`).

<!-- archive: L12683-L12684 -->
- `symbols.txt` locals: `__static_initialization_and_destruction_0`, `_GLOBAL_.I/.D.__12TUnk7F1E7DC8` stay `scope:local`; `lbl_8012D01C` was merged into `s_oUnk7F1E8978` (0x14 bytes).

