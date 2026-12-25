# ProDG notes: Class layout, vtables, mangling, and templates (`-frepo`)

Split verbatim from [`docs/archive/prodg_notes.md`](../archive/prodg_notes.md). See [`INDEX.md`](INDEX.md) for the full topic/rule map.

## Class layout, vtables, and mangling

<!-- archive: L68-L73 -->
- **Vtable pointer placement:** GCC 2.95 places the vtable pointer *after* all
  data members of the first class in the hierarchy that introduces virtual
  functions (e.g. `TApplication` has 6 words, so its vptr sits at `0x18`), not
  at offset 0. A vptr at 0 means that base class has no data; a vptr at `0x1C`
  in a `0x30`-byte object means `0x1C` bytes of base data before it. The offset
  shows up in every virtual call and virtual `delete` (`lwz r9, 0xNN(rX)`).

<!-- archive: L74-L80 -->
- **Vtable entries:** Each entry is 8 bytes (`{short delta; short index; void *pfn}`),
  with an empty slot 0 (RTTI off) and an empty closing entry after the last
  slot, so a vtable is `8 * (slots + 2)` bytes (a class whose only virtual is
  its destructor has a 0x18-byte vtable; an 8-byte zero after the last
  function is that closing entry, not a null slot; dtk sometimes splits it
  off as an unreferenced 8-byte `lbl_`, and `tools/vtcheck.py` then says
  "N words, original N-2": give the vtable the full size and drop the
  label). Dump original vtables from
  `build/GNOE78/asm/auto_05_*_rodata.s` and declare every virtual function in
  order so the vtable layout and destructor slot match.

<!-- archive: L81-L86 -->
- **Mangling (GCC 2.95 old ABI):**
  - Constructor: `__12AApplication`
  - Destructor: `_._12AApplication`
  - Vtable: `_vt.12AApplication`
  - Member function: `Name__12AApplicationFv` (`C` before class length for `const`, e.g. `GetClass__C7TObjectFv`)
  - Free function: `Name__Fv`

<!-- archive: L87-L91 -->
- **No key method:** A class whose virtual functions are all inline (no
  out-of-line virtual "key method") has no home unit: its vtable is emitted as
  a local copy wherever used, and its inline constructors aren't emitted out of
  line. (A class using `TDEFINE_CLASS` defines `GetClass` out of line, so
  `GetClass` is its key method.)

<!-- archive: L92-L105 -->
- **`#pragma interface` / `#pragma implementation`:** A class whose virtual
  functions are all inline gets one global copy of them (after the static
  initialiser) and its vtable in `.rodata` only in the unit with
  `#pragma implementation "HEADER.h"` when the header has `#pragma interface`
  (e.g. `toshi/T2GlobalAllocator.h` emitted by `toshi/TMemory.cpp`). They are
  emitted in the class's declaration order, which can differ from the vtable's
  order. Every inline function in such a header is emitted there, so keep
  unrelated inline code out of it.
  The same works for one global non-virtual function the original writes
  after the static initialiser and nothing in the unit calls: define it
  `inline` (outside the class) in a small header of its own with
  `#pragma interface`, keeping the class's other inline members in the main
  header (`toshi/PPropertyNameDtor.h`, written by `game/AInputMap.cpp`).

## Templates (`-frepo`)

<!-- archive: L313-L316 -->
- Under `-frepo`, each template function exists once in the binary, as a global
  function in the first unit in link order that *offers* it (any unit whose
  compiled code uses it, even in a never-emitted inline function — e.g.
  `AApplication` holds 21 copies its own code never calls).

<!-- archive: L317-L318 -->
- Emitted template instances sit after the unit's ordinary functions and before
  its static initialiser and its classes' inline virtual functions.

