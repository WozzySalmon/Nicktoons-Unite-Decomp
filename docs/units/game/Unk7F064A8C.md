# Unit notes: `game/Unk7F064A8C.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Collision units split (swarm co)

<!-- archive: L12743-L12750 -->
- **`Unk7F062D44.cpp` and `Unk7F067CF8.cpp` are nine source files** (found from the `"bad_alloc"` strings in `.rodata`, 0x8004FAE0-0x80050000, and checked against which vtables and floats sit between them). Each file's rodata is `["bad_alloc" + pad] [ERROR/TTexture strings of the headers it includes] [floats in function order] [vtables]`, and a file without data has only the `"bad_alloc"` (`Unk7F069938`, `Unk7F0699C0`).
  - `Unk7F062D44.cpp` 0x7F062D44-0x7F064A8C (collision world `TUnk801958E8` and its ray/box queries; rodata 0x8004FAE0-0x8004FB98: vtable `lbl_8004FB80`, floats before it). Differs: `fn_7F062DA0` (218/220 insns), `fn_7F063950` (VEC_POSY high half is kept in a register where the original reloads it), `fn_7F064734` (163/165). All three have the same loop difference: the original loads the list iterator's node for the end test into `r3`/`r31` and then `mr`s it into the callee-saved register that holds `pNode`; ours uses one register for both. Tried: `for`/`while`, `pNode` outside the loop, repeated `itNode.m_pNode`, an `operator*`, an inline helper for the per-object test (changes the structure more).
  - `Unk7F064A8C.cpp` 0x7F064A8C-0x7F067CF8 (`TUnk80195910`, the mesh sets `TUnk7F064C68`/`TUnk7F067434`, the triangle queries, the `collision_*` name statics; ctors/dtors `0x7F314A40`/`0x7F315328`; rodata 0x8004FB98-0x8004FD60). Not written: `fn_7F065644`, `fn_7F066200`, `fn_7F066A50` (swept sphere, 418/532/547 insns, m2c output is a page of stack arrays).
  - `Unk7F067CF8.cpp` 0x7F067CF8-0x7F068444 (`TUnk7F067DE0`, the mesh list; rodata 0x8004FD60-0x8004FDF0). `fn_7F068230` differs in the struct copy (`oLocal = *a_pOut`: the original copies with the stack address in `r11` and the source in `r9`, ours the other way round, and ours keeps the stack address in `r4` for the call).
  - `Unk7F068444.cpp` 0x7F068444-0x7F069444 (`TUnk7F068444` constructor and ray tests; `fn_7F06878C`, 814 insns, not written; rodata 0x8004FDF0-0x8004FE90).
  - `Unk7F069444.cpp` 0x7F069444-0x7F069724 (box/sphere tests of `TUnk7F068444`, no data but `"bad_alloc"`; rodata 0x8004FE90-0x8004FEA0). `fn_7F069444` differs: the original copies `a_pOut` (`r7`) to `r31` first and reuses `r7` for the fourth word of the half-extent copy; ours puts that word in `r30`.
  - `Unk7F069724.cpp` (**linked**), `Unk7F069938.cpp` (**linked**), `Unk7F0699C0.cpp` (**linked**), see below.
  - `Unk7F06A114.cpp` 0x7F06A114-0x7F06D3C0 (the level-loading world; ctors/dtors `0x7F314A44`/`0x7F31532C`): not changed. `fn_7F06CAD4`: the original's loop pointer is `&m_aPhases[0].m_pMaterialB` (`this+0x1E8`), ours `this+0x1E4`.

## Functions named from their vtable slots (2026-12-05)

<!-- archive: L15297-L15297 -->
- `tools/vtcheck.py` now also compares a compiled vtable whose original still has a `lbl_` name: it finds a function of the unit that loads the table, and reads the label the original loads at the same offset. Run over every unit, it lists slots where our source has a named function and the original slot holds an unnamed `fn_`. The ones fncmp matched (0 differ) were renamed: `_._12TUnk7F067434` (Unk7F064A8C); in Unk7F1CAEC0 TUnk7F1CD46C's ProcessCommand, Unk09, Unk10, TUnk7F1CDE44's Unk05, Unk09, Unk10, TUnk7F1CEA3C's ProcessCommand, Unk01, Unk02, Unk08, Unk09, Unk10, and the destructors of TUnk7F1CBA30 and TUnk7F1CF054; `_._12TUnk80195DA0` (Unk7F1FD52C, now 6/6); `_._11TUnkFxNodeE` and `V2__11TUnkFxNodeE` (Unk7F21C73C).

## AWalker `Unk7F0F370C` (state change) verified

