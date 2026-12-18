# Unit notes: `game/AWeaponFoamGloves.cpp`

Active `NonMatching` unit; remove this file once `Matching`.

- Jimmy's foam gloves (0x74 bytes, parent AWeapon) load two glove models
  ("bob_glove_R"/"bob_glove_L"), two "trail" bones and two "fx_sbtrail"
  effects, make two `TUnk7F1E6BEC` ribbon effects (main's class,
  constructor fn_7F1E69A4), and drive four glove timers and a ribbon trail
  from `Unk7F18BA0C`.
- Its `.rodata` starts at 0x8008D230. Including `toshi/TRenderName.h`
  before main's unmodified `AAnimatableObject.h` emits the stripped `""`
  before TSkeleton's "[ERROR]" message, in the original's order; this
  unit's own `TSTRIPPED` stand-ins then supply the two HAL names and the
  three ribbon effect names. `#include <new>` first supplies `bad_alloc`.
  `.bss` holds the 0x30-byte `TClass` and a four-float scale vector
  (1,1,1,1) built in the static initialiser. `s_oFoamGloveScale` and
  `s_fFoamGloveAngle` are named in C++ and renamed in `symbols.txt`; the
  angle constant itself is extern (a defined `const float` goes to
  `.sdata2` under ProDG, not `.rodata`).

## The two functions left (20 of 22 verify)

Both differ only because one stack address the original computes at the
call (`addi r4,r1,N`) sits in a saved register here:

- `Unk7F191A30` (147 vs 146): `&vDelta` (r1+0x58), the argument of the dot
  product after the loop. GCSE's PRE hoists `(plus r31 88)` from the
  block after the loop to the function's entry (`-dG` dump: "PRE/HOIST:
  end of bb 0 ... expression 44"), and the copy it inserts has no
  `REG_EQUAL` note, so local-alloc can't put the address back at its one
  use and global alloc gives it r21. The original hoists `r1+0x48` (the
  holder's translation row) the same way but not `r1+0x58`. The loop
  itself matches (`SetBasisVector4` copies the sum to the row from
  registers).
- `Unk7F190DB8` (19 differ): `&oBase` as `TransformVector`'s matrix
  argument; here it reuses the pointer saved from the identity copy. The
  original also stores `vTranslate.x` and `.w` through r1 and `.y`/`.z`
  through the vector's address register. Tried `Set`, field writes,
  `Set(TVector3)`, a temporary argument, references to the matrix and
  the row, and `*(TVector4 *)&oBase.m_f41` for the row: all 19 or worse.
