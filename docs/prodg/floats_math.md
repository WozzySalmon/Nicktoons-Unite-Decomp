# ProDG notes: Floating-point codegen, conversions, and arithmetic/bit idioms

Split verbatim from [`docs/archive/prodg_notes.md`](../archive/prodg_notes.md). See [`INDEX.md`](INDEX.md) for the full topic/rule map.

## Codegen, scheduling, and matching idioms

<!-- archive: L455-L457 -->
- **Booleans and bit tests:** `cmpwi; li rX, 1; bne; li rX, 0` comes from
  `!= 0` (for both `bool` and `TBOOL`). `clrlwi rX, rX, 31` keeps bit 0
  (`& 1`, e.g. `bool b = true; b &= f(); b &= g();`).

<!-- archive: L458-L460 -->
- **Write float compares the natural way.** The whole game was built with
  `-ffast-math` (docs/compiler.md): `if (a > b)` and `if (a < b)` give the
  original's `cror`/`bso` branches. The `!(a <= b)` forms in this file date from
  before that was known; don't write new ones.
- **Unordered-aware float comparisons:** `cror un, eq, lt` (`so` in objdump)
  before a branch comes from `<=` (`if (!(a <= b))`), and `cror un, eq, gt`
  comes from `>=` (`if (!(a >= b))`). `a > b` / `a < b` compile differently.
  The original never branches with `bge`/`ble`/`bns` after `fcmpu`, so any
  of those in our code is a compare written the wrong way:
  `tools/fpbranches.py` lists the near misses that have one (it fixed seven
  functions and, with the rest of the compares, matched AWalkerShockwave).

<!-- archive: L461-L464 -->
- **Sums of products:** In `a * b + c * d`, GCC computes the *second*
  product first (`fmuls`) and folds the first into an `fmadds`. So the
  original's first `fmuls` names the second term: `fmuls x, m21, y` then
  `fmadds m11, x, ...` is written `m11 * x + m21 * y` (the natural order).
- **Operand order of `*` and `+` shows in the code** (the `fmuls`/`fadds`
  register order, which load comes first, and for a `TVector4` sum which
  operand's `w` is copied: `operator+` keeps the left one's). Swapping the
  operands of every simple `a * b` and `a + b` with `tools/sweep.py` (a
  regex with `\2 * \1` / `\2 + \1` as the replacement) improved nine
  functions, among them `fStep * m_vUnk1E0.x` in APropCurvePlatform and
  `vDirection * fLength + a_rStart` in TUnk7F1DC898Beam. Keep the swaps
  consistent inside one function, and check that a swapped vector sum still
  gives the `w` the code needs.

<!-- archive: L534-L536 -->
- **Float constants across calls:** A float literal used on both sides of a call
  is reloaded from `.rodata` each time; storing it in a local (`TFLOAT fOne = 1.0f;`)
  keeps it in a saved FP register (`f31`) across the call.

<!-- archive: L644-L646 -->
- **A float or `TBOOL` result with a constant in a `||` chain:** `li r3,1; beq L;
  li r3,0` comes from `x == y ? 1 : 0` *inside* a condition (or `if (...)
  r = 0 else r = 1`), not from `return x == y;` (that gives `xor; subfic; adde`).

<!-- archive: L647-L650 -->
- **Parameter order with floats:** ProDG copies each incoming register to its saved
  register in parameter order, so where a `TFLOAT` sits among the integer
  parameters changes the order of the `mr`/`fmr` copies (`CollideSweptBox`, `CollideSweptSphere`).

<!-- archive: L666-L670 -->
- **Clearing a bit in a byte (`lbz; rlwinm rD,rS,0,29,27; stb`):** `b &= ~8`
  on a `signed char` member keeps the 32-bit mask (`rlwinm`); on an
  `unsigned char` GCC narrows it to `andi. 0xF7`. Setting (`ori`) and testing
  (`andi.`, `clrlwi`) are the same for both. `AModelInstance::m_uiUnk14` and
  `ANTWorldEntity::m_ucUnkB8` are `TINT8` for this. To get `andi. 0xFD` on
  such a member, write `m = (TUINT8)m & 0xFD`.

