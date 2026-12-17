# Unit notes: `game/ANTCharEntity.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L5910-L5911 -->
- `ANTCharEntity`'s slot 84 (fn_7F07DB8C) returns a tested value, not `void`;
  Unk03 branches on its result and the function itself returns a TINT.

<!-- archive: L5912-L5914 -->
- `class_units.py` reports `dtor=inline` for this class, but fn_7F175574 is
  before the static initialiser in the unit and is an out-of-line destructor;
  writing it inline in the header would put it after the initialiser.

<!-- archive: L8763-L8764 -->
- `ANTCharEntity`'s slot 94 (`fn_7F0803D4`) takes a `TINT`: both calls here
  pass 0 in r4.

<!-- archive: L8765-L8767 -->
- The 16 weapon names are one local `s_aPhaseShiftNames` table; a
  `TSTRIPPED` member returning `""` supplies the four zero bytes after
  `"bad_alloc"`.

<!-- archive: L9625-L9629 -->
- `ANTCharEntity::m_iUnk17C/m_iUnk180` are still main's TINT members: many
  other units store bone indices/tuning ints there, so changing their type
  would break those units. AJackFenton stores search-result pointers in them
  with the same checked cast used by main's other code.

<!-- archive: L9630-L9632 -->
- The constructor has no redundant member initialisers and the destructor has
  no second pair of `TRef` assignments.

## game/Unk7F21863C.cpp (0x7F21863C-0x7F21FFD0): GUI prompts and the particle manager (NonMatching)

