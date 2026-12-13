# Unit notes: `game/Unk7F1B6EEC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Unk7F1B6EEC (linked NonMatching, 9 of 11 functions verify)

<!-- archive: L12592-L12592 -->
The unit is the AI's helper code plus `AAIWaypoint`: `Unk7F1B6EEC` (yaw in degrees from a direction: `AngleBetweenXZ(VEC_POSZ, v) * 57.295776f`, then `if (!(f >= 0)) += 360; if (!(f <= 360)) -= 360`), `Unk7F1B6F5C` (direction from a yaw; returns the vector), `Unk7F1B6FD8` and `ANTWorldEntity::Unk7F1B713C` (line-of-sight tests: the vector to the target, normalised, then `Unk7F063D0C`; with a radius above 0 `Unk7F0640D8` instead), the `AAIWaypoint` constructor and virtual destructor (vtable pointer at 0x2C), `GetFreeWaypoint` (fills the free list with 0x40 waypoints when empty, then `PopBack`), `T2GenericDList::PopBack` and the free list's static constructor and destructor.

<!-- archive: L12593-L12593 -->
- The two line-of-sight functions stay NonMatching. The original keeps the direction at 0x18 and the target position at 0x28 (direction declared first), builds the difference in a temporary at 0x38 and copies it with a copy-constructor style word copy (y, z, x, w). `TVector4 vDir; TVector4 vTarget; vDir = TVector4(x, y, z, w)` gets the stack layout and the store order right but copies through a pointer, which also moves two callee-saved registers (r30/r31 swapped). Tried `vDir = vTarget - pos`, `Set`, placement new, a named temporary: all worse.

<!-- archive: L12594-L12594 -->
- The flags byte at 0x28 is cleared by `for (TINT i = 0; i < 1; i++) (&m_uiFlags)[i] = 0;`: a counting-up loop over one element makes GCC emit the original's `subic.`/`bge` loop with a decreasing pointer. An array of one object with a constructor gives an ascending loop (`cmpwi`/`bne`) instead.

<!-- archive: L12595-L12595 -->
- Two removed (`TSTRIPPED`) inline functions leave constants in `.rodata`: 180.0f and 360.0f after `Unk7F1B6F5C`'s, and -1.0f and 0.0f after the second line-of-sight test. "bad_alloc" after them belongs to the next file (AAIWaypoint.cpp). This file's own block starts at 0x800975B0: `<new>`, `TRenderName.h`, `TTextureFactory.h`, then the constants (range 0x800975B0-0x80097650).

<!-- archive: L12596-L12597 -->
- A virtual destructor defined in this unit makes GCC 2.95 write every inline member of `AAIWaypoint` here too: `ClearFlags` became the free inline function `AAIWaypointClearFlags` (AAIPathFinder.cpp calls it). The free list's empty destructor (`AAIWaypointFreeList`, a `T2GenericDList` subclass) is what gives the unit its static destructor entry.

