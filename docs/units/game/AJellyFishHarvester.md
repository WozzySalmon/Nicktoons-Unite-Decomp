# Unit notes: `game/AJellyFishHarvester.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10303-L10303 -->
- `game/AJellyFishHarvester.cpp` (was `game/Unk7F0E25F8.cpp`) has its real source but stays NonMatching: 31 of its 49 functions match, while the constructor, destructor, the water-cannon helpers and several state slots still differ. Slot 11 (`fn_7F0E3438`, 1100 vs 1293 instructions), the cannon-aiming callback (`fn_7F0E4AA8`, 322 vs 613) and the player-grab helper (`fn_7F0E5A24`) now have full bodies translated from their m2c drafts and original asm; they still differ in scheduling and in several calls through components whose exact slots are not known.

<!-- archive: L10304-L10304 -->
- The class is a 0x570-byte AEnemyBoss: a jellyfish boss that walks a list of sucked players (0x480/0x498), aims a cannon made of three named models (0x550/0x554/0x558), owns a 0x160-byte `AJellyFishHarvesterBottom`, creates a water crater at 0x4A8, and keeps a harvester-suck state object at 0x4B0. It has a pooled "SoundImpact" `TPString8Static` at 0x80128C10. Its three vtables are the main one (0x80067500), the TObject one (0x80067AA8) and the TUnk7F13ED24 one (0x800674E0).

<!-- archive: L10305-L10305 -->
- The AI-behaviour target node header (`TUnk7F0AEBDCNode.h`) now derives from `T2DList<TUnk7F0AEBDCNode>::Node` (same two-pointer layout), so the fallback target lookup uses `static_cast` instead of a byte offset. The vector helper no longer uses a byte cast (it differs from main by two scheduling instructions); slot 126 copies a `TVector4` and matches.

<!-- archive: L10306-L10306 -->
- The header needs one extra word at 0x41C before the bone ids: without it every member from 0x430 on is four bytes early, which shows up as `!!` on every field access. `T2GenericDynamicVector` gained `friend class AJellyFishHarvester` so the two free-standing vector helpers can read its protected count and element pointer.

<!-- archive: L10307-L10307 -->
- Slots 86/87 and 140 in `ANTCharEntity.h` (and the overrides in `AGhost.h`, `ADoomsdayTrooper.h`, `ASyndicateGrunt.h`, `AEnemy.h`) were corrected: functions `fn_7F07FAA4`/`fn_7F07FAB0` return a float in f1, and slot 140 takes a breakpoint and a payload. Slot 122's `Unk7F07DA44` reads r4, so it now takes an argument. The r4 read by slot 147 is left as a local: changing `AEnemyBoss::Unk7F0BCCC0`'s declaration breaks the many derived definitions that take no argument.

<!-- archive: L10308-L10308 -->
- The original's `.rodata` starts with `TRenderName.h` and `TTextureFactory.h`'s inline strings; both headers are included. The two inline slot functions' 60.0f constants and slot 126's four-word colour table are local statics so they are emitted in `.rodata`, not `.sdata2`. The first float constant of the constructor is the zero at 0x800673B0, so the source stores 0.0f to 0x434 before the 11.0f/10.0f stores.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L15961-L15978 -->
- **ASandy, AGiantClam, AJellyFishHarvester (2026-12-06).**
  - All three `Unk7F07BE88` overrides copy the same 16-byte `.rodata`
    constant (1, 0.1, 2.5, 9.0) as one block (`lwz` words 0, 3, 1, 2). A
    `static const TVector4` has a constructor, so ProDG builds it at run time
    in `.bss`; the original's `.rodata` copy is a plain
    `static const TFLOAT s_af[4]` read as `*(const TVector4 *)s_af`. That also
    makes AJellyFishHarvester's static initialiser match. ASandy and
    AGiantClam had invented values.
  - ASandy calls slot 24 `Unk7F084624` (the state at 0x88), not slot 45, in
    Unk7F07C2F0, Unk7F07C86C and Unk7F082B5C. Its timer is
    `GetFloatMinMax(1.0f, 2.0f)` (no 1.2 constant). Unk7F07BB8C tests the
    `follow_me` string (lbl_8012756C), not `escort_idle_lp`, and returns
    without calling the base when the timer is not negative
    (`if (!(m_fUnk304 >= 0.0f))`; `< 0.0f` compiles differently).
  - AGiantClam Unk7F07C2F0 and Unk7F07C86C call AEnemy slot 151
    `Unk7F0BFDC4()` (not slot 147), test slot 24, use `m_pAnimD0`, and pass
    the argument to the base. Unk7F0BCCC0 resets the target and vector only
    when its argument is 0 and calls the schedule's slot 12 with no null test.

