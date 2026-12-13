# Unit notes: `game/AEnemyTrigger.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9991-L9996 -->
- `game/AEnemyTrigger.cpp` (was `game/Unk7F0C7748.cpp`) is linked as NonMatching. 11/23 functions verify byte-for-byte, 5 UNVERIFIED (ctor/dtor/`_GLOBAL_.I/.D` and the wave-vector destructor, all identical code with unverified data-target names), 7 differ. The class is an `ANTWorldEntity` + `TUnk7F13ED24` trigger that reads enemy-wave descriptions from properties, spawns up to 20 enemies through `TUnk80195AE0::fn_7F0C4380`, and releases them with `fn_7F0C4630`.
  - `Unk7F08467C` (1 instruction short): the original tests `m_iUnk100` as `> 2`, `>= 1`, `!= 0` before setting it to 1, the compare tree GCC builds for a switch with `case 0` and a `case 1 ... 2` range that goes to its own label. Every source form tried collapses it: a switch with empty, `break`, `return` or `default` cases 1 and 2 gives `cmpwi 0; bne` (63 instructions), an if/else chain with empty bodies gives 66. Writing `m_bUnkF8` before `m_iUnk10C` gives the original's store order.
  - `fn_7F0C4380` reads 10 arguments (r3-r10, two stack): `(TINT type, const TVector4 &, const TQuaternion &, TINT8, TINT8, void *pUnk40, TINT8, void *pUnk38, TINT)`. `TUnk80195AE0.h` now has one declaration with that list; APropShakable, AProjectileCrockerSpawnGrunt, APhaseSoldier, AWalker and AEnemyTrigger call sites were updated to pass the 10 args (the first four callers kept their VERIFIED counts).
  - `TUnk7F0C84BC::m_pUnk38` is `ANTWorldEntity *` (Unk7F0835F0 returns it); Unk7F084654 stores a looked-up entity or TNULL there, based on `m_strUnk34.GetString8().m_iStrLen == 0`.
  - Unk7F0828CC (164->166 vs 187 insns) reads Target and NextWaypoint from the per-wave description (`pDesc`) into `oEntry.m_strUnk34` and `oEntry.m_pUnk40`; it still differs in structure/register allocation. Unk7F084654 (118 vs 129 insns) now has the correct iStrLen branch and the m_szUnk1C0 fallback, but still differs in instruction sequence/register allocation. Unk7F082B5C keeps the dead `iOffset` removed; it still differs (93 vs 96). The other differs are Unk7F0C7B2C, Unk7F08467C, Unk7F0C8380 and `__static_initialization_and_destruction_0`.
  - `.rodata` range is 0x8005E2F0-0x8005E348 (this file's `"bad_alloc"` block to the next one); earlier 0x8005DF94-0x8005E2E0 vtables/strings/floats are original bytes referenced by label.

## game/AEnemyTrigger pool and game/Unk8005E2F0 (data only, linked)

<!-- archive: L21525-L21528 -->
- AEnemyTrigger's `.rodata` range ran into a second `bad_alloc` block
  (0x8005E2F0-0x8005E348: TRenderName's strings and an unread
  "centreway") that no code reads: a file whose code the linker removed.
  It is now the data-only unit `game/Unk8005E2F0.cpp` (Matching).

<!-- archive: L21529-L21532 -->
- `lbl_8005E2C8` is AEnemyTrigger's copy of
  `_vt.t15T2DynamicVector1Z12TUnk7F0C84BC`; with the name, prodg_cc emits
  it and the constructor/destructors verify. +760 counted.

## FRAMEGAP sweep (padding locals removed)

<!-- archive: L21775-L21778 -->
- Not padding (their constructors or initialisers emit code, so they stay):
  ASSeqController's two strings, AAINetwork's vector and `avUnused`,
  ANamedAnimationSet, AEnemyTrigger's `TPString8`, AGoddardISD's `Unk24()`
  result, AAINetworkCreationState's `PickGround` out-parameter.

