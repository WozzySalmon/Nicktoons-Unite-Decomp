# Unit notes: `game/AGiantClam.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9042-L9080 -->
- `game/AGiantClam.cpp` (was `game/Unk7F0DFAB0.cpp`) has its real source but
  stays NonMatching: 17 of 29 functions verify byte for byte, 2 have matching
  instructions with unresolved targets, and 10 differ.

  The class is a trap enemy (0x440 bytes, parent AEnemy). It keeps a
  `T2DynamicVector<ANTWorldEntity *>` of nearby players at 0x400, a target
  position at 0x420 and the target character at 0x430. It builds a static
  motor, a behaviour and a schedule, lists nearby players each frame, and
  switches animations on schedule ids 0x3C-0x3F.

  Matching findings:
  - The five former helper functions are now the virtual overrides
    themselves (slots 126/133/138/141/147), using main's signatures. The
    unit now compiles exactly 29 functions, like the original. The inline
    thunks and separate address-named helpers are gone; their symbols were
    renamed to the compiled override names.
  - The nearby-player vector is a plain `T2DynamicVector<ANTWorldEntity *>`;
    Clear, Size, PushBack(const T &) and the inline destructor are the
    template's copies at fn_7F0E14BC/DC/E4/F0, all four verified. Their
    symbols and the vector's vtable were renamed to the compiled names and
    the unit owns its .rodata/.bss ranges.
  - `m_pUnk430` and `Unk7F0E088C`'s argument are `ANTCharEntity *`, as in
    AGiantClamBehaviour. Player-only fields/calls use `static_cast` after the
    original's `IsA(&APlayerEntity::ms_oClass)` test; the AEnemy-only slots
    147/178 use the same `void *` downcast pattern as the behaviour unit.
    `m_pUnk320` and `Unk7F0A5660()` keep main's `APropBomb *`/`AShield *`
    types. Added `APlayerEntity::m_iUnk340` at its original offset.
  - Slot 11 now includes slot 149/52/178 checks, the held-bomb slot 33 call,
    the `pUnk2B8` component list and the input component; Unk7F0E088C now
    includes slot 178, the held-bomb slot 33 call, slot 82/25/85/109/14 and
    both component-list branches. They are still 387/470 of 419/587
    instructions from matching; the remaining gaps are register allocation
    and manual component-loop shapes.
  - The real AGiantClam.h replaces main's placeholder and keeps its
    `m_pUnk430` word and AEnemy's `m_uiUnk3D4`; AGiantClamBehaviour's own
    header is included, so no stand-in class remains. Slots 133/141 take
    TINT/TFLOAT as main declares.
  - The remaining differences are register allocation and the original's
    word-store copy in slot 126.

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

## AGiantClam: contact handler matches

<!-- archive: L16233-L16233 -->
- `Unk7F0836B8` verifies. The 4th argument is the contact's pooled name, compared with `lbl_80197128` as a `TPString8` (as in `APropTrampPlatform`; the old code compared the 3rd argument as an int). For a character (inline `TObject::IsA`) it starts clam schedule 0x3E through slot 12 (`Unk7F1C1548`, no null test; the old code called `SetUnk10`), then adds the character to `m_vecPlayers` when it is not above the clam and the contact normal (3rd argument) has a positive dot product with -Y. The entity pointer and the clam's position reference are taken after the schedule call; the entity is pushed by reference, so it is stored before the tests.

<!-- archive: L16234-L16235 -->
- `Unk7F080534` verifies. It acts only on a frame breakpoint (exact class, `pClass` local loaded first) named `lbl_80196BE0`. In state 0x3D (slot 24 `Unk7F084624`, read again for the next test) it starts schedule 0x3C when the behaviour has no target (slot 21 `Unk7F1B9338`), otherwise grabs that target with `Unk7F0E088C`; in state 0x3E it releases the target and clears `m_vUnk420`. The old code released and cleared on every breakpoint and tested slot 17.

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

## game/AGiantClam: slot 11, the update (100% in objdiff)

<!-- archive: L19892-L19902 -->
- `Unk7F082B5C__10AGiantClamf` was a wrong draft (0%); rewritten from the
  assembly it matches except two `lis` relocations that dtk left as raw
  `0x8006` (fncmp `~~`). It returns early when the clam isn't visible
  (`m_iUnkCC`) and holds nothing; for the held character (`m_pUnk430`) it
  calls motor slot 37 with 1, then: a player who is struggling and set
  (`Unk7F0846BC` and `m_iUnk2B4`) gets input back on the entity at 0x2B8;
  else a player whose slot 50 is set gets `Unk7F09C968(1)` and input back;
  a non-player has its `AAISchedule` reset (`SetUnk10(0)`). Then each
  listed player on the ground is pushed (motor slot 30) up to y -11.5,
  straight up when his input stick is moving, else back the way he came,
  gets `(0, -7, 0)` at 0.3 (slot 34) and state 20 (slot 25).

<!-- archive: L19903-L19909 -->
- Shapes that mattered: the on-ground test is `pPlayer->IsA(...)`
  (TObject's inline) choosing between two identical motor calls (with
  `GetClass()->IsA` the class address isn't hoisted: 38 differences); the
  push vectors are temporaries in the calls (the vtable loads come first);
  the player is `m_vecPlayers.At(i)` (index register first in `lwzx`); and
  a `TVector4 vUnused` after the position fills the original's untouched
  slot at 0x20.

<!-- archive: L19910-L19917 -->
- `Unk7F0E088C` (grab and release, 587 instructions) is rewritten and
  verifies. It shares the update's shape for the held character (motor
  slot 37, the three input/schedule paths); grabbing also calls player
  slot 176, drops a carried bomb (`Unk7F084650(this, 0x52, ...)`, then
  `Unk7F1274CC` if it is an `APropBomb`), removes the shield (slot 82 on
  `Unk7F0A5660()`, `Unk7F0A5668(0)`, state 2) and moves the character to
  the clam; releasing turns him along `GetTranslation() - m_vUnk420`
  (declared, then assigned: two copies) and sends him event 0x42.

<!-- archive: L19918-L19929 -->
- The unit is now **linked (Matching)**. Needed for the bytes:
  - slot 135 is the AStaticMotor maker (`Unk7F0DFD04` renamed
    `Unk7F079814__10AGiantClam`); the header's extra slot-135 virtual left
    the vtable pointing at an undefined function;
  - `Unk145` and `Unk7F08470C` (inline virtuals) are defined before the
    constructor, so they come before the vector's template destructor at
    the end of the unit;
  - the `{1, 0.1, 2.5, 9}` table is a function-local static of
    `Unk7F07BE88` (a file-scope one goes to the end of `.rodata`);
  - a `TSTRIPPED` `UnkStripped()` returning `-1.0f` after the grab fills
    the word before the vtables (the next word is alignment).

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

