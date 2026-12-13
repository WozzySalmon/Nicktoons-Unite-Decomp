# Unit notes: `game/AVlad.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11615-L11615 -->
- `game/AVlad.cpp` has its real source but stays NonMatching, linked from the original bytes: 14 of 36 functions verify; 17 are empty bodies with the original's size. (Superseded: every function is now written; see "AVlad written" below.)

<!-- archive: L11616-L11616 -->
- Symbol names pair with the original functions by the original vtable for overrides (`lbl_80069E90`: in dtk's listing, the word at index w holds slot (w-1)/2) and by the address in the name for helpers. Three of the "helpers" are overrides: slot 33 (0x2B8 bytes, at 0x7F0F01F8), slot 134 (creates the behaviour) and slot 136 (creates the schedule).

<!-- archive: L11617-L11617 -->
- Slot 158 returns `(m_iUnk498 ^ 8) == 0` (`xori; subfic; adde`).

<!-- archive: L11618-L11618 -->
- Slot 179 (`fn_7F0EF870`) is written but differs: the original puts the `0.0f` path first.

## AVlad written (Vlad, the vampire boss)

<!-- archive: L12888-L12888 -->
- `game/AVlad.cpp` (NonMatching, linked from the original bytes): every function is written; 25 verify, `Unk7F07C86C` and `Unk7F080534` match but stay UNVERIFIED (they read the file statics at 0x8012907C/88/94, which keep `lbl_` names). States (`m_iUnk498`): 1 teleport out, 2 shielded (summons; damage taken counts up in `m_iUnk42C` and at `TUnk7F0F5E48Object::m_iUnkCC` Vlad is stunned, state 8, with dizzy stars), 3/4 teleport to the "Vlad_0%d" point farthest from the players, 5/6/7 the drop-in, 8 stunned ("stunned_lp"). `m_apUnk460` are the teleport points and `m_apSummonPoints` (was `m_pUnk470`..`m_pUnk47C`) the "Summon_00/01/03/04" points; the "shoot" breakpoint fires a volley of five `AProjectileVlad` (type 0x13) spread from 35 degrees left to 35 right (`Unk7F0EFA14`).

<!-- archive: L12889-L12889 -->
- `TUnk7F0EE51CStrings`' names were wrong: each is now named after its string in game/Unk7F045B60.cpp's table (`ms_strVladCluster` is "vlad_cluster", `ms_strSummon` "summon", `ms_strStunnedLp` "stunned_lp", and so on). `TUnk7F0F05C8FrameIds` (three `TINT`s, unused) became the `TPString8`s `ms_strBreakpoint`/`ms_strMode`/`ms_strShoot`, the breakpoint frame names.

<!-- archive: L12890-L12890 -->
- `TUnk80195B1C::m_aUnk0` became `TINT *m_piUnk0` (Vlad's health); `TUnk80195718` gained `m_pUnk14` (Vlad's `Unk7F0C3C08` values) and its inner 0xC is a union (Vlad reads an int there).

<!-- archive: L12891-L12891 -->
- Idioms: a vector function's condition result stored in a local first (`TFLOAT fTurn = v.GetAngleBetweenVector(Unk7F084050()); if (!(fTurn <= ...))`) frees the condition's temporaries, so the branch's temporaries reuse their slot (in an `if` condition they stay allocated through the branch); this took `Unk7F0EFA14` from 220 to 66 differences. Locals assigned later (`TVector4 vHand; ...; vHand = oHand.GetTranslation();`) get their slots in declaration order before the matrix, and a temporary `TRef` (`pChar->m_pAnimD0->GetModelRef()->Unk7F05C25C(...)`) frees its slot for later temporaries. `TClass *pClass = &AAnimationBreakpointFrame::ms_oClass;` before `GetClass()` keeps the class in a saved register.

<!-- archive: L12892-L12892 -->
- Now 28 verify. The constructor verifies: the first steps (up to the first model call) go through an `ANTCharEntity *pChar` in its own block, and the rest convert `this` again (`ANTCharEntity::Unk7F07F678(0)` called non-virtually, `GetModel(this)`, `static_cast<ANTCharEntity *>(this)` for the arguments); each bone index is one full expression, `m_iUnk420 = GetModel(this)->Unk7F05C1C0(TString8("c_r_hand"))`, so the member is stored before the string's destructor. (The indexed-zero `m_iUnk84` idiom of APatrick's note does come out here.) `Unk7F07C2F0` and `Unk7F0EF8E8` verify with the vector declared before the model block and filled by OpenBarnyard's `TMatrix44::GetTranslation(TVector4 &)` (now in `TMatrix44.h`): `TMatrix44 oHand; TVector4 vHand; { TRef<AModelInstance> oModel(...); oModel->Unk7F05C25C(m_iUnk420, oHand); } oHand.GetTranslation(vHand);`. A plain `vHand = oHand.GetTranslation()` keeps the vector's address in a register; the inline's copy stores through r1. `Unk7F0EF8E8` reads the animation through `pChar` but calls `Unk7F084624()` on `this`.

<!-- archive: L12893-L12894 -->
- Left: `Unk7F0F0EF8` (the original keeps both constant stack arguments of `fn_7F0C4380` in registers), `Unk7F082B5C` (state 7's vector copy goes through a pointer register in the original) and `Unk7F0EFA14` (66 differences, scheduling around the target vector).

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

## AVlad slot 11 and `Unk7F0EFA14`

<!-- archive: L19284-L19288 -->
- Slot 11, state 7: `fDrop` is set in an `if`/`else` (`else fDrop = 0.0f;`),
  not initialised to 0 before the `if`; with the initialiser the copy of
  `m_vUnk450` is scheduled differently. The player count from
  `TUnk80195D14::Unk7F1C6A0C` (unsigned) is compared signed here:
  `pNearby->Size() < (TINT)...`.

<!-- archive: L19289-L19292 -->
- `Unk7F0EFA14`: every `m_vTranslation` read goes through `GetTranslation()`
  (also `.y`), and the volley angle is `fAngle = (5 - n) * 17.5f - 35.0f;
  fAngle *= 0.017453294f;` (one expression keeps the product in `f31`).

## APhaseSoldier near misses (closer)

<!-- archive: L19303-L19307 -->
- AVlad `Unk7F0F0EF8` is one register off: the original keeps the spawn
  call's last stack argument (1) in a saved register across the loop
  (`li r21,1` before it), like the 0 next to it. Param types (`TINT8`,
  `bool`...) for that argument don't change it.

## game/AVlad (.rodata counted)

<!-- archive: L20945-L20949 -->
- Original order (one-piece `tools/splitunit.py`, which also gave the unit its
  `.rodata` range); vtables named (`_vt.5AVlad`, `.12TUnk7F13ED24`,
  `.7TObject`) and the second copy of `_vt.t15T2DynamicVector1ZP13ANTCharEntity`
  at 0x8006A468; -1.0f and 0.0f stand-ins at the end.

