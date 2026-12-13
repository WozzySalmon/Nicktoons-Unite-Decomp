# Unit notes: `game/AGhostRat.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L5799-L5807 -->
- `game/AGhostRat.cpp` (was `game/Unk7F0F73B0.cpp`) has its real source but stays NonMatching: `__9AGhostRat`, `Unk7F082B5C__9AGhostRatf`, `Unk7F0BCCC0__9AGhostRati` and `Unk7F07C2F0__9AGhostRati` still differ (register allocation / stack layout). The other functions match, and so do the unit's `.rodata` bytes.
  - AGhostRat is a 0x430-byte AEnemy that chases the character in `g_pUnk80195B40`, creates an `AGhostRatBehaviour` and `AGhostRatSchedule`, and asks its animatable objects at 0xD0/0xE0 to play turn animations. `Unk145` returns 0x13.
  - The tuning pointer at `lbl_80195B40` is a direct pointer to the data (not a pointer to a pointer): its +4/+8/+C/+18 floats are read here, and the schedule unit uses +10/+14/+1C/+20. Main's `TUnk80195B40.h` was extended at 0x00..0x0C rather than replaced.
  - `AGhostRat.h` has `TDECLARE_CLASS`, the overrides and the 0x420 timer; `ANTCharEntity.h` got `m_fUnk158`, `m_iUnk164`, `m_iUnk1AC`, `m_iUnk2B4` and its component setup helpers. The schedule unit keeps compiling against `AGhostRatSchedule.h` and the rest of `TUnk80195B40.h`.
  - Slot 134 (`Unk7F079730`) returns `void *` in `ANTCharEntity.h` (and the derived enemy headers): fn_7F0F7988 returns the new behaviour in r3. Slot 169 (`Unk7F0BE018`) returns `TBOOL` and takes `TINT`; AEnemy's own code ignores r4 but this caller sets it to -1 and tests the result. Slot 33's third argument is read as a `TINT` by fn_7F0776EC/fn_7F077714 although the shared declaration calls it a `TVector4 *`; no declaration was changed for that.
  - The override of slot 133 (`fn_7F0F7E24`, `Unk7F0BCCC0__9AGhostRati`) takes the TINT r4 argument of the shared `AEnemy.h` declaration `Unk7F0BCCC0(TINT)`.
  - In `ANTCharEntity.h` the rat's `m_fUnk158`, `m_iUnk164`, `m_iUnk1AC` and `m_iUnk2B4` were split out at their offsets (`m_iUnk29C` and `m_vUnk2D0` are already there). All `(TUINT8 *)p + 0xN` / `- 0xN` casts in the unit were replaced: `static_cast<ANTCharEntity *>(this)` / `static_cast<ANTWorldEntity *>(pThis)` for the entity subobject, `static_cast<ANTEntityComponent *>(pNode)` for list nodes, and the inherited `InsertAfter` call on the component. Every function that already verified still verifies after that change.
  - Component insertion calls the out-of-line `T2GenericSList::Node::InsertAfter` by its real C++ name (no mangled `__asm__` label); the node base is reached with `(T2GenericSList::Node *)((TUINT8 *)p + 4)`, which avoids both the null check of a pointer cast and the missing +4 adjustment of a derived-class call.
  - ProDG keeps a pointer to a local vector in a callee-saved register if its address is taken early; that changed the register allocation of the constructor and slot 11. Finding the original's allocation would need the same stack-slot order.

## Second round: projectiles, pickups and weapons linked

<!-- archive: L13023-L13025 -->
- AGhostRat (18 of 19): the constructor is one `mr` short, like
  AGhostPirate's (the original copies `this + 0x10` into a second saved
  register after the path-finder lookup).

## Routine .rodata fixes (batch)

<!-- archive: L21145-L21150 -->
- ADeathZone, AGhostRat, AProjectileAirBlastGrenade,
  AProjectileCrockerSeekerMissile, TLightingNode, TUnk7F017890,
  TUnk7F20CD9C, Unk7F1DB0E0, Unk7F1F4810, toshi/TSceneObject: `.rodata`
  bytes now match after the routine fixes (`TRenderName.h`/`TTextureFactory.h`
  after `<new>`, original function order, trailing -1.0f stand-in where
  needed). TSceneObject's order still differs around fn_7F2B1C00..1D08.