<!-- archive: L16141-L16146 -->
- AFleabotBoss, AJellyFishHarvester and AWalker `Unk7F07C2F0` (hit case
  3/0xB/0x81): like AJackFenton's, the hit animation's length goes to slot
  26 (`Unk7F08462C(m_pAnimD0->Unk7F020F98(...))`). The sources had dropped
  it and called slot 46 (AFleabotBoss), nothing (AJellyFishHarvester, which
  also read the bottom part's animation) or Unk7F07E24C (AWalker). The
  three functions are still far off for other reasons.

## AJellyFishHarvester: hit handler matches (34/49)

<!-- archive: L16214-L16214 -->
- `Unk7F084650` verifies: a hit of kind 4 or 5 while slot 41 is zero asks `FindComponent<AAISchedule>()` (no null test) whether slot 13 accepts schedule 4, then looks the schedule up again to start it with slot 12. Other hits reach `AEnemyBoss` only when slot 42 (`Unk7F084674`, vtable 0x150) is non-zero; the old code tested slot 52.

<!-- archive: L16215-L16215 -->
- `Unk7F0E4A24` verifies as `return a > max || b < 0.0f || !(c >= 0.0f);` inside `if (Size() > 0)` (the last test is the `cror un,eq,gt` form).

<!-- archive: L16216-L16217 -->
- `Unk7F07C86C` verifies. In state 0x46 the jellyfish steps 1.3 units along its facing when it is more than 1.5 from the behaviour's point (`!(DistanceXZ(...) <= 1.5f)`, constants 1.5/1.3/0.01 in that order in `.rodata`); the old code moved it when it was closer than 1.3. The goal is a temporary built in the navigator call through `m_oComponents.GetBehaviour()`/`GetNavigator()` (the original keeps `&m_oComponents` in a register), and the step length is a local loaded before `Unk7F084050`. The base update is `ANTCharEntity::Unk7F07C86C(dt)`: the old virtual call would have re-entered this function.

## AJellyFishHarvester: death handler follows the original (180 vs 180, 19 differ)

<!-- archive: L16267-L16267 -->
- `Unk7F084690` plays the explosion at slot 29's centre (`Unk7F0847A8()`, not `m_vTranslation`) with the int arguments 0 and 1 in that order (as AMiniFleabot's), clears the collision flags (`m_pUnk20->m_iUnk38`, `m_iUnk24`), sets the bottom's model colour (`m_vUnk20`) to white through a `GetModelRef()` temporary, and calls its own slot 18 (`Unk7F08461C(0)`; the old code called the bottom's). The crater goes to 1.2 below the harvester (the old code used the harvester's position and also saved it in `m_vec470`) and the HUD bar is hidden once (the old code hid it twice).

<!-- archive: L16268-L16268 -->
- Left: the original stores `m_iUnk24` through the `this + 0x10` it computed for the slot-29 call (register choice and the order of the crater vector's copy).

<!-- archive: L16269-L16270 -->
- `Unk7F0E5774` (the shot) follows the original (173 vs 172): it starts at the barrel bone (`m_iUnk42C` on `m_pModel554`) and aims at the midpoint of the behaviour's target (slot 21) and its slot-`Unk7F082C48` point, `(pos + point) / 2.0f - vStart` as one expression: the temporaries (op- return at 0x78, op/ return, op+ return, the call's result, then the inline results) are only laid out like the original's in that form. When slot 45 is set it aims along the barrel instead (`fn_7F05BF24` gives the barrel's base, the shot goes from there to the bone). The projectile and sound start at the bone, not `m_vTranslation`. The facing vector (`Unk7F084050`, w = 1) is computed and unused, as in the original. The one extra instruction is the else branch's copy into the shot vector, done through a pointer.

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

