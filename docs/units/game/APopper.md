# Unit notes: `game/APopper.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10673-L10679 -->
- `game/APopper.cpp` (was `game/Unk7F1031F8.cpp`) is linked NonMatching: 18/32
  functions VERIFIED, 2 `_GLOBAL_` constructors UNVERIFIED and 12 functions
  still differ. Main's shared declarations were adopted: slots 114/115/133/138
  keep main's signatures, so `Unk7F080534` is an empty no-arg override here
  (the old body triggered a silent ProDG 3.7 codegen truncation of the whole
  object); slot 141 uses `ANTCharEntity::Unk7F07C86CBase()` to keep both the
  shared `TFLOAT` declaration and fn_7F104CDC matching.

<!-- archive: L10680-L10682 -->
- The gun-bone lookup uses `TRef<AModelInstance>` locals copied from
  `AAnimatableObject::GetModelRef()`; the destructor releases the model. No
  hand-written reference counting remains.

<!-- archive: L10683-L10685 -->
- The static initialiser builds a `TPString8Static` ("SoundImpact") at
  0x8012965C before the `TClass`; `.rodata` runs from `bad_alloc` at 0x8006E618
  to the next one at 0x8006ED30.

<!-- archive: L10686-L10689 -->
- Members added in main's gaps: `m_pUnkB0`, `m_pUnkBCList`, `m_pUnkC0List`, `AEnemy`'s 0x3A0-0x3B8
  fields, and `TUnk80195B70Inner`'s 0x14-0x1C floats. The motor calls use real
  `AMotorComponent` slots and `GetComponentBlock()`; effect searches are
  members of the `TPString8`/`TUnk7F0247A4` objects passed in r3.

<!-- archive: L10690-L10691 -->
- `Unk7F07C86CBase` and `Unk7F0BDF20` are declarations with the original's
  address names; all other external calls use their producing class's members.

<!-- archive: L10692-L10693 -->
- The constructor passes `2.5f` to fn_7F1E5D34: `fncmp.original_bytes(0x8006E67C,4)`
  is `40200000`, so the earlier -0.5f was the wrong constant.

<!-- archive: L10694-L10699 -->
- Both unions are gone. `ANTWorldEntity` keeps main's `void *m_pUnk94`; the
  constructor clears bit 2 of the *inherited* `m_iUnk84` at APopper+0x94
  (ANTWorldEntity+0x84). `TUnk80195B70Inner` keeps main's `TFLOAT m_fUnk0`,
  proved by APopperBehaviour's `lfs f1,0(r11)`; the constructor converts it
  to the int it copies into m_iUnk17C/m_iUnk180 (that conversion is a further
  difference in an already-differing function).

<!-- archive: L10700-L10702 -->
- The owner block is reached with main's own AGhostRat pattern; `m_pUnk3B4` is
  created with `new TUnk7F1E5D34(this, 2.5f)` and `FindComponent<APopperSchedule>()`
  is used without a cast.

<!-- archive: L10703-L10706 -->
- Slot 133 follows main's `void(TINT)` declaration. `Unk7F080534` and
  `Unk7F07C2F0` now have full bodies written from the asm (155/348 and
  241/279 instructions); they remain NonMatching because of register
  scheduling and the missing breakpoint argument.

## Near-miss pass findings (2026-12-05, second round)

<!-- archive: L14124-L14126 -->
- game/APopper.cpp: the motor calls go through `this`, not an
  `ANTWorldEntity *` local; `Unk7F080490` still differs by one register
  base in its first branch.

<!-- archive: L14127-L14133 -->
- Not matched, tried: PPropertyWriter `Put(char, int)` (the original tests
  the count before the loop with a jump, like an unsigned counter, but
  compares signed); APickup2 `Unk7F142384` and TInputGCDeviceController
  `Initialise` (store order: no statement order matches); TUnk801956A0
  `Unk7F027F20`/`Unk7F027F50`; AAINetwork `GetClosestNode` (the loop index
  starts from the register holding 0).

## APopper: shield switch matches (21/32)

<!-- archive: L16206-L16206 -->
- `Unk7F0BCCC0` verifies: after the base call the schedule gets slot 12 (`Unk7F1C1548(1)`, vtable 0x60), not slot 11. Turning the shield off does not call the schedule's slot again: it looks the schedule up a second time into its own local, clears `m_iUnk1C` and calls `m_pUnk18->Unk7F1C2854()` (reusing the first local gives other registers).

<!-- archive: L16207-L16208 -->
- `Unk7F080490` stays 1 off: the original reads the vtable for `Unk7F084810(2, -1.0f)` as `0x24(this)` while adding the adjusted pointer; an `ANTWorldEntity`/`ANTCharEntity` local gives `0x14(adjusted)`, and other forms are 14-15 off.

## APopper: breakpoint handler matches

