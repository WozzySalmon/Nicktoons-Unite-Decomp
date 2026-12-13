# Unit notes: `game/AGoddardISD.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L3649-L3687 -->
- `game/AGoddardISDSchedule.cpp` (was `game/Unk7F0EB25C.cpp`) is linked.
  AGoddard's enemy schedule (0x58 bytes, no data of its own) registers four
  schedules ("GoddardISD_PulseAttack", "_BeamAttack", "_ClawAttack", "_Spawn")
  in the 4-record table at 0x80128E84. Its overrides use the schedule manager
  at 0x18 and the AI behaviour at 0x20 (slot 33), and slot 19 reads the enemy
  state at 0x174 to pick one of three floats behind lbl_80195B4C.
  - The owner at 0x0C is the schedule's `ANTWorldEntity` part; the enemy is
    `AGoddardISD` (0x500 bytes, its own unit is `game/AGoddardISD.cpp`), whose
    AEnemy part starts 0x10 earlier. `Unk7F0E9BCC` is its member and `m_iUnk400`
    its word at 0x400. The casts go through an `ANTCharEntity &`: a direct
    `static_cast<AGoddardISD &>(*static_cast<ANTWorldEntity *>(...))` makes
    ProDG emit a null test the original does not have; the intermediate
    reference and a plain pointer cast with the original's null check in
    case 0x10 give the original instructions.
  - AEnemySchedule slot 19 (`Unk7F0C7600`) returns a float, as its code and
    the override show. Slot 14 keeps AAISchedule's `(TINT, TBOOL)` signature;
    a one-argument override would not match the base slot and would shift all
    later vtable entries. `fn_7F0C6F68` itself reads only `(this, id)`, so
    slot 14 calls that implementation as an AEnemySchedule member after the
    0x72 case; passing the unused flag through the virtual base requires
    saving r5 across the call to `AGoddardISD::Unk7F0E9BCC` and emits 21
    instructions instead of the original's 19.
  - The four task tables are `static const` *inside* `InitialiseClass`: that
    emits them after the header strings and before the literals/vtable, as
    in the original. Making them `extern const` gives the same bytes but also
    creates `_GLOBAL_.I/D.s_aPulseTasks` ctors, which the original does not
    have; defining them at namespace scope with plain `const` puts them after
    the strings instead.
  - The two unread floats after the 0.0/0.5 literals come from TSTRIPPED
    stand-ins defined out of line after the virtual functions; inline in the
    class they were emitted after the class-name string.
  - The inherited inline AEnemySchedule destructor is emitted in this unit as
    `_._19AGoddardISDSchedule` (it stores AEnemySchedule's vtable and calls
    ~AAISchedule), like fn_7F0EB800.
  - The six own overrides are declared without `__asm__` labels and renamed
    in symbols.txt to their mangled names; only the calls into other units
    (`fn_7F1C17FC`, `fn_7F0E9BCC`, `fn_7F0C6F68`) keep address labels. The
    schedule manager at 0x18 is main's `TUnk7F1C2810` from
    `TUnk7F1C27E4.h`, not a second definition.

<!-- archive: L9997-L9997 -->
- `game/AGoddardISD.cpp` (was `game/Unk7F0E86AC.cpp`) has its real source but stays NonMatching: 13/34 functions are VERIFIED, 6 UNVERIFIED and 15 differ. The `m_pUnk0` float block has its own struct type (`TUnk80195B4C00`) with `TINT m_iUnk00` first, replacing the `Unk7F0E8744Word()` type-pun helper, and the const cast at the hit callback copies the vector instead.

<!-- archive: L9998-L9998 -->
- The class is a 0x500-byte enemy with 18 pooled animation/effect names, an embedded path-finding object at 0x430, four bone indices at 0x408-0x414, a shield model at 0x4F0 and a looping sound handle at 0x4F4. Slot 134 creates `AGoddardISDBehaviour`, slot 136 creates `AGoddardISDSchedule`.

