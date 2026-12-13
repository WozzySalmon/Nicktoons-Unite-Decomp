# Unit notes: `game/APropSeesaw.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6130-L6133 -->
- `game/APropSeesaw.cpp` (was `game/Unk7F15A8FC.cpp`) has its real source but
  stays NonMatching: 10/21 functions verify, the remaining functions have the
  right semantics and calls but ProDG's register allocation/store ordering
  differs.

<!-- archive: L6134-L6139 -->
- The class is an animated world prop (0x1B0) with two 0x10-byte physics/steer
  nodes (`lbl_80195C58`'s node maker, grid at `lbl_80195CA0`), two SLists of
  those nodes' entries, and a tilt angle/speed at 0x170/0x174. Slot 11 applies
  the tilt to the entities on the list, slot 32 adds/removes a player entity,
  slot 34 builds the named animation "PowerupData" bone matrices for the two
  nodes, and slot 35 creates the nodes and joins them with a nearby one.

<!-- archive: L6140-L6143 -->
- Its `.rodata` starts with a 0.0f float at 0x80086034, not `bad_alloc`: the
  preceding unit's `"bad_alloc"` block ends at 0x80086034. The checker
  insists on a `bad_alloc` at the range start, so the unit's `.rodata` range
  starts at 0x80085FC0; the unit's own constants start 0x34 bytes later.

<!-- archive: L6144-L6148 -->
- Slots 31 and 32 in this unit read respectively three and four arguments
  (r3 is the hidden return pointer in slot 31). `ANTWorldEntity.h` declares
  slot 31 as `(const TVector4 &, AMotorComponent *)` and slot 32 with four
  arguments, and both functions still differ. Slot 32's
  `g_iUnk80197174 != *a_pResult` test is absent from the source.

## Functions named from their vtable slots (2026-12-05)

<!-- archive: L15299-L15299 -->
- APropSeesaw: the symbol names of 0x7F15AC3C and 0x7F15AD44 were swapped. Vtable `_vt.11APropSeesaw` slot 12 holds 0x7F15AC3C, which calls the parent's slot 12 and reads `m_vTranslation`, so it is `Unk7F083FF4__11APropSeesawRC9TMatrix44`; 0x7F15AD44 is slot 14, `Unk7F084118__11APropSeesawRC8TVector4`. Both still differ: the original copies `VEC_NEGY * 0.67f` and the sum through one reused temporary slot (0x28) into two locals, and our compile builds them in place.

<!-- archive: L15300-L15300 -->
- More vtable-slot names: slot 17 of the four game states TUnk7F00F598, TUnk7F00F70C, TUnk7F00BC4C and TUnk7F00D43C is AGameState's `OnRemoval` (our source's name; the symbols said `Unk17`), and 0x7F21FFD0 is `V1__12TUnk7F220354PC11PProperties` (it passes its argument to `AParticleSystemType::Create`). vtcheck now reads the newest disassembly file first, because dtk leaves the `auto_*` files of old splits in build/GNOE78/asm.

## APropSeesaw constructor (matched)

<!-- archive: L15454-L15459 -->
- `__11APropSeesaw` matches when the body assigns members in declaration
  order: floats 0x170..0x180, then `m_pUnk184`..`m_pUnk190 = TNULL`, then the
  two list roots, then the 8-node loop. Found by sweeping all 720 orders of
  the statement groups; other orders put `0x18C`/`0x190` in the wrong place.
  `m_pUnk18C` is set to `TNULL` directly, not copied from `m_pUnk184`.

## APropSeesaw (0x7F15A9FC-): progress

<!-- archive: L16526-L16529 -->
- Destructor: the animation set is a temporary
  (`m_pAnimD0->m_oUnk18.GetNamedAnimationSet()->Unk7F023B6C(...)`), released
  before the `delete`. Now 4 off: the original computes `&m_oList19C` before the
  three vtable `addi`s.

<!-- archive: L16530-L16539 -->
- `Unk7F083FF4` (`m_vTranslation + VEC_NEGY * 0.67f`) uses the "all three sums
  before the stores" add. Lead: an `operator+(const TVector3 &)` that builds
  `TVector4 vResult(x + o.x, y + o.y, z + o.z, w); return vResult;` (OpenBarnyard
  has this operator), called as
  `const TVector4 &rPos = m_vTranslation; TVector4 vOffset = VEC_NEGY * 0.67f;
  m_pUnk20->m_vUnk10 = rPos + vOffset.AsVector3();`, gives the sums-first shape,
  the return copy, the early `&m_vTranslation` and the 0x48 frame. Only the order
  of the three stack slots still differs (original: return copy 0x8, vOffset 0x18,
  both temporaries 0x28). Not kept in the header.

## game/APropSeesaw (functions' constants counted)

<!-- archive: L21138-L21142 -->
- `TRenderName.h`/`TTextureFactory.h` after `<new>`, original order (one-piece
  splitunit), trailing -1.0f stand-in. Still open: four functions differ;
  Unk7F0836B8's original pools -0.25f before 0.25f (writing the branches
  the other way round gives that but 115 off instead of 111).