- **A hand-written class that is really a template instance** shows itself
  in the unit's layout. Its in-class inline virtual destructor is compiled
  when the class closes, so it comes out before the unit's own inline
  virtuals. A template's destructor is compiled at its first use (the
  owner's out-of-line constructor or destructor), so the original has it
  after them. Its non-inline members (`Clear`, `PushBack`, `Size`) also sit
  in the template-instance slot just before a static initialiser. The
  platforms' `TUnk7F0D5074` was `T2DynamicVector<APlatformStop>`: once
  converted, APropPlatform linked (its `Size()` instance is in AJellyFish).

- **`inline` on a virtual member defined outside the class moves its code
  to the end of the unit** (after the static initialiser), like an
  in-class inline virtual. When the original has such a function in
  source order, drop the `inline` (TSceneObject's child walkers only
  linked once their definitions lost it). The reverse trap: an inline
  non-virtual member added to a header class whose vtable another unit
  emits (an `IsSceneObject()` in `TResource.h`) got an out-of-line copy in
  every unit with a `TResource`-derived vtable and shifted all `.vmtext`
  code. Static members count too: the unit that emits ACollisionObject's
  vtable got a 0x30-byte copy of its in-class `operator new` at its end,
  which the original doesn't have. Declaring it `TSTRIPPED` in the class
  and defining it `inline` after the class drops the copy and still
  inlines it at each `new` (Unk7F068444 then linked). Without
  `TSTRIPPED`, the definition after the class is still emitted.

<!-- archive: L319-L322 -->
- `tools/prodg_cc.py` replays the link step by emitting exactly the offered
  instances whose mangled name appears within the unit's ranges in
  `symbols.txt`. `tools/fncmp.py` also emits the target function so you can
  verify it before renaming.

<!-- archive: L323-L331 -->
- **A template's virtual functions need the unit's `.rodata` range.** A
  template class's vtable is an instance too: `prodg_cc.py` emits it only
  when its name lies in the unit's ranges, and the virtual functions only
  the vtable uses come with it. A unit with only a code range in
  `splits.txt` builds those functions as missing (`fncmp` maps them to
  something else) even though their names are in `symbols.txt`. Giving
  `game/AGUIAnimatedPicture.cpp` its `.rodata` range (from the previous unit's end
  to the next `"bad_alloc"`, splitting the label that crossed it) emitted
  its four object pools' 33 methods, all matching.

<!-- archive: L332-L342 -->
- **Template instances mixed with unnamed (`fn_`) functions that must stay
  ordinary functions:** write the instances as explicit specializations
  (`template <> void T2DynamicVector<TString8>::Clear() { ... }`) in address
  order; ProDG emits a specialization in place, like an ordinary function.
  A member that an earlier function body already uses (even an unused header
  inline) fails with "specialization after instantiation": declare that
  specialization (`template <> TUINT T2DList<ASoundCommand>::Size() const;`,
  with the element type forward-declared) before the header that uses it,
  and keep the definition in place. Explicit instantiation
  (`template void ...;`) does not help: the instance still goes to the end of
  the file. This linked `game/AApplication.cpp`.

<!-- archive: L343-L350 -->
- **A small class's functions sitting among the template instances (after
  `Begin`/`End`, before the static initialiser) were template members.**
  Neither non-inline functions (written in place) nor `inline` ones
  (written after the static initialiser) land there. Make the class a
  template, give the symbols the template names (so `prodg_cc.py` emits
  them), and define the members after their callers in the `.cpp` if the
  original calls them rather than inlining them (APlayerSchedule's
  `ASeeSawPartnerList<ANTWorldEntity *, 4>`). A `const T &` parameter is a hint.

<!-- archive: L351-L356 -->
- **A unit calling its own unnamed copy of a template function means another
  template argument.** Under `-frepo` there is one copy per instance, so when a
  unit calls a local `fn_` that is byte-identical to an already-named
  `T2DynamicVector<A *>::Begin` elsewhere, its container holds some other type
  (often a base class of `A` at offset 0). ASSeqController's actor vector is
  `T2DynamicVector<ASSeqActor *>`, not `<ANTWorldEntity *>`.