- **A tested bit that is then stored as a constant (`extrwi. r0,...;
  beq; stw r0`):** the source keeps the bit in a local and compares it
  with 1 (`TBOOL b = (x >> 1) & 1; if (b == TTRUE) { TINT iEvent = 1;
  ... }`). On the taken path CSE knows the register equals 1 and stores it
  instead of loading 1; `if ((x >> 1) & 1)` or `== 1` written inline fold
  to `andi. rT,r0,2` and a `li r0,1` (AModelInstance `fn_7F05C0D0`). The
  `== 0` mirror (`extrwi; cmpwi 0; bne; stw r0`) comes from a plain
  `((x >> 1) & 1) == 0`.

<!-- archive: L695-L703 -->
- **Int-to-float conversions through a getter:** when only an int-to-float
  conversion's registers and order differ (`lis rN, 0x4330`, the `lfd` of
  the 2^52 constant, the loads around them), the original likely converted
  inside an inline getter that returns `TFLOAT` (`TFLOAT GetWidth() const
  { return m_iX2 - m_iX1; }`, OpenBarnyard's `T2GUITextureSection`). Writing
  the subtraction or the `short` read at the use site creates the registers
  in another order. Three message box functions in game/AMessageBoxHudElement.cpp
  matched this way.

<!-- archive: L810-L816 -->
- **A compare whose result nothing reads (`fcmpu cr0,f1,f0` then `b`):**
  the source has an `if` whose body only stores to a variable that is dead
  by then (`if (dist < 6.0f) fAngle = 0.0f;` after the last read of
  `fAngle`). Flow removes the store after the first jump pass, and the
  later jump pass drops the now-empty branch but leaves the compare. An
  empty `if`, `x = x;` or a store that is read later all give different code
  (AWalker::UpdateStateAnimation, 61 to 3 instructions off).

## Naming discipline and C library (`newlib`)

<!-- archive: L944-L946 -->
- **Float `> 0` with the zero case out of line:** `if (!(a <= 0.0f)) {compute}
  else {zero}` gives `cror un,eq,lt ; bso zero` with the computation inline.

<!-- archive: L998-L998 -->
- **`!(x > 0.0f)` is the skip form that compiles to a lone `bgt`** (the state machines in `fn_7F1DBDFC`, `fn_7F1DD090`): writing `x <= 0.0f` adds the `cror un,eq,lt`. Use it where the original has `fcmpu; bgt`.

<!-- archive: L1001-L1001 -->
- **`(n - 1) * 2` inside a larger expression is folded** (to `n * 2 - 2`, or the multiply is reassociated with its neighbour). When the original computes `subi rX,n,1; add rX,rX,rX`, the product is a local of its own (`TINT iPerRow = (n - 1) * 2;`) used in the expression.

<!-- archive: L1014-L1014 -->
- **A negated vector with `w` copied through** (`lfs f11,0xc(r9) ... stfs f11,0xc(r9)`) is `v.Set(-v.x, -v.y, -v.z, v.w)`; `Negate3()` leaves `w` alone and gives different code.

<!-- archive: L1015-L1015 -->
- **Float static initialisers that must stay run-time:** `static TFLOAT s = 50.0f * 0.0174532942f;` is folded. `static inline TFLOAT DegreesToRadians(TFLOAT d) { return d * 0.0174532942f; }` and `static TFLOAT s = DegreesToRadians(50.0f);` gives the original's `lfs; lfs; fmuls; stfs` in the `__static_initialization_and_destruction_0`.

## A float constant used several times in a constructor

<!-- archive: L1019-L1021 -->
When the original keeps 255.0f (or 0.0f) in a float register for a whole constructor (`lfs f30, lbl_...` before the first call), writing the constant as a literal in each expression makes GCC load it just before its first use and changes the whole register allocation. Declaring `TFLOAT fScale = 255.0f;` at the top of the function and using `fScale` everywhere reproduces the hoisted load (`AHudIcon`'s constructor went from 83 to 11 differing instructions). The same holds for `0.0f`. A local `1.0f` does the opposite: it hoists the `lfs` as well, while the original only hoists the `lis`.

<!-- archive: L1036-L1036 -->
- **`v *= f` vs `v.Multiply(f)` (and `/=` vs `Divide`):** the operators are inlines over the same out-of-line call, but the extra inline level changes which registers and stack-slot addresses GCC keeps around the call. A tree-wide `tools/trysub.py` run (OpenBarnyard's `operator*=` / `operator/=`) matched Unk7F0B6614 fn_7F0B856C and TUnk7F053E80::BlendWithGlobal outright and brought TMath fn_7F290F14 from 267 to 19 differing instructions. When a near miss calls `Multiply(f)`, `Divide(f)` or `DotProduct3(v)` directly, try the operator or `DotProduct3` form.

<!-- archive: L1040-L1040 -->
- **Two consecutive stores of one kind come out in reverse source order:** `a = TNULL; b = TNULL;` emits `b` first when both are plain members (TUnk7F1E1E94's stop, AEntityFollowParticle's constructor); `Set(index, value)` needs the float assigned first to get the `stw` before the `stfs`. A chain `a = b = c = 0.0f` doesn't give a different order than three statements.

<!-- archive: L1044-L1044 -->
- **`!(a < b)` in an early return gives the `blt`-to-the-next-test form** (`if (!(-lim < pos)) return GetFloat();`), which `a >= b` does not: the second form branches the other way with a `cror`. `TRandom::GetFloatMinMax(-1.0f, 1.0f)` is the `fadds f0,f0,f0` doubling plus a -1.0f loaded in each branch; `GetFloat() + fMinusOne` hoists the constant into a register.

## Idioms found in the Unk7F21863C pieces

<!-- archive: L1092-L1092 -->
- `if (!(a <= b))` is what gives `fcmpu; cror un,eq,lt; bso` (skip when the compare is not strictly greater); `a > b` gives a plain `ble`.

## Findings from AGhost

<!-- archive: L1145-L1145 -->
- **`!(a >= b) ? a : b` in a `TFLOAT` local** gives `fmr f13, f0; fcmpu; cror un, eq, gt; bso; fmr f13, f31` (the default value first). `TMath::Min` (by reference) forces both values to memory.

## Findings from AEnemy

<!-- archive: L1200-L1202 -->
- Two `TBitField::Set(n, TFALSE)` calls in a row compile to one
  `rlwinm` (both bits cleared at once) through a register holding the
  word's address; `m_Values[0] &= ~mask` uses an offset from `this`.

<!-- archive: L1214-L1217 -->
- A comparison result used by a later call (`Start(i, fSide >= 0.0f)`)
  and computed before a `switch`/`if` chain must be a `TBOOL` local
  computed before the chain: written in the call, it is computed after
  the chain and cross-jumped with other cases' calls.

## Findings from AEnemyBehaviour

<!-- archive: L1285-L1287 -->
- **`TBitField::IsSet(n)` with a constant bit** compiles to
  `addi r9,this,0x1c; lwzx r0,r9,rZ`, where rZ is any register already known
  to be 0 (an `IsA` result after its `beq`, or a loop flag).

<!-- archive: L1325-L1328 -->
- **`if (!(f >= c))`** (and `!(f <= 0)`) compiles to `cror un,eq,gt; bso`
  to the else block; `f < c` gives `bge` instead. A `TBOOL` local declared
  (and set to 0) first in the function is set with `li` before the first
  call, into a saved register.

## Findings from ACalamitous

<!-- archive: L1387-L1388 -->
- **`memset` declared `extern "C" void *memset(void *, int, unsigned, ...)`**
  gives the `crclr` before the call that the original has.

## Findings from ACrocker, APlankton, APropDoor and the prop units

<!-- archive: L1435-L1436 -->
- **`!(x <= K)`** gives `cror un,eq,lt` + `bso`; `!(x >= K)` gives
  `cror un,eq,gt`.

<!-- archive: L1437-L1437 -->
- **`x *= 2.0f`** compiles to `fadds f0,f0,f0` (no constant).

<!-- archive: L1476-L1479 -->
- **Unused float constants between two functions' pools** are stripped
  members: a `TSTRIPPED` function returning the constant restores them
  (APropDoor: `0.0f` after the per-frame update's, `-1.0f` after slot 34's).

## Findings from the ghost units and AFairy

<!-- archive: L1604-L1609 -->
- **Lerps with constant ends were written so `(b - a)` folds.** Constants
  like `0.19999998f` (`1.0f - 0.8f`) and `0.20000005f` (`1.2f - 1.0f`) in
  `.rodata` come from `a + (b - a) * t` with literal `a` and `b`; an inline
  function with float parameters subtracts at run time, so AFairy uses a
  macro. `TRandom::GetFloatMinMax(-1.0f, 1.0f)` does fold (its `2.0f`
  multiply becomes `fadds f0,f0,f0`).

<!-- archive: L1618-L1626 -->
- **Function-local statics with a non-constant initialiser** (an `extern
  const` float) are zero-filled with `memset` and then stored field by
  field behind a `.sbss` guard. The compiled names are `NAME.N` for the
  object and `_.tmp_0.N+1` for the guard (AGhostPirate's colour table).
  `N` counts the declarations compiled before it in the unit, so adding or
  removing an earlier function, local or include shifts it, and the names
  in `symbols.txt` stop pairing (objdiff shows `NAME.1966` against
  `NAME.1975`). Rename the symbols to the current numbers after such a
  change (Unk7F1D08E0 and AAINetworkCreationState had drifted by 9 and 18).
  A hand-written flag (`static TINT s_bDone = 0; if (!s_bDone) { s_bDone =
  1; x = ...; }`) compiles almost the same, but its flag store is
  scheduled before the value's loads (the guard's after them) and an
  explicit `= 0` puts both variables in `.sdata`: when the original's pair
  is in `.sbss`, write `static T x = expr;` (AGoddardISD::UpdateAttack).

## Findings from the bomb projectile units

<!-- archive: L1669-L1670 -->
- **`v.Set(-v.x, -v.y, -v.z, v.w)`** gives the original's in-place
  `fneg` sequence where a `Negate3()` method call does not.

- **`Negate3(v)` can be right even when the code has no `w`:** `v.Negate3(v)`
  (`Set(-v.x, -v.y, -v.z, v.w)`) on a vector in the frame loads `w` and stores
  it back unchanged. Reload deletes that store, then the load, so the final
  code is the same three `fneg`s as `Negate3()`; but the register `w` got
  during allocation stayed taken, so floats alive at the same time sit one
  register further down (`AProjectileWaterCannon::HitPlayersNearby`: the
  `-0.02f` in `f10`, not `f11`, and the normal's x, y, z in `f12`, `f0`,
  `f13`). When an in-place negation matches but nearby floats are one
  register off, try `Negate3(v)`.

<!-- archive: L1681-L1686 -->
- **A stripped function's float constant can sit before the vtable.** When
  the last function's constant pool ends 4 bytes early, a single stripped
  stand-in (`TSTRIPPED TFLOAT StrippedNegOne() { return -1.0f; }`) fills
  it; the word after it is the vtable's 8-byte alignment padding, so do not
  add a second constant for a trailing `0`.

## Findings from the hidden-file splits (AFriendEntity, AAnimationBreakpoint, AFadeTransitionState)

<!-- archive: L1779-L1780 -->
- **A float constant one bit above the expected value (0x3F23D70B, not
  0.64f = 0x3F23D70A) is a folded product:** `0.8f * 0.8f`. A literal
  itself rounds correctly (`0.225f` is 0x3E666666); the original's
  0x3E666667 in APlankton `UpdateGrenadeThrow` comes from many pairs
  (`0.15f * 1.5f`, `0.075f * 3.0f`, `0.3f * 0.75f`; not `0.45f * 0.5f`
  or `0.9f / 4.0f`), so the factors there are a guess.

<!-- archive: L1781-L1784 -->
- A `TBOOL` set to `TFALSE` and then, under `if (call())`, to a float
  comparison (`b = c <= f(x)`) compiles to `li rN,0` before the call and
  `fcmpu`/`cror`/`mfcr`/`clrlwi`; two later `if (b == TTRUE)` tests share
  one compare in `cr4` (AProjectileCleft).

## Findings from the near-miss pass (TViewport, GetHitVertices, sound banks)

<!-- archive: L1793-L1796 -->
- **A constant read through a named array (`extern const TFLOAT lbl[]`,
  `lbl[0]`) schedules differently from a literal:** TViewport's constructor
  loaded `-1.0f` one instruction late until `SetWidth(-1.0f)` used a literal.
  When the constant is in the unit's own `.rodata`, write the literal.

<!-- archive: L1845-L1845 -->
- **A vector built from another's x, y and z then negated:** `v.Set(o.AsVector3()); v.Negate3(); v.w = 1.0f;` gives `stfs x; fneg; stfs y; fneg; ...` with the w store last; without the `w` assignment after `Negate3()` (Set's own `w = 1.0f`) the w store is scheduled first.

- **A sum made a point, w stored through the same pointer as y and z:** when the original stores `w = 1.0f` between the y and z results of a vector add, through the register that holds the vector's address (`stfs f6,0xc(r7)`, not `0x14(r1)`), and adds `sphere + centre` in that operand order, write `vCentre.Add(vSphere, vCentre); vCentre.Set(vCentre.AsVector3());` (OpenBarnyard's `Set(const TVector3 &)` writes `w = 1.0f`). A plain `vCentre.w = 1.0f;` after the add stores w through the stack pointer, and `Set` with four floats or a sum temporary is further off (AStaticMeshManager `CullItems`).

- **A constant w stored through the stack pointer, x/y/z through the vector's address register:** in a `TVector4(x, y, z, 1.0f)` built where it is used, each component goes through the vector's address register except x (offset 0) and any value computed outside (`stfs f12,0xc(r9)` for a literal w). When the original stores the literal w as `0x6c(r1)` (and the arguments still through `r9`), the 1.0f was set inside an inline function whose parameters were x, y and z: `static inline void TranslateLocal(TMatrix44 &m, TFLOAT x, TFLOAT y, TFLOAT z) { TMatrix44::TransformVector(m.GetTranslation(), m, TVector4(x, y, z, 1.0f)); }` (AAbilityPod `Tick`, `SetPodState`). A 3-argument `TVector4` constructor that sets w itself gives the same code, but 8 matched functions elsewhere need the default-argument form, so it can't go in `TVector4.h`. A helper with only y as a parameter (x and z constants inside) is far off.

<!-- archive: L1857-L1857 -->
- **Int and float parameter order:** ints and floats take registers from separate sequences, so `(TINT, TINT, TFLOAT, TFLOAT)` and `(TINT, TFLOAT, TINT, TFLOAT)` use the same registers. The order still shows in a caller: the argument moves before a call are scheduled in parameter order, so try the interleavings when only those moves differ. The callee's prologue shows it too: it copies the incoming registers to saved ones in parameter order (`mr r28,r4; fmr f28,f1; fmr f29,f2; mr r27,r5` is `(TINT, TFLOAT, TFLOAT, TINT)`, GetRandomThrowVelocity). A scan of every near-miss diff for a float/int move swapped just before a `bl` found six callees declared in the wrong order (AProjectileVlad, AModelInstance, ANTCharEntity, Unk7F1DB3D8, AGUIDisplayContext); the parameter names were ours, so rename the symbol with the new mangling. When every later position matches (AGUIDisplayContext::DrawTexturedQuad), say so in a comment.

<!-- archive: L1858-L1858 -->
- **A float `while` loop whose first test is the exact reverse of its last** (`cror eq,gt` + `bso` at the top, `blt` at the bottom) only comes from a file built with `-ffast-math`: see docs/compiler.md, "`-ffast-math` in some files".

- **A float `if`/`else if` pair whose first `blt` jumps straight into the second body, past its compare** (`fcmpu y,0; blt .Lbody2` and later `fcmpu y,f31; cror un,eq,gt; bso .Lend` with 0.0 kept in a saved FPR across the first branch's call) only comes from `-ffast-math`. The source is `if (!(y < 0.0f) && ...) ... else if (!(y >= 0.0f) && ...)`: jump threading (`thread_jumps`, before CSE) sees two identical compares, and knowing the first was true (`y < 0`) means the second's jump (`y >= 0`) is false, so it points the first branch past the second test. That needs the reverse of a float comparison, which GCC 2.95 allows only under `-ffast-math` (`can_reverse_comparison_p`). Once threaded, the second test's label has one use, so CSE follows the path into it and reuses the first 0.0 register (the saved FPR and the extra `stfd`/`lfd`). No source form gives this without the flag (AFleabotBoss `PlayStateAnimation`).

- **One float compare kept in `cr7` and branched on twice** (`fcmpu cr7,x,0; blt cr7,.Lsecond`, then the other value's `cror un,eq,gt; bso`, then `bgt cr7` with no second compare of `x`) comes from a `-ffast-math` file and a condition that tests `x` against the same constant in both halves of an `||`: `if ((x >= 0.0f && m >= 0.0f) || (x <= 0.0f && m <= 0.0f)) A; else B;`. With fast-math, jump threading may reverse float compares, so the second `x` test reuses the first compare's `cr7` result. The `-0.25` body (the `if` part) comes first in the original too (APropSeesaw `OnTouched`).

## Findings from AWalkerShield, AWeaponShrinkGun and APhaseSoldierSummon

<!-- archive: L2107-L2110 -->
- **Dividing by a literal 0.5 becomes `x + x`.** Where the original keeps
  `fdivs` by a constant (`lfs` of 0.5 from `.rodata`), the divisor is a plain
  local (`TFLOAT fHalf = 0.5f;`): GCC folds `x / 0.5f` into `x * 2` and then
  `x + x`, but not a division by a variable.

<!-- archive: L2111-L2114 -->
- **A float wrap loop that stores once:** `if (!(m <= 1.0f)) { TFLOAT f = m;
  do f -= 1.0f; while (f > 1.0f); m = f; }` gives `stfs; fcmpu; cror; bso`
  over a register loop and one store after it. A `while` on the member stores
  every pass.

## An int constant converted to float at run time

<!-- archive: L2139-L2144 -->
- An int local converted in the same block can stay a run-time conversion
  too: `TINT iMax = 0xFF;` then `/ (TFLOAT)iMax` four times (the GUI
  element's GetColour, `li r10,0xff; xoris; ... fsub; frsp` once, shared by
  the four divisions) matches, while `/ (TFLOAT)0xFF` or `/ 255.0f` fold to
  a float constant (50 instructions instead of 56). So a runtime-converted
  constant is worth trying as a named int local even without a loop.

<!-- archive: L2213-L2220 -->
- **A value picked in an if/else and passed on once:** when both arms of the
  original compute the whole expression and share the tail from the middle
  (each arm: loads, the constant, the first multiply; then one shared
  `fctiwz`... sequence), assign the whole expression to one local in each arm
  (`if (c) uiColour = PACK(a); else uiColour = PACK(b); f(uiColour);`).
  Picking the inputs first gives one sequence after the join; calling `f` in
  both arms isn't merged (`AInGameMessageScreen::ShowMessage`).

## A float constant kept in a saved register from the top of a function

<!-- archive: L2250-L2257 -->
- When the original loads a pool constant (`lfs f31, 255.0`) at the very
  top, before calls it isn't used across, look for an earlier, folded use
  of the same constant. A struct's inline constructor default such as
  `m_uiColour = Colour(0.0f, 0.0f, 0.0f, 1.0f)` folds to `0xFF`, but its
  `255.0f` load stays as a pseudo that CSE reuses for later `x * 255.0f`.
  That pseudo now lives across calls, so it gets a saved FPR, and the first
  scheduling pass (which may move a set across a call only when its pseudo
  already crosses one) lifts the load to the top.

<!-- archive: L2258-L2263 -->
- Written without that earlier use, the load sits right before its first
  use in a volatile register (`lfs f9`), and the pool order changes. The
  folded default also names 1.0 and 255.0 in the pool at that point.
  Nicktoons Unite!'s on/off entry set-up (fn_7F2109F4: 49 off until the
  picture record's default colour was built this way).

- **The int-to-float constants loaded before calls they aren't used across**
  (`lfd f31` of the 0x4330000080000000 double at the top, `lis r30,0x4330`
  between two calls, both in saved registers) mean the same thing for a
  conversion: an earlier int-to-float conversion whose result is unused or
  folded. Every `floatsidf` makes its own two constant pseudos; CSE gives
  the first one's to the later conversions, so they stay where the first
  conversion was. In ALoadingScreenViewport's constructor (`fn_7F0613D4`) an unused
  `TFLOAT fAspect = (TFLOAT)m_iWidth / (TFLOAT)m_iHeight;` after the size
  stores verifies; `m_iHeight = m_iWidth * 0.7f` (folds to 448) gets it to
  2 differing. A folded `x * 0.5f` doesn't fit: its `0.5f` would be shared
  too and kept in another saved FPR. It is kept, marked
  `// DEADCODE:`.

## Struct copies into locals, and loop counters

<!-- archive: L2374-L2379 -->
- **`mulli rD,rA,255` means the factor was not a literal when the multiply
  was expanded.** `x * 255` with a literal becomes `slwi rT,rA,8;
  subf rD,rA,rT`; the same product with the 255 coming from an inline
  function's argument (or `(TINT)(1.0f * 255.0f)`, folded later) stays a
  `mulli`. A run of `mulli ...,0xff` points at an inline blend taking its
  amount as a parameter (Nicktoons Unite!'s fn_7F054764 colour blend).

## Findings from the behaviour units (AGiantClam, AFleabotBoss, AWalker, ACrocker, AZombie)

<!-- archive: L2505-L2509 -->
- **`if (!(a < b)) { X } else { Y }`:** gives a plain `blt Y` with X as the
  fall-through. Use it when the original's fall-through is the "not less"
  path and the other block is placed later (for example shared with other
  identical stores). `!(a <= b)` gives `cror un,eq,lt` + `bso`; a plain
  `a < b` gives `bge`.

## Findings from ACrockerBehaviour, AAIDefaultSchedules and APlayerSchedule

<!-- archive: L2560-L2563 -->
- **A float constant one unit off in the last place:** a pool constant like
  0x3C23D70B (0.010000001) where `0.01f` gives 0x3C23D70A is a folded
  product, here `0.1f * 0.1f`. Check the original's bytes when a `$$` sits on
  a float load.


## Float to unsigned conversion adds a 2^31 constant

- **`(TUINT32)fValue` makes GCC compare against 2^31 first:** it loads the
  double `0x41E0000000000000` from `.rodata` and branches to subtract it
  before `fctiwz` (an extra pool word pair and about ten instructions per
  conversion). `(TUINT32)(TINT)fValue` converts with `fctiwz` alone. The
  particle emitters' colour lerps (AParticleEmitterMesh/Quad/Sprite) had
  the unsigned form; with the `(TINT)` cast the extra pool double went away,
  the units' `.rodata` lined up and their static initialisers became
  counted. A stray `41e00000 00000000` in `tools/poolmap.py` output points
  here.

## A static float set from an int

- **A function-local `static TFLOAT` guarded by a flag byte and converted
  from an int at run time (the `0x43300000` conversion sequence inside a
  guard):** the source initialised it from a non-const int local:
  `TINT iArc = 30; static TFLOAT cfArc = iArc;`. With a constant
  initialiser the float is static data with no guard (AAISteer
  `AddMoveConstraints`).

## The smallest of three, with the third compared in both arms

- **A min (or max) of three floats where the original compares the third
  value in each arm of the first test and the arms then share one
  `cror; bso; mr` tail:** a three-argument helper
  `return !(a >= b) ? Min(a, c) : Min(b, c);` (TMath's `Min(a, b, c)`).
  Cross-jumping merges the arms' identical tails, which leaves the first
  arm ending in `b` to the shared `cror`. `Min(Min(a, b), c)` selects a
  pointer first and compares once after the join; `TMIN`-style macros
  re-evaluate the inner test and select by value (`fmr`), with `bge`
  (TMath `SweptAABBVsTriangle`).

## An `fmr` just before `fctiwz`

- **`fmuls f0, ...; fmr f13, f0; fctiwz f12, f13` in some cases of a
  switch but not in others, and the eased value always in the same
  register (`f9`) in those cases:** the cases share one float variable
  declared before the switch (`TFLOAT fT;` then `fT = a / b; fT = fT * fT;
  m_usCount = (TINT)(fT * n) + 1;` per case). A variable used in several
  blocks is a global pseudo, so it keeps one register in every case, and
  the float-to-double extend that `(TINT)` goes through is not tied to the
  product's register, which leaves the `fmr`. A case with its own
  block-local variable (or no variable) gets no `fmr` (ASplashParticles
  `Unk13`'s easing switch: 1162 -> 71 differing with the rest).

## A skipped float register: a value negated twice

When the original's floats sit one register lower than ours (f11 where ours
has f12) and nothing holds the skipped one, something took it and left no
instruction. `w = -w; w = -w;` does that: flow deletes the first store as
dead, and the second, which stores what memory already holds, only goes in
reload's CSE, after registers are given out. The engine's
`TVector4::Negate3()` and `TQuaternion::SetConjugate()` are written so:
`Negate(); w = -w;` (ACrocker, AParticleEmitLine, both
`TQuaternion::RotateVector`s). A `Set(-x, -y, -z, w)` or leaving `w` alone
does not give it. `tools/ghosts.py` finds such spots by trying a cancelling
pair after each statement.

## An int-to-float conversion scheduled before stores that come before it

When a constructor converts an integer argument (`xoris`, `stw`, `lfd`,
`fsub`, `frsp`) ahead of a row of zero stores and `li rN, 0` comes before the
base constructor's call, the value goes through an inline that takes the
integer: `void SetTarget(TINT i) { m_fTarget = (TFLOAT)i; }`. Written directly
the conversion is scheduled after the stores (AHudCountIcon 39 off,
AEndLevelScoreRow 533 off; both match with the setter). Put such a setter in a
class without a vtable: a class's own unit writes a `TSTRIPPED` copy whose
conversion constant stays in `.rodata` (8 bytes too many).
