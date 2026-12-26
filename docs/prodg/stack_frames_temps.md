# ProDG notes: Stack frames, frame gaps, temporaries, and struct copies

Split verbatim from [`docs/archive/prodg_notes.md`](../archive/prodg_notes.md). See [`INDEX.md`](INDEX.md) for the full topic/rule map.

## Naming discipline and C library (`newlib`)

<!-- archive: L987-L987 -->
- **Iterators passed by value:** the original's `T2DynamicVector<T>` `Erase`/`Insert` take the iterator by value (the caller passes a stack copy). Write `Iterator itCopy(it); vec.Erase(itCopy);`. A discarded `Erase` result shares the stack temporary with the loop condition's `End()`.

<!-- archive: L990-L990 -->
- **Temporaries of nested vector operators:** `vPos = a + b * f;` (one expression, `operator+` and `operator*` inline) gives a return-slot temporary for the assignment (lowest address), one for the `operator*` result, and the inlined bodies' own locals above them, each copied once. A named `TVector4 vDelta = b * f;` followed by `vPos = a + vDelta;` adds a copy.

<!-- archive: L1004-L1005 -->
- **Stack slot order:** aggregates get their frame slot when they are declared (first declared, lowest address); an address-taken scalar such as `TFLOAT fLength` passed by reference gets its slot at the end of the function, above everything else. A `TMatrix44 m = TMatrix44::IDENTITY; ... m.m_f41 = start` is how the translation row of such a matrix overlaps a separate-looking vector copy in the asm. The same holds for a by-value call result: `TVector4 vTry = Owner()->Get() + vDir * f;` gives `vTry` its slot before the call's temporary, while a named `TVector4 vCentre = Owner()->Get();` on the line before puts `vCentre` first. When the asm keeps several copies of one vector in separate slots (`0x28 -> 0x8 -> 0x18`), declaring the copies (`TVector4 vTest; TVector4 vPos;`) at the top of the function and assigning them later reproduces it; initialising each at its use lets GCC reuse dead inline temporaries' slots (AGndMotorComponent fn_7F0B6D54).
  - **An 8-byte plain struct or two-pointer array is not an "aggregate" here:** it fits a register pair, so like an address-taken scalar it gets its slot where its address is first taken as a whole (`h(ev)`, `&ev`; `ev[0] = p` doesn't count), and such objects are laid out in that order, lowest first, whatever the declaration order. A 12-byte struct, or an 8-byte one with a user-declared copy constructor or destructor, gets its slot at the declaration, below all of them. So when a two-word event sits below `TINT iX, iY` whose addresses go to a call before the event is filled, the event type has a user copy constructor (TGUIScreen's `TGUIRolloverEvent`). An empty default constructor or a two-argument one alone doesn't change the slot.
  - **The store that fills an address-taken scalar stays where it is declared:** `TFLOAT fDistance = a_fDistance;` (passed by reference to a call) stores its slot at the declaration, so when the original stores it before an inline constructor's loop (`ACollisionHitList oHits;` clearing 256 entries) and the build after it, declare the scalar before the object (AProjectileShadow `UpdateAt`, 36 to 20 differing).

<!-- archive: L1011-L1011 -->
- **Padding that the copies skip is alignment:** if the original's compiler-generated `operator=` copies only some words of a struct (gaps at 0x4-0xF before a vector), the gap is alignment, not a padding member (a `TUINT8 m_aUnk[0xC]` member is copied too). `TVector4 m_v __attribute__((aligned(16)));` reproduces it; ProDG doesn't align stack locals past 8, so frames don't change.

## Idioms found in the Unk7F21863C pieces

<!-- archive: L1094-L1094 -->
- Two floats copied from one object to another are `dst->Set(src->x, src->y)`; a plain struct copy of an 8-byte class becomes two `lwz`/`stw`.
- **Floats copied into a local one load and one store at a time** (`lfs f0,0x1c(r30)`; `stfs f0,8(r1)`; `lfs f13,0x20(r30)`; `stfs f13,0xc(r1)` ..., where this build loads each pair first) come from `TVector2`'s array constructor, `TVector2 v0(&pSection->m_fUnk1C)` (OpenJPOG's `TVector2(const TFLOAT[2])`): the stores go through the inline's `this` and the loads through its pointer parameter, so each load waits for the previous store. In AInGameCharacterScreen `fn_7F1CE928` (15 to 0) the material was also read into a local before the four pairs. The same rewrite made ASSeqState and Unk7F21A4EC worse, so check the order first.

## Findings from AGhost

