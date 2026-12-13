# Unit notes: `game/AAnimationBreakpointParticles.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1752-L1780 -->
- `game/AAnimationBreakpointParticles.cpp` (was `game/Unk7F026294.cpp`) has its
  real source but stays NonMatching: only `fn_7F026500` (`Execute`) differs.
  The class is a 0x20-byte `AAnimationBreakpoint` that starts a sprite or a
  static particle effect at a bone; the property names come from the pooled
  strings in its code ("SyncToEmitterPos", "This", "Mode", "Sprite", "Static",
  "Bone", "DoubleSided"). Its helper at +0x8 reads "SyncToEmitterPos", finds
  the target bone on a counted `AModelInstance`, copies that bone's transform
  and passes its translation as the effect's position. Mode Sprite starts the
  effect and makes it follow the bone; mode Static stops the effect held at
  +0x1C. The effect manager (fn_7F21D4E8) and the effect object
  (fn_7F22CE90/fn_7F22CF78) are still address-named placeholders;
  `include/game/AModelInstance.h` gained the two bone calls from this unit.
  - Everything else matches: both create functions and the static initialiser
    only need the constructor symbol renamed in `symbols.txt`. The implicit
    destructor's three `TPString8` releases match exactly as written in
    reverse member order (0x18, 0x14, 0xC), with no vtable store.
  - `Execute` compiles to 167 instead of 187 instructions. Its original uses
    one more live register at each end (r24 holds `pTarget+0x3C`, r30 is
    `this`, r31 is the mode), and releases its first `TRef` before the bone
    test; the closest source (a `TRef` in an inner scope) has `this` in r31
    and the mode in r30, and keeps 20 fewer instructions. Tried: local mode,
    local `pTarget+0x3C`, explicit refcount operations instead of `TRef`,
    different scopes for the three counted pointers and a vector constructor
    instead of a word copy; none moved the registers.
  - Because the first global definition in the file is a helper function, GCC
    calls the file's static constructor `_GLOBAL_.I.fn_7F026294`, not
    `_GLOBAL_.I.GetClass__C29AAnimationBreakpointParticles` as in the original.
    That name would have to be renamed in `symbols.txt` if the unit is
    switched to Matching.

