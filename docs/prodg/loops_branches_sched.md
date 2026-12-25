# ProDG notes: Loops, branches, switches, and instruction scheduling

Split verbatim from [`docs/archive/prodg_notes.md`](../archive/prodg_notes.md). See [`INDEX.md`](INDEX.md) for the full topic/rule map.

## Codegen, scheduling, and matching idioms

<!-- archive: L377-L383 -->
- **`const` on an extern float moves its load:** the scheduler places a load
  of an `extern const TFLOAT` differently from the same load of a non-const
  `extern TFLOAT`. In AShieldVlad::Raise the non-const declaration
  hoisted the `lfs` above an unrelated store; `const` put it after the store,
  as in the original. When an sdata2 float load is one slot off, try the
  other qualifier.

<!-- archive: L401-L404 -->
- **Duplicate branch bodies are merged:** `if (s == -1) X; else if (s == -2)
  Y; else if (s == -3) X;` compiles to one copy of X that the `-1` test
  jumps into (cross-jumping), keeping the tests in source order. A `switch`
  with the same cases builds a compare tree instead.

<!-- archive: L418-L421 -->
- **Store scheduling:** ProDG's scheduler reorders independent stores, so source
  order doesn't always match emitted order (try permuting adjacent stores). A
  store overwritten later in the function is scheduled first — preserve
  "redundant" stores seen in the original.

<!-- archive: L429-L431 -->
- **A loop index in its own variable:** `for (TINT i = 0; ...)` per loop, not
  one `TINT i` shared by all loops, gives the original's register numbers for
  the index and the byte-offset induction variable (`r28`/`r29`).
  The reverse happens too: `ACameraController::FindCameras` (fn_7F071978) matched
  only with `TINT n;` declared at the top of the block, next to `TINT j;`, and
  used by two `for (n = 0; ...)` loops. With `for (TINT n = 0; ...)` the
  copy of `n + 1` and the area pointer computed in the loop body swapped
  `r25`/`r26`. When the only difference is two registers swapped between a
  loop's counter and a value in its body, try both places for the counter.
  A nest of loops can need the whole C-style block: `TTextureResourceHAL::
  TileData16` matched only with all four counters declared first, then
  the source and destination pointers, the row pointer and the two sizes
  (`decomp-permuter` found it through dummy declarations; the real
  variables in that order give the same pseudo numbers).

<!-- archive: L432-L434 -->
- **`switch` over `if`/`else if` on small constants:** `cmpwi; beq; cmpwi; beq;
  b` is a `switch` (also when the cases leave a variable unassigned); `if`
  chains lay the blocks out differently (`AGUIMenuSlider::Step`).

<!-- archive: L442-L447 -->
- **Cross-jumping (tail merging):** Identical exits are merged *after*
  scheduling, which schedules differently from a single shared exit. If the
  original jumps into the middle of a `delete p; return 0;` tail with odd
  instruction scheduling before the branch, write separate `if (...) { ...;
  delete p; return 0; }` exits rather than combining conditions. (`m2c` cannot
  show this.)
  The merged tail is a block of its own, so the scheduler can't mix it with
  the code after it: when the original keeps one store in source order ahead
  of a later one (`lfs; stfs; stw` where the build gives `stw; lfs; stfs`),
  try writing the first store at the end of each branch of the `if`/`else`
  and the rest after it (ANTCharEntity `fn_7F07A5C4`, `m_fUnk160 = 0.0f`).

<!-- archive: L448-L454 -->
- **Cases that share one call in a block order fallthrough can't give:**
  when the original has a single call site reached from a case placed
  *before* another case (a `b` over it into the shared block) and from a
  case that jumps into the middle of that block, write labels (`goto check;`
  / `goto change;`). Three copies of the same `if (f()) g(a, 0); return;` tail
  are not cross-jumped into one (85 instructions against 69); the labels
  match exactly (AWalkerSchedule `UpdateTask`).

<!-- archive: L465-L469 -->
- **Order of independent statements:** When several outputs read the same
  inputs (matrix rotations, swaps), the order of the assignments decides the
  register allocation even though the scheduler interleaves them. Try
  alternating the statements of the two outputs (`m21 =`, `m31 =`, `m22 =`,
  `m32 =` ...) and loading swap pairs together (`f12 = m_f12; f21 = m_f21;`).

<!-- archive: L484-L488 -->
- **Switch trees and explicit cases:** cases that only `return` the default's
  value still count in GCC's balanced compare tree. A run of adjacent ones
  (`case A: case B: ... return TFALSE;`) becomes one range node that counts
  twice, which moves the split point; at a leaf whose lower bound is already
  known it is tested with a single `cmpwi` (PPropertyWriter::PutToken).

<!-- archive: L489-L494 -->
- **Case labels on `default:` are dropped:** `case 2: case 400: default:`
  compiles as if the cases were not there. When the original tests values
  whose branch lands in the default's code anyway (`cmpwi r29, -0x7d0;
  b .L_default`), those cases had their own body, identical to the
  default's; cross-jumping merges the two bodies afterwards, but the compares
  stay (the message box's `SetText` in game/AMessageBoxHudElement.cpp).

<!-- archive: L515-L522 -->
- **Float tests in `&&`/`||` chains:** a test that branches *to the body*
  uses its own sense (`a < b` gives `blt`, `a >= b` gives `cror un, eq, gt;
  bso`), but a test that branches *past the body* is the naive opposite
  (`a < b` gives `bge`, `a >= b` gives `cror so, eq, gt; bns`). To get `blt`
  (or `cror un, eq, gt; bso`) to the skip label, write the negation:
  `if (!(fHit < -eps || fHit >= fMax)) { ... } else ...` (TMath's
  `SweptSphereVsTriangle`). The block order of nested `if`/`else` follows
  the source.

<!-- archive: L537-L540 -->
- **Comparison operand order & `?:` vs `if`:** `a > b` and `b < a` produce
  opposite `cmpw` operand orders. When a branch loads or calls something, an
  early `if (...) return ...;` can compile differently from `?:`, and vice versa
  (`return cond ? x : TFALSE;` vs `if` changes register allocation).

<!-- archive: L547-L550 -->
- **Two-case `switch` vs a balanced tree:** `switch (x) { case 0: ...; case 1:
  ...; }` compiles to `mr.; beq; cmpwi 1; beq`. The original's
  `cmpwi 1; beq; bgt; cmpwi 0; bne` came from a third, empty case
  (`case TSEEK_END: break;`, `toshi/TNativeFile_GC.cpp`).

<!-- archive: L551-L556 -->
- **Two answers with the same code:** `if (x == 0 || x == 1)` gives a range
  test (`cmplwi 1; bgt`) and `case 0: case 1:` a two-sided one (`cmpwi 1;
  bgt; cmpwi 0; blt`). The original's `cmpwi 0; beq A; cmpwi 1; bne end`
  with one body came from two cases each with its own copy of the body:
  cross-jumping merges them (`AQuestionDialogState::OnUpdate`, as in
  `AMainMenuDialogState::OnUpdate`).

<!-- archive: L588-L591 -->
- **`const` file-scope globals hoist out of loops:** a global made `const` (it
  can still have a dynamic initialiser) has its loads hoisted into the loop
  preheader (`lwz r26, lbl_..` before the loop); a non-const one is reloaded
  each iteration.

<!-- archive: L598-L604 -->
- **`switch` shape follows the case set and the source order:** the compare
  tree is balanced over the case values, so a trailing `case 4:` that only
  falls into `default` changes the tree (`GetCharacterTitle`: values 0..3 plus 4
  compile to `cmpwi 2; beq; bgt; cmpwi 0; cmpwi 1`, not a tree rooted at 1).
  The case bodies are emitted in source order, so reorder them to match the
  original's address order (`AWeaponUpgradeList::Tick`: 0, 2, 5, 3, 1, then `case 4:
  break;`).

<!-- archive: L605-L611 -->
- **Range tests that keep their constants are a `switch`.** A switch over
  case ranges emits `cmpwi hi; bgt default; cmpwi lo; blt default` and
  `cmpwi lo; bge` with the source constants. An `if` with `a <= hi && a >= lo`
  folds into `addi; cmplwi`, and `a < lo` becomes `cmpwi lo-1; bgt`. When
  one case body sits right after its own range test, with more of the
  compare tree after it, that case is the first in the source
  (APropBreakable `HandleMessage`: cases 0x88-0x8A, 0x1A-0x1C, 0x6A-0x6C).

<!-- archive: L615-L617 -->
- **Loops:** `for (j = a; j <= a + 1 && j < n; j++)` gets the original's
  rotated loop (test before the loop, constants hoisted into callee-saved
  registers); a `do { } while` with the same test does not.

<!-- archive: L756-L771 -->
- **Loop-invariant motion is a size test; `tools/loopdump.sh` shows it.**
  When a constant is computed once before a loop here and at each use in
  the original (or the other way round), run `tools/loopdump.sh SRC FUNC`:
  it compiles with `-dL` and prints each loop's "real insns" and, for each
  invariant, "moved" or "not desirable". GCC 2.95's `loop.c` moves an
  invariant only if `threshold * savings * lifetime >= insns in the loop`,
  where `threshold` is about 70-74 for a loop with calls (measured below)
  and `lifetime` is 1 for a string address's high half used once. At -O2
  the loop pass runs twice (`-frerun-loop-opt`), and the second pass
  decides again with the smaller loop CSE leaves: `TFile::SimplifyPath`'s
  `"./"` is "not desirable" at 75 insns in pass 1 and moved at 70 in pass
  2, while the original leaves it in the loop (with `-fno-rerun-loop-opt`
  the function matches, but per-file flags are not allowed). So the
  original's loop is a few RTL insns bigger at that point; the
  OpenBarnyard/OpenJPOG body, repeated `Length()` calls and separate loop
  variables all still give 70. The fix was a duplicated call: the
  truncation written as nested `if`s, with `strResult.Truncate(iResultLength)`
  in both `else` branches instead of one `if (a && (x = f()) >= b) ... else`,
  counts 74 at pass 2 (the `"./"` stays in the loop), and the final jump
  pass cross-jumps the two identical calls into one, so the code is the
  original's. Two identical calls in sibling branches are invisible in
  the output but not to the loop pass.
- **A loop `loopdump.sh` calls "phony" gets no invariant motion and no
  strength reduction at all.** GCSE's PRE moves a partially redundant
  address (here `&pNode->m_oLinks`, computed in the `Size()` test and in the
  body's `At(i)`) onto the loop's entry edge, and the insn lands after the
  `LOOP_BEG` note, before the jump to the test; `loop.c` then rejects the
  loop ("Loop from N to M is phony"). When the original hoists invariants
  and strength-reduces an index that ours leaves in the loop, check for
  "phony": a reference made before the loop
  (`T2DynamicVector<AAILink *> &rLinks = pNode->m_oLinks;` then
  `rLinks.Size()`, `rLinks.At(i)`) fixed AAINetworkCreationState's
  `fn_7F1B4050` (176 differing to 0).
- **Each invariant moved lowers the threshold for the next one.** `loop.c`'s
  `move_movables` subtracts 3 from `threshold` after every move ("the more
  regs we move, the less we like moving them") and walks the invariants in
  insn order. So of two constants with the same savings and lifetime, the
  one whose load comes first in the loop body is moved out of an outer loop
  and the other is left in the inner preheader. `APropInteractable`'s
  `fn_7F1670AC` moves `1.5f` (first in the body) out of both loops where the
  original moves `GetFloat`'s scale; writing the scale first in `GetFloat`
  or `1.5f * x` doesn't change the RTL order (`fold` puts constants second).
- **A local set to a constant before an `if` and read inside it adds a
  real insn to the loop.** CSE leaves the register in the store's address;
  GCSE's constant propagation then replaces it, so the set stays in the
  loop, dead, until flow deletes it after the loop pass. With literal
  constants the loop is one insn smaller. In AModelLoader's `fn_7F060754`
  and `fn_7F06095C` (12 differing), `TINT iStage = 0; TINT iNumTextures = 1;`
  before `if (pMaterial == TNULL) { ... SetTexture(iStage, ...); SetTextureNum(iNumTextures); }`
  makes pass 2 count 72 insns, so the format string's `lis` (lifetime 1,
  threshold 71) stays in the loop as in the original, and both verify.
  That form is not kept: locals that only hold a constant are dummy
  temporaries (`// DUMMYLOCAL:` marks the spot). Use it to measure how many
  insns the original's loop had, then look for the natural code that
  gives them. Here it was a null initializer on a real variable:
  `TMaterial *pMaterial = TNULL;` at the top of the loop body, assigned
  from the lookup later, is the same kind of dead set (the variable has
  other uses, so `delete_trivially_dead_insns` after CSE keeps it, and only
  flow's life analysis deletes it), and both functions verify with it
  (`TNULL` starts on `pData` or `pMesh` work too). So when a loop is one or
  two insns short, try `= TNULL` / `= 0` on a pointer or counter that the
  body assigns later. A literal `1` passed to an inline setter
  (`SetTextureNum(1)`) already lives 3 insns (the inline parameter's
  copy), enough to be moved where a plain store's `1` (lifetime 1) is not.
  The same goes for call arguments: AVlad's summon loop (`SummonMinions`,
  79 to 4 differing) hoists its stack argument 1 only when the flags reach
  `fn_7F0C4380` as parameters of an inline wrapper (default arguments
  work too); a wrapper with the literals inside it does not. The order in
  which invariants leave the loop also picks their saved registers (one
  moved in pass 2 is set later, lives shorter, is allocated first and gets
  the higher register): AFleabotBoss's `SpawnMinions` verifies only when the
  1 is an inline parameter (moved in pass 1) and the TNULL beside it a
  literal (moved in pass 2).
