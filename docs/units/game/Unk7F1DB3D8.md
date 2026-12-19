# Unit notes: `game/Unk7F1DB3D8.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F1D9410.cpp (0x7F1D9410-0x7F1DFF10, NonMatching, first round)

<!-- archive: L12383-L12383 -->
- The unit is several original files: the effect list manager (singleton `lbl_80195D40`, `TUnk7F1D9410`, fn_7F1D9410-fn_7F1D9644), the phase glow and ring manager (singleton `lbl_80195D48`, `TUnk7F1D9754`, to fn_7F1DA... ), the glow (`TUnk7F1D9EBC`, 0x124) and ring (`TUnk7F1DA5E4`, 0xA8) effects, then the laser beam/glow-green/aiming effects (`TUnk7F1DB3D8`, `TUnk7F1DC898`, `TUnk7F1DDAA8` ... still original code).

## game/Unk7F1D9410.cpp, round three (every function written)

<!-- archive: L12403-L12403 -->
- All the functions that were not started now have source. Verified (0 differing words; some say UNVERIFIED only because a callee such as `fn_7F1DB148` or `fn_7F1DF6DC` has no mangled name in `symbols.txt` yet): the glow-green destructor `fn_7F1DB770` (the effect's inline destructors have to be in the header: `virtual ~TUnk7F1DAB10() {}`, `virtual ~TUnk7F1DB0E0() {}`), `fn_7F1DC84C`, `fn_7F1DBDFC` (the update state machine), the Aim destructor `fn_7F1DDD34` and the third effect's destructor `fn_7F1DEC58`, `fn_7F1DEE74`, `fn_7F1DF754`, `fn_7F1DFE7C` (the 50-degree static).

<!-- archive: L12404-L12404 -->
- The glow-green object `TUnk7F1DB3D8` (0x90 bytes, own header) is two `TRef` models, two `TUnk7F1F6E64`, the owner (an `ANTWorldEntity *` at 0x30), a target vector at 0x40, a `TUnk7F1DB0E0` effect at 0x50 and the end-marker model at 0x8C. Its constructor puts `m_pOwner(TNULL)` and the effect in the initialiser list and the four scalar fields (`m_iUnk7C(0)`, `m_fUnk80(-1.0f)`, `m_iUnk84(0)`, `m_fUnk88(a_f3)`) after them; written in the body they come out in a different store order. The model is freed explicitly in the destructor (`Unk7F05F410`) before the members' own destructors run.

<!-- archive: L12405-L12405 -->
- `TUnk7F1DB0E0::Init(pos, dir)` is not a virtual: its vtable (`lbl_8009AFB8`) keeps the base's `Init` (`fn_7F1DAD54`), and `fn_7F1DBDFC` calls `fn_7F1DB148` with two arguments. Declare it as a plain two-argument function; it hides the base's three-argument one.

<!-- archive: L12407-L12407 -->
- Differing (register naming and operand scheduling only unless noted): `fn_7F1DB3D8` (f1/f2 swapped saves), `fn_7F1DC20C`, `fn_7F1DC66C` (an extra address register for the scale vector), `fn_7F1DC960`, `fn_7F1DCDE4`, `fn_7F1DEEFC`, `fn_7F1DEA7C`/`fn_7F1DDB58` (3 words), `fn_7F1DF154` (11), `fn_7F1DF410`, `fn_7F1DD554`, `fn_7F1DE668`. Not matching structurally: `fn_7F1DBA54` (236 vs 234 instructions; the target vector is a scoped temporary, then `TVector4 vDirection = m_vUnk40 - a_rStart` is a fresh variable, which saves the extra copy slot), `fn_7F1DD090`/`fn_7F1DE254`/`fn_7F1DDF50` (the `a + b * f` hit position: the original builds `b * f` in a temporary and copies three words, then adds), `fn_7F1DF8B0` (ground follow, 309 vs 308).

<!-- archive: L12408-L12408 -->
- `fn_7F1DC20C` takes its `TVector4` by value (the caller copies it to the stack and passes the address). The three ray casts reuse one hit array that is cleared once. The hit's TObject at 0x34 is converted to the entity by subtracting 0x18 with no null test; the walker comes from the owner the same way (`- 0x10`). The loop that finds the first hit with a character class is written with a local `TClass *pClass = &ANTCharEntity::ms_oClass;` in each block (otherwise the `lis/addi` of the class comes after the virtual call).

<!-- archive: L12410-L12411 -->
- Shared-header changes: `TUnk7F1DB3D8.h` (real members; the constructor's third argument is now a `const TPString8 &`, `AWalker.cpp` passes `lbl_80197040` as a `TPString8` and calls `pStates->Unk7F1DC84C()`), `TUnk7F1D9410.h` (inline destructors, `Init` of `TUnk7F1DB0E0`, new members).

## game/Unk7F1D9410.cpp split into twelve units (2026-12-05)

<!-- archive: L15316-L15316 -->
- The old unit 0x7F1D9410-0x7F1DFF10 held twelve original files: its `.rodata` (0x8009AAF0-0x8009B4A8) has a `"bad_alloc"` at the start of each, and every class's vtable sits at the end of its own block. The classes are named after their constructors, so each class starts a unit: Unk7F1D9410 (0x8009AAF0), a code-less unit Unk8009AB30 (only header strings), Unk7F1D9754 (0x8009ABE8), Unk7F1D9EBC, Unk7F1DA5E4, Unk7F1DAB10, Unk7F1DB0E0, Unk7F1DB2C4, Unk7F1DB3D8, Unk7F1DC898 (TUnk7F1DC898Beam), Unk7F1DDAA8 (TUnk7F1DDAA8Aim), Unk7F1DE9D0 and Unk7F1DF694 (with the static initialiser and the `.ctors` entry). Each file got the old preamble and its class's functions in address order (tool: `/dev/shm`-only script; the order came from symbols.txt). Labels that crossed the new `.rodata` boundaries were shrunk to the vtable or float they hold (`lbl_8009AB18`, `lbl_8009AC78`, `lbl_8009AD90`, `lbl_8009AE5C`, `lbl_8009AF08`, `lbl_8009AFB8`, `lbl_8009B060`, `lbl_8009B16C`, `lbl_8009B25C`, `lbl_8009B31C`, `lbl_8009B3D4`).

## AProjectileFreezeRay trace helper and query callback

<!-- archive: L20192-L20195 -->
- `game/Unk7F1DB3D8.cpp`: fn_7F1DC66C matches with `SetUnk20` for the
  models' scale (commit ad443af92's message names it wrongly as
  "fn_7F1DC570"). AShield, TUnk7F129738 and AWalkerShockwave got closer
  with the same setter but still differ.

<!-- archive: L20196-L20204 -->
- Probe for inline setters: an inline `ProbeCopy4(TVector4 &, const TVector4 &)`
  in place of `p->m_vX = v;` (scratch worktree only) shows where the
  original copied through an inline with a reference parameter: the copy
  then reads a named local from the frame. AProjectileFreezeRay::Unk03 drops
  from 23 to 2 differing instructions when the particle position at line 80
  is written that way (by value, `AParticle::SetPosition`, gives 82); the
  2 left are the matrix slot address `&m_aoUnk70[m_iUnk470]` (`add` before
  `addi 0x70` in the original).

## game/Unk7F1DB3D8, Unk7F1DC898, Unk7F1DDAA8, Unk7F1DE9D0 (.rodata counted)

<!-- archive: L21074-L21076 -->
- Each: `toshi/TRenderName.h` and `toshi/TTextureFactory.h` after `<new>`,
  and a trailing -1.0f stand-in (Unk7F1DE9D0: 0.0f then -1.0f, a
  `x > 0 ? x : -1` stand-in).

<!-- archive: L21077-L21080 -->
- The two stretch weights are a file-level `static const` table (in
  `.sdata2`): as a function-local static, ProDG also left an unused copy of
  its initialiser in `.rodata`, which the original doesn't have.

## operator*= / operator/= sweep (+2520)

<!-- archive: L21690-L21696 -->
- `tools/trysub.py` rewrote `v.Multiply(f);` as `v *= f;` and `v.Divide(f);`
  as `v /= f;` in the 59 units with differing functions; 9 places kept.
  Matched: Unk7F0B6614 fn_7F0B856C (+1620), TUnk7F053E80::Unk7F054054
  (+900). Closer: TMath fn_7F290F14 (267 -> 19), AAIMoveProbe fn_7F1BC054
  (102 -> 45), AProjectileGhostFist Unk03, Unk7F0B6614 fn_7F0B7290,
  AFleabotBoss, Unk7F1DB3D8 fn_7F1DC20C, TUnk7F1DC898Beam::Unk7F1DD090.


## Current state

- `fn_7F1DC20C` matches (`vLeft += vSide;` and `vRight += vSide;`, the inline
  `Add`). Only `fn_7F1DBA54` differs (42): the filter is a local set before
  `oHits` (as in `fn_7F1DC20C`), but the original's frame is 16 bytes bigger.
  Its `operator-` result slot (0x20) is never reused, so the hit vector and
  the scale vector sit at 0x1438, where ours reuse 0x20.
- 0x20 is reused later in the original, so it is not kept for the whole
  function: it is busy only through the `if` body's first statement. A
  16-byte temporary that no instruction writes, made in the `if` condition,
  gives exactly this layout (docs/prodg/stack_frames_temps.md, "The same
  with a temporary that nothing writes"). Tested source: an inline wrapper
  around `Unk7F063540` with a `const TVector4 & = TVector4()` default
  argument, which gets the slots right but changes register allocation
  (152 differ). TUnk7F1DC898Beam::Unk7F1DD090 has the same layout.
