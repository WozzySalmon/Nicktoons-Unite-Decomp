# Unit notes: `toshi/TInputDeviceController.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L519-L549 -->
- `toshi/Unk7F2A7E70.cpp` (0x7F2A7E70-0x7F2A7F80), `toshi/TInputDevice.cpp`
  and `toshi/TInputDeviceController.cpp` (to 0x7F2A92EC) were
  `game/Unk7F2A7E70.cpp` and `game/Unk7F2A872C.cpp`. The first is an
  unknown class with no TClass (ATerrainSection's member at 0xC), linked;
  its `.rodata` and `.bss` come only from removed functions. The input
  classes are OpenBarnyard's (`include/toshi/TInputInterface.h`,
  `TInputDeviceController.h`); the emitters are OpenJPOG's
  `TEmitter<Owner, Data>` (`include/toshi/TEvent.h`), which the mangled
  names show. Not linked yet: TInputDevice's StartRepeat and StopRepeat, and
  the controller's ProcessVirtualButtons. Found there:
  - `TArray` (`include/toshi/TArray.h`): the constructor stores the count,
    then the grow size, then the capacity; `Resize` tests the zero size
    first; `Clear` compares a variable zero (`if (iZero >
    m_iNumAllocElements)`), and the zero `Resize` takes is stored to the
    stack because `Min` takes it by reference.
  - StartRepeat/StopRepeat's iterator loop: the original builds `Begin()`'s
    iterator in one stack slot (0x10) in both branches of the empty test
    (zeroed, then set), copies it into the loop variable (0x8), and builds
    `End()` in a zeroed local (0x18) copied into 0x10 for the compare (the
    loop optimiser moves that out of the loop). The forms tried (`Begin()`
    as `?:`, as two returns, through `End()` and a helper, an iterator
    built from the array, `!=` by value) give other slots.
  - A loop counts down (`subic.`; GCC reverses it) only when its counter
    has at most one other use: ProcessVirtualButtons is the original's
    but for the order of two setup instructions with the doodad as its own
    variable (incremented at the end of the body); with the doodad as
    `VIRTBTN_STICK_LEFT_UP + i` the loop counts up.
  - ProcessRepeats matched with the not-down branch first, the float tests
    written `!(x > 0.0f)`; UpdateVirtualButtons with every float test
    negated (`!(afX[i] >= -0.75f)`) and the d-pad pair copied as two words
    (a float copy gives `lfs`/`stfs`).

## Collision units split (swarm co)

<!-- archive: L12756-L12761 -->
- Near-matching units round (TViewport, TFile, TString, TInputGCDeviceController, TInputDeviceController, TModel, AFriendEntity, AParticleEffectTrigger, AFxTorch, APatrick, ANamedAnimationSet, APropLever): none could be linked; all still NonMatching with the differences their earlier notes describe. The `_GLOBAL_.I/D` TClass initialisers show UNVERIFIED only because their target (`__static_initialization_and_destruction_0`) is local; they match once linked. New variants tried this round, all without effect:
  - TViewport `fn_7F2B1F6C` (2 instructions: the original loads `-1.0f` into `f1` before `mr r3,r31` for the first `SetWidth`): inline helper, direct array read, a float local used for one or both calls.
  - TInputGCDeviceController `Initialise` (3 stores out of order): the original's store order written directly as source (29 differ, GCC reschedules), plus 300 random swaps of the 18 stores (best stays 3).
  - TString `TThreadManager::FindThread` (`fn_7F2A1634`): the original peels the first end test and duplicates the end test in the loop (35 instructions). `for`, `while`, `do/while` inside an `if`, `for(;;)` with a break, a `TThread *` iterator, `TDList<TThread>::Iterator` (36 instructions but different shape), a hoisted end pointer and a combined while condition all give 27-30 instructions with a jump into the loop test.
  - ANamedAnimationSet `fn_7F023C48` (4 differing stack offsets: the original keeps the null animation pointer at 0x64 and the map iterator copy at 0x60, ours the other way): swapping the two declarations, scoping `pNull` or `it` into their blocks.

## Near-miss pass (one or two functions a few instructions off), not matched

<!-- archive: L20606-L20609 -->
- `toshi/TInputDeviceController.cpp` `ProcessVirtualButtons` (2 off: the
  event temporary's address is set up before the doodad start value):
  declaration order, `VIRTBTN_STICK_LEFT_UP + i`, `TINT` doodad, and the
  increment in the `for` header don't change it.

