# Unit notes: `game/APropCurvePlatform.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8602-L8602 -->
- `game/APropCurvePlatform.cpp` (was `game/Unk7F14C7E8.cpp`) has its real source but stays NonMatching: 9 of 14 functions verify, the two compiler-generated global initialisers are UNVERIFIED as usual, and the 0x2F0-byte slot 11, 0x818-byte slot 90 and 0x248-byte slot 91 still differ (179, 502 and 62 instructions). Its `.rodata` is 0x80080348-0x80080700 and `.bss` is 0x8012AC00-0x8012AC30; outside the three vtables every byte of the compiled `.rodata` matches the original.

<!-- archive: L8603-L8603 -->
- `TUnk7F15000C` now holds a `TVector4` and has a converting constructor/operator that copies the four words, so slot 11 and slot 90 no longer pun between `TVector4` and `TUnk7F15000C`. Slot 32 uses `static_cast<ANTWorldEntity *>(&a_rObject)` and `static_cast<TObject *>(this)`; the 0x180 vector is a real `TVector4 m_vUnk180` member.

<!-- archive: L8604-L8604 -->
- `APropCurvePlatform` (0x280 bytes, parent `APropPlatform`) moves a platform along the curve through its list of 0x40-byte entries. Slot 11 picks three consecutive entry positions, slot 90 chooses a target and a direction and slot 91 evaluates `fn_7F28FEE8` (the four-point curve in `toshi/Unk7F28ED54`) with control handles scaled by 0.8, clamping to the end point and clearing three arrival flags. Slot 90's changed branch calls slot 88 twice when the translation equals the target and passes `(vStart, m_vUnk260, vEnd, vPos, increment)` to slot 91, as the original does; the remaining differences are register allocation.

<!-- archive: L8605-L8605 -->
- Only code-proven changes are in the shared headers: `APropPlatform.h` declares the virtual destructor, slot 87 returns `TBOOL` (the caller uses r3), slot 88 takes two vectors, an output vector and a step float, and the fields at 0x174..0x193, 0x1D4..0x1DF and 0x1F0..0x1F7 are named at their offsets. `APropLift.h` and `AJellyFish.h` got slot 88's code-proven argument list (and AJellyFish its `TBOOL` slot 87) because they declare the same `fn_7F15000C`/`fn_7F14FEEC` functions and the shared slot declarations must agree. Slots 90/91 are new in this unit (`tools/vtdiff.py` reports them as new against APropPlatform's vtable), so they are declared only in `APropCurvePlatform.h`; no base declaration with a stale `fn_` label remains. `fn_7F14ECA8` was renamed `_._13APropPlatform` with `tools/rename.py`: a destructor with an `__asm__` label makes ProDG fail to emit the base destructor call.

<!-- archive: L8606-L8606 -->
- Two `TSTRIPPED` inline members in the class header supply the empty string and TRenderName's error message that the original's `.rodata` has after `"bad_alloc"`; the original's message says "is to long" (one `o`), not "too long".

## APropPlatform family: constructors, slot 86/87/88, update and entry list

<!-- archive: L16299-L16299 -->
- `APropCurvePlatform::Unk90` was rewritten from the original's flow (518 vs 518, 266 differ: stack slots and register choice): slot 87 for the curve steps and slot 91 (`Unk91`, now by-value points) for the curve itself. `APropLift` and `APropPausedPlatform` call slot 88 where the old code called slot 87; their update functions are still far off.

