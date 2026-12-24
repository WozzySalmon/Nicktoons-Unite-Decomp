# Unit notes: `game/AParticleManager.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Functions named from their vtable slots (2026-12-05)

<!-- archive: L15297-L15297 -->
- `tools/vtcheck.py` now also compares a compiled vtable whose original still has a `lbl_` name: it finds a function of the unit that loads the table, and reads the label the original loads at the same offset. Run over every unit, it lists slots where our source has a named function and the original slot holds an unnamed `fn_`. The ones fncmp matched (0 differ) were renamed: `_._18ACollisionModelSet` (Unk7F064A8C); in Unk7F1CAEC0 AInGamePlayerScreen's ProcessCommand, Unk09, Unk10, AInGamePauseScreen's Unk05, Unk09, Unk10, AInGameMessageScreen's ProcessCommand, Unk01, Unk02, Unk08, Unk09, Unk10, and the destructors of AOptionsSave and AUpgradeMenuPanel; `_._15AIceCubeManager` (Unk7F1FD52C, now 6/6); `_._21AParticleSettingsNode` and `V2__21AParticleSettingsNode` (GetEffectKind).

## APropInteractable (game/APropInteractable.cpp): statics, debris spawner, two more matches

<!-- archive: L16778-L16788 -->
- Particle manager (`game/AParticleManager.cpp`): the update `Update`, the
  effect stepper `UpdateEffects` and the quad-corner setup `UpdateView` match.
  The update works out each effect's particle count from its distance to
  the camera and then throws it away (it passes `V2()`, the most): the
  original keeps the second `V3()` call and the `fcmpu` against 2^31 of the
  unsigned conversion, which only an assignment to a variable that is then
  overwritten reproduces (an unused local drops it all). The final splice
  of the new effects' list is OpenBarnyard's `TNodeList::InsertListTail`
  (now in `include/toshi/TNodeList.h`), with the three nodes read before
  the empty test. `TUnkFxObjC`'s slots 1-8 and 13-14 got their real
  signatures (slot 2 is not the destructor: it is called with no flag).

<!-- archive: L16796-L16808 -->
- `fn_7F21EAB0` (start-up, 102 differ) and `fn_7F21F254` (Shutdown, 30
  differ) are written. Start-up shapes: each kind is `count = N;
  pool.SetNumElements(N); TINT iPage = 32; blocks = new
  TUnkParticleBlock<T>[count]; fill; shift from (TFLOAT)iPage`. The
  32-element block struct gives the nested constructor loop for TVector4
  (a 2D `new T[n][32]` gives one flat loop). The page size must be a
  per-kind variable set once before the fill loop: the original converts
  `li r0,32` at run time (one variable assigned five times stays in r31;
  a literal is folded). Left: the original gives each kind's float its
  own stack slot. Shutdown uses TArray's `FreeData` (now also in
  `TBlockPointerArray`); left: the particle loop keeps the head it read for
  the empty test (a head-first `TNodeList::RemoveHead` makes three other
  units worse).

<!-- archive: L16809-L16811 -->
- The `.sdata` words 0x80195E04-0x80195E53 are five groups of (block
  count, blocks, page shift, page mask), all explicitly zero, one group per
  element type in the pools' order: they look like per-type statics.

<!-- archive: L16812-L16820 -->
- Particle manager `GetBatch` (the batch hand-out the particle systems
  call) matches. The node at 0x4/0x14 holds an `ASysMesh` (its destructor's
  slots 4 and 7 are `Invalidate` and `OnDestroy`); `AParticleMaterialNode::m_pObj`
  is the effect's material. Shapes: one `return TNULL` at the end with the
  main path inside `if (!HasMesh() && Count() > 0)`; the found mesh is
  handled inside the loop with its own copy of the tail (`InsertTail`,
  `Begin`, `return`), the fall-back (`RemoveTail`, OpenBarnyard's,
  now in `TNodeList.h`) after it, and both assign one `pNode` variable so
  GCC merges the two tails (two variables leave two copies).