<!-- archive: L1142-L1142 -->
- **Temporaries in an `if` condition live until the end of the `if` statement.** When the original reuses the stack slots of a call's temporary arguments for later locals, the call was its own statement: `ACollisionObject *pHit = pCollision->CollideRaySolidFast(GHOST_CHAR->GetCentre(), ...); if (pHit == TNULL)` (AGhost `MeleeSwing`, AGhostPirate `MeleeSwing`, APickup2 `UpdateFall`). The reverse: when a call's temporary in a branch gets a new slot instead of the condition temporary's, the call is in that `if`'s `else`. If the original reaches that one copy of the call from two tests (a null pointer and a failed facing test), the source repeats the null test in a second `if` (`if (p) { v = ...; } if (p && Dot(v, Get()) > 0) {...} else Call(Get());`); jump threading merges the null paths (APlayerEntity `fn_7F0A07C4`).

## Findings from AEnemyBehaviour

<!-- archive: L1342-L1349 -->
- **Stack slots of locals follow declaration order, and a local declared
  after a statement reuses that statement's freed temporary slot** (same
  type). Where a local is declared decides the frame layout: in slot 51,
  `TVector4 vDir = a - b;` right after `*a_pOut = F();` reuses `F`'s return
  slot, and `vTry`, `vPoint` and `vHit` declared together after `vDir` give
  the original's 0x100 frame. `x = a + b` into an existing variable takes
  two copies (temporary, then a copy for `operator=`); `T x = a + b` takes
  one.

## Findings from ACrocker, APlankton, APropDoor and the prop units

<!-- archive: L1430-L1432 -->
- **Locals declared per `case`** share one stack slot; one declared outside
  the `switch` keeps its own. An explicit empty `case N: break;` reshapes the
  binary search tree of the switch.

<!-- archive: L1460-L1466 -->
- **A TRef returned by value and used as a call temporary**
  (`x.GetNamedAnimationSet()`, `m_pAnimD0->GetModelRef()->F()`) is built in
  the call's return slot: no register holds its address, and each later
  TRef in the same stack slot computes its own (`addi r28,r1,8;
  mr r25,r28`). A named local TRef makes one hoisted address register
  that every later TRef in that slot reuses. For a raw pointer, a small
  inline that returns `TRef<T>(p)` gives the same return-slot form.

<!-- archive: L1467-L1469 -->
- **Call temporaries vs a block:** `if (m_p->F(&s, GetModelRef()->G(), v)
  == 1)` loads `m_p` before the TRef temporary is built; a block with a
  named TRef loads it after.

## Findings from the shield, weapon and GUI units

<!-- archive: L1556-L1560 -->
- **Stack slots of block-scoped aggregates are shared.** Three
  `T2GUITransform` scales and a `PPropertyValue` temporary all live at
  `0x8(r1)` in Unk7F219740's constructor: each transform is in its own
  `{ }` block. A float whose address is taken (`GetDimensions(fW, fH)`) gets
  its slot after the aggregates, in declaration order.