- **An implicit float-to-int conversion of an argument is one more insn
  in the loop than a `(TINT)` cast.** Passing `m_iHeight * 0.5f` straight
  to a `TINT` parameter converts through an extra RTL insn that is gone by
  the end; with `(TINT)(m_iHeight * 0.5f)` it isn't there. ALoadingScreenViewport's
  `EndSKU` (`fn_7F0616E8`) has three such arguments in a loop: with the
  casts the loop pass counts 71 insns in pass 2 and moves a texture
  array's full address out of the loop; without them it counts 74 and
  moves only the `lis`, as the original (73 to 4 differing; the
  permuter found it).
- **A local struct's address left in the loop (`addi rN,r1,off` inside
  it) where the original sets it up before the loop with the other
  addresses:** `loop.c` won't move a register set after the loop's first
  branch if the register is also used in a later block. The address
  register belongs to the inlined constructor (`this`), and CSE's first
  pass hands it to every later use it reaches along one path, including
  the destructor past an `if`, when the code in between has only simple
  branches (`-fcse-skip-blocks`). A `?:` between them, or an if/else that
  only assigns constants (jump's first pass turns it into one branch), is
  such a simple branch. An if/else whose arms do more than assign (`uiMode
  = 0; if (f & 2) uiMode |= 0x1130; else uiMode |= 0x80130;`) ends CSE's
  path, so the address is used only in its own block, `loop.c` moves it,
  and the second CSE pass then hands the moved register to the destructor,
  as in the original. ASoundBankDir::LoadSounds went from 93 to 4
  differing; the sibling function GetHandle builds its mode that way.
  `-fcse-skip-blocks` off is the quick test (`fncmp ... -- -fno-cse-skip-blocks`
  moves the address but the destructor then gets its own `addi`).
- **Argument setups that tie in the scheduler follow the parameter order.**
  `li r8,0xFF` and `fmr f2,f1` before a call had the same priority and
  dependents, so the order before the pass decided, and that is the order
  of the parameters. Integers and floats go to separate registers, so
  moving the alpha parameter after the two floats changes only that order
  (EndSKU's last 4 differing; the helpers' own code is the same). When
  several callers of one unnamed function all show the float setup before
  a pointer's, declare the floats first: AGroundParticle::Init as
  `(range, spin, const TVector4 &colour)` matched AWeaponAirBlaster's
  constructor and Unk7F1F8870's `fn_7F1F9978` (2 differing each) and kept
  its five other callers matching. The unnamed function's own prologue
  pins the position: it copies the incoming argument registers into
  pseudos in parameter order, so `mr r24,r4; fmr f28,f1; mr r26,r6` puts
  the float between the second and third pointer. AEntityHash's
  `FindInRadius(key, count, radius, callback, int, int, int)` (the radius
  had been declared last) matched fn_7F1E03A8 and fixed AEnemy's call
  setup, with all 40 other calling units unchanged. A parameter the
  function never reads gets no copy, so only the calls place it: try it at
  every position and keep the ones where all callers match
  (AGUIDisplayContext's `DrawTexturedRectangle` int, unused, had been declared first;
  any place after the second float matched the 5 KB DrawPartialTiledSection).
- **Strength reduction is a size test too (`-dL` shows it).** `loop.c`
  turns an index product (a "giv" such as `i * 8 + 8`) into its own
  register, increased each pass, only if `lifetime * threshold * (benefit
  - 2) >= insns in the loop` (the 2 is the add that increases the new
  register; threshold 73 in a loop with calls). The dump prints
  `giv of insn N not worth while, X vs Y` or `giv at N reduced`. A plain
  `slwi` from the counter (benefit 3) is rarely reduced; `(i + k) * 8`
  (benefit 5) is reduced when its register lives 2 insns, but not when the
  shift is followed straight by its add (lifetime 1). Block notes of an
  inline function don't count in the lifetime. So when the original keeps
  byte offsets for `a[i + 1]`, `a[i + 2]` in their own registers or stack
  slots and yours shifts the index at each use, the original's products
  lived longer (or its loop was smaller) (AMilkParticles::Unk14, still open).
- **Two strength-reduced pointers into a member array set up in the other
  order** (`mr r31,r27` before `mr r29,r27` in the original): reading the
  array through an inline accessor (`T2Array<T, N>::operator[]`) instead of
  indexing the plain member array gave the original's order
  (AStaticMesh `fn_7F05A23C`, after pointer locals, walks and loop forms
  had all failed). Try it when the givs of a member-array loop swap.
  It also merged a struct copy's destination giv into the element's
  pointer (Unk7F1E28BC `fn_7F1E29F0`: `ALineEffect &rBeam =
  m_aoBeams[i].m_oBeam; rBeam.m_vUnk40 = GetBeamStart(i);`), which with a
  plain array stayed a second loop pointer whatever the spelling.
  When the T2Array member fixes one function but makes another much worse,
  rework the other under the T2Array instead of giving it up: ANTCharEntity's
  destructor needed `m_apUnk2A0` as a T2Array (loop index register), and
  UpdateTrail then went from 11 to 195 differing until its second iterator
  was copied from the first (`Iterator itPrev = it;` instead of a second
  `m_apUnk2A0[i]->Begin()`), which matched it.

<!-- archive: L772-L792 -->
- **Interblock scheduling depends on the loop's size; `tools/scheddump.sh`
  shows it.** When the first instructions of a loop body (argument moves,
  a `li rN,0`, an `fmr`) sit in the loop's test block here but at the top
  of the body in the original, the first scheduling pass moved them
  between blocks ("interblock" motion). If `fncmp ... -- -fno-sched-interblock`
  matches, that is the cause (diagnosis only: per-file flags are not
  allowed). The game was compiled with interblock scheduling on: with it
  off, 111 functions that match now stop matching. GCC 2.95's
  `haifa-sched.c` makes an inner loop a "region" (blocks it may move
  instructions between) only if it has at most 10 blocks and at most 100
  insns, and that count includes notes: deleted insns and the block notes
  of inlined functions. So the original's loop was bigger at that point,
  typically from deeper inline nesting in a header. Proof:
  `T2RedBlackTree<T2Pair<TPString8, ...>>::DeleteNodes` matches once eight
  extra trivial inline levels are wrapped around `TPString8`'s reference
  count decrement (region about 83 -> over 100), though no natural header
  change found so far adds that much there. A natural source that does:
  small inline accessors (`GetValue()`, `SetValue(f)`, `GetEntity()`) used
  instead of the fields. They give the same instructions, but six calls
  took `ACameraController::UpdateSeeThroughEntities`'s fade loop from about 79 to over 100
  and it matched; the original moved nothing in its two loops with float
  work, while its smaller loops kept their interblock motion. Likewise
  `TTextureFactory::Dump` (75 to over 100 with OpenBarnyard's
  `NameEntry::GetName()`/`GetTexture()`, an inline wrapper for the trace
  call, and `TNodeList::Iterator::Get()`/`IsNull()` behind its operators),
  and `AAISteer::AdjustSuggestions` (93 to over 100 with the dot product
  through `TVector4::DotProduct3` and the blocker's motor through a
  file-local `static inline GetMotor(entity)`, the way de Blob's
  AAISteer.cpp reaches components through a static `GetPathfinding()`).
  The game is compiled with `-g`, so line-number notes count too
  (docs/compiler.md, "`-g` (debug info)"); the sizes above are from before
  that was known, without them.
  `tools/scheddump.sh SRC FUNC` prints
  each region's blocks and estimated size, the block probabilities
  (speculative motion needs 40 or more) and the motion count. The whole
  function gets no interblock motion if a block is unreachable at that
  point, or if it has a jump table or other label reference.

- **A row pointer written by hand vs one the loop pass makes.** When a
  loop's setup block has the row pointer (`add rP, rX, rBuf`) and another
  value (here `addi rN, rX, 8`, the next `uiX` that GCSE hoists to the end
  of the block) in the other order, look at who makes the pointer. A
  pointer computed in the source before the inner loop (`p = buf + x;`
  ... `p += w;`) comes before GCSE's insertion, so `x` dies in the hoisted
  add and the first scheduling pass issues that add first (register
  weight 0 against 1). Written per row inside the loop
  (`p = &buf[i * w + x]`), the loop pass makes the walking pointer and
  puts its setup after the insertion, where `x` dies instead, and the
  pointer goes first (`TTextureResourceHAL::TileData8`).

## Naming discipline and C library (`newlib`)

<!-- archive: L933-L936 -->
- **State range tests:** "state in 0-2 or 15-16" written as `a >= 0 && (a <= 2 ||
  (a <= 0x10 && a >= 0xF))` is merged into an unsigned range compare; a
  `switch (state) { case 0: case 1: case 2: case 15: case 16: return 1; }` gives
  the original's separate compares.

<!-- archive: L983-L986 -->
- **Tails that share a store:** when three branches end in `m_a = 0` and
  (two of them) `m_a = 0; m_b = 0`, and the original shares one `stw m_a`
  among all three while emitting `m_b`'s store first, write the two-store
  tails as `m_a = 0; m_b = 0;` (APlayerEntity slot 11's lever reset).

<!-- archive: L1000-L1000 -->
- **A pointer loop that ends with a signed `cmpw ptr, end` was written as a counted loop** (`for (i = 0; i <= 4; i++) ... table[i]`): GCC replaces the counter with the pointer and keeps the signed compare, while a loop written over the pointer compares with `cmplw` (Nicktoons Unite! `GetCollisionMask`, the collision group names).

<!-- archive: L1003-L1003 -->
- **Indexed loops over two parallel arrays** (`for (i = 0; i < 2; i++) a[i]...b[i]`) come out as two pointer inductions with a signed `cmpw`; if the original has `li rN, lbl_...@sda21` pairs and `cmpw ptr, end; ble`, write the plain counted loop over a `static const TFLOAT s_af[2]`.

## A float constant used several times in a constructor

<!-- archive: L1031-L1031 -->
- **`if (f(x) == -2) { while (f(x) == -2) ... }`:** the original's shape for a wait loop that starts with a test and then `b .L_test` into the loop; a plain `while` has no first test.

<!-- archive: L1046-L1046 -->
- **`x & (1 << k)` as a test becomes `sraw; andi. 1` unless the 1 is hoisted into a register by the loop** (the original has `li rN,1; slw r0,rN,k; and.`): not reproduced yet (`AShrinkRayEffect::SpreadBeams`).

## Findings from the walk-bar and TGUIElement units

<!-- archive: L1049-L1049 -->
- A `switch` over an enum with a case that does nothing keeps its compare tree: `case ElementType_Undefined: break;` in `TGUIElement::Assign` is what makes the original's `beq`, `ble`, `cmpwi 2` (without the case GCC tests `1` and `2` directly).

<!-- archive: L1050-L1050 -->
- `if (p) { ...; return x; } Error(...); return y;` puts the error block first in the output (the branch skips it); `if (!p) { Error(...); return y; } ...` puts it last. Pick the source order that gives the original's layout. `if (!p) { A } else { B }` likewise emits A first.

<!-- archive: L1053-L1053 -->
- The list scheduler emits equally ready stores in a rotated order: the last two stores of a constructor come first, so write them earlier in the source. A float store whose value comes later in the chain (an `fsubs`) and one from an earlier load swap when written in the other order.

## Findings from the camera controller unit (Init)

<!-- archive: L1081-L1081 -->
- A switch tree with the original's `cmpwi 4; beq; blt` shape (the case below 4 reached without its own compare) came out only after adding an empty `case 5: break;`: the extra node makes 4 the pivot of the upper half. The jump to the end is merged, so the case costs no code. Why: GCC 2.95 splits a switch's cases by count (the middle case becomes the pivot) unless every case value is printable ASCII (-1..127 with no control character), in which case it weighs them with a character cost table. Small state numbers such as 2, 3, 6, 7 are control characters, so the count rule applies and one extra case moves the pivot (Nicktoons Unite `AGoddardSaveState::OnUpdate`: an empty `case 1:` turns pivot 3 into the original's pivot 2).

<!-- archive: L1082-L1082 -->
- **The character cost table only applies to integer switch indexes.** A switch over an enum type always splits its cases by count, even when every case value is printable ASCII. So when an int switch over values such as -1, 8, 9 picks the wrong pivot, try switching over an enum. In Nicktoons Unite, `ADoomsdayTrooperBehaviour::ChooseAttack` returns `TUnkAttackId`, and slot 14's switch over it gets the original's pivot 8; switched as an int, the pivot is 9.

<!-- archive: L1087-L1088 -->
- `if (a) {A} else {B}` puts B first in the object when the test is written the other way round; when the original's else-branch directly follows the loop, write the condition as the negation (`if (uiArea >= uiAreas) {B} else {A}`).

## Idioms found in the Unk7F21863C pieces

<!-- archive: L1090-L1090 -->
- A loop `for (i = 0; i < 4; i++) v[i].Rotate(a)` is strength-reduced to a pointer that is compared with the end pointer using a signed `cmpw ... ble` (Unk7F21B410's corners); a pointer loop written with `<=` gives `cmplw`.

<!-- archive: L1095-L1095 -->
- Functions that return a pointer or `0` can differ in where the `li r3,0` goes (before the `beq` or in a block after the success path); it was not reproduced by early return, an extra result variable or an else branch (AParticleManager's `TakeEffect` and `StartEffect`).

## Switch on an unsigned value, struct copy forms, and statement-order hill climbs (particle units)

<!-- archive: L1099-L1099 -->
- `switch (a_uiMode)` with a `TUINT` selector and a `case 0` makes the tree `cmpwi 1; beq; cmplwi 1; blt; cmpwi 2; beq ...`; a `TINT` selector gives `cmpwi 1; beq; bgt; ...`. When the original has `cmplwi rN, 1; blt`, the selector is unsigned.

<!-- archive: L1101-L1101 -->
- `TArray<T *>::Resize` takes the minimum through `TArrayMin` (the `if` form: `mr; lwz; lwzu; cmpw` with the operands swapped against the original in the page arrays). The ternary form `a <= b ? a : b` in a private array class gives the original's registers (`TParticleBlockArray`, `TBlockPointerArray`).

## Findings from AEnemy

<!-- archive: L1203-L1205 -->
- `switch (x) { case 4: case 5: case 6: ...; case 7: case 8: case 9: ... }`
  gives `cmpwi 4; blt; cmpwi 6; bgt; ...`. The `if (x >= 4)` form gives
  `cmpwi 3; ble`.

## Findings from AEnemyBehaviour

<!-- archive: L1252-L1262 -->
- **Write a counted loop over a member array as `for (i = 0; i < n; i++) a[i].F();`:**
  GCC strength-reduces it to the pointer and count-down form the
  disassembly shows (`addi rP,rP,size; subic. rN,rN,1; bne`), but a
  hand-written pointer `do { if (p->G() == 0) p->F(); p++; } while (--i)`
  lets the scheduler hoist the call's `mr r3,rP` above the `bne` (two lines
  off). (ADPL1RatCatchingState's three rat loops.)
  The same holds with no array: a `subic. rN,rN,1; bne` loop around a call
  that counts 1024 times is `for (i = 0; i < 1024; i++)`. A hand-written
  `for (i = 1024; i != 0; i--)` gives the same loop but gives the counter
  its register before the body's constants (`li r30,0x400` before
  `li r29,0`, not after). (AAINodeHash::AddFreeRefs.)

<!-- archive: L1297-L1302 -->
- **A search loop whose found block sits inside the loop** (the earlier
  `if (empty) found = true;` and every other match jump into it):
  APropTrigger's class check is `if (!match1) { if (!IsA) continue; if
  (!match2) continue; } bFound = TTRUE; break;`. Writing each match as
  `if (match) { bFound = TTRUE; break; }` lays the loop out differently
  (the found block moves before the loop or after it).

<!-- archive: L1319-L1324 -->
- **A merged duplicate tail keeps its argument move.** `if (a || b) {F();
  return 1;} else if (c) {G(); return 0;} else {F(); return 1;}` puts `G`
  first, `F` once at the end, and keeps `mr r3,r31` before both calls:
  the calls follow labels at reload time, so the `this` copy in r3 isn't
  reused. `if (!a && !b && c) {G(); return 0;} F(); return 1;` drops the
  move before `G`.

<!-- archive: L1333-L1335 -->
- **`if (p) return p->F(); return 0;`** puts the null case first
  (`bne; li r3,0; b`); `if (p == NULL) return 0; return p->F();` puts it
  last.

<!-- archive: L1350-L1353 -->
- **Loop exits:** `if (ok) { ...; return TTRUE; } Mark(); /* next */` puts the
  success blocks out of line as the original does; `if (!ok) { Mark();
  continue; }` before the success code moves the failing block instead.

## Findings from ACalamitous

<!-- archive: L1359-L1360 -->
- **`if (a) X; else if (b) X;`** keeps the `1` of a later `1 << i` in a
  register (two uses); `if (a || b) X;` folds it into `rotlw`.

<!-- archive: L1365-L1367 -->
- **A zero test before a `switch`:** `cmpwi 0; beq end` followed by the
  compare tree of the other values is `if (x == 0) break; switch (x) {...}`;
  `case 0: break;` puts 0 inside the tree instead (GCDeleteFileState::Unk27).

<!-- archive: L1371-L1378 -->
- **Which copy cross-jumping keeps:** when whole `case` blocks are
  identical, GCC keeps the last one in source order and turns the earlier
  copies into jumps to it. So when a switch's early cases jump forward into
  another case's block, write every case in full, in the order of the blocks
  that survive (`GCCheckCardState::Unk27`: four nested switches, each `case 0`,
  `case -13: case -6`, `case -5`, `case -2`, `default`). A copy that differs
  only in the register holding a pointer stays, and jumps into the later block
  after its first differing store.

<!-- archive: L1379-L1381 -->
- **Switch case order sets the block layout:** the order the cases are
  written in is the order of their blocks (UpdateTurretFire: 0, 2, 1, 3;
  SetState: 0xAA, 0xA2, 0xA1, 0xA3...0xA7, 0xA9, 0xA8).

<!-- archive: L1401-L1404 -->
- **Loops over a component list that keep the iterator and the end on the
  stack** (`stw r0,0x54(r1); stw r25,0x50(r1)`) declare the end as its own
  iterator (`Iterator end = &m_oRoot; ... it != end`), as `FindComponent`
  does; `it != &m_oRoot` keeps both in registers.

<!-- archive: L1405-L1408 -->
- **Early `return TFALSE` that branches to a shared `li r3,0` at the end:**
  the original nests the work under the opposite test and has one
  `return TFALSE` at the end. Two early returns put `li r3,0` before each
  branch.

<!-- archive: L1409-L1413 -->
- **Unresolved:** slot 6's component-flag loops index the `TBitField<32>`
  at 0x50 of the sequence slot with `1 << i` and no word-index division,
  but the clear branch still uses `lwzx` with a register known to be 0.
  Neither `TBitField::Set` (division) nor a raw `m_Values[0]` (no index
  register) matches.

## Findings from ACrocker, APlankton, APropDoor and the prop units

<!-- archive: L1420-L1423 -->
- **A reference to a member vector** (`const TVector4 &rcPosition =
  m_vTranslation;`) lets the scheduler hoist the member's y/z loads above
  stores to stack locals (APlankton Unk180, MoveToDestination, ACrocker
  Tick). It also fixed APropSwitchSlamRepeating's distance test.

<!-- archive: L1433-L1434 -->
- **`for (...) { if (!x) { ...; break; } }`** matches where the same loop
  with `return` does not.

## Findings from the projectile, pickup and weapon units (second round)

<!-- archive: L1704-L1708 -->
- **Float tests and their branches:** for a jump past an `if` body,
  `x > c` gives `ble`, while `!(x <= c)` gives `cror un,eq,lt; bso`
  (likewise `x < c` gives `bge`, `!(x >= c)` gives `cror un,eq,gt; bso`).
  Two tests that share one `Unk06(); return;` body with the first branching
  *into* it are one `if (A || !(B))` (AProjectilePocketPoofer).

## Findings from the near-miss pass (TViewport, GetHitVertices, sound banks)

<!-- archive: L1820-L1825 -->
- **Float loop tests:** `while (a < b)` gives `bge` (exit) at the top and
  `blt` at the bottom; `while (!(a >= b))` gives `cror eq,gt` + `bso` at the
  top and `cror` + `bns` at the bottom. The rotated `while` lets the body
  reuse the test's load of `b` (one register across the back edge); a
  `do { } while` after an `if` reloads it. Update has `cror` at the top,
  `blt` at the bottom and the reuse, which none of these forms gives.

<!-- archive: L1851-L1851 -->
- **An empty case can leave no compare and still shape the tree:** `case 5: break;` at the top of a switch whose cases are 0-5 gets its `cmpwi 5; beq end` removed by jump optimisation (the branch goes where the fall-through goes), but it is still a node when the tree is built. With it, the upper half [3, 4, 5] splits at 4 (`cmpwi 4; beq case4; blt case3`); without it, [3, 4] gives `cmpwi 3; beq; cmpwi 4; beq` (`AUpgradeMenuPanel::Tick`). When the original uses a `blt`/`bgt` straight to a case, look for such a missing empty case.

<!-- archive: L1852-L1852 -->
- **A case with its own copy of another case's body is its own tree node:** `case 1: case 2: case 3: X; break;` is one range node (1-3), but `case 1: X; break;` written apart from `case 2: case 3: X; break;` is two nodes, though cross-jumping later leaves one copy of `X`. The node count moves the root of the balanced compare tree, so a root or a `cmpwi 1; beq` the original has and the build lacks can mean a split case (ANTCharEntity slot 25, `fn_7F07AF30`).

<!-- archive: L1859-L1865 -->
- **Loop bound in a local (`blt N` vs `ble N-1`):** combine rewrites
  `i < 691` into `i <= 690` (`cmpwi 690; ble`). When the original ends a
  loop with `cmpwi N; blt` (the full bound and `blt`), the bound was a local
  variable: `TINT iEnd = 0x2B3; for (i = 0x293; i < iEnd; i++)`. The
  constant reaches the compare only after combine, so it stays `<`. (Sound
  manager OnCreate and Reset, whose counter lives on the stack for a
  `const TINT &` call.)

<!-- archive: L1875-L1884 -->
- **A loop entered with `b` to a test at its bottom:** GCC 2.95's
  `expand_end_loop` moves the code from the loop's start up to its first
  conditional jump to the loop's end label to the bottom, and enters the
  loop with a `b` to it. So when the original's loop is `b TEST; BODY; INC;
  TEST: ...; bne BODY`, the source's first exit from the loop is a plain
  `if (...) break;` and everything before it ends up in TEST. A block such
  as `{ i = -1; break; }` is not a conditional jump to the end, so the
  rotation runs on to a later `break` and the layout changes. The voice
  search `GetFreeCue` (game/AGUIAnimatedPicture.cpp) needed `if (i == iLast)
  break;` with the found case as `goto found;` past the `i = -1`.
  The scan stops at insn 30 from the loop's top once an exit is found, so a
  `{ bFound = TTRUE; break; }` in the body is part of the rotated code too
  (`b TEST; INC; TEST: ...; bge EXIT; BODY; bne INC; li rX,1`). When the
  original has `beq FOUND` jumping out of the body to a `li rX,1; b END`
  shared with another path, the source left the loop with `goto done;`
  (a label before the final `return bFound;`), not `break`
  (APropInteractable `IsInClassList`, 28 -> 0).

- **Only the first half of a `while (a && b)` test moved to the bottom:**
  the 30-instruction limit counts RTL insns from the loop's top, not from
  the first exit. A second test with a temporary (`it != list.End()`: the
  `End()` iterator, its destructor and the `li 1; ...; li 0` flag) can end
  past insn 30, and then only `a` is rotated: `cmpw i,n; bge EXIT` before
  the loop, the iterator test with its exit at the top of the body, and
  `cmpw; blt TOP` at the bottom. Writing the test one insn shorter (through
  a `pList` local, `pList->End()`) put both halves at the bottom
  (AParticleEmitter slot 9: `it != m_oParticleList.End()`).

- **Why a `while (n-- > 0)` loop keeps its `b TEST` only when unsigned:**
  jump.c first copies the bottom test to the loop's top (the "duplicated
  exit test", `cmpwi; addi; ble EXIT` before the body). The last jump pass,
  after sched2, can turn that copy back into a `b` to the bottom test
  (cross-jumping of conditional jumps), but only if the two jumps are
  opposites and the one whose condition must be reversed has its compare
  right before it (`can_reverse_comparison_p`; EQ and NE are always
  reversible). With a signed compare sched2 puts the decrement between
  `cmpwi` and the branch, so the copy stays: 28 instructions with the test
  at the top, against the original's 26 with `bgt` at the bottom. **`-ffast-math`
  removes that limit for integers too**: `can_reverse_comparison_p` returns 1
  at once when `flag_fast_math` is set. So a signed `while (n-- > 0)` whose
  loop is entered by a plain `b` to the bottom test, with the decrement
  between `cmpwi` and `bgt`, proves the file was built with `-ffast-math`
  (PPropertyWriter `Put`, 2026-12-23). Without the flag no source gives it:
  for, while, `0 < i--`, `!(i-- <= 0)`, `--i >= 0` and the parameter as the
  counter all keep the copy, and `TUINT` gives the shape but `bne`.

- **The copied test also stays when anything sits between it and the
  body:** the cross-jump needs the bottom test's branch to go to the
  instruction right after the top copy (`jump_back_p`). An invariant that
  the loop pass hoists lands there (after the copy, before the loop's
  start), so the loop keeps `lwz; cmpwi; beq EXIT; mr rA,rB; BODY` instead
  of the original's `b TEST`. In `TResourceTree::Remove`
  (game/ATerrainInterface.cpp) `T *pAttached = node.Child();` as the body's
  first statement left such a copy of the node's base address (`mr
  r26,r27`); reading the child after the other statement that uses the base
  (the new parent) removed it and gave `b TEST` (98 -> 9 differ).

- **A search loop the loop pass skips (`mulli` on every pass, invariants
  reloaded, the first element tested before the loop with `i = 0` folded):**
  `for (i = 0; i < 16; i++) { if (a[i].f == x) { ...; break; } }`. The
  `break` makes the compare and the found block part of the rotated exit
  code, jump.c copies that code to the loop's top, and the copy's `bne`
  enters the loop at the increment, so loop.c logs "ignored due to
  multiple entry points" and does no strength reduction. With `return`
  instead of `break` the loop is strength-reduced (`bdnz`, 13
  instructions). ASSeqController `FreeSlot` (with the 16-aligned
  element, see regs_loads_stores.md).

<!-- archive: L1896-L1902 -->
- **A reference local in a loop keeps a separate pointer induction
  variable:** in `for (i = 0; i < 4; i++) { Entry &rEntry = m_aEntries[i];
  if (rEntry.f <= 0) { ...; return i; } }` GCC's loop pass keeps the entry
  pointer and `i * sizeof(Entry)` as two registers, each stepped by `addi`.
  Writing `pEntry = &m_aEntries[i];` (or using `m_aEntries[i]` directly)
  instead computes the pointer with `add rP, rThis, rOffset` in each pass.
  (`AAttackSlots::TakeSlot` in game/AJimmy.cpp.)

- **`addi rS, rThis, 0x10` in a loop's preheader and `lfs f, 4(rS)` in the body (one field of a member vector):** a reference local declared inside the loop (`const TVector4 &rcPos = m_vUnk10;`); loop.c hoists its init. Where it is declared moves the `addi` within the preheader: in AProjectileDoodleBob::FindSwitchBelow it had to sit in a nested `if` after the other tests (declared at the top of the body, the `addi` came before the class address `lis`).
- **A loop's test load that keeps the field offset (`lfs f0,0x14(r4)`
  with two pointer registers stepped alike): the field is read through an
  inline getter.** For `if (m_aRings[r][i].m_fTimer <= 0.0f) return
  &m_aRings[r][i];` the loop pass folds the field offset into the test
  pointer (`addi r11,r3,0x704` ... `lfs f0,0(r4)`). With `GetTimer() <=
  0.0f` (`TFLOAT GetTimer() const { return m_fTimer; }`) the getter's
  `this` is the element's base, so the test pointer starts at the element
  and the load keeps 0x14 (AGlowManager `fn_7F1D9D18`, 7 -> 0, unit
  linked). A sibling that reads two fields of the element gets the same
  shape without a getter.

## Findings from the platform units (APropPlatform)

<!-- archive: L2075-L2075 -->
- **Float tests in an `||` of `&&`s:** each half shows its own form: `!(a <= b)` (`cror un,eq,lt`), `a >= b` jumping to the body (`cror un,eq,gt; bso`), `!(a >= b)` and `!(a > b)` (plain `bgt` past the body). Write each comparison in the form its branch shows; `a > b` gives `ble` and `a <= b` gives `cror ...; bns`.

<!-- archive: L2083-L2085 -->
- **Empty `case` labels in a switch:** a compare tree that sends values to the default code through an explicit range test (`cmpwi 0x12; bge default`) can be a `case 0x12: case 0x13: break;`. The order of the case bodies in the original follows the source order of the cases.
- **A switch whose empty cases all end where the default does collapses.**
  The jump optimiser deletes conditional jumps that go where the next jump
  goes, so `switch (x) { case 0: x = 1; break; case 1: case 2: break; }`
  (root `== 0`, then the 1-2 range) becomes one `cmpwi 0; bne`. The
  original's `cmpwi 2; bgt end; cmpwi 1; bge end; cmpwi 0; bne end` is
  `balance_case_nodes` splitting three nodes at the middle one (the 1-2
  range): it needs a third node above 2 whose body differs from the
  range's when the switch is expanded, or `group_case_nodes` merges it into
  the range (`case 3: return;` at the end of a `void` function; an empty
  `case 3: break;` merges). AEnemyTrigger `OnTriggered`.

## Findings from AWalkerShield, AWeaponShrinkGun and APhaseSoldierSummon

<!-- archive: L2115-L2117 -->
- **Reading a singleton per branch:** a `AGeneralTuning *p =
  Singleton->m_pUnk34;` hoisted above an `if`/`switch` loads it before the
  test; the original reads `ms_pSingleton->m_pUnk34->m_f...` inside each branch.

<!-- archive: L2124-L2127 -->
- **Block order of a two-value tail:** `if (!a || !b) return 1; return 2;` puts
  `li r3, 1; b end` before `li r3, 2`; `if (a && b) return 2; return 1;` and the
  `?:` form put the 2 first and save an instruction.

## An int constant converted to float at run time

<!-- archive: L2148-L2153 -->
- **Duplicated tails merge only with one variable:** a jump from inside a
  loop to a block after the loop's fall-through code, the two ending the
  same way, is `for (...) if (found) { p = A(); Tail(p); return x; } p =
  B(); Tail(p); return x;`. With `p` one variable for both paths
  (`mr r8,r10` on the found path), GCC merges the tails; two variables
  leave two copies (particle manager's `GetBatch`).

<!-- archive: L2154-L2160 -->
- **A search loop with an early exit: inline with `return`, not `break`.**
  `for (TUINT8 i = 0; i <= 3; i++) if (a[i] == x) { a[i] = y; break; }`
  written in the function makes GCC peel the first test (`lbz off(rThis)`
  before the loop, indexed loads after). The same loop in an inline member
  that `return`s instead of `break`ing compiles as one plain loop
  (`lbzx` from index 0), as the original has (Nicktoons Unite!
  `APlayerManager::ReplaceUnk2DC`).

<!-- archive: L2161-L2165 -->
- **A counted fill loop written forwards comes out backwards.**
  `for (TINT i = 0; i < 4; i++) a[i] = 4;` on a member array compiles to a
  `bdnz` loop that starts at the last element and steps down
  (`addi r9,rBase,3; stb; subi r9,r9,1`); a loop written backwards gives an
  indexed store instead.
  The same one-word clear loop (`for (TINT i = 0; i < 1; i++) a[i] = 0;`)
  compiles to a pointer compare (`stw; subi r9,r9,4; cmpw r9,r0; bge`) when
  written in the function body, but to a count-down loop (`li r11,0; li
  r0,0; addi r9,...; stw; subic. r0,r0,1; subi r9,r9,4; bge`) when it comes
  from an inline function such as `TBitField::Clear()` (AProjectileDoodleBob's
  constructor). Written backwards inside the inline, the count's `li` comes
  before the stored 0's. Put such a loop in the inline the engine has, in
  the engine's own form.

## Struct copies into locals, and loop counters

<!-- archive: L2370-L2373 -->
- **A `for` loop with its own counter is turned into `mtctr`/`bdnz`; a
  counter shared with the function's other loops (`TINT i;` at the top,
  `for (i = 0; i < n; i++)`) is reversed into `subic. rN,rN,1; bne`
  instead.**

- **A loop's entry test compares a register with the bound where the
  original compares the bound with 0** (`li r31,0; cmpw r31,r11; bge` here,
  `li r31,0; cmpwi r11,0; ble` in the original): when another variable
  holding 0 is live at the loop (`TINT iFirst = 0; for (TINT i = 0; i < n;
  i++) iFirst += a[i];`), CSE puts that variable's register in the copied
  entry test `0 < n` (the counter is the compare's first operand, where a
  constant can't go). Writing the bound first, `n > i`, puts the counter
  second and the 0 folds into `cmpwi` (ASoundManager::EventHandler_PlayAudio, both
  loops). The same substitution hits the first element read of a search
  loop after a flag set to 0 (`lwzx r9,rBase,rFlag` here, `lwz r9,0x184(r29)`
  in the original): reading the array through a local pointer
  (`ACrystalFire **ppFires = m_apUnk184; ... ppFires[i]`) folds it
  (ACrystalPool::Update).

<!-- archive: L2410-L2416 -->
- **A `mr r3,rX` hoisted above a loop's exit `beq` means the function returns `void`:**
  when a loop calls a method on the same object at its top, the original's
  bottom test can read `bl IsEmpty; cmpwi r3,0; mr r3,rX; beq top` (no
  `mr` at the loop top). If the source returns a value (even `rX`
  itself), r3 is live on the exit path and the `mr` stays at the loop top
  plus one more at the exit, one instruction longer. (Unk7F05EF50's four
  pool drains.)

<!-- archive: L2424-L2430 -->
- **A switch whose compare tree starts at the larger value:** with every
  case value in -1..127, GCC 2.95 balances the tree with its character cost
  table (`estimate_case_costs`), so two cases 0x2A and 0x57 test 0x2A first
  and then 0x57. The original's `cmpwi 0x57; beq; bgt default; cmpwi 0x2A;
  beq; b default` comes from one more case label on the default's body
  (`case 0x59: default:`); the label adds no code. Look for the value in a
  sibling switch of the same class. (AGhostPirateSchedule.)

<!-- archive: L2435-L2442 -->
- **A switch branch that lands inside another case's code:** when a compare
  (`blt`, `beq`) jumps into the body of a different case, GCC's
  cross-jumping merged two identical bodies: look for a missing case that
  does the same thing (AJellyFish's `case 0x2F` plays the same animation as
  an inner `case 4`). To find a missing label, compile the switch with each
  candidate extra value and compare the compare tree with the original's
  (a small script over -5..0x60 takes one compile).

## Findings from AGhostSchedule and AGhostRatSchedule

<!-- archive: L2478-L2480 -->
- **Separate cases with identical bodies:** two `beq`s from the compare tree to
  one block (instead of one range test) are two `case`s whose bodies were merged
  by cross-jumping; write them as separate cases.

## Findings from the behaviour units (AGiantClam, AFleabotBoss, AWalker, ACrocker, AZombie)

<!-- archive: L2515-L2518 -->
- **Range tests:** `x >= 0 && x <= 2` is folded to one unsigned compare
  (`cmplwi`). A `switch` with `case 0`/`case 1: case 2:` gives the signed
  tree (`cmpwi 0; beq; blt default; cmpwi 2; bgt default`), and its case-0
  store can be cross-jumped with an identical store elsewhere.

## Findings from AEnemySchedule (schedule slots 16 and 17)

<!-- archive: L2536-L2541 -->
- **Where a shared tail lands:** when several `case`s end with the same call
  (`UpdateMoveTask(dt)`), ProDG cross-jumps them into one copy placed at the last
  occurrence in source order. A statement after the `switch` puts the copy at
  the end of the function instead. If the original's copy sits inside a case
  (here right after case 0x1D's own call), write `f(dt); return;` in each case
  that uses it and nothing after the switch.

## Findings from ACrockerBehaviour, AAIDefaultSchedules and APlayerSchedule

<!-- archive: L2571-L2573 -->
- **Explicit cases that do nothing:** a compare tree that tests a range (here
  3-4) on its way to the default comes from listed cases
  (`case 3: case 4: break;`); without them the tree is shorter.

<!-- archive: L2581-L2584 -->
- **Declaring a vector before the loop:** `TVector4 v; v = VEC_POSZ;` inside a
  loop, or vectors declared at the top of the function, change which pointer
  gets which saved register; try both when only register numbers differ in a
  loop.

<!-- archive: L2585-L2591 -->
- **A reference to a member taken inside the loop body copies its base.**
  `for (...) { const TVector4 &rPos = pOwner->m_vTranslation; ... }` makes
  the loop's own copy of the owner pointer (`mr r8,r11`), reads `x` as
  `0x60(r8)` and `y`/`z` through a hoisted `addi r10,r8,0x60`. The same
  reference declared before the loop reuses the register from an earlier
  test with no copy. Try both when the original has a lone `mr` before a
  loop (APlayerBehaviour `CheckOffScreen`).

<!-- archive: L2598-L2600 -->
- **Two blocks the original repeats are written out twice:** GCC 2.95 at
  `-O2` does not unroll loops, so `if (a[0]) ...; if (a[1]) ...;` in the
  asm (no counter, no hoisted base) is written that way in the source.

## Neighbouring case labels become a range test

<!-- archive: L2737-L2746 -->
`case 0x6F: case 0x70:` sharing one body is compiled as a range test
(`subi`/`cmplwi` or `cmpwi 0x70; ... cmpwi 0x6F; blt`). When the original
tests each value with its own `cmpwi`/`beq` and both jump to one body, the
source had two `case` blocks with identical bodies, which cross-jumping
merged into one. Likewise, a float constant that the original loads into
a saved register just before an inline call (such as a random draw that
can call `Isaac`) is often an inline function's parameter evaluated at
entry: `GetFloatMinMax(3.0f, 5.0f)` loads 3.0 first, where
`GetFloat() * 2.0f + 3.0f` loads it after the call.

<!-- archive: L2747-L2752 -->
- **Bit toggle shape:** `if (m_Values[i / 32] & bit) m_Values[i / 32] &= ~bit; else m_Values[i / 32] |= bit;`
  (index computed like Toshi's `TBitField::Set`) keeps two separate stores:
  the clear path stores straight to `off(rThis)`, the set path uses
  `stwx rV,rP,rT` where `rT` is the tested bit (known zero there) and `rP`
  comes from `mr rP,rThis; lwzu rV,off(rP)`. A pointer-based toggle
  (`*p & bit`) merges the stores into one; an `^=` gives no branch at all.

<!-- archive: L2753-L2757 -->
- **Vtable order follows class definition order (reversed):** two classes
  in one unit whose vtables both land there come out last-defined first.
  To put a small helper's vtable before the main class's (ADanny's enemy
  callback), define the helper after the main class (for example in the
  `.cpp` after the header include). Headers count too: a class header that
  includes another class's header for one member struct defines that
  class first. ASpriteShader.h included ASpriteMesh.h for its lock buffer,
  so the vtables came out material, shader, mesh instead of the original's
  mesh, material, shader; moving the struct to its own header and only
  declaring `class ASpriteMesh;` fixed the unit's `.rodata`.

<!-- archive: L2758-L2767 -->
- **Two constant stores in an if/else become "load one, maybe the other,
  one shared `ori`/store":** when the original shows
  `lwz r0,flag; cmpwi r0,0; lis r0,HI_A; beq L; lis r0,HI_B; L: ori r0,r0,LO; stw r0,...`
  (the second constant reuses `r0` right after the compare), the source
  stored a whole constant in each arm:
  `if (m_bEnabled) p->m = 0xFF00FF; else p->m = 0x7F00FF;`. Cross-jumping
  after register allocation shares the `ori`/`stw` tail, so both arms use
  `r0`. A colour picked into a local first (`c = b ? 0xFF0000 : 0x7F0000;
  p->m = c | 0xFF;`) is merged before allocation: the `lis` is scheduled
  above the compare and gets another register (AGUIFramedText fn_7F215554).

- **A ternary store vs an if/else of stores moves the next load:** with
  `p->m = f() == 0 ? 2 : 4;` the two constants merge into one store, and a
  global load from the following statement (a singleton for the next call)
  is scheduled after `mr r3,this`. Writing the same store in each arm
  (`if (f() == 0) p->m = 2; else p->m = 4;`, the stores share one `stb`
  after cross-jumping) lets that load move above `mr r3` as in the original
  (ASaveFile `ApplyVolumes`).

- **A float picked from one of two globals: `const` decides the shape.**
  When the original reads `bgt L1; lfs f12,A; b L2; L1: lfs f12,B; L2:`
  (one load in each arm) but the build loads one value before the compare
  and overwrites it in one arm (`lfs f12,A; ...; ble L2; lfs f12,B`), check
  how the two globals are declared. A load from an `extern const` float is
  treated as free of side effects and is hoisted above the branch; a
  non-`const` global (one that sits in `.sdata`, not `.sdata2`, is a
  writable variable anyway) keeps a load in each arm. Making
  `lbl_80195C0C`/`lbl_80195C10` non-`const` took APropSeesaw `GetReactionForce`
  from 22 to 1 differing instruction; the ternary and if/else forms gave
  the same code either way.

- **A constant stored in only one arm but loaded before the branch:** when
  the original loads a float constant (`lis; lfs`) in the block with the
  test and stores it in one arm only (`andi.; lfs f12,0.0f; beq; ...;
  stfs f12` in the `else if` arm), the source named it in a local before
  the `if` (`TFLOAT fY = 0.0f;` beside `fX` and `fZ`). A literal in the arm
  loads it in the arm, and the scheduler does not move it up: it moves an
  insn into an earlier block only when that block reaches it at least 40%
  of the time (`MIN_PROBABILITY` in haifa-sched.c), and an `else if` arm is
  two tests down (25%). Both arms using one pointer local (`AParticle
  *pShadow = m_pUnk8;`) kept one base register for all the stores
  (AProjectileShadow `UpdateAt`).

<!-- archive: L2768-L2773 -->
- **A constant's place in the pool follows where its value is first
  named, not where it is used:** fncmp can say VERIFIED while the pool
  order is wrong. ASkinShaderHAL::StartFlush passes 1.0 to a call after
  computing a colour with 255.0; the original's pool has 1.0 first, which
  `TFLOAT fNear = 1.0f;` declared before the colour code gives (a literal
  in the call puts it after 255.0). Same instructions either way.

<!-- archive: L2774-L2779 -->
- **A last test that returns the flag (`li r3,0; beq end; li r3,1; b end`
  with a separate `li r3,0` for the earlier failure):** an `if / else if /
  else` chain of returns, `if (!A()) return FALSE; else if (!B()) return
  FALSE; else return TRUE;`. Nested ifs give a shared `li r3,0` after one
  branch; `return B() ? TRUE : FALSE`, `B() != FALSE` and `!!B()` give
  `li r3,1; bne; li r3,0` (TGUIWidget::Serialise).


## A loop's `if (...) { ...; break; }` block placed at the end of the function

- **The block sits after the function's last statement and jumps back:**
  GCC 2.95's loop pass (`find_and_verify_loops`) moves a block that is
  entered by a conditional jump and leaves the loop with an unconditional
  jump (`if (c) { f(); bFound = TRUE; break; }`) out of the loop, to just
  after the next barrier at the loop's outer depth, and inverts the test
  (`cror un,eq,gt; bso` to the block instead of `bns` around it). It only
  moves it when such a barrier exists: with no jump after the loop the
  block stays inline and its constants get hoisted out of the loop. A
  `return;` as the last statement of the enclosing `if` body, before the
  function's cleanups, makes that barrier and puts the block where the
  original has it (AProjectileWaterSpray::Unk03).
- **Reading it backwards:** an error block (`ThrowError(...); return ...;`)
  that sits at the end of the function, far from its test, was inside a loop
  in the source and ended it; one that sits right after a loop's back jump
  was the `else` of an `if` whose `then` continues the loop (`if (!bFloat) {
  ...; } else { error }`): the jump before it is then unconditional, so it is
  not moved. A suffix block that ends a loop with `break` moves the same way,
  next to an identical block elsewhere, where cross-jumping merges them
  (TFileLexerUTF8::get_next_token: f/u suffixes inside the digit loop).
- In the same function: a copy loop `for (i < 4) dst[i] = v.AsArray()[i];`
  with `dst` a local `TFLOAT *` shares one index register for both sides;
  the original's separate destination pointer (`stfs 0(r9); addi r9,4`)
  came from indexing through a local object pointer,
  `(&pParticle->m_fUnk6C)[i]`. And a singleton read before an `if` that
  picks a call argument (`lwz` before the `cmpwi`) is a local taken first:
  `ACollisionManager2 *pManager = GetSingleton();` above the `if`.

## Reading a loop's induction registers

- **A pointer compared against an end address with no test before the
  first pass** (`cmpw rP, rEnd; ble top` at the bottom, `rEnd = base + 16`)
  is an index loop with a constant count, `for (i = 0; i < 3; i++)`, whose
  counter GCC's loop pass replaced by one of its derived pointers
  (`&table[i * 2]`). A source loop over the pointer itself
  (`for (p = table; p <= end; p += 2)`) keeps an entry test and compares
  unsigned (`cmplw`) (AWeaponAirBlaster::Update).
- **The order of the increments at the bottom of a loop** follows the
  source: an explicit pointer written in the `for` increment comes out
  where it is written (`ppFunction++, i++` gives the pointer's `addi`
  before the counter's), and the derived pointers GCC makes itself come
  after the counter. When a slot pointer's `addi` sits between the
  counter's and a derived one's, the source had that pointer explicitly
  (TGUIComponent::Deserialise).
- **A reference to the loop's element** (`TGUIElement &rElement =
  pElements[i];`) instead of repeating `pElements[i]` changed which derived
  pointer was increased first and let GCC hoist the loop's string
  addresses (TGUIComponent::Serialise).
- **Derived pointers are stepped (and started) in the reverse of the order
  the loop pass first meets them in the body**: GCC 2.95 adds each
  induction value it finds to the front of a list and emits the increments
  and start values in list order (the scheduler may still move the one the
  exit test reads first). `-dL` lists them as found ("Insn N: giv reg
  ...") and then as reduced ("giv at N reduced to"). An element pointer
  local at the top of the body (`AGroundParticle *pEffect = &m_aEffects[i];`)
  put the element's `addi` after the `m_afCharge[i]` index's; indexing the
  element at each use and testing its field through the class's inline
  accessor (`if (m_aEffects[i].HasParticle())`,
  `m_aEffects[i].SetAlpha(...)`) gave the original's order (the field
  read as `m_aEffects[i].m_pParticle` instead gave a different loop)
  (AWeaponAirBlaster::Update).
- **Hoisted float constants whose `lis` registers alternate r11, r9, r11
  where this build gives r9, r11, r9**: local-alloc takes each `lis`
  pseudo in order of priority (uses per insn of life after sched1, then
  birth order), gives it the first free base register, and stretches every
  life by one insn at each end so that neighbours never share a register.
  With each `lis` straight before its `lfs`, the first constant goes first
  and gets r9. In the original, another hoisted `lis` sat between the first
  constant's `lis` and `lfs` in sched1's order (`-dS`), so the second
  constant went first. Values leave the loop in the order the body uses
  them: taking the table pointer (`&s_aAirBlasterSphereDirections[i * 2]`)
  just before its use, after the call that uses the first constant,
  instead of at the top of the body put its `lis` there
  (AWeaponAirBlaster::Update; `-dl` prints "Register N in R").
- **Sums stored through two reference parameters:** `a_rWidth = ...;
  a_rHeight = ...;` reloads every array value the second sum reads after
  the first store (the reference may point into the array). When the
  original keeps one in a register across the first store, both sums were
  computed into locals first (TGUIFrameComponent::CalculateOptimisedSize).
- **A count-down loop with `subic.`/`bne` whose counter `li` comes after a
  hoisted constant** (`lis rC; li rN,1` before the loop) was written as a
  counting `for (i = 0; i < N; i++)`: GCC reverses it in the loop pass and
  emits the new counter's start after the constants it moved out. A
  hand-written `do { } while (--n)` keeps the `li` first
  (AUpgradeMenuPanel::Unk11, `for (i = 0; i < 1; i++) Update(fDt);`).
- **A counter that stays a count-up `cmpwi rI,N-1; ble` where the original
  counts down (`subic.`/`bne`), in a loop whose call takes both a value
  computed from the counter and a `?:` argument:** with the `?:` written in
  the argument list (`Throw(InputEvent(this, BASE + i, cur[i] == 1 ? DOWN :
  UP))`) GCC keeps `i` as a counter; computing the `?:` into a local just
  before the call (`EVENT_TYPE eType = ...; Throw(InputEvent(this, BASE +
  i, eType));`) lets it reverse the loop, and `BASE + i` becomes a register
  that starts at `BASE` and is incremented at the bottom. A separate
  `iDoodad` variable incremented by hand also counts down, but its start
  value is then set up before the hoisted event-temporary address instead
  of after it (TInputDeviceController::ProcessVirtualButtons).
- **A hoisted constant that comes after a derived pointer's `li rN,0`**
  was moved only in the second loop pass, after the first pass had added
  the derived pointer's start. `tools/loopdump.sh` shows it as "not
  desirable" in pass 1 and "moved" in pass 2: the original's loop was a
  few RTL insns smaller in pass 1. An existing inline setter for two
  stores of the constant (`SetAttachment(4, 4)` instead of
  `m_iUnk30 = m_iUnk2C = 4;`) was enough (AUpgradeMainPanel::Unk12).
- **A local struct whose address a loop passes to calls** sits in a saved
  register (`addi r28,r1,8` before the loop, `mr r4,r28` at each call)
  when it is declared inside the loop body; declared before the loop,
  each call gets its own `addi r4,r1,8`. Its fields are still read
  through `r1` either way (AModelLoader's file LOD loader, fn_7F060420).
- **Hand-made byte offsets from old drafts** (`iOffset += 0x14` and a
  cast) should become plain indexing, `for (i = 0; i < Size(); i++)
  m_pData[i].F();`: the loop pass makes the offset register itself, and
  the indexed form can order the setup differently (fn_7F061054).
- **An array index rebuilt each pass (`slwi r0,rI,2; lwzx rX,rBase,r0`,
  base hoisted, the shifted index kept in a register for a later `stwx`)
  where we get one derived pointer stepped by 4:** the original's loop
  counter is assigned again inside the loop, so the loop pass doesn't
  treat it as an induction variable and doesn't strength-reduce the
  index. In TMemory::Alloc the split path stores the new hole's free-list
  index in the loop counter itself (`uiNodeId = MapSizeToFreeList(...)`
  before returning) instead of a new local.


## Findings from TRenderInterface

- **A compiled-out assert can leave its null test behind:** when the
  original compares a pointer into a saved CR field (`cmpwi cr4, rN, 0`,
  with `mfcr`/`mtcrf` around the function) before a call and branches on it
  after the call, look for an assert block in the reference source. OpenJPOG's
  `if (a_pParent && a_pParent->IsDying()) { TASSERT(...); }` with the assert
  compiled out still evaluates `a_pParent != 0`, and the later
  `if (a_pParent == TNULL)` reuses that compare (`TRenderInterface::CreateResource`).

- **A loop on `it != end` that jumps to its test at the bottom and builds a
  0/1 there (`li 1; cmpw; bne; li 0; cmpwi`), where the original has the
  test at the top against a constant and a plain `cmpw; bne` at the
  bottom:** the iterator's `operator!=` is written `return !(*this == it);`.
  The materialised value makes the exit test too complex for the jump pass
  to copy to the top of the loop. Written through `==`, the test stays
  simple and the loop is rotated (`TArray::Iterator`, PProperties::Sort).
- **A `while (test)` that reads through an inline function is never copied
  to the top:** the jump pass copies a loop's exit test only if it has no
  label, no call and at most 20 insns, and an inlined function (even
  `peek() { return a[i]; }`) leaves its return label in the test until a
  later pass. Its loop starts with a jump to the test at the bottom. A
  direct read (`a[i]`) is copied (TFileLexerUTF8::get_next_token's digit
  loop; the original's still differs there).

## Findings from TGUIFont::BreakStringEuropean

- **A loop that tests at the top and ends with `b top` (not rotated), where
  ours jumps to the test at the bottom:** `expand_end_loop` (stmt.c) moves
  the code from the loop top up to the last jump to the loop's end label
  (found in the first 30 insns) to the bottom, unless that jump is the
  loop's last insn. Write the exit as the `else` of the body:
  `while (TTRUE) { c = s[i]; if (test) { n++; i++; } else break; }`. The
  `break` in the `else` is then the last insn, so nothing moves, and the
  jump pass threads the test's branch straight to the loop end. A
  `while (test)` or a leading `if (!test) break;` both come out rotated.
- **`lhz r0; ... mr rN, r0` where ours loads straight into `rN`:** the value
  comes back from an inline function (a `TString16::operator[]` returning a
  reference, `wcChar = a_rString[iPos]`), whose result pseudo is copied
  into the variable. Reading `a_rString.m_pBuffer[iPos]` directly loads
  into the variable's register.

## A constant hoisted out of a loop because an inline sets it early

- **The original keeps a constant (`lis r18,0xFF00; ori r18,r18,0xFF`)
  in a saved register before the loop, but it's built inside the loop here
  (`tools/loopdump.sh` says "life 3 ... not desirable"):** loop.c moves a
  constant only if threshold × savings × lifetime reaches the loop's real
  insns, and the lifetime is counted from its set to its last use. In the
  original the value was set earlier than its one store: an inline
  constructor that computes its default colours into locals first
  (`TUINT32 uiRed = Colour(1, 0, 0, 1); ... m_ui1C = uiRed;`) gives the
  longer lifetime, the hoist, and the original's frame size
  (AGUISaveSlotRecord's constructor in ASaveSlotScreen::Unk01 and
  AGoddardSlotSelect::OnInsertion).
- **The same for a global read in a loop** (`lwz r18, g@sda21` before
  the loop in the original, `lwz r0, g` before each store here): a
  `const` global stored straight into a member
  (`p[i]->m_iUnk3C = g;`) has lifetime 1 and stays in the loop. Through
  an inline setter (`p[i]->SetColour(g)`) the load comes before the
  address load, the lifetime is 3, and loop.c hoists it into a saved
  register. Locals copied from the globals before the loop give the same
  registers but put the loads in the wrong order in the preheader
  (Unk7F1D08E0 `Create`).

## Two induction registers for a numbered-name loop

- **The original keeps two counters in a loop that builds names like
  `"tt_part%d"` from 2 up (one compared, one passed to `Format`):** write
  the loop from 0 and pass `i + 2`: `for (TINT i = 0; i < 3; i++)
  str.Format("...%d", i + 2);`. Strength reduction then makes the second
  register. A loop written `for (i = 2; i < 5; i++)` has one counter and
  different compares (APropCalamitousBarrier, APropWater `ProcessParams`).

- **`mr r3, rThis` before the first call: early return vs body inside an
  `if`.** With `if (a && b) { Call(); ... } return 1;` the first call reuses
  the incoming r3 (post-reload CSE knows r3 still holds `this`, as no label
  lies between). The original's `if (!a || !b) return 1; Call(); ...` leaves
  a label before the call, so `this` is copied back (`mr r3, r29`)
  (AFloatHudElement::Draw, 93 -> 94 insns, matched).

- **`return` instead of `break` in a case that ends like an earlier early
  return.** When a `switch` case (or an `else` inside one) ends with the same
  calls as an `if (...) { ...; return TTRUE; }` before the switch, write
  `return TTRUE;` there too: with `break` the case's copy of the calls is
  kept (it jumps to the switch's end, not to the shared return), with
  `return` cross-jumping merges the copies the way the original does
  (AGoddardSaveState::OnUpdate, matched after a long time 2 instructions off).

- **Code after an if/else scheduled as if it were in each branch: the
  source had a copy in each branch.** Cross-jumping (jump2) runs after
  `sched2`, so each copy of a duplicated tail is scheduled together with
  the code before it in its branch, and only then are the copies merged
  into one. Signs in the original: a branch ends with a call whose argument
  setup is in an order only a following call explains (`li r4,0` before
  `mr r3,rX` for `GetString(0)`, as when another `li r4` follows in the
  same block), and the join's stores use the call's `r3` directly (no
  `mr r0,r3`). With one copy after the join, `sched1` moves the next call's
  `r3` setup above the join's store of the result, so the result needs
  another register. AWeaponUpgradeItem `fn_7F1D3274` (24 -> 0): an inline
  `UpdateLevelText()` (set the label's text, then its width) called at the
  end of both branches. Same with one store: AGhost `SetFloating` had
  `x = a ? f | 0x108 : f | 0xA; p->m_iUnk24 = x;` where the original stores
  in each arm (the shared `stw` sits right at the join label): the store
  then isn't in the join's block, so a load there whose address may alias
  it (another base register) is free to go first (1 -> 0, unit linked).

- **Registers of values live across a loop swapped, with the code the same:
  the loop was longer before cross-jumping.** Global-alloc takes pseudos in
  order of `floor_log2(refs) * refs / live_length * 10000`, cut to an
  integer, then by pseudo number. Five class addresses hoisted out of a loop
  (`lis`, one use each) had live lengths 330, 328, ... 322 (2 per insn), so
  the first two got priorities 90 and 91 and were allocated in the wrong
  order. In the original, two of the `else if` branches had the same body
  (`else if (IsA(&AShield::ms_oClass)) { X } else if
  (IsA(&APropInteractable::ms_oClass)) { X }`, here written as one `||`
  test): cross-jumping merges the copies after allocation, so the final code
  is the same, but the longer loop (lengths 364 and 362) gives both 82 and
  the lower pseudo number wins (AProjectileAirBlastGrenade `UpdateExplosion`). The live lengths are the
  "Register N used R times across L insns" lines of `-dl`; a permuter result
  that adds a dead statement (a self-assignment) is a sign of this. The
  same goes for two flags swapped outside any loop: APlayerEntity
  `ConsiderTarget` had an empty `else if (near) { }` branch before the four
  result stores; the original stored the result in that branch too and
  returned, so the flag stored last had two more uses before the copies
  were merged and won the tie. A `switch` can do the same: in ANTCharEntity
  slot 25 (`SetState`) `this` and the state were in each other's
  registers (23 uses over 141 insns against 24 over 137); writing
  `case 2: case 3:` and `case 0xB: ... case 0x81:` as two cases with the
  same body (merged with case 1's copy afterwards) gave `this` the extra
  field reads that put it first.

- **Packing four float channels: convert into locals first when the last
  channel's `lwz` comes earlier.** In `(TINT)(r * 255.0f) << 24 | (TINT)(g *
  255.0f) << 16 | (TINT)(b * 255.0f) << 8 | (TINT)(a * 255.0f)` the RTL
  order is convert r, g, then `or(r, g)`, then convert b, a. The alpha's
  `lwz` from the shared conversion slot and `or rR,rR,rG` tie in both
  scheduling passes (same priority, register weight and number of
  dependents), so the earlier insn wins: the `or`. The original loads the
  alpha first: `TINT iR = ...; TINT iG = ...; TINT iB = ...; TINT iA = ...;
  colour = iR << 24 | iG << 16 | iB << 8 | iA;` puts all four conversions
  before the `or`s (ASaveSlotScreen::Unk01 and AGoddardSlotSelect::OnInsertion,
  2 off each, both matched and linked). To find such a tie, run
  `tools/schedrank.py SRC FUNC A B` with the two insns' UIDs: it reads
  the compiler's own dependence table (`-fsched-verbose-5`: priority,
  latency, dependents per insn) and names the key of `rank_for_schedule`
  that separates them. ProDG's latencies differ from stock GCC 2.95.2's
  `rs6000.md` (`fmuls` 1, a float store 2), so don't compute priorities by
  hand. When priority decides (ARenderer `fn_7F055CD0`: the fog's x
  store has 16 through the anti dependence on the z channel's reload of
  `f0`, the `0.0f` load 12), moving statements can't flip the order; the
  original's dependence graph differs.

- **A store with too many dependents: the scheduler's pending-list
  flush.** `sched_analyze` keeps lists of the memory reads and writes since
  the last call or flush; at the first store after they reach 33 entries
  it flushes them (`flush_pending_lists`). That store then depends on every
  pending access, and every later memory access in the block depends on it
  (anti dependences even for distinct stack offsets). The extra dependents
  win `rank_for_schedule`'s key 4 when priorities tie, so the flushing
  store is issued before an equally urgent load
  (APropGeneratorMain::AimBeam: the row copy's `stw r11,32(r1)`, uid
  1903, 6 dependents, beats `lfs f0,24(r1)`, 4; the original has the load
  first, so its flush fell on another store). `tools/schedrank.py` shows
  the counts; a flush point is a store whose later stores to other offsets
  list it as `REG_DEP_ANTI` in a `-dR` dump. The flush point moves with the
  number of memory accesses before it in the pass's input order.

- **Argument setup swapped before a call: check the callee's return
  type.** A call to a function that returns a value is `(set (reg r3)
  (call ...))` in RTL, so the next write to `r3` after it depends on the
  call; a `void` call only clobbers `r3`, and that next write gets an
  output dependence on the earlier `mr r3, ...` (argument setup) instead.
  That one extra dependent decides `rank_for_schedule`'s key 4 between the
  `r3` and `r4` setups. AKeyFrameLibraryManager::UnloadAllLibraries had
  `addi r4,r31,32` before `mr r3,r29` for `TMutexLock::Create` (the `r4`
  setup had the extra dependent: the next call's `mr r4,r30`); declaring
  `Create` as `void`, as OpenBarnyard does, gave the `r3` setup the same
  count and the original order (it and `UnloadLibrary` matched; the
  callee's own code compiles the same). The mirror case: AZombieBase
  `fn_7F1A4FF8` had `mr r3` first where the original sets `r4` first;
  `AGhost::AcceptsTarget` ends with a call, and returning that call's `TBOOL`
  (`return ...->SetPossessTarget(a_pEntity);`, same code for the callee) matched
  it. Only a callee whose return value can't be seen in its own code (it
  returns `*this`, or the result of a call at its end) is open to this.
  A constructor counts as returning a value (GCC 2.95's constructors
  return `this`), while a function that returns a struct through the
  hidden pointer in `r3` doesn't: the four instructions at `fn_7F0A8634`
  (`mr r9,r3; stw r5,0(r9); stw r4,4(r9); blr`) compile the same as
  `AFollowPositionsIterator(AFollowPositions *, TINT)` and as
  `AFollowPositionsIterator AFollowPositions::GetIterator(TINT)`, but only the
  second gave the caller its `mr r3` before `mr r4`. `tools/schedrank.py`
  lists the dependents that only one of the two insns has, with their RTL.

## A store through a pointer before a load from a local

- **When the original stores through a pointer and only then loads a local
  (whose address was passed to a call), the pointer had no known base for
  the first scheduling pass.** GCC 2.95's alias analysis
  (`alias.c`, `base_alias_check`) gives every pseudo set once a base: an
  argument (`this` and anything computed from it, like `&m_oMember`), a
  symbol, or the stack. A stack reference never aliases a pointer with a
  known base, so sched1 moves the local's loads (they feed a multiply, so
  they have the higher priority) above the stores. A pointer with no base
  (a pseudo set more than once, loaded from memory, or a call result) may
  alias anything, so the loads wait for the stores, and the second pass
  keeps that order. ASSeqState::OnInsertion: the original writes
  `m_oUnkD0`'s 0x2C/0x30 through `addi r30,r31,0xd0` before reloading the
  dimensions from the stack; reassigning the pointer in an `if`
  (diagnostic only) reproduces the original's block exactly, a pointer set
  once from `&m_oUnkD0` does not. Pointers loaded from members
  (`m_pText->m_iUnk2C = ...`) behave like the original by themselves.
- **The natural source of such a pointer: an inline member function called
  on a member object.** Inlining copies `&m_oMember` into a new user
  variable for the inline's `this` (`integrate.c`, `process_reg_param`),
  and that copy has no pointer flag (`-dl` shows `user var` without
  `; pointer`). `find_base_term` only takes an argument's base (`this` and
  anything computed from it) through a register with the flag, so every
  access `off(rCopy)` has no base and stays in order with stack stores.
  CSE then uses that copy for the member's other accesses too, as long as
  nothing computed `&m_oMember` into a flagged register first (a pointer
  or reference local, or `&m_oMember` passed to a real call: an
  `ADDR_EXPR` in a register is flagged). Fixes (ProDG 3.7):
  ASSeqState::OnInsertion `m_oUnkD0.SetAttachment(7, 7);` with no pointer
  local (9 -> 0); ABeamEffect::StretchModels `if (m_vUnkA0 == a_rStart)`
  with an inline `TVector4::operator==` that calls `IsEqual`, so the
  `m_vUnkA0 - a_rStart` temporary is stored component by component
  before each next `m_vUnkA0` load (26 -> 0); the same `==` brought
  AEnemy::MeleeAttack from 202 to 18. So when the original keeps a
  member's loads after stack stores (or its stores before stack loads),
  look for an inline called on the member, and drop pointer locals to it.
  The reverse holds too: when the original moves a load through the
  member's register above stack stores and yours keeps it behind them, the
  original had the address in a flagged register first. ADoomsdayTrooper::
  UpdateCharge calls `GetMotor()` and `GetNavigator()` on `m_oComponents`;
  with `AEntityComponentList &rComponents = m_oComponents;` used for both (and for
  `m_pMotor`) the navigator load goes before the goal's stores as in the
  original (5 -> 0).
  The member can also be the argument of an inline: `VEC_ZERO == m_oX`
  makes `&m_oX` the inline `operator==`'s reference parameter, again an
  unflagged copy. AJellyFish::Tick passes `m_oUnk1B0, m_oUnk1C0` by
  value right after testing `m_oUnk1C0`; with
  `(TVector4::VEC_ZERO == m_oUnk1C0) != TTRUE` the second copy's loads
  wait for the first copy's stack stores as in the original (18 -> 0);
  `VEC_ZERO.IsEqual(m_oUnk1C0)` puts `&m_oUnk1C0` in a flagged register
  and lets the scheduler interleave the two copies.

## A field store with its own loop pointer: `(a + i)->field`

- **A loop that stores to a field of `a[i]` through a pointer register of
  its own (`addi r28,r1,0x3c` before the loop, `stfs f30,0(r28)`,
  `addi r28,r28,0x10`) next to the `&a[i]` it passes to a call: the store
  was written `(a + i)->w = x`.** `a[i].w = x` shares `i*16` with `&a[i]`
  and gives `stfsx f30,rCount,rBase` with a counter from 0 and one more
  saved register; a reference (`TVector4 &r = a[i]; r.w = x;`) folds the
  store into `12(rPoint)`. Only the pointer-arithmetic form gives the
  original's separate pointer that starts at the field's address
  (AZombieBase::IsSummonSpaceFree).
- **The next vertex of a triangle (`i == 2 ? 0 : i + 1`) as an index
  select:** the original's `addi r7,ri,1; cmpwi ri,2; bne; li r7,0;
  slwi r0,r7,2; lwzx r9,rBase,r0` comes from `TINT iNext = i + 1; if (i ==
  2) iNext = 0; ... a[iNext]`. The conditional written inside the
  subscript, `a[(i == 2) ? 0 : i + 1]`, is folded into the address and
  gives a pointer select instead (`mr r7,rBase; beq; add r7,r7,r0;
  lwz r9,0(r7)`). `i + 1` stays in a saved register for the loop's
  increment either way (TMath::SweptSphereVsTriangle).
- **A compare whose result nothing uses (`lbzx; cmpwi r0,1` and then straight
  on):** the leftover of a conditional jump deleted by the last jump pass.
  That pass runs after sched2, and after reload with sched2 on jump.c's
  `delete_computation` deletes only the jump ("the schedulers do not keep
  REG_DEAD notes accurate"), so the compare and the loads feeding it stay.
  The jump became useless late: a branch around code that was removed
  between CSE and the last jump pass (flow removes a dead register set;
  CSE's trivially-dead pass and the jump pass after CSE would remove the
  compare too). Two identical arms with a call are not it here:
  `if (c) f(0); else f(0);` kept both calls (identical after reload, but
  not cross-jumped) (Unk7F2247B0 slot 15, still open).
- **A chain of name tests whose bodies the original shares (`beq` from
  several tests into one body) and whose loop keeps every `lis` inside:**
  two separate causes, both in Unk7F064A8C `fn_7F064D8C` (66% -> 100%).
  (1) The loop test called the vector's out-of-line `Size()` and each use
  read the vector through its owner (`pMesh->m_vecGroups.Size()`,
  `pMesh->m_vecGroups[i]`): GCSE moves the shared `&pMesh->m_vecGroups`
  onto the loop entry, `tools/loopdump.sh` calls the loop "phony", and
  nothing is hoisted or strength-reduced (`mulli` each pass, as in the
  original). A `pGroups` pointer made before the loop hoisted eleven
  string addresses into saved registers instead. (2) A three-way
  `a || b || c` test gives its body a label with two uses (the first two
  tests' `beq`), and a label with more than one use ends CSE's extended
  basic block (`cse_end_of_basic_block` stops at any `CODE_LABEL` it
  doesn't jump to itself). The body then recomputes the element offset,
  GCSE replaces that with a copy (`mr r7,r8` after the `mulli`), and the
  body no longer equals the earlier `a2 || b2` body, so it isn't
  cross-jumped. Written as three `else if`s with the same body, each body
  stays in CSE's path and the copies cross-jump into one after reload. A
  two-way `||` is fine: only the first test jumps to its body.
- **A second `p ? p->a : 0` test on the same field shares the first's
  load and compare (no reload of the global, one `cmpwi` for both
  `beq`s) where the original reloads and tests again:** CSE's
  `-fcse-skip-blocks` follows the first test's jump around its one-load
  block, so the second accessor's loads are in the same path and become
  the first's. OPCODE's accessors read the field through one more inline
  accessor (`mTouchedPrimitives ? mTouchedPrimitives->GetNbEntries() : 0`,
  `Container::GetNbEntries()` returning the field), and with that the
  original's reload and second test come back (Unk7F064A8C `fn_7F065CCC`
  and `fn_7F065F5C`). `fncmp ... -- -fno-cse-skip-blocks` is the quick
  test.
- **The pointer copy before a counted loop's entry test (`mr r28,r11;
  cmpwi; ble`) where the original copies it after (`cmpwi; ble; mr
  r28,r11`):** the loop read `*pFaces++` with an otherwise unused
  counter. Read as `pFaces[i]`, the loop pass strength-reduces the index
  into a new pointer set in the preheader, after the entry test, as in
  the original (the counter still becomes the `subic.`/`bne` down
  counter). Same Unk7F064A8C functions.
- **The `return TFALSE` of an early test placed after the final return's
  code (`beq` to a `li r3,0` at the end, after `li r3,0; b`):** the
  source was `if (pBox->GetContactStatus()) { ...; return iHits > 0; }
  return TFALSE;`, not an early `if (!...) return TFALSE;` (which puts
  `li r3,0; b` right after the test) (Unk7F064A8C `fn_7F065F5C`).
- **An assignment's `this != &other` test hoisted out of the loop into a
  saved condition register (`mr r30,r23; cmpw r30,r20; mfcr r28` before
  the loop, `mtcrf 128,r28` before the `beq` inside it):** the test
  compares a copy of `&it` (`r30`), which the loop pass moves out first,
  so the compare follows it. The copy came from `Iterator itNext = ++it;`:
  the copy constructor reads through the reference the inlined
  pre-increment returns (one field is loaded as `lwz r0,4(r30)`), and
  `it = itPrev;` then uses the same register as `this`. With `++it;
  Iterator itNext = it;` the compare stays in the loop (`cmpw r23,r22`;
  `loopdump.sh` prints it with lifetime 1, "not desirable") and the
  function is 4 instructions shorter (Unk7F218EAC `fn_7F219108`, 151
  differing to 0).

- **A `while` loop the original enters with `b TEST` (test only at the
  bottom), with an equality test: free the test's registers before it.**
  jump.c copies the bottom test to the loop's top; the last jump pass turns
  the copy back into `b TEST` only when the copy and the bottom test got
  the same hard registers (`lwz r0; clrrwi. r9,r0,2` both times). In
  TMemory::TestMemIntegrity the `uiMaxNodes = size / 12` chain
  (`lwz; mulhwu; srwi; mtctr`) was written after the struct stores, so
  sched1 overlapped it with the copied test and the copy got other
  registers (the test stayed at the top and the whole entry block was
  scheduled differently: 144 differ). Computing it right after the values
  it starts from gave the original's `b TEST` and its entry block (41).
- **One exit through a flag: `{ bResult = TFALSE; goto end; }` at each
  failure.** Signs: one call of the lock's destructor, the result kept in a
  saved register across it (`li r31,0` before the call, `mr r3,r31`
  after), and failures as `beq NEXT; b FAIL` pairs: each site's
  `li r31,0; b end` is merged into one copy by cross-jumping after
  register allocation, too late for the `if` to be inverted into one
  `bne FAIL`. `return TFALSE` instead gives a destructor call per return
  and `li r3,0` after it; a shared `fail:` label gives `bne FAIL`.
- **A later loop's pointer in the same register as an earlier loop's, and
  allocated after every other variable of its loop: it is the same
  variable.** Reusing `pNode` (the first loop's node) for the free-list
  walk gave it the whole function's live range, so global-alloc's priority
  put it last (r7, as in the original); a new `pHole` came first (r11) and
  rotated r7-r11 in the second loop (TestMemIntegrity, `tools/varmerge.py
  --reuse` looks for this).
- **Calls before `return 1` merged into one here, separate in the original
  (each `bl X; b L` with one `li r3,1` at the very end):** cross-jumping
  merges the code before a jump with the code that falls into its target,
  so our tails joined the last `PushBack; return 1;`, which fell into the
  shared return. In the original nothing falls into the `li r3,1`: the
  success return is the function's last statement, with the failure path
  wrapped in the test (`if (IsBlocked(iResult)) { ...; return -1; } return
  1;` instead of `if (!IsBlocked(iResult)) return 1; ...; return -1;`).
  The test then becomes `beq` to the end (AAIPathFinder::PathFindLocal_Imp,
  500 to 486 differing with the call sequence right). The same function's
  struct copies from a local read the frame directly in the original
  (`lwz 0x18(r1)` .. `0x24(r1)`) where a plain `p->m_v = vLocal` copies
  through an address register: the copy was inside an inline function
  taking the vector by reference (`InitWaypoint(p, vGoal, r)`), and
  integration puts the frame address back (486 to 383).
- **A statement after an `if`/`else` inside a loop, where the original
  hoists its constant and shares the branches' last call: write it at the
  end of each branch.** APropTravelator's `MoveEntities` ends its loop body
  with `m_oEntries.At(i).m_fUnk04 = 0.0f;` after an `if (char) {...} else
  {...}`. Only the `if` branch loads `0.0f` earlier, so GCSE's PRE gives the
  constant's high half one pseudo set in three places (one per path,
  inserted at the end of the `else` blocks): the loop pass can't move a
  register set more than once (`tools/loopdump.sh` lists the store's load
  as "not desirable", life 1), and the `lis` inserted after the `else`
  branch's virtual call stops jump2 from cross-jumping the two branches'
  `mtlr; blrl`. With the store at the end of both branches, each branch
  computes the high half once, loop.c combines the equal invariants (their
  lifetimes add up) and moves the `lis` and the `0.0f` out of the loop,
  and jump2 merges the identical `mtlr; blrl; store` tails, as in the
  original (220 differing instructions to 0).
- **A counted loop that keeps a local's address in the loop (`addi r3,r1,N`
  before a call each pass) and steps the count at the bottom (`subic.;
  bne`, no test before the first pass beyond one `ble` after the setup):
  write a plain `for (i = 0; i < n; i++)` with no `if (n > 0)` around it.**
  The `for` loop's top test, duplicated before the loop, ends the block
  that falls into the loop label, and its other edge leaves the loop, so
  GCSE's PRE has no block end where the body's `&fSin`/`&fCos` are
  anticipated and leaves them in the loop. With an `if (n > 0)` guard jump
  threading folds the repeated test away, the guard's block becomes a
  preheader, and PRE moves the addresses into saved registers; a `do`
  loop does the same, and `while (i--)` keeps them in the loop but tests
  at the top. loop.c then reverses the unused counter into the
  `subic.`/`bne` count-down. Invariants loop.c hoists land after the
  `ble` (AProjectileDoomsdayLaser `Unk03`, 207 differing to 0 with the
  next note).
- **The same difference computed twice where the original has two `fsubs`
  (and reloads the constant later):** write each as `x = 1.0f; x -= t;`.
  `TFLOAT a = 1.0f - t, b = 1.0f - t;` lets CSE reuse the first result
  for the second (one `fsubs`, and the `1.0f` stays in a register for a
  later use). Assigning to `a` itself invalidates CSE's `(minus a t)`
  entry, so `b -= t` is computed again, and with both registers changed
  a later `1.0f` is loaded again from `.rodata`, as in the original
  (AProjectileDoomsdayLaser `Unk03`'s fade alpha and scale).
- **Two count-down loops (one after each side of a test) where you wrote
  one loop with an `if` on a loop-invariant value inside:** ProDG doesn't
  unswitch loops, so the source had the `if` outside two loops. In
  `APowerupEffect::fn_7F1F97E4` the original loads three models in one loop
  when the name isn't empty and clears them in another;
  `if (!a_rModel.IsEmpty()) { for ... } else { for ... m_aoModels[i] = TNULL; }`
  verifies (80% to 100%). A sign of it: the else loop tests the `TRef`'s
  new pointer with a compare saved before the loops (`mcrf`/`mfcr`,
  `mtcrf 128`): CSE used the length's register, known to be 0 on that
  side, for the `TNULL`. `IsEmpty()` gave the original's `srwi.` test next
  to the `srawi.` one; `Length() != 0` gives only `srawi.`.
- **A guard before a `for` loop whose loop has no top test in the
  original: write the guard as the loop's own condition.** `if (m_usCount
  > m_usUnkCE) { for (TUINT i = m_usUnkCE; i < m_usCount; i++) ... }`
  keeps a second, duplicated top test (`cmplw; bge` before the loop
  label), and the flag tests set up before the loop stay in GPRs. With
  `if (m_usUnkCE < m_usCount)` (the same operands in the same order as
  `i < m_usCount` with `i = m_usUnkCE`) jump threading drops the
  duplicated test, and loop.c hoists the body's invariant flag compares
  into condition registers (`mfcr`/`mtcrf 128` as the original), in
  `Unk7F226548`'s `fn_7F228200` (88.6% to 91.2%). fncmp's differ count
  rose there (a register cascade) while objdiff's fuzzy match went up:
  check the report when a structural fix shifts registers.
- **Early exits that all branch to one `mr r3,rN` before the epilogue
  (`rN` holding a result flag) are `goto done;` to the function's one
  `return bHit;`.** `return bHit;` at each exit loads the value CSE knows
  the flag holds there (`li r3,0; b` / `li r3,1; b` blocks, merged by
  cross-jumping), even right after `bHit = TTRUE;`. A `goto` may not jump
  past a local's initialisation (TVector4 has a constructor): put the code
  after the first exits in one block that ends before `done:`. Separate
  blocks per loop let their locals share stack slots (a smaller frame).
  TMath::SweptAABBVsTriangle went from 344 to 4 differing; nested `if`s
  for the exits before the loops give the same code.
- **`li r3,K` before a null test, then `beq END; mr r3,..; bl f; b END`
  inside a loop: `iResult = K; if (p) iResult = f(p); return iResult;`.**
  `if (p) return f(p); return K;` there gives `bne X; li r3,K; b END`
  with the call block moved out of the loop by `find_and_verify_loops`;
  a ternary keeps both arms (`beq; call; b; li r3,K; b`). Only a
  constant assigned first and overwritten in the `if` lets jump.c set
  it before the test (AAIMoveProbe::SteppedGroundTest).
- **The last `if`'s block first and the `else` falling into the
  epilogue in the original, the other way round here:** with `if (c) {
  A; return X; } B; return Y;`, jump.c's "if (foo) bar; else break;"
  rewrite sees two ranges that both end in a jump to the return label
  right after them and swaps them (inverting the test). Assigning a
  result variable in both arms (`if (c) { A; iResult = X; } else { B;
  iResult = Y; } return iResult;`) leaves the second arm without a jump
  and keeps the order (same function, 81.8% to 86.5% with the item
  above).
- **The original re-tests a condition it already passed (`mtcrf 128,rN;
  ble` twice in a row, the second on the outer test's saved CR) between
  sibling blocks:** the source wrote flat tests (`if (a > 0 && b > 0)
  {...} if (a > 0 && c > 0) {...}`), not `if (a > 0) { if (b > 0) {...}
  if (c > 0) {...} }`. Jump threading doesn't remove the repeated `a > 0`
  test after the first block (AGUIDisplayContext::DrawPartialTiledSection's four
  corners: 1300 -> 1303 instructions, 330 -> 35 differing).
- **An index multiply kept inside a loop for one statement and taken
  from before the loop for another** (`mulli r8,rK,0x24` in the loop
  body for the second store, the first store using the copy made
  before the loop): the element address was a built-in subscript
  (`v.Data()[k].m.F()`, `&p[k]` passed on), not an inline
  `operator[]`. Taking such an address into a register (an inlined
  member's `this`, a reference) makes `force_operand` build it in that
  one register (`X = k * 36; X = X + base; X = X + off`), and an
  inline `operator[]`'s return value is built in fresh pseudos instead.
  With one register, CSE can't reuse the first `k * 36` for the second
  (X was overwritten), GCSE replaces only the block's first occurrence
  with the value from before the loop, and the loop pass can't move
  the second (X is set more than once in the loop). With `operator[]`
  both statements share one hoisted copy (`mr r28,r30` before the
  loop, one instruction more). TModel::LoadTRB(): `Data()[k]` for every
  group access matched it, including the `lwzux` of the name and the
  base-first `add` of SetSize's `this`.

## Several early `return TTRUE` checks written as one condition

- **A compare reused from a callee-saved CR field (`cmpwi cr3,rX,-1`
  early, a bare `bne cr3` after calls) where ours compares again, and
  early returns that jump straight to one shared `li r3,1; b exit`:** the
  source had the checks in one `||` condition (`if ((n == -1 && *s == 0)
  || n == 0 || !(table[c] & 3)) return TTRUE;`). Separate `if`s jump to
  the next check's label from two places, so that label has two uses and
  CSE's jump following stops there; with `||` the `&&` part falls into
  the next test, CSE follows the jump, and the later `n == -1` test reuses
  the first compare (its CC pseudo lives across the calls in cr3). In a
  loop, `if (c < 0 || (!(t[c] & 7) && c != '_')) return TTRUE;` keeps the
  return block as the fall-through the other copies cross-jump to.
  PPropertyWriter::string_needs_quotes: 57 to 0, with the table indexed as
  `*(c + table)` for `lbzx rD,rC,rT` (index register first).
- **When CSE follows a conditional jump (cse.c `cse_end_of_basic_block`):**
  only when the target label has that one use and either the code before
  the label ends in a barrier (`-fcse-follow-jumps`) or the jump skips a
  block with no labels in it (`-fcse-skip-blocks`). A loop in the skipped
  block has labels, so a value known before an `if (n > 0) { loop; ... }`
  is recomputed after it (AAnimatableObject::Update's destructor `this`:
  `addi r3,r1,8` here, the earlier `&oEvents` register in the original).

## An empty `do {} while (0)` matches some near misses, but it is not this build's TASSERT

- **What it does:** an empty `do {} while (0)` emits no instructions but
  leaves loop notes. Before loop.c, CSE ends its path at a
  `NOTE_INSN_LOOP_END` (`cse_end_of_basic_block`) and won't follow a jump
  whose target label has one just before it; the first scheduler treats
  the notes as a barrier; live ranges and so register choices shift. A
  sweep that put one at every statement boundary of every differing
  function (2026-12-19, about 180 functions) matched six exactly
  (ANTCharEntity `fn_7F07C2F0`, TGUIDeserialisable::Deserialise,
  APropDoorHold `Tick`, APropWaterCrater `ProcessParams`, ACalamitous
  `UpdateMoveStates`, AModel `fn_7F05B290`) and improved 77, several of
  them from dead code after a `return` (`tools/emptyloop.py SRC "DEF("
  NAME` repeats this for one function).
- **Why it is not used:** OpenBarnyard's release macros
  (`do {} while( TFALSE )`) are the fan project's own, in an `#else` that is
  never compiled. This build's release `TASSERT` is compiled out completely,
  calls included: `TTask::Create`/`CreateFailed` call `IsCreated` once,
  `TRenderInterface::CreateResource` drops `TClass::IsA`, `EndScene` drops
  `IsCreated`/`IsDisplayCreated`, `T2ObjectPool::DeleteObject` drops the
  virtual `IsAddressInPool`, `TString8::CompareNoCase` drops
  `IsIndexValid` (Neon's review 6). A call that stays where a reference
  source asserts (`TPString8Pool::Remove`'s `m_oMap.End()`, `EndScene`'s
  `IsEmpty()`) is the test of an `if` whose body was the assert
  (`if (it == m_oMap.End()) {}`, OpenJPOG's pattern, as in
  `CreateResource` below). An empty loop at real Toshi assert sites breaks
  matched code: in `T2Array::operator[]` 17 of 133 callers,
  `TSingleton::GetSingleton` 2, `TBitField::Set` 1,
  `TRenderInterface::CreateResource`/`DestroyResource`, `TFreeList`'s
  constructor, `TString8`/`TString16::Format`, `TArray::SetNumElements` 5
  callers. So an empty loop that makes a function match is a hint about
  which pass is off (a CSE path or a scheduling region ending there),
  not source to commit; look for the natural form. APropDoorHold's match
  was a plain `for (i = 0; i < n && arr.GetArray()[i]; i++)` loop instead
  of a hand-written do-while pointer walk (Neon's review).
- **The same goes for a dead test:** a test whose result nothing uses
  (`TASSERT(!s.IsEmpty())` with an evaluating macro, `if (!s.IsEmpty()) {}`,
  `s.GetString8();`) also ends CSE's path, and many such statements give the
  same match, so one of them is no evidence (APropWaterCrater
  `ProcessParams`: nine different ones verify). TGUIDeserialisable::Deserialise
  matched instead with `TGUIPropertySpec::GetEnumCount` written as an `if`
  with two returns rather than `?:` (Neon's review 6).

## Same instructions in another order in a formula: search the order of the operations

When a function without branches differs only in the order of its instructions
(and so in registers), the source's operations came in another order. Terms and
statements moved around may never reach it: `TQuaternion::operator*=` didn't
match in about 250,000 such spellings. What found it (2026-12-23):

1. Write every load, product and sum as its own local, one per line. Any legal
   order of those lines is then one version of the function.
2. Search the orders with random moves (200 functions per file compile at once:
   thousands of versions in seconds), scored by how many pairs of results are out
   of order. This gave an exact match in 12,800 tries.
3. Collect many exact orders and list which pairs always come in the same order.
   Here: all products before the sums, those of x, y and z before those of w.
4. Write the plain source with that shape. The answer was all sixteen products
   in locals in order (`fXX = x * q.x; fXY = x * q.y; ...`), then the four sums.

## Findings of 2026-12-24 (the last near misses)

- **A `break` near the start of a loop turns the loop round.** `expand_end_loop`
  looks for the last jump to the loop's end among the first 30 instructions and
  moves everything before it to the bottom. So `while (a) { step; if (b) break;
  }` ends with test `b`. To keep both tests at the bottom write `while (b && a)`
  (AInputMap's `FindLast`), or leave with `goto` to test the idea.
- **A pointer loaded into r0 and copied at a loop's entry, but loaded straight
  into its register inside:** the first test is a separate `if` on the member,
  the loop has its own variable: `if (p->m_pLeft != nil) { q = p->m_pLeft; while
  (q != nil && Same(q)) { p = q; q = p->m_pLeft; } }` (this got AInputMap's
  `FindLast` from 13 differing to 2; the real source was the plain `while` with
  a by-value key, see the last item of this list).
- **Which constants the loop pass moves out** follows `threshold * savings *
  lifetime >= instructions in the loop`; the threshold starts near 73 in a loop
  with calls and drops by 3 for each value moved. Inner loops go first, then the
  outer, then both again. A constant's address has lifetime 2 and savings 2
  (4 * threshold): about 8 more instructions in the loop decide which of two
  constants moves. `f27`/`f28` swapped in a loop is often this, not a register
  tie (APropInteractable's debris loop).
- **A stepped pointer or `base + index` in a loop** is decided by the same test
  (benefit * lifetime * threshold against the loop's instructions): a small
  loop gets the pointer, a bigger one keeps the index. AGUIDisplayContext's
  DrawLabel keeps it at 146 against 145.
- **`mr` of a freshly loaded pointer just before a branch** (`lwz r0,4(p);
  cmpw r0,nil; mr r9,r0; beq`): global CSE put that copy at the block's end. It
  does so when the next block reads the same field again and the first CSE pass
  couldn't reuse the first read. In AInputMap's `FindLast` a key passed by value
  and then by reference was stored to its temporary between the two reads
  (`while (p->m_pLeft != nil && CompareToKey(key, Left(p)->m_iKey) == 0)`): the
  store hides the field from the first pass, and the temporary is gone before
  the global one. Which value is copied first matters (key first: match; node
  first: 13 off). More than 20 instructions in the loop's test and it isn't
  copied to the loop's entry any more (166 instructions instead of 171).
- **A field read again although nothing changed it, and an empty `do {} while
  (0)` makes it match: look for a comparison by reference.** A value (a
  `TRef`'s pointer, a key passed by value) bound to a `const T &` parameter of
  an inline function gets a temporary in memory during the first CSE pass.
  Storing it makes that pass forget every field it has read; the temporary
  becomes a register before global CSE, so no trace of it is left. This matched
  AModel::RemoveInstance (`TComparator<AModelInstance *>::IsEqual(it.Value(),
  a_pInstance)` instead of `it.Value() == a_pInstance`) and AInputMap's
  `FindLast`, both open for a long time.
- **Memory-mapped registers are symbols, not constant addresses.** With
  `*(volatile T *)0xCC008000` the scheduler must assume that a store to the
  register can change anything, the stack included, so loads from the stack get
  more dependents and go first. With `extern volatile T GXWGFifo[];` (the
  address from `.set` or the linker) GCC knows that they are different objects.
  The instructions are the same (`lis 0xcc01`, store `-0x8000`), only their order
  changes: TViewport::BeginSKU, open for a long time as "a scheduling tie", matched
  at once, and all other users of the FIFO still match (include/dolphin/gx.h).
- **Unused code that lasts until the loop passes: a signed `% 4`.** The clean-up before
  them (`delete_trivially_dead_insns`) counts how often each register is read. `x % 4` on a
  signed value reads its own quotient again, so the code around it stays until the flow
  pass and makes the loop count as longer: constants stay in the loop, multiplications
  aren't reduced. `& 3` goes away before that. A compare that nothing uses can be all that
  is left (ASmokeParticles::Render).
