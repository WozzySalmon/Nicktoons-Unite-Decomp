# Unit notes: `game/ACalamitous.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11145-L11242 -->
- `game/ACalamitous.cpp` (was `game/Unk7F11399C.cpp`) has its real source but stays
  NonMatching: 49 of 60 functions verify, with the class registration, the
  constructor, the destructor, slot 35 and the static initialiser (fourteen
  pooled strings, renamed `s_strACalamitous...`).
  ACalamitous is the final boss (0x890 bytes), an `AEnemyBoss` with four
  turrets (0x4D0), four shields (0x4E0) and the current character index at
  0x41C.
  - Every function is written. Slot 6 (`Unk6`) is a near miss: it saves
    the transform (0x10, a `TMatrix44`) and a bit per component (0x50, a
    `TBitField<32>`) in the `ASSeqController` slot at the entity's 0x2C.
    Its two component loops index the bit field with `1 << i` and no word
    division, and the clear branch uses `lwzx` with a register known to be
    0; neither `TBitField::Set`/`IsSet` nor a raw `m_Values[0]` gives that.
  - Near misses: `Unk7F07C2F0` (the original tests 0xA5 with `bgt`, 0xA3
    with `bge` and 0xA1 with `blt`; ProDG rewrites the constants),
    `Unk7F084708` (the original indexes its two arrays with two counters),
    `Unk7F115194` (two instructions swapped). Also:
    - `Unk7F116F24` (11 instructions): in its first loop the original keeps
      the matrix row pointer and the constant 1 in swapped registers, and it
      orders the last `GetPlayer` differently.
    - `Unk7F1176B0` (one instruction): the original keeps `&vPosition` in
      r31 only up to the spawn call, puts the grenade there and recomputes
      the address for the sound. `Unk7F117C28`, the same code with one more
      live register, verifies.
    - `Unk7F119A98`: the original keeps `&vDirection` in a register across
      the join of its two branches, though the no-target branch never
      touches it.
    - `Unk7F082B5C` and `Unk7F07BB8C`: register choices only (`this` and
      the ANTCharEntity copy; a 0 the original keeps in r29 across a call).
    - `Unk7F118A78` (two instructions): the original loads `m_iUnk4AC` into
      r0 and copies it before the `addi`.
    - `Unk7F084810` (5 instructions) and `Unk7F1176B0`: the inlined
      `TRandom::RandRaw` keeps the decremented count in r9 in the original
      and in r0 here.
    - `Unk7F118144` and `Unk7F1185B4` match: the behaviour's mask is a
      `TBitField<32>` read with `IsSet` (the `lwzx` with a 0 register), and
      the schedule is found through the inline `ACalamitous::GetSchedule()`
      (no null check on `this`). Generator checks 3 and 4 needed the
      `TPString8` copy (operator=) to add the reference through the pointer
      it stores (include/toshi/TPString8.h).
  - `Unk7F118144(generator, boss)` and `Unk7F1185B4(generator, on, boss)`
    are static callbacks (renamed with their parameters): the constructor
    stores them with the boss in each "generator_0N" prop (0x1CC..0x1D8).
    The generator's name is compared through a `TPString8` copy and its
    `const TString8 *` conversion (the test jumps to the empty string).
  - `m_vecUnk880` (the boss's position, set by `Unk7F119DD8`) is read
    through a `const TVector4 &` in `Unk7F084810`, `Unk7F07BFF8` and
    `Unk7F118E68`: with the member read directly, ProDG interleaves the loads
    and stores of a subtraction; through the reference it loads x, y and z
    first, as the original does. `Unk7F118E68` compares with `0.1f * 0.1f`
    (0.010000001 in `.rodata`, not 0.01f). `Unk7F07BFF8` reads the camera
    point through `TUnk80195960::GetUnk1A0()`, a by-value copy.
  - `Unk7F084810`'s cases are in the order 0xAA, 0xA2, 0xA1, 0xA3, 0xA4,
    0xA5, 0xA6, 0xA7, 0xA9, 0xA8.
  - The player picker `Unk7F116F24(angle, min range, max range)` keeps the
    last pick at 0x468 and avoids it unless it is the only choice. The
    shrink-ray attack's helpers are at 0x500 (`TUnk7F1E939C`, Vlad's fist
    attack) and 0x560 (`TUnk7F1E28BC`, the shrink ray; it ends at 0x848, so
    the old `m_pChar840` was its weapon pointer). They are real members:
    `fn_7F1E28BC`/`fn_7F1E291C` are `TUnk7F1E28BC`'s constructor and
    destructor. The constructor stores the bones and turrets in the order
    0, 2, 1, 3 and converts `this` to `ANTCharEntity` once in a block for
    the first steps and again (`pChar`, a second register) after the
    `GetModelRef(this)` callback setup.
  - Every gun computes its bone position with the same
    `TRef<AModelInstance>` block; the matrix and the `TRef` share the frame
    with later block-scoped vectors, so the declaration order and scopes
    decide the stack layout (`Unk7F119A98`'s second vector is block-local
    in one branch and reuses the slot of the position declared later).
  - `Unk7F11688C`'s switch cases are in the order 0, 2, 1, 3, and two of
    them share a tail; `config.yml` adds the `@ha` relocation dtk missed at
    0x7F116970 (`lbl_800715E0`).
  - `Unk7F116550`, `Unk7F07BB8C` and `Unk7F084650` read the behaviour's
    used-attack mask through a file-local `GetBehaviour(ANTCharEntity *)`;
    with the plain member access the original's copy of the base pointer
    disappears. The same goes for `GetModelRef(ANTWorldEntityAnimated *)` in
    `Unk7F119DD8` and `Unk7F07BFF8`.
  - `Unk7F084650` and `Unk7F082B5C` store `m_iUnk294` through an
    `ANTCharEntity *pChar = this` copy; the virtual calls go through `this`.
  - The unit owns `.rodata` 0x80071370-0x80071E40 and `.bss`
    0x80129CDC-0x80129DB4 (the `TClass` and fourteen `TPString8Static`s).
    The static initialiser matches only with the `TClass` definition before
    the `TPString8Static` definitions.
  - The destructor deletes the four shields and the four turrets in one loop,
    clears 0x854 and destroys the two helpers at 0x500 and 0x560.
  - Slots 134, 136, 138, 141 and 144 are overrides of ANTCharEntity's
    slots; slot 144 (`Unk7F07BFF8`) takes a float in the base as well.
  - `Unk7F117F5C` and `Unk7F118D58` return a `TMatrix44` and a `TVector4` by
    value (the result's address in r3, `this` in r4). `Unk7F11A074`,
    `Unk7F11A130`, `Unk7F11A1F0` and `Unk7F11A28C` are static.
  - `Unk7F11A304`'s second argument is a position (`const TVector3 *`); with
    none it plays the sound at the boss's translation.
  - `Unk7F11A3C0` reads the entity's words at 0x3C and 0x40 as objects, but
    APropStamper reads 0x3C as a type number, so `ANTWorldEntity.h` keeps
    an int there and this function casts.
  - `include/game/TUnk7F11BAB0.h` (used by ACalamitousBehaviour and
    ACalamitousSchedule) is a placeholder for ACalamitous; its two
    functions now use ACalamitous's mangled names.

<!-- archive: L11619-L11619 -->
- ACalamitous called `fn_7F1E98E8` through a free-function declaration; it is `TUnk7F1E939C`'s destructor (AVlad holds one at 0x4B0), so the declaration's label is now `_._12TUnk7F1E939C`.

## game/ACalamitous (.rodata counted)

<!-- archive: L20913-L20916 -->
- Definitions put in original address order with a one-piece
  `tools/splitunit.py` spec (it orders a unit's chunks by address and keeps
  declarations with their first user). The four small virtuals after the
  static initialiser are `inline`; `GetSchedule` is `TSTRIPPED`.

<!-- archive: L20917-L20918 -->
- The cage-name table is a static of the function that reads it (the original
  writes it and its strings with the function, after "irisdoor").

<!-- archive: L20919-L20920 -->
- Stand-ins: 0.3f and 1.0f after Unk7F119A98, a trailing -1.0f.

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

