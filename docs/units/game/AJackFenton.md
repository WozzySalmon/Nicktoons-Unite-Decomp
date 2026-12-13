# Unit notes: `game/AJackFenton.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9582-L9585 -->
- `game/AJackFenton.cpp` (was `game/Unk7F0F8F28.cpp`) has its real source and
  is linked as NonMatching. About 20 to 22 of 35 functions verify; the two create functions and the two _GLOBAL_ functions are UNVERIFIED (code only). AJackFenton is a 0x450-byte AEnemy with two real
  TUnk7F1F6E64 glove-animation members, an AJackFentonBehaviour, an
  AEnemySchedule and two pooled hand bones.

<!-- archive: L9586-L9592 -->
- Slot 141 takes `TFLOAT` (main's declaration). Slots 138 and 140 take
  `(AAnimationBreakpoint *, void *)` in the base and every override: every
  original for those slots reads the event in r5, and slot 140's only caller is
  `fn_7F07B334`. Only size-preserving member splits were added to main's
  headers: AEnemy's `m_pUnk3B4`/`m_iUnk3BC`/`m_iUnk3D0`, ANTCharEntity's
  `m_iUnk280` and TUnk8019599CEntry's `m_pUnk14`, plus the declaration of
  `fn_7F07B1D0`.

<!-- archive: L9593-L9596 -->
- `TUnk801959D0` is now `ANTEntityManager` in `include/game/ANTEntityManager.h`;
  the source uses `ANTEntityManager::ms_pSingleton->Unk7F081A3C`. The added
  AEnemy members sit in its padding gaps (0x3B4, 0x3BC, 0x3D0) without changing
  sizeof(AEnemy).

<!-- archive: L9597-L9600 -->
- Main's `Unk10(void *)`, `TUnk801959D0::Unk7F081A3C`, `FindComponent<T>()`,
  `TRef<AModelInstance>`, `TMatrix44::IDENTITY` and typed slot-141 signature
  are used. The source has no byte-arithmetic casts, no placement new and no
  hand-written refcounting.

<!-- archive: L9601-L9603 -->
- Still open: the constructor (442 vs 442), the destructor (196 vs 101),
  slots 11, 22, 138, 140, 114, 133, 18, 104/105, 94, 115 and 156.

<!-- archive: L9604-L9611 -->
- Slot 138 is written completely, with a return on every path, real
  event-name comparisons, and the particle call made through a declaration of
  `fn_7F0C00D4` with the arguments the asm passes (entity, direction vector,
  type, flag, zero vector, 2.0f and lbl_801973D8), because main's shared
  slot-173 declaration has a different argument list. Slot 11 calls slot 138
  with no arguments, as in the asm (default arguments in the local
  declaration). Slot 133 follows main's `TINT` argument.

<!-- archive: L9612-L9617 -->
- This unit stores the search-result pointer in `ANTCharEntity::m_iUnk17C`
  through a checked cast, as elsewhere (main's `TINT` member is kept). It
  follows main's `TINT Unk7F0803D4(TINT)` signature with that inline body
  restored (VERIFIED). Slot 115 is `TFLOAT` in the base and every override
  (`fn_7F0FA7F4` loads 0.1f); its inline bodies are VERIFIED.

<!-- archive: L9618-L9624 -->
- The two free functions that were members in disguise are gone: the
  component registration uses `TUnk7F074AC0::Unk7F074AB4` like AGhostRat, and
  the particle call uses main's `AEnemy::Unk7F0C00D4`. There is no
  hand-written parent destructor call, and slot 141's fallthrough is the
  explicit `AEnemy::Unk7F07C86C(a_fDeltaTime)`. Slot 138's second return is the
  pooled-name comparison and its final return reuses the cached class pointer
  instead of a made-up string length.

## AGiantClam, AJackFenton destructors

<!-- archive: L15797-L15798 -->
- `~AGiantClam` is empty: `T2DynamicVector`'s inline destructor already
  clears and frees `m_vecPlayers` (the body had done it by hand as well).

<!-- archive: L15799-L15802 -->
- AJackFenton's two glove TRefs are one array, `TRef<AModelInstance>
  m_aGloves[2]` at 0x404 (left, right): the destructor releases them in a
  loop, and the member destruction walks the array backwards. The
  destructor then matches; the constructor moved closer (434 -> 407 off).

<!-- archive: L15803-L15808 -->
- Same session: `~APropBall` releases `m_oRef258` with the usual
  `if (ref) { p = ref.Get(); ref = TNULL; manager->Unk7F05F410(p); }` (the
  draft's empty-TRef assignment was different code), and
  `~AProjectileFreezeRayCharged` releases its two snowflakes in a loop (as
  AJackFenton's gloves). Both match.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16128-L16136 -->
- `game/AJackFenton.cpp` (28/35 VERIFIED):
  - Unk7F07C2F0 is a switch (0x5B, 0x5C, 0x5D, then 3/0xB/0x81, default).
    The hit animation's length (`Unk7F020F98`'s float) goes to slot 26
    (Unk7F08462C, which stores it at 0x90); we had called slot 22
    (Unk7F083C50) and dropped the length. The 3/0xB/0x81 case reads the
    animation through the ANTCharEntity base (`this + 0x10`).
  - Unk7F07C86C reads 0x2B4 through the ANTCharEntity base and calls the
    state getter (slot 24) again for the second test.
  - Unk7F08461C loops over the two gloves.

## AJackFenton: update matches

<!-- archive: L16259-L16259 -->
- `Unk7F082B5C` verifies. After `AEnemy`'s update (and only when `m_iUnk3D0` is 0) each glove's timer (`m_afGloveTimes[2]` at 0x40C, was two floats) grows by the frame time and sets the glove's scale: `t * 4` up to 0.25 s, 1 up to 1 s, `1 - (t - 1)` up to 2 s, 0 up to 3 s, then 0 with the timer reset. The scale is set inside the loop (the old code copied the timers to a local array and set both scales after it).

<!-- archive: L16260-L16260 -->
- The glove animations pass their two values through new inline getters `TUnk7F1F6E64::GetUnk0()`/`GetUnk4()`: the original reads the second through the object's address and the first at its offset from `this`, which only an inline call gives.

<!-- archive: L16261-L16261 -->
- The entity search uses a `TUnk7F076068` callback for this entity (the old code passed none), clears and sets `m_pUnk16C` (ANTCharEntity's 0x16C, the last enemy found; the old code wrote `m_iUnk17C` at the wrong offset), and the last block tests slot 158 (`Unk7F0C0840`; the old code tested slot 94 twice).

<!-- archive: L16262-L16262 -->
- `Unk7F083C50` verifies: it calls `ANTCharEntity::Unk7F083C50` (the old code called `Unk7F08461C(0)`), then places each glove on its bone through a `GetModelRef()` temporary (released before the glove call). The first model read goes through an `ANTCharEntity *` local, the second through `this`.

<!-- archive: L16263-L16263 -->
- `Unk7F07BB8C` now follows the original's logic (85 vs 90, branch shapes differ): only in state 1 and for the three glove events (`lbl_80196F84`/`F88`/`F8C`) does it handle the event itself; everything else goes to `AEnemy`. The old code sent the `F88`/`F8C` events to `AEnemy` instead. With `m_iUnk400` set, `F84` and `F88` start states 0x5C and 0x5D and return; `lbl_801971D8` stops the motor (slot 8) and clears 0x3BC/0x280 only when `m_iUnk400` is set. The original tests `F88` and `F8C` without a branch between them (`(a == b) | (a == c)` style), which neither `||` nor a bitwise or of the two compares reproduces.

<!-- archive: L16264-L16265 -->
- `Unk7F080534` verifies: the exact-class test uses a `pClass` local loaded first; the slot calls go through `this` (no `ANTWorldEntity *` local); the 35-degree angle is `Unk7F312390(DegreesToRadians(35.0f))`, a file inline (the original multiplies at run time, so a folded constant doesn't match).

## game/AJackFenton (.rodata range, functions' constants counted)

<!-- archive: L21055-L21056 -->
- `.rodata 0x8006C340-0x8006CA30` and original order (one-piece splitunit);
  `Unk7F084690` is an ordinary function (in place), trailing -1.0f stand-in.

<!-- archive: L21057-L21061 -->
- Still open: the constructor (429 vs 442): the original calls
  `ANTCharEntity::Unk7F082B04` directly and has no 0.1f in the pool (its
  word there is an unread -1.0f), so the `TUnk7F1E5D34` argument comes
  from elsewhere.

## Wrong float constants found by comparing each function's loaded values

<!-- archive: L21592-L21592 -->
  - game/AJackFenton constructor: `new TUnk7F1E5D34(pEntity, -1.0f)` (not 0.1f).

