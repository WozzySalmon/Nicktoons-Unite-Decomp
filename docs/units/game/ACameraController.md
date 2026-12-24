# Unit notes: `game/ACameraController.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1490-L1490 -->
- Its `.rodata` is 0x80052AE0-0x80052BA8: the class name ends at 0x80052BA8 and the second `"bad_alloc"`, TRenderName's `[ERROR] ...` message, the two HAL names and the 1.0f at 0x80052C20 belong to `game/ACameraController.cpp`. `lbl_80052B90` had to be split at 0x80052BA8. All of this unit's strings and constants are emitted by four `static TSTRIPPED` stand-ins for code the original linker removed: an empty name (the four zero bytes at 0x80052AEC), the floats 0.5/10.0/1.0, the four `"Touched ..."` strings, and -1.0f. The empty name is a parse-time string, so the stand-in must be declared before `GetClass`; making the stand-ins `static` keeps GCC's `_GLOBAL_.I/.D` names based on `GetClass`.

## game/ACameraController.cpp (0x7F06FAC0-0x7F07496C): ACameraController, the camera controller (NonMatching)

<!-- archive: L12087-L12087 -->
- The unit is one class: `ACameraController` (include/game/ACameraController.h), an `ANTWorldEntityAnimated` (0x560 bytes) whose pointer is in `lbl_80195960`. It follows the players with the game `ACamera` (`m_pUnk164`) in five modes (`m_iUnk160`: 0 follow, 1 average of the players, 2 free/scripted, 3 fly-through model "ss_cam_pr"/"ss_cam", 4 a second animated model). Its vtable is `lbl_80052D98` (86 slots; it overrides 1, 5, 6, 11 and adds 81-84). `ACameraShake` (include/game/ACameraShake.h) is the 0x30-byte timed shake entry; the constructor keeps ten of them at 0x1E0.

