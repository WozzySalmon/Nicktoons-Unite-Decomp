# Unit notes: `game/Unk7F16D8D4.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6308-L6313 -->
- The two helpers (now in game/Unk7F16D8D4.cpp, declared in
  include/game/TUnk7F16DD94.h) take five or nine arguments; the
  first one ignores its last two, but the caller still passes them. Their
  declarations' parameter order is interleaved because GCC 2.95's float
  register allocation in `fn_7F170134` depends on it: a plain
  `(vectors, floats)` order swaps f1 and f2 in the saved registers.

## Projectile manager and steering helpers (0x7F16C7F8-0x7F16E12C)

<!-- archive: L14250-L14254 -->
- The range held two source files (two `"bad_alloc"`s in .rodata at
  0x80089F28 and 0x80089FA8), now split: `game/Unk7F16C7F8.cpp`
  (0x7F16C7F8-0x7F16D8D4) and `game/Unk7F16D8D4.cpp` (0x7F16D8D4-0x7F16E12C,
  with the `.ctors` entry, `.bss` 0x8012B490-0x8012B540 and the `.sbss`
  guard 0x8019740C).

<!-- archive: L14274-L14282 -->
- `game/Unk7F16D8D4.cpp` (NonMatching, 2/7 VERIFIED, 2 UNVERIFIED):
  `TUnk7F16DD94`, a frame round an axis (side, up, axis, origin), with
  `GetAngle` (atan2 of the up and side dot products, side computed first:
  needs the side dot in a local) and `Rotate` (fn_7F299680 round the axis
  with w 1). The two file statics are one array `s_aFrames[2]` (round x and
  round y): two separate objects give each its own `lis`. The constructor's
  axis table is a function-local static built after the axis choice; it
  differs in register allocation (the original never keeps the locals'
  addresses in registers when copying them into the members).

<!-- archive: L14283-L14292 -->
- Both steering helpers differ only in their four angle-wrap loops (the
  rest of `Unk7F16DA10` lines up once the direction is the single
  expression `a_rTarget - a_rPos - a_rVelocity * 0.2f`, which gives the
  original's temporaries and frame): the original tests `cror un,eq,lt; bso`
  at the loop top and `bgt` at the bottom. `while (x > PI)` gives `ble` at
  the top; `while (!(x <= PI))` gives the top but `cror; bns` at the bottom;
  `if (!(x <= PI)) do ... while (x > PI)` gives both tests but reloads PI and
  changes the registers. Same open problem as Unk7F1E2370 in
  docs/prodg_notes.md.