<!-- archive: L357-L366 -->
- **A second copy of a template vtable, with the destructor elsewhere:** a
  0x18-byte `{0, 0, 0, &_._t15T2DynamicVector1Z..., 0, 0}` in a unit's
  `.rodata` whose destructor is another unit's global is the same vtable the
  earlier unit owns: the repository gave the class to both. Give the copy the
  same `_vt.` name in `symbols.txt` (an exception to unique names: the
  linker resolves every reference, this unit's code included, to the first
  copy in link order, as in the original) and `tools/prodg_cc.py` emits it.
  Its destructor stays an external reference only with
  `-fno-implicit-inline-templates` (in `cflags_game`). 24 such copies exist
  (game/AElectricBeam.cpp, game/APropTrigger.cpp were the first linked).

- **A second copy of a non-template vtable** (no template name, e.g. an
  entity-hash callback `{0, 0, 0, &fn_..., 0, 0}` whose code reference goes
  to another unit's copy): a fully inline class compiles to a *local*
  vtable, which the code would then reference. Give the class's header
  `#pragma interface` and the unit `#pragma implementation "HEADER.h"`:
  the copy becomes global, keeps the external slot functions (declared, not
  defined, in the header) and takes the same `_vt.` name in `symbols.txt`
  as the first copy. Declare the constructor `TSTRIPPED` (defined `inline`
  after the class), or the unit also writes it out of line. It lands
  among the unit's vtables in the reverse order of class definition, so
  include the header after the classes whose vtables come after it
  (`ASnapToCallback.h` in game/APropInteractable.cpp, `AEnemyInRangeCallback.h` in
  game/AWeaponShrinkGun.cpp).
  If the class has inline virtual functions (a destructor), the second
  unit also writes them, but the original linker left that copy out
  (nothing calls it): declare them with a macro that is `TSTRIPPED` only
  when the unit defines `HEADER_SECOND_COPY` before its includes, and
  define them `inline` after the class (game/APropPickupable.cpp,
  `ACarryableProp.h`). `tools/prodg_cc.py` turns a `.stripped` function the
  vtable still points at into an undefined symbol, so the link sends the
  slot to the first copy.
  The same pragmas give an abstract base's vtable (`{0, 0, 0,
  __pure_virtual, 0, 0}`) that no code stores (game/AEntityHash.cpp's
  `AEntityHashCallback`). The reverse-definition order holds for vtables of
  classes with a key function too: to put one later in `.rodata`, define its
  class earlier (include its header first).

<!-- archive: L367-L369 -->
- **Mangling adds `_` after a class name that ends in a digit** when another
  name follows it directly: `Erase__t15T2DynamicVector1ZP10ASSeqActorGQ2t15T2DynamicVector1ZP10ASSeqActor8Iterator`.
  Check the object's symbol table (`powerpc-eabi-nm`) before renaming.

<!-- archive: L370-L374 -->
- Define template member functions *outside* the class body in `include/toshi/`
  (if defined inside, they emit after the static initialiser). A tiny getter
  (`lwz r3, 8(r3); blr`) matches many templates, so identify the element type
  from callers before naming it.

## Naming discipline and C library (`newlib`)

<!-- archive: L910-L916 -->
- **Verifying a unit's static initialiser:** under `-frepo` a template static
  member (and the static-init function that builds it) is emitted only in the
  unit that owns its `.bss` range. Before the unit is linked, compare it with
  `tools/fncmp.py SRC __static_initialization_and_destruction_0=fn_X
  _GLOBAL_.I.fn_Y=fn_I _GLOBAL_.D.fn_Y=fn_D -- -fno-repo`. (fncmp adds
  `-fno-repo` by itself for units configure.py builds with
  `cflags_game_norepo`.)

<!-- archive: L917-L924 -->
- **Which template statics a unit sets up:** without `-frepo`, a template's
  static data member gets a static-init entry in every unit that
  instantiates a function using it. An inline member of a *plain* class
  counts even when nothing calls it: its body is compiled with the class, so
  every unit including the header sets up the static. When the original
  units each set up only the statics they use, the classes with those inline
  members were templates too (Nicktoons Unite, the particle page arrays in
  `include/game/ASplashParticles.h`: three classes became `TPagedArray<T, Size>`).

## Out-of-line inline members and vtables of a unit's classes (Unk7F1D3A94)

<!-- archive: L1058-L1058 -->
- The in-class (inline) virtual functions of several classes, and their implicit destructors, are emitted after all the out-of-line functions, class by class in the order the classes are defined; the vtables come out in the reverse order. A string returned by an in-class function is written to `.rodata` when the class is parsed (before the strings of the out-of-line functions), even though the code comes last.

<!-- archive: L1059-L1059 -->
- A dtk `.rodata` label can swallow the start of the next unit's data: `lbl_80099C80` held the end of a neighbour and `"bad_alloc"` of the next unit, so the unit's real range starts at its `"bad_alloc"` and not at the first string. The string is 8-aligned only when the unit has 8-aligned data (doubles, vtables); a unit with only 4-aligned data starts at a 4-aligned `"bad_alloc"` (game/AMemoryPools.cpp at 0x80042F34). Check `0x6261645F` words before trusting a range start; a start with the wrong alignment shifts every 8-aligned vtable.

<!-- archive: L1060-L1060 -->
- A class that derives from `TSingleton<T>` has the 4 empty-base bytes at 0 and its constructor stores the singleton before it writes the vtable pointer (so a plain `ms_pSingleton = this` in the body is the wrong shape).

<!-- archive: L1061-L1061 -->
- `TVector4::Negate3()` for a flipped direction and `T2GUIElement::SetFlag(flag, bool)` (the shared store with `cmpwi 1`) are what the original code used; a test written as a value first (`TBOOL b = TTRUE; if (x == 1) b = TFALSE; if (b) ...`) makes ProDG keep the pointer induction and drop the counter.

<!-- archive: L1062-L1062 -->
- **A class whose first base is `TNodeList<T>::TNode` stores `this+4`, `this+8`, then 0 at `this+0` (before the member constructors).** That is the order the effect slot `APowerupEffect`'s constructor has; hand-written `m_pNext(this), ...` initialisers come out in declaration order instead.

<!-- archive: L1063-L1063 -->
- **A `switch` with only a few case nodes is a linear chain of range tests; with enough nodes GCC builds a compare tree** (`cmpwi 5; beq; bgt ...`). An empty `case 0: break;` is a node: the 12-case start function of `APowerupEffect` needs it to get the original's tree, and `case 0: break; case 1 ... 3: ...; case 4 ... 11: ...` gives `cmpwi 3; bgt; cmpwi 1; bge A; b end; cmpwi 11; bgt end; b B`.

<!-- archive: L1064-L1064 -->
- **A static `const float` array walked by a loop is one `.sdata2` object** (`li r5, sym@sda21` then `addi r5,r5,4` and a compare with `sym+4`): a loop that reads two constants through a pointer means an array, not two literals. Give it a global name with `__asm__("lbl_...")` and make its symbol the full array size.

<!-- archive: L1065-L1065 -->
- **A loop that tests `x != 0` on an invariant (`a_rModel.Length() != 0`) is unswitched** into two loops; the null assignment of a `TRef` in the else loop then reuses the saved condition register (`mfcr`/`mtcrf`) for its increment test. The same function with the test as the loop's first statement is not unswitched.

<!-- archive: L1066-L1067 -->
- **Named locals and operator temporaries share stack slots in a fixed order:** `TVector4 vA = X * a;` allocates `vA` first and the call's return temporary second, and a later `TVector4 vB = Y * b;` takes the first temporary's freed slot for `vB`. A local assigned later (`vSum = vA + vB;` declared before) is allocated at its declaration, which is how the original has `vPosition` at 0x8 and `vAround` at 0x18 below the temporaries.

## Findings from the near-miss pass (TViewport, GetHitVertices, sound banks)

<!-- archive: L1838-L1838 -->
- **An inline virtual used by another unit's vtable means `#pragma interface`:** if a derived class's vtable in unit B points at a base class's inline function (or compiler-written destructor) whose global copy is in unit A, the base class's header had `#pragma interface` and unit A `#pragma implementation`. Without it, A's copies are local and B can't link to them (game/AUpgradePanel.cpp).

