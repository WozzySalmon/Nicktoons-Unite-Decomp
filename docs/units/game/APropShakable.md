# Unit notes: `game/APropShakable.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8785-L8794 -->
- `game/APropShakable.cpp` (was `game/Unk7F16A238.cpp`) remains linked NonMatching, now 19/27 functions verified. It is an `AWorldPropAnimated` (0x1D0 bytes) that reads "Type", "NoOfPickups", "PickupType", "TriggerOnce" and "ParticleSystemType", builds 0x40-byte target records from type-8 "Target" entries, and spawns pickups when a player is near.
  - The union for the word at 0x1C0 is gone: the member is `TINT m_iUnk1C0`, and the byte the original copies into each record is its high byte (`m_iUnk1C0 >> 24`). Slot 34 still verifies after the last cleanup.
  - Main's newest `T2DynamicVector<T>` has its own `Iterator` (with `Value`, `Get`, `Index`) and a `PushBack(const T&)` that assigns. Only the missing `Begin`/`End` definitions are added outside the class, so GCC emits Clear, PushBack, Size, Begin, End, then the static initialiser, in the original order. Because that PushBack assigns, the record needs an inline member-by-member `operator=` (with the zero at +0x34 that fn_7F16B0DC stores) to avoid a 28th, compiler-made `__as__12TUnk7F16B0DC...` function; AWalkerShield's own PushBack is unchanged and still verifies. The slot-33 walk uses main's `Iterator::Value()` and public fields. The destructor lets `m_oVector`'s own destructor do Clear/Reallocate, and the `Allocator`/`Elements`/`SetElements` accessors were removed from main's `T2DynamicVector.h` (the iterator uses the public `operator[]`). Slot 85 returns `ANTWorldEntity *`, and the input/key helpers take `void *`, not `TINT`. The null case in slot 35 now jumps to `m_pUnk38 = TNULL` before any string read.
  - The pooled strings are released by `TPString8` itself: `strFound` in slot 35 and the record's `m_strUnk34` are left to their destructors, and the destructor of `APropShakable` no longer calls `Decrement` by hand. The custom record `operator=` is a plain member-by-member copy: the zero at +0x34 is the default state of the destination's `TPString8` before assignment, as in fn_7F16B0DC. `UnkStripped1` was removed; the property calls already emit the original string order. Slot 35's duplicated `Unk7F16C368` call was removed.
  - No type puns remain: `lbl_80196E78` is an `extern TPString8` passed directly to `PlayAnimation`, and the "PickupType" string is read into a local `TPString8` released by its destructor. The type-8 entries are plain `TUnk7F069E78` property lists with named `m_szClassName`/`m_pMatrix`/`m_pVector` members; the matrix member is non-const, as `Unk7F293890` takes a const reference. The explicit `template class` instantiation was removed; the template copies still come from the uses and match.
  - The fake pure-virtual slot class is gone. `fn_7F14AA28` picks a `TUnk7F0C4380` (an `ANTCharEntity` subclass with named fields at 0x2F0, 0x3D4 and 0x400), so its calls use the real inherited slots from main's headers. Named fields at 0x70 and 0x118 were added to `ANTWorldEntity.h` / `ANTWorldEntityAnimated.h` without changing their layouts. Slot 74's real name is `Unk7F0860B8`; main declares it with no arguments while this unit's call reads two, so the extra arguments are reported, not bound to another declaration.
  - Main's `T2DynamicVector<T>::PushBack(const T&)` is used (the duplicate definition was deleted); an inlined `TUnk7F16B0DC::operator=` reproduces fn_7F16B0DC, so both APropShakable's PushBack and AWalkerShield's different element type verify. `Iterator`/`Begin`/`End` and the `Allocator`/`Elements`/`SetElements` accessors were added to main's template header.
  - `.rodata` needs `TTextureFactory.h` and two `TSTRIPPED` stand-ins: one returns `""` for the four zero words after "bad_alloc", the other keeps the property literals in the original order. That made slot 34 and the vector copies match.
  - The singleton is main's `ANTEntityManager`, so the lookup and count message go through `ANTEntityManager::ms_pSingleton->Unk7F081A3C`/`Unk7F08186C`. Main's `TUnk80195AE0::Unk7F0C4380` keeps its argument list but returns `TUnk7F0C4380 *`: `stwx r3,...` at 0x7F16AD1C stores r3 from the call. The counted model is a scoped `TRef<AModelInstance>` and the lookup uses `ANTEntityManager::Unk7F081A3C`.
  - The constructor, destructor and three large slots still differ in register allocation and statement scheduling; the destructor's cleanup sequence is emitted twice here, and slot 33's final branch needs a virtual slot 179 not declared in a shared header.

## Wrong float constants found by comparing each function's loaded values

<!-- archive: L21591-L21591 -->
  - game/APropShakable `Unk7F084650`: the timer is reset to 1.6f (not 0.1f).

## game/APropShakable: Unk7F084654 matches (+280)

<!-- archive: L21666-L21670 -->
- The entity store is `m_oVector.Data()[i].m_pUnk38 = ...` (OpenBarnyard's
  `T2DynamicVector::Data()`, added to include/toshi/T2DynamicVector.h): the
  original loads the element base before the call and adds the index after.
  Left: Unk7F16A690 (53 off) and Unk7F084650 (274 vs 290).

## Slot 33 (`Unk7F084650`) matches

- The enemies it spawns (`m_apUnk19C`) are an AEnemy subclass,
  `TUnk7F16A9E8` (defined in the .cpp): `fn_7F0C4380` returns an AEnemy,
  so the bit clear goes through the ANTCharEntity part (`addi r9,r9,0x10`
  then `0xB8`), the TUnk7F13ED24 call is AEnemy's base at 0x2F0, the flag
  word is `m_oUnk3D4.Set(7, TFALSE)` and the particle position is the
  enemy's translation (0x70 = 0x10 + 0x60). The old `TUnk7F0C4380`
  stand-in (ANTCharEntity at 0) read 0xB8 instead of 0xC8.
- The record walk compares `itStart != itEnd` (the iterator's operator,
  whose `this` keeps `&itStart` in r7), and `Unk7F1AA84C` is declared
  `void` here, as in game/Unk7F1617F0.cpp, for the argument order.

