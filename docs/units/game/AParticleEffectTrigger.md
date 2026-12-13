# Unit notes: `game/AParticleEffectTrigger.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L4760-L4801 -->
- `game/AParticleEffectTrigger.cpp` (was `game/Unk7F12378C.cpp`) has its real
  source but stays NonMatching: slot 34
  (`Unk7F0828CC__22AParticleEffectTriggerP12TUnk7F069E78`) differs.
  Everything else, including slot 19, the constructor, destructor, both
  vtables (0x248 and 0x28 bytes), the static initialiser and the unit's
  `.rodata`/`.bss` ranges, verifies or matches.
  - The class is a 0xF0-byte `ANTWorldEntity`. Slot 34 reads `TriggerOnce`,
    `MinTime`, `MaxTime`, `Type`, `AABBDimensions` and `StartOn`; when a time
    range is given it picks a random time from it. Slot 11 counts 0xD4 down
    and repeats the effect, slot 19/43 start and stop it, and 0xD0 holds the
    effect handle. `fn_7F123DF8` starts it through
    `TUnk7F21D4E8::ms_pSingleton` at the entity's position (its Y reduced by
    slot 28's Y) and rotates (0,0,1) with `fn_7F084050` for the direction.
  - All eight functions of this unit are declared without `__asm__` labels and
    renamed in `symbols.txt` with their ProDG mangled names (made with
    `tools/rename.py`); the constructor, destructor and both vtables were
    renamed too.
  - Slot 19 is the shared `Unk7F082814(TBOOL a_bOn)`: the original tests its
    incoming flag (r4) directly and writes it to bit 4 of 0xB8. Declaring it
    with a different argument list appends a 74th vtable slot and breaks the
    constructor's and destructor's vtable data checks.
  - `include/game/TUnk7F069E78.h` gained the vector property getter
    `fn_7F069D88` (it returns whether `AABBDimensions` was found), and
    `ANTWorldEntity.h` gained the `fn_7F084050` declaration this unit calls.
  - The constructor needs an initializer list, as in APropSoundEmitter: with
    assignments in its body GCC emits the eight member stores in the wrong
    order and puts -1.0f in a different register. `fn_7F123DF8` needs the
    position's Y subtraction before the `fn_7F084050` call, and local pointers
    to `m_strType` and the effect singleton: those make GCC hoist their
    addresses/loads to the original instructions.
  - Slot 11's two random blocks need `TFLOAT` locals for the min and max (so
    they live in f31/f30 across `Isaac`) and `if (!(m_fUnkD4 > 0.0f))` instead
    of `<=` (which emits `cror`/`bns` rather than `bgt`).
  - Slot 34 is the other difference. The original compares 0xD8/0xDC into f0
    with -1.0f and only then loads them into f31/f30 for the random value:
    (`lfs f0,0xd8(r31)` then `fcmpu cr0,f0,f13`; 103 vs 104 instructions, 73
    differ.) ProDG instead keeps the first load in f31 across the test (CSE), so the
    body's load is missing. Value locals, const locals, references and
    pointers declared before or inside the test, inline helpers, `goto`,
    `do/while(0)`, a TBOOL temporary, a union alias at 0xD8 and a precomputed
    difference were all tried; none produces f0 in the test and f31/f30 after
    the branch. The other four compiler versions give the same result.

<!-- archive: L12015-L12015 -->
- `game/AParticleEffectTrigger.cpp` slot 34 still differs (103 vs 104 instructions). The only structural difference: the original loads `m_fMinTime` twice (`lfs f0,0xd8(r31)` for the compare, then `lfs f31,0xd8(r31)` in the block after the singleton load), while ours keeps the first load in f31 (the block's load is CSE'd away); the rest follows from that. Tried without effect: `GetFloatMinMax(m_fMinTime, m_fMaxTime)`, locals before/after the singleton pointer, `!(a == -1 && b == -1)`, swapped compare order, nested if/else, by-reference and by-value inline helpers for the test, a static inline helper that does the random pick, picking the random first, and a pointer to `m_fMinTime`. In AActorBoxGhost the same kind of double load came from moving an inline function's argument reads into its body (after a stack store), which does not apply here (no store between the compare and the block).

## Collision units split (swarm co)

<!-- archive: L12756-L12761 -->
- Near-matching units round (TViewport, TFile, TString, TInputGCDeviceController, TInputDeviceController, TModel, AFriendEntity, AParticleEffectTrigger, AFxTorch, APatrick, ANamedAnimationSet, APropLever): none could be linked; all still NonMatching with the differences their earlier notes describe. The `_GLOBAL_.I/D` TClass initialisers show UNVERIFIED only because their target (`__static_initialization_and_destruction_0`) is local; they match once linked. New variants tried this round, all without effect:
  - TViewport `fn_7F2B1F6C` (2 instructions: the original loads `-1.0f` into `f1` before `mr r3,r31` for the first `SetWidth`): inline helper, direct array read, a float local used for one or both calls.
  - TInputGCDeviceController `Initialise` (3 stores out of order): the original's store order written directly as source (29 differ, GCC reschedules), plus 300 random swaps of the 18 stores (best stays 3).
  - TString `TThreadManager::FindThread` (`fn_7F2A1634`): the original peels the first end test and duplicates the end test in the loop (35 instructions). `for`, `while`, `do/while` inside an `if`, `for(;;)` with a break, a `TThread *` iterator, `TDList<TThread>::Iterator` (36 instructions but different shape), a hoisted end pointer and a combined while condition all give 27-30 instructions with a jump into the loop test.
  - ANamedAnimationSet `fn_7F023C48` (4 differing stack offsets: the original keeps the null animation pointer at 0x64 and the map iterator copy at 0x60, ours the other way): swapping the two declarations, scoping `pNull` or `it` into their blocks.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20653-L20657 -->
- `game/AParticleEffectTrigger.cpp` `Unk7F0828CC` (103 vs 104): the
  original reloads `m_fMinTime` after loading the random singleton instead
  of reusing the `-1.0f` test's load. `GetFloatMinMax`, a `TRandom &`,
  inverted conditions and a bool local don't change it. The permuter can't
  parse the file.

