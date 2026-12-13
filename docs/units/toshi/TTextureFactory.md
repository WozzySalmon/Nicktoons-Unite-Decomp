# Unit notes: `toshi/TTextureFactory.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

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

## game/Unk7F1D9410.cpp split into twelve units (2026-12-05)

<!-- archive: L15318-L15319 -->
- `game/Unk7F1DAB10.cpp` and `game/Unk7F1DB2C4.cpp` are linked (Matching). Both include `toshi/TTextureFactory.h` first (their `.rodata` starts `"bad_alloc"`, `""`, `[ERROR]`, the two HAL names). Unk7F1DAB10 ends with a stripped stand-in for the unreferenced `0.0f`, `-1.0f` after Update's constants (then 4 bytes of padding before the 8-aligned vtable). Unk7F1DB2C4 has a stripped constructor stand-in *before* Update: the unreferenced `0.5f, 8.0f, 60.0f` come first and Update's own `0.5f` is the one at 0x8009B060 (with the stand-in after Update, the bytes match but Update would load the wrong copy). `lbl_8009AF08` is `_vt.12TUnk7F1DAB10`, `lbl_8009B068` is `_vt.12TUnk7F1DB2C4`. The code-less `Unk8009AB30` also holds stripped functions' floats after its header strings, so it stays as original data.

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

<!-- archive: L16971-L16971 -->
- `game/Unk8009AB30.cpp` (no code, `.rodata` only) links from source: `toshi/TTextureFactory.h` gives `"bad_alloc"`, `""`, `[ERROR]` and the two HAL names, and three `TSTRIPPED` stand-ins write the removed functions' constants in order ({0.0, 0.6, 0.2, 8.0, 5/3}, {0.6, 0.2, 8.0, 0.0}, {1.5, -15, 2.0, 5/3, 0.45, 20/9, 255}). The compiled section is 0xB4; the last 4 bytes of the range are alignment padding the linker adds before the next unit's 8-aligned data.

<!-- archive: L16972-L16972 -->
- The empty destructors of `AActorTokenMiniGame`, `ABikiniBottomRebelEntity` and `ATriggerCounter` (each destroys a `TString8` member array) are one register off: GCC's array-destruction loop computes the array's address with `addic. r0` and copies it to r29, where the original computes it straight into r29 (`addic. r29, r30, N`). Same in every ProDG version. AShieldJimmy's original has our form for its member array (its body uses r29 first), so this is a source difference not yet found; an implicit destructor is ruled out (these sit in their declared place).

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20719-L20728 -->
- `toshi/TTextureFactory.cpp` `Dump` (40 off, same count): the first
  scheduling pass moves four instructions from the top of the inner loop's
  body (the `TString8` constructor's arguments, the index copy and the name
  pointer) up into the loop test block, as speculative interblock motion.
  The original doesn't: with `-fno-sched-interblock` or `-fno-sched-spec`
  the function matches exactly. `-fsched-verbose-3 -dS` shows our inner
  loop as one 5-block region of about 75 insns and notes (limits: 10 blocks,
  100), with the body at probability 89 (minimum 40). A post-increment
  that returns the old iterator, a temporary `TString8()`, a separate
  `Format` statement and source line breaks don't help.

<!-- archive: L20729-L20742 -->
- Interblock scheduling sweep (every unit with a 90-99% function, compiled
  with `-fno-sched-interblock`): only five near misses are caused by it,
  `TTextureFactory::Dump` above, `TUnk7F05ABDC::fn_7F05B5C0` (22 off: the
  `fmr f1,f31` for `Update` moves into the loop test; region 5 blocks,
  about 69) and the `DeleteNodes` copies of the three `TPString8` maps
  (`AInputMapManager`'s `<int, TPString8>` and `<int, Command>`,
  `ASoundManager`'s `<TPString8, int>`; 34 off each: `li r28,0` and
  `mr r3,r31` move into the loop test; region 8 blocks, about 83). The
  `DeleteNodes` copies match with eight extra inline levels around the
  reference count decrement, so the original's inlined `TPString8`
  destructor chain was bigger. Tried without effect: `m_iRefCount-- == 1`,
  `DecRefCount()`, a local copy of `m_pPtr`, explicit `~T2Pair()` and
  `~T2RedBlackTreeNode()` (+4), `it++`, a next-iterator copy, and
  `DeleteNode`/`Delete` written out.

## game/AAINavigator (.rodata counted)

<!-- archive: L21039-L21039 -->
- `toshi/TRenderName.h` and `toshi/TTextureFactory.h` after `<new>`.

<!-- archive: L21040-L21042 -->
- The header's stand-in `UnkStripped1` (0.0f, -1.0f after the static
  initialiser in every includer) is gone; a -1.0f stand-in at the end of the
  .cpp gives the original's unread constant before the vtable.

<!-- archive: L21043-L21045 -->
- The four console variables are whole 0xC objects in symbols.txt (dtk had
  split each at +4, where the code reads it).

## game/AWeaponCleftBoyWonder (.rodata counted)

<!-- archive: L21048-L21049 -->
- `toshi/TTextureFactory.h` after `TRenderName.h`, then stand-ins for the
  three ribbon effect names (as in AWeaponFoamGloves) and a trailing -1.0f.

<!-- archive: L21050-L21052 -->
- Still open: fn_7F18E808 (124 off); its function-local statics
  (`s_fSlamDot` ... in `.sbss`) keep `lbl_` names.

