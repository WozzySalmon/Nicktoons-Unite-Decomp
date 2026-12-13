# Unit notes: `game/AActor.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7216-L7269 -->
- `game/AActor.cpp` (was `game/Unk7F19D478.cpp`) has its real source but stays
  NonMatching: `Unk7F19D670` (222 vs 177 instructions), `Unk7F19D954` (30 vs 30,
  12 differ) and `Unk7F19D9CC` (154 vs 159) keep the original's data flow but
  not ProDG's registers/stack slots. The other eleven functions and the static
  initialiser are VERIFIED.
  - AActor (0x170 bytes, align 16, runtime, parent ANTWorldEntityAnimated) is
    the base of the named actors. It keeps a sound id at 0x164, builds a
    TGenericListener at 0x150, connects two more listeners at 0xD4 and 0x150,
    plays/stops the sound by entity name ("harvester_SS"/"harvester_SS_02")
    and spawns a projectile at the "c_r_hand" animation breakpoint.
  - Built against current main: slot 6's three-word signature, slot 5's
    `(TINT, void *)`, Unk7F083E9C's static declaration, TMatrix44::IDENTITY and
    AModelInstance's inline `Delete()` are all main's declarations. Only three
    additions were needed: `m_pUnk4` at +4 in TUnk7F23A0D8 (from the `stw` in
    fn_7F19D670), `Unk7F084F6C` as a static member of ANTWorldEntityAnimated,
    and `m_fUnk8` at +8 of main's TUnk80195B1CObject (from
    `lwz r9,0x10(r11); lfs f1,0x8(r9)` in fn_7F19D9CC); main already had
    `m_pUnk10` at +0x10. ATimmyWeapon.h was
    returned to main's TINT arguments; the unit passes `(TINT)this`, which is
    what the newer APropBall source expects too.
  - The listener/emitter addresses are real members: AModelInstance::m_oEmitter8
    (+8), AAnimatableObject::m_oEmitter44 (+0x44) and
    ANTWorldEntityAnimated::m_oListenerD4 (+0xD4). TGenericEmitter gained an
    inline default constructor. The listener is proved by `addi r3,r30,0xD4`
    before Connect in fn_7F19D670: Connect stores the caller at listener+0xC and
    the callback at +0x10, i.e. entity +0xE0/+0xE4. Its m_pNext/m_pPrev are at
    entity +0xD8/+0xDC. Main's m_pUnkD8/m_pUnkDC/m_pUnkE0 were therefore removed
    from the header, and the only two sources that read them
    (ASandyBehaviourEscort.cpp's two chain reads and AGhostGeneric.cpp's four
    model reads) now read the listener's fields at those same offsets.
  - Unk7F19D9CC is a non-static member called on the actor from Unk7F19D954;
    its mangled name is now `Unk7F19D9CC__6AActorP17AAnimatableObjectP25AAnimationBreakpointFrame`.
    The string-table calls use main's `TUnk80195678::ms_pSingleton`, and the
    sound calls use `TVector4::AsVector3()` instead of a type pun.
  - The projectile call uses the real AProjectileVlad vtable (lbl_8008A7F0):
    the class derives from main's AProjectile (no T2Generic* base in this
    header), so slots 3-10 use main's destructor/Unk03-Unk09 declarations and
    only the new slot 11 is declared, as fn_7F174A54 (it stores the actor at
    +0x40). The 0x90-byte allocation in fn_7F16D5C4 is noted in the comment;
    this view declares the inherited 0x40-byte AProjectile data only. No
    placeholder pure-virtual slots, duplicate declarations or template copies
    are emitted.
  - The float at 0x8008E6C4 is 0.0f, not 0.5f; 0x8008E6C8 is -1.0f. The
    "[ERROR]" string comes from AAnimatableObject.h's TRenderName include.
    game/TUnk7F19D954.h declares the 0x14-byte animation-event array and one
    fn_7F006228 (GetCount) method.
  - fn_7F19D954's loop counter appears in CTR (mtctr/mfctr) only when the
    source counts up from zero; the closest version differs in 12 instructions
    (register swap, where the event pointer is formed, addic vs subic).
  - In `Unk7F19D670`, main's TRef::Destroy now emits a null test before
    AModelInstance's inline `delete this` at each of the three counted-model
    releases (45 extra instructions). The original has no null test there. Tried
    reverting the emitter member and reintroducing the byte cast; the diff count
    did not change, so the real emitter member was kept.

## ASyndicateGruntBehaviour and APropShieldGenerator (2026-12-06)

<!-- archive: L16459-L16459 -->
- `game/AActor.cpp` (NonMatching, FRAMEGAP): `Unk7F19D954` matches with the entry count in a local and `pData->m_aEntries[i]` indexed directly (no entry pointer). `Unk7F19D9CC` matches with the model references and the bone name as temporaries, `vDirection.Set(oMatrix.AsBasisVector3(BASISVECTOR_UP))` (w = 1), the class pointer loaded before `GetClass`, the class pointer loaded before `GetClass`; left is only the frame: the original has a 16-byte slot between `vDirection` (0x18) and the matrix (0x38) that no instruction touches. An unused `TVector4` there matches (and the unit links) but is not written (FRAMEGAP).

## FRAMEGAP sweep (padding locals removed)

<!-- archive: L21762-L21769 -->
- Matches lost: ABINKMoviePlayer `CreateSurfaces` (16 off, 32 bytes; maybe
  four `TVector2` temporaries for `m_oRect`), AGndMotorComponent
  `fn_7F0B6918` (87), APlayerBehaviour `Unk7F0B1CB0` (6; unit unlinked),
  AGiantClam `Unk7F082B5C` (32; unit unlinked), ACalamitous `Unk7F11757C`
  (15), AFleabotBoss `Unk7F0FF8CC` (23), TUnk7F06A114 `Unk7F06B528` (32;
  the camera reader keeps a target and eye at those offsets), AAIMoveProbe
  `ProbeGround` (46; OpenToshi's has a `vNormal` there), plus this
  session's AAIPathFinder, AActor, TUnk7F053798 and ADoomsdayTrooper ones.

