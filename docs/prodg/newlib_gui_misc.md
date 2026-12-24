# ProDG notes: Naming discipline, C library (`newlib`), GUI classes, and toolchain misc

Split verbatim from [`docs/archive/prodg_notes.md`](../archive/prodg_notes.md). See [`INDEX.md`](INDEX.md) for the full topic/rule map.

## GUI classes (units 0x7F2ABEBC-0x7F2AF4A0)

<!-- archive: L830-L830 -->
- **A unit's `.rodata` starts with its `"bad_alloc"`, but dtk's labels put it at the end of the previous label:** for a unit with a vtable and floats the chunk is `["bad_alloc" + pad][floats][vtable + 8 zero bytes]`. The vtable symbol (and the one before it) then ends with `0, 0, "bad_alloc\0"`. To find a unit's range, look for the string, not at the vtable's start; link ranges that start in the middle of a `lbl_` label are split by `tools/link_unit.py` (a range change after the first link is done by hand in `splits.txt` and `symbols.txt`).

<!-- archive: L831-L831 -->
- **`new (&member) T` always tests for null** (the `<new>` placement operator is `throw()`), and an explicit `p->~T()` passes flag 2, as a member's destructor does. To get a plain constructor call at an offset, make the sub-object a real member (the GUI element's transform and child list).

<!-- archive: L832-L832 -->
- **`!(a <= b)` and `!(a >= b)` give `cror un,eq,lt` / `cror un,eq,gt` and `bso`**; `a > b` and `a < b` give a plain `ble`/`bge`. A min/max loop whose results are unused still compiles in the original.

<!-- archive: L833-L833 -->
- **Argument order of an external function** decides the order in which the compiler loads its arguments: a call with the float scale before the ints needed that order in the declaration to reproduce the original's set-up (`T2GUITextBox::RenderWithCallback`).

<!-- archive: L834-L834 -->
- **Inline helpers with reference parameters change the scheduling:** the same arithmetic written inline (`vec.x *= -0.5f`) loads the source vector after the stores to the local one; through `static inline void F(TVector2 &dst, const TVector2 &src)` the compiler can't tell the two apart, and the loads stay before the stores (the picture's `Render`).

<!-- archive: L835-L835 -->
- **Stores come out in the reverse of the source order** for two stores of constants or of the same value (a font's `m_pFontDef = 0; m_pMaterial = 0;` gives the material first), and a null result of a call that is tested and then stored again is reused as the 0 (declare the variable once and assign it in the branch to stop that).

<!-- archive: L836-L836 -->
- **A function with several `return 0` paths:** `if (!a) return 0; if (b() == OK) {...; return 1;} return 0;` leaves the early `li r3,0` before each branch; `if (!a) return 0; if (b()) return 0;` merges the zeros into one tail.

<!-- archive: L837-L838 -->
- **Out-of-line inline members of a class with a vtable:** every in-class function of the element base (even a one-line setter) is emitted in its unit; declaring them `TSTRIPPED` and defining them `inline` after the class (as above) keeps the unit's functions exactly the original's.

## Naming discipline and C library (`newlib`)

<!-- archive: L898-L909 -->
- **C library functions (`newlib 1.8.2`):** Name a libc function only from a
  byte-for-byte match against newlib 1.8.2 source (SN's C library) or a written
  proof from its disassembly.
  - Run `tools/libc_match.py [--apply] [string ctype ...]` against
    `/root/tools/newlib/src/newlib-1.8.2` (re-run after rebuilding so callers
    like `strcat` -> `strcpy` verify once their callees are named).
  - Confirmed matches: `memchr`, `memcmp`, `memcpy`, `memmove`, `memset`,
    `strcat`, `strchr`, `strcmp`, `strcpy`, `strlen`, `strncmp`, `strncpy`,
    `strstr`. (`stricmp` is SN's own and does not match newlib.)
  - ProDG's `size_t` is `unsigned int` (using `unsigned long` changes codegen
    for `memchr`, `memcmp`, and `memset`).

<!-- archive: L975-L975 -->
- **Inline virtuals of a base class that derived units also include:** a function with an `__asm__("fn_...")` label cannot have a body inside the class (parse error). Name the function by its mangled name in `symbols.txt` instead, and put the in-class bodies under an `#ifdef` that only the owning unit defines; the other units see plain declarations (otherwise each derived unit emits a copy). The owning unit then emits them after its template instances and before the destructor of a template member's class, as the original does (defining them `inline` in the `.cpp` after the class puts a template class's destructor before them).

<!-- archive: L1007-L1007 -->
- **Block-local slots are reused:** a vector declared inside a `{ }` block (an `if` body) frees its 16-byte slot when the block ends, and the next vector declared afterwards (even at function level) takes the freed slot. So one slot in the asm that holds several unrelated vectors (AGndMotorComponent fn_7F0B7290's 0x38: a platform move, a facing vector, a brake direction, then the hit position) is several block-local variables, not one reused `vTemp`. Inline temporaries (`v * f`) also take freed slots, and a named variable declared later can land in a slot that a temporary used earlier.

<!-- archive: L1008-L1008 -->
- **The object of a call is loaded after its by-value arguments:** for `GetOwner()->F(v * dt, ...)` where `F` takes a `TVector4` by value, ProDG builds the argument copy first and loads `this->m_pOwner` last. When the original loads the owner before the multiply (`lwz r30,0xc(r28)` before `bl Multiply`), read it into a local first: `ANTCharEntity *pOwner = GetOwner(); pOwner->F(...)`. A by-value vector argument shows as the product being built in one slot and copied word by word into another just before the call.

<!-- archive: L1010-L1010 -->
- **`memset` then field stores is a brace initialiser:** `T o = { a, b, c };` for an aggregate with fewer initialisers than bytes (padding, missing members) makes GCC clear the whole object with a `memset` library call (`crclr cr1eq; bl memset`) and then store the members; a member with a constructor (a `TPString8` copy) is built after the clear, so it sees zeroes. `T o; memset(&o, 0, sizeof o);` runs the member constructors before the `memset` instead. An aggregate may have members with constructors in C++98 (no user-declared constructors, bases or virtuals needed). (ANTCharEntity `ACharCollisionHits::AddHit`.)

## Findings from the shield, weapon and GUI units

<!-- archive: L1569-L1578 -->
- **A clamped int stored as a byte: go through a `TUINT8` local.** The TGUI
  components' `Paint` clamps the alpha in memory (`TMath::Clip(iAlpha, 0,
  255)` takes a reference) and stores its low byte, read with `lbz
  0x43(r1)`. `oColour.m_uiAlpha = TUINT8(ComputeAlphaFunction(t))` reads the
  whole word (`lwz`), and every form that truncates the variable itself
  keeps `&iAlpha` in a saved register. `TUINT8 uiAlpha =
  ComputeAlphaFunction(t); oColour.m_uiAlpha = uiAlpha;` (or a helper with a
  `TUINT8` parameter) gives the `lbz` from r1: combine narrows the load of
  the returned int into the byte register.

