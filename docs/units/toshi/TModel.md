# Unit notes: `toshi/TModel.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L459-L481 -->
- The old `game/Unk7F2A4DB4.cpp` held three files: `toshi/TModel.cpp`
  (0x7F2A4DB4-0x7F2A5C84, NonMatching: all but `LoadTRB()` match, which
  differs in the registers of the collision group's address),
  `toshi/TRenderContext.cpp` and `toshi/TResource.cpp` (both linked).
  Found there:
  - Inline virtual functions defined in the class body came out in the
    wrong order after the static initialiser (`~TNullResource`, then
    `TResource::Invalidate`); an `inline` definition at the end of the
    .cpp gave the original's order.
  - TRenderContext's accessors are inline, so they would be emitted in
    TRenderContext.cpp (see TApplication above): the header hides them
    from that file with `#ifndef TOSHI_TRENDERCONTEXT_CPP`.
  - A loop over a member array compiled to the original's signed compare
    (`cmpw`) and forward counter only as
    `do { ...; pIn++; } while ((TINT)pIn <= (TINT)&arr[N - 1]);`.
  - `new T[n]` calls `__builtin_vec_new` unless `operator new[]` is
    declared: `include/toshi/TMemory.h` has inline `new[]`/`delete[]`.
  - T2DynamicVector template copies for element types defined in the unit
    are written as ordinary members with asm names (the template names
    need the real type names). `Erase` matched only with the two indices
    copied into locals first, as in OpenBarnyard; a `TPString8` member set
    to null needs `strName(TNULL)` in the initialiser list, not a store in
    the body.

<!-- archive: L12016-L12017 -->
- `toshi/TModel.cpp` `LoadTRB()` (fn_7F2A5308) still differs (218 vs 217 instructions). Besides the register permutation in the array-new loop (original: counter r29, pointer r28, iterator r31), the original's innermost `vecS1[j]` loop recomputes `k*0x24` with a `mulli` inside the loop for the second statement (`uiUnk2`) while the first statement uses the copy kept in r30; ours hoists one copy (`mr r28,r30`) for both, hence the extra instruction. Variants of the group reference (`rGroup` used for strName only, for one of the two S1 stores, or not at all) did not change or worsened the result.

## Collision units split (swarm co)

<!-- archive: L12756-L12761 -->
- Near-matching units round (TViewport, TFile, TString, TInputGCDeviceController, TInputDeviceController, TModel, AFriendEntity, AParticleEffectTrigger, AFxTorch, APatrick, ANamedAnimationSet, APropLever): none could be linked; all still NonMatching with the differences their earlier notes describe. The `_GLOBAL_.I/D` TClass initialisers show UNVERIFIED only because their target (`__static_initialization_and_destruction_0`) is local; they match once linked. New variants tried this round, all without effect:
  - TViewport `fn_7F2B1F6C` (2 instructions: the original loads `-1.0f` into `f1` before `mr r3,r31` for the first `SetWidth`): inline helper, direct array read, a float local used for one or both calls.
  - TInputGCDeviceController `Initialise` (3 stores out of order): the original's store order written directly as source (29 differ, GCC reschedules), plus 300 random swaps of the 18 stores (best stays 3).
  - TString `TThreadManager::FindThread` (`fn_7F2A1634`): the original peels the first end test and duplicates the end test in the loop (35 instructions). `for`, `while`, `do/while` inside an `if`, `for(;;)` with a break, a `TThread *` iterator, `TDList<TThread>::Iterator` (36 instructions but different shape), a hoisted end pointer and a combined while condition all give 27-30 instructions with a jump into the loop test.
  - ANamedAnimationSet `fn_7F023C48` (4 differing stack offsets: the original keeps the null animation pointer at 0x64 and the map iterator copy at 0x60, ours the other way): swapping the two declarations, scoping `pNull` or `it` into their blocks.

