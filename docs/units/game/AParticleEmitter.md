# Unit notes: `game/AParticleEmitter.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L980-L996 -->
- `game/AParticleAffector.cpp` (was `game/Unk7F22D138.cpp`) is linked: the
  abstract base of the particle affectors (Alpha, Attractor, Colour, Drag,
  Gravity, Scale). Findings:
  - The property types are TClass pointers in `.sdata`, in OpenBarnyard's
    order (INT `lbl_80195FC8`, then UINT32, FLOAT, BOOL, TPSTRING8,
    STRING16, STRING16A, LOCALEID, PROPS `lbl_80195FE8`). The plain-value
    getters follow OpenBarnyard's order too (BOOL first: its
    PPropertyValue getter stores a word, as TBOOL is an int here).
  - `GetOptionalProperty` (`fn_7F285B58`) and `GetRequiredProperty`
    (`fn_7F285BA8`) both look a property up by name and type;
    by the getters' order the first is the optional one. The affector's
    "Test" block uses the second.
  - The constructor's three stores (0x8, 0xC, 0x4) match with an
    initialiser list; in the body, only two of the six orders do.
  - The affectors and tests get the emitter type that reads them
    (`AParticleEmitterType`, game/AParticleEmitter.cpp's fn_7F231638 passes
    itself), so the third argument of the tests' Create is typed so too.

## game/AParticleEmitter.cpp: the emitter type's loader and the state object (2026-12-05)

