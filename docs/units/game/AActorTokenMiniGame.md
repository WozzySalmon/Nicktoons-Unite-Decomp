# Unit notes: `game/AActorTokenMiniGame.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L2416-L2427 -->
- `AActorTokenMiniGame` derives from `AWorldPropAnimated`, its TClass parent
  (the stub's `&AWorldPropAnimated::ms_oClass`). `tools/vtdiff.py lbl_800914F8`
  against that class's `lbl_8007A1A8` shows only eight differing slots
  (including the destructor) and thirteen new ones, 84-96; the shared class's
  0x170 bytes already include `ANTWorldEntityAnimated` and `TUnk7F13ED24` at
  0x150, so no other base or pad is needed. The declarations come from
  `tools/vtdecl.py`; slot 96 has a `TINT` return type from AActorSam's inline
  override. Naming slot 34's override `Unk7F0828CC` after the shared header
  also overrides `TUnk7F13ED24`'s slot 2; with that declaration ProDG emits
  the secondary vtable's `-0x150` adjustment itself, so the earlier two-byte
  difference at 0x80090CA0 disappeared (a flat placeholder base made GCC emit
  zero there, and `ngcld` overwrote dtk's fixup).

<!-- archive: L2428-L2433 -->
- The primary vtable has 97 pairs; declaring a 97th named virtual slot adds an
  extra pair (0x318 bytes instead of 0x310). The linker emits the last zero pair
  itself, so only the 96 slots numbered 1..96 in the shared headers are
  declared. `TRenderName.h` (not `TSkeleton.h`) gives the `[ERROR]` string at
  0x80090C50, four bytes later than TSkeleton's; that shifts the three vtables
  to their retail offsets.

<!-- archive: L2434-L2438 -->
- ProDG cannot call a destructor declared with an `__asm__` name
  (`~T() __asm__("fn_...")` gives "no matching function for call to `__dt(int&)`"),
  so `fn_7F1A157C` was renamed with `tools/rename.py` to
  `_._19AActorTokenMiniGame`. `link_unit.py` refuses that rename because the
  function lies outside this unit's ranges.

<!-- archive: L3946-L3950 -->
- ABoxGhost is a 0x4D0-byte AActorTokenMiniGame. Its constructor looks up the
  model's "c__spine" bone; slot 61 reads that bone's matrix, or slot 29 when the
  index is -1. Bit 4 of 0xB8 registers the actor with the object in lbl_80195D88
  via `Unk7F1F85B4`/`Unk7F1F8718`, passing `Unk7F084640()->y * 1.75f`. Slot 69
  returns -0.7f and slot 96 returns 0x1e.

<!-- archive: L3951-L3955 -->
- Slot 61 (`Unk7F084724`) takes `this` in r3 and writes four words through
  r4: main declares it `void Unk7F084724(TVector4 &a_rOut)` now (it was
  argument-less, and this unit had split the override into a wrapper and a
  member). ANTWorldEntity's slot 28 returns `TVector4 *` (fn_7F084640 returns
  `this + 0x70`); that change is needed for slot 11 to verify.

<!-- archive: L3956-L3966 -->
- The original's release ends with a dead `if (pNull) pNull->IncRefCount()` after
  storing null, with the null pointer in a callee-saved register (also in
  AWeaponGhostPhaseable's destructor and AAnimationBreakpointSound::Execute).
  `TRef`'s destructor (`*this = TNULL`) now writes that test. The constructor
  still differs: the compiled one saves r27 as well (`stmw r27` against the
  original's `stmw r28`), which shifts its registers.
  Tried before that change: TRef by copy, default-plus-assignment, explicit
  null assignment with an inner scope, manual refcount code in several
  declaration orders, a temporary TString8, and helpers passing the null
  pointer as an argument. GCC either folded the dead increment or emitted a
  second dead Destroy.

<!-- archive: L3967-L3968 -->
- Slot 11 and slot 61 are declared in ABoxGhost's header without address labels;
  tools/rename.py renamed their symbols.

<!-- archive: L7340-L7385 -->
- `game/AActorTokenMiniGame.cpp` (was `game/Unk7F1A1360.cpp`) has its real
  source but stays NonMatching: 25/35 functions are VERIFIED, 2 are
  UNVERIFIED only for the `_GLOBAL_.I`/`.D` targets, and 8 differ from the
  original's instruction stream. The class is the 0x4C0-byte base of the
  mini-game actors: it reads five text properties and five message indexes,
  resolves up to 33 named entities, runs the token mini-game state machine
  (slots 91-95), follows a player and shows the end-of-level messages. Its two
  pooled animation names ("idle_lp", "talk") are TPString8Statics in the unit.

  Things worth keeping for the next pass:

  - The constructor default-constructs 33 TString8 slots; GCC's implicit array
    constructor emits a 32-iteration loop for an array of 33 (`li r29,0x20`),
    and the destructor's implicit array destruction emits the matching 33
    destructions. The compiler-created destructor's register allocation
    (`addic. r29` vs `addic. r0` plus a copy) is still one instruction off.
  - The original's callers pass arguments through slots 87/88/91-95 (r4=component,
    r5=0x8D, r6=vector; r5=0; r4/r5/r6=0/-1/0). Main's shared headers declare
    these slots with no arguments, so this unit uses main's signatures to keep
    every vtable aligned; the callers' extra register setup is consequently
    missing and `Unk7F084650`/`Unk7F08467C` no longer match. A future fix needs
    an agreed signature change in the shared headers, not a local one.
  - Slot 31 uses main's `AMotorComponent *a_pMotor` declaration (all callers in
    Unk7F0B6614.s pass the component in r6). The owner is read through the
    real `m_pUnk0C` member of `ANTEntityComponent`. Only the register
    allocation of the difference and NormaliseXZ calls is still off.
  - `Unk7F084654` writes `TNULL` directly and uses `TString8::Length()`; the
    register allocation of the two zero stores is still two instructions off.
    There is no artificial null-pointer local or offset-based string read.
  - `m_pUnk4A4` is an `ATriggerCounter *`; `ATriggerCounter.h` is only a
    placeholder class deriving from ANTWorldEntity so the pointer can be
    stored, without redefining ATriggerCounter's layout.
  - In `Unk7F1A20F8`, the asm at 0x7F1A2138-0x7F1A2144 loads the vtable of the
    object at r4, calls GetClass and tests `IsA(APlayerEntity::ms_oClass)`
    before subtracting 0x18 from that pointer. That is why the `TObject *`
    parameter is static_cast to `ANTWorldEntity *` (docs/prodg_notes.md).
  - `TUnk7F1CE928`'s address-named function is its constructor, so the call is
    written as placement new into `TUnk7F1C9FA4::m_pUnk5C`. The standard
    placement `operator new` from <new> adds a null check the original does
    not emit.
  - AGameState's slot at vtable offset 0x68 is `HideMessage`; calling it here
    matches the original instruction for instruction.
  - The symbol renames in `symbols.txt` are kept even for functions that do not
    verify: AActorGoddard, AActorJorgen, AActorPatrick, AActorSam, AActorSandy and
    other derived units reference these mangled names, so restoring `fn_` names
    breaks the final link (the OK check fails).

## AJellyFishHarvester (2026-12-07)

<!-- archive: L18856-L18858 -->
- AActorTokenMiniGame slot 35 `Unk7F084654` verified: the 33-name loop is
  `for (i = 0; i < 0x21; i++)` (counting down from 0x21 swaps the order of
  the `li` for the count and the TNULL).

