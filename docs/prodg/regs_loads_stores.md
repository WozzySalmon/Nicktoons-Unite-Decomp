# ProDG notes: Register allocation, CSE barriers, load/store order, indexing, and aliasing

Split verbatim from [`docs/archive/prodg_notes.md`](../archive/prodg_notes.md). See [`INDEX.md`](INDEX.md) for the full topic/rule map.

## Codegen, scheduling, and matching idioms

<!-- archive: L384-L389 -->
- **`lwzx rIndex, rBase` vs `lwzx rBase, rIndex`:** indexing an array member
  (`p->m_aItems[i]`) builds base + index, so the indexed load lists the base
  first. Indexing a pointer variable (`TINT *aItems = p->m_aItems;
  aItems[i]`) lists the scaled index first. Declare the pointer where it is
  used (inside the loop or branch) so it doesn't take a register for the
  whole function (ASoundManager `UpdateStreamCue`).
  A field of an element of a pointer member read inside an expression
  (`f(m_pModel->m_pMeshes[m_iIndex].m_iBoneID)`) also lists the index
  first; through a pointer to the element (`T *pMesh =
  &m_pModel->m_pMeshes[m_iIndex]; f(pMesh->m_iBoneID);`) the base comes
  first (Unk7F064A8C's five collision queries).

<!-- archive: L396-L400 -->
- **Element pointer before the value:** `T *p = &vec[0]; f = <value>;
  p[n].x = f;` loads the elements pointer first and adds the offset after the
  value; `vec[n].x = <value>;` computes the whole address first, and `f =
  <value>; vec[n].x = f;` loads the pointer after the value (the sound
  parser's float arrays).

<!-- archive: L422-L428 -->
- **One load for a group of member stores:** two stores through a pointer
  member (`m_pText->a = x; m_pText->b = y;`) reload the member between them
  (ProDG assumes an int or pointer store may change `this->m_pText`). When the
  original shares one `lwz` for the stores, write `T *p = m_pText; p->a = x;
  p->b = y;`. A later group after a call uses a *new* local (`pText2`): reusing
  the first one changes the register numbers, because the original reloads
  after the call. Menu code: `AGUIMenu::SetHint`.

<!-- archive: L438-L441 -->
- **Brute-force store order:** when a block of 4 to 6 independent stores differs
  only in order, try every permutation with `tools/fncmp.py -q` (24 to 720
  compiles). The match is often the natural order (`AGUIMenu::SetSubtitle`
  and `AGUIFader::SetPulseScale`: matrix stores in index order).

<!-- archive: L470-L473 -->
- **Results stored last:** When the original computes all of a vector
  result before storing any of it (stores bunched at the end), compute into
  locals first, then store: writing the members one by one makes GCC store
  each as soon as it is ready (it can't rule out aliasing with the input).

<!-- archive: L495-L500 -->
- **A member reloaded in a long `if` chain:** CSE follows a limited number of
  branches, so a chain of `if (m_pType == X) return ...;` tests reloads
  `m_pType` partway down. Writing a group as separate `if`s with the same
  return (`if (a) return TFALSE; if (b) return TFALSE;`, merged into one
  block later) instead of `if (a || b) return TFALSE;` gives the same code
  but a longer path, so the reload moves earlier (PPropertyValue::IsEmpty).

<!-- archive: L523-L524 -->
- **`(a > b) * 2`:** `TBOOL b = a > c; i = b * 2;` gives `fcmpu cr7; mfcr;
  rlwinm rX, rX, 31, 30, 30`; `?:` with constants gives branches.

<!-- archive: L541-L543 -->
- **Pointer reloads:** Separate statements storing through a member or global
  pointer reload it (aliasing); caching in a local pointer or using an inline
  setter keeps it in a register.

<!-- archive: L544-L546 -->
- **Address arithmetic shape:** `(TUINT)p + size + 0xC` emits `add; addi`,
  whereas an inline returning `(void *)((TUINT)this + 0xC)` followed by `+ size`
  emits `addi; add` on the same register.

<!-- archive: L557-L560 -->
- **Saved condition register (`mfcr` / `mtcrf 128`):** A pointer compared with
  0 once and tested again in a loop (`TThread *p = ...; while (...) { if (p ==
  TNULL) ... }`) keeps the comparison in a saved CR; a `TBOOL` local becomes
  `li 1` / `li 0` instead (`TNativeFile::ReadAligned`).

<!-- archive: L561-L563 -->
- **One local for two results:** When the original keeps two calls' results in
  the same saved register, declare one local at the top and assign it in both
  blocks (`TNativeFile::ReadFile`).

<!-- archive: L564-L567 -->
- **`add rD, rOffset, rBase`:** In `TOrderTable::TakePacketMemory`, `&p[i]`,
  `p + i`, `i + p`, `(TUINT8 *)p + i * size` and `(TUINT)p + i * size` all
  gave `add rD, rBase, rOffset`. Only `(void *)(i * sizeof(T) + (TUINT)p)`
  (integers, offset written first) gave the original's offset-first `add`.

<!-- archive: L612-L614 -->
- **`return x > 2` through `cr7`:** `cmpwi cr7, r0, 2; mfcr r3; extrwi r3, r3,
  1, 29` is a plain `x > 2` (bit 29 is cr7's GT); `x == 2` is `xori; subfic;
  adde`.

<!-- archive: L651-L657 -->
- **Zero index in a register (`li rN,0; lwzx; ori|rlwinm; stwx`):** a word
  chosen by `a_iBit / 32` in an inline function keeps the index in a register
  even for a constant bit. This is Toshi's `TBitField<N>::Set`
  (`include/toshi/TBitField.h`): the lexer flags (`TFileLexerUTF8::m_oFlags`,
  `PPropertyReader::Load`) and `ANTWorldEntity::m_oUnk84` (APatrick, AVlad,
  AGorilla, ...). Several `Set(bit, TTRUE)` calls in a row merge into one
  `ori` (`ANTCharEntity`'s `0x17`).
  A mask setter imitating it (`if (on) w[0] |= mask; else w[on] &= ~mask;`)
  matches the clear path but not the set path, which then stores through
  `this + offset` instead of the base register (APropInteractable's flags
  at 0x1D0: 2 off in two functions until every setter became `Set(bit, on)`).

<!-- archive: L658-L661 -->
- **A bool kept in a register before a test (`li r11,0 ... li r11,1;
  cmpwi r11,0`):** an inline function returning `a == X || a == Y`, called
  from another inline function (`~Token` calls `IsStringType`). The same
  `||` written in the caller gives only branches.

<!-- archive: L671-L673 -->
- **Store order of independent member stores:** the scheduler tends to move
  the first source store to the end: `a = 0; b = 0; c = 1;` comes out as
  `b, c, a`. Write the original's last store first (ADanny).
  Stores of one shared constant work the other way: the store that is the
  constant's last use (its `REG_DEAD`) lowers register pressure, so the
  first scheduler pass moves it to the front. With an integer 0 and a float
  0.0 stored to many members, the last `= 0` and the last `= 0.0f` in the
  source come out first, then the rest in source order. AEntityHash's
  constructor: members written in declaration order give the original's
  `iYDiv, fYOffset, pManager, fMaxX, ...`.

<!-- archive: L674-L677 -->
- **A downcast pointer through a local:** `AEnemy *p = (AEnemy *)((TUINT8 *)q
  - 0x10); p->Virtual();` gives `subi r3,r3,0x10; lwz r9,0x24(r3)`; the same
  cast inline in the call loads the vtable from `q` first (`lwz r9,0x14(r3);
  addi r3,r3,-16`).
- **A base member read at `0x80(rB)` with `rB = this + 0x10` kept in a
  saved register:** the class's base (here ANTWorldEntity inside AEnemy, at
  0x10) is reached through a converted pointer that the virtual calls share,
  so the member was read through an inline getter of the base
  (`GetEntityRadius()`), not written as `m_fUnk80` (which folds to `0x90(r31)`).
  A `ANTWorldEntity *p = this;` local gives the same addressing but other
  registers. AMiniFleabot fn_7F0FB6CC: 24 -> 0 with `GetEntityRadius()` and
  `GetCollision()`.

<!-- archive: L678-L694 -->
- **The high half of a float constant hoisted into a saved register**
  (`lis rN,K@ha` early, often before a call, and `lfs fX,K@l(rN)` at each
  later use; the constant also comes first in the function's `.rodata`).
  The source names the constant once before any real use, and the later
  uses share that address (CSE). Three forms matched:
  - a `const` local: `const TFLOAT fMinSpeed = 0.1f;` declared in the same
    block just before `if (!(pMotor->Speed() <= fMinSpeed))` (ADanny, three
    functions: the `lis` then comes before the virtual call);
  - a dead store: `TFLOAT fWidth = 0.0f;` before a loop that sets
    `fWidth` each time round, with `0.0f` also used inside the loop (the
    loop's `0.0f` then loads through the saved `r16`);
  - an inline helper whose constant argument folds away:
    `UnkColour(r, g, b, 1.0f)` returning `... | (TINT)(a * 255.0f)` gives
    `ori rX, rY, 0xff`, yet 1.0f is already in the pool and its address
    is kept for the later `1.0f` stores. The same colour written with
    `| 0xFF` puts 255.0f first and loads 1.0f fresh each time.
  A local float holding the constant does not do it (it gets a saved FPR).
- **A float constant held in a saved FPR across calls, loaded right after
  a call that has nothing to do with it:** the source passed that constant
  to an inline function there whose result folds away, and a later use of
  the same constant reuses the inline's parameter register (CSE keeps
  constant-pool loads across calls). Unk7F1D08E0 fn_7F1D0D3C: one text's
  yellow written as `MakeColourFromFloats(1.0f, 1.0f, 0.0f, 1.0f)` (folds to
  `0xFFFF00FF`) puts `0.0f` into `f31` after the previous position call,
  and the next text's `SetTransform(0.0f, -10.0f, 0.0f)` reads it from
  there. That new register changed the whole function's allocation (an
  inline's `0.6f` argument moved from `f31` to a GPR, one FPR fewer
  saved): 183 -> 4 differing with the store order and variable fixes.
  The integer form `MakeColour(0xFF, 0xFF, 0x00, 0xFF)` leaves no
  register; a direct call passing `0.0f` loads it into `f1` each time.
  The same goes for colour arguments that look like plain integers:
  AUpgradeQuestionPanel Create's `new AGUIFrame(-1, 0xFF, ...)` is
  `MakeColourFromFloats(1.0f, 1.0f, 1.0f, 1.0f), MakeColourFromFloats(0.0f,
  0.0f, 0.0f, 1.0f)` (the pool starts `1.0f, 0.0f` and `0.0f` sits in
  `f31` from between `TMalloc` and the constructor call to the last
  `SetTransform(5.0f, 0.0f, 0.0f)`).
  A plain black member store (`m_uiUnk10C = 0xFF;`) in the HUD
  constructors is `MakeColourFromFloats(0.0f, 0.0f, 0.0f, 1.0f)`: the pool
  starts `0.0f, 1.0f, 255.0f`, `255.0f` stays in a saved FPR for the
  later `MakeColourFromFloats(r, g, b, 1.0f)` colours and `1.0f`'s address
  high half in a saved GPR (AHudLivesCounter, AHudIcon, AHudCharacterIcon).
- **The same constant reloaded half way through a long function with no
  branches:** CSE empties its table every 1,000 insns (notes not counted)
  of one block (`cse_basic_block`, `num_insns++ > 1000`), so a constant
  loaded early is only reused by code within that count. AGUISaveSlot
  `fn_7F2121AC` (one straight block of about 1,000 insns at CSE): here the
  `255.0f` of the first record's colour stays in a saved FPR to the last
  colour; the original loads it again at the third record, so its count
  passed 1,000 there. Padding the source moved the load (diagnosis only).
  A `NOTE_INSN_LOOP_END` (an empty loop) also ends CSE's block, but it is
  a scheduling barrier too: constants the original moves to the top of the
  function then stay below it.

<!-- archive: L793-L801 -->
- **A null test jumping past a later identical test (jump threading):** when
  an inline stores a pointer to memory and then tests it (`m_pPtr = p; if
  (m_pPtr) ...`), GCC knows the stored word equals `p`, so a following
  inline that reloads and tests the same word (`if (!m_pPtr) return
  empty;`) is threaded: the first `beq` jumps straight to the "null" path.
  If the original's first `beq` goes to the reload instead, it tested the
  local value read before the store (`if (p) ...`). Toshi's `TPString8`
  copy constructor is written that way (ANickToonsWorldState, ASoundBank::
  LoadBank).

<!-- archive: L802-L809 -->
- **Saved registers holding local addresses in a different order, nothing
  else wrong:** a test of a parameter written through an inline function
  (`static inline TBOOL IsSecondIndex(TINT i) { return i == 1; }`, used in
  both `if`s) gives the inline's argument its own pseudo-register, which
  changes the allocation priorities: AHudIcon::SetFraction went from 9
  differing instructions (three swapped `addi rN,r1,X` registers) to a
  match. A local copy (`TINT iMode = a_iUnk;`) or a `TBOOL` local does not
  do it. The permuter found this one (`inline_fn`).

<!-- archive: L817-L827 -->
- **A loop on a member keeps an invariant inside it (`load_mems`):** when the
  original copies a value into a fresh register before a loop (`fmr f13,f0`),
  stores it back after the loop, and recomputes an expression of other
  loaded values in every pass (`fadds f0,f12,f12` inside a two-instruction
  loop), the source loops on the members themselves (`while (2.0f *
  m_fPeriod <= m_fPhase) m_fPhase -= 2.0f * m_fPeriod;`). The loop pass
  does not hoist the expression because it reads memory the loop stores to;
  its last step (`load_mems`) then moves the loads and the store out of the
  loop but leaves the arithmetic in it. Written with locals, CSE and the
  loop pass hoist the doubling and the copy disappears (Unk7F1DB0E0::Update).

## Naming discipline and C library (`newlib`)

<!-- archive: L929-L930 -->
- **Indexed stores:** `p[i] = x` gives `stwx rX, idx, base` (index first);
  `T **pSlot = p + i; *pSlot = x` gives `stwx rX, base, idx`.

<!-- archive: L937-L940 -->
- **Stores of constants** to different fields come out in an order unrelated to
  the source (the scheduler reorders them); search the permutations of the
  statements (4 statements: 24 compiles) before giving up on a store-order
  difference.

<!-- archive: L947-L954 -->
- **Store order of a constructor follows the members' offsets:** the original
  source assigns members in declaration order (offset order). Writing the
  stores in any other order makes GCC's scheduler emit a different, hard to
  predict order (`AGUIFader`'s 26 stores, `SetPulseLimits`'s three: only the
  offset order matched; try it first before permuting). It is not a rule:
  `ASpriteShader`'s constructor only matched with OpenToshi-like grouping
  (counts, materials, limits, flags, render state...), found with a
  statement-order hill climb (move one line at a time, keep the best).

<!-- archive: L967-L974 -->
- **Calls on a member object are direct:** `m_oPicture.GetDimensions(...)`
  compiles to a direct call of the base function (not a vtable call) when the
  member's class does not override it, so the original's `bl fn_7F2AC9C4` on
  `this + 0xB4` comes from a member, not a pointer.

---

*Per-unit decompilation findings live in [`unit_notes.md`](../unit_notes.md).*

<!-- archive: L976-L982 -->
- **One set of loads, two sets of stores:** when the original loads a
  vector's four words once and stores them to a member *and* to an unused
  stack slot, the copy went through an inline setter that takes the
  `TVector4` by value (`void SetX(TVector4 v) { m_vX = v; }`): the by-value
  temporary is stored, and the member gets the same registers. A plain
  assignment gives only the member's stores; a named local copy stores the
  local and reloads it (APlayerEntity slot 11, `SetRespawnPoint`).

<!-- archive: L991-L991 -->
- **Alignment 16 of a base class with a `TVector4` first member:** the derived class's data starts at the next 16 (0x30 for a 0x28-byte base), but the vtable pointer stays at 0x24. Use `__attribute__((aligned(16)))` on the member (`ATargetMarker::m_vPos`); a padding member would move the vtable.

<!-- archive: L995-L995 -->
- **A temporary `TVector4` copied into a model field (`m_vUnk20 = TVector4(...)`) is compiled differently in the original (direct frame loads and stores, no register for its address) than by this compiler (loads through a register or the last store through a register).** Named locals, `Set`, one shared local and per-block locals were no answer; both functions match by now (`Unk7F089CDC::Unk8`, `Unk7F087768`: see `config/GNOE78/attempts.tsv`).

<!-- archive: L996-L997 -->
- **The same for a local `TRenderContext::PROJECTIONPARAMS` filled field by field (`ABINKMoviePlayer::BeginRender`):** this compiler keeps `addi r27, r1, 0x8` from the start and passes `mr r4, r27`; the original passes `addi r4, r1, 0x8` at the call. The register comes from the inline `TVector2()` constructor's `this`: with `TVector2`'s constructors removed (a test only), the function matches. So the original's `TVector2` (or its use here) had no constructor call. The function matches by now.

<!-- archive: L999-L999 -->
- **A `TClass *pClass = &T::ms_oClass;` local before `obj->GetClass()->IsA(pClass)`** makes ProDG load the class address (`lis/addi` into a callee-saved register) before the virtual call, as in the original. Passing `&T::ms_oClass` directly loads it after the call.

<!-- archive: L1002-L1002 -->
- **A fixed-count loop over a member array: down-counter or end pointer.** `for (i = 0; i < 3; i++) if (pObj->m_ap[i]) ...` with the element read into a local through the object pointer gives the original's down-counter (`li r30,3 ... subic. r30,r30,1; bne`); taking the array into a local first (`T **pp = pObj->m_ap;` then `pp[i]`) gives an end-pointer compare (`cmpw r31,r29; ble`) instead (game/ARenderer.cpp's FX material loops).

<!-- archive: L1006-L1006 -->
- **A small local matrix built from setters vs member stores:** `m.m_aVectors[0].Set(x, y)` on a stack local puts `&m.m_aVectors[0]` in a register and stores through it; direct member stores (`m.m_aVectors[0].x = x;`) are frame-relative. When the original computes the destination (`&obj->m_oTransform`) and loads the scale once before building the local, take both into locals first. A 0.0 held in a saved FPR from entry and used only for the local's zeros is a `TFLOAT fZero = 0.0f;` declared at the top. (HUD constructors split from game/Unk7F202744, see unit_notes.)

<!-- archive: L1009-L1009 -->
- **Indexing a vector's components:** `v.AsArray()[i]` (an inline member returning `(TFLOAT *)this`, as in OpenToshi) makes ProDG keep `&v` in a saved register across the loop (`addi r28,r1,0x38` once, then `lfsx f0,r28,rI`); a cast `((const TFLOAT *)&v)[i]` folds the frame offset into each access and leaves no such register (AGndMotorComponent fn_7F0B6918).

<!-- archive: L1012-L1012 -->
- **`T::GetSingleton()->F(...)` vs `T::ms_pSingleton->F(...)`:** when the arguments contain calls (`*Owner()->Box()`), an inline `GetSingleton()` call in the object expression is precomputed with them, left to right, so the singleton is loaded first into a saved register (`lwz r30,lbl_801958E8` before the argument's virtual call); a plain `ms_pSingleton->` is loaded last, straight into r3 (ANTCharEntity fn_7F0777E4, AGndMotorComponent fn_7F0B7290).
- **A global first argument loaded before a later argument's call:** `F(g_pView, n, pOwner->Size(1), m)` (or `((T *)g_pView)->F(...)`) loads `g_pView` into a saved register before the virtual call (arguments are expanded left to right, and at `-O2` a memory argument is copied into a pseudo there). The original loaded it last, straight into r3: the call's result was read into a local first (`TINT iSize = pOwner->Size(1); F(g_pView, n, iSize, m);`, AParticleEmitter slot 9; the same `lwz r3,lbl_80195E70` after `mr r5,r3` is in the other `GetBatch` callers).

<!-- archive: L1013-L1013 -->
- **An array base kept in a register:** `T &operator[](int i) { T *p = m_aItems; return p[i]; }` makes ProDG keep `&array.m_aItems[0]` (from the constructor loop) in a saved register and index it with `mulli; lwzx base,off`; `return m_aItems[i];` folds the member offset into the index instead (`addi off,off,0x10; lwzx this,off`).

## A float constant used several times in a constructor

<!-- archive: L1022-L1029 -->
- **Where that local is declared decides where the load goes.** When the
  original loads a constant into a saved FPR between two calls, before any
  use there (`AGUIMenuSlider::Init`: `lfs f29` right after one call, used
  only after two more), declare the local in that stretch:
  `TFLOAT fKnobStart = 0.0f;` just after the first call. As a literal at
  its first use, the load sat after the later calls (20 instructions off);
  declared at the top of the function, it moved too early; a `const` local
  there instead keeps only the address high half in a saved register.

<!-- archive: L1032-L1032 -->
- **An inline constructor keeps `&local` in a register:** a `TNativeFileInfo` (TString8 and two ints) with an inline constructor that zeroes the two ints (`ASoundFileInfo`) makes ProDG keep its address in a saved register for the constructor, the call and the destructor; the plain struct is addressed from `r1` each time. The constructor can be empty and belong to a member: a local `TRenderContext::PROJECTIONPARAMS` whose centre and scale were `TVector2`s (empty `TVector2() {}`) kept `addi r29, r1, 8` from its declaration to the call; with plain float pairs it is `addi r4, r1, 8` at the call (AGUIDisplayContext::BeginScene, ABINKMoviePlayer::BeginRender).

- **A local reference keeps `&local` in a saved register and adds a frame slot:** when the original holds a local object's address in a saved register (`addi r20,r1,8`, set long before its last use) and passes it from there to the destructor, while ours uses `addi r3,r1,8` at each call, look for one read written through a reference: `TString8 &rString = oString; p->SetTexture(rString.m_pBuffer);`. The reference gets a pseudo that later address uses (the destructor's) share, and it also adds the original's unused 8-byte frame slot (and the extra saved register) that looked like a `FRAMEGAP` (ALoadingScreenState::OnInsertion; AModel `fn_7F05B4E8` with `TString8 &rShort = oShort;` before a `Format` read).

<!-- archive: L1034-L1034 -->
- **`v.Data()[i].f = Call(...)` vs `v.At(i).f = Call(...)`:** an inline accessor that returns the element pointer (`T *Data()`) puts the base in a pseudo before the call, and the index add (`add r9, r28, r29`) comes after the call at the store; with `At(i)` (or pointer arithmetic written out) the whole element address is computed before the call. If the original loads the base before a call and adds the index after it, use `Data()[i]` (APropShakable::PostCreate).

<!-- archive: L1045-L1045 -->
- **A pointer variable per lookup stops GCC from folding the field offset into the base** (`pTo = &m_aoBeams[pBeam->m_iUnkA0]; pTo->m_pUnkA4` gives `add; lwz 0xA4(rX)`, where `m_aoBeams[idx].m_pUnkA4` gives `addi base,0xA4; lwzx`). Two induction pointers in a loop (`pFollower` returned, `pCheck` tested) come from keeping both variables in the source.

## Findings from the walk-bar and TGUIElement units

<!-- archive: L1051-L1051 -->
- `TString8::Format` returns `*this`: `TGUIManager::Error(str.Format(...))` leaves the address in r3 for the call (no reload), `str.Format(...); Error(str)` reloads it.

## Findings from the camera controller unit (Init)

<!-- archive: L1083-L1083 -->
- A local that must live on the stack (floats the original stores and reloads around calls) is best declared as a `TVector3` and assigned member by member; plain `TFLOAT` locals stay in callee-saved registers. Stack slot order follows declaration order, so declare scratch vectors (`vDelta`) before the ones copied from the camera.

## Idioms found in the Unk7F21863C pieces

<!-- archive: L1093-L1093 -->
- A virtual call through `((T *)((TUINT8 *)base + 0xB8))->F()` folds the offset into the vtable load (`lwz r9,0x100(r3)`); the original's `addi r3,r3,0xB8; lwz r9,0x48(r3)` needs a named local pointer first.

- **A base-class address (`addi r30,r29,0x18`) computed before a call in the original but after it here:** the source took the base view before the call. `p->Base::IsA()` converts at each use, so the `addi` lands after the call's branch; a `const TObject &rObject = *pChar;` before the call computes it there and keeps it in a saved register. Use a reference: a pointer conversion (`TObject *pObject = pChar;`) adds a null check. AJellyFishHarvester's update (`!pChar->GetPhasedOut() && (rObject.IsA(...) ...)`).

## Switch on an unsigned value, struct copy forms, and statement-order hill climbs (particle units)

<!-- archive: L1102-L1102 -->
- A run of independent member stores in a reset function (28 default values in `ASplashParticles::Unk12`) has one source order that gives the original's schedule, and the original's `addi rN, r31, off` pointer registers show an inline `TVector4::Set(...)` of a member vector. Find the order by script: compile each swap of two statements with `tools/fncmp.py FILE SYM TARGET -q -- -fno-repo`, keep the swap if the differing count drops, repeat until it stops (about 2 rounds of 400 compiles, each 0.6 s).

<!-- archive: L1103-L1103 -->
- A block of independent local computations (positions from a rectangle and margins) has one source order whose register allocation matches: the scheduler hides the order, but the register numbers follow it (which value gets the volatile `r12` and which a saved register). Write every permutation as a whole file and run `tools/fncmp.py SRC SYM SYM --sweep FILES...` (720 orders of 6 statements compile in about 5 s; split more than ~2000 files into chunks, or the argument list is too long). Five GUI `Paint` functions went from about 40 to 2 differing instructions this way.

<!-- archive: L1104-L1105 -->
- A field read through an inline accessor (`oOffset.GetWidth()`) uses the object's address register (`lwz r0, 0x8(r30)`, `this` of the accessor); the plain field read (`oOffset.m_iWidth`) addresses the stack directly (`lwz r0, 0x10(r1)`).

## Findings from the GUI system unit (AGUISystem)

<!-- archive: L1126-L1126 -->
- **Order of locals decides which saved register each loop constant gets.** `TClass *pClass = &X::ms_oClass; const TCHAR *szName = "..."; Create(pClass, szName, TNULL);` inside the loop matched the original's `r22`/`r21` for the two `lis` halves; the literal arguments in the call, or the locals in the other order, swap them.

<!-- archive: L1128-L1128 -->
- **A 16-byte aligned member rounds the class size up.** The original allocates `TViewport` with 0x440 bytes and its subclass's data starts at 0x440, while its vtable pointer is at 0x430: the projection matrix in its render context is `__attribute__((aligned(16)))`, which pads the class from 0x434 to 0x440.

- **An array element's field store that reuses the load's `add rX, base, index`:**
  for `a[i].f = v` with `f` a word, GCC adds the field's offset to the base
  first and the index last (`addi r9,r3,0xA4; stwx r0,r9,r10`) when the
  element type's alignment is the field's (4). When the element is 16-aligned
  the store is `(base + index) + offset` like the load, and CSE shares the
  sum: `add r10,r3,r0; lbz r9,0xA0(r10); ...; stw r0,0xA4(r10)`. An element
  with unused bytes before a matrix or vector at 0x10 is a hint: the vector
  types are 16-aligned, so write no padding array
  (ASSeqController `FreeSlot`, 20 -> 0; reference, pointer and `a + i`
  spellings of the store don't help).
- **`TVector4`, `TMatrix44`, `TPlane` and `TModelLOD` are 16-aligned**
  (`} __attribute__((aligned(16)));` on the class). An older note here said the
  opposite: aligning them "broke 214 units", but only because the headers also had
  the padding written by hand, so every class grew. Without it (2026-12-26: 392
  `m_aUnk` arrays gone) no class layout moves and everything matches. More proof: the
  29 files whose `.bss` has such a variable all start it at a multiple of 16.
  So never write a gap before a vector, before a derived class's first member or at the
  end of a class, and no `aligned(16)` on such a member. **Four floats that don't fit this
  are no `TVector4`:** a class of 0x14 bytes that starts with one was four numbers
  (`ANamedAnimationSettings`), and `AAINetwork::NodeData` has its position at 0x8.
- **Is a gap real?** Compile with `-gstabs -S`: each class's `.stabs` line has the offset
  and the size of every member, so a layout check needs no matching build.

## Findings from ATimmy

<!-- archive: L1133-L1133 -->
- **A global's full address in a saved register (`lis r9; addi r30, r9, X@l`, then `mr r5, r30` and later `mr r4, r30`)** comes from passing the global by reference to an inline function that uses it twice or passes it on. Written directly at both calls, GCC shares only the `lis` and repeats the `addi` at each use. ATimmy slot 141: `static inline AToshiAnimationRef *FindAnim(AAnimatableObject *a_pAnim, const TPString8 &a_rName)`.

<!-- archive: L1134-L1134 -->
- **Global first in `==` gives `cmpw r0, r11`:** `g_strX.m_oString == pFrame->m_strName` loads the global into r0 and compares it first; the other order gives `cmpw r11, r0`.

<!-- archive: L1135-L1135 -->
- **A known zero reused for a store:** after `cmpwi r28, 0; bne` the compiler stores `r28` for a later `= 0` on that path (`stw r28, 0x524(r31)`); the source has a plain `= 0`.
- **A zero in a saved register from the top of a function for a late
  `= 0` store** (`li r26,0` early, `stw r26,0xec(r9)` many calls later) is
  an inline's integer parameter given 0 earlier: its copy (`reg/v = 0`)
  is the first register CSE knows to hold 0, and in one long block CSE
  writes every later 0 as that register. ANickToonsWorldState
  `OnInsertion`: `GetPlayer(0)` (inline, `TINT` index) instead of
  `m_apPlayers[0]` (71 -> 0).
- **The reverse: a zero of its own after a flag test:** the original tests `andi. r9, r0, 0x20; bne` (r9 dead) and builds a later zero on that path with `li r0, 0`, where ours reuses the `andi.` result as the zero (`stw r3, ...`). CSE records "tested value == 0" on a branch's fall-through only when the compare is with 0. `(x & 0x20) == 0x20` written out is folded to `!= 0` at tree level, but inside an inline function with the mask as a parameter (`TBOOL HasFlags(TUINT32 f) const { return (m_uiUnkDC & f) == f; }`) the compare with 32 reaches CSE, and combine turns it into the `andi.` later (AParticleEmitter fn_7F232300; a `switch` with `case 0x20: return;` gives the same code). A plain `(x & 0x20) != 0`, an inline `return s & f;` or a `TBOOL` local all reuse it.

<!-- archive: L1136-L1137 -->
- **`new T` with the wrong `li r3, N`** means the class's declared size is wrong: pad the header class to the original's size.

## Findings from AMiniFleabot

<!-- archive: L1176-L1180 -->
- A file-local inline that takes the entity pointer
  (`GetModelRef(ANTWorldEntityAnimated *)`) gives the base pointer its own
  register (`addi r9,r31,0x10; lwz r11,0xd0(r9); mr r28,r9`) that a later
  `ANTCharEntity *pChar = this` shares. Reading `m_pAnimD0` directly folds
  the base offset into the load.

<!-- archive: L1181-L1184 -->
- A float constant held in a callee-saved register across a call it is
  not an argument of (`lfs f31,...` before the call, `fmr f1,f31` after)
  is a local initialised before the call: `TFLOAT f = 0.0f; Call1();
  Call2(f);`. A literal argument is loaded after the call.

## Findings from AEnemy

<!-- archive: L1194-L1199 -->
- A virtual call through a base subobject puts `this+0x10` in a
  callee-saved register. A field read through `ANTCharEntity *pChar = this`
  declared in the same block reuses it (`lwz r0,0x294(r29)`); a `pChar`
  declared earlier in the function gets its own register and a copy
  (`addi r27,r31,16; mr r29,r27`). Declare `pChar` just before its first
  use, once per block, and keep the virtual calls on `this`.

<!-- archive: L1218-L1220 -->
- `TBOOL b = TTRUE; if (!(x & m)) b = TFALSE; if (b)` gives the original's
  `li r11,1; andi.; bne; li r11,0; cmpwi r11,0`; the `b = TFALSE` first
  form puts `li 0` first.

## Findings from AEnemyBehaviour

<!-- archive: L1240-L1251 -->
- **Indexed-access operand order:** `p[i]` through a pointer local gives
  `lwzx rD,rIdx,rBase`; a member array indexed directly, an inline
  `T &operator[]`, or `T *pElem = &p[i]; *pElem` gives `lwzx rD,rBase,rIdx`;
  Toshi's `(T *)(i * sizeof(T) + (TUINT)m_pData)` (dynamic vector
  `At`/`PushBack`) gives `add rD,rOff,rBase`. A lone swapped indexed load
  or `add` is usually one of these (19 functions matched this way).
  Calling an inline member function on an element of a member array
  (`m_pParameters[i].GetName()`, `m_pRootComponents[i].GetMarginLeft()`)
  also gives `add rD,rOff,rBase`; the field read directly, a pointer local
  or a reference local give base first. Index again at every use instead of
  caching the element (TGUIStyle `Serialise`, `HitTest`, `Paint`,
  `DeclareParameter`). The same holds for a stack array of records read
  through an inline `operator[]`: AGndMotorComponent's 4.8 KB
  fn_7F0B7290 had every `add`/`lwzx` of its hit loop base first until the
  loop read `pHits[i]` through `ACharCollisionHit *pHits = &oHits[0];` (4 -> 0;
  its sibling MoveOwner, strength-reduced, matches with `oHits[i]`).

<!-- archive: L1288-L1290 -->
- **`bool b = expr;`** gives `li 1; test; bne; li 0`, and `!b` for a `bool`
  gives `xori r3,r3,1`. `bool` is 4 bytes with this compiler, so a field
  read with `lwz` then `xori 1` is a `bool`.

<!-- archive: L1291-L1293 -->
- **`p->IsA(&X::ms_oClass)`** (TObject's inline) loads the class address into
  a saved register before the `GetClass` call; `p->GetClass()->IsA(...)`
  loads it after. `IsExactly` is `GetClass() == &X::ms_oClass`.

<!-- archive: L1303-L1305 -->
- **An unused postfix `it++`** that returns a copy still stores the old node
  to a stack temporary; `++it` doesn't. Give iterators both and use the one
  the original's code shows.

<!-- archive: L1306-L1307 -->
- **Return order:** `if (p == NULL) return -1; return F(p);` lays out the
  `F` path first; write the test the other way round for the other order.

<!-- archive: L1336-L1341 -->
- **`T *p = a ? a : F();`** into a new local, then `if (p == NULL) return`,
  keeps one null test that later code can reuse: a base-class conversion of
  `p` in a loop (`p != q` with `q` of a base type at offset 0x18) reads the
  saved test from `cr4` (`mfcr`/`mtcrf` in the prologue/epilogue). Writing
  `if (!a) a = F(); if (!a) return` on the parameter lets GCC thread the
  first test into the second (`mr.` twice), and the loop tests again.

## Findings from ACalamitous

<!-- archive: L1368-L1370 -->
- **Storing one of two constants through a pointer:** `if (c) p->m = -2;
  else p->m = -3;` gives `cmpwi; li r0,-3; bne; li r0,-2; stw r0`. The `?:`
  form loads the first constant into another register before the compare.

<!-- archive: L1398-L1400 -->
- **A pointer kept in a second register** (`addi r30,r31,0x10; mr r28,r30`)
  is a local `Base *p = this` declared after the first uses of `this`
  converted to that base: the earlier uses take r30, the later ones r28.

## Findings from the shield, weapon and GUI units

<!-- archive: L1561-L1568 -->
- **`&array[i]` of a member array: (i*size + this) + offset needs a
  reference.** The C++ front end turns `&m_aArr[i]` (and `m_aArr + i`) into
  pointer arithmetic, which folds the member offset into the index first:
  `slwi; addi rX,rX,0x70; add rX,this,rX`. The original's `slwi; add
  rX,rX,this; addi rX,rX,0x70` is an array reference whose address is
  taken by binding a reference: pass `m_aArr[i]` to an inline taking
  `T &` (AParticle's `SetMatrix`). A local reference
  (`T &r = m_aArr[i]; p = &r;`) does not help.

## Findings from the ghost units and AFairy

<!-- archive: L1581-L1593 -->
- **A struct copied from a by-value parameter uses direct stack loads.**
  Copying a call's or an inline operator's returned `TVector4` straight into
  a reference or member (`a_rOut = GetCentre();`,
  `p->m_vUnk10 = a + b;`) reads the temporary through a base register
  (`addi r9,r1,8; lwz r8,8(r1); lwz r0,12(r9)...`), so GCC tail-merges the
  copy with a matching one or reloads the words. When the original reads all
  four words with `lwz rN,off(r1)` (or reuses the registers it just stored),
  the value went through a by-value parameter of a small inline:
  `static inline void CopyVector(TVector4 &o, TVector4 v) { o = v; }`
  (ABoxGhost, AFlyingDutchman slot 61) or
  `SetPosition(AParticle *p, TVector4 v) { p->m_vUnk10 = v; }` (AFairy). A
  named local (`TVector4 v = f(); o = v;`) does not help: it is the same
  temporary.

<!-- archive: L1610-L1617 -->
- **A unit's zero-initialised pointer that sits among the template statics
  at the end of `.sbss`** (with `_t14TGlobalEmitter...` and `__sn_` guards,
  not in the unit's own `.sbss` range) is a common symbol: a static class
  member defined without an initialiser (`AEnemyLOSCollisionFunctor
  *AEnemyBehaviour::ms_pLOSCallback;`, `nm` shows `C`). A file-scope
  `static` goes into the unit's `.sbss`, and a plain global without
  `static` is `B` (C++ has no tentative definitions), so both move the
  `r13` offsets of everything after them when the unit links.

<!-- archive: L1627-L1631 -->
- **Base sub-object pointers:** in the AGhost classes `ANTCharEntity` sits
  at `this + 0x10`. Taking `static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))`
  into a local before `new` gives the original's early
  `addi rN,r31,0x10`; members reached through `this` fold the offset
  (`stw r0,0x18c(r31)`).

## Findings from the bomb projectile units

<!-- archive: L1637-L1640 -->
- **Consecutive stores often come out in reverse source order.** Two
  member stores (`m_pUnk48[0] = a; m_pUnk48[1] = b;`) or the x/y/z of a
  vector can be emitted last-first. Try every order of the statements
  before changing anything else.

<!-- archive: L1641-L1645 -->
- **In a longer run of stores of one constant, the last one moves to the
  top.** `a = 0; b = 0; ... h = 0;` comes out as `h, a, b, ..., g`, and when
  the run starts with a halfword store the first statement gets its own
  `li rN,0`. So find the store the original emits first and write it last
  (the ribbon particles' state clear and constructor, game/Unk7F229810).

## Findings from the projectile, pickup and weapon units (second round)

<!-- archive: L1689-L1693 -->
- **A TRef getter's result kept as a raw pointer:** `ANamedAnimationSet
  *pSet = x.m_oUnk18.GetNamedAnimationSet();` builds the TRef temporary,
  copies its pointer to a saved register and releases the temporary at the
  end of the statement; later calls use the register (`mr r3,r28`). A named
  `TRef` block with `pSet = oSet.Get();` inside gives a different order.

<!-- archive: L1709-L1711 -->
- **A temporary argument is built after the object pointer is loaded;** a
  block-scoped named object (`{ TString8 s(p, 0); i = q->m_p->F(s); }`) is
  built first and the pointer loaded after (APickupMega's locator loop).

<!-- archive: L1719-L1722 -->
- **Function order is not checked by `fncmp`.** A unit whose functions all
  verify can still fail the checksum because two definitions are swapped;
  compare the `.o` symbol order with `symbols.txt` before linking.

## Findings from the hidden-file splits (AFriendEntity, AAnimationBreakpoint, AFadeTransitionState)

<!-- archive: L1765-L1770 -->
- `_GLOBAL_.I/.D.<name>` is named after the file's first global, which for
  a class file is `GetClass__C<class>`; rename the pair after a split.
  An initialised global variable counts too: defined above `GetClass` it
  names the pair (`_GLOBAL_.I.s_fAPlayerBehaviourSpeed`), so a unit's
  `.sdata` definitions go after the first function when the original's
  pair is named after `GetClass` (APlayerBehaviour). A `TSTRIPPED`
  stand-in function above it names the pair unless it is `static`
  (AWeaponGhostMace).

<!-- archive: L1785-L1790 -->
- `&m_aArray[i]` is turned into pointer arithmetic by the front end and
  emits `addi rX,rX,offset; add rX,this,rX`; the original's
  `add rX,rX,this; addi rX,rX,offset` (AProjectileCleft and
  AProjectileFreezeRay trail matrices) is not reproduced by references,
  casts, accessors or `+ i` forms; only an explicit integer sum gives it.

## Findings from the near-miss pass (TViewport, GetHitVertices, sound banks)

<!-- archive: L1832-L1832 -->
- **`u16 field = u16 + u32` loads only the low half of the u32:** the front end narrows the sum to 16 bits, so a `TUINT` member is read with `lhz +2`. The original's `lwz` and full `add` come from a sum the front end can't see into, such as an inline function that returns `TUINT` (`field = GetMeshVertex(v)`; inlining is done on RTL, after the narrowing). A local `TUINT` temporary does the same but doesn't schedule the same way (game/AParticleQuadBatch.cpp).

<!-- archive: L1844-L1844 -->
- **`if (a != 0) x = a; else x = m;` vs `if (a == 0) a = m;`:** the if/else into a new local gives the original's `mr r0,rA; cmpwi rA,0; bne; lwz r0,...` (the switch value in r0, the argument kept in its saved register); assigning to the parameter, `?:`, or a copied local all reuse the argument's register (fn_7F07F1A4).

<!-- archive: L1846-L1846 -->
- **`&member_struct` in a saved register before a loop:** when the original computes `addi rN,this,off` (a member object's address) just before a loop and uses it only after, the source reads the member's pointer through an inline getter of the member object (`m_oComponents.GetNavigator()`): the getter's `this` is the address, and the loop pass hoists it. Reading the pointer member directly folds the offset into the load (ANTCharEntity slots 6 and 11).

<!-- archive: L1847-L1847 -->
- **A local pointer to a member object that the match seems to need (`T *p = &m_oX; p->Update(); f(p->m_fY);`) is usually an inline member function of that object's class:** the inline's `this` keeps `this + off` in its own register the same way. `m_oX.Update(); f(m_oX.GetY());` matched in APickupSphere and APickupInvulnerability (`AOscillatingValue::GetValue`, `AKeyframedSpeed::IsFinished`/`GetValue`, `AGroundParticle::HasParticle`). A new inline in a class whose vtable a Matching unit emits must be `TSTRIPPED` and defined after the class, or that unit gains an out-of-line copy.

<!-- archive: L1855-L1855 -->
- **A base class's inline virtual called by name** (`ANTWorldEntity::SetState(a_iState, a_fTime);`) gives the base's store order inside an override; writing the same stores out may schedule them differently (ANTCharEntity slots 25 and 61).

<!-- archive: L1866-L1874 -->
- **A member struct's fields stored through their own pointer register:**
  when the original writes a member struct's fields as
  `addi r11,this,off; stw rA,off(this); stw rB,8(r11); ...` (the first
  field through `this`, the rest through the new register), the source
  called an inline member of the struct (`m_oUnk2C.Reset()`); the same
  stores written field by field all go through `this`. In the same
  constructor the other scalars had to be in the initialiser list, not the
  body, to get the original's store order. (Music manager constructor
  `fn_7F039DC4`.)

<!-- archive: L1907-L1913 -->
- **A by-value class parameter can be what makes a store reuse registers:**
  `p->v = a + b;` (TVector4 with a user copy constructor) copies the sum's
  temporary into `p->v` through a pointer register (`addi r7, r1, 8; lwz r0,
  12(r7)`, only the first word taken from a register). An inline setter
  taking the vector by value, `void SetPosition(TVector4 v) { m_v = v; }`,
  stores the same four loaded registers into the parameter's slot and into
  `m_v`, with no reloads (AParticle in Timmy's shield units).

<!-- archive: L1918-L1925 -->
- **One variable reused by two loops gets one register for both:** a
  pointer declared at function scope and assigned in two loops
  (`AProjectile *p;` then `p = it; ++it; p->F();` and `p = list.Back();
  ... calls ...`) lives across calls in the second loop, so the first loop
  also keeps it in a callee-saved register (`mr r30, r3` at the loop top,
  where `r3` held the comparison's load). A separate block-local pointer in
  the first loop uses a scratch register and no copy (AProjectileManager's
  destructor).

- **Two values of one type in one register: the source reused a variable.**
  When three pointers live across calls and the original gives the first
  and the third the same callee-saved register (`addi r31,r3,0x10` for
  `&pProperty->m_oValue`, later `mr. r31,r3` for a `GetProperty` result,
  while the value between them gets `r29`), write one variable for both:
  `const PPropertyValue *pValue = &pProperty->m_oValue; ... pValue =
  pChildProperties->GetProperty(s_strStyle);`. Two variables get three
  registers in a different order (TGUIWidget `DeserialiseChildren`, 14 to
  0 differing). The same holds for sibling blocks and loops: one
  `TINT i` for a vertex index and two later material loops
  (ASkyDome::Init, 17 to 0), one property pointer for five `if`
  blocks (APropInteractable::ProcessParams, 155 to 2). `tools/varmerge.py`
  tries this for every name declared in several sibling blocks.

- **A float chain whose results are not tied to the dying first operand:
  the variable is assigned twice.** Local allocation puts the result of
  `a * b` in `a`'s register when `a` dies there, but only for a pseudo that
  lives in one block and dies once. When the original gives a product a
  register of its own (or the second operand's), and a later product lands
  back in the first value's register (`fdivs f2,f7,f10`; `fmuls f7,f2,f7`;
  `fmuls f2,f7,f8`; `fmuls f10,f2,f10`), the source reused one variable:
  `fAlpha = m_fUnk0C / m_fUnk88; ... fAlpha = fAlpha * (1.0f / 255.0f) *
  (TFLOAT)iA; ... (TINT)(fAlpha * 255.0f)`. The variable dies twice, so
  the global allocator places it after the block's locals (`f2`), and its
  loads' registers and a store order before the block change with it.
  A separate `fA` local ties every product to `fAlpha` (AShockwave
  `Update`, 34 to 13 differing). The same goes for a loaded value
  whose arithmetic result gets another register (`lfs f11,0(r5)`;
  `fsubs f0,f11,f13` where this build gives `lfs f0`; `fsubs f0,f0,f13`):
  the result went into a variable that is assigned more than once, such
  as one `fDelta = a_vTo.x - a_vFrom.x` reused for the y and z blocks
  (APropPlatform `StepTowards`, 6 to 0). A result pseudo that is not
  local cannot be tied, so the loaded value gets the next free register.

- **A value's float register follows the variable it dies into:** global
  allocation merges the register preferences of a value that dies in the
  insn setting another global variable (`fTime = m_fUnk258 - fStart`), so
  every tied result that `fTime` feeds (`fTime / -fStart` in `f0`) pulls
  the load of `m_fUnk258` toward that register (`lfs f0` here, `lfs f1`
  in the original, and a constant swapped with it). The original held
  both blocks' ratios in one variable (`fRatio = fTime / -fStart; ...
  fRatio = fTime / (fStart2 - fStart);`): assigned twice, it is global, so
  it gives `fTime` no preference (APropBomb's update, 14 to 0).

- **An int-to-float conversion whose `frsp` writes a register other than
  the `fsub` before it** (`lfd f0,16(r1)`; `fsub f0,f0,f13`;
  `frsp f11,f0`; `fmuls f11,f11,f10`, where this build gives `frsp f13,f13`)
  converts straight into a variable that lives past the block, then
  multiplies it in place. In the sprite-sheet UVs (Unk7F221854
  `GetFrameUVs`) two switch cases share `fLeft`, `fTop` and `fStep`
  declared at the top: `fLeft = (TFLOAT)(a_uiFrame & 3); fTop = ...;
  fStep = 0.25f; fLeft *= fStep; ...`. Case-local variables tie the whole
  chain into one register, the two cases' tails then get different
  registers, and cross-jumping (after the second scheduling pass) cannot
  merge them. Converting before setting the step also puts the 0x4330
  magic double before 0.25 in `.rodata`, as in the original (198 to 0
  and the unit linked).

- **The reverse: a loaded value and its sum in one register where this
  build gives two.** When the original has `lfs f10,16(r1)`;
  `fadds f10,f10,f0` and this build has `lfs f13,16(r1)`;
  `fadds f11,f13,f0`, the sum lives past the block (so it can't be tied
  to the load) and the source loaded into the variable first and then
  changed it: `TFLOAT fYL = vPosition.z; fYL += m_fOffsetY;` is one
  pseudo for both values (AAINodeHash `Hash`, 9 to 6).
  `tools/varmerge.py --split` tries `TYPE x = a OP b;` as
  `TYPE x = a; x OP= b;` for every declaration of a unit.

<!-- archive: L1947-L1955 -->
- **Two flags in swapped saved registers** (APlayerEntity slot 173): the
  declaration order of the two locals does not change which gets r24 and
  which r25. decomp-permuter "fixed" it by wrapping one assignment in
  `do { } while (0)`, which is banned here; that hints the register goes by
  how heavily GCC weights each variable (uses against live length), not by
  declaration order. Moving a flag's initialisation to the top of the
  function changes the scheduling instead (75 words off). An inline helper
  computing the flag also did not swap them in this case.

## Findings from the platform units (APropPlatform)

<!-- archive: L2074-L2074 -->
- **Read before the increment:** with the list pointer read through such an inline, `list[++i]` reads the list pointer before storing `i` (as the original does); `i++; list[i]` reads it after the store (the compiler can't move a load through a register past the store).

<!-- archive: L2077-L2077 -->
- **Base-class virtuals called through `this` vs data through a base pointer:** in a class whose `ANTCharEntity` part is at +0x10, the original's `lwz r9, 0x24(r31)` (vtable from `this`) with `add r3, r30, r3` (`r30 = this + 0x10`) is a call written without the `pChar` local (`SetVisible(0)`); data reads through `pChar` use `r30`. Calling through `pChar->` loads the vtable from `r30 + 0x14` instead.

<!-- archive: L2079-L2079 -->
- **Early `return false` for a failed test:** `if (!f()) return false; ... return expr;` gives `beq` to a shared `li r3,0` at the end. `if (f()) { ... return expr; } return false;` loads `li r3,0` before the `beq` instead.

<!-- archive: L2080-L2080 -->
- **Inline `TObject::IsA(pClass)`:** the original loading `&X::ms_oClass` into a saved register before the `GetClass()` call is the inline `obj.IsA(&X::ms_oClass)`; `obj.GetClass()->IsA(&X::ms_oClass)` loads the class address after the call.

## Findings from AWalkerShield, AWeaponShrinkGun and APhaseSoldierSummon

<!-- archive: L2103-L2106 -->
- **A method called through an inline operator reuses a saved register.**
  `oAverage /= iCount;` (inline `operator/=` calling `Divide`) passes
  `mr r3, r28` where `r28` already holds `&oAverage`; `oAverage.Divide(iCount)`
  recomputes `addi r3, r1, 8`.

<!-- archive: L2118-L2123 -->
- **A constant set inside an inline method is loaded late.** `p->m_iCount++;
  p->m_fTime = 1.5f;` written out loads 1.5 (`lis`/`lfs`) before the count's
  update; the same two statements in an inline member (`m_oTimer.Restart()`)
  load it after the count's store, and the struct's address stays in one
  register (`addi r11, r10, 0x42c; lwz 4(r11); stw 4(r11); stfs 0x42c(r10)`).
  The permuter shows it as "the value comes from an inline function".

## An int constant converted to float at run time

<!-- archive: L2130-L2138 -->
- `li r0,32; xoris r0,r0,0x8000; ... lfd; fsub; frsp` converts a constant
  int at run time. A literal, or a variable whose value CSE can see in the
  same block, is folded to a float constant (and a bit cast of it to an int
  constant). The original's form is an int local set once (`TINT iPage =
  32;`) before a loop and converted after it: CSE loses the value at the
  loop, and the later constant propagation cannot simplify a conversion, so
  reload rematerialises the `li`. Assigning one variable several times
  keeps it in a saved register instead (no rematerialised `li`). Nicktoons
  Unite!'s particle manager start-up (the page shift from `(TFLOAT)iPage`).

<!-- archive: L2199-L2202 -->
- **A product stored to a member: through a named local or not changes the
  order.** `TFLOAT f = a * k; p[i].m_f = f;` loads `a` before the array
  pointer (`lfs; lwz; fmuls; add; stfs`); `p[i].m_f = a * k;` loads the
  pointer first and swaps later registers.

## Struct copies into locals, and loop counters

<!-- archive: L2284-L2288 -->
- **A nested plain struct member is block-copied.** The implicit copy
  constructor copies scalar members one at a time (load, store, load,
  store) but a plain struct member as a block (all its loads, then all its
  stores). Three loads in a row before their stores mean those fields are
  one struct member (game/AShadowManager.cpp's `AEntityShadow::m_oLink`).

<!-- archive: L2299-L2310 -->
- **`mr rS, r9` in every branch, then `rS` passed after the join: GCSE
  carried a frame address across.** When each branch of an `if` chain
  forms `r1+off` (an inline member's `this`) and the code after the join
  needs the same address, GCSE (`-fgcse`, on at `-O2`) copies it into one
  saved register in each branch. That only says the slot is the same, not
  the variable: in AVladFistAttack's `fn_7F1E9F34` the original declares a
  separate `TVector4 vOffset` in each branch (one in an inner `{ }` block)
  and the camera point and the velocity after it are new locals
  (`TVector4 vCamera = ...;`, `TVector4 vVelocity = VEC_POSY * f;`) that
  take the freed slot. One function-level `vOffset` assigned three times
  copied through address registers and left 298 instructions different;
  the block-scoped form matched.

- **`subi r31, r26, 0x18` then `mr r25, r31` at once: the source cast the
  object twice.** When a pointer is computed once and copied straight into
  a second saved register, and the copy is only read much later, GCSE has
  replaced a second, identical expression with a copy of the first. Write
  the second use as its own cast (a new local such as
  `APlayerEntity *pVictim = &static_cast<APlayerEntity &>(a_rObject);`)
  instead of reusing the first variable; one variable gives one register
  and drops the `mr` (ADeathZone and AHardDeathZone's slot 34). The same
  happens to a member address (`addi r30, r27, 0x1c0` then `mr r28, r30`).
- **`addi r11, r31, 0x10` then `mr r29, r11` at once, with `r11` used
  first and `r29` only after a branch: a base-adjusted `this` taken again
  in each later statement.** Member access through `this` folds the base
  offset into each displacement (`0xe0(r31)`), and one local pointer gives
  one register with no copy. The copy comes from an inline member of the
  base called on `this` in each statement (its own `this` is the adjusted
  pointer), with GCSE reusing the first computation. AGoddardISD's
  constructor: `GetAnimatable()->GetModelRef()->GetBone(TString8("..."))`
  four times, and a fresh `static_cast<ANTCharEntity *>(this)` for the last
  call's argument (reusing the earlier `pChar` there kept it alive and
  dropped the copy). A local used once also starts it: in AFleabotBoss
  `PlayStateAnimation`, `ANTCharEntity *pChar = this; AEntityComponentList &rComponents
  = pChar->m_oComponents;` at the top of a case, then plain `GetFacing()`
  calls on `this`, gives `addi r0,r31,0x10; ...; mr r28,r0` (all uses
  through `pChar` give one `addi r28`). When the later use is in the same
  block, the copy is tied away and only an early `addi r29,r31,0x10` shows,
  with a virtual call's vtable still read through `r31` (`lwz r9,0x24(r31)`
  rather than `0x14(r29)`): the call was on `this`, the early add came from
  the local.
- **Virtual calls on `this` in a constructor are direct calls; the same
  calls through a base pointer local (`pEntity->SetVisible(1)`) stay
  virtual.** A `bl Base::Method` sequence right after the base constructor
  means the source called the methods on `this` (AGoddardISD).
- **`subi r0, rA, 0xc; mr r3, r0` in an `else` branch and `subi r3, rA,
  0xc` in the `then` branch: GCSE moved an expression used after the
  join into both branches.** The source computes the value only in the
  `else` (`else if (NODE(p) != pHole) m_pFirstHole = NODE(p);`) and again
  after the `if`; partial redundancy elimination adds it to the other
  branch and passes it on in one register. A variable defined before the
  `if` gives a single `subi` ahead of the branch instead (TMemory::Alloc).
- **`& ~(a - 1)` and `& -a` give the same value but not the same code:**
  `-a` comes out as `neg` scheduled in the middle of the address sum,
  `~(a - 1)` as a `neg` placed first, and the different register use
  changed which parameter got which saved register (TMemory::Alloc's
  `TAlignPointerUp`).

<!-- archive: L2322-L2330 -->
- **An 8-byte local object passed by address to several calls: a
  destructor decides whether its address stays in a register.** A class of
  8 bytes or less with no user-declared destructor or copy constructor is a
  register (DImode) candidate: each `&obj` is an `ADDRESSOF`, CSE merges
  them into one pseudo, and the address lives in a saved register
  (`addi r29,r1,8` once, then `mr r3,r29` at each call). With a declared
  destructor (even empty `~T() {}`) the object is an ordinary stack slot and
  every call forms `addi r3,r1,8` again (Nicktoons Unite!'s
  ARenderer::RenderGUIObject and its 8-byte GUI walker).

<!-- archive: L2394-L2400 -->
- **A constant held in a saved register across a call means an extra
  inline level.** In `Push(T(9, GetString(x)))` the inline constructor's
  constant argument is substituted, so `li rN,9` comes after the call.
  When the constant first passes through an inline function's parameter
  (`AddHint(9, 0x83)`, whose body builds `T(a_iId, GetString(a_iString))`),
  it is copied into a pseudo before the call and stays in a saved
  register (`li r27,9` before the call, `stw r27` after it).

- **A global read once and reused after a call is `const`.** A file-scope
  `static TFLOAT s = DegreesToRadians(50.0f);` is loaded again after every
  call (`lfs f0,s` before each `Clip(f, -s, s)`), since a call may change
  it. Declared `static const TFLOAT` (it keeps its run-time initialiser and
  its `.sbss` slot), its reads are read-only memory: CSE reuses the first
  load after later calls, so the value and its negation stay in saved FPRs
  (`lfs f31,s; fneg f30,f31` once, `stfd f30`/`f31` in the prologue).
  Nicktoons Unite!'s AShockwave::Start (the frame grew to the
  original's size); the loop form is "`const` file-scope globals hoist out
  of loops" in loops_branches_sched.md.

<!-- archive: L2401-L2403 -->
- **A 2-word struct copied word by word (`lwz; stw; lwz; stw`) has a
  user-written member-wise `operator=`.** The implicit assignment of such a
  struct is a block copy (both loads, then both stores).

<!-- archive: L2404-L2409 -->
- **One zero register for stores of different widths means a chained
  assignment.** `a16 = 0; b32 = 0; c16 = 0;` loads 0 into one register for
  the halfword stores and another for the word store; `b32 = 0; a16 = c16
  = 0;` (or any chain mixing them) stores all three from one `li r0,0`
  (Nicktoons Unite!'s AMilkParticles::Unk11; three different chain orders
  give the same code).

## Findings from APhaseSoldier and ACamera's HUD elements

<!-- archive: L2449-L2452 -->
- **`delete m_pX` on a member rereads it:** `if (m_pX) { m_pX->Remove();
  delete m_pX; m_pX = 0; }` reloads `m_pX` and tests it again before the
  virtual destructor call (the call in between may have changed it). Copying
  the member into a local first tests it once.

<!-- archive: L2453-L2455 -->
- **`a[i]` in a loop with calls reloads the slot:** a `for (i = 0; i < 6;
  i++)` over a member array whose body makes calls loads `m_a[i]` again after
  each call; a local copy of the element loads it once.

<!-- archive: L2456-L2460 -->
- **A static aggregate with a non-constant member:** a function-local static
  POD struct with a brace initialiser that names a variable is built by the
  guarded initialiser as `memset(&s, 0, sizeof s)` then member stores. A
  `TFLOAT[4]` static with the same initialiser, or a class with a
  constructor, gives different code.

## Findings from the behaviour units (AGiantClam, AFleabotBoss, AWalker, ACrocker, AZombie)

<!-- archive: L2510-L2514 -->
- **CSE substitutes registers that hold the same constant:** after
  `if (iRoll == 1)`, storing `iRoll` may come out as a store of another
  register known to hold 1 (here the task variable, initialised to 1). Doing
  the other assignment first (`iTask = 0x55; m_iUnk128 = iRoll;`) keeps the
  store of `r3`.
- **A zero stored with a fresh `li r0,0` while a saved register already
  holds 0 (and a later store does use that register):** CSE's path ended
  between them. CSE reuses a constant's register only along one path of
  blocks; a label reached by two jumps ends the path, and so does an
  if/else that is still a jump over the else at CSE time (an if/else
  storing to a member in both arms, merged later by cross-jumping). In
  APropWaterCrater's property reader the three `TPString8` constructors
  share `r31 = 0` and the destructor of the last one reuses it, but the
  `m_pUnk20->m_iUnk38 = 0` store between them has its own `li r0`: a dead
  `oWaterName.GetString()` (or `if (!oWaterLevel) {}`, the permuter's) just
  before the store matches, because `GetString8`'s null test ends the path
  and its unused value is deleted after CSE. Dead code like that is a
  DUMMYLOCAL here, not written.

## Findings from ACrockerBehaviour, AAIDefaultSchedules and APlayerSchedule

<!-- archive: L2564-L2567 -->
- **A constant's address half in a saved register:** when the original loads
  `lis rN, const@ha` into a saved register right after an earlier call and
  uses it after a later call, name the constant as a `const` local at the top
  of the function (`const TFLOAT fLimit = 0.1f * 0.1f;`).

<!-- archive: L2568-L2570 -->
- **Separate pointer locals for separate tables:** two lists passed to many
  calls in turn are two locals (`pList`, `pHit`); one local reassigned gives
  one register fewer (r29-r31 instead of r28-r30).

<!-- archive: L2601-L2605 -->
- **`a_iCount > i` vs `i < a_iCount`:** with `i = 0` and a sum in another
  register holding 0, `i < n` compares that register with `n` (`cmpw
  rSum,rN`); `n > i` folds the 0 and compares `n` with an immediate
  (`cmpwi rN,0; ble`). Use the form whose compare matches (APickupUnlimitedPower
  `ARewardPickups::TakePickup`).

<!-- archive: L2606-L2616 -->
- **Base-pointer local read early, virtual calls on `this`:** in a class
  whose base sits at `this + 0x10`, the original sometimes computes
  `addi rB,this,16` in the first block, then calls virtuals by loading the
  vtable through `this` (`lwz r9,0x24(this)`) and adjusting with `rB`. That
  comes from `ANTCharEntity *pChar = this;` used for an early member read
  (`pChar->m_vTranslation`, `pChar->m_oComponents.GetMotor()`), with the
  later virtual calls written on `this`. Calling them on `pChar` loads the
  vtable through `pChar` (`lwz r9,0x14(rB)`); with no early `pChar` read the
  `addi` lands just before the first call (APlankton and ADoomsdayTrooper
  slot 25).

## A global read as a struct member is not moved above a pointer store

<!-- archive: L2618-L2626 -->
A load of a global scalar (`extern TINT g` or `static TINT g`) can be moved
above an earlier store through `this` (for example `m_p = new X(...);
m_p->F(g);` loads `g` before storing `m_p`, keeping the new pointer in a copy
`mr r0,r3`). If the same word is read as a member of a struct global
(`g_oColour.m_uiValue`), GCC 2.95 keeps the load after the store. A global
set at start-up from a struct temporary (`static TINT g = TColor(0xFFC4007F)
.m_uiValue;`) keeps the dynamic initialiser and gives the scalar read.


## Findings from TMatrix44

- **A constant loaded into its own register before a divide (`lfs f13,K;
  fdivs f11,f13,f1`) where yours reuses the result register (`lfs f11,K;
  fdivs f11,f11,f1`)** means the result is a variable shared by several
  blocks (a global pseudo), not one declared in the block: local-alloc only
  ties a dying input to the output when both are block-local. In
  `TMatrix44`'s matrix-to-quaternion, the trace case declares its own
  `fRoot`/`fScale` (tied) and the three diagonal cases share two variables
  declared after it (not tied). The z case there is written once and reached
  with a `goto` from the "x is largest" test, as the original's layout shows.

- **`addi rT, rP, OFF` then `OFF(rP)`, `4(rT)`, `8(rT)`:** the fields are
  read through a reference local (`const TVector3 &r = p->m_v;`); CSE folds
  only the first use back into `OFF(rP)`. `p->m_v.y` gives `OFF+4(rP)`.
  An `addi r3, r1, N; mr r4, r3` before `F(this, this, other)` is an inline
  member (`operator+=(a) { F(*this, a); }`): written as `m.F(m, other)` at
  the call site, `&m` gets hoisted into a saved register instead
  (`ASkinShaderHAL::Render`). A transposed 3x4 copy
  (`(k*16 + i*48) + base`) needs a 2D member, `s[i].m[k][j] = inv.m[j][k]`
  (GX `Mtx`, `TGXMatrix`).

## A value read again after a join, and range tests left as two compares

- **The original reads the same memory word twice in one condition (once
  before a branch join, once after it) and tests `c >= 9 && c <= 13` as two
  signed compares (`cmpwi 8; ble; cmpwi 0xd; ble`) instead of GCC's folded
  `addi -9; cmplwi 4`:** the test is a macro whose argument is evaluated at
  each use, called with an expression that reads memory (`iChar = peek()`).
  `fold` merges a range test only when both compares are on the same
  expression; separate reads (or calls) are not, so they stay two compares.
  CSE then merges the reads inside one block, and the read after the join
  is a real load. `(c) & 0xFF` gives the signed `cmpwi` of the original;
  `(TUINT8)(c)` gives `cmplwi` (TFileLexerUTF8::skipWhiteSpace,
  `LEXER_ISSPACE`).

## Indexed loads in straight-line code: one running index

- **Four copies of the same block over a table (`a[0]`, `a[1]`, ...)
  where the original uses indexed loads and stores (`lwzx r7,r17,r18`,
  `lfsx f0,r20,r29`, `stwx r0,r30,r26`) with `i * 16` and `i * 4` held in
  saved registers (`li r29,16; li r28,32; li r27,48; li r26,4 ...`):** the
  source used one running variable: `TINT i = 0; m_ap[i] = new A(...a[i]...);
  i++; m_ap[i] = new B(...a[i]...); i++; ...`. CSE knows each `i`, but the
  addresses stay base + register, and loop/CSE keep the scaled constants in
  registers (even reusing a copy loop's counter that ended at 0 for index
  0). Written with constant indices, every address folds into a
  displacement and the register allocation differs everywhere
  (AUpgradeListsPanel's constructor: 519 differing instructions to 0).
  APlasmaBackground's `Init` (three pictures, each `new`, a material lookup and
  `AddChildTail(m_apPicture[i])`) needs the same running index, and also
  one local per material (`pGradient`, `pCloud`, `pCloudAdditive`): one
  reused `pElement` leaves the original's saved registers all one higher
  (55 differing to 0). A swarm version that wrote `i = 0; ... i = 1;` was
  rejected as a constant holder; `i++` is the documented idiom.

- **Fields of a local vector written through a local reference
  (`TVector4 &rCentre = vCentre;`).** The stores go out as `stfs f,4(rN)`
  with `rN = r1 + offset` in a register (the first field as `offset(r1)`),
  and a later loop that reads the fields through the same reference reuses
  the stored values (`fmr f7,f12`) instead of reloading them; written to
  `vCentre` directly, every field is reloaded from `offset(r1)`. Both
  ANTWorldEntity culling overrides (`fn_7F08568C` 50 to 2 differing,
  ANTWorldEntityStaticMesh) have it. A 16-byte copy from `lwz r7,32(r9);
  addi r9,r9,32` (one folded offset) is a plain member at 0x20; the same
  row reached through `TTransformObject::m_Matrix.AsBasisVector4` of a
  second base class gives `addi r9,r9,16` twice, which means the pointer's
  type is wrong (it was `TModel`'s LOD 0 bounding sphere, through
  `TModel::GetLOD(0)`).

## `r0` or `r9` for an index: the base register's pointer flag

- **What decides it.** For a load `lwzx rD,rBase,rIdx`, regclass gives the
  index pseudo `GENERAL_REGS` (so local-alloc can hand it `r0`, first in
  the allocation order) when the base pseudo carries the "pointer" flag,
  and `BASE_REGS` (so `r9`, `r11`, ... never `r0`) when neither operand
  does (`record_address_regs`: two registers with no pointer split the
  cost between base and index). Values tied to the index through
  preferences (`subi rX,rY,1` feeding `slwi rIdx,rX,2`) follow it.
  `-dl` prints the flag at the end of each `Register N ...` line
  ("; pointer").
- **Where the flag comes from.** A user variable of pointer or reference
  type has it from its declaration. Any other pseudo gets it from
  `reg_scan` when its **first set in insn order** copies a pointer or adds
  a constant to one (`regclass.c`, `reg_scan_mark_refs`; the flag is never
  cleared). A pseudo made by GCSE (PRE's reaching register, a value shared
  by several later uses) is flagged by the first `reg_scan` after GCSE, so
  the flag follows the register the expression is written in after CSE.
- **The TRandom case.** The original's inlined `TRandom::RandRaw` keeps
  the count in `r9` (`subi r9,r11,1; ... slwi r9,r9,2; lwzx r0,r29,r9`)
  wherever `&m_pRandrsl` is shared from an earlier draw (`r29`), and in
  `r0` where it is formed afresh. With
  `TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;` every copy
  used `r0`: the shared base is `pRandom + 8`, and `pRandom` is a pointer
  user variable. Written as
  `TRandom &rRandom = ARandom::GetSingleton()->m_oRandom; TRandom *pRandom = &rRandom;`
  the reference binding computes the address into a plain temporary that
  CSE keeps for every use; that temporary (the singleton load plus 8) has
  no pointer flag, so the shared base has none either, while each inlined
  copy's own `this + 8` was flagged before CSE (through the user
  variable). That gave AParticleEmitterQuad `Unk7` (66 differing, now
  linked) and Unk7F2247B0 `Unk12` (22) exactly. Matched units whose
  original uses `r0` for the shared base (AParticleEmitRing, AFairy, the
  shields, ASoundManager) keep the plain pointer form.
- **Member arrays.** A member array indexed in place has `this + off` as
  its base, flagged through `this`, so its index can take `r0`. Read
  through an inline member function of a member object (`T2Array<T, N>`'s
  `operator[]`), the inline's `this` is the expression `this + off`, which
  goes into a temporary that never gets the flag; the index then takes
  `r9` (APropGeneratorMain's `T2Array` slots; see `inlines_calls_args.md`,
  "`T2Array::operator[]`").
- **Addresses held as integers.** A buffer walked through a `TUINT32`
  (`*(TUINT32 *)(uiSrc + i * 4)`) has no pointer flag either: the scaled
  index is the first operand of `lwzx` (`lwzx r0,r9,r5`) and takes `r9`,
  where a `TUINT8 *pSrc` gives `lwzx r9,r5,r0`. A byte load without a
  shift keeps the buffer first (`lbzx r0,r5,r9`). TTextureResourceHAL's mipmap
  builder (`GenerateMips`) matched this way.
- **A pointer to a member byte array:** when the original reads the first
  byte at the full offset (`lbz r0,0x24(r9)`), then makes the array's
  address (`addi r9,r9,0x24`) and reads the others from it (`lbz r11,1(r9)`),
  the source took a pointer to the array first (`const TUINT8 *pColour =
  p->m_aucDest0;` then `pColour[0..2]`). Indexing the member each time folds
  every offset into the loads (LoadLighting `fn_7F057650`, with
  `m.SetBasisVector4(i, v)` instead of `m.AsBasisVector4(i) = v`, which
  kept `&v` in a saved register across the `Normalise` call).

- **`mr. rP, rQ` (copy and null test in one) after a load into `rQ`:
  something must sit between the load and the copy.** When `p = q;` comes
  right after `q`'s load and `p` lives longer than `q`, CSE (cse.c,
  "special handling for (set REG0 REG1)") swaps them: the load goes into
  `p` and `q` becomes the copy (`lwz r11; mr r30,r11; cmpwi r11,0`). Any
  real insn in between stops the swap, and `p = q; if (p)` then combines
  into `mr.`. TSceneObject's child walkers match with `TResource *pFirst =
  Child(); TResource *pNext = TNULL; for (TResource *p = pFirst; p !=
  TNULL; p = pNext)`: the dead `pNext = TNULL` (removed later by flow) is
  the insn in between. Testing `pFirst` itself (`if (pFirst) { p = pFirst;
  do ... }`) gives `cmpwi; beq; mr` instead.

- **A four-word struct copy in rotated registers (`r11, r10, r0, r9`
  instead of `r0, r9, r11, r10`) before a call: read the call's object
  into a local first.** The local allocator gives the copy's four words
  registers in order of priority, which is higher for a shorter life
  counted in insns after the first scheduling pass. With
  `ACollisionManager2 *pCollision = ACollisionManager2::ms_pSingleton;` before the
  copied vector's declaration, the `pCollision -> r3` move for the call
  lands between the loads of words 1 and 2, so words 2 and 3 live one insn
  shorter and are allocated first. The move itself is deleted later
  (`pCollision` gets `r3`), and the load goes straight into `r3` as with
  `ms_pSingleton->Call(...)`, so nothing in the final code shows the local
  (`AProjectileWaterCannon::HitPlayersNearby`). With `r10, r11, r0, r9` (words
  0 and 1 swapped as well), a second argument read into a local before it
  (`void *pFilter = m_pUnk20;`) adds another deleted move between the loads
  of words 0 and 1 (`AMiniFleabot::StartShockwave`; `APropBomb` needed only
  the filter local).

- **A constant's `lis` for a later loop sits in an early block in the
  original: a dead initialiser with that constant.** GCSE's PRE makes a
  loop's `lis rN, K@ha` redundant by copying the high part from the first
  block that already computes it ("PRE/HOIST: end of bb N, copying
  expression" in the `-dG` dump), and that copy lives in a saved register
  until the loop. When the original's `lis r22, K@ha` sits in a block
  before any use of `K` in this source, the original computed `K` there
  in code that later died: in `APlanktonShockwave::Update`,
  `TFLOAT fAlpha = 0.0f;` before an `if`/`else` that assigns `fAlpha` on
  both paths (flow deletes the dead load later; the `lis` copy stays).

- **A member vector's copy with its x word in the fourth register
  (`r10, r0, r9, r11` for x, y, z, w) and the loads in x, y, z, w order:
  copy it through a const reference.** `const TVector4 &rPos = m_vPos;
  TVector4 v(rPos);` instead of `TVector4 v(m_vPos);` (copy-init,
  assignment and `Set` give `r0, r9, r11, r10` with the stores scheduled
  w, y, x, z). `AProjectilePopperMine::HitCharactersNearby`'s shield branch.
- **`fneg f10,f30; ...; fmr f28,f10` where we get one `fneg f28,f30`:**
  the original negates the same value again later (here inside a loop)
  instead of keeping a variable: GCSE finds the later `-x` redundant and
  copies the first result into a new register right after it is made.
  `if (!(d >= -r)) return 0; ... for (...) if (e < -r) continue;`
  matched; `TFLOAT fNegR = -r;` used in both places, declared before or
  after the first test, gave the single `fneg` (TMath::SweptSphereVsTriangle).
- **A value the original works out again right after a call, with the
  same loads and multiply-adds, where we keep it in a saved register:**
  the source wrote the expression twice, usually one inline getter called
  twice (`TPlane::GetDistance(point)` before the `sqrt` call and again in
  the circle centre after it). A local holding the value gives the saved
  register (TMath::SweptSphereVsTriangle).
- **`v.Negate3(v)` (OpenBarnyard's `Set(-v.x, -v.y, -v.z, v.w)`) on its
  own vector versus `v.Negate3()` (`x = -x; y = -y; z = -z;`):** the first
  reads all three components before it writes, so the negated values stay
  in registers for a following `a + v` and the stores back to `v` are
  scheduled last; the second interleaves loads and stores. The vertex hit
  of TMath::SweptSphereVsTriangle matched only with `Negate3(v)`.
- **A copy into a local vector whose address is already in a saved
  register (a call took `&v` earlier in the loop):** `v = m.AsBasisVector4(i);`
  stores words 1 to 3 through a copy of that register (`mr r26, r30`, one
  more saved register per local); the original's all-`r1` stores
  (`stw r8, 0x40(r1)` ... `stw r11, 0x4c(r1)`) and no copies came from the
  getter `m.GetBasisVector4(i, v)` (`a_rOut = AsBasisVector4(i)`), and the
  writes back from `SetBasisVector4` (AParticleEmitter FaceCamera, 139 to
  40 differing instructions, the rest frame offsets).
- **Which of two registers holding one member array's address is the
  copy (`addi r30,r27,0x64; mr r29,r30` against `addi r29,...; mr r30,r29`):**
  a pointer local made first (`Entry *pEntries = m_aEntries.GetArray();`)
  for an inner loop, beside `m_aEntries[i]` through `T2Array::operator[]`
  later, is the register set by the `addi` and the array's `this` the copy.
  The original's order came from indexing `m_aEntries[j]` in the inner
  loop too, with no pointer local (Unk7F218EAC `fn_7F219108`).
- **The reverse of one local for two results: two lookups in one
  pointer local swap two saved registers.** `pEntry = Find(a); ...
  pEntry = Find(b); ...` makes one long-lived pseudo, which the allocator
  ranks below a shorter-lived one (here `pBlock`) and gives the lower
  register (`r28` for the entry, `r29` for `pBlock`, the original the other
  way round). A second local for the second lookup
  (`T2GUITextureSection *pKeyEntry = ...`) gave the original's order
  (AHudWeaponIcon `fn_7F20CD9C`, 23 differing to 4; the last 4 were the
  owner's store, written before the black colour's).
- **A permuter result that takes a local's address for nothing
  (`new_var = &pSection;`) means that local's pseudo should be numbered
  later.** Taking `&x` makes `put_var_into_stack` replace x's register with
  an `ADDRESSOF` of a new pseudo, and `purge_addressof` later turns it back
  into that new, higher-numbered register, for every use of x. Where
  priorities tie, local-alloc and global-alloc then rank x after the
  pseudos made before that point, which shifts a whole run of saved
  registers by one. Look for the natural source that makes the pseudo
  late: a second local for a later lookup (above), or an inline member
  call in place of a hand-expanded body on a reused local (each inlined
  `this` is a new pseudo): AWalkBarHudElement `OnAttach` (`fn_7F01795C`, every
  saved register one too low) matched with `m_pUnk94->RemoveFromParent();`
  for `pElement = m_pUnk94; pElement->Detach(); pElement->m_pParent =
  TNULL;` (four times) and the two "WalkerBar" lookups in their own
  pointer local.

- **`andi. rX, rC, 0xff00` on a 16-bit character where ours has
  `rlwinm rX, rC, 0, 16, 23; cmpwi rX, 0`:** the test `(c & 0xFF00) == 0`
  was written on a `TWCHAR` read straight from memory (`IS_SPACE(*p)`), so
  the front end narrows the `&` to a halfword operation, which combine can
  no longer turn into the record form. Read the character into a `TWCHAR`
  local first (`while ((wc = *p) != 0 && IS_SPACE(wc) && wc != '\n')`,
  `wc = *p; if (wc == '\n') ...; if (IS_SPACE(wc)) ...`): the local is
  promoted to a word, the `&` stays a word `and`, and `andi.` comes back
  (T2GUIFont's wrapped-text functions, 88 -> 91.5% and 94.7 -> 96.5%).

- **A value loaded for a test and reused after the test's branches
  (`lwz r9,4(r8); mr r10,r9` ... `lwz r0,8(r10)`) where ours reloads it:**
  two inline member calls on the same member object (`m_oList.IsEmpty()`,
  then `m_oList.RemoveHead()`) each copy the object's address into their
  own `this` pseudo. GCSE's copy propagation replaces the copy only in
  other blocks, so the two loads keep different address registers and the
  second isn't removed. Call both through one reference local
  (`TNodeList<T> &rList = m_oList; while (!rList.IsEmpty())
  rList.RemoveHead();`): a reference is a user variable, so the inlines use
  it directly and GCSE reuses the first load (`AParticleManager::Shutdown`).

- **An offset-0 store through `base+K` (`stw r30,116(r28)`) where the
  original stores through the pointer's own register (`stw r30,0(r31)`):**
  CSE's `find_best_addr` replaces a plain-register address by an
  equivalent `(plus reg const)` from the same value class (rs6000's
  `ADDRESS_COST` is 0, and the tie goes to the costlier expression), so a
  pointer set in the same extended basic block as `p = &obj->m_Member`
  loses its offset-0 store to `obj+K`. Setting the pointer earlier, before
  a loop that ends the block, keeps CSE from knowing what it holds there.
  If the original also reuses that saved register later for an unrelated
  pointer that doesn't live across a call, the source reused the variable
  (`TMemory::CreateMemBlockInPlace`: `pHole` set before the free-list loop,
  later reassigned to the block's last node).
- **Two saved registers swapped between a reassigned parameter and another
  local, and the original computes an intermediate straight into the
  parameter's register (`clrrwi r28,r0,2; subf r28,r27,r28`):** write the
  assignment as two statements on the parameter (`a_uiSize = (p + a_uiSize)
  & ~3; a_uiSize -= base;`). The extra set gives it the priority order the
  original has, and the intermediate lives in it.

## Findings from AGUIDisplayContext's tiled draw and TMath

- **A sum passed in a register to the first call and a copy of it
  (`fmr`) used by the loop after it:** the source assigned the difference
  first and the sum second (`fX1 = fX + fWidth - (TFLOAT)iRight; fX2 = fX +
  fWidth;`). CSE keeps `fX + fWidth` in a temporary, gives the first call
  the temporary and copies it into `fX2` for the loop. `fX2 = fX + fWidth;
  fX1 = fX2 - (TFLOAT)iRight;` puts the sum straight into `fX2` (no copy,
  every later register shifts). Seen 4 times in
  `AGUIDisplayContext::DrawPartialTiledSection` (1264 -> 330 differing).
- **A parameter copied into another register in one branch only (`mr
  r22,r29` after a subtraction that still reads the parameter):** a new
  local set from the parameter after its first use (`iNumX = (a_iWidth -
  a_iOffsetX) / uiWidth; iLeft = a_iOffsetX; iRight = ... - iLeft;`, `iLeft
  = 0` in the other branch). Setting the local first, or using the
  parameter throughout, gives other registers.
- **A pointer field kept in a saved register here, re-read from its owner
  in the original (`lwz r4,8(r24)` before the later call):** don't cache
  it in a local; test and pass `pTexture->m_pMaterial` each time.
- **Two struct copies (`lwz`/`stw` words) where the original copies both
  before modifying either:** declare both copies first (`TVector3 a = p;
  TVector3 b = q; a -= s; b -= s;`). Copy-then-modify for each in turn
  orders the stores the other way (TMath `DistancePointToLineSq`, 27
  differing -> 0).

## Findings from TGUIWindow, AInputMapManager and the effect loader

- **Which register a later `= 0` store uses (CSE's zero source):** CSE
  puts every register known to hold 0 in one class and rewrites a later
  zero store to the class's first register. A register joins as first
  only if it was set before the current block (or lives past its end)
  and its last use comes after the current first's last use
  (`make_regs_eqv` in `cse.c`). So the zero source follows which zero
  local is set first and lives longest, and a register known to be 0
  from a branch (`if (!pWidget)`, an `!=` result on its false path)
  counts too.
  - `li r31,0` before a call, used later for a copied string's
    `m_pPtr = 0` (`AInputMapManager::GetCommandLocalisedName`): the
    source has a result local that starts at TNULL (`const TWCHAR
    *pwszName = TNULL;`), is set from the command when found and is
    written out on both paths. Without it the copy gets its own `li r0,0`.
    The permuter found the same thing with a dummy `int` holding 0.
  - A `!=` result's register (`li r29,1 ... li r29,0`) used for the
    material's `TPString8` and `TNULL` stores, and the texture pointer's
    `li r26,0` kept separate (`AParticleManager::ReadLibrary`): declare
    `pTexture = TNULL` after the other `TNULL` local, so the `!=` result
    is still the first register in the class when the stores are seen.
- **A loop's list node kept in a saved register (`mr r30,r4` in the
  loop test, `addi r23,r30,0xc` in the body):** take a pointer from the
  iterator at the top of the body (`PProperty *pProperty = it;`) and use
  it instead of `it->`, which reloads the iterator from the stack after
  every call. Read each name right before the lookup that uses it
  (master name, master lookup, slave name, slave lookup) as the original
  does.
- **The first call's result in a saved register though it is used only
  once (`mr. r31,r3`, then `mr r3,r31`):** the source reused that
  variable later, where it has to survive calls. One `const
  PPropertyValue *pValue` for the optional property and then for each
  list entry's value (`pValue = &pProperty->GetValue();`) puts both in
  r31 (`TGUIWindow::DeserialiseStateSlaves`, 266 differing -> 0).

## `lhz rA; clrlwi rB, rA, 16` before a test against 0

- **The original loads a `TUINT16` member once, tests a zero-extended
  copy (`clrlwi rB, rA, 16; cmpwi rB, 0`) and stores the raw register
  elsewhere (`sth rA`):** the source read the member each time
  (`if (m_usMax == 0) ... case 0: m_usCount = m_usMax;`). CSE merges the
  reads into one `HImode` value that several insns use, so combine can't
  fold the zero-extend into the load. A `TUINT16 usMax = m_usMax;` local
  gives one `lhz` straight into the tested register and no `clrlwi`
  (ASplashParticles `Unk13`).
- **A flag test (`cmpwi rX, 0; beq`) after an `if`/`else` that the
  original doesn't have:** the source left the loop with `continue` in
  the branch that set the flag (`if (!bRespawn) { ...; continue; }`), not
  `bMove = TFALSE` and `if (bMove)` (same function).

## Index locals passed by reference and read back narrowed (TSkeletonInstance::UpdateState)

- **The original reads an address-taken `TINT` straight off the stack
  (`lhz r9, 0xc2(r1)`) and recomputes its address before each call
  (`addi r5, r1, 0xc0`), where ours keeps `&x` in a saved register and
  reads `lhz r9, 2(r17)`:** the source read the whole value and narrowed
  it afterwards, through an inline taking `TINT`
  (`Key *GetKey(TINT a_iIndex) { return &m_aKeys[(TUINT16)a_iIndex]; }`,
  called as `pSeqBone->GetKey(iLerpFromIndex)`). A narrowing read in place
  (`m_aKeys[(TUINT16)iLerpFromIndex]`) is expanded from the variable's
  `(mem (addressof))`, so it shares the address pseudo with the call
  argument; that pseudo then lives long enough for loop.c to hoist it.
  A whole read becomes a plain stack load after `purge_addressof`, and
  combine narrows it to `lhz` at +2. (A `TINT[2]` array also keeps the
  values in memory, but reads through the array's base register.)
- **An iterator object (a class with a destructor, so in memory) read
  through `it->` after a call is reloaded from its stack slot; the
  original keeping the node in one saved register across the calls
  (`lwz r30, 0x78(r1)` once, `lfs f13, 0x1c(r30)` after the call) read it
  into a pointer first:** `TAnimation *pAnim = it;` at the top of the
  loop body, `it` still used for `it == itBaseBegin` and `++it`.
- **A pointer computed from a base that dies there gets the base's
  saved register here (`lwz r30, 28(r15)`, `add r30, r30, r0`), but the
  original loads the base into `r0` and puts the result in another saved
  register (`lwz r0, 0x1c(r15)`, `add r31, r0, r9`):** local-alloc ties
  a dying source with the register an insn sets only when both are local
  to one basic block (`combine_regs` refuses a set register whose
  `reg_qty` isn't -2). The original's variable was declared once at the
  top of the function, C style, and assigned in both of the function's
  loops, so it spans blocks and global-alloc places it. In UpdateState,
  declaring every per-loop local that way (sequence, sequence bone, key
  pointers, the animation pointer, the lerp progress, the four
  key-library pointers) took the function from 124 differing
  instructions to a match. `tools/varmerge.py` tries the same for names
  sibling blocks declare.

## `(this + index) + offset` for a float stored in a member array

Storing a float of `this->m_a[i]` normally hoists `this + offset` and adds
the index (`stfsx`). GCC's `expand_assignment` does that only when the
element's alignment equals the float's (32 bits). With 16-aligned elements it
forms `(this + i * size) + offset` and folds the offset into the store. A
plain `aligned(16)` `TVector4` array isn't enough (the vector copy before it
still goes through `this + offset`): the element has to be a struct that
holds the vector (APlankton::PostCreate, `Floorway`).

## A constructor's or destructor's `this` in a saved register: a wrapped object

A local at the bottom of the frame normally gets its out-of-line constructor
or destructor called with `addi r3, r1, 8`: its address is the bare frame
register, which GCC never copies. When the original has `mr r3, rN` there (rN
set early to `r1 + 8` and used for other calls too), the call comes from an
inlined constructor or destructor of a type that holds or derives from the
class: the inline's `this` is a pseudo. `struct Events { List m_oList; };`
with the implicit destructor gives it (AAnimatableObject fn_7F0206E8,
fn_7F0210AC), and so does `struct D : public Entry {}` for a temporary
`D()` (Unk7F0A8010 fn_7F0A8644). The destructor call's r4 tells which: 2 for
a member, 0 for a base.

## A local that starts at 0 and is set again before anything reads it

The first zero leaves no instruction, but it changes what the compiler does
later. Three signs that the original had one:

- **A counter starts as a copy of a register known to be 0** (`mr r6, r24`
  where this build has `li r6, 0`): `TINT i = 0; for (i = 0; ...)`. CSE turns
  the second set into `i = i`, sees that `i` isn't the head of its class and
  uses the head instead (cse.c, "In general, it is good to have a SET with
  SET_SRC == SET_DEST"). AAINetwork fn_7F1AE040, AAIPathFinder's
  PathFindLocal_Imp (`AAIWaypointFillFlags`).
- **An address is formed inside a loop on every pass** (`addi r30, r1, 24`)
  where this build moves it out: loop.c only moves a register that is set
  once. TSkeleton fn_7F2A247C.
- **An unused 8-byte gap in the frame and 0.0f's `lis` hoisted into a saved
  register**, in a function with a float set to 0.0f before its loop:
  Unk7F2247B0's Unk14 (any of three floats).

It is a value nothing uses, so it is written only as a marked `DEADSTORE`
(CLAUDE.md): the comment names the other variables that match as well.
`tools/mutate.py` (`twice`, `zero`) tries it.

## `if (A || B) X` or two `if`s with the same X

`if (A) X else if (B) X` compiles to the same instructions as `if (A || B) X`
when jump2 merges the copies, but that happens after registers are chosen:
the values X uses have more references, so they rank higher for the saved
registers. In AAIPathFinder's PathFindLocal_Imp this alone put the last 50
registers right. `tools/regprio.py SRC FUNC` shows the ranking (two rows
within a few percent of each other are the ones to look at);
`tools/mutate.py`'s `orsplit` tries the split.

## A fresh `li rN, 0` right after a pooled string: `TPString8 strName(TNULL);`

When the original loads a new 0 for a store (or for a destructor) where this
build reuses the zero of an earlier `TPString8 strName;`, the string was
built from an explicit null: `TPString8 strName(TNULL);`. That constructor
goes through TRef's pointer constructor, whose test of the pointer is folded
away but still ends CSE's path, so nothing after it shares the old zero. In a
class, it is `m_strName(TNULL)` in the constructor's initialiser list. Four
functions matched with it at once, one from 377 differing instructions
(`AParticleManager::GetBlendMode`, once fn_7F21E01C, APropWaterCrater, AEnemyTrigger, APropShakable). An
empty loop or a test that does nothing at the same place gives the same code:
when `tools/emptyloop.py` points at such a place, look for an inline
constructor or setter that takes a null first.

## Findings of 2026-12-24 (the last near misses)

- **CSE reads through whichever copy of a pointer is used last.** After
  `q = p`, GCC keeps one of the two as the register it uses for both: `q` when
  it lives past the block and its last use in the text comes after `p`'s last
  use, else `p`. So the register a load goes through tells which variable is
  used later. AGUITextureFactory's `LoadPNM` reads `0(r4)` and `1(r4)` and
  keeps the start in r29: `const TUINT8 *p = a_pData;`, reads through `p`,
  `p += 2`, and `p` is used after the last `p - a_pData`. With a separate start
  pointer and `a_pData` moved along, 120 forms stayed 5 off. The same rule
  leaves a tested pointer and its copy apart (AInputMap's `FindLast`).
- **A base-class pointer (`ANTCharEntity *pChar = this;`) with calls on `this`
  after it.** `this + 0x10` is worked out again for each call, and GCSE keeps it
  in a temporary. If `pChar` is used after the calls, the temporary and `pChar`
  need two registers (one `mr` more). Declared in a block that ends before the
  calls, with a second `pChar` for a later use, they share one
  (AEnemy::OnDeath: 13 differing to 0, with the next rule).
- **A fresh `li rN,0` and a vtable pointer in r9 again right after a small
  `if`/`else`:** both branches held the same trailing stores. GCC merges them
  after register allocation, and the label that is left ends CSE's path, so
  nothing after it shares the earlier zero. Writing the common store once after
  the `if` keeps the path going. `if (state == 2) { a = -0xB1; b->c = 0; } else {
  a = 0x40; b->c = 0; }` (AEnemy::OnDeath).
- **The same registers for a value in every copy of an inlined block** (f8, f0,
  f11, f28, f26 for the texture coordinates of all five triangles in
  AGUIDisplayContext::DrawTexturePie): the value is a variable of the whole
  function, set through reference parameters or in a macro. An inline's own
  locals get new registers in each copy. Constants loaded into two of those
  registers far above the first use are their starting values: a starting value
  shows in the code when the constant is used again before the variable is set.
- `x = f(); x += y;` has one more instruction than `x = f() + y;` until
  combine, which renumbers GCSE's temporaries: worth a try when only
  registers of shared addresses differ.
- **`x = 0; x += y;` compiles to `x = y;` but not with the same registers.**
  The dropped store takes r0 before flow removes it, so a value stored to a
  global moves from r0 to r11 and the next one to r9
  (AParticleManager::SetLimits: `g_iMaxFreeParticleMeshes = 0;
  g_iMaxFreeParticleMeshes += m_oListD68.Count();`). When only a dead store
  makes a function match, try this before anything else: nothing in it is unused.
- **Two pointers loaded one after the other, r11 then r9 (we get r9 then r11):**
  the first one lives longer when registers are given out. A store that puts
  back what is there does it (it goes away only after that); so does anything
  between its load and its use (ACameraController::StartInstruction).
- **`mr r28,r3` and later `cmpwi r28,0` in one block (we get `mr. r28,r3`):**
  the value was tested by an inline yes/no function inside a `?:`
  (`IsFirstLevel(iLevel) ? a[i] : b[i]`). Its result keeps a block edge until
  combine, which can't merge across it (AWeaponGhostWail::Update). The other
  source of this pair: the value was set in both arms of an `if`.
- **A loop over a constant table with one step pointer and a countdown, its
  address set up after the other loop addresses:** `table[i].field` where the
  table is a class with `operator[] const` (T2Array's way). A plain array gives
  a second base register and a compare of the pointer; a pointer stepped by hand
  sets the address up first.
