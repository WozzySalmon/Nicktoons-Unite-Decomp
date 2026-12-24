# Unit notes: `game/TUnk7F05ABDC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F055728.cpp, round eight (vector instances, destructors, AModelInstance base)

<!-- archive: L12359-L12359 -->
- `TUnk7F05ABDC`'s 0x44 field is a `ACollisionModelSet *` (the collision set from `ACameraCollisionEdge.h`, virtual destructor through its vtable at 0x90). With it the cache's destructor (`_._12TUnk7F05ABDC`) verifies. `fn_7F05AF44` (make the collision set) returns `TFALSE` and verifies.

<!-- archive: L12360-L12360 -->
- Second part of round eight. Verified: both constructors (`fn_7F05ABDC`, `fn_7F05AD30`: the counter and `m_pModel(TNULL)` go in the initialiser list, and the four fields are written `m_pCollision`, `m_iUnk48`, `m_iUnk4C`, `m_iUnk50`), `fn_7F05AFAC`, `fn_7F05B034`, `fn_7F05B3CC` (searches for the `'\\'` character, with one position variable set to 0 before the path copy and reused by both loops) and `fn_7F05B68C`. `fn_7F05B3CC` and `fn_7F05B4E8` are non-static members (the callers pass `this` in r3), and `fn_7F05B4E8` returns the `TString8` by value.

<!-- archive: L12361-L12361 -->
- The original reads `TString8::m_pBuffer` directly where a `const TCHAR *` is passed (`lwz r4, 8(r1)`), not through the out-of-line `operator const TCHAR *`: `fn_7F05B034`, `fn_7F05B10C` and `fn_7F05B4E8` use `.m_pBuffer`.

<!-- archive: L12362-L12362 -->
- The update, draw and remove loops (`fn_7F05B5C0`, `fn_7F05B68C`, `fn_7F05B290`) walk the instance list with iterators: `End()` into a local first, then `for (it = Begin(); it != itEnd; ++it)`. The two calls are the vector's `End`/`Begin` instances, which sit in `game/AMultiViewportManager.cpp` (they were named there as `TUnk7F053798::Unk7F0543D8`/`Unk7F0543EC` with a cursor struct; renamed to `End__`/`Begin__t15T2DynamicVector1Zt4TRef1Z14AModelInstance`). Still differing: `fn_7F05B5C0` (where `fmr f1, f31` is placed) and `fn_7F05B290` (the original reloads the index for `++it`; the build keeps it in a register), `fn_7F05B10C` (the allocation is 0xC0 bytes in the original, but `sizeof(AModelInstance)` is 0xBC here, and the name temporary's address is kept in one register more), `fn_7F05B4E8` (the counter `lbl_8019587C` is reached as `li r10, lbl@sda21`, which an aggregate of at most 8 bytes gives; its real type is unknown).

## game/TUnk7F05ABDC (.rodata matches)

<!-- archive: L21569-L21570 -->
- No `game/TUnk7F20EFA4.h` (its `L""` isn't in the original); a `TSTRIPPED` stand-in gives the unreferenced 1.0f before Unk7F05B034's `".trb"` (+200 data).