<!-- archive: L15322-L15326 -->
- `AParticleEmitterType::Unk7F231638` (`fn_7F231638`, 818 instructions) is written and has no differing instructions (fncmp `UNVERIFIED` only because `lbl_80195EF0`, the 1/30 s minimum particle life in another unit's `.sdata`, has no name yet). It reads the emitter type's properties: the names come from the pooled-string table in `game/Unk7F045B60.cpp` ("ClassName", "MaterialName", "Model", "EmitRate", "ParticleLifeTime" ...).
  - The float pairs and sextets it fills are arrays (`m_afEmitRate[2]` at 0x1C, `m_afLifeTime[2]` 0x24, `m_afInitSpeed[2]` 0x2C, `m_afInitAngle[6]` 0x34, `m_afInitAngularSpeed[6]` 0x4C, `m_afSize[2]` 0x64): each is filled by the same `for (i < array->Size()) m_af[i] = GetValue(i)->GetFloat()` loop (strength-reduced to a pointer and an offset register). A single "EmitRate" value is `m_afEmitRate[0] = m_afEmitRate[1] = fRate;` (two separate statements give the stores in the wrong order).
  - "ParticleInitColour" scales each 0-255 value by its own `extern const TFLOAT` (all 1.0f, `lbl_801984AC`-`B8`, defined at the end of the file so they load from `.sdata2`), written `TINT(lbl_X * TFLOAT(i))` (constant first gives `fmuls fN, fK, fV`), then `TMath::Clip(i, 0, 255)` each.
  - "MaterialName" and "Model" pass `*(const TString8 *)strName` (TPString8's `operator const TString8 *`, the `beq` form), "ClassName" uses `GetString()` (the `bne` form). The model lookup `TUnk7F05EF50::Unk7F05F088` now takes `const TString8 &` and returns the real `TUnk7F05ABDC *` (renamed `...RC8TString8`); `m_pUnkE0` is that record's `TManagedModel *` and `m_pUnkE4` the instance of its model's skeleton. The old `TUnk7F021D50Model` stand-in is gone (`TUnk7F021D50::m_pUnk20` is a `TUnk7F05ABDC *`).
  - The emit strategy's slot 4 gets the type as a second argument (`mr r5, r31`); the five strategies' `Unk4` symbols were renamed to `...PC11PPropertiesP20AParticleEmitterType`.

<!-- archive: L15327-L15327 -->
- `TUnk7F2346A0` (the emitter's state object): the constructor's empty `bdnz` loop (3) and `cmpwi/subi/bne` loop (2) are the array constructions of `TVector4 m_avUnk20[3]` and `TVector4 m_avUnk50[2]`; the descending `-1.0f` loop is `for (i = 0; i < 2; i++) m_afUnk70[i] = -1.0f;` in the body (pointer-compare form in the constructor, counter form in `Reset`). The other fields are mem-initialisers. Both verify (`__12TUnk7F2346A0`, `Reset__12TUnk7F2346A0`).

<!-- archive: L15328-L15328 -->
- `fn_7F232300` (`AParticleEmitterType::Unk7F232300(TUINT32)`) tints the two initial colours and calls each affector's slot 5 with the colour unless flag 0x20 ("DisableAmbientEffect") is set; it is called by `TUnk7F220354::V2(TUINT32)` (its caller passes `r4` through, so V2 takes the colour; both V2 symbols renamed to `...Ul`: `TUINT32` is `unsigned long`). 208 vs 209 instructions: a `static inline` tint helper gives the original's frame (0x78) but the original tests the flag with `andi. r9` and builds the iterators' zeros with `li r0, 0`, where ours reuses the `andi.` result register as the zero (and a `TBOOL` local gives `rlwinm`+`cmpwi`).

<!-- archive: L15329-L15329 -->
- Named from the loader's calls: `PushBack__t8T2Vector2ZP17AParticleAffectori10RCP17AParticleAffector` (0x7F23432C), `PushBack__t7T2DList1Z12TUnk7F234350P12TUnk7F234350` (0x7F234350), `Size__Ct7T2DList1Z12TUnk7F234350` (0x7F23437C).

<!-- archive: L15330-L15330 -->
- Also written: `Unk5__16AParticleEmitter` (the destructor's free-every-particle loop) and `Unk7F233BD8__16AParticleEmitterP25AParticleSystemCreateData` (restart: the same loop, the state fields reset, the system's direction as velocity, `m_iUnkA0 = 0` compiled as `mfctr` after the `-1.0f` loop) verify. `Unk3__16AParticleEmitter` (the emit interval from "EmitRate": `1.0f / GetFloatMinMax(min, max)`, or `1.0f / min`) is 73 vs 74: the original loads `min` into f13 and copies it to f30 (`fmr`), where ours loads both ends straight into f31/f30 (and `RandRaw`'s count lands in r11, not r0); no source form tried gives the copy.

<!-- archive: L15331-L15331 -->
- `Unk6__16AParticleEmitterf` (the update, 537 instructions) is written: the emission part matches (`TBOOL bJustEnded = TFALSE; if (!(fAge < fEnd)) bJustEnded = fOldAge <= fEnd;` gives the `mfcr` form; the dead test is an `if/else` assignment for the same reason; emission loop `for (i = 0; i < n; i++) Unk7(acc - TFLOAT(i + 1) * rate)`). The particle loop is off by register allocation: `pParticle->SetPosition(vPosition)` (by-value parameter) is what gives the original's 0xE0 frame and saved registers (r19-r31), but adds the parameter copy (541 vs 537). `TUnk7F2346A0::m_vUnkB0` (0xB0) is the particles' mean position.

<!-- archive: L15332-L15332 -->
- Not written yet: `fn_7F2333C4` (slot 9, the batched quad render, 471 instructions) and its helpers `fn_7F233B20` (a stripped sphere cull: builds a sphere from the mean position and a radius, calls `GetCurrentContext`, returns 1) and `fn_7F23439C` (T2DList<TUnk7F234350>'s out-of-line `Iterator(const T2DList *)`).

<!-- archive: L15333-L15334 -->
- Later: slot 9 (`fn_7F2333C4`, `AParticleEmitter::Unk9`) is written, 72.8% (478 vs 471 instructions). It finds the bounding sphere of the live particles (largest squared distance from the mean position plus the largest size squared; `fn_7F312088` is the square root; the system's position is added when the type's flag 0x10 is set), stores `Unk7F233B20`'s answer in the emitter data's 0x10, then fills quad batches like `TUnk7F2204E4::Unk14`: the particle's colour on four vertices, the UV rectangle from the type's UV entry `m_iUnk60` (or 0,0 1x1), the corners from slot 10 and the rotation through `Unk7F221C08`/`fn_7F221E00`. `fn_7F23439C` is `T2DList<TUnk7F234350>::Begin()` (the out-of-line by-value copy; its callers have the `crclr`), renamed. `TUnk7F234350`'s four floats are a `TVector2` corner and a width and height: the corner copies as two words, the size as two floats. Left: the original's corners are at 0x50-0x8F, above two 16-byte slots it never touches (ours reuse the first loop's slots, 64 bytes lower), and its first loop reloads the -1.0f constant each pass. `fn_7F233B20` (now `Unk7F233B20__16AParticleEmitterPC8TVector4f`) verifies: `TSphere oSphere(a_pCentre->AsVector3(), a_fRadius); TRenderInterface::ms_pSingleton->GetCurrentContext(); return 1;` (the stores go through the inline constructor's `this`). `TSphere` (TRenderContext.h) is now OpenBarnyard's shape, a `TVector3 m_Origin` and the radius, with an empty and an (origin, radius) constructor; its users (TUnk7F28DF4C, Unk7F2A40E0, Unk7F1ABBCC) read `m_Origin` instead of casting, and compile the same.
- Slot 9 (`fn_7F2333C4`) is now 95.2% (471 vs 471 instructions; only registers, stack offsets and a few scheduled instructions differ). What fixed the shape:
  - No `pList` local: the list is `m_oParticleList` everywhere (the original computes `End()` from `this`, 0xC, and keeps `this + 0x10` in a register only because GCSE made one).
  - The inner loop test `i < iQuads && it != m_oParticleList.End()`: the iterator test's exit jump is over 30 RTL insns from the loop top, so `expand_end_loop` moves only `i < iQuads` to the bottom (see `docs/prodg/loops_branches_sched.md`). With `pList->End()` the condition was 29 insns and both tests moved.
  - `AParticle *pParticle = it;` in the first loop too (after `MagnitudeSq` the original reads the size through the saved pointer, not the iterator in memory).
  - The batch size `Unk7F2220B4(1)` read into a local before `Unk7F21E884(g_pUnk7F221854View, ...)`: with the call inside the argument list the view pointer is loaded before the call into a saved register (left-to-right argument evaluation, an expensive MEM argument copied to a pseudo).
  - The sphere-test call written in both branches of the flag-0x10 test (the original duplicates its argument setup), the system's position copied to a local `TVector4 vOrigin` first, `GetUnk40().z` for the rotation, a `TUnk7F234350 *pUV` for the UV entry, and `TVector3::Set` for the four corner positions.
  - Left: the frame (FRAMEGAP comment at the corners), the UV copy's second word through the hoisted `&oUV.m_vUV` (without TVector2's copy constructor it goes through r1 as in the original, but 38 units need that constructor), and `lfs f1; fmr f30,f1; fmr f31,f1` for the two 0.0f starts (ours loads straight into f30).

## game/AParticleEmitter (.rodata counted)

<!-- archive: L21185-L21191 -->
- `.rodata` 0x800A7078-0x800A7258. `TRenderName.h` and `TTextureFactory.h`
  after `<new>` (the original has `""` before the "[ERROR]" message, then
  the two HAL names); functions in the original order (destructor and Unk5
  before Unk3); stand-ins for an unread 1.0f before `Unk7F233E44` and an
  unread -1.0f, 0.0f after it. With those the vtables land 8-aligned at
  +0x120 as in the original.