<!-- archive: L16289-L16290 -->
- `Unk7F07BB8C` verifies with `GetUnk2B4()` for the state tests: the original computes the ANTCharEntity part's address (`this + 0x10`) for the read and keeps it for the slot-25 call, which only the inline getter gives (a plain member read is folded into `this + 0x2C4`).

## APopper (partial)

<!-- archive: L16357-L16357 -->
- `Unk7F084690` (slot 46) verifies. The effects singleton is read into a local before the position call. The effect call takes its two `TString8` names and colour as temporaries (the strings are destroyed straight after the call). Its eighth argument is 1 (the old code passed 0). The collision flags at 0x24 are cleared through the `pChar` (`ANTCharEntity *`) local.

<!-- archive: L16358-L16358 -->
- The constructor is now 11 instructions off, all register choice. The motor call is slot 13 with 0.6 (the old code called `Unk27` with an `AIMoveGoal_t`). `TUnk7F1E5D34` gets -0.5 (the old code passed 2.5). The 0x158/0x15C/0x17C fields are written through the `ANTCharEntity` base, and the colour vector is a temporary. Open: the original computes `this + 0x10` into a volatile register for the field stores and copies it to `r29` for the last two calls.

<!-- archive: L16359-L16360 -->
- `Unk7F080490` (slot 114) dropped the `pOwner` local. The original loads the vtable from `this` but adjusts with a `this + 0x10` computed before the first motor call in both branches; 15 differ.

## AJellyFishHarvester (2026-12-07)

<!-- archive: L18914-L18919 -->
- APopper: slot 114 `Unk7F080490` verified: each branch declares its own
  `ANTCharEntity *pChar = this` and calls the motor's slot as
  `pChar->m_oComponents.GetMotor()->Unk7F0BB174(...)`, which sets up
  `this + 0x10` before the first motor call in both branches; the
  `Unk7F084810` call is on `this` (loads the vtable through 0x24(this)).
  One `pChar` before the `if` hoists the `addi` above the test (40 differ).

<!-- archive: L19060-L19071 -->
- APopper slot 11 `Unk7F082B5C` verified, rewritten from the original:
  with 0x2B4 == 1 and the motor's slot 45 set, it turns towards the
  motor's goal (states 0x6B / 0x6A beyond +-0.5), else stops turning and
  enters state 1 while the motor's speed (slot 11) is above 0, or state 2
  from state 1 (the draft had those two the other way round). The shield
  follows the gun centre at 0.85 of slot 28's height on y (the draft added
  it to w); when the shield is down it is raised again (slot 81), and when
  the popper is busy a raised shield is lowered (slot 82). Codegen: the
  second condition reads 0x2B4 with `GetUnk2B4()` and the model through an
  `ANTWorldEntityAnimated *` in the block (a `pChar` there gives other
  registers). `Unk7F103634` (gun bones) rewritten: 6 of 123 off, the
  original keeps a second copy of `this + 0x10` for the gun-centre lookup.

<!-- archive: L19072-L19079 -->
- APopper `Unk7F103D30` (gun aim) verified, rewritten from the original:
  it uses the trooper-style behaviour calls (slot 21 for a target, slot 26
  for its position) and the popper's own `m_pAnimD0` (the draft read an
  animatable object from the listener at 0xD4). Codegen: the four vectors
  are declared first (the subtraction is an assignment through a
  temporary), `GetTranslation() + pChar->Unk7F084050()` in one expression,
  `m_oComponents.GetBehaviour()` for both behaviour calls, and the side
  test is `!(vCross.y > 0.0f)` (a plain `bgt`).

<!-- archive: L19080-L19091 -->
- APopper slot 137 `Unk7F07C2F0` verified, rewritten from the original as
  one switch. Six of the cases read the animation object through `this +
  0x10` (each case computes it), which a file-static inline
  `PlayAnimationOnce(ANTWorldEntityAnimated *, name)` called with `this`
  reproduces; the others use `m_pAnimD0` directly. State 0x69 (turn) takes
  the behaviour's target (slots 21/26, the draft used the motor's goal),
  picks the right turn when the target is not to the left and that
  animation is not already playing, else the left turn, then calls slot
  151 (`Unk7F0BFDC4`; the draft called slot 167). The draft read the
  listener at 0xD4 as an animation object; the original always uses
  `m_pAnimD0`. The gun animation's speed is set to 0 in state 0x68 and 1
  otherwise, through `TUnk7F0247A4::FindAnimationRef`.

<!-- archive: L19092-L19101 -->
- APopper slot 138 `Unk7F080534` rewritten from the original (350 vs 348,
  register choice): the 0x68 volley compares the frame's name pointer with
  `lbl_80197228` / `lbl_80197224` (the draft compared the frame pointer
  itself), sets w to 1 on the 0x67 shot, asks the behaviour for its target
  position (slot 26, unused) for each gun, and doubles the speed as
  `x + x`. With no target the shot drops by distance 8. Left: the original
  copies `this + 0x10` to r24 after the state call, tests the target in
  each branch (`mr.` twice), and allocates the loop's model reference after
  the start vector.