## Findings from the platform units (APropPlatform)

<!-- archive: L2081-L2081 -->
- **Base call in the `else`:** an override whose original tests `!= N` with `bne` to a base-class call at the end of the function is `if (x == N) { ... } else Base::F();`; an early `if (x != N) { Base::F(); return; }` puts the base call first.


## Findings from TRenderInterface

- **A chosen template instance after the class's inline virtual functions:**
  out-of-line inline functions (including `-frepo` instances that are
  inline) come out in the order their bodies were first compiled. When the
  original writes `TNodeTree<TResource>::DeleteRecurse` after
  `TRenderInterface`'s inline virtuals, the first inline body that uses it
  (`~TResourceTree`, through `~TNodeTree` and `DeleteAll`) was compiled after
  the `TRenderInterface` class: declare that destructor in its class and
  define it `inline` after `TRenderInterface`. Defined in its own class
  (parsed first), it puts `DeleteRecurse` ahead of the virtuals. Leaving the
  destructor implicit also moves `DeleteRecurse`, but writes an
  out-of-line `_._13TResourceTree` the original lacks.

## Duplicate entity-search callback vtables

- APlayerEntity's search callbacks (`_vt.15ASnapToCallback`,
  `_vt.21AEnemyInRangeCallback`, 0x18 bytes, one `Unk1` slot) have unreferenced
  second copies in other units' `.rodata`: APropPickupable (+0x138),
  Unk7F1617F0 (+0x760) and AWeaponShrinkGun (0x8008E198, merged by dtk into
  `lbl_8008E190`). AWeaponShrinkGun's own code loads APlayerEntity's copy,
  so the copies were global and resolved to the first in link order: the
  pattern of a second template vtable copy (see above), which suggests the
  callbacks are instances of one class template. Our compiles emit no copy
  (the classes are plain classes), so each of these units' pools is 0x18
  short from that point on. Not changed yet: it needs a template whose
  mangled vtable name the repository replay can emit in each unit.
  Declaring `Unk1` `inline` in the shared header without a body (so the
  class has no key function) does put a copy at APropPickupable+0x138, but
  as a local symbol that the unit's own code then loads, and the slot of
  APropInteractable's callback copy (`AThrownPropFunctor`, next to it in the same
  pool) still points at Unk7F1617F0's destructor although callers inline it.
  Only a template instance (repository-chosen vtable, inline members kept
  external by `-fno-implicit-inline-templates`) gives both. The units
  already count all their other matching functions, so only the three static
  initialisers are at stake.

