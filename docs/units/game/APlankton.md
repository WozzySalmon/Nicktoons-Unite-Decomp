# Unit notes: `game/APlankton.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6493-L6495 -->
- `APlankton` needs its own `static TClass ms_oClass` (the original targets
  `_9APlankton.ms_oClass`, not `AEnemyBoss`'s). AAIBehaviour, APlayerBehaviour,
  AEnemyBehaviour and ANTCharEntity are unchanged from main.

<!-- archive: L6496-L6501 -->
- No hand-made byte casts remain: slot 27 uses `m_pUnk0C` and
  `static_cast<TObject *>(pEntity)`. The original's `.rodata` has "centreway"
  and -1.0f that no code uses; two TSTRIPPED stand-ins emit them at the
  original offsets. The four zero bytes after "bad_alloc" and the
  "[ERROR] %s is to long..." string come from TRenderName.h / its inline empty
  string.

<!-- archive: L11589-L11589 -->
- `game/APlankton.cpp` has its real source but stays NonMatching, linked from the original bytes: 23 of 50 functions verify; 26 are empty bodies with the original's size.

<!-- archive: L11590-L11590 -->
- APlankton is the plankton boss (0x770 bytes, align 16, parent AEnemyBoss). ANTCharEntity sits at +0x10, so the entity's position `m_vTranslation` is at APlankton+0x70 (not the `m_vUnk70` member, which is at +0x80).

<!-- archive: L11591-L11591 -->
- Slot 147 passes its argument to AEnemyBoss's and then calls the schedule's slot 12 (`Unk7F1C1548`, offset 0x60) on `FindComponent<APlanktonSchedule>()` with no null check. Slot 6 returns ANTCharEntity's result. Slot 99 calls AEnemy's version (`fn_7F0BEF34`), not AEnemyBoss's.

<!-- archive: L11592-L11592 -->
- `fn_7F1072A0`'s two distance tests return 1 when the boss is *not* within 0.5 of the target (`!(d <= 0.25f)`, giving `cror un, eq, lt; bso`).

<!-- archive: L11593-L11593 -->
- `fn_7F1090B8` matches with the source order 0x4F8, 0x4FC, 0x500.

<!-- archive: L11594-L11594 -->
- `fn_7F1090DC` (stubbed) calls slot 42 of the alarm light (`m_pUnk4E0`, an ANTWorldEntity) with `(this as ANTCharEntity, 0)`; ANTWorldEntity.h declares slot 42 with no arguments.

<!-- archive: L11595-L11595 -->
- `TUnk80195718` gets pointers at 0x8, 0xC and 0x10 (APlankton reads 0x10).

## ACrocker, APlankton (bosses), APropDoor and the prop switches linked

<!-- archive: L12902-L12905 -->
- **ACrocker** (73 verified): the per-frame update verifies with per-case
  `TVector4 vMove` locals, `case 2: case 0x9D: break;`, `!(x <= K)` compares
  and a `const TVector4 &rcOffset` reference. Its function-local static
  data symbols still have address names.

<!-- archive: L12906-L12914 -->
- **APlankton** (42 verified): the constructor verifies (the beam loop calls
  `TUnk7F1DC898Beam::SetOwner`, the transform's doubled float is the w of
  the matrix's second row through `AsBasisVector4`). Near misses with notes:
  the per-frame update (323 vs 325: the beam end copy), Unk7F084654,
  Unk7F07C86C, Unk7F084810 (Unk7F108DEC now matches). Layout facts: the bone ints at
  0x410..0x424, floor points `m_avUnk470[6]`, pulse grenades
  `m_apUnk4E8[4]`, beams `m_aUnk510[2]` (TUnk7F1DC898Beam, the six
  `fn_7F1DC898..7F1DD880` functions renamed), shockwave rings at 0x6B0,
  `TUnk80195B1C::m_fUnk78` is the beam length.

<!-- archive: L12915-L12921 -->
- **TUnk7F0247A4::m_pNamedAnimationSet is a `TRef<ANamedAnimationSet>`**
  with `GetNamedAnimationSet()` returning a copy. Its destructor's release
  is the member's own (still verifies). With it the "build the named
  animations" functions of APropDoor, APropBreakable, APickupMega,
  APropSwitchTarget, APropSwitchSlam(Repeating), APropSwitchQuarterBackSmash,
  APropSwitchPressure, APropLever, APropValve, APropTrampPlatform and
  ATimmyWeapon verify (model refs as call temporaries).

<!-- archive: L12922-L12925 -->
- **Linked:** APropDoor (two stripped members for its unused `0.0f` and
  `-1.0f`), APropSwitchTarget, APropSwitchQuarterBackSmash, APropValve,
  APropSwitchPressure, APropLever, APropSwitchSlam,
  APropSwitchSlamRepeating, APropTrampPlatform, ATimmyWeapon.

<!-- archive: L12926-L12930 -->
- **ATimmyWeapon's unit starts at GetClass (0x7F18AE9C).** The "PowerupData"
  TRB loader (`fn_7F18ADD0`, `fn_7F18AE60`) is game/Unk7F18ADD0.cpp with
  `.rodata` 0x8008C848 and `.sdata` 0x80195C30..0x80195C38; the next
  `"bad_alloc"` (0x8008C860) and 8 zero bytes of `.sdata` (0x80195C38) are a
  code-less unit, game/Unk8008C860.cpp.

<!-- archive: L12931-L12933 -->
- **APropPlatform** slots 86 and 88 keep their symbols.txt names through
  `__asm__` until their parameter types verify (APropTrampPlatform's linked
  vtable needs them).

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

<!-- archive: L17333-L17335 -->
- `game/APlankton.cpp`: `Unk7F1074C4` (fn_7F1074C4, renamed
  `Unk7F1074C4__C9APlankton`) returns lbl_80195B1C's 0xC object's float
  at 0xFC (`TUnk7F0F5E48Object::m_fUnkFC`, typed).

## AJellyFishHarvester (2026-12-07)

<!-- archive: L18911-L18913 -->
- APlankton: slot 25 `Unk7F084810` verified: the position reference is
  `pChar->m_vTranslation` (an `ANTCharEntity *pChar = this` declared first),
  and case 0x16 calls `Unk7F084118` on `this`, not on `pChar`.