<!-- archive: L12434-L12440 -->
- `game/ANTCharEntity.cpp` (was `game/Unk7F0768D4.cpp`, NonMatching, not linked from source): the character entity base class, 0x7F0768D4-0x7F0805A8. The source covers the class from `fn_7F078DE0` (constructor) on; the first 33 functions (0x7F0768D4-0x7F078DBC: a state-name switch, fixed arrays of TVector4 and of 0x30-byte records with pooled strings, `fn_7F077050`, `fn_7F078188`) are not written yet.
  - Verified with `tools/fncmp.py` (about 70 functions): the one-line slots (81, 82, 85, 91-92, 94-95, 97, 104-108, 111, 113-125, 127-128, 138-139, 143), `fn_7F079494`/`fn_7F0794EC`/`fn_7F079564` and slots 134/135/136/137 (component creation, written like ACalamitous's with `CreateObject`, `Unk10(this)`, `m_pUnk0C`, `InsertAfter(&m_oRoot)`, `m_oComponents.Unk7F074AB4`), slots 83, 84, 86-87, 88, 89, 93, 96, 98-102 (`Unk7F07E24C/E374/E49C/E5C4` find the AAISchedule with `FindComponent<AAISchedule>()`), 106, 122, 132, 142, `fn_7F07B314`/`fn_7F07B334` (the animation-event listener), `fn_7F07F624`, `fn_7F07F95C`, `fn_7F080240`, `fn_7F07B170`, `fn_7F07C818`.
  - Near misses (1-3 instructions or register allocation): the constructor (`m_iUnk84 |= 0x17` goes through an indexed `lwzx`/`stwx` with a zero register in the original; the pooled-name check is `TBOOL b = ms_pSingleton != TNULL; if (b == 1)`), the destructor (`~T2SList` inline, register allocation only), `fn_7F079990` (`>= 0x16` stays `bge` in the original), `fn_7F07BFF8`, `fn_7F07C86C`, `fn_7F07BB8C`, `fn_7F07CC04` (the original's local ground filter has a virtual destructor that resets its vptr; `TUnk8004FF50` has none declared), `fn_7F07E8F8`/`fn_7F07E9D4`, `fn_7F07F8D8`, `fn_7F07F7B4`/`fn_7F07F678`.
  - Not written: `fn_7F07A5C4`, `fn_7F07B1D0`, `fn_7F07B414`, `fn_7F07C1C8`, `fn_7F07C2F0`, `fn_7F07CCA0`, `fn_7F07CFD4`, `fn_7F07D84C`, `fn_7F07D8B4`, `fn_7F07DD00`, `fn_7F07EC88` (the weapon trail update), `fn_7F07F010`, `fn_7F07F1A4`, `fn_7F07FC00`, and the 33 early functions.
  - Idioms found here: a `switch` whose body is shared by two cases gets its tree rooted at the middle case, so the original's `cmpwi 0x16; beq; bgt exit; cmpwi 0x14; bne exit` is `case 0x14: case 0x16: ...; break; case 0x17: break;` (`Unk7F079A08`); `if (!(a >= b))` gives `cror un,eq,gt; bso` (`Unk7F07A364`); two copies of `m_vUnk250 * f` need two separate `{ TVector4 v = ...; }` blocks to reuse the same stack temporary (`Unk7F07CB10`, `Unk7F07A364`); slot 31 (`Unk7F084834`) and slot 128 (`Unk7F080504`) return a `TVector4` by value, so the receiver is in r4.
  - Fields now typed in `ANTCharEntity.h` (offsets from the code): 0x150/0x154/0x158/0x15C/0x160 floats, 0x168 float, 0x184 the HUD message box (`AHudElement *`), 0x210 the model-event `TGenericListener`, 0x228..0x240 floats (the scale animation: 0x238 start, 0x23C target, 0x240 current), 0x250 `TVector4` full-size scale, 0x260 scale timer, 0x270 `TVector4` offset, 0x280 state, 0x284 flag (slot 81), 0x290, 0x2A8/0x2AC floats, 0x2C8 float, 0x2D0 vector.
  - Shared-header changes: slot types in `ANTCharEntity.h` (82 `TINT`, 83 `TBOOL (TINT)`, 88 `TBOOL`, 90 `TBOOL (TObject *)`, 96 `(TFLOAT)`, 102 `(TINT, const TVector4 &)`, 108 `(TFLOAT)`, 121/123..128 return types, 132 `(TFLOAT)`, 135/137 return `void *`, 139 `(AAnimationBreakpoint *, void *)`, 143 `TINT`) and the matching overrides in `AEnemy.h`, `APlayerEntity.h`, `AGiantClam.h`, `ASandy.h`/`ASandy.cpp`, `ABob.h`, `ATimmy.h`, `AGhost.h`, `ASyndicateGruntW.h`, `AWeaponShrinkGunTargets.h`; `ASyndicateGruntW::Unk7F07A364` is now `Unk7F07A364__16ASyndicateGruntWf` in `symbols.txt` (it takes the delta time); `ANTWorldEntity::Unk7F082520` returns `TINT`; `TUnk7F02496C` got `m_pSkeleton` at 0x24; `TUnk80195D48` got `Unk7F1D9818`.

<!-- archive: L12441-L12441 -->
- `game/ANTCharEntity.cpp`, early part (0x7F0768D4-0x7F078DBC): verified `fn_7F0768D4` and `fn_7F077050` (a character-state id selects a word of the table at +4 / +0x10 of the tuning-data singleton; the generated switch gives each case its own `return`, because grouped cases get merged into a range test), `fn_7F076FD0` (state category switch; the block order follows the first appearance of each value, so the `return 2` cases come before the `return 3` ones), the range tests `fn_7F0776EC`, `fn_7F077700`, `fn_7F077714`, `fn_7F0777D0` (`a >= lo && a <= hi` gives the original's `subi; subfic; adde`), `fn_7F07768C`, `fn_7F077728`, `fn_7F077784`, and the array getters `fn_7F0787CC`, `fn_7F0787D4`, `fn_7F0788A4`, `fn_7F0788AC`, `fn_7F0788B4`, `fn_7F0788F4`. The three ground-search callback classes (vtables `lbl_80054338`/`80054388`/`800543D8`, derived from `TUnk8004FF50`, slot 1 takes a normal) and the functions using them (`fn_7F077F10`, `fn_7F07802C`, `fn_7F0777E4`, `fn_7F078188`, `fn_7F078954`..`fn_7F078D44`) are not written; `fn_7F0786C0` and `fn_7F0787DC` (the 0x30-byte record array Clear and Add) are near misses (the original addresses the element as `this + count * 0x30` with the 0x10 offset in the store).

<!-- archive: L12442-L12443 -->
- The constructor's `m_iUnk84 |= 0x17` indexed access: not solved (same idiom as APatrick/AGorilla/AVlad, see their notes).

## game/Unk7F1C27E4.cpp (0x7F1C27E4-0x7F1C7E78): schedule records, token tables, player manager, fade state (NonMatching)

<!-- archive: L12453-L12454 -->
- `game/ANTCharEntity.cpp`, third pass: written but not matching: slot 7 `Unk7` (`fn_7F07D84C`; the original returns the base call's r3 and 0/1, the slot is declared `void`; 3 instructions over), `fn_7F07D8B4` (the experience/pending-points step: the `>0` branch adds the old pending value to 0x180 after clearing 0x294, the other branches use `(TINT)Unk7F0804D0()` as the step; 100 vs 98 instructions) and `fn_7F07F010` (allocates or frees the per-swing trail state: a 0x30-byte state block, a list root and 0x14 nodes of 0x30 bytes holding the entity position and the scheduler's total time at +0x20; 91 vs 101 instructions). Still not written: `fn_7F07B414`, and the three ground-search callback classes (to be declared locally with their own slot-1 signature).

<!-- archive: L12455-L12462 -->
- `game/ANTCharEntity.cpp`, fourth pass (the collision helpers before the class, 0x7F077F10-0x7F078D44): verified `TUnkRecordArray::Unk7F077F10` (adds a hit unless the array is full or holds it), the array's `Clear`, `GetCount`, `GetCapacity` and `Add`, `fn_7F07802C` (pushes a move out along a normal by the collision pushback console variables; the normal is passed by value, the callers copy it), `ANTCharEntity::Unk7F078B88` (a centre raised by the box's half height) and the three collision callbacks `TUnk800543D8`, `TUnk80054388`, `TUnk80054338` (vtables named after their addresses; slots 1, 5 and 6 and the destructors). Findings:
  - `TUnkRecord` is `{ m_pHit; m_vNormal; m_strGroup; }` with the normal 16-byte aligned (`__attribute__((aligned(16)))` on the member): the original's Clear and Add copy only those three fields (a compiler-generated `operator=`), which explicit padding members would add to. The ground probe result of AGndMotorComponent's slot 14 (the distance at 0x24) is a separate `TUnkGroundHit`. `TUnkVectorArray`'s vectors are aligned the same way, so it sits at 0x10 in `TUnk80054338`. Stack slots don't move: GCC doesn't align locals past 8 bytes.
  - `fn_7F077F10` builds its record with a brace initialiser, `TUnkRecord oRecord = { a_pHit, a_rcNormal, a_rcGroup };`: GCC clears the whole object with a `memset` call (with `crclr`, as a library call) and then stores the fields, so the string's copy sees a null pointer. Writing `TUnkRecord oRecord; memset(...)` stores the string's null before the `memset`.
  - `memset` here is `extern "C" ... , ...)` (the variadic declaration gives the `crclr cr1eq`); it was declared as a C++ function and linked to `memset__FPviUi`.
  - The unit is two translation units: `lbl_800543D8` (now `_vt.12TUnk800543D8`, 0x50 bytes) was followed by "bad_alloc" at 0x80054428 (now `lbl_80054428`), the start of another unit's `.rodata`. So 0x7F0768D4-0x7F078DBC (the state tables and the collision code, ending with the callbacks' out-of-line functions) is its own source file, and ANTCharEntity's starts at `GetClass` (0x7F078DBC). Split it before linking this unit.
  - `fn_7F0777E4` (the move against the world, 1836 bytes) is written: a box cast along the move with `TUnk80054388` collecting hits; on a hit, a second cast lowered by the radius (raised on slopes by `(1 - up) / (1 - lbl_801981D0) * lbl_801984E0`) and, when it misses, a downward probe from the end with `TUnk800543D8` that settles the move on the ground (vertical pushback); otherwise the slide `fn_7F078188`. Same frame and code, 244 of 459 instructions differ (registers: the original keeps fLength in f30 and the slope in f31, and one zero in r27 for the null filter, the flags and the string destructor). The casts go through `TUnk801958E8::GetSingleton()`: an inline call in the object expression is evaluated with the other call arguments, before them, so the singleton is loaded into a saved register before `Unk7F084640()` as in the original; `ms_pSingleton->` loads it last (AGndMotorComponent fn_7F0B7290 went from 479 to 405 differing instructions with the same change).
  - `fn_7F078188` (the slide, 1336 bytes) is written: up to four casts along what is left of the move; each hit pushes the move out along the hit's normal (or along every wall normal the callback collected that faces the move; straight up when all of them are floors) with `fn_7F07802C`, and gives up when the move turns back against the original (`collision_oscillate_dot`); a last cast decides the result. Same frame and code (the original even spills `&oFilter` to the same two slots, 0x140 and 0x144), 311 of 334 instructions differ: the original hoists the normals' base (0x48, from `TUnkVectorArray::operator[]` through a local pointer, as in the record array) out of the outer loop and recomputes `&vMoveDir`; ours keeps `&vMoveDir` in a register, which shifts every register by one. The loop's early exit is `if (fLength <= 0.0f) return` (branches to the shared return), the last test `if (!(fLength > 0.0f))` (`bgt` over the inline return).
  - The callbacks have no constructor of their own: the users declare them and set `m_pHits`. A constructor taking the array, though inlined at both uses, is also emitted out of line by ProDG (`__12TUnk80054338P15TUnkRecordArray` and the other two), and the original has no such copies; the code of the users is the same either way.

<!-- archive: L12463-L12463 -->
- `game/ANTCharEntity.cpp`, fifth pass: verified `fn_7F07B1D0` (turns the motor towards the entity at 0x16C unless the motor already moves away from it; the difference is `m_pUnk16C->GetTranslation() - GetTranslation()`, with the getters: on the members, ProDG keeps the pointers in other registers; the motor's velocity is a second local whose slot is the subtraction's temporary's) and `fn_7F07C1C8` (the animation of moves 20/22/23, two sets chosen by the motor's slot 11; `if (!(x < c))` puts the "not below" set first as in the original). `fn_7F07C2F0` (slot 133, plays a state's animation) is written, 8 of 330 instructions differ: in state 22 the original keeps `&m_oUnk18` in r30 and the found ref in r31 (ours the other way round; tried a local `pAnim`/`pAnims`, a named string, an `AAnimatableObject` inline, the inline's body written out). Its state 13 is a `switch` on 0x280 (5-6, 8-9) whose 5-6 body is merged with state 12/0x81's: case 12 must come before case 13 in the source, so that the copy kept is case 13's. `lbl_80126BA4`/`lbl_80126BB0` are `TPString8Static`s (0xC bytes, so `lis/addi` and not `r13`): declared as `TPString8` they were addressed through r13.

<!-- archive: L12464-L12475 -->
- `game/ANTCharEntity.cpp`, sixth pass: verified slot 5 `Unk5` (fn_7F07CCA0, the scripted-sequence instructions: 0 places the character, 2 walks it to a position through its `AActorComponent` found with `FindComponent<AActorComponent>()`, 1 turns it through the component at 0xB0), slot 103 `Unk7F07F1A4` (a jump of a type, the state at 0x280 when 0: the offset's direction scaled by the tuning speed ratio, then the motor faces the other way), slot 112 `Unk7F07FC00` (hands the character to another entity and stops its schedule, behaviour, navigator and motor, or gives it back) and `fn_7F07DBD4` (returns the state). Signature fixes from the callers' registers: slot 103 takes the jump type (AEnemySchedule passes the enemy's 0x280, the state code passes 0; APopper's override follows), slot 112 takes `(TINT, TObject *)` (fn_7F07B414 passes 1 and an entity or 0 and TNULL; AEnemy's and AGhost's overrides pass r5 on untouched, so they take it too and were renamed), `AActorComponent::Unk12` takes two floats (its code reads f1 and f2, the only caller passes two), `fn_7F07DBD4` returns `TINT`. The two trails at 0x298/0x2A0 are now typed arrays `m_apUnk298[2]` (`TUnkTrailState *`) and `m_apUnk2A0[2]` (`T2SList<TUnkTrailNode> *`); `m_iUnk29C` was the second state pointer (AProjectileVlad and APropPlayerTeleport test it). With them, the destructor went from 19 to 11 differing instructions and fn_7F07F010 from 94 to 57.
  - Written, not matching: `fn_7F07EC88` (samples a trail: the oldest node takes the position and time and goes to the front, the state's 0x10 becomes the weighted mean of the steps between the samples, 0x20 its flattened copy when long enough), 11 of 226 instructions differ: the original reloads the list pointer for the end iterator but not for `itPrev` (tried every order of the iterator, end, `VEC_ZERO` and weight statements, `Begin()` twice, `&m_oRoot`); slot 98 `fn_7F07DD00` (the jumps 1-3 towards a target, the others through slot 102), 13 of 339 differ: in state 3 the original copies the jump vector into the facing one with stack offsets, ours through the vector's register.
  - Slot 131 (fn_7F079990 and the overrides of ABob, ADanny, AJimmy and ATimmy) now takes the delta time: slot 11 passes it in f1 and the overrides pass f1 on untouched (renamed to `...f`).
  - Slot 11 `fn_7F079B10` (the update) is written, 10 of 525 instructions differ (the load order of the respawn copy). What it took: the move probe and the motor read through `m_oComponents.GetMoveProbe()`/`GetMotor()` (the original keeps `&m_oComponents` in a saved register, computed before the trail loop), the camera-ring code through `GetTranslation()`, and the slot-29 centre and the respawn position passed through by-value setters (`SetCentre`, `SetRespawn`, static inlines in the unit: the original builds the call's result in a stack parameter and loads the collision object after the call).
  - Slot 6 `Unk6` (fn_7F07CFD4) matches: ACrocker's slot 6 with ANTWorldEntityAnimated's attachment and particle reset first, the ground motor started with the actor, and on the way back the navigator's `Unk7F1BCC7C(1)` read through `m_oComponents.GetNavigator()` (the getter is what puts `&m_oComponents` in a register before the restore loop).
  - `fn_7F07E8F8` (the distance from the camera: the camera position and `GetTranslation()` each copied into a local, then their difference) and `fn_7F07E9D4` (`return GetTranslation() - camera;`) now match. They are members (the caller passes the entity in r3, r4 for the returned vector): `game/TUnk7F07E9D4.h` declared them as free functions taking a player index and is gone; ACamera's overlay helper casts its 0x24 to `ANTCharEntity *` for them, and APlayerEntity's redeclaration of `fn_7F07E8F8` is gone.
  - `fn_7F07A5C4` (gives the character to the player or to the AI: stops or starts the schedule, behaviour, navigator and input components found with `FindComponent`) matches: `m_fUnk160 = 0.0f` ends each branch of the `if`/`else` (cross-jumping merges the copies into a block of its own, which keeps the float store ahead of `m_iUnk284`). `fn_7F0803E8` matches with `m_fUnk240 != m_fUnk23C` (the operands in the original's order).
  - Slot 33 `Unk7F084650` (fn_7F07B414, the hit handler, the last unwritten function of the unit) matches. 0x8B hands the character to the sender and 0x8C gives it back; a character not under AI (slot 81) passes the hit to its behaviour's slot 35 (`APlayerBehaviour::Unk7F1B88AC`, the same flinch/knockback logic); the rest flinch, take slot 98's knockback and lose health (slot 122, or `APlayerEntity::Unk7F0A0190` for players). What it took: the sender entity is `a_pUnk - 0x18` with no null check (the original tests the result with `subic.`), so it is a pointer-arithmetic helper, not a `static_cast`; the knockback passes `&(GetTranslation() - *a_pOut)` inline like AEnemy's `fn_7F0BDD88` (a named local moves the vector before the `Unk7F077050` call); `IsA(&APlayerEntity::ms_oClass)` through `TObject::IsA` (the class address is loaded into a saved register before the `GetClass` call; `GetClass()->IsA(...)` loads it after); the `switch` on `Unk7F077784` has an empty `case 0` (it gives the extra `ble`). `APlayerEntity::HasUnk2F4()` is new (the original tests 0x2F4 as a 0/1 value).
  - Seventh pass: `fn_7F07CC04` matches with `TUnk8004FF50Deleter` (the original stores its vtable again after the search: the inline destructor; the class's inline bodies moved from `Unk7F069938.cpp` into its header so this unit can inline them, Unk7F069938 still matches) and the extent read through a local pointer (`TVector4 *pExtent = &m_vUnk250;` keeps the address in a register for the `.y` load and the argument). `fn_7F07DA60` matches with `return vDir;`/`return TVector4::VEC_ZERO;` and `pOwner->GetTranslation() - GetTranslation()`. `fn_7F07F8D8` calls the base's inline slot 61 (`ANTWorldEntity::Unk7F084724(a_rOut)`). `fn_7F07F7B4` matches with `if (!(flags & 8)) bFlag = 0; else bFlag = 1;` inside the TRef's scope. `fn_7F07BE88` has 0 differences: a `static const TFLOAT` (a non-const one makes ProDG build the table in a stack temporary and copy it) and a plain four-float struct table (no constructor loop) behind guards, selected by a `switch` with case 0x84 first; it stays UNVERIFIED until the statics (`lbl_80197388`, `lbl_8019738C`, `lbl_80197390`, `lbl_80126B44`) get the compiler's `NAME.N` names, which only makes sense once the unit is split and its includes settle (the numbers count declarations). Still off: `fn_7F079990` (2: the original's `cmpwi 0x16; bge` only comes from a `switch` with a `case 0x18 ... 0x7FFFFFFF:` range, not used), `fn_7F07C2F0` (8: the two registers of the inlined `FindAnimationRef` are swapped; a return-early form of the inline gets 2 but changes a shared header).
  - Eighth pass: `fn_7F07FAF0` matches with a by-value static inline setter (`SetModelScale(oModel, Unk7F080504())`; a member setter on AModelInstance matches too, but a new inline in that widely included header would renumber other units' function statics). `fn_7F07F678` reads the model pointer into a local before the if/else. `fn_7F07D8B4` reads 0x294 again after each call (no locals). `fn_7F07C86C` puts `TMath::Max` into a float local and computes the bool from `Unk7F024BC8() != TNULL`. Down to register allocation or one swap: `fn_7F07F010` (20: the two saved registers of the array base and the index swapped; the second test reads the pointer into a local), `fn_7F07AF30` (slot 25, 43: the switch tree matches once `case 1` has its own copy of the body and the base's inline slot 25 does the stores; `this` and the state are in swapped registers), `fn_7F07BFF8` (2: `f1` and `r5` set in the other order before the call; the vectors are in their own `{ }` so the `TRef` reuses their slot), `fn_7F07DD00` (13: the copy before `Negate3` reads the source through a register).
  - Ninth pass: slot 140 `fn_7F07BB8C` matches (each matching name gets its own copy of the animation restart, which cross-jumping merges, and the names compare through `TPString8::operator==`). The static initialiser matches once the unit defines the two `TPString8Static`s it constructs after the class (`s_strANTCharEntityRestart` "restart", `s_strANTCharEntityKnockDown` "knockDown", were `lbl_80126BA4`/`lbl_80126BB0`).

## Slots 49 and 84 given their real arguments (header change across the prop units)

<!-- archive: L12650-L12650 -->
- Slot 49 (`ANTWorldEntity::Unk7F0846A4`, base `fn_7F0846A4`) is `TBOOL Unk7F0846A4(ANTWorldEntity *a_pOther)`: `APropPickupable::Unk7F08469C` (slot 48) calls it with `li r4,0` (`TNULL`) and `fn_7F09BDF0` with `mr r4,r29` (the player). No override reads r4. The mangled names of the four overrides in `symbols.txt` now end in `P14ANTWorldEntity` (`APropBall`, `APropBomb`, `APropBreakable`, `APropPickupable`). `AAIBehaviour.cpp` never called slot 49: its two "slot 49" calls were really slot 45 (`Unk7F084688`, `fn_7F1B8028`) and `ANTCharEntity` slot 85 (`Unk7F0803B8`, `fn_7F1B91EC`, entity first, then the owner); both now call those (the functions still differ for other reasons).

## Collision units split (swarm co)

<!-- archive: L12754-L12754 -->
- **`Unk7F069724.cpp` (team filter `TUnk7F069724Filter`, vtable `lbl_8004FEF0`, linked)**: the base class's trivial slots (`fn_7F0698E0`..`fn_7F069900`) are emitted in this unit as inline members of the *filter* (declared with the same asm labels); defining them as `TUnk7F1808E0Base::Unk1` makes the base's own 0x48-byte vtable appear, which the game doesn't have. The leftovers of a removed inline member (`""`, the `[ERROR]` text, `-1.0f`) are three non-inline `TSTRIPPED` static members defined at the end of the file: constants of an *inline* member land after the vtable, those of an ordinary function in function order, before it. `Unk5` needs `ANTCharEntity &rChar = static_cast<ANTCharEntity &>(rObject);` as a named reference (the original adjusts the pointer first, then loads the vtable pointer at 0x14 of it; the unnamed cast folds to `-4(r31)`), and a single `if (a && (p = ..., IsA) && team == m_pTeam) return TTRUE; return TFALSE;`.

## MemClear argument order (solved)

<!-- archive: L15490-L15497 -->
- Several originals load the size (`li r4`) before the address (`addi r3`)
  for `TUtil::MemClear`. Solved by declaring `MemClear` as returning `void *`
  (`return memset(...)`, same code in TUtil): the constructors of AFXMesh,
  ASkinMesh, APropGoddard, ANTCharEntity (0x7F078DE0), TUnk7F03800C,
  TUnk80195D1C and TUnk7F2029D8 now match, and no function of the 16 units
  that call it got worse. TUnk7F1D517C and Unk7F0C4D80 still differ for other
  reasons.

## `.sdata2` float declarations are const (repo-wide)

<!-- archive: L15505-L15509 -->
- Every `extern`/`static TFLOAT lbl_801...` for a `.sdata2` constant is now
  `const TFLOAT` (20 files). Only ANTCharEntity `fn_7F078DE0` changed (9 ->
  4 instructions off; the rest is the open MemClear argument order). No
  function got worse.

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

## game/ANTCharEntity split (Unk7F0768D4, Unk7F0777E4, ANTCharEntity)

<!-- archive: L20896-L20899 -->
- Three original files (three `"bad_alloc"` blocks): the AI state tests
  (0x7F0768D4, no constants; linked), TUnkRecordArray/TUnkVectorArray and the
  record finders (0x7F0777E4, block 0x800542B0), and ANTCharEntity (0x7F078DBC,
  block 0x80054428). Split with `tools/splitunit.py`.

<!-- archive: L20900-L20902 -->
- Both data blocks start with `TRenderName.h` and `TTextureFactory.h`'s strings
  (included right after `<new>`), and each ends its function constants with an
  unread -1.0f (stand-ins).

<!-- archive: L20903-L20910 -->
- ANTCharEntity: the trail table is `extern const` (lbl_8005449C: the original
  writes it where it is defined); the 36 small virtuals after the static
  initialiser are `inline`; `GetUnk2B4`/`GetUnk174` are `TSTRIPPED` and inline
  after the class; `GetUnk17C`/`GetUnk180` are defined in ABarHudElement.cpp,
  their only reader (their int-to-float doubles are not in the original);
  Unk7F07EB78 pools 1.7f first. fn_7F07BFF8 stores 0.0f (was 1.0f), now 2
  instructions off (argument set-up order).

## T2Array trails

- `m_apUnk298` (the trail states) is a `T2Array<TUnkTrailState *, 2>`:
  read through its `operator[]`, the index takes `r9` and `fn_7F07F010`
  verifies. `m_apUnk2A0` as a `T2Array` makes the destructor verify too
  (its index in `r11`), but `fn_7F07EC88` goes from 11 to 195 differing
  (64 with a `T2SList` pointer local), so it stays a plain array for now.
