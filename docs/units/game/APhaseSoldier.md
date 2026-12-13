# Unit notes: `game/APhaseSoldier.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9399-L9399 -->
- `game/APhaseSoldier.cpp` (was `game/Unk7F0EB888.cpp`) has its real source but stays NonMatching: 18 of 33 functions verify (class registration and create functions, destructor, Unk7F0EBE84, Unk7F084810, Unk7F0EC3C0/EC400, Unk7F079730/0797A4, Unk7F0BF248, Unk7F0803B8/08470C, Unk145/0804C4, the callback and the static initialiser).

<!-- archive: L9400-L9400 -->
- The class is an AEnemy with locator-bone ids at 0x400/0x404, state at 0x408, an APhaseSoldierSummon at 0x410, four summon targets at 0x604 and 16 pooled strings built by the static initialiser. It finds AAIPathFinder/AGndMotorComponent with `FindComponent<T>()`, sets locator colours, spawns shockwave projectiles from animation breakpoints and drives APhaseSoldierBehaviour/APhaseSoldierSchedule.

## APhaseSoldier hit handler; ground-motor slots in AAbilityPod and ASyndicateGrunt

<!-- archive: L16192-L16192 -->
- `APhaseSoldier::Unk7F084650` verifies as a `switch`: cases 6 and 7 (enter state 3 and tell the `AAISchedule` slot 12 `Unk7F1C1548(4)`) return; case 0x68 passes the hit on and falls through. The base handler then runs when the soldier is in state 3 or the hitter is a character whose slot 85 (`Unk7F0803B8`, vtable 0x2A8) is non-null; the old code called slot 52. The class test is the inline `TObject::IsA`.

<!-- archive: L16193-L16193 -->
- `TUnk7F074AB4`'s six extra virtuals are real (AJimmy's original calls its slot 48), but callers that meant `AMotorComponent`'s own slots must use them: `AAbilityPod::Unk7F11FD24` calls `Unk41(bool)` (0x148), and `ASyndicateGrunt` calls `Unk26()` (0xD0) and `Unk37(int)` (0x128) where it had used the stand-in's slots 47 and 48.

<!-- archive: L16194-L16195 -->
- `AAbilityPod::Unk7F11FD24` case 2 transforms (0, -2, 0, 1) into the matrix's own translation row (`TransformVector(oMatrix.GetTranslation(), oMatrix, v)`) and passes that row on; 3 instructions off, only the store order of the local vector (no constructor or `Set` form changes it).

## game/APhaseSoldier — Unk7F084690 (verified)

<!-- archive: L18059-L18062 -->
- Death explosion: the original reads `TUnk80195DB8::ms_pSingleton` into a local before
  the `Unk7F0847A8` virtual call (early `lwz r26`, `stmw r26`). Colour is
  `(0.607843, 0.607843, 1, 1)`, the int flag argument is `1`, the two effect
  strings live in an inner block, and the base call is the qualified `AEnemy::Unk7F084690()`.

<!-- archive: L18063-L18071 -->
- Constructor (0 differ; UNVERIFIED only because `s_strPhaseSoldier` is still the
  unnamed `lbl_80128ED8`): `ANTCharEntity *pChar = this` for the fields
  (`m_fUnk158/15C`, `m_pAnimD0`, `Unk7F1D947C(pChar, ...)`), but `Unk7F07A5C4` and
  `Unk7F082B04` are called on `this` (through `pChar` they become virtual calls).
  The colour and both locator names are temporaries (they share one stack slot).
  The flag write clears bits 1 and 2 (`Set(1, TFALSE); Set(2, TFALSE)`, one
  `rlwinm 0,31,28`), not bit 3. `m_iUnk180 = pChar->m_iUnk17C = ...` (one load,
  two stores). The last statement registers `Unk7F0ECF1C` with the model through
  `fn_7F05D948`, so `Unk7F0ECF1C` is a static callback taking the soldier as `void *`.

<!-- archive: L18072-L18073 -->
- `Unk7F07C2F0`: the default case calls `ANTCharEntity::Unk7F07C2F0` (fn_7F07C2F0),
  skipping AEnemy's. `Unk7F0BCCC0`: `Unk7F0EC950(0)` runs only when `a_iUnk != 0`.

<!-- archive: L18074-L18079 -->
- `Unk7F084708` (verified): `if (m_oSummon.Unk84()) { if (m_oSummon.Unk83()) { if
  (Unk7F084624() == 0x44) {...} else { Unk7F0EC3C0(); return; } }
  m_oSummon.Unk7F083C50(); }`. The summon point is the average of the two locator
  bones' translation rows (`m_f41..43`, via `Add(GetTranslation())`). `vPos /= 2.0f`
  (inline `operator/=`) matches where a direct `vPos.Divide(2.0f)` keeps `&vPos`
  in a saved register (one instruction longer).

<!-- archive: L18080-L18085 -->
- `Unk7F0EC950` (0 differ, unverified only for the `s_str` labels): case 1 (idle
  variation, `GetFloatRange(0, 10) < 3`) falls into case 0, which sets
  `m_iUnk164 = 3` and calls slots 109 and 142 with `1`; case 3 sets `m_iUnk164 = 1`
  and passes `0`. The flag word is `m_pUnk20->m_iUnk38` (the collision object), as in
  AGhostPirate. Slots 109/142 are called on `this` (through `pChar` the vtable load
  moves to `pChar` and `this`/`a_iState` swap registers).

<!-- archive: L18086-L18088 -->
- `Unk7F0EC274` (closer, 41 differ): the zeroed component is `y`, and the matrix is a
  temporary passed straight to `Unk7F293890`. Left: `this` sits in r27 instead of r26
  and one more saved register (r24) is used.

<!-- archive: L18089-L18095 -->
- `Unk7F080534` (202 vs 203, register numbering only): the breakpoint is the second
  argument (`a_pUnk`) and the test is `IsExactly`. The two projectiles fire only on
  the `"PunchImpact"` frame (then the name chain still runs); their direction is the
  bone matrix's first row (`oDir.Set(oMatrix.AsBasisVector3(BASISVECTOR_RIGHT))`, w 1).
  Left: the original computes `pChar` in r9 and copies it to r26 (`mr r26,r9`) where
  ours puts it straight in r28.

## APhaseSoldier near misses (closer)

<!-- archive: L19294-L19297 -->
- `Unk7F0EC274`: `GetTranslation() + vDir` gives the original's load order;
  8 instructions left: the copy of the sum into the argument temporary
  takes `r0/r11` for x/y where the original takes `r30/r29` (a local
  `vPos`, a nested call and `pChar->GetTranslation()` don't change it).

<!-- archive: L19298-L19302 -->
- `Unk7F080534`: the first bone lookup is `GetModelRef(this)` (the file-static
  helper), with `pChar` after it. 15 left: in the first `oDir.Set(row 0)`
  the original loads x (from `8(r1)`) after y and z; the second block
  already matches. A `TVector3` reference, explicit components or a
  constructor don't help.

## game/APhaseSoldier, game/Unk7F135708 (.rodata counted)

<!-- archive: L20952-L20954 -->
- APhaseSoldier: original order (one-piece splitunit, which gave the range),
  `TTextureFactory.h` after `TRenderName.h`, the target table is an external
  const before the functions (lbl_8006906C), trailing -1.0f stand-in.

