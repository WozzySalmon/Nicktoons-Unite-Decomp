# Unit notes: `game/AModelInstance.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L2629-L2632 -->
- `fn_7F05CFAC` is called as `TUnk7F059F60::Unk7F05CFAC` with an
  `__asm__("fn_7F05CFAC")` label. The placeholder class is named after
  `fn_7F059F60`, which stores the pointer, so `Unk7F05CFAC` is not the
  class's constructor.

<!-- archive: L2633-L2636 -->
- Slot 66 takes a `const TVector4 &` (a colour), and slot 12 a `const
  TMatrix44 &`: `fn_7F1FB274` builds a matrix on the stack (translation
  row, then `Unk7F2933F8` and `Unk7F293218`) and passes it. Both are in main
  now; `TUnk7F083F24` was that matrix and is gone.

<!-- archive: L2637-L2638 -->
- Main's `ANTWorldEntityStaticMesh.h` gains its 0xD0 member, the
  `TUnk7F059C10` object this unit reads.

## game/Unk7F055728.cpp, round five

<!-- archive: L12339-L12339 -->
- `AModelInstance`: the constructor is `(TUnk7F022F6C *, TUnk7F2A7624 *, TINT)` (it stores a hook in the transform object's second transform: callback `fn_7F05B9B0` and a pointer to its own vector at 0x20). The callback `fn_7F05B9B0` verifies. Also written: destructor, `fn_7F05BBAC`/`BBC0`/`BBD0` (verified, with `BBD0`), `fn_7F05C010` (show/hide with events 2 and 3), `fn_7F05C5A0`, `fn_7F05C5B8`, `fn_7F05D948`, `fn_7F05D988`, `fn_7F05D9BC`, `fn_7F05BBDC` (matrix times a constant, saved in the static `lbl_8010DA40`). The destructor's `m_iRefCount = -1` should come from a `TRefCounted` base after the emitter's destructor; the draft sets it in the body.

<!-- archive: L12340-L12341 -->
- Not written: the rest of `AModelInstance` (`fn_7F05BD54` onward except the above), `fn_7F05B72C`..`fn_7F05B940` as explicit functions (they come from the vector template), and `fn_7F05DA2C` (sets the static matrices `lbl_8010DA80`..`lbl_8010DB30` to constants).

## game/Unk7F055728.cpp, round six

<!-- archive: L12344-L12344 -->
- `AModelInstance` and `TRefCounted`: the constructor's first store is the count 0 and the destructor's last store is -1 after the emitter member is destroyed, which is what a `TRefCounted` base does (its constructor sets 0, its destructor -1). `AModelInstance` very probably derives from it; the header keeps its own `m_iRefCount` (and an `IncRefCount` that returns the old value, unlike `TRefCounted`'s), so the draft writes -1 in the body. Not changed, because `TRef<AModelInstance>` users depend on the current functions.

<!-- archive: L12345-L12345 -->
- `fn_7F05DA2C` is the unit's `__static_initialization_and_destruction_0` (`fn_7F05DB90` is its `_GLOBAL_.I` caller, `DA2C(1, 0xFFFF)`): it fills `lbl_8010DA80`/`DA90`/`DAA0` (vectors) and `DAB0`/`DAF0`/`DB30` (matrices). It verifies (89 instructions) with the six objects defined at file scope with their constructors (`TVector4 lbl_8010DA80(0.0f, -1.0f, 0.0f, 1.0f);` ... in address order); the pair is renamed `__static_initialization_and_destruction_0` / `_GLOBAL_.I.__12TUnk7F055728` (scope:local). A namespace-scope variable's symbol is its plain name, so no `__asm__` label is needed (GCC 2.95 rejects one before a constructor argument list anyway). `fn_7F05BF24` is called with an output vector (r4) by `fn_7F05BF78`, while three other units call it without one (stale r4): the draft is a free function with the same label.

<!-- archive: L12346-L12346 -->
- Verified: `fn_7F05BD54`, `BEC0`, `BF24`, `BFBC`, `BF78`, `C16C`, `C1C0`, `D584`, `D82C`, `D870`, `D900`. Drafts: `BDBC`, `C0D0`, `C214`, `C25C`, `D520`.

<!-- archive: L12347-L12348 -->
- Not written (they walk the model's mesh and material tables and call the material class checks): `fn_7F05C334`, `C418`, `C5C4`, `C628`, `C68C`, `C808`, `C990`, `CA5C`, `CB24`, `CBEC`, `CD80`, `CEC8`, `CFAC`, `D0AC`, `D180`, `D254`, `D258`, `D294`, `D2F0`, `D374`, `D414`, `D5AC`, `D8B4`, `D948` (done), `D988` (done), `D9BC` (done).

## game/Unk7F055728.cpp, round seven (the last AModelInstance functions)

<!-- archive: L12351-L12351 -->
- The model behind an `AModelInstance` is `((TUnk7F2A40E0 *)m_pUnk04)->m_pModelInstance->m_pModel` (`toshi/TModel.h`'s `TModel`, whose `m_LODs[i]` are 0x20 bytes: `iNumMeshes` at 0x10, `ppMeshes` at 0x14); a mesh's material is `TMesh::m_pMaterial`. The original's `*arg0->unk4->unk4` is that chain. FX meshes (`AFXMesh`) keep three materials at 0x14. All the material walkers use `GetClass()->IsA(&XMaterial::ms_oClass)` and the per-class `SetBlendMode` (skin 5/1/0, world 4/2/0, NT world 3/1/0, FX 4/1/0 in `fn_7F05CBEC`/`C808`/`C68C`).

<!-- archive: L12352-L12352 -->
- Verified: `fn_7F05C990`, `D0AC`, `D258`, `D374`, `D8B4`. Close drafts: `C5C4`, `C628`, `C68C`, `C808`, `CA5C`, `CB24` (8 instructions differ), `CBEC`, `CD80`, `CEC8`, `CFAC`, `D180` (1 differs), `D294`, `D2F0`, `C334`, `C418`, `D5AC`. `fn_7F05D414` (opacity setter) calls `D374` where the original has the loop inline, and the header's member has no argument (its callers leave f1 alone), so the draft is a free function with the label.

<!-- archive: L12353-L12354 -->
- `D294` scales a LOD's bounding radius once per mesh (the original's loop multiplies the radius count times: kept).

## game/Unk7F055728.cpp, round eight (vector instances, destructors, AModelInstance base)

<!-- archive: L12357-L12357 -->
- The model cache's `T2DynamicVector<TRef<AModelInstance> >` instances are named (`Clear`, `PushBack(const T&)`, `Back`, `PopBack`, `_._`, vtable `0x8004F388`, which is 0x18 bytes: the rest up to `0x8004F3A0` is the next unit's `.rodata`, now `lbl_8004F3A0`). They verify after two template changes: `PushBack(const T&)` copy-constructs the new element with placement `new` (the TRef copy compares the pointer; every other verified `PushBack` instance still matches) and `PopBack` destroys the removed element (a no-op for plain types).

<!-- archive: L12358-L12358 -->
- `AModelInstance` derives from `TRefCounted`: the constructor's first store (0) and the destructor's last store (-1, after the emitter member) are its constructor and destructor. With it the destructor (`_._14AModelInstance`) verifies. The constructor (now named `__14AModelInstanceP12TUnk7F022F6CP12TUnk7F2A7624i`) verifies with an initialiser list (`m_pUnk04`, the emitter, the flags, `m_pUnk18`, the six vectors built with the 4-float `TVector4` constructor) and the hook's callback stored before its vector pointer. The vtables are `_vt.14AModelInstance` and `_vt.12TUnk7F05ABDC`.

<!-- archive: L12364-L12364 -->
- `AModelInstance::m_pUnk18` (0x18) is the model cache (`TUnk7F05ABDC *`), not a `TUnk7F022F6C *`: `Unk7F05B10C` passes `this` to the constructor, `Unk7F05BBD0` returns its name at 0x8, and the twelve units that read "`m_iUnk44`" through it read the cache's collision set (`m_pCollision`, now typed, so their casts are gone; no function's match changed). The constructor's mangled name changed with it (`__14AModelInstanceP12TUnk7F05ABDCP12TUnk7F2A7624i`).

<!-- archive: L12365-L12365 -->
- `fn_7F05DA1C` is `AModelInstance::Unk7F05DA1C` (sets the cache's 0x48 field to 1), a plain member defined after `Unk7F05D9BC`; `fn_7F05D948` calls it when the callback is not null and stores the callback before its argument. Both verify.

<!-- archive: L12366-L12366 -->
- The FX material loops `fn_7F05CA5C`/`fn_7F05CB24` verify with `AFXMesh *pMesh` and `AFXMaterialHAL *pMaterial = (AFXMaterialHAL *)pMesh->m_apMaterials[i]; if (pMaterial) ...`: the original counts the three materials down (`li r30,3 ... subic.`), which a `TMaterial **` array pointer does not give (it compares against an end pointer).

<!-- archive: L12367-L12367 -->
- The material walkers test classes with `TObject`'s inline `pMaterial->IsA(&X::ms_oClass)`, not `GetClass()->IsA(...)`: with the inline, the class addresses' `lis` halves are hoisted out of the mesh loop into saved registers, as in the original. That verified `fn_7F05C5C4`, `C628`, `C68C`, `CD80`. `fn_7F05C808` and `fn_7F05CBEC` are a plain chain `if (IsA(Skin)) SetBlendMode(a); else if (IsA(World)) ...(b); else if (IsA(NTWorld)) ...(c); else if (IsA(FX)) ...(d);` (the compiler merges the equal calls) and verify. `fn_7F05CEC8` passes `(a_iUnk1, 1)` to the mesh's material (`m_apMaterials[a_iUnk2]`, null-tested); verified. `fn_7F05CFAC` is the same with floats and differs only in parameter copy order: the original copies f1, r4, f2, r5, which a `(TFLOAT, TINT, TFLOAT, TINT)` declaration would give, but 40 callers use the current order, so it is left.

<!-- archive: L12368-L12368 -->
- `fn_7F05C010` (show/hide) is one instruction off: the test `(m_uiUnk14 & 1) == 0` gives the original's `andi.; bne`, but the final clear is `rlwinm 0,24,30` (an unsigned byte `& 0xFE`) while the signed `TINT8` field gives `clrrwi`. Other units need the field signed (`&= ~8` as `rlwinm 0,29,27`), so the original may use bitfields here; left.

<!-- archive: L12369-L12369 -->
- Render manager: `fn_7F056984` (project a point) verifies with the clip test `if (z < near || !(z <= far)) return TFALSE; return TTRUE;`, and `fn_7F0570F4` (screen ray) with the ray written x, y, then `z = 1.0f`. `fn_7F05708C` takes the camera matrix and its translation pointer into locals before the quaternion call; the original also keeps `&oRot` in a saved register, which the draft does not (23 lines differ, all registers). `fn_7F0567A8` (the movie player check) differs only in which of r0/r9 holds the singleton.

<!-- archive: L12371-L12371 -->
- `fn_7F05C214` and `fn_7F05C25C` read the skeleton instance inline through `((TUnk7F2A40E0 *)m_pUnk04)->m_pModelInstance->m_pSkeletonInstance` (three loads), not through a call to `Unk7F05BBC0`; `C214` verifies, `C25C` still has the matrix copy's source and destination registers swapped. `fn_7F05D294` (scale every LOD's radius) is a plain `for (iMesh...) pLOD->m_aBoundingSphere[3] *= a_fScale;` (GCC keeps the radius in a register over the loop); verified. `fn_7F05D520` (wrap the angle into [0, 2 pi]) needs guards written `if (!(lbl_801984D0 >= m_fUnk30)) do ... while (lbl_801984D0 < m_fUnk30);` for the original's `cror un,eq,gt` tests; the second loop's registers still differ (the original copies the zero constant to f11 and the sum through f0).

<!-- archive: L12372-L12372 -->
- `fn_7F05D2F0` (set the LOD spheres) copies the centre as a `TVector3` (word loads and stores: `*(TVector3 *)pLOD->m_aBoundingSphere = a_rVec.AsVector3();`, the field being a float array here) and grows the radius under `if (!(r >= a_rVec.w))`; verified. `fn_7F05C0D0` (flag 2 and events 0/1, like `fn_7F05C010`): `((m_uiUnk14 >> 1) & 1) == 0` gives the first test's `extrwi; cmpwi` and lets GCC store the known 0 as the event; the second test (`extrwi.` with the known 1 stored) and the final `andi. 0xfd` (an unsigned byte; the field is signed here) still differ. `fn_7F05BDBC` and `fn_7F05C25C` copy a matrix before `TMatrix44::Multiply` with the copy loop's source and destination registers swapped against the original; the copy forms tried (`=`, copy constructor, temporary) all give the same code.

<!-- archive: L12373-L12374 -->
- Sky meshes `fn_7F05949C`/`fn_7F059A40` verify once the per-row index count is a local (`TINT iPerRow = (m_iUnk08 - 1) * 2;`): written inside the larger expression, GCC folds it to `n * 2 - 2` or reassociates the multiply. The model manager item's constructor (`fn_7F059AFC`) takes `(const TCHAR *a_szName, const TMatrix44 &)` (the entity manager passes both) and looks the model up with a `TString8(a_szName)` temporary; verified. `fn_7F05A23C` (find or load a model by name) is 2 lines off: the two entry-pointer inductions are set up in the other order.

## game/AProjectileCrockerPowerDrain.cpp (was Unk7F16E12C, NonMatching: 18 of 19 match)

<!-- archive: L13466-L13469 -->
- fn_7F05BF24 (the model's world translation into r4) is declared here as a
  free function: AModelInstance.h has it with no argument for
  AProjectileAirBlastVortex, and two members can't share the label.

## Model release: test the reference first

<!-- archive: L15810-L15817 -->
- The original releases a model held in a `TRef<AModelInstance>` as
  `if (ref) { AModelInstance *p = ref.Get(); ref = TNULL; mgr->Unk7F05F410(p); }`.
  Drafts wrote it without the test, or with the test on `Get()`'s result;
  both give different code. With the test first, these destructors match:
  AProjectileWaterCannon, APropPortal, ASyndicateGruntW,
  AProjectileGhostWail, APropPrismMain, AWeaponFreezeRay,
  APickupInvulnerability, and AProjectileGhostRageVortex (which also reads
  the manager inside its loop instead of once before it).

## Parameter order from the saved argument copies (scan of the NonMatching units)

<!-- archive: L16625-L16625 -->
- `fn_7F05CFAC` (Unk7F055728): ours `iiff`, original `fifi`.

## AJellyFishHarvester (2026-12-07)

<!-- archive: L18847-L18851 -->
- AModelInstance `fn_7F05C010` verified: the hide path clears bit 0 with
  `m_uiUnk14 &= ~1U` (`rlwinm 24,30`; `&= 0xFE` on the signed byte gives
  `clrrwi`). `fn_7F05C0D0` is still off: the original tests bit 1 with a
  record-form extract (`extrwi.`) and stores the extracted value as the
  event, which looks like a bitfield read.

## AProjectileFreezeRay trace helper and query callback

<!-- archive: L20181-L20187 -->
- `AModelInstance::SetUnk20` sweep (2026-12-07): writing the model's vector
  at 0x20 through the inline setter instead of `p->m_vUnk20 = v` fixed
  functions in Unk7F1DE9D0, Unk7F1DC898, Unk7F087768, Unk7F14934C,
  AWeaponRemedy, APropBomb and APropSmallBubblePlatform (only the stores
  where it helped were changed). **game/APropSmallBubblePlatform.cpp** is now
  Matching; its `.rodata` also needed the stripped -1.0f after the last
  function's constants.

## v = a * b sweep (closer only)

<!-- archive: L21699-L21705 -->
- `tools/trysub.py` rewrote `v.Multiply(a, b);` as `v = a * b;` (the
  operator builds a temporary and copies it) in 33 units and kept 21 places
  in 13 units; most of them fix the instruction count (ASkinShaderHAL::Render
  51 -> 5 short, AModelInstance fn_7F05C418 16 -> 0, AProjectileAirBlast
  Unk03 24 -> 8, AWeaponAirBlaster Unk7F18C500 22 -> 5, TUnk7F2204E4 Unk14
  25 -> 4). The `Add`/`Substract` forms (one and two arguments) kept nothing.

## game/AModelInstance.cpp: fn_7F05C418 (look-at matrix)

<!-- archive: L21746-L21754 -->
- 11 differ (was 93): the forward vector is one expression,
  `TVector4 vForward = *a_pDir - *a_pUp * fDot;` (the product's temporary
  sits at 0x18, which `vRight` takes after it; `vForward` is the first
  slot, 0x8), `vDown` is a copy of the up vector negated in place
  (`Negate3()`), and the rows are set as `TVector3` copies. Left: the
  original loads all four words of the up vector before storing any of
  them into `vDown`; ours loads w after the negation's loads (copy forms,
  reference locals and per-component negation: no change).

