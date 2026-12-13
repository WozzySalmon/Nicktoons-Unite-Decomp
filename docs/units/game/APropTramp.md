# Unit notes: `game/APropTramp.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9349-L9355 -->
- `game/APropTramp.cpp` (was `game/Unk7F15C208.cpp`) has its real source but
  stays NonMatching: 12/21 functions verify. The class is a 0x1A0-byte animated
  world prop: it keeps the entities that touched it in a four-byte-pointer
  vector at 0x174, builds the named animation `anim_bounce`, reads the
  `BounceSound`/`AABBDimensions` properties, bounces players and reads
  `APlayerInputComponent` at +0x1C/+0x30 to choose the motor command. Main's
  `APropTramp.h` is kept with this unit's compiled names and real member types.

<!-- archive: L9356-L9361 -->
- Vtable: slots 1, 11, 12, 14, 32, 34, 66, 81 and 84; slot 84 is new and main
  names it `Unk7F07DB8C`. Slot 81's body reads four arguments (r4-r7), so
  `AWorldPropAnimated::Unk7F13D4A4` and AJellyFish's override now take them;
  this unit calls the parent as `AWorldPropAnimated::Unk7F13D4A4(...)` and
  copies `TVector4`s by value. Slot 32's body also reads r6/r7; main's
  four-argument declaration is used directly.

<!-- archive: L9362-L9365 -->
- The second constructor reads r5 and stores it at 0x198: its signature is
  `APropTramp(const TPString8 &, APropPlatform *)` (main's header uses the
  broader owner type; r5 is stored at 0x198). The two create
  functions call the no-argument constructor.

<!-- archive: L9366-L9368 -->
- Main's `T2DynamicVector<T>::Iterator` constructor is inline again: the
  original's fn_7F15D2C8/D2DC store the two words directly, so `Begin`/`End`
  verify in this unit.

<!-- archive: L9369-L9374 -->
- The vector member is a plain `T2DynamicVector<ANTWorldEntity *>` at 0x174
  followed by a four-byte pad at 0x18C, so the original's later members stay
  at 0x190/0x194/0x198/0x19C. The template's
  own `Clear`, `Size`, `PushBack`, `Begin` and `End` are used with no labels;
  `Begin`/`End` (fn_7F15D2C8/D2DC) now verify in this unit. The shared header
  was restored to main's version apart from that definition here.

<!-- archive: L9375-L9381 -->
- No byte-offset casts remain. `AModelInstance::m_pUnk18` is typed; like
  APropShrinkable/AShield, `TUnk7F022F6C::m_iUnk44` (a TINT) is cast to the
  camera-collision set pointer. The float at TObject+0x4C is
  `ANTWorldEntity::m_vTranslation.y` (TObject is at 0x18), the entity comes
  from `static_cast<ANTWorldEntity &>(a_rObject)`, the sound position uses
  `m_vTranslation.AsVector3()`, and the platform call uses main's slot 85
  `Unk7F150928()` with no arguments (main corrected the signature). Pointer members are `m_pUnk194`/`m_pUnk198`.

<!-- archive: L9382-L9390 -->
- Default-constructing the `TRef` locals and assigning afterwards leaves the
  destructor with all 80 instructions matching (UNVERIFIED, 0 differ, three
  vector-template targets unchecked). Slot 84 also has 111 instructions with
  60 differences. The remaining unmatched functions differ mainly in ProDG's
  register allocation/instruction order; slot 11 is 266 vs 307, slot 32 is
  168 vs 144 (the by-value slot-85 arguments add instructions), slot 81 is
  54 vs 62, and fn_7F15D2C8/D2DC each have one extra `mr r9,r3` in the
  original. The first 0x60 bytes of this unit's .rodata match the original,
  so no `UnkStripped` stand-in is needed.

<!-- archive: L9391-L9392 -->
- Main's `TUnk7F069E78.h` already declares `Unk7F069AA8(TINT &, const char *)`
  and `extern const TINT lbl_80197CF8`; this unit uses both unchanged.

<!-- archive: L9393-L9398 -->
- Names: the class, "BounceSound", "AABBDimensions" and the TClass name come
  from strings in this unit; slot names come from the parent headers and
  `tools/vtdecl.py`; the constructor's owner argument comes from
  APropTrampPlatform's unit; everything else is address-named. `lbl_80196E4C`
  is `anim_bounce` and `lbl_80197128` is `mat` (from the pooled-string table
  at 0x800B7098).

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

## Link blockers of fully verified units (2026-12-10 pass)

<!-- archive: L20293-L20299 -->
- `game/APropTramp.cpp`, `Unk7F13D4A4`: the original calls the parent's
  slot 81 (`AWorldPropAnimated::Unk7F13D4A4`) without setting r7, the fourth
  argument (r7 still holds the matrix-copy pointer), while
  APropPickupable's override passes a fourth argument to the same function.
  A DeepSeek patch matched it by calling the parent through a free-function
  alias with three parameters; that was rejected. No natural C++ found yet.

