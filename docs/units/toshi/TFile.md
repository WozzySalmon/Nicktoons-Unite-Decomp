# Unit notes: `toshi/TFile.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L255-L289 -->
- `toshi/TFile.cpp` (0x7F29AEA0-0x7F29BE50), `toshi/TFileStream.cpp` (to
  0x7F29C090) and `toshi/TFileManager_GC.cpp` (to 0x7F29C358, our name)
  were the rest of `game/Unk7F29ACF0.cpp`, one `"bad_alloc"` each. They
  are OpenBarnyard's TFileManager (a `TSingleton`, the mutex a member at
  0x34), TFileSystem (vtable pointer at 0x20), TFile (4 bytes before its
  vtable pointer; the destructor is the last, pure slot), TFileStream with
  its TRB job, and the GameCube's `TFileManager::Create`/`Destroy`. 44 of
  45 functions match; TFileStream and TFileManager_GC are linked. TFile.cpp
  isn't: `TFile::SimplifyPath` differs only in that GCC's loop pass keeps
  the `"./"` address (`lis`) inside the original's loop and moves it out of
  ours. `ngccc -dL` writes the loop pass's notes to `/tmp/NAME.i.loop`:
  the second pass moves it ("savings 1 ... moved") because our loop has 70
  insns, under the limit (71 or more; each move lowers it by 3). No source
  form tried gives a loop that is bigger then and the same after. Found
  there:
  - Inline functions in a header read before `toshi/TMemory.h` call a
    local out-of-line copy of `operator delete` (`__builtin_delete`):
    include `TMemory.h` first.
  - Vtables of classes defined in one file come out in the reverse order
    of the class definitions.
  - `#pragma interface` on `TFileStream.h` gives the jobs' inline
    destructors one global copy each, in declaration order; it also emits
    the inline constructor, which the original linker removed, so that one
    is declared `TSTRIPPED` in the class and defined inline after it.
  - `TThread` has no destructor (a derived destructor stores no TThread
    vtable) and is 8-aligned (OSThread), so TFileStream's queue is at
    0x330.
  - `delete GetSingleton()->FindFileSystem("mem");` keeps the name's
    temporary until after the delete; a local and `if (p) delete p;`
    destroys it first.
  - One variable reused (SimplifyPath's index for the loop counter, the
    colon and the slash; one length for both strings) changes register
    choice and which equal value CSE keeps (`iLength + 3`).
  - `while (TTRUE) { ... if (p) Signal(); }` matched TFileStream::Main;
    OpenBarnyard's `do { } while` inside it moved `&m_Jobs` out of the loop.

<!-- archive: L12020-L12021 -->
- `toshi/TFile.cpp` `SimplifyPath` and `game/TGUIIconComponent.cpp` `Paint` (batch b5): no change; more variants tried without success (SimplifyPath: separate copy-length local, a temp for the next position, `for` form, `== 0` forms, split truncate test, `+= 3`; none changes the loop's pre-pass instruction count so the `"./"` address is still hoisted). For Paint the original has a 4-byte slot at 0x2c (between the colour at 0x28 and the clamp `TINT` at 0x30) that no tried source form reproduces.

## Collision units split (swarm co)

<!-- archive: L12756-L12761 -->
- Near-matching units round (TViewport, TFile, TString, TInputGCDeviceController, TInputDeviceController, TModel, AFriendEntity, AParticleEffectTrigger, AFxTorch, APatrick, ANamedAnimationSet, APropLever): none could be linked; all still NonMatching with the differences their earlier notes describe. The `_GLOBAL_.I/D` TClass initialisers show UNVERIFIED only because their target (`__static_initialization_and_destruction_0`) is local; they match once linked. New variants tried this round, all without effect:
  - TViewport `fn_7F2B1F6C` (2 instructions: the original loads `-1.0f` into `f1` before `mr r3,r31` for the first `SetWidth`): inline helper, direct array read, a float local used for one or both calls.
  - TInputGCDeviceController `Initialise` (3 stores out of order): the original's store order written directly as source (29 differ, GCC reschedules), plus 300 random swaps of the 18 stores (best stays 3).
  - TString `TThreadManager::FindThread` (`fn_7F2A1634`): the original peels the first end test and duplicates the end test in the loop (35 instructions). `for`, `while`, `do/while` inside an `if`, `for(;;)` with a break, a `TThread *` iterator, `TDList<TThread>::Iterator` (36 instructions but different shape), a hoisted end pointer and a combined while condition all give 27-30 instructions with a jump into the loop test.
  - ANamedAnimationSet `fn_7F023C48` (4 differing stack offsets: the original keeps the null animation pointer at 0x64 and the map iterator copy at 0x60, ours the other way): swapping the two declarations, scoping `pNull` or `it` into their blocks.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20804-L20811 -->
- `toshi/TFile.cpp`: the 4-byte zero before the vtables in `.rodata` is a
  removed function's `0.0f` (stand-in `UnkStripped` at the end of the
  file), so `.rodata` matches and only `SimplifyPath` differs (45 off, same
  count). Its one difference is that the second loop pass moves the high
  half of `"./"`'s address out of the slash loop (a saved register, r24);
  see "Loop-invariant motion" in docs/prodg_notes.md. The OpenBarnyard
  (`do ... while (TTRUE)` with the exit inside) and OpenJPOG bodies,
  repeated `Length()` calls and an inline `strncmp` wrapper don't fix it.

