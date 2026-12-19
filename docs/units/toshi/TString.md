# Unit notes: `toshi/TString.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L400-L428 -->
- `toshi/TString.cpp` (0x7F29F0EC-0x7F2A178C): 99 of 103 functions match
  (the file's top comment lists the four that don't). Found there:
  - The SDK's low-memory globals are symbols placed at fixed addresses
    (`__OSBusClock`, 0x800000F8), so the code reads them with
    `lis rX, 0x8000; lwz rY, 0xf8(rX)`; a constant address compiles to
    `lis; ori; lwz 0`. Declare them without a size
    (`extern "C" TUINT __OSBusClock[];`, so not through r13). dtk only finds
    relocations into sections: such a symbol needs an `ABS:` line in
    `symbols.txt`, an `add_relocations` entry per instruction in
    `config.yml`, and a definition in `config/GNOE78/ldscript.ld` (without
    it ngcld exits with 99 and prints nothing).
  - GCC copies a loop's exit test to the top only when the test has no
    inline call in it.
  - Still open (about 30 variants tried, none changed the output):
    MakeUpper/MakeLower load `m_pBuffer` into r0 and copy it with `mr r3, r0`
    in the branch, and `operator[]` copies `this` to r9 and loads into r0.
    None of these changed it: a local pointer, assigning strupr's result,
    other `strupr` prototypes, an in-class or `inline` conversion operator,
    inline helpers (one or two levels), `GetStringUnsafe`-style `p + i`.
    `-v all` can't be used here (other ProDG versions fail to assemble this
    unit's `.l_f*` labels); a three-function test file gives our code with
    every version. Global alloc gives a pseudo r0 (first in the
    allocation order) only when it has no r3 preference or conflicts with
    r3: the permuter matches MakeLower only with `m_pBuffer++;
    m_pBuffer--;` (a store of the loaded value after the argument copy
    keeps it live past `mr r3`, and reload deletes the store); `-fvolatile`
    gives 1 differ (two loads). Also no change: void/int `strlwr`,
    wrappers with the null test inside, `(p = m_pBuffer) != 0`. FindThread matches: a `TThread *` loop pointer
    from the typed `TDList<TThread>::Begin()`, compared with `End()` (a
    base-class `TNode *`) and stepped with `(TThread *)pThread->Next()`;
    that gives the original's copied first test.
  - An inline helper evaluates its argument once, before its body:
    TString16's "free with the allocator or TFree" is written out at each
    use (`TSTRING16_FREE`), because the original loads the pointer in
    each branch.

<!-- archive: L429-L458 -->
- The next four units (0x7F2A692C-0x7F2A7C78) are five files:
  `toshi/TShader.cpp` (one file, one `"bad_alloc"`, with TShader, TMaterial
  and TMesh; all but `TShaderList::RemoveShader` match), `toshi/TTextureFactory.cpp`
  (all but `Dump` match), `toshi/TTextureResource.cpp` (OpenBarnyard's
  TTexture; linked), `toshi/TTransformObject.cpp` (split from the start of
  the old `game/Unk7F2A73BC.cpp`; all but `GetLocalMatrixImp` and `Push`
  match) and `toshi/TVertexFactoryResourceInterface.cpp` (linked). Found
  there:
  - A class whose virtual functions are all inline (TMesh, and TMaterial's
    PreRender/PostRender) gets them after the static initialiser of the file
    that defines its `GetClass` (the first virtual function, out of line):
    no `#pragma interface` is needed. They come class by class in the
    file's class order, each in its declaration order (TMesh's destructor
    last, as OpenBarnyard declares it).
  - The `""` of TRenderName.h's SetName can hide in the 4 zero bytes after
    `"bad_alloc"`: the texture files' `"[ERROR]..."` is at +0x10, not +0xC.
  - `TNodeList::Iterator` has `~Iterator() {}`, as TQList's (it gave Dump's
    stack layout; TKernelInterface still matches).
  - TVertexStreamFormat's constructor (in a member array) stored both
    fields from one zero register, in field order, only with a local
    `uiZero`; every pair of assignments gave two registers or the other
    order.
  - `TTransformObject::GetTranslation` matched as `?:` (`mode == 2 ? matrix
    : translation`); the `if` form gave the branch the other way round.
  - The renderer's matrix stack's PushNull (`fn_7F2A79F4`, `m_iTop++`) is a
    template copy at the end of TTransformObject's code; it is written as a
    plain member of a made-up `TMatrixStack` (`include/toshi/TTransformObject.h`).
  - RemoveShader's loop starts with a jump to its test and leaves through
    `beqlr`; OpenBarnyard's `bFound` form gives that loop but keeps the
    `bFound` test, and every form without it copies the test to the top.

## Collision units split (swarm co)

<!-- archive: L12756-L12761 -->
- Near-matching units round (TViewport, TFile, TString, TInputGCDeviceController, TInputDeviceController, TModel, AFriendEntity, AParticleEffectTrigger, AFxTorch, APatrick, ANamedAnimationSet, APropLever): none could be linked; all still NonMatching with the differences their earlier notes describe. The `_GLOBAL_.I/D` TClass initialisers show UNVERIFIED only because their target (`__static_initialization_and_destruction_0`) is local; they match once linked. New variants tried this round, all without effect:
  - TViewport `fn_7F2B1F6C` (2 instructions: the original loads `-1.0f` into `f1` before `mr r3,r31` for the first `SetWidth`): inline helper, direct array read, a float local used for one or both calls.
  - TInputGCDeviceController `Initialise` (3 stores out of order): the original's store order written directly as source (29 differ, GCC reschedules), plus 300 random swaps of the 18 stores (best stays 3).
  - ANamedAnimationSet `fn_7F023C48` (4 differing stack offsets: the original keeps the null animation pointer at 0x64 and the map iterator copy at 0x60, ours the other way): swapping the two declarations, scoping `pNull` or `it` into their blocks.

