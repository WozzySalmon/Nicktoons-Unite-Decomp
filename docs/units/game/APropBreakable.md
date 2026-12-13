# Unit notes: `game/APropBreakable.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9327-L9332 -->
- `game/APropBreakable.cpp` (was `game/Unk7F1605DC.cpp`) has its real source but stays NonMatching: 24/33 functions VERIFY, 2 `_GLOBAL_` initialisers stay UNVERIFIED as usual, and 7 differ (slot 92, slot 33, slot 96, `Unk7F161004`, slot 11, slot 35 and the damage-vector search). Slot 34 was made VERIFIED by reading pooled strings through `TPString8::GetString8Ptr()`; slot 96 now has the original's odd debris-index loop (the counter only advances when `7F16C440(type) - 1 > i`). The unit is linked from the original bytes.
  - `APropBreakable.h` is the real header (no `__asm__` labels on functions
    this unit defines), with the members at their offsets. `TUnk801959D0` is now
    `ANTEntityManager` (`include/game/ANTEntityManager.h`); the singleton use is
    `ANTEntityManager::ms_pSingleton->Unk7F0807D8(this)`. Slot 34 uses main's
    `TPString8::GetString8()`.

<!-- archive: L9333-L9333 -->
- APropBreakable is a 0x2A0-byte `APropPickupable` that reads `Type`, `DebrisType`, `HitPoints` and `Pickupable` properties, keeps a vector of 8-byte attack-kind/timer entries at 0x270 (a `T2DynamicVector` with three verified template copies), builds a named animation with `fn_7F02322C` in slot 35, spawns up to ten `AProjectileDebris` and a pickup when it breaks, and plays `fn_7F21D4E8` particles from its pooled string at 0x258.

<!-- archive: L9334-L9334 -->
- Its three vtables are `_vt.14APropBreakable` (`lbl_80087978`, 98 slots), `.12TUnk7F13ED24` (`lbl_80087958`) and `.7TObject` (`lbl_80087C88`); the vector's vtable is `lbl_80087CB0`. `.rodata` is 0x80087888-0x80087CD8 and `.bss` the 0x30 `ms_oClass` at 0x8012B2D0. The four zero bytes after `bad_alloc` need a `TSTRIPPED` member returning `""`, and the two 0.0f constants before slot 33's 0.75f need two stripped float stand-ins (one before slot 33, one after slot 11); with those, all `.rodata` bytes except function addresses in the vtables match.

<!-- archive: L9335-L9335 -->
- The helper pair (`m_iIndex`, vector pointer) is OpenBarnyard's `T2DynamicVector::Iterator` layout. Returning it by value from `Unk7F161474`, `Unk7F161488` and `Unk7F1615EC`, with a two-argument constructor taking `(TINT, T2DynamicVector *)`, makes those three functions and `Unk7F1615EC` verify exactly; `Unk7F16149C`'s caller still differs in register allocation.

<!-- archive: L9336-L9336 -->
- Shared declarations added/corrected for this unit: `APropPickupable`'s two-int constructor (`fn_7F16859C`) and `TINT Unk86()`; `TUnk7F069E78::Unk7F069AA8`; `TPString8::GetString8Ptr()` (slot 34 loads the empty string through its address before taking +4); `TString8::GetPackedLength()`; `TUnk801959D0::Unk7F0807D8`; `ANTWorldEntity::Unk7F0846C4` and `ANTCharEntity::Unk7F08045C` return `TINT` (their callers subtract the result); `ANTWorldEntityAnimated::Unk7F0860B8` takes `(ANTWorldEntity *, void *)` (its callee stores both arguments); `APropPickupable::Unk88` takes the six arguments `fn_7F168AB8` reads. `T2DynamicVector`'s data is now visible to `APropBreakable` through a friend declaration.

<!-- archive: L9337-L9337 -->
- The vector helpers are now `T2DynamicVector<T>::Begin/End/Find/Erase`; `Find` and `Erase` were added to main's template as generic code and `Iterator` has a user-declared copy constructor and `operator==`. `Count()`/`SetCount()` and the old static helpers/Pair struct are gone. `APropPickupable`'s final pad now ends at 0x250 (the TClass size), so APropBreakable needs no pad of its own. `TString8` has no extra accessor, and the first slot-33 0.0f comes from `TUnk7F1615ECEntry`'s default constructor rather than a stand-in.

<!-- archive: L9338-L9338 -->
- The enemy placeholder is named `TUnk7F1610D0` (Unk94's address, not the class's own slot 11); its virtual is a slot name because the concrete callee belongs to another unit's class.

<!-- archive: L9339-L9339 -->
- The debris factory is used through main's real `AProjectileDebris *` cast (the same cast main's weapons use) and `AProjectileDebris::Unk7F17B148` from main's header; the temporary declaration added to `TUnk80195C20.h` was removed. The named animation set and model in the destructor and slot 35 come from `AAnimatableObject::m_oUnk18.m_pNamedAnimationSet` and `GetModelRef()`, with no `TUnk7F021524` cast.

<!-- archive: L9340-L9340 -->
- Slot 74 follows main: `Unk7F0860B8()` takes no arguments, matching APropShakable's call; the extra arguments we had were removed.

<!-- archive: L9341-L9341 -->
- The entity in slot 33 is reached with `static_cast<TObject *>(a_pUnk)` and `static_cast<ANTWorldEntity &>(*pObject)`; no byte-arithmetic cast remains in the unit.

<!-- archive: L9342-L9342 -->
- The parent destructor was renamed `_._15APropPickupable` in symbols.txt so `delete`/destructor calls compile; no `__asm__` label was put on it.

