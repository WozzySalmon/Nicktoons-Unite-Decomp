# Unit notes: `game/ASSeqController.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8620-L8620 -->
- `ASSeqController::m_pFade` at 0x5C is confirmed by both float loads in Update (0x8/0xC of the fade) and the FadeOut call in Stop.

<!-- archive: L8621-L8621 -->
- Using main's ANTWorldEntity slots changes nine call sites that matched with the old local declarations: their signatures differ from the arguments the original passes, so those functions no longer match (39/49 before, 31/49 now). The real slots are kept.

<!-- archive: L8622-L8622 -->
- No unions: `ASSeq.h` now declares one instruction struct per command type (`WaitInstruction`, `FadeInstruction`, `VoiceInstruction`, `MessageInstruction`, `CommandInstruction`, `SubtitleInstruction`, `MiniGameInstruction`, `VoiceUpdateInstruction`) and each handler casts `m_ppTracks[i]` to the struct whose field types the asm shows at that offset.

<!-- archive: L8623-L8623 -->
- `Stop` now uses `ASoundManager::ms_fVolume3` (declared at lbl_80197C6C in main's ASoundManager.h) instead of a local extern, and it verifies. The destructor no longer calls `m_oFlags.~ASSeqFlag()` explicitly; the implicit member destructor gives the same code with fewer differences. `MessageInstruction::m_szName` and `SubtitleInstruction::m_apUnk30` have their real pointer types. `Unk7F2392F4`, `Unk7F239364` and `Unk7F2393D0` have identical bodies: their three original asm bodies were compared instruction for instruction, and their unused `pInst` locals were removed.

<!-- archive: L8624-L8624 -->
- The four actor-event update functions now use the control flow in the asm: early return when there is no actor; the mini-game block in Unk7F239E34 is reached only in that case.

<!-- archive: L8625-L8625 -->
- The four actor-event update functions now call main's entity slot 7 `Unk7(TINT, void *, TFLOAT)` with the instruction pointer and the float unchanged; `Unk7F239E34` has one differing branch (the original returns the virtual call's r3, but main declares the slot void). The duplicated `TUnk7F23B008`/`ASSeqActorFlags` classes were deleted; main's `ASSeqController` now has the controller members at 0x3C/0x40/0x5C/0x7C/0x80/0x84 and the actor functions. `TUnk80195F00` has no base class. `Unk7F23E46C`/`Unk7F23E474` are no longer declared in AApplication.h; the calls cast the current state to ASSeqState. `m_bUnk48 = 0` is now a literal. The constructor symbol is back to `__5ASSeqP15ASSeqController`.

<!-- archive: L11596-L11596 -->
- `game/ASSeqController.cpp` has its real source but stays NonMatching, linked from the original bytes. Every function is written; all but the constructor (`TUnk7F23BF28`'s inline constructor clears `m_apUnk50` with a counter and a pointer walking down, `subic.`/`bge`; the pointer loop is closest, two registers swapped) and `Unk7F23B5A0` (registers and frame size) match. The `T2DynamicVector<ANTWorldEntity *>` copies here (`fn_7F23C030`, `fn_7F23C20C`, `fn_7F23C4C0`, `fn_7F23C4D4`) keep address names because other units own those names.

<!-- archive: L11605-L11605 -->
- `ASSeqController` derives from `TObject` and `TSingleton<ASSeqController>`: the constructor stores the singleton right after `TObject`'s constructor, which is `TSingleton`'s inline constructor. The pointer at `0x80195F00` is the template's static member `_t10TSingleton1Z15ASSeqController.ms_pSingleton` (this unit's `.sdata`).

<!-- archive: L11606-L11606 -->
- The old stand-ins for the same objects are gone: `TUnk80195F00` is a typedef of `ASSeqController`, and `TUnk7F23AC6C.h` (a stand-in for `ASSeq`) was deleted; its two users include `game/ASSeq.h`.

<!-- archive: L11607-L11607 -->
- `fn_7F23B15C` matches with `Unk7F23AF1C(i, pFound ? pFound : pActor, 0)`; an `if` that overwrites `pFound` gives different registers.

<!-- archive: L11608-L11608 -->
- `fn_7F23BF64` reads only its first argument (the old symbol name had two).

<!-- archive: L11609-L11609 -->
- Slot 3 of `TUnk7F23A0D8` assigns its `const TCHAR *` argument to the string at 0x8. `AGoddardISD`'s destructor called it with no argument; the original calls the virtual destructor (`delete m_pModel4F0`), which now verifies.

## game/ANTWorldEntity.cpp (was Unk7F081F8C, Matching: all 99 functions)

