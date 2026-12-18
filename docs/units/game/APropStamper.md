# Unit notes: `game/APropStamper.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10283-L10286 -->
- `game/APropStamper.cpp` (was `game/Unk7F138780.cpp`) is real source,
  NonMatching (22 of 34 functions match). APropStamper (0x240 bytes, align
  0x10, runtime, parent `AWorldPropAnimated`, vtable 0x80078EF8) is the
  stamping prop with constant and triggered modes.

<!-- archive: L10287-L10291 -->
- `fn_7F139BF8`/`fn_7F139C04` are members of `TUnk7F0628F4::Stack` (the
  count and the element at an index). The unit also holds its own copies of
  the `T2DynamicVector<ANTWorldEntity *>` functions (`fn_7F139A3C`,
  `fn_7F139C14`, `fn_7F139C28`, `fn_7F139D1C`, `fn_7F139C3C`): another unit
  owns the mangled names, so `TUnk7F17BA28Vector.h` binds them by address.

<!-- archive: L10292-L10293 -->
- All 34 functions match. `Unk7F139444` was rewritten from the original:
  the model references as `GetModelRef()` temporaries, `oWorld = oLocal *
  oBone`, the translation copied out with `GetTranslation(v)` and into the
  collision object with `SetUnk10(v)`, the box query through
  `TUnk801958E8BoxQuery` (AAIMoveProbe's record, now in
  `TUnk801958E8.h`), and the hit entity told through slot 33
  (`Unk7F084650(this, 0x59, &vHit)`; the old code called slot 32).

## Open lead: APropStamper / AProjectileDoodleBob vector element type

<!-- archive: L15886-L15896 -->
- APropStamper (`m_oUnk1A0`) and AProjectileDoodleBob (`Unk7F17D104`'s local vector)
  call the same copies at 0x7F139A3C (Clear), 0x7F139C14 (End), 0x7F139C28 (Begin),
  0x7F139C3C (Find, named `...ZP14ANTWorldEntity...`), 0x7F139D1C (PushBack) and
  0x7F139E18 (destructor), vtable 0x80078F38. The `ANTWorldEntity *` copies are in
  AJellyFishHarvester (Clear/Size/PushBack) and APropTramp (Begin/End), later than
  0x7F139..., so under `-frepo` these two units' vector holds another type at the same
  address as ANTWorldEntity (no `this` adjust; the stamper stores `m_pUnk34 - 0x18`).
  DoodleBob only pushes entities passing `IsA(APropSwitchPressure)`, so
  `T2DynamicVector<APropSwitchPressure *>` is the first thing to test, but nothing
  yet proves it; the Find name at 0x7F139C3C is wrong either way.

## APropStamper: property loader matches (25/34)

<!-- archive: L16202-L16202 -->
- `Unk7F0828CC` verifies: the stamper type is `Unk7F139284(oStr.GetString())` (`GetString8`'s test order), the "AABBDimensions" vector goes to slot 66 (`Unk7F082B04`, vtable 0x210; the old code called slot 14 `Unk7F084118`), and the bone index is `oRef->Unk7F05C1C0(TString8("stamper_bone", TNULL))` with the name as a temporary, so the model pointer is read before the string is built.

<!-- archive: L16203-L16204 -->
- The destructor and `T2DynamicVector<ANTWorldEntity *>::Find` differ only in call/vtable names: this unit's copies of `Clear`, `Begin`, `End` and the vector vtable (`fn_7F139A3C`, `fn_7F139C28`, `fn_7F139C14`, `lbl_80078F38`) cannot take the names other units' copies already have.

## T2DynamicVector<ANTCharEntity *> vs <ANTWorldEntity *> (AGiantClam, APropTramp, AVlad, AJellyFishHarvester, APropStamper)

<!-- archive: L16470-L16477 -->
- The player lists in AGiantClam (`m_vecPlayers`), APropTramp (`m_aUnk174`), AVlad
  (`m_oVec480`) and AJellyFishHarvester (`m_vec480`) are `T2DynamicVector<ANTCharEntity *>`.
  Evidence: under `-frepo` each template instance exists once, yet AGiantClam
  (0x7F0E14BC-0x7F0E15F0) and APropStamper (0x7F139A3C-0x7F139E18) each hold their own
  Clear/PushBack/dtor/vtable, so they are two different element types. Every site that
  pushes into the four lists first checks `IsA(&ANTCharEntity::ms_oClass)` (or pushes an
  `APlayerEntity`), and AVlad casts elements to `ANTCharEntity *`. Stamper's `m_oUnk1A0`
  stays `ANTWorldEntity *`.

<!-- archive: L16478-L16479 -->
- AJellyFishHarvester's old static helpers 0x7F0E748C / 0x7F0E74A4 are the vector's
  `Back()` / `PopBack()` (same unit as the ANTCharEntity copies).

<!-- archive: L16480-L16483 -->
- The hand-written `T2DynamicVector<ANTWorldEntity *>` explicit specialisations
  (`TUnk7F17BA28Vector.h`) were removed: the generic template gives the same code.
  APropStamper went 24 -> 27 VERIFIED once its copies got the right names.