<!-- archive: L19764-L19784 -->
- `game/Unk7F064A8C.cpp`: `fn_7F065644` (the sphere against a collision
  mesh, 418 instructions) is written, 88.4% fuzzy. It is OPCODE's sphere
  query: the collider at query+0xA4 (`TUnk7F25A8CC`, now with OPCODE's
  `SphereCollider` fields: flags at 0, `mTouchedPrimitives` at 0x10 after
  `Collider`'s vptr) clears flags 0x13, calls `Collide` (fn_7F25A954) with
  the cache at +0xE8, and the touched faces are pushed into a
  `T2SortedVector` over `T2Vector<TUnk7F065644Hit, 100>` sorted by
  `|normal.z|` (`TMath::Compare`). The four stand-in helpers
  (`TUnk7F0676CC`, `TUnk7F0676D4Iterator`, `TUnk7F0676E4Array`'s two) were
  that vector's Size, iterator constructor, InsertGap and InsertBefore and
  are renamed to the template names (explicit specialisations, all 100%).
  The frame layout needs `oHit` and both planes at function scope, the
  second loop's normal in the loop, `TVector4 vAverage = vSum * fScale;`,
  and an untouched 16-byte local at 0xB8 (`vUnused`; the box test
  fn_7F065F5C declares a `vNormal` there). The filter is a different class
  from the ray tests' (`TUnk7F065644Filter`: slot 3 gets the world normal,
  slot 6 the chosen collision group). Still off: the original keeps
  `&oMatrix`/`&vCentre` in saved registers from the start, the binary
  search keeps the items base with `lfs 0x18(rX)` (our `T2Vector::At`
  folds the 0x18 into the base), and the second loop reloads the plane's
  y/z after storing the normal's x.

<!-- archive: L19787-L19804 -->
- `game/Unk7F064A8C.cpp`: `fn_7F066200` (532 instructions) is written,
  83.0% fuzzy: a box (centre, half extents) swept along a direction for a
  time against the mesh. OPCODE's AABB collider at query+0x110
  (`TUnk7F246828`, now sharing a `TUnk80195910Collider` base with the
  sphere collider) collides a box around the whole sweep
  (`TUnk80195910AABB`, two `TVector3`s copied as words); the touched
  triangles facing the sweep go into the same sorted hit vector, then each
  is tested with `TMath::SweptAABBVsTriangle`. The earliest hit gives the
  time, the normal (the box side from the largest of the three
  `(hit - centre) . axis / extent` ratios, the axes from the table
  `lbl_800B7FEC` = `&TVector4::VEC_POSX/Y/Z`; or the triangle's normal when
  the hit point is the centre) and the step height (the highest vertex z
  above the box bottom, -1 above `a_fMaxStep`). The callback class's first
  slot is not a destructor: the sweep calls slot 0 (vtable 0x8) with the
  world normal, the sphere test slot 2, both slot 5 with the group. Off: the
  original re-reads the touched-face pointer after the count (ours shares
  the load), moves the `*a_pfTime = 0; break;` block out of the loop, and
  puts the hit point and delta vectors above the first loop's temporaries.

<!-- archive: L19805-L19821 -->
- `game/Unk7F064A8C.cpp`: `fn_7F066A50` (547 instructions) is written,
  83.2% fuzzy, same length as the original: a sphere swept from a start
  along a direction for a time. OPCODE's capsule collider at query+0x1C8
  (`TUnk7F24F460`, `Collide` = fn_7F24F4CC, cache at +0x218) gathers the
  faces; triangles facing the sweep go into a second sorted vector,
  `T2Vector<TUnk7F066A50Hit, 100>` (group, plane, the start's distance from
  the plane, vertices; sorted by that distance), and each is tested with
  `TMath::SweptSphereVsTriangle`. The unit's second stand-in helper set
  (`TUnk7F0678A0Iterator`, `TUnk7F0678B0Array`'s InsertGap/InsertBefore)
  and `TUnk7F067434::Unk7F067898` (only ever called on this vector; the
  class had it just to fill the address) are that vector's members,
  renamed to the template names (all 100%). The original keeps the closest
  plane distance in a register (`if (!(fClosest <= fDistance))`, not the
  by-reference `TMath::Min`), writes `fTime + 1` into the time variable
  before resetting it, and makes two dead copies of the start and the
  direction in the second loop. The callback is asked through slot 1.
  `lbl_801984EC` is FLT_MAX.

<!-- archive: L19822-L19828 -->
- `game/Unk7F064A8C.cpp`: `fn_7F067ADC` was already written: it is the
  unit's `__static_initialization_and_destruction_0` (the eleven
  `collision_*` name statics), 113/113 instructions. Renamed with
  `scope:local`, and the `_GLOBAL_.I/.D` pair (`fn_7F067CA0`/`fn_7F067CCC`)
  to `_GLOBAL_.I/.D.__12TUnk80195910`: the original's first function is
  `TUnk80195910`'s constructor, so its constructor and destructor moved to
  the top of the source (ours had been named after `TUnk7F064C68`).

<!-- archive: L19829-L19847 -->
- Report pairing: 21 written functions had no `__asm__` address label and
  their `fn_` symbol was never renamed (they don't verify yet), so objdiff
  could not pair them and counted them as 0%. They now carry their labels:
  `fn_7F1631EC` (APropInteractable slot 11, 99.4%), `fn_7F1B4F58`
  (AAINodeHash::Hash, 94.0%), `fn_7F0A7CCC` (APlayerEntity.cpp's
  `TUnk7F0A7CCC::Unk1`, 88.5%), `fn_7F1D9754` (TUnk7F1D9754's constructor,
  99.3%) and `fn_7F1D9D18` (88.2%), `fn_7F1DD554` (90.1%), the aim trio
  `fn_7F1DDF50`/`fn_7F1DE254`/`fn_7F1DE668` (98.5/90.7/95.4%),
  `fn_7F1DF154`/`fn_7F1DF410` (98.1/97.3%), `fn_7F1E29F0` (92.4%),
  `fn_7F219740` (TUnk7F219740's constructor, 93.5%), `fn_7F2209B8` (99.2%),
  `fn_7F221E00` (93.7%), TUnk7F2220F8's slots 12/14/15 `fn_7F223528`/
  `fn_7F22338C`/`fn_7F22403C` (99.9/97.9/65.6%), and T2GUIFont's
  `fn_7F2AD2C0`/`fn_7F2AD4A8`/`fn_7F2AD770` (GetTextHeightWrapped,
  DrawTextWrapped, DrawTextSingleLine; 87.7/93.9/95.9%). Total fuzzy
  73.14% -> 73.71%. Still unpaired: the destructors `_._12TUnk80195870`
  (`fn_7F059E14`) and `_._12TUnk7F21C7A0` (no labels on destructors), the
  TUnk7F129738 constructor (our parameter types differ from the symbol's),
  and several `_GLOBAL_.I/.D` pairs whose source does not start with the
  original's first global.

<!-- archive: L19848-L19854 -->
- AApplication.h's stand-in `TUnk7F21C7A0` (the object at AApplication+0x30)
  is gone: it is the particle effect manager `TUnk7F21D4E8`
  (AAnimationBreakpointParticles.h), now used by AApplication.cpp and
  ACrocker.cpp (its update is `Unk7F21F4C8`). The destructor's symbol was
  named after the stand-in; it is now `_._12TUnk7F21D4E8` and verifies in
  game/Unk7F21C73C.cpp (208/208). AApplication and ACrocker compile the same.

## FRAMEGAP sweep (padding locals removed)

<!-- archive: L21770-L21774 -->
- Already near misses, now marked too: AJellyFishHarvester `Unk7F0E4AA8`
  (64 bytes), AMiniFleabot and AFleabotBoss `Unk7F080534`, AWalker
  `Unk7F082B5C` and `Unk7F080534`, Unk7F064A8C `fn_7F065644`,
  `fn_7F065F5C`, `fn_7F065CCC` (32 bytes: neither its `vWorld` nor the
  padding vector was ever used).
- `fn_7F065F5C` and `fn_7F065CCC` now differ only in that frame gap (an
  unused `TVector3` after F5C's `vWorld`, or a `TVector4` and a `TVector3`
  in CCC, matches each whole function): OPCODE's accessors through
  `Container::GetNbEntries()`/`GetEntries()`, the bone read through a mesh
  pointer in an inner block, `pCollision` made before the flags are
  cleared, `pFaces[i]`, and F5C's body inside `if (GetContactStatus())`.
- `fn_7F0650D0` (99.9%): one counter `i` for both hit loops (signed;
  the middle erase loop has its own `j`), `oMatrix.TransformVector`, the
  group read through `m_poElements` in both loops, and the final record
  stored in field order. Left: the erase loop sets up the iterator
  constructor's arguments `r4, r5, r3`; the original sets `r3` first.
  `tools/schedrank.py` says key 4 decides: the `r4` setup has one more
  dependent (the erase call's own `r4` setup) because the constructor call
  sets `r3` (2.95 constructors return `this`), so the erase call's `mr
  r3,r18` depends on the call rather than on the first `r3` setup. A named
  iterator is worse (10 differ).