## AJellyFishHarvester (2026-12-07)

<!-- archive: L18821-L18826 -->
- Slot 46 `Unk7F084690` verified: the effect call uses `Unk7F0847A8()` on
  `this`; `m_iUnk24` is cleared through `ANTCharEntity *pChar =
  static_cast<ANTCharEntity *>(this)` (the original reuses the `this + 0x10`
  register of the first call), and the crater position is `TVector4
  vPosition = GetTranslation()` (the inline's reference gives the
  original's copy order).

<!-- archive: L18827-L18834 -->
- `Unk7F0E486C` rewritten from the original (110 vs 110, 11 differ): the
  success path comes first (`Unk7F1B9338() != 0 && !(m_fUnk438 < 0)`), the
  config singleton is a local (its `m_pUnkC` is read again after the
  `m_fUnk438` store), the compares are `!(a >= b)`, `!(fScale >= 0)` and
  `!(m_fUnk438 <= fPeriod)` (each gives `cror un`), the reset happens when
  the timer passes the period, and the model scale is `m_vUnk20.Set(f, f, f,
  1)`. Left: in both tails the original loads `m_pModel558` and the 1.0f
  later (scheduling).

<!-- archive: L18835-L18837 -->
- `Unk7F0E5774` (173 vs 172): the else branch's `vShot = translation;
  vShot -= vStart` stores through `r1` in the original, through a copy of
  `&vShot` here (one extra `mr`).

<!-- archive: L18838-L18846 -->
- AJellyFishHarvester `Unk7F0E5554` rewritten from the original (136 vs
  136, 22 differ): when the beam (`m_oUnk4B0`) is off, the facing (assigned,
  so it goes through a temporary) is flattened, the model's bone
  `m_iUnk424` gives the start, and `Unk7F1E59D8(&vPos, &vDir,
  GetTranslation() + Unk7F084050() * 2.0f)` starts it; otherwise it stops
  it. The draft passed the entity position as the start. `pChar` (the
  `ANTCharEntity` base) gives the original's `this + 0x10` register for
  `m_pAnimD0`. Left: the copy of the bone position into `vPos` stores
  through a pointer here, through `r1` in the original.

## game/APlayerEntity.cpp: slot 11 (the update)

<!-- archive: L19993-L20002 -->
- `game/AJellyFishHarvester.cpp`: slot 11 (`Unk7F082B5C__19AJellyFishHarvesterf`,
  `fn_7F0E3438`) was rewritten from the original asm: 1291 vs 1293
  instructions, 92.1% fuzzy (was 49.8%). The beam test is the new inline
  `TUnk7F1E5474::IsGrowing()` (the original builds it as a TBOOL); the
  entity-hash loop calls `m_pEntity->GetClass()` directly (a cast to
  `TObject *` adds a null check the original lacks). What is left: the
  original saves r17-r31 and keeps the hash loop's class pointers,
  `&m_afUnk498`, 1 and 0 in registers, with a 0x110 frame (ours 0x100), so the
  search-vector add and several copies are scheduled differently. Splitting the
  search vector into a named offset or assigning it later made it worse.

<!-- archive: L20003-L20010 -->
- `game/AJellyFishHarvester.cpp`: `Unk7F0E5FD8` (releases the last held
  character) was written from the asm: 340 vs 341 instructions, 97.4% fuzzy
  (was 14.1%). The value passed to `Unk7F1DFDFC` is a separate controller
  pointer (the possessing player `m_pUnk2B8`, the character itself, or TNULL
  when neither input branch runs), not the held character. What is left: the
  original keeps `this + 0x10` (the ANTCharEntity base) in a register for the
  bone lookup and `Unk7F084050`; a base-pointer local, explicit casts and an
  inline helper did not reproduce it.

<!-- archive: L20011-L20022 -->
- `game/AJellyFishHarvester.cpp`: the cannon-aim callback `Unk7F0E4AA8` was
  rewritten from the asm: 612 vs 613 instructions, 95.1% fuzzy (was 24.5%).
  The old draft had the wrong null checks (the original tests `m_pBottom`,
  `m_pModel550` and `m_pModel554`), an `Unk7F084688` test the original lacks,
  and non-inlined animation calls: the original blends through
  `m_oUnk18.FindAnimationRef(...)->Unk7F024750`, turns `m_vec460` towards the
  target by at most 0.15, leads the target by `Unk7F082C48` and clamps the
  pitch in a `while (vFacing.y > PI_HALF * 0.5f)` loop. The behaviour is read
  through `m_oComponents.GetBehaviour()` (the original keeps `&m_oComponents`
  in a register). The frame has 64 unused bytes at 0xC8 (`TMatrix44 mUnused`).
  Left: register choice for `this + 0x10` and scheduling in the
  `vTarget - (m_vTranslation + Unk7F084050())` and barrel-direction copies.

<!-- archive: L20023-L20031 -->
- `game/AJellyFishHarvester.cpp` `.rodata` pool (all but the last 6 words
  now match; +1348): `s_oUnk8006743C.2595` is a function-local static in
  `Unk7F07BE88` (it sits between two functions' constants); `Unk7F0E4AA8`
  names `const TFLOAT fHalf = 0.5f` first; `Unk7F0E5A24`'s two state calls
  are slot 25 `Unk7F084810(2, -1.0f)`, not slot 18; a `TSTRIPPED` stand-in
  gives the unreferenced -1.0, 0.0 before the vtable; the 11 small virtuals
  after the static initialiser are `inline` in the `.cpp`, so their 60.0s
  follow the class name. Left: six unreferenced zero words between the last
  vtable and `"SoundImpact"`.

## AJellyFishHarvester constructor (`__19AJellyFishHarvester`)

<!-- archive: L20089-L20089 -->
- Rewritten from the asm: the float fields at `0x430`–`0x448`, `m_vec480`, `m_pCrater` and `m_iUnk560` are in the initialiser list (stored before `AEnemyBoss` members' later work).

<!-- archive: L20090-L20090 -->
- The old draft had wrong fields: the motor call is slot 13 with a float (not `Unk18` with a vector), the health is the int `m_piUnk0[2]` of `TUnk80195B1C`, the flag clear is `m_oUnk84.Set(2, TFALSE)`, the copy goes to `m_iUnk180` (not `0x190`), and the matrix rotation goes to models `0x554`/`0x558`. No null checks on `FindComponent` results.

<!-- archive: L20091-L20092 -->
- Remaining: the original computes `this+0x10` into a scratch register, then copies it to r24 (`mr r24,r11`); ours computes straight into r24. Opcodes otherwise line up (625 vs 626).

## GetTranslation() sweep (closer only)

<!-- archive: L21717-L21722 -->
- `tools/trysub.py` tried the inline `GetTranslation()` for `m_vTranslation`
  reads in 88 units. `p->m_vTranslation` never improved; a bare
  `m_vTranslation` (on `this`) did in 6 files (AJellyFish 69 -> 40,
  ADoomsdayTrooper 41 -> 25, AJellyFishHarvester 2848 -> 2685, ACrocker,
  AMiniFleabot, APropGeneratorMain). No new matches.

## FRAMEGAP sweep (padding locals removed)

<!-- archive: L21770-L21774 -->
- Already near misses, now marked too: AJellyFishHarvester `Unk7F0E4AA8`
  (64 bytes), AMiniFleabot and AFleabotBoss `Unk7F080534`, AWalker
  `Unk7F082B5C` and `Unk7F080534`, Unk7F064A8C `fn_7F065644`,
  `fn_7F065F5C`, `fn_7F065CCC` (32 bytes: neither its `vWorld` nor the
  padding vector was ever used).