<!-- archive: L9343-L9348 -->
- Shared declarations changed for APropBreakable (each proved by the original asm):
  - `ANTCharEntity::Unk7F08045C` (slot 97) returns `TINT`: `fn_7F08045C` is `li r3,0; blr`, and APropBreakable's slot 33 subtracts its result from `m_iUnk268`.
  - `ANTWorldEntity::Unk7F0846C4` (slot 53) returns `TINT`: `fn_7F0846C4` is `li r3,0; blr`, and APropBreakable's slot 33 compares it with 1.
  - `APropPickupable::Unk88` takes `(const void *, const void *, TINT, TINT, TFLOAT, TFLOAT)`: `fn_7F168AB8` reads r4/r5 as two data blocks, stores r7 at `0x18C`, r8 at `0x1FC`, and its slot-92 caller loads the two floats with `lfs f1,4(r5)` / `lfs f2,12(r5)`.
  - The second `APropPickupable(TINT,TINT)` constructor is `fn_7F16859C`; APropBreakable's constructor calls it with `li r4,1; li r5,1`.
  - `T2DynamicVector` gained generic `Find`/`Erase`, an inline `Iterator(TINT,T2DynamicVector *)` overload, a copy constructor and `operator==`: `fn_7F16149C`/`fn_7F1615EC` call `Begin`/`End` and compare the pair's index and vector words; the copy constructor suppresses the caller's `crclr`.

## Slots 49 and 84 given their real arguments (header change across the prop units)

<!-- archive: L12650-L12650 -->
- Slot 49 (`ANTWorldEntity::Unk7F0846A4`, base `fn_7F0846A4`) is `TBOOL Unk7F0846A4(ANTWorldEntity *a_pOther)`: `APropPickupable::Unk7F08469C` (slot 48) calls it with `li r4,0` (`TNULL`) and `fn_7F09BDF0` with `mr r4,r29` (the player). No override reads r4. The mangled names of the four overrides in `symbols.txt` now end in `P14ANTWorldEntity` (`APropBall`, `APropBomb`, `APropBreakable`, `APropPickupable`). `AAIBehaviour.cpp` never called slot 49: its two "slot 49" calls were really slot 45 (`Unk7F084688`, `fn_7F1B8028`) and `ANTCharEntity` slot 85 (`Unk7F0803B8`, `fn_7F1B91EC`, entity first, then the owner); both now call those (the functions still differ for other reasons).

## APropBreakable::Unk92

<!-- archive: L15447-L15452 -->
- lbl_80196F5C is a TPString8 global; the original's compare is
  TPString8::operator='s own (`m_str258 = lbl_80196F5C;`, no explicit if),
  and the matrix goes to Unk88 as `(TVector4 *)&oMatrix` (AsBasisVector4
  keeps the address in a second register). 5 instructions left: a_iUnk2 and
  &m_str258 swap r26/r27, and the two a_iUnk2 stores come out 0x264 first.

## ASyndicateGrunt: TUnk7F0C8CD0 (the breakable-toy pool) is a TSingleton

<!-- archive: L15679-L15681 -->
- `APropBreakable::Unk92` reads only four arguments (matrix, colour, model
  name, one int); renamed to `...RC8TVector4PCci`. AEnemy's carried toy
  `m_pUnk3B8` is now an `APropBreakable *`.

<!-- archive: L15682-L15687 -->
- The constructor is 26 instructions off: the switch needs a named
  `TINT iType = i % 5` and an explicit `case 0` plus `default`, but the
  64-byte `TMatrix44::IDENTITY` copy swaps its source and destination
  registers (r8/r10) in every form tried (local, assignment, by-value
  parameter, outside the loop) and in every ProDG version.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16111-L16127 -->
- `game/APropBreakable.cpp` (26/33 VERIFIED):
  - Unk7F082B5C breaks the prop through slot 96 (Unk96), not slot 35, and
    reads the timer vector with `At(i)` at every use (the original adds
    offset + base).
  - Unk7F161004 passes `Unk7F083F24()` straight to slot 12 (the vtable is
    read before the matrix call); 3 off: the original sets r3 (`&vUnk`)
    before r4/r5 for Unk7F1AAA8C.
  - Unk92 stores 0x264 before 0x268 in the source to get the original's
    order (0x268 first); 5 off: the parameter and `&m_str258` swap r26/r27.
  - Unk7F084650 (hit handler) first asks slot 86 (Unk86), not slot 53. The
    hit kinds are a switch with the 0x88-0x8A case first in the source
    (its body sits right after its range test); the 0x1A-0x1C case returns.
    The entry is default-constructed (the default constructor sets only the
    timer to 0.0) and then given the kind and 0.75; the original keeps both
    timer stores. The test is `End() == itFound` with Find in a named
    Iterator first. Unk7F160F98 takes two parameters (the caller leaves r6
    alone; the third was never read): renamed in symbols.txt.

## ASyndicateGruntBehaviour and APropShieldGenerator (2026-12-06)

<!-- archive: L16466-L16467 -->
- `APropBreakable`: the destructor verifies with a temporary animation-set reference. `Unk96` is the right length (24 off, was 118): the effect is spawned only when the name's length is non-zero (`m_str258.GetString8().Length() != 0`; the old code tested the spare-length byte `m_iExcessLen`, a behaviour bug), `vDir` starts as `TVector4::VEC_ZERO` and is assigned from a block-local random vector on each pass, the spawn call takes the `vPos` copy, and the loop is `for (i = 0; i < 10; i++) { ...; if (Unk7F16C440(m_iUnk25C) - 1 <= i) break; }`. Left in `Unk96` and `Unk7F161004` (3 off): around each `Unk7F1AAA8C(v, 2, 4, a, b)` call the original sets up `r3` before the two integer literals, ours after; the permuter (no better than its start) and every ProDG version give the same. `Unk92` is 5 off (two saved registers swapped).

