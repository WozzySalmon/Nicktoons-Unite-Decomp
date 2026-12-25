# ProDG notes: Inline helpers/getters/setters, call arguments, references, and return values

Split verbatim from [`docs/archive/prodg_notes.md`](../archive/prodg_notes.md). See [`INDEX.md`](INDEX.md) for the full topic/rule map.

## Codegen, scheduling, and matching idioms

<!-- archive: L390-L395 -->
- **`p[n + 1]` directly vs through an inline accessor:** `p->m_pValues[n +
  1]` written out is distributed by the front end (`p + n*8 + 8`), so the
  loop keeps one `n*8` induction register and reaches the second element
  with `lwzu r,8(rX)`. Through an inline `GetValue(n + 1)`, `n + 1` is a
  value of its own that CSE merges with the loop's `n++` (`mr rN,rTmp`), and
  the offset is recomputed with `slwi` (ASoundManager's sound parser).

<!-- archive: L405-L409 -->
- **Component stores through a pointer:** an inline helper with a reference
  parameter (`void F(TVector3 &a_rOut, const TVector4 &a_rcIn)`) stores the
  components one by one through a pointer register (x folded into the
  frame offset). Writing the same statements inline stores straight to the
  frame; a constructor call loads all components first.

<!-- archive: L410-L417 -->
- **An unused return value changes the order of constant arguments:** for
  `f(10, 1);` a callee declared `void` gives `li r3,10; li r4,1`, one that
  returns a value (ignored by the caller) gives `li r4,1; li r3,10`. Declare
  library functions with their real return type (FMOD's `FSOUND_SetReserved`
  and `FSOUND_SetPriority` return `signed char`; ASoundManager's constructor).
  Toshi's `TUtil::MemClear` returns `void *` here (memset's result, unlike
  OpenBarnyard's `void`): declared `void`, every `MemClear(&m_a, size)` call
  set up the address before the size, which kept seven constructors off.
- **A helper with an out-reference whose callers each wrap it in a block
  (`{ TVector4 v; f(v, 2, 3.0f); x = v; }`) and need it declared `void`
  for the argument order:** it returned the vector by value
  (`x = f(2, 3.0f);`, `TVector4 v = f(...)` for a new variable). The
  caller passes the temporary's address as a hidden first argument, which
  gives the original's argument order and frees the temporary's slot after
  the statement. GetRandomInBox's `GetRandomThrowVelocity`: AExplosionEffect's debris loop
  went from 3 differing instructions to a match, APlayerEntity's
  fn_7F0A2940 from 36 to 8 and Unk7F1617F0's fn_7F1670AC from 12 to 9;
  the definition matches with `return oVec;`.

<!-- archive: L474-L481 -->
- **Loads before every store: an inline setter.** When the original loads
  all the values (members of `this`, a pointer reloaded after an earlier
  store) before the first of a group of stores through another pointer, the
  group was probably one inline call with those values as arguments: the
  arguments are evaluated before the body's stores. `pModel->SetUnk20(m_fA4)`
  instead of `pModel->m_vUnk20.Set(m_fA4, m_fA4, m_fA4, 1.0f)` matched
  AProjectileCrockerToyBlast::FireFrom, and one `SetUp(owner, i84, pB0)` on the
  projectile matched both AWeaponFlareGun and AProjectileFlare.

<!-- archive: L482-L483 -->
- **`mr r9, r3` at the start:** A function returning `*this` (`T &f()`)
  copies `this` out of `r3` even if it never calls anything.

<!-- archive: L501-L505 -->
- **A constant 0 passed to an inline function:** the argument's zero is set up
  at the start of the inlined body (`li rN, 0`) and CSE then uses that
  register for every later `= 0` store in the caller (`stw rN` instead of
  `li r0, 0; stw r0`). If the original has the plain form, the shared code
  doesn't take a 0 argument (PPropertyValue's destructor and ChangeType).

<!-- archive: L568-L569 -->
- **Parameter types affect setup order:** Nintendo SDK calls matched only with
  the SDK's `u32` parameter types, not pointer types.

<!-- archive: L570-L576 -->
- **Offset-base pointer vs reference casts:** Casting a pointer to a class whose
  base sits at an offset (e.g. an entity from its `TObject` at `+0x18`) emits a
  null check (`cmpwi rX, 0; beq; subi r4, rX, 0x18`), and ProDG does *not* drop
  the check even after dereferencing the pointer. Converting a reference
  (`&static_cast<ANTWorldEntity &>(rObj)`) or `static_cast<T *>(&rObj)` emits a
  bare `subi` with no null check; copying `&rObj` into a local pointer brings
  the check back.

<!-- archive: L577-L587 -->
- **A colour built by an inline function (`or rX, rX, rY`):** `x | 0xE5333300`
  with a literal compiles to `oris` + `ori` (and `| -256` to `oris` + `ori`
  too). The original's `lis r0, 0xe533; ori r0, r0, 0x3300; ...; or r9, r9, r0`
  (constant loaded early, register `or`) comes from an inline
  `MakeColour(r, g, b, a) { return (r << 24) | (g << 16) | (b << 8) | a; }`
  called with constants and a variable alpha (`game/AWeaponUpgradeList.cpp`). The
  same inline makes a file-scope colour (`TUINT32 g = MakeColour(...)`) a
  dynamic initialiser (`__static_initialization_and_destruction_0`, verified)
  and a function-local `static TUINT32 s = MakeColour(...)` a guarded
  initialiser (a `.sbss` value plus guard word); a plain literal initialiser
  gives neither.

<!-- archive: L592-L597 -->
- **Ints read back a byte at a time (`lbz rX, 3(rY)`):** passing `r`, `g`, `b`
  to an inline function taking `const TINT &` and converting with
  `(TUINT8)` keeps the locals in memory; the pointers are hoisted into
  registers and each channel is read with `lbz 3(addr)` (big-endian low byte).
  `TMath::Min(const T &, const T &)` on two such ints returns a pointer
  (`cmpw; ble; mr rA, rB`), read with `lbz 3(rA)` for the `(TUINT8)` use.
  When the `lbz` loads come *before* a `Min` branch that is another
  argument of the same call, and one of them is copied (`lbz r9, 3(rX);
  mr r10, r9`), the helper takes `TUINT8` by value: each argument's byte is
  read when the arguments are evaluated, and integration copies one into
  its parameter. With `const TINT &` the loads come after the branch
  (Unk7F1D08E0 `Render`, two helpers in one function: the children loop
  needs the reference form, the segment loop the byte form).

<!-- archive: L618-L621 -->
- **Same `__asm__` label, two prototypes:** declaring two overloads of one
  member with the same `__asm__` name in one class is rejected ("has already
  been declared"). Declare the second overload in a derived class
  (`AGUIFrame_NoScale::Create` omits the float argument).

<!-- archive: L626-L631 -->
- **Declaration order of iterators and call-argument order:** two `TNodeList`
  iterators (`it` from `Begin()`, `itEnd` from `End()`) are placed on the stack
  in the order they are declared; declare `Begin()` first when the original
  keeps the current position below the end (`FindNamedChild`, `ResetParameters`).
  In `a()->b()->c(x())` the receiver chain is evaluated before the arguments,
  so a local that holds `x()` from an earlier line moves the call order.

<!-- archive: L662-L665 -->
- **`!= 18 && != 19` as two compares:** written on the member
  (`t.m_eType != ...`), GCC folds the adjacent constants into `subi; cmplwi 1`;
  through the inline getter (`t.GetType() != ...`) it keeps two `cmpwi`/`beq`
  (`PPropertyReader::LoadPropertyName`).

<!-- archive: L704-L704 -->
- **`v *= f()` and `v.Multiply(f())` differ:** the inline `operator*=` evaluates the scalar first and forms `&v` at the call; an explicit `Multiply(expr)` forms `&v` first and keeps it in a saved register across the calls inside `expr` (AProjectileFreezeRay `Unk03`).

<!-- archive: L705-L706 -->
- **A global `const float` copied into a named local** (`TFLOAT fTwoPi = g_fTwoPi;`) is loaded before an inline call in the same expression, into a saved FPR; the global written directly in `fTwoPi * GetFloat()` is loaded after the call. Several units use this for 2π.

<!-- archive: L707-L707 -->
- **A float constant passed to an inline function takes a pool slot even when it folds away.** Integration copies the constant argument into a register (forcing it into `.rodata`), then folds the uses: `GetFloatRange(0.0f, 1.0f)` (`(1.0 - 0.0) * x`) compiles like `GetFloat()` but puts a `0.0f` into the pool at that point (AProjectileFreezeRayCharged).

<!-- archive: L708-L708 -->
- **A product of two constants computed at run time (`lfs 5.0; lfs k; fmuls`) came through an inline parameter.** `5.0f * k` written out is folded to one constant; `DegToRad(5.0f)` with `static inline TFLOAT DegToRad(TFLOAT d) { return d * k; }` keeps both constants and the `fmuls`, once per call (AProjectilePopperMine `Unk05`).

<!-- archive: L709-L709 -->
- **Passing a local through a static inline wrapper** (`TVector4::DotProduct3(v, w)` calling `v.DotProduct3(w)`) forms `&v` again at the call (`addi r3, r1, N`) instead of reusing the saved register that holds it for other calls. In a loop this also keeps the address out of loop-invariant motion: `qRotation.Slerp(qEnd, t)` (an inline member over the static `Slerp(out, start, end, t)`) and `oRotation.TransformVector(v)` form `&qEnd` and `&oRotation` at each call where the direct static calls hoist them into saved registers (AWeaponWaterSpray). A plain assignment `p->m_vPos = vLocal;` can also copy through a register holding `&vLocal` (the address formed once for an earlier call such as `RotateVector(v, m, v)`); an inline setter (`p->SetPosition(vLocal)`) reads the local straight from the frame (AProjectileAirBlastVortex).

- **Why a direct call keeps `&local` in a saved register.** At `-O2`
  (`flag_expensive_optimizations`) `calls.c` `precompute_register_parameters`
  copies every argument costing more than a register (`r1 + N` included)
  into a pseudo before the call, and CSE then reuses that pseudo for every
  later `r1 + N` in the same extended block, so it lives across the calls in
  a saved register. An inline's parameter pseudo is not reused by later
  calls. So when the original forms `addi rX, r1, N` at each call, the
  *first* call taking `&local` was made through an inline (AParticleEmitterSprite
  `Unk10`: `vAxis.Copy(...)` direct kept `&vAxis` in `r31` for two
  later calls; an inline getter `p->GetAxis(vAxis)` wrapping the same call
  matched). The same goes for a test: APropCurvePlatform `Unk90`'s
  `!vPos.IsEqual(a_vPos1)` passed the saved `&vPos` register (`mr r3,r24`)
  where the original forms `addi r3,r1,0x18`; `!(vPos == a_vPos1)` through
  the inline `TVector4::operator==` matched and linked the unit.
- **The same holds for a class returned by value.** `TString8 s =
  str.Mid(0, n);` passes the hidden return pointer (`r3`) and `this` (`r4`)
  from the saved registers that hold `&s` and `&str`; through an inline
  wrapper (`str.Left(n)`, `return Mid(0, n);`) both are formed fresh
  (`addi r3,r1,N`, `addi r4,r1,M`) and the variable's later uses take a
  copy of the returned pointer (`mr rS,r3`). The variable's register then
  has one use fewer, which can also swap its register with a neighbour's.
  ASoundBankFile::LoadSounds (21 differing to 0) needed `Left(n)` and
  `Right(n)` (`Mid(Length() - n, n)`, defined after `Length()` so it is
  inlined) where the draft had `Mid`.
- **A local copied from an inline `const T &` getter** (`TVector4 v =
  p->GetUnk40();`, the getter returning `m_vUnk40`) loads the source words
  in a different order than `TVector4 v = p->m_vUnk40;` (both AParticleEmitter
  `Unk10`s: `z, w, y, x` with the stored `z` first, 8 instructions of
  register numbers).

<!-- archive: L710-L711 -->
- **An in-class inline calls a later in-class inline out of line.** `operator+=` written above `Add` in TVector4 compiled to `bl Add`; define the wrapper after the function it calls.

<!-- archive: L721-L728 -->
- **Pool order shows a float colour helper:** an RGBA colour packed from a
  float shade puts its constants in the pool as the arguments come, so
  `Colour(f, f, f, 1.0f)` (each channel `(TINT)(x * 255.0f)`, inlined on
  RTL) pools 1.0 before 255.0 even though both fold away into the `0xFF`
  alpha. The same code written with an integer shade, `(i << 24) | ... |
  0xFF`, pools only 255.0 there, and a later 1.0 lands after it
  (game/AWeaponUpgradeState.cpp, `MakeColourFromFloats`).

<!-- archive: L729-L736 -->
- **Pool order shows a branch written once per test:** when a constant of an
  `if (A || B)` body sits in the pool between A's and B's constants, the
  source wrote the body twice, `if (A) { body } else if (B) { body } else
  ...`; GCC's cross-jumping merges the copies into the same code as `||`, but
  the first copy is expanded before B. An inline helper called twice gives
  the pool order too, but its reference parameters change the registers
  (AModelInstance fn_7F05D5AC).
  The registers can show it too: `ACalamitous::PickTargetPlayer` had two
  callee-saved registers swapped (the hoisted `1` of `uiMask &= ~(1 << i)`
  and a vector's address) until its `if (a < b || !(a <= c)) clear;` was
  written `if (a < b) clear; else if (!(a <= c)) clear;`, the same code
  after cross-jumping.

<!-- archive: L737-L748 -->
- **A struct copy that reads the source from the frame means an inline
  setter with a reference parameter:** `p->m_v = v;` (v a named local)
  copies through `v`'s address register (`lwz rN, 4(rV)`); the original's
  `lwz rN, 0x1c(r1)` loads come from an inline such as
  `void SetUnk20(const TVector4 &a) { m_vUnk20 = a; }`. To find such places,
  substitute a throwaway inline `Copy(dst, src)` in a scratch copy and keep
  the lines where the differing count drops, then give the class a named
  setter (AModelInstance::SetUnk20/SetUnk50, AParticle::SetUnk10/SetUnk20).
  The throwaway must be a member-style inline: a free
  `Copy(T &dst, const T &src)` takes the destination's address in the
  caller and can stay a few dozen instructions off where the member setter
  matches (AModelLighting::LightInstance: 39 against 0). To sweep without
  writing setters, `typedef __typeof__(*p) TP; TSetMem(p, &TP::m_vX, v);`
  with `template <class P, class C, class T> inline void TSetMem(P *p,
  T C::*m, const T &v) { p->*m = v; }` compiles like the member setter
  (ProDG rejects `&__typeof__(*p)::m_vX` without the typedef). Real
  setters found this way: the AAxisFrame constructor's four rows,
  AModelInstance::SetAmbientColour/70/80, AGoddardISD::SetUnk4D0,
  ABeamEffect::SetEnd (APlankton::Tick: with the setter, CSE
  also takes the copied w word from the register that copied it into the
  local, so the original's late `lwz` of the source's w appears).
  A by-value parameter gives yet another copy. In a class whose unit emits
  the vtable, declare the setter `TSTRIPPED` and define it `inline` after
  the class, or that unit gets out-of-line copies.

## Naming discipline and C library (`newlib`)

<!-- archive: L893-L897 -->
- **Name from the function's own code:** Never name a function solely from what
  a caller seems to expect (`strchr` and `strstr` were once swapped alongside
  two `TString8::Find` overloads and passed every check because both sides
  agreed). For overload pairs (`Find(char)` vs `Find(const char *)`, `const` vs
  non-`const` `operator[]`), verify both the callee's code and a caller's usage.

<!-- archive: L925-L928 -->
- **A helper that must not be emitted:** a private inline member of a class whose
  vtable is in the unit is emitted out of line (`-fno-weak`) even when every call
  is inlined; declare it `TSTRIPPED` in the class and define it `inline` before
  its first use in the `.cpp`.

<!-- archive: L931-L932 -->
- **`subfic r0,rX,0 ; adde rY,r0,rX`** is `rX == 0` (m2c prints it as
  `(0 - x) + x + carry`); `xori r3,r3,1` after a call is `!f()` where `f`
  returns C++ `bool` (declare the virtual `bool`; `f() == 0` on the same
  `bool` still gives `subfic/adde`, APlayerEntity fn_7F0A7CCC).
- **`|` of two C++ `bool` comparisons gives a mixed pair:** the first
  operand as `xor/subfic/adde`, the second as `li rB,1 ; cmpw ; beq L ;
  li rB,0 ; L:`, then `or.` and a branch. `||` gives plain branches, and
  `|` of two `TBOOL` (int) results gives `xor/subfic/adde` twice. So that
  pattern means the source wrote `(a == b) | (a == c)` with operators that
  return `bool` (Toshi's `TPString8::operator==`, as in OpenBarnyard;
  AJackFenton's animation event handler).

<!-- archive: L941-L943 -->
- **Virtuals read r4/r5 that the callers never set:** write the function as a
  free function with the `__asm__` label and parameters, and keep the member
  declaration without them.

<!-- archive: L988-L988 -->
- **Iterator passed by reference:** a call that passes a named iterator's own stack address (no copy first) means a reference parameter. `T2DList<T>::InsertBefore` takes `const Iterator &` (mangled `RC`): the sound manager's sorted insert passes its loop iterator directly. Temporaries look the same either way.

<!-- archive: L989-L989 -->
- **An `inline` helper around a call stops the frame address from being kept in a register (CSE barrier):** `TMatrix44::MatToQuat(q, m)` written directly, with `&q` also passed to a later call, makes GCC keep `fp+offset` in a callee-saved register across the call (one extra `stmw` register, every later offset differs). The original does not: wrap the first call in `inline void GetRotation(TQuaternion &, const TMatrix44 &)`. A by-value return of the inline function adds a copy; an out-parameter does not (`Unk7F089CDC::Unk8`).

## A float constant used several times in a constructor

<!-- archive: L1030-L1030 -->
- **A local that needs a stack slot at its declaration:** an object whose class has a constructor gets its slot where it is declared. A plain struct (like `TDList<T>::Iterator`, a pointer) that is passed by reference later gets its slot where the address is first taken, after the locals of the loop body before it, and the usual tricks (a pointer to it, a helper struct with a constructor, `for` forms) didn't move it (`ASoundBank::ReadEntries`). But `TDList<PProperty>::Iterator it(p->m_llProperties.Begin());` (direct initialisation) passed as `(void **)&it` got its slot at the declaration, where a `void *pState` passed as `&pState` got it at the first `&`, after the locals declared in between (`AAnimatableObjectType::Load`).

<!-- archive: L1033-L1033 -->
- **An inline getter on a local keeps `&local` for a later call:** `oToken.GetType()` (inline, returns `m_eType`) instead of reading `oToken.m_eType` gives the inline call a `this`, so `&oToken` stays in a pseudo (`mr r19, r30` after the copy) and a later `Error(oToken, ...)` passes `mr r4, r19`; with the field reads that call recomputes `addi r4, r1, 8`, scheduled before `mr r3, r22` (PPropertyReader::GetValue, 2 off until every type test used `GetType()`, as OpenBarnyard writes it).

<!-- archive: L1035-L1035 -->
- **An inline wrapper's reference parameter keeps `&local` too:** `TVector4::DotProduct3(m_v, vNormal)` (static inline over the out-of-line `m_v.DotProduct3(vNormal)`) puts `&vNormal` in a pseudo (`addi r30, r1, 0x18; mr r4, r30`) that the following `TVector4 vReflect = vNormal;` copies from; calling the member directly passes `addi r4, r1, 0x18` and recomputes the address after the call (APropInteractable::UpdatePhysics, 16 off until both dot products used `DotProduct3`).

- **Colour bytes taken apart early and packed only after a call**
  (`srwi rA,c,24; extrwi rB,c,8,8; extrwi rC,c,8,16` among earlier calls,
  then `slwi/or` after `TMalloc` for a `new T(colour)`): the source unpacked
  the colour through an inline with reference outputs,
  `GetComponents(c, iR, iG, iB, iA)` (OpenBarnyard's `TColor` helper), and
  scaled the alpha in place (`iA = iA * 0.75f`). Plain locals
  (`TINT iR = (c >> 24) & 0xFF; ...`) or one expression let combine merge
  the parts into `clrrwi`/`rlwinm` masks or use other registers
  (AGUIMenu's constructor: 195 -> 63 differing with this, the
  vtable fix in `ctors_dtors_abi.md` and `SetAttachment`).

## Findings from the walk-bar and TGUIElement units

<!-- archive: L1052-L1052 -->
- A converting `static_cast` from a base to a derived pointer adds a null test; `(D *)((TUINT8 *)p - 0x10)` doesn't. The original's virtual calls on an `AEnemy` held as an `ANTCharEntity *` have no test.

## Findings from the camera controller unit (Init)

<!-- archive: L1084-L1084 -->
- A literal bound to a `const T &` (e.g. passed to `TMath::Max`) makes ProDG copy it through a memory temporary with `lwz`/`stw` (integer registers), as the original does for such temporaries; a plain `1.0f` is kept in a float register. Don't fake that with a meaningless call such as `TMath::Max(1.0f, 1.0f)` (tried in fn_7F072400 and removed: not natural code).

<!-- archive: L1086-L1086 -->
- `T2DList::Begin()` and `End()` are out-of-line copies (the two-word and four-word functions at the end of a unit's list copies); `Iterator(const T2DList *)` and `Iterator(Node *)` are not what the original calls there.

## Findings from the named animation unit (Unk7F022DFC / ANamedAnimation)

<!-- archive: L1108-L1108 -->
- **`extsh r3,r3; mr r11,r3; sth r3,N(rX); cmpwi r11,-1`** after a call whose result is a short sequence number comes from an *inline function that returns `TINT16`* (`static inline TINT16 Id(...) { return p->GetId(...); } m_s = Id(...); if (m_s == -1)`). A `TINT16` local, an `(TINT16)` cast or a short return type on the callee itself give `extsh r3,r3; sth; cmpwi r3,-1` (no copy) or `extsh r11,r3`.

## Findings from the GUI system unit (AGUISystem)

<!-- archive: L1125-L1125 -->
- **A temporary passed to an inline function by `const T &` gets its address in a register.** `m_pTextureFactory->SetPath(TString8("..."))` with an inline `SetPath(const TString8 &a_rPath) { m_oUnk14 = a_rPath; }` gives the original's `addi r29, r1, 0x8` once and `mr r4, r29` / `mr r3, r29` for the assignment and the destructor. Writing the assignment out (`m_oUnk14 = TString8(...)`, or a named local in a block) gives `addi rX, r1, 0x8` at each use, and the full-expression temporary also took an extra 8-byte stack slot.

## Findings from AGhost

<!-- archive: L1140-L1140 -->
- **The order of a virtual function's float and integer parameters shows in the caller's scheduling.** Floats go to f1/f2 and integers to r4/r5/... whatever their order, so a wrong order still links, but the caller's argument set-up is scheduled in parameter order: `lfs f1` before `mr r7` means the float parameter comes before the pointer one. AEnemy's slot 173 matched in all four callers only with `(const TVector4 &, TFLOAT, TFLOAT, TINT, TINT, TVector4)`; trying the orders of the later parameters found it.

<!-- archive: L1141-L1141 -->
- **A by-value `TVector4` parameter:** the caller copies the vector (`TVector4::VEC_ZERO`'s four words) to its stack and passes the copy's address. A named `TVector4 vZero = VEC_ZERO;` passed by const reference gives the same copy but keeps its stack slot for the rest of the function.

<!-- archive: L1143-L1143 -->
- **`a == 5 || a == 6` becomes one range check** (`addi r9, r9, -5; cmplwi r9, 1`); a local, a switch, `!=` with `&&` or the constant first all fold the same way. The original's separate `cmpwi 5; beq; cmpwi 6; bne` comes from an inline getter (`GetGhostState() == 5 || GetGhostState() == 6`, AGhost slot 179), as the vault's "adjacent-constant compares" note says. Inside a longer `||` chain (`x == 0x83 || a == 5 || a == 6`) the tests also stay separate.

<!-- archive: L1146-L1147 -->
- **An override that ignores its arguments still declares them** when a caller passes them: AGhost slot 179 passes its three arguments to AGhostBehaviour's slot 67, which only calls another member.

## Findings from ASSeqController

<!-- archive: L1157-L1162 -->
- A temporary that an inline member function is called on (`Get().GetId()`,
  `Get().GetMesh().Length()`) keeps its stack slot until the end of the
  enclosing statement, including every `else if` of an `if` chain. Reading a
  member of the temporary directly (`Get().m_strId.m_pBuffer`) frees the slot
  after the condition. The slot offsets of later temporaries show which form
  the original used.

<!-- archive: L1165-L1168 -->
- A by-value class parameter: the caller copies a named object to its stack
  and passes the copy's address, but passes a function's returned temporary
  straight through. A copy before a call is the sign of a by-value parameter.

## Findings from AMiniFleabot

<!-- archive: L1171-L1175 -->
- An inline accessor that returns a reference (`const TVector4
  &GetTranslation() const`) puts the member's address in a register before
  the other operands are evaluated (`addi r28,r31,0x70` before a call,
  then loads through r28). Reading the member directly folds the offset
  into each load. The register holding `&member` is the sign.

<!-- archive: L1185-L1186 -->
- A literal passed to a `const TFLOAT &` parameter gets a temporary at the
  top of the frame (after every local), not a named slot.

## Findings from AEnemy

<!-- archive: L1209-L1213 -->
- A local object constructed in one statement from a `?:` expression (a
  two-argument constructor) gets its stack slot before the locals of an
  inline function called inside that expression (`FindComponent`'s
  iterator); declared first and assigned field by field, its slot comes
  after them.

<!-- archive: L1221-L1224 -->
- An inline parameter is not constant-folded, so a helper like
  `(a_fUpper - a_fLower) * GetFloat()` called with `(0.0f, 100.0f)` keeps the
  `fsubs` of two loaded constants (`TRandom::GetFloatRange`).

## Findings from AEnemyBehaviour

<!-- archive: L1227-L1230 -->
- **Inline constants aren't canonicalised:** `i < m_aTasks.GetCapacity()`
  (an inline returning 5) keeps `cmpwi 5; bge`; a literal `4 >= i` style
  compare gives `cmpwi 4; bgt`. GCC 2.95 inlines at the RTL level, after the
  tree folding that would rewrite the constant.

<!-- archive: L1231-L1239 -->
- **Prologue parameter copies follow the declaration order:** the moves
  that save incoming parameters (`mr r27,r4`, `fmr f31,f1`) come in the
  order the parameters are declared, across the int and float register
  files. If the original copies a float before an int, the float was
  declared first. The registers stay the same, so callers keep working;
  only the mangled name and the source order of arguments change.
  (APopperVacuum `Update(TFLOAT, TVector4 *, TVector4 *, const
  TVector4 &)`; AWeapon `HitEntitiesInFront(const TVector4 &, TFLOAT, TINT,
  TFLOAT)`, which also fixed the call in AWeaponCleftBoyWonder.)

<!-- archive: L1263-L1269 -->
- **A local holding the constant isn't canonicalised either:** `TINT iFirst =
  0x16; ... x >= iFirst` keeps `cmpwi 0x16; bge`, where `x >= 0x16` becomes
  `cmpwi 0x15; bgt` (the value is propagated at RTL level, after folding).
  When the original's `bge`/`blt` constant is not the one a literal would
  give and no inline is in sight, try a local declared at the top of the
  function (ANTCharEntity `fn_7F079990`, ACalamitous `PlayStateAnimation`; the
  permuter found both as a dummy temporary).

<!-- archive: L1270-L1274 -->
- **`T2Array::operator[]`** (a member array behind an inline accessor)
  computes the array's address first (`addi rB,this,off; slwi; lwzx rD,rB,rI`)
  and doesn't fold `[n - 1]` into the displacement (`subi; slwi; lwzx`). A
  plain member array gives `slwi; add; lwz off(r)`. `APlayerManager`'s player
  array is one (`GetPlayer`'s base/index register order). It also puts a
  short-lived index in `r9` (or the next free of `r11`, `r10`, `r8`, ...)
  where a plain member array puts it in `r0`: the inline's `this` is the
  member's address (`this + off`, not a register), so it lands in a fresh
  temporary without the pointer flag, and an index next to a base without
  the flag gets `BASE_REGS` (`regs_loads_stores.md`, "`r0` or `r9` for an
  index"). APropGeneratorMain's target and barrier slots verified that way
  (`slwi r9,r9,2; lwzx r10,r8,r9`); ASoundManager's `m_aGroups` lookup in
  `PauseAllCues` (`mulli r9,r9,0x1c; lwzx r0,r28,r9`) and AVibrationManager's
  entry store in `AddRequest` (`slwi r9,r3,5; addi r11,r30,4` before the
  copy) match through such an accessor as well.

<!-- archive: L1294-L1296 -->
- **`p->IsExactly(v[i])`** loads `v[i]` before the `GetClass` call (the
  inline's argument is evaluated first); `p->GetClass() == v[i]` loads it
  after.

<!-- archive: L1308-L1310 -->
- **A singleton held in a local** before a call whose result indexes it
  (`APlayerManager *p = ms_pSingleton; p->GetPlayer(F(x))`) is loaded before
  the call into a saved register; written inline, it is loaded after.

<!-- archive: L1311-L1313 -->
- **A flag computed in an inline helper** (`return a || helper();` where the
  helper has its own `TBOOL` local) gets a different register from the same
  flag as a local of the caller: the two flags' registers swap.

<!-- archive: L1314-L1316 -->
- **Pointer parameters:** a parameter declared `TINT` and cast to
  `const TVector4 *` gives a different float register order from a real
  `const TVector4 *` parameter (the `(TINT)&v` call sites become `&v`).

## Findings from ACalamitous

<!-- archive: L1356-L1358 -->
- **Reading a member vector through a `const T &` local** makes an inlined
  `operator-` load x, y and z first and then store them; reading the member
  directly interleaves the loads and stores.

<!-- archive: L1361-L1364 -->
- **Bit-field setters on a `u16`:** `x = (TUINT16)((x & ~(3 << 2)) | (0 << 2))`
  (the GameCube SDK's `CARDSetIconSpeed` macro shape) keeps the 32-bit mask
  `rlwinm rN,rN,0,30,27`; the same update without the cast (`x &= ~0xC`,
  `(x | 3) & ~0xC`) gives `andi. rN,rN,0xFFF3` (game/GCSaveFileState.cpp).

- **An unsigned bit-field read through a narrow getter is a shift.** A
  2-bit field at the top of a word (`TUINT32 m_uiRotation : 2`) returned
  as `TUINT32` (or `TINT`) is read with an extract (`zero_extract`), so a
  test `r == 0 || r == 2` gives `srwi rN,r0,30; cmpwi rN,0`. Returned as
  `TUINT16` or `TUINT8`, GCC reads it with a plain shift, which combine
  merges with the test into `srwi. r0,r0,30` as the original has
  (`TGUITextureSection::GetRotation`, TGUIElement::PaintTextureSection).
  A signed field gives `srawi.` instead.

<!-- archive: L1382-L1383 -->
- **`TObject::IsA` inline vs `GetClass()->IsA(...)`:** the inline loads the
  class address before the virtual `GetClass` call; the explicit form after.

<!-- archive: L1389-L1393 -->
- **The base conversion of `this` has no null check.** A cast of another
  pointer (`(ANTWorldEntity *)a_pBoss`, or `(ANTWorldEntity &)*a_pBoss`)
  does. When the original calls a base-class inline on a parameter with no
  null check, the call is inside an inline member of the derived class
  (`a_pBoss->GetSchedule()` returning `FindComponent<...>()`).

## Findings from ACrocker, APlankton, APropDoor and the prop units

<!-- archive: L1426-L1427 -->
- **An if/else with two `operator-` expansions** (cross-jumped) matches where
  a ternary of lvalues does not.

<!-- archive: L1438-L1446 -->
- **A field reached through an inline accessor that returns a reference**
  (`m.AsBasisVector4(BASISVECTOR_UP).w *= 2.0f`) puts the sub-object's
  address in a register (`addi r9,r31,0x20; lfs f0,0xc(r9)`); the plain
  field (`m.m_f24`) folds the offset (APlankton's constructor, APropDoor's
  slot 34).
  With several rows set one after another, the accessor also derives one
  row's address from another (`addi r9,r11,32`); `((TVector4 *)&m)[r].Set(...)`
  gives every row its own `addi rN,r30,off` and folds element 0 into
  `stfs f0,off(r30)` (ASkyDome's constructor).
- **A local struct's elements set through saved registers, element 0's first
  field through the frame** (`sth r9,0xc(r1)` but `stw r11,4(r25)`, with
  `addi r25..r28,r1,N` for each element and `&local` hoisted to the top, one
  of them copied from the constructor loop's base, `mr r25,r9`): the source
  went through an inline accessor that returns the element's address
  (`oFormat.GetStreamFormat(i)->m_Unk = 0`, de Blob's `TVertexFactoryFormat`).
  CSE folds `0(reg)` back to the frame offset but keeps `4(reg)`, and GCSE
  shares the addresses across the calls. Plain `oFormat.m_aStreamFormats[i]`
  folds every store into the frame; references per element get the frame
  size but not `&oFormat` (CreateResources, 184 differing instructions to 0
  together with one reused `pResource` local for three `CreateResource`
  results).

<!-- archive: L1447-L1450 -->
- **Calling a method and then storing a field on one array element in a
  loop:** `a[i].F(); a[i].m_p = x;` makes two induction pointers (a `stwx`);
  an inline setter (`a[i].SetOwner(x)`) shares one pointer and keeps the
  count-down loop.

<!-- archive: L1451-L1453 -->
- **A temporary passed to an inline operator's `const &` parameter is
  copied** into its own stack slot (`rcPosition + VEC_NEGY * y`: the
  product's x/y/z copied as words, w later), which the original showed.

<!-- archive: L1470-L1472 -->
- **Inside a `new` expression the allocation comes first:**
  `m_p = new A(TPString8::Create(...GetModelRef()...), this);` calls
  `TMalloc` before the pool and the model ref (APropTrampPlatform).

## Findings from the shield, weapon and GUI units

<!-- archive: L1546-L1551 -->
- **An inline helper changes load order against written-out code.** The
  particle-ageing code in Unk7F1E37D8's fn_7F1E3D3C loads the member before
  the `-1.0f` only through an inline function, and AWeaponBubbleWand's
  in-place `TransformVector(v, m, v)` passes the vector's address as
  `addi r3; mr r5, r3` only through an inline wrapper (a direct call reuses
  a saved address register).

<!-- archive: L1552-L1555 -->
- **Call an inline on the member itself, not through a local pointer to the
  member**: `m_oUnkD0.m_vUnk10.Set(...)` (ACrystalCentre) and
  `m_oTransform.GetTranslation(v)` (Unk7F2AE940) give the original's store
  and load order; `TVector4 *p = &m_oUnkD0.m_vUnk10; p->x = ...` does not.

## Findings from the ghost units and AFairy

<!-- archive: L1594-L1597 -->
- **Keep such helpers out of class headers.** An inline member function in a
  class header is emitted out of line in the class's own unit (an
  `AParticle::SetUnk10` grew AParticle.cpp by 0x28 bytes); use a
  `static inline` in the one `.cpp`.

<!-- archive: L1598-L1603 -->
- **A by-value return through an inline helper gives two struct copies.**
  `mOut = Multiply(mLocal, mBone)` with
  `static inline TMatrix44 Multiply(a, b) { TMatrix44 r; r.Multiply(a, b); return r; }`
  copies the result to a temporary and then into `mOut` (two 16-word loops),
  and puts the temporaries after the declared matrices on the stack (the
  ghost units' slot 61).

<!-- archive: L1632-L1634 -->
- **Deferred inline functions are emitted in source order** after the
  static initialiser (AGhostGuard's three trailing inlines).

## Findings from the bomb projectile units

<!-- archive: L1646-L1648 -->
- **`TObject::IsA(cls)` and `GetClass()->IsA(cls)` differ.** The inline
  wrapper loads the class address (`lis/addi`) before the `GetClass()`
  call; the spelled-out form loads it after.

<!-- archive: L1649-L1657 -->
- **A reference cast has no null check.** `TObject &rObject = *p;
  X &r = static_cast<X &>(rObject);` adjusts the pointer directly, while
  `&static_cast<X &>(*p)` and a pointer `static_cast` keep the
  `cmpwi/beq` null test. When the original reloads the pointer at each use
  (a field read inside a condition, `lwz r9,0x34(r31); lwz r0,0x29c(r9)`),
  a named local changes the registers; an inline function that casts its
  reference parameter (`static inline X &AsX(TObject &a_r) { return
  static_cast<X &>(a_r); }`, called as `AsX(*p->m_pObj).m_iField`) gives the
  bare offset with nothing else changed.
- **A virtual call on a reference cast loads the vtable from the unadjusted
  pointer** (`lwz r9,-4(r3); addi r3,r3,-24`) when the cast is written in the
  call (`static_cast<X &>(rObj).Virt()`). Bound to a named reference first
  (`X &rX = static_cast<X &>(rObj); rX.Virt();`), it subtracts first and
  loads from the adjusted pointer (`subi r3,r3,24; lwz r9,20(r3)`), as the
  original does in AGndMotorComponent `fn_7F0B957C`. `static_cast<X &>(*p)`
  written on a dereference brings the null check back.
- **`TMath::Max(a, b)` / `Min(a, b)` argument order shows in the compare:**
  the inline compares `a` against `b` (`fcmpu cr0, a, b` / `cmpw a, b`) and
  takes `&a` first (`addi r9, r1, a`, then `li r9, &b` in the other arm).
  When the operands are the other way round, swap the arguments
  (`Max(fStep, g_fMin)`, `Max(iLineWidth, iMaxWidth)` matched two functions'
  compares).
- **The largest of three where each arm compares its own register with
  the third (`fcmpu a,b; ...; bso L; fcmpu a,c; addi r9,&a; b J; L: fcmpu
  b,c; addi r9,&b; J: cror; bso K; addi r9,&c; K: lfs f0,0(r9)`):** not
  `Max(Max(a, b), c)` (that compares through the chosen pointer), but a
  test with one `Max` per arm: `const TFLOAT &rMax = !(a <= b) ? Max(a, c)
  : Max(b, c);` (the shared tail is cross-jumped). APropTravelator
  `OnTouched`, 32 -> 0.

<!-- archive: L1658-L1661 -->
- **Argument order follows variables, not literals.** A mask held in a local
  (`TINT iMask = -0x93;`) is loaded where the original loads it; the same
  literal written in the call moves to the end of the argument setup. A
  ternary written inside the call puts the vtable load before the ternary.

<!-- archive: L1662-L1668 -->
- **One call, arguments set in both arms:** when the original sets the
  arguments (including `this`) in each arm of a test and branches to one
  shared `bl` (`mr r4, rA; mr r3, r30; b L` / `mr r3, r30; li r4, -1; L: bl`),
  the source made the call twice: `if (c) p = f(a); else p = f(b);`.
  Cross-jumping merges the two calls. `f(c ? a : b)`, or a local set in an
  `if`/`else`, gives one argument setup with `li; bne; mr` instead
  (`AProjectileDoomsdayLaser::Unk03`).

<!-- archive: L1671-L1680 -->
- **Inline members of a class with a vtable are emitted in that class's
  unit** even when only another unit calls them (`FollowBone` in the
  FleabotBomb header grew its unit by 0x10). A plain struct without a
  vtable (`ACollisionHitListIterator`) does not emit its inline operators.
  Their float constants follow the vtable in `.rodata`, even when the
  function is `TSTRIPPED`. So an inline helper the original has no copy of
  belongs to a class whose vtable is in another unit: the TGUI components'
  `ComputeAlphaFunction`/`ComputeSizeFunction` are `TGUIComponent`
  members (as in OpenBarnyard), not members of each component, or each
  unit gets a stray `255.0f` after its vtable.

- **A helper that must be emitted in a unit without the class's vtable is a
  free inline function, not a member.** `inline void C::F()` defined there
  after its caller leaves an undefined symbol; `inline void F(C *a_p, ...)`
  defined after its caller is called with `bl` and written with the saved
  inlines (game/ACharCollision.cpp, 0x7F078B88).
- **Saved inlines out of place show where the source put the classes.** They
  are written last, in the order the bodies were read. The original of
  game/ACharCollision.cpp ends with callback class 1 (destructor, slots 6, 5,
  1), class 2, a free inline, class 3: so all their virtuals were defined in
  the class bodies, in that order, and class 3 stood after the free inline.
  Tell-tale in `tools/fnorder.py`: destructors in the middle of the order.
- **`add r3,rIndex,rBase` with a hoisted array address, where `add
  r3,rBase,rIndex` comes out:** the array pointer comes from an inline
  accessor (`T *GetItems() { return m_aItems; }`) indexed outside it,
  `x.GetItems()[i]`, and written out at each use instead of through one
  reference (fn_7F078188). An `operator[]` or a named pointer gives the other
  order. A shared constant that `tools/constlocals.py` "fixes" can be only a
  symptom of this: it changes the loop pass's budget.
- **Some conditions' temporaries keep their stack slots busy and later ones
  don't:** an `else if` chain holds every earlier condition's temporaries, a
  separate `if (...) { ...; continue; }` frees them (ASSeqController's eight
  name checks: identical in form, the last two are separate `if`s).
- **A branch that skips a shared null test:** `p = Find(x); if (p == TNULL) p =
  Play(x);` with `Find` an inline that returns the value; one inline that does
  both and sets a reference parameter keeps the test (fn_7F0A1DC0).
- **A plain array member may be a `T2Array`.** With `x.m_a[i]` an array
  reference, the base and index registers of a pointer walk and an indexed
  access come out swapped; all of them through `T2Array::operator[]` (no
  pointer local) match (AEnemyTrigger's `m_aPairs`). Any body of the operator
  gives the same code. A local array cleared through a saved copy of its own
  address (`addi r30,r1,8; mr r3,r30; bl MemClear`) is a small class whose
  constructor clears it.
- **A member loaded into one register for a loop's test and again for its
  body, where only an empty loop helped:** the test is an inline function
  (`while (HasSpawnsLeft(this))`, ACalamitous 0x7F118A78).
- **`VERIFIED` in fncmp but 99.9% in objdiff, two float constants swapped in
  `.rodata`:** one of them is computed, e.g. `DegreesToRadians(50.0f)`: GCC
  folds the product later and writes its constant after the plain literals of
  the same condition (AWalker 0x7F0F3AF4). `tools/poolmap.py UNIT` shows the
  swap; count a function as matched only from `report.json`.
- **`T *pChar = this;` locals are often ours, not the original's.** Dropping
  them (calls and members through `this`) took AWalker 0x7F0F3AF4 from 213 to
  62 differ and 0x7F080534 from 200 to 95. Where the second base's address
  (`this + 0x10`) is kept in a register from one point on, the local is real.
- **A null-checked `+ 0x18` before a call** (`p = TNULL; if (x) p = x + 0x18;`)
  is the implicit conversion of an entity pointer to `TObject *`, made in the
  call's argument (Unk7F1DC898 0x7F1DD090).
- **`lis` of a constant in an early block that never loads it there:** a
  variable starts at that constant (`TFLOAT fAlpha = 0.0f;` before an
  `if`/`else` that sets it; AMiniFleabot 0x7F0FD650).
- **`vDirection *= f` against `vDirection.Multiply(f)`:** the operator's inline
  call keeps `&vDirection` in a register for later uses (ACalamitous
  0x7F119A98), the direct call forms it afresh (Unk7F1DC898 0x7F1DD090).
- **One instruction left, same opcode, another offset:** compare the field.
  AProjectileGhostFist read `.w` for `.y`; no register work can fix that.
- **A vector's components stored through a saved copy of its own address**
  (`addi r22,r1,8; stfs f0,4(r22)`) where `Set(-v.x, ...)` stores straight to
  the stack: the engine function assigns `x`, `y`, `z`, `w` one by one
  (`TVector4::Negate3(const TVector4 &)`; the header fix also matched
  APropGeneratorMain).
- **`clrlwi rN,rN,16` repeated at each use of an index:** an inline's
  parameter is 32-bit and is cut again inside; the original's took `TUINT16`
  (ARibbonParticles's strip indices).
- **A colour or sum built in one expression whose products come out in another
  order:** each channel has its own local (`TINT iRed = end + (((start - end) *
  t) >> 8);`), packed afterwards (Unk7F226548 0x7F228200).
- **A stray copy of a saved address before a loop (`mr r26,r30`), with the
  loop counter taking the freed register,** was one `TINT i` shared by the
  function's two loops (fn_7F0A81DC: 171 differ -> 0). The counter's register
  is the same in both loops of the original. Try `tools/varmerge.py` first;
  here it missed it until the last line used the items accessor too.
- **The slot a late temporary takes shows which locals' block has ended.** In
  fn_7F0777E4 the last call's return value reuses the slot of a saved vector:
  the saved vectors were in the `else` of the early-return test above.

## Findings from the projectile, pickup and weapon units (second round)

<!-- archive: L1715-L1718 -->
- **A by-value inline parameter is copied into its own slot;** a named
  block-scoped vector initialised from an expression and passed by `const &`
  is read through a saved address register (AProjectileDrip's drag step:
  `{ TVector4 vStep = v * -k * dt; m_vUnk20.Add(vStep); }`).

## Findings from the near-miss pass (TViewport, GetHitVertices, sound banks)

<!-- archive: L1797-L1802 -->
- **OpenBarnyard's one-argument `TMatrix44::Multiply(rhs)`** (`TMatrix44 temp
  = *this; Multiply(temp, rhs);`) copies through the `this` pseudo: the
  64-byte copy loop uses `r9` for the source and `r11` for the destination,
  and the call recomputes `addi r4,r1,temp`. A plain `TMatrix44 tmp = *p;
  p->Multiply(tmp, x)` swaps the two registers. GetHitVertices has it as a
  file-local static inline helper.

<!-- archive: L1803-L1807 -->
- **Adding an inline function to a widely included header renumbers
  function-local statics** (`s_aColours.837` became `.840` in AGhostPirate):
  the `NAME.N` suffix counts declarations in the translation unit. The
  linked binary doesn't change, but `symbols.txt` names stop pairing. Put a
  helper that only one file needs into that file.

<!-- archive: L1833-L1833 -->
- **A post-increment argument of an inline function gives `mr rT, rV; clrlwi rT, rT, 16`:** the old value is copied before the parameter's conversion, and CSE doesn't merge it with another conversion of the same variable. Passing `v` twice without the increment gives one `clrlwi` and a `mr` of its result instead (game/AParticleQuadBatch.cpp, `SetIndex(i++, v++)`).

<!-- archive: L1837-L1837 -->
- **Out-of-line-looking functions mixed in with template instances at the end of a unit** were template instances themselves (written in the order first needed) or `inline` functions defined after their callers (written last, as called local copies). game/ATextureLibraryManager.cpp has both.

<!-- archive: L1839-L1839 -->
- **Template functions another unit calls, in a `-fno-repo` unit:** with `-fno-weak` and no repository, an implicit template instance is a local symbol, so the link fails (`ngcld` exits 99 silently; GNU `powerpc-eabi-ld -T build/GNOE78/main_vm.elf.ld` names the undefined reference). An explicit instantiation of just those members (`template void T2DynamicVector<TINT>::Clear();`) makes them global and leaves the others in place.

<!-- archive: L1842-L1842 -->
- **Subtracting the translation through `GetTranslation()`:** `a - GetTranslation()` (the inline accessor returning `const TVector4 &`) loads the entity's y and z before the other operand and keeps `this + 0x60` in its own register; `a - m_vTranslation` interleaves the loads. ANTCharEntity's fn_7F07B1D0 and fn_7F07DBD4 only match with the accessor, on both sides when both are entities.
- **`addi rS, rE, 0x60` before a virtual call whose result feeds a vector temporary, then `4(rS)`, `8(rS)` after it:** `e->GetTranslation() + TVector4(0, -e->F()->y, 0, 1)`. The accessor's result (the inline operator's `this`) is computed before the temporary is built, so it waits in a saved register across the call; `e->m_vTranslation + TVector4(...)` or a named offset vector computes the address after (AProjectileDoodleBob::FindSwitchBelow).

<!-- archive: L1848-L1848 -->
- **A call's vector result built straight into a stack parameter, then stored through a pointer loaded after the call:** a by-value parameter of an inline setter (`static inline void SetCentre(ACollisionObject *p, TVector4 v) { p->m_vUnk10 = v; }`). `p->m = f();` loads `p` before the call; a named local copies through a register.

<!-- archive: L1850-L1850 -->
- **An unchecked downcast that is then tested:** `subic. rN,rP,0x18; beq` tests the result of `p - 0x18`, which a `static_cast` to the derived class never gives (it tests `p` first). The source did the pointer arithmetic itself (a small inline helper returning `(Derived *)((TUINT8 *)p - 0x18)`) and compared that with `TNULL`. (ANTCharEntity slot 33.)

<!-- archive: L1853-L1853 -->
- **A reference-returning helper passed straight as an argument** (`p->F(name, TMath::Max(a, b))`) loads `p` before the compare; a float local (`TFLOAT f = TMath::Max(a, b); p->F(name, f);`) loads it after the compare and dereferences the chosen pointer at the call (ANTCharEntity `fn_7F07C86C`).

<!-- archive: L1885-L1895 -->
- **An inline helper that returns a value costs a register copy:** a
  helper such as `p = Find(name); if (!p) p = Play(name); return p;` called
  as `pRef = Helper(name);` keeps its own `p` and copies it into `pRef` at
  the end (`mr. r3,r3` and a later `mr r30,r3`). The original's code with
  the same body written out at each call site gives `mr. r30,r3` straight
  into `pRef`. GCC's cross-jumping then merges the written-out copies'
  identical tails, so the original shows one shared find-or-play block
  that each `case` jumps to after loading its own name. A float parameter
  of such a helper is also loaded at the inline's entry and kept in an
  `f` register across the calls, instead of right before its use. (AJimmy's
  move helpers `PlayBlasterAnimation` and `PlayFlareGunAnimation`.)

<!-- archive: L1914-L1917 -->
- **Copying a member through a const-reference accessor changes the load
  order:** `TVector4 v = GetTranslation();` (returns `const TVector4 &`) and
  `TVector4 v = m_vTranslation;` schedule the four word loads differently
  around a following `v.y += h;` (AShieldTimmy's slot 11).

<!-- archive: L1934-L1938 -->
- **A class returned by value ends with `mr r3, rN`:** the callee returns
  the hidden return-slot pointer it was given. A `void F(T &out, ...)`
  declaration compiles the same at the callers (`T v; F(v, ...)` and `T v =
  F(...)` both pass `&v` in r3) but not in the callee, and `T &F(T &out,
  ...)` changes the order of the callers' argument set-up.

<!-- archive: L1939-L1946 -->
- **An inline accessor in a call's argument list is evaluated before the
  stack arguments are stored:** for a call with more than eight integer
  arguments, `F(..., TNULL, 0, p->m_iMask, 0x27)` stores the constant stack
  arguments first and loads `p->m_iMask` after them (the loads can't move
  above the stores), while `F(..., TNULL, 0, p->GetMask(), 0x27)` (an
  inline `return m_iMask;`) loads it first, like any call-type argument.
  When the original loads a member before storing constant stack
  arguments, look for an accessor (APlayerEntity slot 149).

## Findings from the platform units (APropPlatform)

<!-- archive: L2073-L2073 -->
- **Address of a member kept in a register:** `lwz rX, 0x10(r23)` with `r23 = this + 0x230` (the address passed to an earlier call on the member) means the member's field is read through an inline member function of the member's class (`m_oEntries.GetEntries()[i]`); a direct `m_oEntries.m_pEntries[i]` folds to `this + 0x240`. An inline `operator[](i)` is not it: the index becomes its own pseudo and `[i - 1]` stops folding into a negative displacement.

<!-- archive: L2076-L2076 -->
- **Two-level clamp written per component:** `if (!(x <= -e) && x < 0) x = -e; else if (!(x >= e) && !(x <= 0)) x = e;` shares one `stfs` for both stores. A shared `static inline` helper taking `TFLOAT &` gives the same first component but addresses the others through a pointer (`lfsu`).

## An int constant converted to float at run time

<!-- archive: L2187-L2192 -->
- **Constants passed to inline functions inside a loop end up in saved
  registers.** `mat->SetTextureNum(3); mat->SetTexture(1, TNULL);` puts 3
  and 0 in callee-saved registers before the loop (`li r21,3; li r22,0`);
  the same stores written as `mat->m_iNumTex = 3;` load each constant with
  `li r0` at its use. The `SetTexture(1, ...)` store also goes through the
  array's address (`addi r9,r9,0x14; stw r22,4(r9)`).

<!-- archive: L2193-L2198 -->
- **Copying x, y and z of a local vector through a reference keeps each
  load after the previous store.** `dst.Set((const TVector3 &)v)` (an inline
  that reads `a_rcVec.x` etc. and sets w to `1.0f`) gives `lfs x; stfs x;
  lfs y; stfs y; ...`, still addressing the local through `r1`;
  `dst.Set(v.x, v.y, v.z, 1.0f)` loads all three first. Through a helper
  such as `v.AsVector3()` GCC keeps `&v` in a saved register instead.

<!-- archive: L2208-L2212 -->
- **No anonymous structs in GCC 2.95 C++** (`anonymous class type not used to
  declare any objects`). To give a word two names (a pointer in some blocks,
  a float in another), use one anonymous union per word:
  `union { void *m_pUnk00; TFLOAT m_fUnk00; };`. An inline accessor that
  returns a reference to a reinterpreted view changes the scheduling.

## An inline helper's pointer parameters keep a local's address in a register

<!-- archive: L2240-L2247 -->
- An inline helper that writes through pointer parameters
  (`Parts(c, &fR, &fG, &fB, &fA)`) leaves `&fR` (`addi rN, r1, 8`) in a
  pseudo; a later call taking `fR` by reference in both arms of an if/else
  then reuses it, computed once before the branch. The original computes
  the address in each arm: write the assignments in the function itself
  (`TFLOAT fR = ...;`). Nicktoons Unite!'s front-end colour step
  (BlendColour: one instruction more, 161 off, until the helper went).

## Struct copies into locals, and loop counters

<!-- archive: L2289-L2298 -->
- **Copy-initialising a local struct from a reference stores through the
  local's address.** `TVector3 v = m.AsBasisVector4(i).AsVector3();` (the
  implicit copy constructor, so `&v` is taken) copies the first word to
  `off(r1)` and the rest through a register holding `r1+off`, and makes `v`
  addressable for the rest of the function. Copied from a by-value return
  (`static inline TVector3 Row(...) { return ...; }`,
  `TVector3 GetPosition() const { return m_vPosition; }`), all words go to
  `off(r1)` directly. Binding the local to a `const T &` (an `operator-=`
  or other inline taking a reference) has the same effect as the copy
  constructor; write those uses per component.

<!-- archive: L2311-L2314 -->
- **`(const TVector3 &)v` vs `v.AsVector3()` as a call argument:** the
  inline accessor's `this` makes GCC reuse a saved register already holding
  `&v` (`mr r5,r27`); the reference cast forms the address again at the
  call (`addi r5,r1,8`), as the original's sound call in `fn_7F1E9F34` did.

<!-- archive: L2315-L2321 -->
- **A matrix copied to a local and passed to the next call: an inline
  helper re-forms its address.** `TMatrix44 m = a_r; a_r.Multiply(m, b);`
  keeps the block copy's start pointer for the call (`addi r9,r1,72` ...
  `mr r4,r9`). The original's `addi r4,r1,0x48` again at the call comes from
  the copy inside an inline member (Toshi's one-argument
  `TMatrix44::Multiply(const TMatrix44 &)`: copy `*this`, then the
  two-argument Multiply).

<!-- archive: L2331-L2345 -->
- **A local saved and restored around a call: plain assignments keep its
  address in a saved register.** `vOld = p->m_v; ... p->m_v = vOld;` with
  struct assignments (block moves) puts `r1+off` in a pseudo at the save,
  CSE reuses it at the restore, and it lives across the call in a saved
  register (`stw rN,4(r25)` with `r25 = r1+off`). When both copies go
  through inline functions with reference parameters (the local
  copy-initialised through a user-declared `T(const T &o) { *this = o; }`,
  and restored through an inline setter `void SetX(const T &v) { m_x = v; }`)
  every word is addressed as `off(r1)` and only the source object's field
  address stays in a register. A struct whose class has no user-declared
  copy constructor (implicit, bitwise) still gets the register (Nicktoons
  Unite!'s TLightingNode::Render: TVector3 needed one). Adding one to a
  shared class changes every class that contains it: their implicit copy
  constructors become memberwise and copy float members through FPRs, so
  give those a `*this = o` copy constructor too (TSphere).

## Findings from APhaseSoldier and ACamera's HUD elements

<!-- archive: L2445-L2448 -->
- **An inline wrapper changes register use:** `vPos /= 2.0f` (inline
  `operator/=` calling `Divide`) recomputes `&vPos` (`addi r3,r1,N`) for each
  call, while a direct `vPos.Divide(2.0f)` next to another use keeps `&vPos`
  in a saved register (one more instruction and one more `stmw` register).

<!-- archive: L2467-L2470 -->
- **Inline float colour helpers:** `MakeColour(r, g, b, a)` with int
  arguments and a float helper `Colour(fR, fG, fB, 1.0f)` that converts inside
  give the same instructions with the green and blue registers swapped.

## Findings from AGhostSchedule and AGhostRatSchedule

<!-- archive: L2473-L2477 -->
- **A getter called at every use:** when the original calls a small getter
  (`GetGhost()`, 2-3 instructions) before each use instead of once, write the
  call at each use. When both the object and an argument come from the getter,
  the object (and its vtable entry) is read first, then the getter is called
  again for the argument.

## Findings from the behaviour units (AGiantClam, AFleabotBoss, AWalker, ACrocker, AZombie)

<!-- archive: L2499-L2504 -->
- **A call in one argument:** when one argument of a call is itself a call
  (`Hash->Query(&pos, &count, &cb, ..., Range())`), ProDG works out the
  other non-constant arguments (`&pos`, `&count`) before that call and keeps
  them in saved registers. If the original computes `&count` right at the
  call, read the singleton, the position pointer and the inner call's result
  into locals first and pass the locals.

<!-- archive: L2519-L2524 -->
- **Vector temporaries:** `v = a - b;` (a declared earlier) puts the inline
  `operator-` result in one slot, its return temporary in a second and then
  copies into `v`; passing `a - b` straight to a `const TVector4 &` parameter
  later reuses the same two slots. Vectors declared inside an `if` block free
  their space for later temporaries (a `FindComponent` iterator after the
  block reuses the first one).

<!-- archive: L2530-L2533 -->
- **Stand-in constants:** an out-of-line stand-in puts its constant before
  the vtable; an inline one (defined in the header) puts it after the class
  name.

## Findings from AEnemySchedule (schedule slots 16 and 17)

<!-- archive: L2542-L2546 -->
- **A sum passed straight to a `const &` parameter:** `g(pos + v, ...)` and
  `TVector4 t = pos + v; g(t, ...)` give the same instructions, but the first
  loads the object pointer for `pos` earlier (between the `fadds` of the
  previous statement). A few scheduling differences around a vector sum fed to
  a call: try passing the expression directly.

<!-- archive: L2547-L2549 -->
- **`if (!(a > b)) { ...; return; } X;`** gives `bgt X` with the block falling
  through, for an original that jumps forward on `bgt` to a call placed after
  the other path.


## Findings from AIceCube

- **An inline getter keeps a load after earlier stores:** when the original
  stores a local vector and only then loads the object for the call
  (`stfs` x4, then `lwz r3,0x2c(r24)`), but your build loads `m_pUnk2C` first,
  call through the getter (`m_oUnkD0.GetModel()->SetBoundingSphere(oVec)`). The
  direct member read is moved above the stores; the getter's read is not.
- **Initialiser list vs body for plain members:** the original's stores follow
  declaration order when the members are in the initialiser list, ahead of a
  later `TRef` member's null store. Put them in the body and the `TRef` null
  store comes first instead (AIceCube's constructor: `m_pUnk210(TNULL),
  m_vUnk220(1,1,1,1), m_iUnk230(-1), m_fUnk234(0.0f)`).

## Findings from AJellyFishHarvester

- **`m.GetTranslation(v)` (output parameter) vs `v = m.GetTranslation()`:**
  when the original copies a matrix row into a declared vector with stores
  relative to `r1` and only later puts the vector's address in a register,
  but your build computes `&v` first (often into a saved register that the
  rest of the function then uses), call `TMatrix44::GetTranslation(v)`. The
  assignment form makes `&v` a pseudo before the copy; the output-parameter
  inline copies through the frame. (`FireCannon` matched, `SetSuckEffect` 19
  -> 2; a `tools/sweep.py` run over all units also improved two more.)
  The other way round, a vector copied into a matrix row
  (`m.GetTranslation() = v`) reads `v` through its address register when
  `&v` is in one; the original's reads relative to `r1` came from
  `m.SetTranslation(v)` (`AimCannon`).
- **Two calls each given a vector of four values, the next call's `this`
  load (`lwz r3,off(rThis)`) before some of the vector's stores in the
  original but after them here:** the original passed temporaries
  (`p->F(TVector4(0, 0, 0, w)); p->G(TVector4(a, b, a, 1.0f));`). One
  local filled twice with `Set()` gives the same stores (some through `r1`,
  some through the vector's address in a saved register) but the load
  waits for all of them (APropIgnitableBreakable's property reader: 4 ->
  0).
- **An inline helper's by-value pointer parameter vs the caller's own
  variable.** When an inline takes a pointer by value and passes it on by
  reference (`AddPropertySpec(set, ordered, TGUIPropertySpec *p)` calling
  `Push(const T &)`), the parameter gets a stack slot and the caller's value
  is copied into it at the call: `mr r29,r3` after `new`, the temporaries'
  destructors, then `stw r29,slot`. When the original stores `new`'s result
  straight into the slot (`stw r3,0x40(r1)` before the name temporary's
  destructor, a different slot for each spec), the caller's variable is the
  one whose address is taken: give each spec its own variable and call
  `Push(spec)` on both sets directly (TGUIStyle, TGUIWindow and TGUIWidget
  `InitialiseClass`, 12.5 KB of code). Two pushes of the same variable then
  each copy `&spec` into their own parameter register (`addi r31,r1,0x40;
  mr r17,r31`), as the original does.
- **`obj.F()` on a global loads `&obj` where it is used; `pObj->F()` loads it
  where `pObj` is set.** GCC 2.95 substitutes a constant `this` into an
  inline lazily, so `ms_oInfo.AddComponentName(Create(...))` computes
  `&ms_oInfo` after the argument's call. When the original computes the
  address (and `&ms_oInfo.m_aMember`) before the argument's calls, and again
  before the next such statement, call through a block-scoped pointer per
  statement: `{ TGUIWidgetInfo *pInfo = &ms_pWidgetInfo;
  pInfo->AddComponentName(...); }` (TGUIWindow `InitialiseClass`). One
  pointer shared by both statements is not the same: its register is then
  tied differently in the inlined array code.

- **Under `-frepo`, a template member defined out of the class with
  `inline` is never inlined.** A toy test: `template<class T> struct A {
  ~A(); };` with `template<class T> inline A<T>::~A() {...}` (before or
  after the caller) gives `bl _._t1A1Zi` from every caller when compiled
  with `-frepo`, and inlines it without `-frepo` (with or without
  `-fno-implicit-inline-templates`). Defined inside the class body, it is
  inlined either way. So a called template instance in the original (a
  `bl` to a `-frepo` global) can mean that member was written out of the
  class; it changes every instance of that template at once (it did not
  fit TGUIWidgetInfo's destructor, which inlines `TArray<TPString8>`'s
  destructor but calls `TArray<TGUIStateVarInfo>`'s).

- **`mr r3, rX` after the `li r4`/`li r5` arguments where the original has
  it first:** check the callee's return type. A call declared to return a
  value (`TBOOL`) when the real function returns `void` changes the
  scheduling of the argument moves, even when the value is never used. The
  `TTexture` stubs aliased to `TTextureResourceHAL`'s methods returned `TBOOL`, and
  both skin and effects material `PreRender`s were off by this until they
  returned `void`.

- **A float conversion done inside an inline with a float parameter is
  scheduled later than the same expression written at the call:** with
  `SetColour(1, (TINT)(m_fUnk64 * 255.0f))` written out, the `255.0f`
  load and multiply come before `li r3,1` and the `TMath::Min` result
  pointer takes `r11`; with `static inline void SetFadeAlpha(TFLOAT a)
  { SetColour(1, (TINT)(a * 255.0f)); }`, `li r3,1` comes first and the
  registers match (ASBL1SandyEscortState `fn_7F202140`, 16 -> 0). The same
  goes for setters: AWorldMeshHAL::Render matched with the TRenderPacket
  setters and `if (iClip == 0) SetLightDirection(TVector3(1,0,0)); else
  SetLightDirection(TVector3(0,0,0));` in place of a ternary into a local.
- **`add rD, rIndex, rBase` (offset first) for an array element's address
  where ours has `add rD, rBase, rIndex`:** pass the element by reference to
  an inline instead of calling the method on it directly.
  `(p + i)->Compare(v)` and `p[i].Compare(v)` both give base first;
  `static TINT Compare(const T &a, const T &b) { return a.Compare(b); }`
  called as `Compare(*(p + i), v)` gives the offset first, in the binary
  search and in the strength-reduced scan loop alike
  (TFileLexerUTF8::Define). A member access through the element
  (`(p + i)->m_oName`) also gave offset first (PPropertySortedArray).
- **`mr r3` scheduled after `mr r4` before a call whose result is unused,
  where the original has r3 first: the callee may return a class by value.**
  `TVector2 F(Event *, TINT)` (hidden return pointer in r3, returned in r3)
  and `TVector2 &F(TVector2 &a_rOut, Event *, TINT)` compile to the same
  callee code, but only the reference form's call sets r3. Then a later
  `mr r3,...` depends on the call instead of on the argument move, the r3
  move has one dependant fewer than the r4 move, and the scheduler's
  tie-break (`rank_for_schedule`: more dependants first) puts r4 first.
  `TVector2 oStick = F(pEvent, i);` gave the original's order
  (APlayerInputComponent `GetStickAxes`, now `__FPQ215...InputEventi`).

## Temporaries and getters in call expressions

- **The object pointer is loaded before a temporary argument is built in
  the original, but after it here:** build the temporary inside the call
  (`m_pUnk18->GetModelRef()->F(TString8("x", 0))`,
  `obj->F(TVector4(0, 0, 0, a))`) instead of in a named local declared
  first. A named local is built at its declaration, so everything for it
  comes before the object load (APropWater, AWeaponFreezeRay constructor).
- **The reverse: the original calls the argument's function first and
  reloads the object pointer after it** (`bl GetTextureSection; mr r5,r3;
  lwz r3,0xc8(r28)`): the argument was a named local set in its own
  statement (`T2GUITextureSection *pZap2 = T2GUITextureSectionManager_GetTextureSection("zap2");
  m_pFrame->SetFramePicture(1, pZap2);`). With the call inside the argument
  list GCC loads `m_pFrame` first and keeps it in a saved register across
  the call (AGUIFramedText `SetText`, AHudCountIcon's title string).
- **The original reloads a model pointer before each call:** call the
  getter again for each call (`m_pAnimD0->GetModelRef()->A();
  m_pAnimD0->GetModelRef()->B();`) instead of keeping a `TRef` local. A
  getter that returns a member of an embedded object (`m_oUnkD0.GetModel()`)
  keeps the base pointer in a register across the calls
  (APropCalamitousBarrier, APropWater `Tick`).
- **A packed colour constant (`lis`/`ori`) placed one instruction off in a
  loop preheader:** the source may have built it with an inline helper
  that folds to the constant. Its return value goes through an extra
  pseudo, which moves the `ori` (permuter hint: the constant assigned
  through an extra `int` variable). Check whether the bytes are
  `(int)(f * 255)` of round floats: 0x7F7FE57F is
  `MakeColourFromFloats(0.5f, 0.5f, 0.9f, 0.5f)` (Unk7F2220F8 `fn_7F22338C`).

- **`lhz` of the low half of a 32-bit field:** a halfword store of a
  `TUINT` value that is only a load (`a_uiVertex + m_uiNumVertices` with
  the vertex the constant 0) gives `lhz 18` instead of `lwz 16` when the
  value passes through an inline's `TUINT16` parameter (a setter): the
  parameter's zero-extension combines with the load. The same setter with a
  real add still gives `lwz; add; sth`, so the setter is safe for every
  caller. A `TUINT16` return type instead narrows the adds too (`lhz` +
  `add`) (ARibbonParticles::Unk15 `SetIndex(0, 0)`).
- **Alpha of a packed colour in its own `TINT` local**
  (`TINT iAlpha = f * 255.0f; c = (r << 24) | (g << 16) | (b << 8) | iAlpha;`)
  lets the loop pass hoist `(r << 24) | (g << 16)` as one invariant; with
  the cast inline it hoists `r << 24` and `b << 8` separately
  (ARibbonParticles::Unk15).
- **`v.Multiply(a, s)` vs `v = a * s`:** the inline `operator*` returns
  through a temporary that is then copied (four `lwz`/`stw` pairs); the
  original calling `Multiply` straight into the local has no copy.

## `const` parameters passed on the stack

- **Loads of stack-passed parameters scheduled late (after stores they
  cannot alias): declare the parameters `const`.** With more than eight
  float (or int) parameters, the rest arrive in the caller's frame
  (`lfs f0,0xc8(r1)`). Reload loads them right before each use, after
  register allocation, when the second scheduling pass sees `r1 + n` and
  the stores' address register (`stfs -0x8000(r9)` to the GX FIFO) as
  "may alias", so each load waits for every earlier store. A top-level
  `const` on the parameter makes its stack slot read-only memory
  (`RTX_UNCHANGING_P`), and GCC 2.95's `true_dependence` lets such a read
  pass any ordinary store, so the scheduler loads it early (the original
  loads the first one before the first FIFO store). Top-level `const`
  doesn't change the mangled name, so the header may keep plain `TFLOAT`
  (ASpriteShader `RenderTriangle`, 14 differing to 0; the SDK's GX helpers
  take `const f32` the same way).

## Findings from the particle marker units (Unk7F1DFF10, Unk7F1DF694, Unk7F1D8D04)

- **A local struct cleared again by running its constructor in place.**
  When the original's second clearing loop starts from a register that has
  held the array's address since the first (inlined) construction
  (`mr r22,r9` after the first loop, `mr r9,r22` before the second), the
  source re-ran the constructor: `new (&oHits) THits;`. Clearing the
  fields by hand forms the address again from the struct's own address
  pseudo (`addi r9,r27,4`). For a local's address the placement operator's
  null test folds away (unlike `new (&member) T`, see newlib_gui_misc.md).
- **Failure exits that go to the next step, not to the end: a plain `if`.**
  `if (p == 0) { p = Alloc(); if (p == 0) goto done; p->x = y; if (p == 0)
  goto done; }` sends both exits to `done`. The original's exits went to
  the code after the enclosing block, which `if (p == 0) { p = Alloc(); if
  (p) p->x = y; } if (p) { ... }` gives: CSE follows the jumps, so the path
  where `p` was already set skips the second test and a null result jumps
  straight past the block (the reread after `p->x = y` stays).
- **Values loaded before a flag test and stored in its arms are an inline
  setter's arguments.** `if (f & 1) v.z = fZ; else if (!(f & 4)) { v.x = fX;
  v.y = 0.0f; v.z = fZ; }` written out loads the `0.0f` inside the second
  arm and rereads the object pointer after each float store. The original's
  load before the test (and `-k` negated before it, one pointer register for
  the test and the stores) comes from an inline member taking the values as
  parameters, `p->SetAngles(fX, 0.0f, fZ)`: integration copies each argument
  into a register before the body. A local holding only the constant gives
  the same code but is a dummy local. Written `x, y, z`, the stores come out
  `z, x, y`, as in the original (AParticle::SetAngles).
- **A copy of a global that is reused across calls in the original may
  have been a `const` global** (see regs_loads_stores.md); a local copy at
  the top (`TFLOAT fMax = s_fMax;`) gives the same code in a loop but not
  across calls in straight-line code.
- **A method called on the reference an inline operator returns**
  (`T e = (--it).Value();`) uses the returned pointer as `this`: the
  object's other fields are then read through the register that holds its
  address (`lwz r9,0x4(r25)`, where `r25` also held the iterator's address
  as `End()`'s return slot). Written as two statements (`--it; e =
  it.Value();`) they are read from the frame (`lwz r9,36(r1)`), and the
  load is scheduled earlier (ATargetMarkers `fn_7F0887D8`).
- **An inline getter on the right of a compare is loaded first.** For `a <
  b`, GCC 2.95 expands calls inside an expression before the rest of it
  (`preexpand_calls`), and an inline getter counts as a call. So
  `!(m_fSeqTime < pSequence->GetDuration())` loads the duration, then
  `m_fSeqTime`, and still compares `fcmpu seq, dur`; with the plain member
  (`pSequence->m_fDuration`) `m_fSeqTime` is loaded first, and writing the
  operands the other way round (`dur > seq`) swaps the `fcmpu` too. When
  the original loads a compare's second operand first, try a getter there
  (TSkeleton `TAnimation::UpdateTime`).
- **Products worked out before a call and summed after it were separate
  statements.** In `x*x + y*y + ... - Dot(a, b) * 2.0f`, `preexpand_calls`
  makes the call first and every product after it, so the inputs are
  reloaded after the call. When the original loads the inputs once,
  multiplies them into callee-saved FPRs before the `bl` and only adds
  them after it, the products were assigned to locals in earlier
  statements (an inline `Sqr(x)` gives the same code, being a call that
  is expanded before the real one). TMath `SphereVsLine` (`fn_7F291AC4`,
  106 -> 115 instructions, matches).
- **`m_aArray[i].m_fField` in a struct that is not 1, 2, 4 or 8 bytes
  puts `this+off` in its own register** (`addi r9,r3,4` then `lfsx f0,r9,rI`): when the
  object is `BLKmode` (not 1, 2, 4 or 8 bytes), expand adds the field's
  constant offset to the base before the variable index. The original's
  `slwi; add r9,r3,r9; lfs f0,4(r9)` (index first, offset in the load)
  comes from the same `m_aKeys[i].m_fTime` when the element struct is
  byte-aligned (`struct Key { ... } __attribute__((packed));`, file data):
  expand_expr only pre-adds the offset when the reference's known
  alignment equals the field mode's (`(alignment * 8) ==
  GET_MODE_ALIGNMENT (mode1)` in its ARRAY_REF/COMPONENT_REF offset code),
  otherwise it builds `(plus this index)` and keeps the offset for the
  load. A last-key index `m_aKeys[n - 1]` then also keeps its own `subi`
  (no `-8` folded into the offset). Pointer forms (`(m_aKeys + i)->f`, an
  inline `GetKey(i)`) give the `add` operands swapped (index first).
  TSkeleton `GetKeyPair` (24% -> 95%).
- **A parameter whose address is taken is stored at entry and reread
  after every call** (`stw r4,0x10(r1)` straight from the argument
  register, the first uses through an `mr r9,r4` copy, later uses `lwz
  rN,0x10(r1)` after each call). That is the parameter itself passed to a
  `const T &` (`m_vec.PushBack(a_pEntity)`). A local copy of it pushed
  instead (`T *p = a_p; ... PushBack(p)`) stores the argument register
  with no copy and is one instruction short; if the copy needs a cast, the
  parameter's type is probably the cast's (AJellyFishHarvester
  `HoldCharacter`: `ANTCharEntity *`, not `ANTWorldEntity *`).
- **`addi r9,rThis,off`, one use, then `mr r27,r9` for later uses** of
  the same base: an inline member reached through the base conversion
  (`GetAnimatable()->...`). The inline's `this` is its own pseudo, and the
  later conversion (`GetFacing()` on the base) is found equal by CSE and
  copied from it. A cast (`static_cast<Base *>(this)->m_p`) or a
  base-pointer local computes the base once, straight into the saved
  register (AJellyFishHarvester `ReleaseLast`). The same holds for a
  global's address: `lis; addi r27,r9,VEC_NEGY@l` once, then `mr r4,r27`
  and later `mr r5,r27`, is the address passed through an inline's
  reference parameter (`TVector4::DotProduct3(v, TVector4::VEC_NEGY)`);
  passed straight to calls, only the `lis` is shared and each call gets
  its own `addi` (Unk7F1ED53C `Start`). A stack local's address
  works the same way: `addi r21,r1,0x8` once in the prologue and
  `mr r4,r21` at each of six calls is the local passed through
  `DotProduct3`; passed straight to the member call, each call gets
  `addi r4,r1,8` (Unk7F06A114 `fn_7F06B7FC`).

- **An argument register the original never sets before a call (or uses
  as a scratch register just before it) is a parameter the callee doesn't
  have.** An uninitialised local passed in its place doesn't reproduce it:
  the local is live from the function's entry and keeps the register
  busy. AWorldPropAnimated slot 81 was declared with a fourth `void *`
  that its own code never reads; APropTramp's override and
  APropPickupable `Unk88` copy a matrix with `r7` as the source pointer
  and then call it with `r3`-`r6` only. Declared with three parameters,
  both callers matched (the mangled names lose the `Pv`). Check the
  callee's own code for reads of the register before dropping it.

## When an inline's by-value argument is read (AInputMapManager)

- **An inline's argument is read at the call, before the body:** for
  `void Add(TINT a) { if (Size() < Capacity()) v.PushBack(a); }` called as
  `Add(it->m_iCommand)`, the load of `it->m_iCommand` (and, since `PushBack`
  takes `const TINT &`, its store to a stack slot) comes before the `Size`
  call. A `const TINT a` parameter (readonly) moves the stack slot to where
  the original has it but still stores at entry. An original that loads the
  field after the calls and copies it to a stack slot just before `PushBack`
  passed an rvalue there; an enum, unsigned or long field bound to
  `const TINT &` does not make that copy (GCC binds it directly).
- **An addressable by-value parameter of an inline gets its stack slot late:**
  `FindLast(Doodad a)` reading `a` through a `const Mapping &` gives `a` a
  4-byte slot after all the caller's later temporaries (0x38 in a frame whose
  loop temporaries are at 0x18-0x33), reloaded on each pass of the search
  loop; a `Mapping` local in the inline gets a slot in the inline's frame
  (early, then reused by the next local). A by-reference key comparator
  (`Compare(const Doodad &, const Doodad &)`) is simplified away and keeps
  the key in a register.

## A call result passed on from the caller's own temporary: the callee returns by value

- **`mr r4,rTemp` after a call, where `rTemp` is the address the caller
  passed in r3 (not `mr r4,r3`): the callee returns the class by value.**
  With `TVector4 &F(const TVector4 &)` returning `*this`,
  `TVector4().F(v) * 0.5f` hands the returned r3 to the next call
  (`mr r4,r3`). With `static TVector4 F(const TVector4 &)` the result sits
  in the caller's own temporary (passed as the hidden return pointer), and
  the caller passes that address on (`mr r4,r26`). The callee compiles the
  same either way (r3 in, stores through it, `mr r3,r30` at the end; build
  the result with `return TVector4(x, y, z, w);`), and GCC 2.95 mangles a
  static member like a non-const member, so the name gives nothing away.
  Callers written `v.F(x);` become `TVector4 v = TVector4::F(x);` with the
  same code (TVector4::GetPerpendicular, AZombieBase::IsSummonSpaceFree).
- **An inline's reference argument from another inline (`v.AsVector3()`)
  stays an address register; `&local` passed directly becomes frame
  offsets.** When the original adds or copies a local vector with y and z
  read through an address register and x as `off(r1)` (CSE's offset-0
  rule), the argument was the result of an inline returning a reference:
  `vSize.Add(vExtents.AsVector3())` and `oBox.m_vCentre =
  vMiddle.AsVector3()` read `4(r20)`/`8(r20)`, where `vSize.Add(vExtents)`
  reads `0x1c(r1)`/`0x20(r1)` (integration substitutes a parameter whose
  argument is a frame address by that address). The same function had
  `TVector4 vDelta = a - b` where the original builds the result in
  place (`vDelta.Substract(a, b)`: no temporary copied word by word) and
  called the out-of-line `Size()` instead of reading the count
  (Unk7F064A8C `fn_7F066200`, 482 to 351 differing).
- **A base-class method called through the derived pointer has no null
  test; a `static_cast` to that base first has one.**
  `p->IsA(&X::ms_oClass)` or `p->GetClass()` (TObject at +0x18 in
  ANTWorldEntity) adjusts `this` with a plain `addi r3,p,0x18`;
  `static_cast<TObject *>(p)->IsA(...)` tests `p` for null first
  (`cmpwi crN,p,0; beq` around the `addi`, the test often kept in a CR
  field for the next cast). An original that also re-reads the element
  for every test (`lwz; lwzx` before each call) wrote `a[i]->` each time
  instead of a local (ADoodleLure::LureNearby, 86.8% to 100% with a
  constructor clearing the candidate list's count).
- **A `clrlwi rX,rP,16` of a parameter kept apart from its
  one use means a 32-bit parameter cut into a 16-bit local.** ProDG
  trusts a `TUINT16`/`TINT16` parameter to come extended, so
  `m_uFlags = a_uFlags | 1` with a 16-bit parameter is one `ori`; with a
  32-bit parameter and a cast inside the expression
  (`(TUINT16)a_uFlags | 1`) combine also folds the zero-extension into
  the `ori`. Only `TUINT32 a_uiFlags` plus `TUINT16 eFlags = a_uiFlags;
  ... = eFlags | 1` (or an inline helper with a `TUINT16` parameter)
  gives the original's separate `clrlwi` (hoisted by the loop pass) and a
  late `ori` (TSkeletonInstance::AddAnimationFull, as de Blob's
  `TUINT32 a_uiFlags`).

## Two null-checked iterator accesses before either load

- **Both element pointers computed (two `index < 0 ? 0 : &elem` branches)
  before the first field is loaded:** the source took references to both
  members first (`T *&rpA = it->m_pA; T *&rpB = it->m_pB;`) and read them
  after (`pA = rpA; pB = rpB;`). `pA = it->m_pA; pB = it->m_pB;` loads the
  first field right after its own branch join, and GCC 2.95 never moves a
  load down past the second test's blocks (TGUIWindow::
  NotifyDescendantRemoval, 71 differing to 0).
- **The pushed item's address in a register (`addi r30,r1,0x20` used by
  the inlined search, `mr r17,r30` for the final copy) where yours reads
  the item at frame offsets:** the argument came from a reference variable
  (`const T &rcItem = T(...); v.Push(rcItem);`). A named local or a
  temporary passed directly is a constant frame address to the inliner,
  which substitutes it into every use (TGUIWindow::DeserialiseFocusMap).

## A copy and a field store done through a reference parameter

- **A 4-word struct copy followed by `stfs` of one word, where the
  original loads the float constant before the copy's first store (and
  keeps the copied word's slot as the store's base register):** the copy
  and the store were done inside an inline taking the destination by
  reference (`static inline void CopyAxis(TVector4 &d, const TVector4 &a)
  { d = a; d.w = 1.0f; }`). Written in the caller (`v = a; v.w = 1.0f;`,
  or through `AsArray()[3]`) the constant loads after the first store.
  Matched ACameraController's four camera pans and GetForward (Astra) and
  ASoundManager::OnUpdate's listener axes (17 -> 0); the same idea built
  A2GUIRenderer::SetTransform's matrix (`MakeGUITransformMatrix(TMatrix44 &,
  const T2GUITransform &)`). It is not general: at other `v = a; v.w = 1`
  sites it changed nothing or made them worse.
- **The same with four floats and no copy:** SweptSphereVsBox stores a plane's
  normal with w 1.0f twelve times. Written as
  `a_pOut->Set(n.x, n.y, n.z, 1.0f)` the `1.0f` loads after z; the
  original loads it after x, before y and z (38 instructions off). Through
  `static inline void SetNormal(TVector4 &out, const TVector4 &n)
  { out.Set(n.x, n.y, n.z, 1.0f); }` it matches. A helper taking a pointer,
  the plane, or a `TVector3` (`d = n`, `d.Set(n)`) stays at 244 or worse.
- **An inline's parameters are set after all its arguments are expanded:**
  `integrate.c` expands every argument first (address math, inner inline
  calls), then sets the inline's parameter registers (`process_reg_param`)
  in parameter order (seen with reference and pointer parameters the inline
  never assigns; `integrate.c` copies an assigned one at once). So in
  `CopyAxis(v, rMatrix.AsBasisVector4(2))` the copy of `&v` comes after the
  row's address, whatever the parameter order or type. This decides the
  order of the values the loop pass hoists (it moves them in insn order).
  AWeatherManager `SpawnNearCamera` hoists `&vForward` before the camera matrix's
  row addresses: the helper took the camera, not the row
  (`GetCameraAxis(pCamera, vForward, FORWARD)` reads
  `pCamera->GetMatrix().AsBasisVector4(axis)` in its body), so the
  arguments need no code and `&vForward` is copied before the row math
  (3 -> 0). A helper whose arguments need code puts its parameter copies
  after that code.
  The same order shows when a subexpression moves into a local: TMath
  `fn_7F290F14` copies `&vecSegment` for `vecSegment[iAxis1]`
  (`TVector4::operator[]`; the vector sits at frame offset 0, so its
  address is a bare register and the `this` copy stays) after both
  `iAxis*4` shifts. `fDelta1 = vecPoint[iAxis1] - a_rcStart[iAxis1]` and
  `fDelta2` as locals before `fDist` compute both shifts first (5 -> 0;
  with the copy first it gave its source register to the shift, a
  register swap plus a misplaced `mr`).

## A loop writing vertices: `for`, a colour setter, one count helper

What finally matched the particle batch writers (APagedParticles::Unk15,
369 instructions; AMilkParticles::Unk14, 478), each found from one clue:

- **One element's address isn't strength-reduced (`slwi r8,counter,2` in
  the loop) while its +1/+2/+3 neighbours are:** the stores go through an
  inline setter (`pBatch->SetColour(iVertex, rColour)`). As
  `m_pColours[iVertex] = rColour` all four are reduced (314 -> 4 differing).
- **A `ble` or `beq` twice in a row where the original has one:** an outer
  `if (iSize > 0)` around `for (j = 0; j < iSize; j++)`, whose own first
  test is the same.
- **`slwi` kept in a stack slot, then `clrlwi 16` before the subtraction
  and `rlwinm ...,16,29` at the later use:** the product is computed twice
  by a helper returning `TUINT16` (`GetQuadVertices(TINT n) { return n * 4;
  }`), not once into a local.
- **A cleared array's address in an earlier stack slot than the other
  hoisted addresses:** the constructor's loop is `for (TUINT i = 0; i < 8;
  i++) apStreams[i] = TNULL;`. A walking pointer, or a signed counter,
  gives the address a later slot.
- **Two hoisted values with swapped stack slots:** GCSE numbers its new
  registers in hash order, and the hash uses the register numbers in the
  expression, so moving one declaration (here `TINT iSize;` to the top of
  the function) decides it.
- **`fmr f1` before the address arguments of a call:** the float is an
  earlier parameter than the pointers. The label in `symbols.txt` proves
  nothing about parameter order when we named it.

## A compare nothing uses (`cmpwi rX,1` and no branch after it)

- **The branches were emptied after flow analysis:** jump2 deletes a jump to
  the next instruction but never its compare. Two sources give it. (1) Both
  sides only set a variable that is dead there but read somewhere, such as
  the compared variable itself (`n = a[i]; if (n == 1) n = 0; else n++;` and
  `n` never used again); a variable with no reads at all is deleted earlier,
  with the compare. (2) Both sides end in the same instructions and jump2
  merges them completely.
- **Two identical calls on both sides merge only when something follows the
  call in each side** (a stored result, an assignment, a `return` with
  shared code). A block that ends in a call gets a `(use (const_int 0))`
  from flow, which the other side (ending in a jump) lacks.

## A float copied before a branch and used only on one side (`fmr f29,f31`)

- **`fmr fY,fX` next to the load, the test and one side using `fX`, the
  other side (often past a call) using `fY`:** the value is a local passed
  by reference to an inline that copies it (`GetFloatBetween(const TFLOAT
  &lo, const TFLOAT &hi) { TFLOAT fLower = lo; ... }`). Three things are
  needed, and a written copy (`fY = fX;`) always folds:
  1. by reference: the local is memory for the first cse pass, so its load
     and its uses stay separate registers;
  2. gcse's copy propagation runs twice and goes one step back each time;
     the inline's own copy uses up one step, so the other side stops at the
     local instead of the loaded register;
  3. the register the test uses must be used later than the local (cse.c
     swaps the load and the copy otherwise): on the other side of the
     branch (AParticleEmitter::Unk3's `1.0f / fMin`), or because the
     function reuses the variable for later ranges (the sprite and mesh
     emitters' `fMin`/`fMax`, one pair for speed, size, life time, angle
     and spin). With a variable of its own there is no copy.

## Interface mistakes that only move registers (Astra, 2026-12-22)

Each of these compiles to the same calls and nearly the same code, so the
only symptom is a register swap or two instructions in the other order.
Check them before treating a swap as an allocation tie.

- **A result passed straight on:** `GetPickupKind(s); x = PickRandomPickup();` where
  the second function takes the first one's result: the value is already in
  `r3`. Written nested, sched1 has one more insn (an `r3` to `r3` copy,
  deleted later), which lengthens every lifetime across it (APropBreakable
  Unk92: r26/r27). `tools/argflow.py` lists every call in the unfinished
  functions that takes the previous call's result.
- **A "constructor" that is a function returning a small object by value:**
  both get a result address in `r3`. The constructor call also sets `r3` on
  return, which changes sched1's order of the argument moves (`r4, r5, r3`
  against `r3` first). `a_pHits->GetIterator(j)`, not `Iterator(a_pHits, j)`
  (Unk7F064A8C 0x7F0650D0).
- **A float among the integer parameters:** its place doesn't change any
  register, only the order the argument moves are issued in.
  `SetText(font, width, text, margin, ...)` (AGUIMenu 0x7F20F5DC). Every
  other order of every such callee of the unfinished functions was tried on
  2026-12-22 (about 700 variants compiled): no further match.
- **Calls repeated in the branches instead of a `goto` or shared tail:** jump2
  merges them after allocation, but the copies count as references before it
  (`refs * log2(refs) / live length`, truncated, decides global.c's order):
  AEnemy 0x7F0C00D4 lost its `goto hit` and both register swaps.
- **An early `return x;` instead of `if (!c) { body } return x;`:** the label
  it leaves stops jump2's backward search for an equal register
  (`find_equiv_reg`), so a register copy after it survives (Unk7F0B6614
  0x7F0BA764's `fmr f1,f30`).
- **Two `return *this;` paths:** jump1 hoists the null path's `r3 = this`
  above the test, so a tested pointer that is then the call's argument gets
  `r0` and a `mr r3,r0` (TString8::MakeLower: 11 to 1 off; the branch target
  is still wrong).
- **The first expression that takes a member's address** decides whether the
  register holding it is known to be a pointer (the `pointer` flag in
  `rtlinspect.py --pass lreg --regs`); without it, later loads wait for
  every earlier stack store. A reference before the first use
  (`AEntityComponentList &rComponents = m_oComponents;`, then both `GetBehaviour()`
  calls through it: AWalker 0x7F0F4E30, AJellyFishHarvester 0x7F0E6BAC), or
  the reverse, an inline taking `this` before `ANTCharEntity *pChar = this;`
  (APopper's constructor). `mutate.py`'s `member` tries the first.
- **A dead `mr r9,r11` beside an int to float conversion** is the
  `floatsidf2_loadaddr` pattern's scratch register (rs6000.md), not source
  (ABINKMoviePlayer::SetVolume).
- `tools/mutate.py` tries the three before those as `early`/`wrap` and
  `spread`/`gather`.

- **An index that is always 0, computed by an inline, stays in the RTL:**
  `m_Values[WordIndex(iBit)] & BitMask(iBit)`, where `WordIndex` returns
  `N <= 32 ? 0 : iBit / 32`, gives `li rZ,0` hoisted out of the loop with
  `lwzx`, a zero kept in a saved register across a call, and the word loaded
  again at each test. A local `TINT iIndex = 0;` or a literal 0 folds away.
  Both the word and the mask must come from inlines (one of them alone
  doesn't do it). TBitField's one-word `SetBit`/`IsBitSet` are written so: it
  matched ACalamitousBehaviour (2 functions), ACalamitous `OnAnimationEnd` and
  LexerT `skipWhiteSpace` (607 to 4 differing) at once (2026-12-23, found by
  Astra).
- **Calls through a second inline can lose it:** wrapping such an accessor in
  another inline member defined before it is used (`IsAttackUsed() { return
  m_oBits.IsBitSet(i); }`) changed a matching function of the same file. Call
  the field's accessor directly.

## Findings of 2026-12-24 (the last near misses)

- **A variable whose address is taken (a `const T &` parameter of an inline, or a
  member of a small object) isn't a plain variable until late.** It still ends up
  in a register, but each use first copies it, and the copies stay until the
  second CSE pass. What that changes: the loop pass doesn't see a counter
  (`mulli rN,i,12` on every pass instead of a stepped offset), the loop has more
  instructions when constants are moved out of it, and shared registers are
  numbered differently. ATerrainInterface's name loop and APropInteractable's
  debris loop both match only with the counter in an object
  (`include/toshi/TLoopIndex.h`, a guess). To test for it, read a variable
  through `template <class T> inline T Val(const T &a) { return a; }` at one
  use: if that alone matches, look for the real by-reference call.
- **A holder class whose constructor stores 0 or TNULL, then set at once, is an
  unread starting value in disguise.** It matches the functions a plain
  `T x = 0;` matches (AAnimatableObject's destructor, ASmokeParticles slot 14) and
  falls under the same rule: not written without the owner's decision.
- Vectors built only for one call are often its arguments directly
  (`GetSingleton()->Cast(vFrom, vFrom + vDir * f, ...)`): named locals take
  their stack slots in another order.
- **A callee declared with a return value nobody uses** makes its result copy a
  user of r3, which changes the order of the argument moves before the call.
  If a caller's `mr r3` is in the wrong place, check whether the callee is
  really `void` (Create).
- A `TINT` passed through an inline that returns `TUINT16` and used as an `int`
  gives `mr` where a cast gives `clrlwi` (`MeshSize`, `SegmentSize`).
- A `const TVector4 &rcPos = m_vPos;` before the reads tells alias analysis
  where the pointer comes from, so stores to locals no longer force the member
  to be read again.