<!-- archive: L12088-L12088 -->
- The singleton store/clear is an empty second base (`ACameraControllerSingleton`, as `TSingleton<T>` would be; it can't be that template because `ms_pSingleton` keeps its address name). It puts the store between `ANTWorldEntityAnimated`'s constructor and the vtable stores, and the clear after the members' destructors but before the base destructor: this is what made the destructor match.

<!-- archive: L12089-L12089 -->
- Verified (26 of 60 by `fncmp.py --all`): fn_7F06FB10, 7F070DB4, 7F070F60, 7F070FF4, 7F0710C4, 7F071614, 7F071634, 7F071664, 7F07186C, 7F07196C/70/74, 7F071F60, 7F07293C, 7F0729A4, 7F073004, 7F07300C, 7F073074, 7F0730D4, 7F073500, 7F073538, 7F0736D4, 7F073968, 7F0748A0, 7F074914, 7F074940. fn_7F07169C (slot 6) has 0 differing instructions but is UNVERIFIED (its two function-local statics, `lbl_80197374` and its guard `lbl_80197378`, are not named yet). The destructor (`_._17ACameraController` = fn_7F070468) differs only in the vtable bytes ($$) until the vtable's other overrides exist.

<!-- archive: L12090-L12090 -->
- The list functions fn_7F074788, 7F0747B4, 7F0747C8, 7F0747FC, 7F07484C, 7F074854, 7F074864, 7F07486C are `T2DList<ACameraTargetNode>` template copies (`PushBack`, `IsEmpty`, `PopFront`, `DeleteAll`, `Iterator::operator*`, `Iterator(const T2DList *)`, `Iterator(Node *)`, `PopBack`). They compare equal when the compiled copies (`template class T2DList<ACameraTargetNode>;` added to a scratch copy of the source) are paired by hand with `fncmp.py SYM=TGT`. `DeleteAll` needs the node to have a user-declared destructor (`~ACameraTargetNode() {}`): without one `delete` skips the null check. A `T2DList` array of empty-constructor elements (`ACameraShake() {}`, `TVector4() {}`) gives the empty `mtctr`/`bdnz` loops in the constructor.

<!-- archive: L12091-L12091 -->
- fn_7F06FB78 (constructor, `ACameraController(void *)`) has the same instruction count as the original (572) and the same call order; 186 words differ, mostly the order of the TRef acquire code for the model at 0xD0 (the original has two copies of it, one in each branch of the animation lookup, then a shared `Connect`) and `m_vUnk1B0`, which the original copies by words (`TVector2`'s copy constructor copies floats). Use `GetModelInstance()` for `TRef` temporaries: `GetModelRef()` returns a counted copy and adds 70 instructions per use.

<!-- archive: L12092-L12092 -->
- Idioms that fixed matches: an inline bool as `x != TNULL ? 1 : 0` (fn_7F070DB4, `li r0,1 / bne / li r0,0`); `!(a <= b)` and `!(a >= b)` chains for float tests that branch past the body (fn_7F073968); an inline `Dot3(const TVector4 &, const TVector4 &)` takes its operands through pointers (`addi r10, r3, 0x1A0`); `TVector4 *p = array; ...; TVector4 *pDest = p + i; *pDest = v;` gives `addi r11, r3, 0x3F0` ... `add r9, r11, r6` (fn_7F0730D4); placing `lbl_80197380 = x` before the multiply swaps the float registers (fn_7F0748A0); `TPString8Static`'s constructor is called through a free function with the constructor's mangled name as its `__asm__` label (a placement `new` adds a null check); `oSet = ptr` on a default `TRef` (not `TRef oSet(ptr)`) puts the pointer load after the zero store.

<!-- archive: L12093-L12093 -->
- Still differing: fn_7F06FAC0 (scheduling of `fmuls` against the constant load), fn_7F0705A8 (slot 11: the original's switch tree for cases 3 and 4 is `cmpwi 4; beq; blt`, mine tests 3 and 4 separately, and mine keeps one more register), fn_7F070878 and fn_7F0710F4 (temporaries of `TVector4` arithmetic land in other stack slots), fn_7F07188C (only the registers of `this` and the entry pointer are swapped), fn_7F0729AC (r9/r11 swapped), fn_7F072AA4 (the returned `TVector4` is forwarded differently). fn_7F0729AC is the override of slot 5 (`TBOOL Unk5(TINT, void *)`, calling `ANTWorldEntityAnimated::Unk5`); with it the vtable and the destructor match.

<!-- archive: L12094-L12095 -->
- Not written: fn_7F070A08, 7F070BCC, 7F071978, 7F071FC8, 7F072400, 7F072B04, 7F073118, 7F073730, 7F073A44, 7F073CFC, 7F073F6C, 7F0740C4, 7F074348, 7F07123C/71384/714CC (the three other pan functions, same shape as fn_7F0710F4 with `0x10` instead of `0x30` and `+` instead of `-`).

<!-- archive: L12145-L12145 -->
- Second round (swarm f5): also verified fn_7F070A08 (mode 1, player average; an inline `IsNotId4` helper returning TBOOL gives the `li r9,1 / bne / li r9,0 / cmpwi r9,1` form, and the count must be `TUINT` for the unsigned int-to-float conversion), fn_7F070BCC (mode 0/2 follow; the statics `lbl_80126A50/60`, `lbl_80197358..70` are written as externs with address names plus explicit guards, the float arguments come first in the helper declarations because GCC evaluates them first, and `TINT *piFirst = &s_iUnk8019736C` reproduces the `li r30, lbl@sda21` registers) and fn_7F073F6C (area blend; `ACameraArea *pArea = &world->m_pAreas[i]` then `pArea->m_iId` gives `add r9, r9, r4`). Written but still differing: fn_7F073730 (spring; the original holds `&sp8` in a register), fn_7F073CFC (mode 3/4 helper; extra `r27` in mine), fn_7F0740C4 (only the copy of 0x4C0 differs: 10 words), and the four pans fn_7F0710F4/7F07123C/7F071384/7F0714CC.

<!-- archive: L12146-L12146 -->
- The slot-6 function-local statics are now named `s_fSavedFOV.1440` (`lbl_80197374`) and `_.tmp_0.1441` (`lbl_80197378`) in symbols.txt, like the other `_.tmp_` names (not `scope:local`). fn_7F07169C still says UNVERIFIED: fncmp can't check data in `.sbss` (no bytes), so a function with function-local statics in `.sbss` can't reach VERIFIED. Its 116 instructions all match.

<!-- archive: L12147-L12148 -->
- Not written (still large): fn_7F071978 (0x5E8), 7F071FC8 (0x438), 7F072400 (0x53C), 7F072B04 (0x500), 7F073118 (0x3E8), 7F073A44 (0x2B8, uses `cmpwi cr7` and `mfcr` to return a flag), 7F074348 (0x440).

## Small fixes from the one-instruction-longer list

<!-- archive: L18016-L18021 -->
- `ACameraController::MoveBack/7F07123C/7F071384/7F0714CC` (game/ACameraController.cpp,
  the free camera's move steps) build the new position in a local and
  store it with `SetTranslation(vNew)` through a reloaded `m_pUnk164`. The
  four pans and `GetForward` verify with an inline `CopyCameraAxis` that
  copies the basis vector by reference and sets w to 1.0f. This schedules
  the constant load earlier than setting w directly in the caller.

## game/ACameraController (camera controller) `.rodata`

<!-- archive: L21437-L21438 -->
- Owns `.rodata` 0x80052BA8-0x80053058 (block 190): `toshi/TTextureFactory.h`
  after `<new>`, functions in address order (one-piece `splitunit`).

<!-- archive: L21439-L21446 -->
- The hand-written static initialiser (`fn_7F0748A0` with the `_GLOBAL_.I/D`
  callers `fn_7F074914`/`fn_7F074940`) is now three real globals
  (`lbl_80197380 = lbl_801984CC`, `lbl_80197384 = lbl_801984CC * 0.75f`,
  `TPString8Static lbl_80126A80 = "flythru"`); the compiler writes the
  static initialiser after the templates and the vtables, as the original
  does, with "flythru" and 0.75 at the end of the pool. Symbols renamed to
  `__static_initialization_and_destruction_0` and
  `_GLOBAL_.I/D.Init__12ACameraShakeRC8TVector4ffiff`.

<!-- archive: L21447-L21448 -->
- `ACameraController::GetLookAtCopy` is `TSTRIPPED` and defined inline after the class
  (the unit writes every inline member; the original has no copy).

<!-- archive: L21449-L21451 -->
- Stand-ins: the unread words 0x20000000, 0x40000000 before `AddPoint`
  (a two-float stripped function) and a trailing -1.0f.

