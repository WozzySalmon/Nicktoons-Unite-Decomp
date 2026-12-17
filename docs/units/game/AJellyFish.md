# Unit notes: `game/AJellyFish.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6488-L6492 -->
- `AJellyFish` needed one addition to main's header: `m_iUnk264` at 0x264 (with
  padding to keep size 0x280), read by slot 35. Its `Unk7F0D4B14()` return type
  was changed from `void` to `TINT`, proved by the original's r3 result compared
  with 1 here and by the function's own code; AJellyFishSchedule ignores the
  result and still builds.

<!-- archive: L8837-L8846 -->
- `game/AJellyFish.cpp` (was `game/Unk7F0D38A4.cpp`) has its real source but stays NonMatching: 22/33 functions, all three vtables, the 12 static strings and the static initialiser match; nine constructors/slots still differ in register allocation or switch scheduling.
  - `AJellyFish` is a 0x280-byte `APropPlatform`: it creates an `AJellyFishBehaviour`, an `AJellyFishSchedule`, an `AStaticMotor` (and an `AAINavigator` on request), builds an `APropTramp` named "jellyfish_giant", and swims between its waypoints. Its three vtables are main (99 slots), TObject (3 slots) and TUnk7F13ED24 (2 slots); the last is `_vt.10AJellyFish.12TUnk7F13ED24` (12 characters in the class name).
  - The 12 pooled animation strings are file-scope `TPString8Static`s; the unit's `.rodata` starts with `<new>`'s `bad_alloc` and TRenderName's "[ERROR]" message, then "jellyfish_giant", the constructor's floats, the vtables and the strings. All of that layout matches.
  - Main's declarations are used for slots 85 (`Unk7F150928()`), 86 (`(TUnk7F15000C, TUnk7F15000C, TFLOAT)`), 88 (`Unk7F14FEEC()`) and for `APropTramp(const TPString8 &, APropPlatform *)`. Slot 89 is the one exception: `fn_7F0D43AC` reads the other entity in r4, so its declaration takes `ANTWorldEntity *` in both `APropPlatform.h` and `APropLift.h`. Slot 96 follows main's `TVector4 &a_rOut` out argument (its mangled name changed accordingly).
  - Main already had `Unk7F150388`, `m_fUnk190`, `m_iUnk1F0` and slot 88's `(const TVector4 &, const TVector4 &, TVector4 *, TFLOAT)` declaration; those were kept and used. Only slot 89's `ANTWorldEntity *` argument was re-applied (asm-proven), with `APropLift.h` updated to agree. `ANTEntityManager` (formerly ANTEntityManager), APlankton's moved fields, TRenderInterface's keyframe manager, `Unk7F23AB94` and `Unk7F063540`'s new pointer return are not used by this unit. All 22 matching functions still match.
  - `ANTWorldEntity.h`'s own `m_aUnk88[0xC]` was split into `m_iUnk88`, `m_fUnk8C` and `m_fUnk90` (the same three fields, no new pad taken from main's `m_pUnk94`), and `Unk7F082520` was re-declared from `fn_7F082520`; nothing in this unit uses `ANTEntityManager`/`ANTEntityManager`. All 22 previously matching functions still match.
  - `APropPlatform::m_oUnk1B0` and `m_oUnk1C0` are `TVector4`, so the unit uses them directly; every `*(TVector4 *)&` pun and the accessor in `AJellyFish.h` were deleted. `AJellyFishSchedule.cpp` may not be edited, so `AJellyFishSchedule.h` maps its old `m_vTranslation1C0` spelling to `m_oUnk1C0` for that compile-only source; the original bytes read 0x1C0.
  - `AJellyFishSchedule.cpp` still spells the 0x1C0 position `m_vTranslation1C0`; `AJellyFish.h` maps that name to a local inline accessor for the real `m_oUnk1C0` (`TUnk7F15000C`), so `TUnk7F15000C` stays a plain POD and slot 86 passes the member by value without extra copies. Component searches use `((ANTWorldEntity *)this)->FindComponent<AJellyFishSchedule>()`, main's inline helper.
  - `fn_7F14ECA8` (APropPlatform's virtual destructor) was renamed to `_._13APropPlatform` with `tools/rename.py`: ProDG drops a call to a destructor that keeps an `__asm__` name.
  - `T2DynamicVector<TUnk7F14E150>::Size()` (the template instance at 0x7F0D5074, emitted here) and `TUnk801958E8::Unk7F062DA0` are called with their real signatures; the latter returns a hit pointer (its old header declared `TINT`), so `TUnk801958E8.h` and `TUnk7F063110.h` were connected for that call. The counted model is read with `m_pAnimD0->GetModelRef()`; no counting code is written here.

## Small fixes from the one-instruction-longer list

<!-- archive: L17975-L17977 -->
- `AJellyFish::Unk7F0D4A00`: `if (... == 0) { PlayAnimation(...); return
  TFALSE; } return TTRUE;` (an early `return TTRUE` puts the true block
  first and adds a branch). VERIFIED.

<!-- archive: L17978-L17980 -->
- `TUnk7F1B8028Callback::Unk1` (AAIBehaviour): `if (m_pUnk04 == a_pEntity
  || !a_pEntity->Unk7F084680()) return TFALSE; return TTRUE;` (the slot 44
  call is skipped for the excluded entity). VERIFIED.

<!-- archive: L17981-L17987 -->
- `TUnk7F111F98`'s "Unk7F112050" is its constructor (`: m_iUnk0(0) {}`):
  the empty counted loop is the 0x24 waypoints being built (their
  `TVector4` has an empty constructor). The permuter's `do { } while (0)`
  match marked the boundary between the init list and the member array.
  `ACrockerBehaviour::Unk7F111F98` is then `m_pUnk128 = new
  TUnk7F111F98;` (plain `new`, no null test). Renamed to
  `__12TUnk7F111F98`; both VERIFIED.

<!-- archive: L17988-L17991 -->
- Not fixed: `TUnk7F196928::Unk7F196AA8` (AWeaponPhaseShift) puts its two
  tree iterators 8 bytes apart in a 0x28 frame (by-value `Begin()`/`End()`
  temporaries of a real `T2RedBlackTree` iterator, likely); the stand-in
  pointer locals give 4 apart.

<!-- archive: L17992-L17995 -->
- `APropTravelator::Unk7F1528A0` (game/Unk7F1522BC.cpp) reads its own
  three-name table `lbl_800B81C0` (0xC bytes, after APropMiniGameTrigger's
  `lbl_800B81B4`); indexing `lbl_800B81B4[3 + i]` gave the folded address
  one instruction earlier. VERIFIED.

<!-- archive: L17996-L17999 -->
- `TUnk7F02FA7C::Unk7F02FAC8` (game/Unk7F02E34C.cpp): `m_pEntries = new
  TUnk7F2ABEBCEntry[4]; m_iCount = 4;` (the array pointer straight into the
  member gives the original's register order) and
  `Unk7F02FCFC(m_bUnk9 == 1)` (`xori; subfic; adde`). VERIFIED.

<!-- archive: L18000-L18004 -->
- Left in game/Unk7F02E34C.cpp: `TUnk801956B4::Unk7F02E498` (31 vs 61)
  never reads its `TINT` argument; the original stores the never-set r28
  into the entry's 0x10 word after building a default entry
  (`{-1, -1, 7, 0}, 5, 4, 0`) and copies the command through a temporary
  twice.

<!-- archive: L18005-L18007 -->
- `TUnk80195AE0`'s constructor (game/Unk7F0C3DA8.cpp, `fn_7F0C3DA8`, now
  `__12TUnk80195AE0`) doesn't set `ms_pSingleton` itself: the
  `TSingleton` base constructor's store is the only one. VERIFIED.

## game/AGhostPirateSchedule.cpp linked (Matching)

<!-- archive: L18044-L18050 -->
- `AJellyFish::Unk7F0D48F4` is one switch over {2, 0x2F, 3, 0x2E, 0x2D,
  0x31, 0x30} (0x2D was an `if` before it): the missing `case 0x2F` plays
  "Awake2" like the inner `case 4`, and GCC's cross-jumping merged the two
  blocks, so its compare branches into the inner switch. Found by
  compiling every one-extra-label variant and comparing the compare tree
  (only 0x2F gives the original's); the label's position after `case 2`
  gives the block order. VERIFIED.

## GetTranslation() sweep (closer only)

<!-- archive: L21717-L21722 -->
- `tools/trysub.py` tried the inline `GetTranslation()` for `m_vTranslation`
  reads in 88 units. `p->m_vTranslation` never improved; a bare
  `m_vTranslation` (on `this`) did in 6 files (AJellyFish 69 -> 40,
  ADoomsdayTrooper 41 -> 25, AJellyFishHarvester 2848 -> 2685, ACrocker,
  AMiniFleabot, APropGeneratorMain). No new matches.