- **An aggregate declared in each loop's block, not once at the top, moves
  the next call temporary to a new slot.** ANTWorldEntityAnimated
  `fn_7F086264`: with one `TMatrix44 mBone` at the top of the function the
  second loop's `GetModelRef()` TRef temporary reuses the first loop's slot
  (0x48, frame 0x98); with a `TMatrix44 mBone` declared in each loop's `if`
  block the second TRef gets a new slot (0x50) and the block's later locals
  move 8 bytes up (frame 0xA0), as in the original. (Exact reason in
  `function.c`'s temp-slot levels not traced.)
- **Two calls that each fill a stack object: give each its own `{ }`
  block, not one object rebuilt with placement `new`.**
  AWeaponCleftBoyWonder `fn_7F18E808` runs two ground probes, each with a
  hits buffer and a distance float. One function-level buffer rebuilt with
  `new (&oHits) T` for the second probe gave a frame 0x10 smaller, with
  the second block's temporaries shifted down. With each probe's locals
  (`fDistance`, `oHits`) declared in its own block it matched: the second
  buffer reuses the first one's slot, and the original's empty slot
  before the reference temporary appears. The same fix matched
  AColourMarkers `fn_7F1DF8B0` and AEntityShadow `fn_7F1D8D90` (the second
  probe in an `if (!bPlaced)` block), whose frames were also 0x10 short.

## Findings from the hidden-file splits (AFriendEntity, AAnimationBreakpoint, AFadeTransitionState)

<!-- archive: L1771-L1778 -->
- **A 1-byte stack temporary passed as `this` (`stb r27,0x20(r1)` with
  `r27 = 0`, then `addi r3,r1,0x20`)** is a value-initialised empty functor,
  `SortResults()(a, b)`: OpenToshi's `T2SortedVector::FindInsertionPoint`.
  Each call gets its own byte (0x20, 0x21). `Push` initialises
  `bNotUnique = TFALSE` before `FindInsertionPoint` stores `TFALSE` again,
  which explains two stores of 0 to the same slot. Scalars whose address is
  taken (`const T &` value, `TBOOL &` flag) get their slots after the
  aggregate temporaries.

## Findings from the near-miss pass (TViewport, GetHitVertices, sound banks)

<!-- archive: L1840-L1840 -->
- **A dtk gap before a unit's small-data range can vanish as padding:** 4 unreferenced bytes at 0x8019564C before game/AGameStateController.cpp's `.sdata` weren't linked until the split line had `align:4`, and every later `r13` offset moved by 4. If `bindiff` shows many 1-byte differences in `r13` offsets, check for a gap right before a newly assigned range. The same happens when the previous unit is `Matching` and its range is longer than its compiled object (a symbol sized 8 for a 4-byte singleton, no label on the last 4 bytes): shrink that range to the compiled size, fix the symbol's size, and put `align:4` on the next unit's line, so dtk makes a gap object for the 4 bytes (game/AWaterSplashManager before game/AProjectileShadow).

<!-- archive: L1849-L1849 -->
- **A pointer argument to a temporary, `f(g(), &(a - b))`:** GCC 2.95 accepts the address of a temporary, and the call then evaluates in argument order: the virtual function's vtable entry, `g()`, and only then the vector (built in one slot and copied into another). A named local, `TVector4 v = a - b; f(g(), &v);`, builds the vector before the vtable load and the `g()` call. (ANTCharEntity slot 33 `fn_7F07B414`, AEnemy `fn_7F0BDD88`.)

<!-- archive: L1854-L1854 -->
- **A frame smaller than the build's, with two objects at one offset:** the original ended the first object's scope with `{ }` before the second was declared, so ProDG gave both the same slot (ANTCharEntity `fn_7F07BFF8`: the vectors, then the `TRef`).

<!-- archive: L1926-L1933 -->
- **A temporary made in an `if` condition keeps its stack slot through the
  body's first statement:** `if (!p || !(Dot(Get(), v) >= k)) { v = F();
  TVector4 a = G(); ... }` puts `F()`'s temporary in a fresh slot (the
  condition's temporary is freed only after that statement), and `a` then
  reuses `F()`'s. Written as a separate `if (p) { TVector4 f = Get(); if
  (...) return v; }`, the facing's slot is free again and the body's
  vectors move down a slot. Stack slot reuse in a function is a strong hint
  about where temporaries and block-scoped variables were.
- **The same with a temporary that nothing writes (tested, ProDG 3.7):**
  a `TVector4()` made with the empty default constructor in an `if`
  condition (in a test, a default argument `const TVector4 & = TVector4()`
  of an inline wrapper around the ray cast) takes a free 16-byte slot and
  no instruction touches it; it stays busy through the body's first
  statement, so a vector declared there gets a fresh slot and the next
  local reuses the busy one. That is the layout of AWalkerGrabBeam
  `fn_7F1DBA54` and ABeamEffect `Update` (`vHit` after the hits
  buffer at 0x1438, the subtraction's slot 0x20 skipped, then reused by
  the next local). The wrapper form itself changes those functions'
  register allocation (152 differ), so that is not their source: both match
  with other code (`config/GNOE78/attempts.tsv`).
- **Locating a FRAMEGAP's busy slot: `tools/condtemp.py SRC "DEF(" NAME`.**
  It adds such an unwritten temporary to each `if` condition of the
  function in turn (busy until that `if` statement ends) and sweeps them.
  Many parked FRAMEGAP functions match or nearly match with it at one
  `if`, which shows where the original's 16 untouched bytes were busy:
  APropTramp `Tick`, AAIPathFinder `GetClosestReachableNode` and
  APlayerBehaviour `StartReturnSearch` (0 differ), AAISteer
  `AddMoveConstraints` (0, either loop `if`), AFleabotBoss `GetWantedFacing`
  and Unk7F064A8C `fn_7F065F5C` (1), ASkyDome `fn_7F0587AC` (4: the
  slot keeps `Multiply`'s freed inline frame from being reused),
  AGndMotorComponent `PushOutOfEntity` (5). It is a padding trick: never
  commit it; use it to know where to look for the real source.

## Findings from AAISteer::AttemptSteer (stack slots of vector temporaries)

<!-- archive: L1958-L1962 -->
- **An inline operator returning a class by value costs one copy when it
  initialises a variable and two when it is assigned:** `TVector4 v = a - b;`
  copies the operator's local into `v`; `m = a - b;` copies it into a
  return temporary and then into `m`. Count the copies in the disassembly to
  tell the two apart. In the assigned form the return temporary takes its
  slot before the operator's local, so both sit above every named local and
  above a block-scoped TRef declared earlier (`mOut = mLocal * mBone;` in
  AWeaponQuarterBackGear::UpdateHelmet: named matrices at 0x8-0x88, TRef at
  0xC8, temporary 0xD0, the operator's local 0x110).

<!-- archive: L1963-L1969 -->
- **Variables of a nested block get their stack slots when the block is
  entered, before its first statement runs.** A `TVector4 vCross` declared
  after `TVector4 vToBlocker = a - b;` in the same `if` block takes a slot
  before the operator's local does. When the original's `CrossProduct`
  output shares the operator's slot, `vCross` was in an inner scope (an inner
  `{ }` block gives it). Variables of the function's own body are allocated
  where they are declared (AAISteer::AddNPCConstraint).

<!-- archive: L1970-L1974 -->
- **One expression versus a named intermediate moves the slots:**
  `g = p + Dir() * d;` allocates `operator+`'s return temporary first (the
  lowest free slot), then `operator*`'s; with `TVector4 vMove = Dir() * d;`
  `vMove` takes the lowest free slot instead. A frame 16 bytes smaller than
  the original's, with the temporaries in other slots, is the sign.

<!-- archive: L1975-L1978 -->
- **The left operand of an overloaded operator is loaded before the right
  operand's calls only through an inline call:** `pEntity->GetTranslation() +
  f()` loads `pEntity` into a saved register before `f()`; `pEntity->m_vTranslation
  + f()` loads it after.

<!-- archive: L1979-L1983 -->
- **Assignment copies padding, copy construction does not:** a struct whose
  0x2C bytes of members are aligned to 16 (`__attribute__((aligned(16)))`)
  is assigned with a block move of 0x30 bytes but copy-constructed member by
  member (0x2C bytes). A trailing `TUINT8 m_aUnk2C[4]` member instead makes
  the copy constructor copy those four bytes in a byte loop (AIMoveGoal_t).

<!-- archive: L1984-L1994 -->
- **`addi rB,rP,off; li rN,0; lbzx/stbx rB,rN` is a bit-set indexed by a
  bit number:** `a[b / 8] |= TUINT8(1 << (b % 8))` with `a` an array (an
  array member, or an array reference parameter of an inline function) keeps
  the zero index in a register; the same through a pointer
  (`(&m_uiFlags)[b / 8]`) folds to `lbz off(rP)`. Two such sets in a row
  (bits 0 and 3) become one `ori 9`. A free inline function taking
  `TUINT8 (&a)[1]` puts the base in the first register like a member
  function's `this` would. A clearing loop written in place through a
  pointer is strength-reduced (`stb; subic.; subi; bge`); the same loop in an
  inline function, or over the array, uses `stbx` (AAIWaypoint flags,
  AAISteer::AttemptSteer).

<!-- archive: L1995-L2006 -->
- **A `crclr` before a call means the callee returns a class by value; a
  constructor call never has one.** A small out-of-line body that looks
  like an iterator constructor (`lwz r0,0(r4); mr r9,r3; stw r0,0(r9)`) is
  just as likely a `Begin() const` copy (hidden return pointer in r3,
  `this` in r4). If its calls have `crclr`, it is the by-value function
  (Nicktoons Unite!: two `T2DList<AAIWaypoint>::Iterator` "constructors"
  were `Begin()` and another by-value member).
  The reverse also holds: a by-value return of a class with a user-declared
  copy constructor (non-POD) goes through an invisible reference and its
  calls have no `crclr`. A function that writes an 8-byte iterator through
  r3 and returns r3, called without `crclr`, returns a non-POD by value
  (game/AFollowPositions's `fn_7F0A8644`).

<!-- archive: L2007-L2012 -->
- **The order of the saved argument copies gives the order of mixed
  parameters:** the prologue copies parameters to saved registers in
  declaration order across both register files, so `fmr f31,f1` before
  `mr r28,r6` means the float parameter comes before the pointer in r6
  (Nicktoons Unite!'s `BuildPathLocal(AAINode *, void *, TFLOAT, const
  TVector4 *)`, de Blob's has the same order).

<!-- archive: L2013-L2018 -->
- **A bit-test helper's result negated into a variable:** with `return (x &
  m) != 0;`, `TBOOL b = !Test(...)` combines into `mfcr`/`rlwinm`. Written
  as `if ((x & m) == 0) return TFALSE; return TTRUE;`, it keeps the
  original's `li rN,1; andi.; bne; li rN,0` and an `xori rN,rN,1` for the
  `!`. `if (x & m) return TTRUE; return TFALSE;` gives `li rN,0; beq;
  li rN,1` instead.

<!-- archive: L2019-L2020 -->
- **`!(flags & 1)` on a `TUINT8` member as an `if` test can give `xori`;
  `(flags & 1) == 0` gives the plain `andi.; bne`.**

<!-- archive: L2021-L2024 -->
- **An empty `case N: break;` changes a switch's compare tree.** Cases
  {0, 1, 2} plus a `default` that does nothing gave `cmpwi 0; blt; cmpwi 1;
  ble; cmpwi 2; bne`. Adding `case 3: break;` gave the original's `cmpwi 2;
  beq; bgt; cmpwi 0; blt` (Nicktoons Unite! AAINavigator tick).

<!-- archive: L2025-L2028 -->
- **One `if` with `||` puts an early `return` inline:** `if (a || b)
  return TFALSE; ...; return TTRUE;` keeps `li r3,0; b end` right after
  the tests. Two separate `if`s (or `&&` around the body) move the false
  return to the end of the function.

<!-- archive: L2029-L2031 -->
- **The same holds the other way round:** `if (p != TNULL) { ...; return
  TTRUE; } return TFALSE;` puts the false return straight after the test.
  `if (p == TNULL) return TFALSE;` moves it to the end.

<!-- archive: L2032-L2035 -->
- `obj->Set(TVector4(0, 0, 0, pSingleton->m_pData->m_fScale));` (a temporary
  argument) loads the singleton into r9 and the member pointer into r11; a
  named `TVector4 vScale(...)` local passed by name swaps them
  (`Unk7F1D9410`, three functions).

<!-- archive: L2036-L2037 -->
- `p->SetAlpha(m_iOn != 0 ? 1.0f : 0.0f);` loads `p` before testing `m_iOn`;
  a float local set before the call tests first.

<!-- archive: L2038-L2041 -->
- `L""` and `""` are separate `.rodata` constants (narrow strings are merged,
  the 4-byte wide one is not): a zero word between two strings, after an
  earlier `""`, is usually an `L""` from a header parsed between them
  (`Unk7F00F128`: `TRenderName.h`, `AGUIMenu.h`, `TTextureFactory.h`).

<!-- archive: L2042-L2046 -->
- Vtable `$$` on a constructor can mean wrongly named functions in
  `symbols.txt`, not wrong code: `tools/vtcheck.py` now compares tables that
  still have `lbl_` names in the original. A derived class with nothing to
  destroy has a destructor that stores only the base vtable, so two
  destructors look alike; each vtable's slot 1 says which is which.

<!-- archive: L2047-L2051 -->
- **A constant object with a constructor is built at run time.**
  `static const TVector4 s_v(1, 0.1f, 2.5f, 9);` goes to `.bss` with a
  constructor call in the static initialiser. A 16-byte `.rodata` constant
  copied as one block (`lwz` words 0, 3, 1, 2) is a plain
  `static const TFLOAT s_af[4]` read as `*(const TVector4 *)s_af`.

<!-- archive: L2052-L2057 -->
- **Case ranges kept apart in the compare tree are separate cases.**
  `cmpwi 9; blt; cmpwi 0xb; ble A; cmpwi 0xe; bgt end` (then `A`) is
  `case 9..0xB:` and `case 0xC..0xE:` with the same code, merged afterwards
  by cross-jumping; one combined range gives a different tree pivot. A case
  body placed right after its own test (`cmpwi 0x1d; bne next; ...; b shared`)
  is a case with its own copy of the shared code (AEnemySchedule).

<!-- archive: L2058-L2064 -->
- **A by-value return's hidden slot is allocated when the call is expanded,
  before the arguments.** A callee written as `static Node **F(Node **a_pOut,
  ...)` with a declared `Node *pOut` gives the caller a different stack slot
  order from the original's `Iterator F(...)` (an Iterator with a user copy
  constructor), even when every other instruction matches. If only a call's
  out-pointer and argument slots are shuffled, declare the callee as
  returning the class (ANTEntityManager's id map: Begin, End, Insert).

<!-- archive: L2065-L2070 -->
- **`it != Iterator(list.End())` keeps `End()` inside the loop.** Comparing
  against a temporary Iterator (with a constructor and destructor) recomputes
  `addi r0, rThis, 8` on every pass; `it != list.End()` against the raw node
  pointer lets loop optimisation hoist it into a saved register
  (ANTEntityManager `Update`).

## A small struct with a destructor gets 8-byte stack slots

<!-- archive: L2088-L2094 -->
- A one-word iterator struct (`struct It { Entry *m_pNode; };`) is an
  integer-mode value: its locals and call-result temporaries get 4-byte
  slots next to each other. Give it a destructor (`~It() {}`, even an
  empty one) and every local or temporary of it takes an 8-byte-aligned
  slot. When the original's frame has such a value at 0x8 and the next
  temporary at 0x10 (and a call's result at 0x18), the type had a
  destructor.

<!-- archive: L2095-L2098 -->
- The destructor also changes a function that returns the struct:
  `It oRef; oRef.m_pNode = x; return oRef;` then builds a local and copies
  it (7 instructions instead of 4). Construct it in the return statement
  instead (`return It(x);` with an `It(Entry *)` constructor).

<!-- archive: L2099-L2100 -->
- Nicktoons Unite `ADeathZone::RemovePlayers` (the death-zone list iterator).

## An int constant converted to float at run time

<!-- archive: L2166-L2174 -->
- **Unexplained zeroed stack words or a gap in the frame can be unused locals.**
  An unused local with an inline constructor keeps its stack slot and its
  constructor's stores (two `TDList<T>::Iterator`s: `stw r0,0x8(r1)` and
  `0xc(r1)` with nothing reading them); an unused `TVector4` (empty
  constructor) leaves only 16 bytes of frame. Look at sibling functions of
  the same unit: Nicktoons Unite!'s regions reader has a 32-byte gap
  exactly where the cameras reader keeps its target and eye. Locals whose
  constructor emits code (as the iterators above) are real and stay; ones
  that emit nothing are not written here (see "Frame gaps" below).

<!-- archive: L2175-L2186 -->
- **Frame gaps (`FRAMEGAP`):** when the original's frame has a slot no
  instruction touches and only an unused local reproduces it, the project
  writes that local with a `// DEADLOCAL:` comment, but only when the whole
  function verifies with it (CLAUDE.md, "Unused locals only as marked
  `DEADLOCAL`s"; since 2026-12-22, 23 functions). Otherwise the spot gets a
  `// FRAMEGAP:` comment saying the slot's size and offset, and the function
  is logged `parked`. Find them with `rg FRAMEGAP src/`; the aim is to find
  what real code left the slot (a temporary, an inline's local, a block
  scope, a local reference: `TString8 &rString = oString;` read once left
  an 8-byte slot and one more saved register in ALoadingScreenState).
  The older padding locals were removed the same way (12 files; APlayerBehaviour
  and AGiantClam stopped linking) and came back as DEADLOCALs: a second
  opinion (the Neon review) judged most of them likely dead locals in the
  original source.
  One real source that leaves such a slot (tested, ProDG 3.7): a local of
  an inline function in a branch that a constant argument makes dead.
  `inline const V *Get(int a) { if (a) { V v; v = g; use(&v); } return &g; }`
  called as `use(s->Get(0))` gives a 24-byte frame with 16 bytes nobody
  touches, the same as an unused `V v;` in the caller. Integration copies
  the whole body, so the local gets its slot before jump optimisation
  removes the dead branch. A local written but never read is not this:
  its stores stay. So a gap can mean the original called an inline helper
  with a constant flag; finding that helper is the way to un-park it.
  Where such a slot ends up (tested, ProDG 3.7): the inline's frame is
  allocated inside the inline's own binding level and freed when the call
  ends, so a local declared after the call takes the start of it
  (`V a; F(a, 0); V b;` with a 64-byte dead local in `F`: `b` right after
  `a`, 48 untouched bytes after `b`). A gap that sits *before* a later
  local (AWeaponRemedy::Update: 64 bytes, then `vVelocity`) was still
  in use when that local was declared: an object of an enclosing block,
  or the later local is itself a local of the same inline. An ignored
  by-value return of an inline is not a gap either: its slot is freed at
  the end of the statement and the copy into it stays.
  A block under a constant-false test (`if (0) { V v; ... }`, or a
  `static const` flag) leaves its locals' slots the same way. Its string
  literals are still emitted to `.rodata`, so a compiled-out debug print
  leaves an unreferenced string: the whole binary has about 20 (one
  `"[ERROR] %s is to long..."` from a header inline, a run of TPString8
  names at 0x800645A0), none in a unit with a FRAMEGAP, so the gaps are
  not dead debug prints.

<!-- archive: L2203-L2207 -->
- **Locals in `{ }` blocks share stack slots; locals declared one after
  another at function scope don't.** When the original's frame grows with
  each repeated section (each section's locals sitting where the previous
  section's argument copies were), declare the locals at function scope with
  different names instead of wrapping each section in a block.

## Findings from APhaseSoldier and ACamera's HUD elements

<!-- archive: L2464-L2466 -->
- **Locals and freed temporary slots:** a temporary's stack slot is free at
  the end of its statement, and the next declared local takes it; declaring a
  local before a statement that makes temporaries moves it to the lower slot.

## Findings from ACrockerBehaviour, AAIDefaultSchedules and APlayerSchedule

<!-- archive: L2574-L2575 -->
- **Two identical "else" paths keep the condition's compare:** see
  AEnemyBehaviour's slot 42 (matches by now).

<!-- archive: L2576-L2580 -->
- **Temporaries versus address-taken locals in the frame:** a local whose
  address is taken gets its stack slot late (after all temporaries), while a
  temporary made by binding a converted pointer to a `T *const &` parameter
  gets its slot when the expression is expanded. If the original has the slot
  early, pass the value through a reference-taking inline helper.


## Struct copies that tell how a struct got there (AJoinManager's command queue)

- **A dead 16-byte stack copy after every struct assignment is an `operator=` that returns the struct by value.** When each copy stores the source words to the destination and then the same registers to a stack temporary nobody reads, the struct has `ADeviceCommand operator=(const ADeviceCommand &a) { ...; return *this; }` (AJoinManager's queue, `AControllerMessageScreen::RejoinDevice`). A by-value *parameter* gives the other order (copy to the stack first, then reload it). A unit that copies the same struct with no temporary copy-constructs it instead: AInGameMainMenuState's constructor puts `m_oCommand(a_oCommand)` in its initialiser list (the other members there too keep the store order).
- **How a stack copy is addressed shows where it came from.** A by-value argument copy stores its first word at a fixed offset and the rest through a pointer register (`addi r30,r1,8; stw r10,8(r1); stw r11,4(r30)`). A function's by-value return value (`x.GetCommand()`, `return *this;`) stores all words at fixed offsets. So a compare whose left copy uses fixed offsets and right copy a pointer is `a.GetCommand() == b` with `TBOOL operator==(ADeviceCommand) const`.
- **A temporary bound to `this` or a reference keeps its slot to the end of the block**, so a later temporary (an `Iterator(it)` copy for `Erase`) takes the other freed slot. Use that to choose between a free `operator==(T, T)` and a member one. An inline accessor called on a by-value copy does the same (`x.GetSecond().GetIdString()` keeps the copy's slot to the end of the block), while reading the member directly (`x.GetSecond().m_strId.m_pBuffer`) frees it at the end of the statement (ASSeqController `RemoveUnusedActors`, whose original uses both forms).

## Frames larger than the original's (slots that should have been reused)

- **Ours bigger by 16 with every later local 16 bytes higher:** a slot used
  early (a `TString8` named in each of four `if (!m_aModels[i]) { ...
  TString8 oName(...); m = mgr->Load(oName); }` blocks) stays reserved in
  ours; the original reuses it for the first local of the next block. Moving
  the repeated block into a small inline helper (`LoadModel(m_aModels[i],
  "name")`) frees it: Unk7F1E3E68 `fn_7F1E3FBC` frame 264 to 248 and 148 to
  120 differing. A temporary in the call (`Load(TString8(...))`) does not.
- **A block around a test's locals:** a ray-sphere test's centre vector and
  near/far floats in their own `{ }` let later temporaries (an iterator, a
  call's by-value return) reuse the slots (ACollisionModel `fn_7F0650D0`,
  frame 208 to the original's 200). `tools`: compare `stwu r1,-N` of ours and
  the original to find these.
- **Ten inlined sorted inserts, frame 32 bytes too big:** `Push(Entry(n,
  info))` ten times keeps extra iterator/temporary slots; the original wraps
  each insert in a small inline helper with a named entry and the
  `bNotUnique` flag (`AddEntry(table, n, info) { TBOOL b = TFALSE; Entry
  e(n, info); table.Insert(table.FindInsertionPoint(e, b), e); }`), as
  PPropertyReader::AddDefinitionBlock does (ASubquestItemManager `fn_7F1C305C`, 8 KB,
  frame 232 to 200).
- **Copy order of a struct holding a struct:** when the original copies an
  element as `lwz w0; stw w0; lwz w1; lwz w2; stw w1; stw w2` (the nested
  struct's words loaded only after the first member is stored), the element
  has a member-wise user `operator=` (`m_iNumber = o.m_iNumber; m_oInfo =
  o.m_oInfo;`). The implicit one lets the scheduler load all three words
  first (same function).
- **A float read as an int (`*(TINT *)&fValue`, `(TUINT &)fValue`) depends on
  the compiler version.** ProDG 3.9.3 (the game's, `docs/compiler.md`) gives
  each float read this way its own 4-byte stack slot, in the order of the code,
  between the slots of by-reference parameters: `stfs f0,0x18(r1)` where the
  float is made, `lwz r0,0x18(r1)` where it is read. ProDG 3.5 to 3.8.1 turn the
  read into `(subreg:SI (reg:SF))`, so all of them share one slot at the end of
  the frame, or the value is loaded with `lwz` straight away. An original with
  separate slots means 3.9.3, not a `volatile` or a union in the source
  (`AParticleManager::GetBlendMode`, once `fn_7F21EAB0`, AGUITextureFactory `LoadPNM`).

- **Spill slots of hoisted addresses come out in another order: count the
  insns at GCSE time.** GCSE's PRE hoists repeated addresses (`addi rX,r1,N`
  of stack objects) to the function's start and makes a pseudo for each,
  walking its hash table bucket by bucket. The table has `(real insns at
  GCSE / 2) | 1` buckets (notes and labels don't count), and `r31 + N`
  hashes linearly in N, so the bucket order of the offsets depends on the
  insn count. Pseudos left without a hard register get stack slots in
  pseudo order, so the spill slots' order follows. When the original
  spills the same values to slots in another order, it had a few more or
  fewer insns at GCSE time that later passes removed.
  `tools/gcseorder.py SRC FUNC [CANDIDATES...]` prints the bucket count
  and the pseudo order for each file. TGUIFrameComponent's
  CalculateDimensions had `&aSizes[4].m_iWidth` spilled first (69 buckets);
  `Cache &rCache = *a_pCache;` adds the insns for 71 buckets, which puts
  it after the four `TMath::Max` temporaries as in the original (10 off,
  matched and linked).
- **A loop's end in a slot after the temporaries (spilled) instead of at
  its declaration: read it through the getter in the loop test.** A local
  end iterator (`TDList<T>::Iterator itEnd = rList.IteratorEnd();`) is a
  stack object, so its slot comes where it is declared (0x18, before the
  loop body's temporaries). Written as `p != a_pWidget->GetList().End()`
  in the test, the loop pass hoists the end address into a new pseudo;
  when it gets no register, reload gives it a slot after every local
  (0x28 in the original). A `TDList<T> &rList` reference local for
  `Begin()` changed the allocation too; calling the getter for both
  matched (TGUIWidget `serialise_stateslaves_callback`, 12 to 0).
- **An 8-byte struct copy with a float field written into it** (`T e =
  it.Value(); e.m_fDistance = d;`) stays in a register pair, and only the
  float goes through a 4-byte stack temporary (`stfs f1,0x50(r1)`, never
  reloaded), when the struct is still used after the calls that follow
  (`e.m_pEntity->F()`). When every later use goes through a pointer copied
  out of it (`p = e.m_pEntity; p->F()`), the struct dies at the compare and
  is given an 8-byte slot instead (`stw r10,80(r1); stw r11,84(r1)`, then
  `stfs f1,84(r1)`), which moves every register after it (ATargetMarkers
  `fn_7F0887D8`, 416 to 37 differing).
- **A stack address used once after a loop sits in a saved register from
  the function's start (`addi r21,r1,0x58` at the top, `mr r4,r21` at the
  call) where the original computes it at the call:** GCSE's PRE treats
  `(plus r31 N)` in the block after a loop as anticipated at the entry
  and hoists it there ("PRE/HOIST: end of bb 0" in the `-dG` dump). The
  copy it inserts has no `REG_EQUAL` note, so local-alloc's set-once,
  used-once rule (`REG_EQUIV`, then the use takes `r31+N` again) never
  applies and global alloc keeps it in a register. The
  original hoists some of these addresses but not others in the same
  function when they go through an inline: AWeaponFoamGloves
  `MirrorMatrix` binds the position row as `const TVector4 &`, `UpdateGloves`
  moves the matrix through an inline `Translate(x, y, z)`.
- **Two saved registers of GCSE-hoisted addresses swapped (same code
  otherwise): the same bucket order decides it.** Equal-priority pseudos
  are allocated in pseudo order, so the PRE order also decides registers,
  not only spill slots. The hash is unsigned and wraps, so you can't tell
  from one table size where an offset lands in another: try candidates
  with `tools/gcseorder.py` and fncmp. The number of hash entries matters
  too (TMath::SweptAABBVsTriangle: 279 buckets put `&aEdgeDirs[2]` before
  `[1]`; 281 buckets with 185 entries didn't fix it, 281 with 187 did).
  The permuter finds such insn-count changes fast (`iAxis = 2; iAxis =
  b * iAxis;`); turn its hint into a natural split of one statement
  (`TFLOAT fDistance = a_rfDistance; fDistance += 0.01f;`).
- **An object whose slot comes after variables declared later in the
  source is a local of an inline function.** Block variables get their
  slots when the block starts, in declaration order; an inline's locals
  get theirs when the call is expanded, after them. AInGameHud's icon
  lookups have `itEnd` at 0x8, `it` at 0x10 and the key item at 0x18 (read
  through `addi r4,r1,0x18`), then `Find`'s returned iterator at 0x20: a
  named key declared first takes 0x8, a key temporary in the call is read
  straight from the stack, but a small inline that builds the key and
  calls `Find` (`it = m_oTable.FindKey(a_iKey)`) gives the original's
  slots and register (all three matched; the table's own copy of `Find`
  was no longer needed).

## Findings of 2026-12-24 (the last near misses)

- **Unused bytes at 0x8 can be argument space, not a local.** The first variable
  of the frame has offset 0 inside GCC and its address goes through a register
  (`addi r11,r1,0x18; mr r22,r11`); later ones are used straight from the
  stack. If the original treats the variable above the gap as the first one,
  the gap is argument space of a call with more than 8 argument words that was
  compiled out, and an unused local before it breaks the match
  (AEntityHash::FindNearEntity).
- A pointer `this + N` spilled in a slot above variables declared after it is
  GCSE's temporary, not a variable of the source.

- **A gap below the frame's first aggregate that no unused local gives (the
  aggregate's address stays in a register only at offset 0):** declare the
  aggregate and assign it on the next line (`TVector4 vPos; vPos = e->m_vPos;`)
  instead of initialising it. The copy then goes through an address held in a
  register (`addi r11,r1,0x18; mr r22,r11`) at any offset, and a plain unused
  local before it gives the gap (AEntityHash::FindNearEntity; it looked like the
  argument space of a call with 11 words).