<!-- archive: L13620-L13620 -->
- The second base at 0x14 is `TUnk7F23A0D8` (vtable and out-of-line functions in `game/ASSeqController.cpp`). Its constructor and destructor are inlined here, so this `.cpp` defines both `inline`. In the header, the constructor's `m_strUnk8("")` put an unused `""` into the `.rodata` of every includer and shifted four linked units by 8 bytes.

## ASSeqController's actor vector holds TUnk7F23A0D8 * (the sequence-actor interface)

<!-- archive: L15874-L15880 -->
- `m_vecUnk44` was `T2DynamicVector<ANTWorldEntity *>`, but the unit calls its own
  copies of Clear/IsEmpty/Begin/End/Erase/PushBack and the vector destructor, and
  under `-frepo` the ANTWorldEntity * copies live elsewhere (0x7F0E14BC, 0x7F15D2C8).
  The element type is ANTWorldEntity's first base `TUnk7F23A0D8`, whose code is in
  this unit. The seven copies and the vtable (0x800A7BE8) are renamed to the
  `t15T2DynamicVector1ZP12TUnk7F23A0D8` forms. Erase's iterator parameter mangles
  as `..._8Iterator` (GCC adds `_` after a class name ending in a digit).

<!-- archive: L15881-L15884 -->
- Unk7F23AF1C is 1 instruction off: the original builds the PushBack argument
  address as `add r4, r0(base), r4(index)`; `m_apActors[a_iIndex]` gives index first.
  Only `(TUnk7F23A0D8 *&)m_apActors[a_iIndex]` matches, which is not natural code.

## AJellyFishHarvester (2026-12-07)

<!-- archive: L18852-L18855 -->
- ASSeqController `Unk7F23AF1C` verified: `m_apActors` holds
  `TUnk7F23A0D8 *` (the vector's element type), so `PushBack` gets the
  element's address with the base first (`add r4,r0,r4`); `GetActor`
  casts back to `ANTWorldEntity *`.

## game/TUnk7F23A0D8 split from ASSeqController (linked)

<!-- archive: L21220-L21222 -->
- 0x7F23A0D8-0x7F23A164 (TUnk7F23A0D8's out-of-line virtuals) was its own
  source file: its `"bad_alloc"` block (0x800A7A10) holds only the vtable,
  no header strings. 0x800A7940-0x800A7A10 is ASSeq's block. Linked.

<!-- archive: L21223-L21228 -->
- ASSeqController: named `_vt.t15T2DynamicVector1ZP5ASSeq` (0x800A7C00,
  this unit owns the destructor) and the three `s_strASSeqController*`
  pooled strings; static initialisers are now `_GLOBAL_.I/D.GetClass__C15ASSeqController`.
  Its `.rodata` still differs around Unk7F23B5A0 (missing 2.0f, 1.0f; the
  "CalamitousBoss" string comes later in the original), which still differs.

## FRAMEGAP sweep (padding locals removed)

<!-- archive: L21775-L21778 -->
- Not padding (their constructors or initialisers emit code, so they stay):
  ASSeqController's two strings, AAINetwork's vector and `avUnused`,
  ANamedAnimationSet, AEnemyTrigger's `TPString8`, AGoddardISD's `Unk24()`
  result, AAINetworkCreationState's `PickGround` out-parameter.


## Link blocker: Unk7F23B5A0's stack slots

- The actor map is `T2Map<TINT, TUnk7F23B224Value, ASSeqControllerComparator>`
  (`TUnk7F23C050` and `TUnk7F23B224` are typedefs of the map and its pair):
  as a template instance its methods are written among the other `-frepo`
  instances in first-use order, and `tools/fnorder.py` now shows no
  difference. `T2Pair` copy-constructs both members in its init list, as the
  original's pair copy does. `.rodata`, `.bss` and `.sdata` match (the
  singleton is defined first, then `ms_iNextSlotId`).
- `Unk7F23B5A0` is the one function left (32 of 610 instructions, stack
  offsets only). Each id check copies the actor's value (`GetSecond()`
  returns it by value). In the original, the copies of the
  `dutchmanShip_rig`, `CalamitousB1`-`B4` and `portal` checks stay busy to
  the end of the loop body, which is what an inline call in the check does
  (GCC 2.95 keeps a temporary whose address was taken when an inline call's
  result comes from the statement). The `suck` and `suck02` checks reuse the
  first copy's slot at 0x20, which is what a plain `m_strId.m_pBuffer` read
  does. An inline accessor used in the six checks only (Astra's
  `CompareActorId` helper, or `GetIdString()` in six of the eight) verifies,
  but Neon rejected a form that differs between the checks. The source uses
  `GetIdString()` in all eight (the suck copies get new slots); reading
  `m_strId.m_pBuffer` in all eight shrinks the frame (465 differ);
  `GetId().m_pBuffer` in all eight gives 574 differ.