<!-- archive: L9999-L9999 -->
- Slot 114 now follows main's `TFLOAT Unk7F080490(TINT)` in this unit, with the compiled name mapped from `fn_7F0EA15C` in `symbols.txt`. Slots 138 and 140 use main's `(AAnimationBreakpoint *, void *)` list; the frame is obtained with `static_cast<AAnimationBreakpointFrame *>(a_pEntry)`, as in AJackFenton. Slot 154 returns `TBOOL`: `fn_7F0BDF80` leaves r3 = 0/1 (`fn_7F0D0DB0` at 0x7F0D0E2C) and this unit's caller tests it.

<!-- archive: L10000-L10000 -->
- No unions remain; the tuning word uses a named typed accessor. `ANTWorldEntity::m_pMotor` has its real type; `lbl_80196F14/18` are `TPString8` externs; slot 138 calls `fn_7F312390`, slot 33 tests slot 42, and the dead locals/self-argument call are gone.

<!-- archive: L10001-L10001 -->
- The unit's data ranges are `.rodata` 0x800682A8-0x80068AF0 and `.bss` 0x80128D1C-0x80128E24.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L15979-L16000 -->
- **AGoddardISD (2026-12-06).** The static strings at 0x80128D1C.. are
  named after their literals (`s_strGoddardisd` .. `s_strGoddardImmShield`,
  in declaration order). With the labels named, several functions turned
  out to use the wrong strings:
  - Unk7F07C2F0 plays `goddard_pulse` (0x49), `goddard_claw` (0x4B, the
    only case that sets 0x400), `goddard_spawnout` (0x4D), `goddard_spawn`
    (0x4C), `death` (0x83) and `goddard_beam` (0x4A).
  - Unk7F07C86C and Unk7F080490 use `goddard_beam`.
  - Unk7F080534: `IsExactly` on the frame class, slot 24 for the state,
    `shoot_beam`/`shoot_move`/`shoot_end` in state 0x4A (the end case copies
    the motor's slot-24 vector into an unused local), and the 0x4B impact
    calls slot 173 `Unk7F0C00D4(facing, 1.7f, Unk7F312390(DegreesToRadians(140.0f)), bone, 1, VEC_ZERO)`
    with bone 0x34 or 0x46 and sets 0x400.
  - Unk7F07BB8C calls slot 25 `Unk7F084810(2, -1.0f)` through `this`
    (tested through a per-branch `ANTCharEntity *`), not the model's slot 43.
  - Unk7F082B5C: `switch (Unk7F084624())` with case 0x4A first; the pulse
    turns off when the level of detail (0xCC, declared after the switch) is 2.
  - Unk7F084690 calls slot 172 `Unk7F0BE268(0)` first and slot 146
    `Unk7F0C07D8()` last (not the model's slot 63); the explosion colour is
    (0.992, 0.557, 0.298, 1) and the int after it is 1. `GetSingleton()->`
    with the temporaries passed as arguments.
  - Unk7F0EA0B8 passes its argument on to the model's slot 18.

## Wrong float constants found by comparing each function's loaded values

<!-- archive: L21590-L21590 -->
  - game/AGoddardISD `Unk7F0E966C`: the probe distance is 5.0 (not 140.0), and the target moves up by it only when the probe returns a hit whose `m_iUnk3C` is 0. With a `TSTRIPPED` -1.0f stand-in before the vtables the pool matches word for word (+1584).

## FRAMEGAP sweep (padding locals removed)

<!-- archive: L21775-L21778 -->
- Not padding (their constructors or initialisers emit code, so they stay):
  ASSeqController's two strings, AAINetwork's vector and `avUnused`,
  ANamedAnimationSet, AEnemyTrigger's `TPString8`, AGoddardISD's `Unk24()`
  result, AAINetworkCreationState's `PickGround` out-parameter.