<!-- archive: L16821-L16832 -->
- Particle manager `fn_7F21D8F0` (sizes the free mesh list to
  `g_iMaxFreeParticleMeshes`, one mesh per definition, and builds the effects' nodes)
  is written, 193 lines off, all registers: the original hoists
  CreatePools' 64 and 96 into saved registers and keeps the new node in
  two registers (an inline `Create` on the node gives the hoist but
  materialises its bool, so worse). Shapes that did match: both lists are
  filled with `InsertHead`; the material index is two calls,
  `if (i >= Count()) GetDefinitionAt(0); else GetDefinitionAt(i);` (GCC merges the
  calls; `?:` gives a conditional move); success leaves the loop body with
  `continue` (a flag adds code). The effect class's slot 0 is its virtual
  destructor (node B deletes through it), so `TUnkFxObjF` is gone and the
  library entry's objects are `TUnkFxObjC *`.

<!-- archive: L16833-L16841 -->
- Player manager (`game/Unk7F1C27E4.cpp`): the nearest-player searches
  `GetClosestPlayer` (player, ground distance), `GetClosestPlayerDistanceSq` (that distance),
  `GetClosestPlayerWithin` (full distance, two virtual tests and a maximum) and
  `GetLeastFollowedPlayer` (fewest claimed slots, the index out through a pointer)
  match. Shapes: each test is its own `if (...) continue;` (the bool
  parameters then live in saved CR fields, `mfcr`/`mtcrf`), the distance
  test is `if (fDistance >= fClosest) continue;` (`cror eq,gt; bso`), the
  start value is the shared `.sdata2` FLT_MAX `g_fMaxFloat` (a literal
  goes to `.rodata`), and `GetLeastFollowedPlayer`'s loop is `i <= 3`.

<!-- archive: L16842-L16848 -->
- Player manager: the all-player checks `AreAllDead`, `AreAllControlledDead`,
  `IsOnlyDannyPossessing` and `IsAnyInChains` match. They test the players in the
  order 2, 3, 0, 1 (`IsOnlyDannyPossessing`: 2, 0, 1, then 3). Shapes: one combined
  condition per function (`TBOOL b = TFALSE; if (a && b && ...) b = TTRUE;`
  or `if ((...) || (...)) return TFALSE;`: separate `if`s give separate
  `li r3,0` blocks); the 0x4E0 test goes through an inline that returns
  `!= TNULL` (the original materialises the bool).

<!-- archive: L16849-L16856 -->
- Player manager: `GetCentre` (the players' average position) and
  `GetClosestSlot` (a player's claim slot nearest a position) match.
  `GetCentre` is a static that fills and returns its output reference
  (the callers have no `crclr`); its scale is `vSum *= 0.25f` (calling
  `Multiply` directly loads the address again). `GetClosestSlot` binds the
  returned matrix to a `const TMatrix44 &`, declares the slot vector before
  the loop and assigns it inside, and indexes the claim slots base first,
  so `m_aUnk60` is now a `T2Array` (like `m_apPlayers`).

<!-- archive: L16857-L16868 -->
- Player manager (`game/Unk7F1C27E4.cpp`), five more: `SetSwapChoice`
  (switch on the controller, nested tests on the chosen player, calls the
  empty `Unk7F1C6ED4` with a pair number 0 to 5, then `GetPlayer(...)->
  ResetCommandButton()` for both), `MarkClosestNodes` (marks the five nearest AI nodes
  of a player with flag 0x80; `GetClosestNodes2` is called before the two
  iterators are declared, and the player pointer is a local),
  `ReleaseAllButtons` (each player's `FindComponent<APlayerInputComponent>()->
  ReleaseAllButtons()`), `ProcessInput` (the event source is loaded once before
  the loop and is the left operand of `==`; the parameter is
  `const InputEvent *` like `ProcessCommand`'s, cast for
  `APlayerInputComponent::HandleDoodad`). `ANickToonsWorldState` now calls
  `ReleaseAllButtons` as a member.

<!-- archive: L16869-L16879 -->
- Player manager, three more: `SetController` (the 0x24 words are a
  `T2Array` of four 8-byte `TUnk80195D14Device` entries: the original adds
  the array base first), `Update` (per-frame update; the timer test is
  an early `return` when `m_fUnk2E4 > 0.2f`, an `if (<= 0.2f)` block gives
  `cror`), `IsAnyControlled` (any player's `IsPlayerControlled`, no null check; the
  world state now calls it as a member). Near miss: the `ATokenManager`
  constructor (`li r4` and `addi r3` for `MemClear` in the other order).
  `StoreToSave` (was `fn_7F1C7934`, the 16-bit sum of the counters) matches
  with `TUINT16 uiValue = GetOld(i); iTotal += uiValue;` through an inline
  `GetOld` accessor: `m_aiOld[i]` read directly is narrowed to `lhz` before
  inlining, as `docs/prodg_notes.md` describes for `u16 = u16 + u32`.

<!-- archive: L16880-L16893 -->
- Player manager destructor (`_._14APlayerManager`, was `fn_7F1C5968`) and
  `JoinPlayer` match. Layout facts behind them: `APlayerManager` derives
  from `TStaticSingletonCleared` (the singleton is cleared after the members'
  destructors) and has a virtual destructor, vtable pointer at 0x310, size
  0x320; 0x300 is a `TArray<TINT>` (the characters' colours, was
  `m_piUnk30C`); 0x2B0 is a real `AColourMarkers` (moved to its own header,
  inline empty destructor, slot id typed as the `ANTWorldEntity *` it holds,
  `ShowFor` renamed to take the entity); 0x2DC is a `T2Array<TUINT8, 4>`
  searched by the inline `FindUnk2DC` (the original truncates its result
  once after the loop). `AAttackSlots`'s entry vectors are 16-byte aligned,
  so the class is 0x90 bytes: the players' 0x60 array is
  `T2Array<AAttackSlots, 4>` (the destructor calls each element's
  destructor through its vtable) and AEnemy's 0xC padding member after
  0x310 is gone.

<!-- archive: L16894-L16904 -->
- Player manager constructor (`fn_7F1C55BC`) written, not matching: the
  instructions are the same but the original saves one more register
  (`r18`) and has no unused 8-byte stack slot (ours comes with the
  `m_vecUnk2F0(TVector4::VEC_ZERO)` initialiser). The four colours are four
  statements (a loop gives indexed loads), and the two fill loops at the end
  are plain forward loops (GCC reverses them). New members: `m_aiUnk44`
  (0x44, cleared by the constructor) and `AHudBarData::m_aafPlayerColours`
  (0x7C, the four player colours). `fn_7F1C5104`/`fn_7F1C5268`: the original
  builds both of `Find`'s results in one return slot; a key temporary
  (`Find(ASubquestItem(m_iUnk14))`) and an iterator assigned after its
  declaration don't do it.

<!-- archive: L16905-L16916 -->
- Player manager: `ReleasePlayer` (takes a player's device away) and
  `SwapPlayer` (moves a device from one player to another) match.
  `ReleasePlayer`'s search of `m_aUnk2DC` is the inline `ReplaceUnk2DC`
  (a `return` inside it; a `break` written in the function makes GCC peel
  the first test). `SwapPlayer` writes its two "play sound 1 and return"
  exits separately (GCC merges them), declares the vector after the
  schedule check (it gets the slot above the component iterator), and
  copies the device words one by one (a struct copy loads them through a
  computed address). `fn_7F1C5B08` (gives a device to a free player) is
  written but keeps the original's label: the original holds the 0 it
  stores in the input component's 0x64 in a saved register (`li r20,0`
  before the loop); decomp-permuter can't read it (`FindComponent<T>`).

## AWalker `SetPhase` (state change) verified

<!-- archive: L19848-L19854 -->
- AApplication.h's stand-in `TUnk7F21C7A0` (the object at AApplication+0x30)
  is gone: it is the particle effect manager `AParticleManager`
  (AAnimationBreakpointParticles.h), now used by AApplication.cpp and
  ACrocker.cpp (its update is `AddTime`). The destructor's symbol was
  named after the stand-in; it is now `_._16AParticleManager` and verifies in
  game/AParticleManager.cpp (208/208). AApplication and ACrocker compile the same.

## game/AParticleManager: the effect library loader fn_7F21E01C (98.5%)

<!-- archive: L19856-L19866 -->
- `fn_7F21E01C` (`ReadLibrary(PProperties &, TINT)`, 476 instructions) is
  written. It walks the library's properties with one iterator in two
  loops: first the leading "ParticleMaterial" entries (only when the second
  argument is set): each makes an `ASysMaterial`, from "TextureFileName"
  with "BlendMode" and "DoubleSided" when there is one, else a plain one,
  and goes at the head of the list at 0x68 (a new `AParticleMaterialNode`). Then it
  builds a `AParticleSystemTypes` on the stack and, for each entry whose name is a
  particle-system type, makes the type's entry in the list at 0x24 (a
  `AParticleLibraryNode` with `GetType()` objects from `Create()`) if needed, and
  the type's settings node (slot 19, `Unk7F2220EC`, now `void *`) named by
  the entry's "Name", which reads the entry's properties (`V1`).

<!-- archive: L19867-L19870 -->
- `AParticleMaterialNode`'s `m_pObj`/`m_pRef` are really the `ASysMaterial` and the
  `ATextureLibrary` texture record (the loader casts; the destructor's calls
  fit both). `AParticleSettingsNode::V1` takes the properties (as in
  AGenericParticles.cpp's copy of the class).

<!-- archive: L19871-L19877 -->
- New inline constructors: `AParticleLibraryNode` (`m_iObjects` starts at 1),
  `AParticleMaterialNode`, `AParticleQuadBatch` (now a `TNodeList` node: its first
  0xC bytes are a self-linked node) and `ASysMesh::LockBuffer` (the
  pointer loop, then `pBuffer` before `uiOffset`, as in
  `ASpriteMeshLockBuffer`). The sky dome fill in Unk7F055728 now uses that
  constructor instead of clearing its lock by hand (fn_7F058B70 and
  fn_7F05954C moved up slightly).

## game/AParticleManager (particle effect manager) `.rodata`

<!-- archive: L21385-L21387 -->
- Owns `.rodata` 0x800A5460-0x800A5558 (block 740). Blocks 737-739 before it
  (`"bad_alloc"` only; header strings only; header strings, "ParticleSystemType"
  and the six particle names) are source files with no code of their own.

<!-- archive: L21388-L21388 -->
- Functions put in address order (one-piece `splitunit`; fncmp unchanged).

<!-- archive: L21389-L21391 -->
- "ParticleSystemType" comes first in the pool from the inline `IsType` of
  `AGenericParticles`, now in `include/game/AGenericParticles.h` (shared with
  game/AGenericParticles.cpp, which pools it the same way).

<!-- archive: L21392-L21395 -->
- `AParticleSettingsNode` moved to `include/game/AParticleSettingsNode.h` with `#pragma interface`;
  its destructor and `V2` are inline and written here (`#pragma
  implementation`) after the static initialiser, as in the original.
  game/AGenericParticles.cpp only inlines the destructor.

## game/AParticleManager (particle effect manager) `.rodata`

<!-- archive: L21396-L21399 -->
- Two headers defined `AParticleSystemBase` (`game/AParticleSystemBase.h` and
  `game/ASplashParticles.h`, with different method names). Including both makes
  cc1plus segfault with no message; this unit now uses the
  `ASplashParticles.h` one (`Unk18` is `Unk7F2220EC`).

<!-- archive: L21400-L21403 -->
- Left: three template functions from `ASoundManager.h` (`T2DataVector::Clear`,
  `T2DList::Size`, `Begin`) are written here but not in the original, and
  five functions differ.