## Small virtuals after the static initialiser

- **The unit's last functions are small virtual overrides placed after
  `__static_initialization_and_destruction_0`:** they were `inline`
  definitions. ProDG emits an inline that a vtable needs after the unit's
  static initialiser, in the order they are defined. Define them `inline`
  at the end of the `.cpp` (out-of-class definitions work) instead of as
  ordinary member functions (APropWater: five getters at the end).
- **A non-virtual function after the static initialiser that one earlier
  function calls with `bl`:** it is an `inline` defined in the `.cpp`
  after its caller. An inline whose body is not yet compiled when a call to
  it is expanded stays a call (GCC 2.95 integrates only functions whose RTL
  already exists), and the out-of-line copy is then emitted at the end. A
  body seen earlier (in-class, out of class in the header, or the implicit
  destructor) is integrated into the caller instead. The inlines after the
  static initialiser come out in the order their bodies were compiled
  (`saved_inlines` in `cp/decl2.c`), so the vtable functions that follow it
  must be defined after it too (TGUIStyle: `inline
  TGUIStyleState::~TGUIStyleState()` called from `~TGUIStyle`, then
  `TGUIStyleParameterSpec`'s five virtuals, all at the end of the `.cpp`).

## A base class that is not at offset 0 (AEnemy's ANTCharEntity at 0x10)

- **The original computes `addi rX,this,0x10` and reads members as
  `0xD0(rX)` where we read `0xE0(this)`:** it keeps `this` converted to the
  base in a register. A plain member access (`m_pAnimD0`, `m_iUnk24`) or
  `static_cast<Base *>(this)->m` folds the offset into one displacement;
  a local `ANTCharEntity *pSelf = this;` used for those accesses and for
  the base's calls (`pSelf->GetFacing()`) gives the original's register.
- **`addi r9,this,0x10` then `mr rN,r9`:** the conversion was computed for
  an earlier use (an implicit call such as `GetFacing()`, or an inline
  base method such as `GetAnimatable()`), and the local base pointer is
  declared after it; CSE turns the local into a copy.
- **A second copy of `this + 0x10` live only in one branch:** that branch
  declares its own base pointer (`ANTCharEntity *pChar = this;`), and the
  other code uses implicit calls (AJellyFishHarvester `Reset`).
- Found on AJellyFishHarvester (`Reset` matched; `ReleaseLast`,
  `AimCannon`) and AGoddardISD (`UpdateAttack`, `FireAtTarget`,
  `HandleMessage`).
- **Hand-written vector classes whose functions sit among a template's
  instances were template instances too.** Under `-frepo` the chosen
  template functions come after the unit's ordinary functions in the order
  the unit first needed them, across all instances (a local vector's
  destructor counts as needed where the local is declared). In
  APropTravelator (`game/APropTravelator.cpp`) the original's tail runs
  `Clear<Entry>`, `Clear<const TClass *>`, `Clear<TVector4>`,
  `PushBack<TVector4>`, `Size<TVector4>`, `PushBack<const TClass *>`,
  `Size<Entry>`, ... `Size<const TClass *>`, and its `.rodata` starts with
  the TVector4 vector's vtable. Two classes written per element type
  (`TUnk7F1537D0Vector`, `TUnk7F1538B0Vector`, members defined in the
  `.cpp`) gave every instruction but put their functions in source order
  and the `const TClass *` instance's after them, so the unit couldn't
  link. Declaring the members `T2DynamicVector<ATravelatorEntry>` and
  the local `T2DynamicVector<TVector4>` (the entry got a copy constructor
  for `PushBack`'s placement new) gave the original's function order and
  vtable order at once, and the unit linked. When `tools/fnorder.py` shows
  template instances interleaved with hand-written members, try the
  template.
- **A small function just before a unit's static initialiser that another
  unit calls** is a template instance too: `-frepo` gave it to the first
  unit and the others call that copy. TGUIScreen's focus path and
  TGUIWidget's two ancestor stacks are one class template
  (`TCountedStack<TGUIWidget *, 32>`, members defined outside the class):
  `Push`, `IsEmpty` and `Pop` sit before TGUIScreen's initialiser,
  `Count`, `At` and `Top` before TGUIWidget's, and TGUIWidget's `Top`
  calls TGUIScreen's `IsEmpty`. Written as free functions and a struct
  with members, they came out in source order and TGUIWidget could not
  link.

## Findings of 2026-12-24 (the last near misses)

- **Use the engine's own template, not a stand-in with the same fields.**
  AEntityHash's cells were a hand-written class with `TNodeList`'s layout and its
  ref pool a copy of `T2ObjectPool`. With `TNodeList<AEntityHashRef>` and
  `T2ObjectPool<AEntityHashRef, 1024>` the constructor matched at once and the two
  queries went from 72 and 128 differing to 19 and 0; before that they seemed to
  need a compiled-out call. The template's nested inlines change instruction
  counts, stack slots and GCSE's numbering. Before parking a function, check that
  every list, pool, map and array it touches is the real class.
- **To move a class's inline members before another class's destructor at the end
  of a unit,** define them (`inline T C::F() {...}` in the .cpp) before the
  `#include` of the other class's header: saved inlines are written in the order
  they are read (APropInteractable's before AThrownPropFunctor's).
