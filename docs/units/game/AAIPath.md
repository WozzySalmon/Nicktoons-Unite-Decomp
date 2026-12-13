# Unit notes: `game/AAIPath.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L3728-L3789 -->
- `game/AAIPath.cpp` (was `game/Unk7F1BDB3C.cpp`) has its real source but stays
  NonMatching: `ShortcutPath`, `LookAheadOptimiseRecursive` and
  `RemoveWaypoints` do not match yet; the other 13 functions, the static
  initialiser and the vtable do. All of this unit's functions are now under
  their mangled names in `symbols.txt` (`tools/rename.py`);
  address labels remain only for functions in other units.
  - AAIPath is OpenToshi's path of AAIWaypoints (a `T2DList` at 0x18): clear,
    remove, shortcut, look-ahead optimise, and probe the move with
    AAIMoveProbe::CheckGroundMove (clear == 5). Its `OptimiseParams` here are
    `{16.0f, 32.0f, 1.0f, 64}` (`_7AAIPath.ms_oOptimiseParams`, renamed from
    `lbl_800B8270`), not de Blob's values. The owner of the
    component is `ANTWorldEntity` (`include/game/ANTWorldEntity.h`): its
    `m_vTranslation` at 0x60 and `m_pMoveProbe` at 0xA4 (there is also a
    pointer at 0x9C).
  - `TDEFINE_CLASS(...)` must come first in the source, before the constructor:
    GetClass is the original unit's first function and the static initialiser
    is named after it. Defining the constructor first named the initialiser
    `_GLOBAL_.I.__7AAIPath`, which does not exist in the original.
  - The waypoint object is 0x30 bytes: list node at 0, position at 0x10,
    radius 0.01f at 0x20, AI node at 0x24, flags byte at 0x28, TObject's
    vtable pointer at 0x2c. It derives from `T2DList<AAIWaypoint>::Node`
    (OpenToshi's typed node), which `T2DList.h` now declares; the iterator
    keeps its pointer as `T2GenericDList::Node *` so other units still build.
    The path is a `T2DList<AAIWaypoint>`: GCC writes this unit's `InsertAfter`
    copy from the template, and `fn_7F1BE3A0` is renamed to its mangled
    name in `symbols.txt`. `Back` and the iterator helper are address-named copies in
    AAINavigator's unit. The global free list at `lbl_80197484` is a
    `T2GenericDList`; `fn_7F00FBE0/FBB4/F1B7330` are its IsEmpty/PushBack/PopBack.
  - ProDG will not accept an `__asm__` name on a destructor declaration or
    definition here: define `~AAIPath()` normally and rename `fn_7F1BDBF4` to
    `_._7AAIPath` in symbols.txt instead.
  - The constants are written as float literals in the functions that use
    them (`0.01f` in ShortcutPath, `0.1f` in LookAheadOptimise, `1.1f` in
    LookAheadOptimiseRecursive; there is also an unused `1.0f` after them in
    the original's .rodata). GCC writes each function's constants into .rodata
    itself in function order and loads them with `lis`/`lfs`. A unit's own
    data is not named `lbl_XXXXXXXX` in the source.
  - The bool idiom
    `TBOOL b = 1; if ((flags & mask) == 0) b = 0; return !b;` gives ProDG's
    `li; andi; bne; li; xori` sequence.
  - The original's 8-byte zeroing loop in `ShortcutPath` is compiled as
    `li r0,0; stb; addic. r0,r0,-1; subi; bge` (one iteration); a `for` loop
    with a constant bound becomes `mtctr`/`bdnz` instead.
  - The recursive function's first test has no `goto`: writing
    `if (!(a_rfDistanceLeft <= 0.0f) && a_riSteps++ < max)` gives the original's
    `cror un,eq,lt; bso`, while `if (a > 0.0f && ...)` gives `ble`.
  - `RemoveWaypoints` differs in two instructions only: the two `mr`s that
    copy the parameters into saved registers come out in the opposite order
    from the original in every ProDG version and every source form tried
    (while/do-while, if/else, switch/break, shared tail, early return, local
    order, const parameters, reversed compare). `ShortcutPath` still differs
    mainly in saved register allocation; the best form tried was an early
    return for the equal-position case with the radius written before the
    position (56 differing instructions, one extra instruction).
  - The recursive original computes its direction with a by-value vector
    temporary: it builds the four components in one stack slot, copies them
    to `vDirection`, then calls `Normalise`. Writing
    `pNext->m_vPosition - a_pWaypoint->m_vPosition` produces that copy (201
    instead of 193 instructions), but `include/toshi/TVector4.h`'s `operator-`
    keeps the left-hand `w`, while the original subtracts `w` as well (it
    stores `next.w - current.w`). Main must change that shared operator for a
    full match; the other differences are saved registers and stack slots.

## Unk7F037D6C.cpp: the animated picture and the menu element base

<!-- archive: L15264-L15271 -->
- **AAIPath::ShortcutPath** (NonMatching): rewritten in the original's
  order: the not-equal case first, the position copied before the radius,
  the one-byte flag loop, and `m_Path.Unk7F1BD934(a_pTarget)` (the
  by-value T2DList member; AAIPath's own static declaration was removed).
  What is left: the original's frame has one more word (0x30 bytes, not
  0x28). Its InsertAfter result temporary is at 0x8 and the iterator at
  0xC, both addresses computed before the flag loop; this compile has them
  the other way round. A named iterator local is further off.

<!-- archive: L15272-L15290 -->
- **AAIPath::LookAheadOptimiseRecursive and ClearPath verified.**
  - LookAheadOptimiseRecursive:
    - Both jump-flag tests are one `||` of `AAIWaypointIsFlagSet(..., 1)`.
    - The within-a-step test is `!(fDistance >= step * 1.1f)`, with that
      case first.
    - The far case is `vDirection = pNext->m_vPosition - rvFrom` (with
      `const TVector4 &rvFrom = a_pWaypoint->m_vPosition`; without the
      reference the pointers are set up the other way round), then
      `vPosition = a_rvPosition + vDirection * step`.
    - The shortcut tests are `Unk7F1BE2C4(waypoint)`, not the flag. Both
      shortcut tails are `if (a && b && c) { ...; return TTRUE; } return
      TFALSE;` (the false returns share one block).
    - The recursion's flag is `Distance(entity, vPosition) <=
      m_fShortcutDistance`.
  - ClearPath pops through `T2GenericDList::PopBack`. Its symbol was
    misspelt `PopBack__17T2GenericDList` and is now `PopBack__14T2GenericDList`.
  - AAIPath's static stand-ins for `T2DList::Back` and `Unk7F1BD934` were
    removed; the members are called instead.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20705-L20709 -->
- `game/AAIPath.cpp` `ShortcutPath` (65 vs 66): `InsertAfter`'s returned
  iterator is at 0x8 and `Unk7F1BD934`'s at 0xc, and the address of 0x8 is
  computed before the inner call into a saved register, as if both calls
  were inside an inline that returns the iterator. A named result local
  fixes only the slot order; a static inline wrapper gets 52 off.

## game/AAIPath (.rodata counted), game/AAIPathFinder (partly)

<!-- archive: L21083-L21084 -->
- AAIPath: stand-ins for the original's `""` after "bad_alloc" and an
  unread 0.0f, 1.0f pair before the vtable.

