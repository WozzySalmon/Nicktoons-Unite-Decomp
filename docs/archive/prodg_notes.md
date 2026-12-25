# ProDG (GCC 2.95) C++ codegen and linker notes

Durable compiler, ABI, and linker rules for SN Systems ProDG (`ngccc` / `ngcld`,
GCC 2.95) collected while decompiling Nicktoons Unite! (`GNOE78`).

See [`compiler.md`](compiler.md) for toolchain versions and flags,
[`toshi_engine.md`](toshi_engine.md) for Toshi engine conventions, and
[`unit_notes.md`](unit_notes.md) for per-unit findings (grep by unit/class/symbol).

## Contents

- [Class layout, vtables, and mangling](#class-layout-vtables-and-mangling)
- [Constructors, destructors, and by-value ABI](#constructors-destructors-and-by-value-abi)
- [Inlines, `.rodata`, and `TSTRIPPED`](#inlines-rodata-and-tstripped)
- [Templates (`-frepo`)](#templates--frepo)
- [Codegen, scheduling, and matching idioms](#codegen-scheduling-and-matching-idioms)
- [GUI classes (units 0x7F2ABEBC-0x7F2AF4A0)](#gui-classes-units-0x7f2abebc-0x7f2af4a0)
- [Linker (`ngcld`), small data, and toolchain quirks](#linker-ngcld-small-data-and-toolchain-quirks)
- [Naming discipline and C library (`newlib`)](#naming-discipline-and-c-library-newlib)
- [A float constant used several times in a constructor](#a-float-constant-used-several-times-in-a-constructor)
- [Findings from the walk-bar and TGUIElement units](#findings-from-the-walk-bar-and-tguielement-units)
- [Out-of-line inline members and vtables of a unit's classes (Unk7F1D3A94)](#out-of-line-inline-members-and-vtables-of-a-units-classes-unk7f1d3a94)
- [Source files merged in one unit, and which headers a file includes](#source-files-merged-in-one-unit-and-which-headers-a-file-includes)
- [Findings from the camera controller unit (Init)](#findings-from-the-camera-controller-unit-unk7f06fac0)
- [Idioms found in the Unk7F21863C pieces](#idioms-found-in-the-unk7f21863c-pieces)
- [Switch on an unsigned value, struct copy forms, and statement-order hill climbs (particle units)](#switch-on-an-unsigned-value-struct-copy-forms-and-statement-order-hill-climbs-particle-units)
- [Findings from the named animation unit (Unk7F022DFC / ANamedAnimation)](#findings-from-the-named-animation-unit-unk7f022dfc-anamedanimation)
- [The game's operator delete and include order](#the-games-operator-delete-and-include-order)
- [Addends written into data words](#addends-written-into-data-words)
- [Findings from the GUI system unit (AGUISystem)](#findings-from-the-gui-system-unit-aguisystem)
- [Findings from ATimmy](#findings-from-atimmy)
- [Findings from AGhost](#findings-from-aghost)
- [Findings from ASSeqController](#findings-from-asseqcontroller)
- [Findings from AMiniFleabot](#findings-from-aminifleabot)
- [Findings from AEnemy](#findings-from-aenemy)
- [Findings from AEnemyBehaviour](#findings-from-aenemybehaviour)
- [Findings from ACalamitous](#findings-from-acalamitous)
- [Findings from ACrocker, APlankton, APropDoor and the prop units](#findings-from-acrocker-aplankton-apropdoor-and-the-prop-units)
- [Unit boundaries, `.sdata` sizes and string alignment](#unit-boundaries-sdata-sizes-and-string-alignment)
- [Findings from the shield, weapon and GUI units](#findings-from-the-shield-weapon-and-gui-units)
- [Findings from the ghost units and AFairy](#findings-from-the-ghost-units-and-afairy)
- [Findings from the bomb projectile units](#findings-from-the-bomb-projectile-units)
- [Findings from the projectile, pickup and weapon units (second round)](#findings-from-the-projectile-pickup-and-weapon-units-second-round)
- [Findings from the hidden-file splits (AFriendEntity, AAnimationBreakpoint, AFadeTransitionState)](#findings-from-the-hidden-file-splits-afriendentity-aanimationbreakpoint-afadetransitionstate)
- [Findings from the near-miss pass (TViewport, GetHitVertices, sound banks)](#findings-from-the-near-miss-pass-tviewport-unk7f067cf8-sound-banks)
- [Findings from AAISteer::AttemptSteer (stack slots of vector temporaries)](#findings-from-aaisteerattemptsteer-stack-slots-of-vector-temporaries)
- [Findings from the platform units (APropPlatform)](#findings-from-the-platform-units-apropplatform)
- [A small struct with a destructor gets 8-byte stack slots](#a-small-struct-with-a-destructor-gets-8-byte-stack-slots)
- [Findings from AWalkerShield, AWeaponShrinkGun and APhaseSoldierSummon](#findings-from-awalkershield-aweaponshrinkgun-and-aphasesoldiersummon)
- [An int constant converted to float at run time](#an-int-constant-converted-to-float-at-run-time)
- [Default stores a struct's constructor leaves behind](#default-stores-a-structs-constructor-leaves-behind)
- [An inline helper's pointer parameters keep a local's address in a register](#an-inline-helpers-pointer-parameters-keep-a-locals-address-in-a-register)
- [A float constant kept in a saved register from the top of a function](#a-float-constant-kept-in-a-saved-register-from-the-top-of-a-function)
- [An array element type's empty constructor and destructor show in the code](#an-array-element-types-empty-constructor-and-destructor-show-in-the-code)
- [Struct copies into locals, and loop counters](#struct-copies-into-locals-and-loop-counters)
- [Findings from APhaseSoldier and ACamera's HUD elements](#findings-from-aphasesoldier-and-acameras-hud-elements)
- [Findings from AGhostSchedule and AGhostRatSchedule](#findings-from-aghostschedule-and-aghostratschedule)
  - [Findings from the behaviour units (AGiantClam, AFleabotBoss, AWalker, ACrocker, AZombie)](#findings-from-the-behaviour-units-agiantclam-afleabotboss-awalker-acrocker-azombie)
  - [Findings from AEnemySchedule (schedule slots 16 and 17)](#findings-from-aenemyschedule-schedule-slots-16-and-17)
  - [Findings from ACrockerBehaviour, AAIDefaultSchedules and APlayerSchedule](#findings-from-acrockerbehaviour-aaidefaultschedules-and-aplayerschedule)
- [A global read as a struct member is not moved above a pointer store](#a-global-read-as-a-struct-member-is-not-moved-above-a-pointer-store)
- [An inline function's strings are written where it is defined](#an-inline-functions-strings-are-written-where-it-is-defined)
- [Fixing `.rodata` when a fully matched unit won't link](#fixing-rodata-when-a-fully-matched-unit-wont-link)
- [Neighbouring case labels become a range test](#neighbouring-case-labels-become-a-range-test)

## Class layout, vtables, and mangling

- **Vtable pointer placement:** GCC 2.95 places the vtable pointer *after* all
  data members of the first class in the hierarchy that introduces virtual
  functions (e.g. `TApplication` has 6 words, so its vptr sits at `0x18`), not
  at offset 0. A vptr at 0 means that base class has no data; a vptr at `0x1C`
  in a `0x30`-byte object means `0x1C` bytes of base data before it. The offset
  shows up in every virtual call and virtual `delete` (`lwz r9, 0xNN(rX)`).
- **Vtable entries:** Each entry is 8 bytes (`{short delta; short index; void *pfn}`),
  with an empty slot 0 (RTTI off) and an empty closing entry after the last
  slot, so a vtable is `8 * (slots + 2)` bytes (a class whose only virtual is
  its destructor has a 0x18-byte vtable; an 8-byte zero after the last
  function is that closing entry, not a null slot). Dump original vtables from
  `build/GNOE78/asm/auto_05_*_rodata.s` and declare every virtual function in
  order so the vtable layout and destructor slot match.
- **Mangling (GCC 2.95 old ABI):**
  - Constructor: `__12AApplication`
  - Destructor: `_._12AApplication`
  - Vtable: `_vt.12AApplication`
  - Member function: `Name__12AApplicationFv` (`C` before class length for `const`, e.g. `GetClass__C7TObjectFv`)
  - Free function: `Name__Fv`
- **No key method:** A class whose virtual functions are all inline (no
  out-of-line virtual "key method") has no home unit: its vtable is emitted as
  a local copy wherever used, and its inline constructors aren't emitted out of
  line. (A class using `TDEFINE_CLASS` defines `GetClass` out of line, so
  `GetClass` is its key method.)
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

## Constructors, destructors, and by-value ABI

- **A destructor that loads 0 into a saved register before its first call**
  (`li r30,0` ... calls ... `stw r30,singleton@sda21`) runs member
  destructors before the base's `ms_pSingleton = TNULL`: list members that
  clear themselves (`T2SList`, `~T2SList() { Clear(); }`), not `Clear()`
  calls written in the body (those leave `li r0,0` next to the store).
  (game/Unk7F055728.cpp `_._18AStaticMeshManager`, game/Unk7F037D6C.cpp.)
- **Constructors return `this`:** `m_p = new T; if (!m_p->Init()) return;`
  reuses `r3`. So an out-of-line function that fills an object but ends with
  `r3` clobbered by a call (no `mr r3, rThis` before `blr`), or that assigns a
  member with `operator=` instead of constructing it, is a method, not a
  constructor (AWeaponPhaseShift's `fn_7F1948BC`, once misnamed
  `__11AWeaponSlotiPCciii`).
- **One destruction loop per member array:** a class with `T m_a[4]; T m_b[4];`
  destroys them with two loops, each guarded by an `addic.` null test of the
  array's address; `T m_a[4][4]` gives one flat loop over all sixteen. Four
  loops of four in the original (and four construction loops counting down
  from 3) mean four separate array members (AWeaponPhaseShift's
  `AWeaponSet`).
- **Member initialisation order:** Members are initialised in declaration order;
  write them in the initialiser list (one member per word, not as an array loop).
- **Stores through `this+N` mean a sub-object with its own constructor:** when a
  constructor computes `addi rX, r31, N` once and reaches several fields as
  `off(rX)` (instead of `off+N(r31)`), and a later member array's constructor
  loop runs after those stores, the fields are a nested struct whose inline
  constructor does the work. Member initialisers or body assignments on flat
  fields address them from `this` and build the array first.
- **A destructor that stores only its base's vtables:** when an inline base
  destructor follows the derived destructor's own vtable stores with no call
  in between, ProDG deletes the derived stores as dead (same address, stored
  again). An empty derived destructor then compiles to a byte copy of the base
  destructor: it stores the *base's* vtables and calls the grandparent's
  destructor. A function in class D's vtable that writes another class's
  vtables is this case: give D a data-less base with an inline destructor
  (APropPickupable and APropInteractable share `ACarryableProp`).
- **Member arrays of a class with a destructor:** the outer loop that builds a
  2-D member array ends with `cmpwi rN, -1; bne` when the element class has a
  destructor as well as a constructor (with only a constructor it ends
  `mr. rN, rM; bge`). The containing class's destructor then destroys the
  array in GCC's own loop, starting with a null test on the array's address
  (`addic. r0, rThis, off; beq`), and walks it backwards.
- **An interface base that declares no destructor:** when the derived class
  declares the only (inline) virtual destructor, the base's implicit
  destructor is trivial: the derived destructor stores only its own vtable,
  never calls a base destructor, and the destructor is the last vtable slot.
  Declaring `virtual ~Base()` in the base adds a base-destructor call instead.
- **Derived constructors and base vtable stores:** A derived constructor stores
  the base vtable, then its own. GCC eliminates the first store as dead unless
  a memory read occurs between them (e.g. a base constructor loading a float
  constant like `m_fFrequency(1.0f)` keeps it; an empty base constructor does
  not). Two vtable stores in a row in the original mean the base constructor
  does work after its vtable store — put that work in the base constructor, not
  the derived body.
- **Destructor in-charge flag:** Destructors take a hidden flag (`2` = destroy
  only, `3` = destroy and free). `delete p;` on a class with a destructor
  compiles to `if (p) p->~T(3)`.
- **`if (p) delete p;` is not the same code as `delete p;`:** the extra test
  is merged away, but it still changes what the compiler remembers across the
  join: after `m_p->RemoveFromParent(); delete m_p;` the 0 stored by the next
  `RemoveFromParent` is reused from a saved register, while the `if (m_p)`
  form loads it again with `li r0,0` (one extra instruction).
  `AGUIMenu`'s destructor needs the plain form for its last two members
  and the `if` form for the members before them.
- **Member object vs base class (destructor and constructor shape):** a class
  whose destructor calls another class's destructor with the constant `2`, then
  frees itself (`andi. r0, flag, 1; TFree`), and whose constructor stores its
  own vtable pointer *before* calling the other class's constructor, holds
  that class as a *member*; with a *base* class GCC passes the in-charge flag
  on and stores the vtable after the base constructor.
- **Inline vs implicit destructors:** `virtual ~T() {}` stores its own vtable
  pointer and calls the base destructor with the in-charge flag; an implicit
  destructor does not store its own vtable pointer (though an inlined base
  destructor still stores the base's).
- **Implicit destructor of a member's class is called, not inlined:** a member
  whose class derives from a template with an inline destructor
  (`class TResourceTree : public TNodeTree<TResource> {}`) gets an implicit
  destructor that GCC writes out of line (`_._13TResourceTree`) and calls from
  the owner's destructor. Writing `~TResourceTree() {}` inlines the whole
  `DeleteAll` loop into the owner's destructor, as the original does
  (`TRenderInterface::~TRenderInterface`).
- **Copy constructors with default arguments:** `T(const T &, T2Allocator * = TNULL)`
  counts as the copy constructor: returning `T` by value calls it
  (`fn(ret, &local, 0)`), not a bitwise copy. Default arguments matter.
- **By-value class parameters:** A class passed by value (such as `TPString8`)
  is constructed by the caller in the caller's stack frame, passed by address,
  and destroyed by the callee (caller emits no destructor after the call;
  callee ends with the parameter's destructor). Write such parameters by value,
  not as references to hand-made holders.
- **Temporaries vs scoped locals:** A temporary with a destructor
  (`F(TPString8(...))`) keeps its own stack slot until the function ends. One
  stack slot reused across several objects means named locals in separate `{ }`
  blocks.
- **File-scope objects:** A file-scope object (`AApplication g_oTheApp;`) makes
  GCC emit `__static_initialization_and_destruction_0` and
  `_GLOBAL_.I.<first_global_symbol>` / `_GLOBAL_.D.<first_global_symbol>`.
- **`__asm__` labels on destructors:** Never put `__asm__("fn_...")` on a
  destructor. On a non-virtual destructor ProDG silently drops destructor calls
  (`delete p` only frees, locals aren't destroyed); on a virtual destructor,
  derived classes and classes holding it as a member fail to compile.
- **Member arrays of a class with a constructor:** `T m_a[4];` is built and
  destroyed in a counted loop. Four calls in a row in the original (one per
  table at fixed offsets) mean four separate members.
- **A hand-written fill loop is often an inlined constructor:** an array whose
  element type has an inline constructor is filled by a count-down loop
  (`li rN,count; mtctr; ...; bdnz`, the same as `for (i = N; i != 0; --i, ++p)`).
  If several units fill a local's array with the same constant values before
  using it, give the element type (and the holder) a constructor instead of
  writing the loop. Units that only matched with a pointer alias to the local
  (`T *p = &oLocal;`) often match without it once the constructor is real
  (ACollisionHitRecord / ACollisionHitList in 34 game units).
- **`delete[]` in an inline function:** A `delete[]` of a class array inside an
  inline member function in a header makes ProDG emit an out-of-line
  `operator delete[]` (`__builtin_vec_delete`, 0x20 bytes) in every unit that
  uses it. The same code written in the calling function emits nothing extra.
  The original linker would have dropped such an unused copy, so either form
  can be the original's (`TOrderTable`'s destructor uses the second).
- **Class `operator new`/`delete` that call a free function:** With the class's
  vtable in the unit, `-fno-weak` emits out-of-line copies of inline
  `operator new`/`delete` even though every call is inlined; the original
  linker dropped them. Declare them `TSTRIPPED` in the class and define them
  inline after it (the GUI classes and `TGUINew`/`TGUIDelete`).

## Inlines, `.rodata`, and `TSTRIPPED`

- **Out-of-line emission under `-fno-weak`:** In the unit that emits a class's
  vtable, GCC (`-fno-weak`) emits an out-of-line copy of *every* inline member
  function of that class, called or not, even when all call sites are inlined.
- **Dead-stripped functions and `TSTRIPPED`:** The retail binary was linked with
  SN `ngcld`'s `--strip-unused`, which removed uncalled functions while leaving
  their strings and float constants in `.rodata` (we cannot enable
  `--strip-unused` globally because it alters the rest of the binary).
  - GCC writes strings from *every* inline function it parses into `.rodata`
    even if never emitted, but float constants are only emitted for compiled
    code (deduplicated per function, in order of first use; floats of stripped
    inline functions appear after the static initialiser's).
  - **A constant pooled before its first visible use** (a function that
    matches but whose pool has, say, 0.9 before 255 although 255 is read
    first) comes from a `const TFLOAT` local declared earlier: its
    initialisation pools the constant at the declaration, the uses are
    folded to the same slot, and the code doesn't change. Declare the
    local where the original's slot order puts it (`AWeaponUpgradeList::Tick`:
    `fPulseBase = 0.9f` at the top, `fZero = 0.0f` before the selection
    test; `ProcessCommand`: `fDelay = 0.5f` at the top of its case). A
    non-`const` local changes the code; try a few positions with
    `fncmp --variants`.
  - **A constant pooled in the middle of a call's arguments** (between two
    argument constants, but read only later) comes from an inline function
    that took it as an argument and dropped it: integrate copies a constant
    argument into a pseudo, which pools it at that point, and the unused
    copy (or a compare of two constants) folds away, leaving the code
    unchanged. A `const` local can't sit inside an expression, and a
    precomputed argument moves its load above earlier calls
    (game/GCSaveLoadState.cpp, `MenuWidth(fWidth - 150.0f, 0.0f)`).
  - Declare dead-stripped functions with `TSTRIPPED` (`include/toshi/Defines.h`),
    which places them in `.stripped` so `tools/project.py` drops the code while
    preserving their `.rodata` constants in place.
  - For a class member, declare `TSTRIPPED` inside the class and define it
    `inline` *after* the class (the attribute is ignored on an in-class
    definition). If other units include the header, define the stripped inline
    in the owning `.cpp` instead so its strings don't leak into other units.
  - If a class's create functions zero members inline without leaving float
    constants in `.rodata`, the class had no constructor of its own: wrap the
    zeroed members in a small helper struct with an inline constructor (no
    vtable, so nothing is emitted out of line).
- **No orphan float constants from constructors:** an explicit constructor
  that sets float defaults (even `TSTRIPPED`) leaves its constants in `.rodata`
  and its code in the object. If the original's `.rodata` has none, give the
  class no constructor of its own and put the defaults in small member structs
  with inline constructors (no vtable): the implicit constructors are inlined
  into the create and Clone functions and nothing is emitted out of line. A
  member struct's constructor and copy constructor also fix the copy order.
  Two members of one struct fold into plain `this+offset` accesses; a
  base-class struct (multiple inheritance) or one struct holding all four does
  not (it adds `addi rX,r30,4`).
- **Inline function order:** members defined inside a class are emitted
  together per class (destructor, then the others in declaration order) after
  the static initialiser. Defining them `inline` after the class puts all the
  destructors first.
- **Inline evaluation order:** Inline functions evaluate their arguments before
  their body, so an argument expression can execute before calls inside the
  inlined body. Default arguments of an inline constructor are likewise
  evaluated at the call site before the inlined body (their constants load
  before a base constructor call and stay in `f30`/`f31` across it).
- **Order of data and strings in a unit:** functions and namespace-scope
  globals with external linkage (non-`const`, or `extern const`) are written as
  they are parsed, each one's strings just before it. `static` and plain
  namespace-scope `const` objects (internal linkage) wait until the end of the
  unit. There GCC writes first the ones compiled code refers to, in declaration
  order, then on a second pass the ones only those objects point to, again in
  declaration order. So a `static const` table that functions use comes before
  the smaller tables it points to, even though they are declared above it.
  Literals are shared within a unit: a string already written is not written
  again. Internal-linkage objects of 8 bytes or less go to `.sdata2`
  (`game/ALevelTable.cpp`, the level table).
- **`stdarg.h`:** `include/stdarg.h` implements `va_start` as a struct copy,
  which ProDG inlines; GCC's bundled header uses `__builtin_memcpy`, which
  ProDG turns into a `memcpy` call.

- **An inline function is inlined only into code compiled after it.** In-class
  inline bodies are compiled in the order they are defined: an inline member
  that calls one defined later in the class gets a real `bl` (and an
  out-of-line copy). `TFileLexerUTF8::Token::IsStringType` is defined before
  `~Token` for this reason.

## Templates (`-frepo`)

- Under `-frepo`, each template function exists once in the binary, as a global
  function in the first unit in link order that *offers* it (any unit whose
  compiled code uses it, even in a never-emitted inline function — e.g.
  `AApplication` holds 21 copies its own code never calls).
- Emitted template instances sit after the unit's ordinary functions and before
  its static initialiser and its classes' inline virtual functions.
- `tools/prodg_cc.py` replays the link step by emitting exactly the offered
  instances whose mangled name appears within the unit's ranges in
  `symbols.txt`. `tools/fncmp.py` also emits the target function so you can
  verify it before renaming.
- **A template's virtual functions need the unit's `.rodata` range.** A
  template class's vtable is an instance too: `prodg_cc.py` emits it only
  when its name lies in the unit's ranges, and the virtual functions only
  the vtable uses come with it. A unit with only a code range in
  `splits.txt` builds those functions as missing (`fncmp` maps them to
  something else) even though their names are in `symbols.txt`. Giving
  `game/Unk7F037D6C.cpp` its `.rodata` range (from the previous unit's end
  to the next `"bad_alloc"`, splitting the label that crossed it) emitted
  its four object pools' 33 methods, all matching.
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
- **A small class's functions sitting among the template instances (after
  `Begin`/`End`, before the static initialiser) were template members.**
  Neither non-inline functions (written in place) nor `inline` ones
  (written after the static initialiser) land there. Make the class a
  template, give the symbols the template names (so `prodg_cc.py` emits
  them), and define the members after their callers in the `.cpp` if the
  original calls them rather than inlining them (APlayerSchedule's
  `ASeeSawPartnerList<ANTWorldEntity *, 4>`). A `const T &` parameter is a hint.
- **A unit calling its own unnamed copy of a template function means another
  template argument.** Under `-frepo` there is one copy per instance, so when a
  unit calls a local `fn_` that is byte-identical to an already-named
  `T2DynamicVector<A *>::Begin` elsewhere, its container holds some other type
  (often a base class of `A` at offset 0). ASSeqController's actor vector is
  `T2DynamicVector<ASSeqActor *>`, not `<ANTWorldEntity *>`.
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
- **Mangling adds `_` after a class name that ends in a digit** when another
  name follows it directly: `Erase__t15T2DynamicVector1ZP10ASSeqActorGQ2t15T2DynamicVector1ZP10ASSeqActor8Iterator`.
  Check the object's symbol table (`powerpc-eabi-nm`) before renaming.
- Define template member functions *outside* the class body in `include/toshi/`
  (if defined inside, they emit after the static initialiser). A tiny getter
  (`lwz r3, 8(r3); blr`) matches many templates, so identify the element type
  from callers before naming it.

## Codegen, scheduling, and matching idioms

- **`const` on an extern float moves its load:** the scheduler places a load
  of an `extern const TFLOAT` differently from the same load of a non-const
  `extern TFLOAT`. In AShieldVlad::Raise the non-const declaration
  hoisted the `lfs` above an unrelated store; `const` put it after the store,
  as in the original. When an sdata2 float load is one slot off, try the
  other qualifier.

- **`lwzx rIndex, rBase` vs `lwzx rBase, rIndex`:** indexing an array member
  (`p->m_aItems[i]`) builds base + index, so the indexed load lists the base
  first. Indexing a pointer variable (`TINT *aItems = p->m_aItems;
  aItems[i]`) lists the scaled index first. Declare the pointer where it is
  used (inside the loop or branch) so it doesn't take a register for the
  whole function (ASoundManager `UpdateStreamCue`).
- **`p[n + 1]` directly vs through an inline accessor:** `p->m_pValues[n +
  1]` written out is distributed by the front end (`p + n*8 + 8`), so the
  loop keeps one `n*8` induction register and reaches the second element
  with `lwzu r,8(rX)`. Through an inline `GetValue(n + 1)`, `n + 1` is a
  value of its own that CSE merges with the loop's `n++` (`mr rN,rTmp`), and
  the offset is recomputed with `slwi` (ASoundManager's sound parser).
- **Element pointer before the value:** `T *p = &vec[0]; f = <value>;
  p[n].x = f;` loads the elements pointer first and adds the offset after the
  value; `vec[n].x = <value>;` computes the whole address first, and `f =
  <value>; vec[n].x = f;` loads the pointer after the value (the sound
  parser's float arrays).
- **Duplicate branch bodies are merged:** `if (s == -1) X; else if (s == -2)
  Y; else if (s == -3) X;` compiles to one copy of X that the `-1` test
  jumps into (cross-jumping), keeping the tests in source order. A `switch`
  with the same cases builds a compare tree instead.
- **Component stores through a pointer:** an inline helper with a reference
  parameter (`void F(TVector3 &a_rOut, const TVector4 &a_rcIn)`) stores the
  components one by one through a pointer register (x folded into the
  frame offset). Writing the same statements inline stores straight to the
  frame; a constructor call loads all components first.
- **An unused return value changes the order of constant arguments:** for
  `f(10, 1);` a callee declared `void` gives `li r3,10; li r4,1`, one that
  returns a value (ignored by the caller) gives `li r4,1; li r3,10`. Declare
  library functions with their real return type (FMOD's `FSOUND_SetReserved`
  and `FSOUND_SetPriority` return `signed char`; ASoundManager's constructor).
  Toshi's `TUtil::MemClear` returns `void *` here (memset's result, unlike
  OpenBarnyard's `void`): declared `void`, every `MemClear(&m_a, size)` call
  set up the address before the size, which kept seven constructors off.
- **Store scheduling:** ProDG's scheduler reorders independent stores, so source
  order doesn't always match emitted order (try permuting adjacent stores). A
  store overwritten later in the function is scheduled first — preserve
  "redundant" stores seen in the original.
- **One load for a group of member stores:** two stores through a pointer
  member (`m_pText->a = x; m_pText->b = y;`) reload the member between them
  (ProDG assumes an int or pointer store may change `this->m_pText`). When the
  original shares one `lwz` for the stores, write `T *p = m_pText; p->a = x;
  p->b = y;`. A later group after a call uses a *new* local (`pText2`): reusing
  the first one changes the register numbers, because the original reloads
  after the call. Menu code: `AGUIMenu::SetHint`.
- **A loop index in its own variable:** `for (TINT i = 0; ...)` per loop, not
  one `TINT i` shared by all loops, gives the original's register numbers for
  the index and the byte-offset induction variable (`r28`/`r29`).
- **`switch` over `if`/`else if` on small constants:** `cmpwi; beq; cmpwi; beq;
  b` is a `switch` (also when the cases leave a variable unassigned); `if`
  chains lay the blocks out differently (`AGUIMenuSlider::Step`).
- **Inline base-class constructor for member init order:** a non-polymorphic
  base with an inline constructor that has an init list makes its field stores
  come before the `TString16` members' constructors (`TUnk7F210220`).
- **Brute-force store order:** when a block of 4 to 6 independent stores differs
  only in order, try every permutation with `tools/fncmp.py -q` (24 to 720
  compiles). The match is often the natural order (`AGUIMenu::SetSubtitle`
  and `AGUIFader::SetPulseScale`: matrix stores in index order).
- **Cross-jumping (tail merging):** Identical exits are merged *after*
  scheduling, which schedules differently from a single shared exit. If the
  original jumps into the middle of a `delete p; return 0;` tail with odd
  instruction scheduling before the branch, write separate `if (...) { ...;
  delete p; return 0; }` exits rather than combining conditions. (`m2c` cannot
  show this.)
- **Cases that share one call in a block order fallthrough can't give:**
  when the original has a single call site reached from a case placed
  *before* another case (a `b` over it into the shared block) and from a
  case that jumps into the middle of that block, write labels (`goto check;`
  / `goto change;`). Three copies of the same `if (f()) g(a, 0); return;` tail
  are not cross-jumped into one (85 instructions against 69); the labels
  match exactly (AWalkerSchedule `UpdateTask`).
- **Booleans and bit tests:** `cmpwi; li rX, 1; bne; li rX, 0` comes from
  `!= 0` (for both `bool` and `TBOOL`). `clrlwi rX, rX, 31` keeps bit 0
  (`& 1`, e.g. `bool b = true; b &= f(); b &= g();`).
- **Unordered-aware float comparisons:** `cror un, eq, lt` (`so` in objdump)
  before a branch comes from `<=` (`if (!(a <= b))`), and `cror un, eq, gt`
  comes from `>=` (`if (!(a >= b))`). `a > b` / `a < b` compile differently.
- **Sums of products:** In `a * b + c * d`, GCC computes the *second*
  product first (`fmuls`) and folds the first into an `fmadds`. So the
  original's first `fmuls` names the second term: `fmuls x, m21, y` then
  `fmadds m11, x, ...` is written `m11 * x + m21 * y` (the natural order).
- **Order of independent statements:** When several outputs read the same
  inputs (matrix rotations, swaps), the order of the assignments decides the
  register allocation even though the scheduler interleaves them. Try
  alternating the statements of the two outputs (`m21 =`, `m31 =`, `m22 =`,
  `m32 =` ...) and loading swap pairs together (`f12 = m_f12; f21 = m_f21;`).
- **Results stored last:** When the original computes all of a vector
  result before storing any of it (stores bunched at the end), compute into
  locals first, then store: writing the members one by one makes GCC store
  each as soon as it is ready (it can't rule out aliasing with the input).
- **Loads before every store: an inline setter.** When the original loads
  all the values (members of `this`, a pointer reloaded after an earlier
  store) before the first of a group of stores through another pointer, the
  group was probably one inline call with those values as arguments: the
  arguments are evaluated before the body's stores. `pModel->SetUnk20(m_fA4)`
  instead of `pModel->m_vUnk20.Set(m_fA4, m_fA4, m_fA4, 1.0f)` matched
  AProjectileCrockerToyBlast::Unk05, and one `SetUp(owner, i84, pB0)` on the
  projectile matched both AWeaponFlareGun and AProjectileFlare.
- **`mr r9, r3` at the start:** A function returning `*this` (`T &f()`)
  copies `this` out of `r3` even if it never calls anything.
- **Switch trees and explicit cases:** cases that only `return` the default's
  value still count in GCC's balanced compare tree. A run of adjacent ones
  (`case A: case B: ... return TFALSE;`) becomes one range node that counts
  twice, which moves the split point; at a leaf whose lower bound is already
  known it is tested with a single `cmpwi` (PPropertyWriter::PutToken).
- **Case labels on `default:` are dropped:** `case 2: case 400: default:`
  compiles as if the cases were not there. When the original tests values
  whose branch lands in the default's code anyway (`cmpwi r29, -0x7d0;
  b .L_default`), those cases had their own body, identical to the
  default's; cross-jumping merges the two bodies afterwards, but the compares
  stay (the message box's `SetText` in game/AMessageBoxHudElement.cpp).
- **A member reloaded in a long `if` chain:** CSE follows a limited number of
  branches, so a chain of `if (m_pType == X) return ...;` tests reloads
  `m_pType` partway down. Writing a group as separate `if`s with the same
  return (`if (a) return TFALSE; if (b) return TFALSE;`, merged into one
  block later) instead of `if (a || b) return TFALSE;` gives the same code
  but a longer path, so the reload moves earlier (PPropertyValue::IsEmpty).
- **A constant 0 passed to an inline function:** the argument's zero is set up
  at the start of the inlined body (`li rN, 0`) and CSE then uses that
  register for every later `= 0` store in the caller (`stw rN` instead of
  `li r0, 0; stw r0`). If the original has the plain form, the shared code
  doesn't take a 0 argument (PPropertyValue's destructor and ChangeType).
- **Function-local statics:** `static T s;` with a destructor gives a guard
  word after the object in `.sbss` (`_.tmp_N.NNN`), and the first call
  registers the destructor with `atexit` through a local `__tcf_N` placed
  just before the function. Both data names keep the compiler's numbers.
  Those numbers come from a label counter that counts every label the unit
  compiles before the static, headers included, so a header change shifts
  them (PPropertyValue's `s_strEmpty.681` became `.708`). The build still
  matches, but `fncmp` reports `@@`/`??` on the static: rename it in
  `symbols.txt` to the number in the current object (`objdump -t`).
- **Float tests in `&&`/`||` chains:** a test that branches *to the body*
  uses its own sense (`a < b` gives `blt`, `a >= b` gives `cror un, eq, gt;
  bso`), but a test that branches *past the body* is the naive opposite
  (`a < b` gives `bge`, `a >= b` gives `cror so, eq, gt; bns`). To get `blt`
  (or `cror un, eq, gt; bso`) to the skip label, write the negation:
  `if (!(fHit < -eps || fHit >= fMax)) { ... } else ...` (TMath's
  `SweptSphereVsTriangle`). The block order of nested `if`/`else` follows
  the source.
- **`(a > b) * 2`:** `TBOOL b = a > c; i = b * 2;` gives `fcmpu cr7; mfcr;
  rlwinm rX, rX, 31, 30, 30`; `?:` with constants gives branches.
- **Constant tables of classes:** a `static const TVector4 t[] = {TVector4(...),
  ...}` is built by the static initialiser (the class has constructors). A
  table in `.rodata` is a float array (`static const TFLOAT t[8][4]`), cast to
  `const TVector4 *` where used. Nested `{TVector4(...), TVector4(...)}` rows
  in a 2D array of a class don't compile at all.
- **Arrays of local addresses:** `const T *ap[3] = {&a[0], &a[1], &a[2]};`
  is built in a temporary and copied; with static addresses it is loaded
  from `.rodata`. If the original stores each pointer right after filling
  its element, assign them one by one.
- **Float constants across calls:** A float literal used on both sides of a call
  is reloaded from `.rodata` each time; storing it in a local (`TFLOAT fOne = 1.0f;`)
  keeps it in a saved FP register (`f31`) across the call.
- **Comparison operand order & `?:` vs `if`:** `a > b` and `b < a` produce
  opposite `cmpw` operand orders. When a branch loads or calls something, an
  early `if (...) return ...;` can compile differently from `?:`, and vice versa
  (`return cond ? x : TFALSE;` vs `if` changes register allocation).
- **Pointer reloads:** Separate statements storing through a member or global
  pointer reload it (aliasing); caching in a local pointer or using an inline
  setter keeps it in a register.
- **Address arithmetic shape:** `(TUINT)p + size + 0xC` emits `add; addi`,
  whereas an inline returning `(void *)((TUINT)this + 0xC)` followed by `+ size`
  emits `addi; add` on the same register.
- **Two-case `switch` vs a balanced tree:** `switch (x) { case 0: ...; case 1:
  ...; }` compiles to `mr.; beq; cmpwi 1; beq`. The original's
  `cmpwi 1; beq; bgt; cmpwi 0; bne` came from a third, empty case
  (`case TSEEK_END: break;`, `toshi/TNativeFile_GC.cpp`).
- **Two answers with the same code:** `if (x == 0 || x == 1)` gives a range
  test (`cmplwi 1; bgt`) and `case 0: case 1:` a two-sided one (`cmpwi 1;
  bgt; cmpwi 0; blt`). The original's `cmpwi 0; beq A; cmpwi 1; bne end`
  with one body came from two cases each with its own copy of the body:
  cross-jumping merges them (`AQuestionDialogState::OnUpdate`, as in
  `AMainMenuDialogState::OnUpdate`).
- **Saved condition register (`mfcr` / `mtcrf 128`):** A pointer compared with
  0 once and tested again in a loop (`TThread *p = ...; while (...) { if (p ==
  TNULL) ... }`) keeps the comparison in a saved CR; a `TBOOL` local becomes
  `li 1` / `li 0` instead (`TNativeFile::ReadAligned`).
- **One local for two results:** When the original keeps two calls' results in
  the same saved register, declare one local at the top and assign it in both
  blocks (`TNativeFile::ReadFile`).
- **`add rD, rOffset, rBase`:** In `TOrderTable::TakePacketMemory`, `&p[i]`,
  `p + i`, `i + p`, `(TUINT8 *)p + i * size` and `(TUINT)p + i * size` all
  gave `add rD, rBase, rOffset`. Only `(void *)(i * sizeof(T) + (TUINT)p)`
  (integers, offset written first) gave the original's offset-first `add`.
- **Parameter types affect setup order:** Nintendo SDK calls matched only with
  the SDK's `u32` parameter types, not pointer types.
- **Offset-base pointer vs reference casts:** Casting a pointer to a class whose
  base sits at an offset (e.g. an entity from its `TObject` at `+0x18`) emits a
  null check (`cmpwi rX, 0; beq; subi r4, rX, 0x18`), and ProDG does *not* drop
  the check even after dereferencing the pointer. Converting a reference
  (`&static_cast<ANTWorldEntity &>(rObj)`) or `static_cast<T *>(&rObj)` emits a
  bare `subi` with no null check; copying `&rObj` into a local pointer brings
  the check back.
- **A colour built by an inline function (`or rX, rX, rY`):** `x | 0xE5333300`
  with a literal compiles to `oris` + `ori` (and `| -256` to `oris` + `ori`
  too). The original's `lis r0, 0xe533; ori r0, r0, 0x3300; ...; or r9, r9, r0`
  (constant loaded early, register `or`) comes from an inline
  `MakeColour(r, g, b, a) { return (r << 24) | (g << 16) | (b << 8) | a; }`
  called with constants and a variable alpha (`game/AWeaponUpgradeList.cpp`). The
  same inline makes a file-scope colour (`TUINT32 g = MakeColour(...)`) a
  dynamic initialiser (`__static_initialization_and_destruction_0`, verified)
  and a function-local `static TUINT32 s = MakeColour(...)` a guarded
  initialiser (a `.sbss` value plus guard word); a plain literal initialiser
  gives neither.
- **`const` file-scope globals hoist out of loops:** a global made `const` (it
  can still have a dynamic initialiser) has its loads hoisted into the loop
  preheader (`lwz r26, lbl_..` before the loop); a non-const one is reloaded
  each iteration.
- **Ints read back a byte at a time (`lbz rX, 3(rY)`):** passing `r`, `g`, `b`
  to an inline function taking `const TINT &` and converting with
  `(TUINT8)` keeps the locals in memory; the pointers are hoisted into
  registers and each channel is read with `lbz 3(addr)` (big-endian low byte).
  `TMath::Min(const T &, const T &)` on two such ints returns a pointer
  (`cmpw; ble; mr rA, rB`), read with `lbz 3(rA)` for the `(TUINT8)` use.
- **`switch` shape follows the case set and the source order:** the compare
  tree is balanced over the case values, so a trailing `case 4:` that only
  falls into `default` changes the tree (`GetCharacterTitle`: values 0..3 plus 4
  compile to `cmpwi 2; beq; bgt; cmpwi 0; cmpwi 1`, not a tree rooted at 1).
  The case bodies are emitted in source order, so reorder them to match the
  original's address order (`AWeaponUpgradeList::Tick`: 0, 2, 5, 3, 1, then `case 4:
  break;`).
- **Range tests that keep their constants are a `switch`.** A switch over
  case ranges emits `cmpwi hi; bgt default; cmpwi lo; blt default` and
  `cmpwi lo; bge` with the source constants. An `if` with `a <= hi && a >= lo`
  folds into `addi; cmplwi`, and `a < lo` becomes `cmpwi lo-1; bgt`. When
  one case body sits right after its own range test, with more of the
  compare tree after it, that case is the first in the source
  (APropBreakable `HandleMessage`: cases 0x88-0x8A, 0x1A-0x1C, 0x6A-0x6C).
- **`return x > 2` through `cr7`:** `cmpwi cr7, r0, 2; mfcr r3; extrwi r3, r3,
  1, 29` is a plain `x > 2` (bit 29 is cr7's GT); `x == 2` is `xori; subfic;
  adde`.
- **Loops:** `for (j = a; j <= a + 1 && j < n; j++)` gets the original's
  rotated loop (test before the loop, constants hoisted into callee-saved
  registers); a `do { } while` with the same test does not.
- **Same `__asm__` label, two prototypes:** declaring two overloads of one
  member with the same `__asm__` name in one class is rejected ("has already
  been declared"). Declare the second overload in a derived class
  (`AGUIFrame_NoScale::Create` omits the float argument).
- **Short wide strings:** `static const TWCHAR a[] = { '-', 0 }` (4 bytes) goes
  to small data and is reached with `li rX, sym@sda21`; a `TS16_LITERAL("\000-\000")`
  lands in `.rodata` (`lis`/`addi`), which is what the original has.

- **Declaration order of iterators and call-argument order:** two `TNodeList`
  iterators (`it` from `Begin()`, `itEnd` from `End()`) are placed on the stack
  in the order they are declared; declare `Begin()` first when the original
  keeps the current position below the end (`FindNamedChild`, `ResetParameters`).
  In `a()->b()->c(x())` the receiver chain is evaluated before the arguments,
  so a local that holds `x()` from an earlier line moves the call order.
- **An explicit `= TNULL` / `= 0` on a static goes to `.sdata`:** a static
  without an initialiser is `.sbss` (`TGUIWidget::ms_oPropertySet`).
- **A static array of pointers filled with `&obj` constants** is emitted as
  data, not code. When the original fills the array at start-up (a run of
  `li`/`stwu` in the static initialiser), set the elements in the constructor
  of a small file-scope object.

- **Struct returned by value:** `GetHitNormal` (a `TVector4` result) matches only
  as `TVector4 f(void *)`: the result is built in the hidden r3 slot. Returning
  it through a pointer argument (`TVector4 *f(TVector4 *out, ...)`) reads it back
  through a register that the original doesn't have. A call `vNormal = f(x)` into
  an existing local passes `&vNormal` as the hidden argument directly.
- **A float or `TBOOL` result with a constant in a `||` chain:** `li r3,1; beq L;
  li r3,0` comes from `x == y ? 1 : 0` *inside* a condition (or `if (...)
  r = 0 else r = 1`), not from `return x == y;` (that gives `xor; subfic; adde`).
- **Parameter order with floats:** ProDG copies each incoming register to its saved
  register in parameter order, so where a `TFLOAT` sits among the integer
  parameters changes the order of the `mr`/`fmr` copies (`CollideSweptBox`, `CollideSweptSphere`).

- **Zero index in a register (`li rN,0; lwzx; ori|rlwinm; stwx`):** a word
  chosen by `a_iBit / 32` in an inline function keeps the index in a register
  even for a constant bit. This is Toshi's `TBitField<N>::Set`
  (`include/toshi/TBitField.h`): the lexer flags (`TFileLexerUTF8::m_oFlags`,
  `PPropertyReader::Load`) and `ANTWorldEntity::m_oUnk84` (APatrick, AVlad,
  AGorilla, ...). Several `Set(bit, TTRUE)` calls in a row merge into one
  `ori` (`ANTCharEntity`'s `0x17`).
- **A bool kept in a register before a test (`li r11,0 ... li r11,1;
  cmpwi r11,0`):** an inline function returning `a == X || a == Y`, called
  from another inline function (`~Token` calls `IsStringType`). The same
  `||` written in the caller gives only branches.
- **`!= 18 && != 19` as two compares:** written on the member
  (`t.m_eType != ...`), GCC folds the adjacent constants into `subi; cmplwi 1`;
  through the inline getter (`t.GetType() != ...`) it keeps two `cmpwi`/`beq`
  (`PPropertyReader::LoadPropertyName`).
- **Clearing a bit in a byte (`lbz; rlwinm rD,rS,0,29,27; stb`):** `b &= ~8`
  on a `signed char` member keeps the 32-bit mask (`rlwinm`); on an
  `unsigned char` GCC narrows it to `andi. 0xF7`. Setting (`ori`) and testing
  (`andi.`, `clrlwi`) are the same for both. `AModelInstance::m_uiUnk14` and
  `ANTWorldEntity::m_ucUnkB8` are `TINT8` for this.
- **Store order of independent member stores:** the scheduler tends to move
  the first source store to the end: `a = 0; b = 0; c = 1;` comes out as
  `b, c, a`. Write the original's last store first (ADanny).
- **A downcast pointer through a local:** `AEnemy *p = (AEnemy *)((TUINT8 *)q
  - 0x10); p->Virtual();` gives `subi r3,r3,0x10; lwz r9,0x24(r3)`; the same
  cast inline in the call loads the vtable from `q` first (`lwz r9,0x14(r3);
  addi r3,r3,-16`).
- **The high half of a float constant hoisted into a saved register**
  (`lis rN,K@ha` early, often before a call, and `lfs fX,K@l(rN)` at each
  later use; the constant also comes first in the function's `.rodata`).
  The source names the constant once before any real use, and the later
  uses share that address (CSE). Three forms matched:
  - a `const` local: `const TFLOAT fMinSpeed = 0.1f;` declared in the same
    block just before `if (!(pMotor->Speed() <= fMinSpeed))` (ADanny, three
    functions: the `lis` then comes before the virtual call);
  - a dead store: `TFLOAT fWidth = 0.0f;` before a loop that sets
    `fWidth` each time round, with `0.0f` also used inside the loop (the
    loop's `0.0f` then loads through the saved `r16`);
  - an inline helper whose constant argument folds away:
    `UnkColour(r, g, b, 1.0f)` returning `... | (TINT)(a * 255.0f)` gives
    `ori rX, rY, 0xff`, yet 1.0f is already in the pool and its address
    is kept for the later `1.0f` stores. The same colour written with
    `| 0xFF` puts 255.0f first and loads 1.0f fresh each time.
  A local float holding the constant does not do it (it gets a saved FPR).
- **Int-to-float conversions through a getter:** when only an int-to-float
  conversion's registers and order differ (`lis rN, 0x4330`, the `lfd` of
  the 2^52 constant, the loads around them), the original likely converted
  inside an inline getter that returns `TFLOAT` (`TFLOAT GetWidth() const
  { return m_iX2 - m_iX1; }`, OpenBarnyard's `T2GUITextureSection`). Writing
  the subtraction or the `short` read at the use site creates the registers
  in another order. Three message box functions in game/AMessageBoxHudElement.cpp
  matched this way.

- **`v *= f()` and `v.Multiply(f())` differ:** the inline `operator*=` evaluates the scalar first and forms `&v` at the call; an explicit `Multiply(expr)` forms `&v` first and keeps it in a saved register across the calls inside `expr` (AProjectileFreezeRay `Unk03`).
- **A global `const float` copied into a named local** (`TFLOAT fTwoPi = lbl_801984D0;`) is loaded before an inline call in the same expression, into a saved FPR; the global written directly in `fTwoPi * GetFloat()` is loaded after the call. Several units use this for 2π.

- **A float constant passed to an inline function takes a pool slot even when it folds away.** Integration copies the constant argument into a register (forcing it into `.rodata`), then folds the uses: `GetFloatRange(0.0f, 1.0f)` (`(1.0 - 0.0) * x`) compiles like `GetFloat()` but puts a `0.0f` into the pool at that point (AProjectileFreezeRayCharged).
- **A product of two constants computed at run time (`lfs 5.0; lfs k; fmuls`) came through an inline parameter.** `5.0f * k` written out is folded to one constant; `DegToRad(5.0f)` with `static inline TFLOAT DegToRad(TFLOAT d) { return d * k; }` keeps both constants and the `fmuls`, once per call (AProjectilePopperMine `Unk05`).
- **Passing a local through a static inline wrapper** (`TVector4::DotProduct3(v, w)` calling `v.DotProduct3(w)`) forms `&v` again at the call (`addi r3, r1, N`) instead of reusing the saved register that holds it for other calls. In a loop this also keeps the address out of loop-invariant motion: `qRotation.Slerp(qEnd, t)` (an inline member over the static `Slerp(out, start, end, t)`) and `oRotation.TransformVector(v)` form `&qEnd` and `&oRotation` at each call where the direct static calls hoist them into saved registers (AWeaponWaterSpray). A plain assignment `p->m_vPos = vLocal;` can also copy through a register holding `&vLocal` (the address formed once for an earlier call such as `RotateVector(v, m, v)`); an inline setter (`p->SetPosition(vLocal)`) reads the local straight from the frame (AProjectileAirBlastVortex).
- **An in-class inline calls a later in-class inline out of line.** `operator+=` written above `Add` in TVector4 compiled to `bl Add`; define the wrapper after the function it calls.

- **A class destructor written after the unit's template instances:** when
  the original has a class's (virtual) destructor at the very end of a unit,
  after the `-frepo` template functions the unit was given (`Begin`, `End`,
  a vector's destructor), define the destructor `inline` in the `.cpp`.
  GCC then defers it with the other inline functions and writes it last,
  with the class's vtable as a local copy. An explicit specialisation that
  must sit between two functions can be declared at the top and defined
  later (game/AShadowManager.cpp).

- **Pool order shows a float colour helper:** an RGBA colour packed from a
  float shade puts its constants in the pool as the arguments come, so
  `Colour(f, f, f, 1.0f)` (each channel `(TINT)(x * 255.0f)`, inlined on
  RTL) pools 1.0 before 255.0 even though both fold away into the `0xFF`
  alpha. The same code written with an integer shade, `(i << 24) | ... |
  0xFF`, pools only 255.0 there, and a later 1.0 lands after it
  (game/AWeaponUpgradeState.cpp, `Unk7F211480Colour`).

- **Pool order shows a branch written once per test:** when a constant of an
  `if (A || B)` body sits in the pool between A's and B's constants, the
  source wrote the body twice, `if (A) { body } else if (B) { body } else
  ...`; GCC's cross-jumping merges the copies into the same code as `||`, but
  the first copy is expanded before B. An inline helper called twice gives
  the pool order too, but its reference parameters change the registers
  (AModelInstance fn_7F05D5AC).

- **A struct copy that reads the source from the frame means an inline
  setter with a reference parameter:** `p->m_v = v;` (v a named local)
  copies through `v`'s address register (`lwz rN, 4(rV)`); the original's
  `lwz rN, 0x1c(r1)` loads come from an inline such as
  `void SetUnk20(const TVector4 &a) { m_vUnk20 = a; }`. To find such places,
  substitute a throwaway inline `Copy(dst, src)` in a scratch copy and keep
  the lines where the differing count drops, then give the class a named
  setter (AModelInstance::SetUnk20/SetUnk50, AParticle::SetUnk10/SetUnk20).
  A by-value parameter gives yet another copy. In a class whose unit emits
  the vtable, declare the setter `TSTRIPPED` and define it `inline` after
  the class, or that unit gets out-of-line copies.

- **A file whose only `.rodata` is a string table nobody reads** (its own
  `"bad_alloc"` followed by names) is a removed lookup function: a
  `TSTRIPPED` `switch` that returns each string in order gives the same bytes.
  The `switch`'s jump table is emitted with the code (into `.stripped`), not
  into `.rodata`. A new `"bad_alloc"` in `.rodata` always starts a new source
  file, even when the code between two units shows no other sign of a split.

- **Loop-invariant motion is a size test; `tools/loopdump.sh` shows it.**
  When a constant is computed once before a loop here and at each use in
  the original (or the other way round), run `tools/loopdump.sh SRC FUNC`:
  it compiles with `-dL` and prints each loop's "real insns" and, for each
  invariant, "moved" or "not desirable". GCC 2.95's `loop.c` moves an
  invariant only if `threshold * savings * lifetime >= insns in the loop`,
  where `threshold` is about 70-74 for a loop with calls (measured below)
  and `lifetime` is 1 for a string address's high half used once. At -O2
  the loop pass runs twice (`-frerun-loop-opt`), and the second pass
  decides again with the smaller loop CSE leaves: `TFile::SimplifyPath`'s
  `"./"` is "not desirable" at 75 insns in pass 1 and moved at 70 in pass
  2, while the original leaves it in the loop (with `-fno-rerun-loop-opt`
  the function matches, but per-file flags are not allowed). So the
  original's loop is a few RTL insns bigger at that point; the
  OpenBarnyard/OpenJPOG body, repeated `Length()` calls and separate loop
  variables all still give 70.
- **Interblock scheduling depends on the loop's size; `tools/scheddump.sh`
  shows it.** When the first instructions of a loop body (argument moves,
  a `li rN,0`, an `fmr`) sit in the loop's test block here but at the top
  of the body in the original, the first scheduling pass moved them
  between blocks ("interblock" motion). If `fncmp ... -- -fno-sched-interblock`
  matches, that is the cause (diagnosis only: per-file flags are not
  allowed). The game was compiled with interblock scheduling on: with it
  off, 111 functions that match now stop matching. GCC 2.95's
  `haifa-sched.c` makes an inner loop a "region" (blocks it may move
  instructions between) only if it has at most 10 blocks and at most 100
  insns, and that count includes notes: deleted insns and the block notes
  of inlined functions. So the original's loop was bigger at that point,
  typically from deeper inline nesting in a header. Proof:
  `T2RedBlackTree<T2Pair<TPString8, ...>>::DeleteNodes` matches once eight
  extra trivial inline levels are wrapped around `TPString8`'s reference
  count decrement (region about 83 -> over 100), though no natural header
  change found so far adds that much. `tools/scheddump.sh SRC FUNC` prints
  each region's blocks and estimated size, the block probabilities
  (speculative motion needs 40 or more) and the motion count. The whole
  function gets no interblock motion if a block is unreachable at that
  point, or if it has a jump table or other label reference.
- **A null test jumping past a later identical test (jump threading):** when
  an inline stores a pointer to memory and then tests it (`m_pPtr = p; if
  (m_pPtr) ...`), GCC knows the stored word equals `p`, so a following
  inline that reloads and tests the same word (`if (!m_pPtr) return
  empty;`) is threaded: the first `beq` jumps straight to the "null" path.
  If the original's first `beq` goes to the reload instead, it tested the
  local value read before the store (`if (p) ...`). Toshi's `TPString8`
  copy constructor is written that way (ANickToonsWorldState, ASoundBank::
  LoadBank).
- **Saved registers holding local addresses in a different order, nothing
  else wrong:** a test of a parameter written through an inline function
  (`static inline TBOOL IsSecondIndex(TINT i) { return i == 1; }`, used in
  both `if`s) gives the inline's argument its own pseudo-register, which
  changes the allocation priorities: AHudIcon::SetFraction went from 9
  differing instructions (three swapped `addi rN,r1,X` registers) to a
  match. A local copy (`TINT iMode = a_iUnk;`) or a `TBOOL` local does not
  do it. The permuter found this one (`inline_fn`).
- **A compare whose result nothing reads (`fcmpu cr0,f1,f0` then `b`):**
  the source has an `if` whose body only stores to a variable that is dead
  by then (`if (dist < 6.0f) fAngle = 0.0f;` after the last read of
  `fAngle`). Flow removes the store after the first jump pass, and the
  later jump pass drops the now-empty branch but leaves the compare. An
  empty `if`, `x = x;` or a store that is read later all give different code
  (AWalker::UpdateStateAnimation, 61 to 3 instructions off).
- **A loop on a member keeps an invariant inside it (`load_mems`):** when the
  original copies a value into a fresh register before a loop (`fmr f13,f0`),
  stores it back after the loop, and recomputes an expression of other
  loaded values in every pass (`fadds f0,f12,f12` inside a two-instruction
  loop), the source loops on the members themselves (`while (2.0f *
  m_fPeriod <= m_fPhase) m_fPhase -= 2.0f * m_fPeriod;`). The loop pass
  does not hoist the expression because it reads memory the loop stores to;
  its last step (`load_mems`) then moves the loads and the store out of the
  loop but leaves the arithmetic in it. Written with locals, CSE and the
  loop pass hoist the doubling and the copy disappears (Unk7F1DB0E0::Update).

## GUI classes (units 0x7F2ABEBC-0x7F2AF4A0)

- **A unit's `.rodata` starts with its `"bad_alloc"`, but dtk's labels put it at the end of the previous label:** for a unit with a vtable and floats the chunk is `["bad_alloc" + pad][floats][vtable + 8 zero bytes]`. The vtable symbol (and the one before it) then ends with `0, 0, "bad_alloc\0"`. To find a unit's range, look for the string, not at the vtable's start; link ranges that start in the middle of a `lbl_` label are split by `tools/link_unit.py` (a range change after the first link is done by hand in `splits.txt` and `symbols.txt`).
- **`new (&member) T` always tests for null** (the `<new>` placement operator is `throw()`), and an explicit `p->~T()` passes flag 2, as a member's destructor does. To get a plain constructor call at an offset, make the sub-object a real member (the GUI element's transform and child list).
- **`!(a <= b)` and `!(a >= b)` give `cror un,eq,lt` / `cror un,eq,gt` and `bso`**; `a > b` and `a < b` give a plain `ble`/`bge`. A min/max loop whose results are unused still compiles in the original.
- **Argument order of an external function** decides the order in which the compiler loads its arguments: a call with the float scale before the ints needed that order in the declaration to reproduce the original's set-up (`T2GUITextBox::RenderWithCallback`).
- **Inline helpers with reference parameters change the scheduling:** the same arithmetic written inline (`vec.x *= -0.5f`) loads the source vector after the stores to the local one; through `static inline void F(TVector2 &dst, const TVector2 &src)` the compiler can't tell the two apart, and the loads stay before the stores (the picture's `Render`).
- **Stores come out in the reverse of the source order** for two stores of constants or of the same value (a font's `m_pFontDef = 0; m_pMaterial = 0;` gives the material first), and a null result of a call that is tested and then stored again is reused as the 0 (declare the variable once and assign it in the branch to stop that).
- **A function with several `return 0` paths:** `if (!a) return 0; if (b() == OK) {...; return 1;} return 0;` leaves the early `li r3,0` before each branch; `if (!a) return 0; if (b()) return 0;` merges the zeros into one tail.
- **Out-of-line inline members of a class with a vtable:** every in-class function of the element base (even a one-line setter) is emitted in its unit; declaring them `TSTRIPPED` and defining them `inline` after the class (as above) keeps the unit's functions exactly the original's.

## Linker (`ngcld`), small data, and toolchain quirks

- **Empty objects with exit 0:** a class defined twice in one compile (a local
  stand-in in a `.cpp` for a class an included header also defines, or two
  headers defining the same class) can make `ngccc` write an object with no
  code at all and exit 0, with no message. `AApplication.cpp` and
  `Unk7F055728.cpp` sat like that unnoticed (NonMatching units can't "get
  worse" from nothing). `tools/prodg_cc.py` now fails when a unit with a code
  range compiles to an empty `.text`. To find the duplicate, preprocess with
  `ngccc -E` and count the `class NAME {` definitions. Through
  `prodg_cc.py`'s fast path (native `gcc -E`, then `cc1plus.exe`) the same
  mistake can instead make `cc1plus` segfault: the build stops with
  `ProDG 3.7 failed:` and no message (seen with two headers both defining
  `AParticleSystemBase`).
  In `tools/prodg_cc.py`'s fast path (native `gcc -E`, then `cc1plus`), the
  same mistake can instead crash `cc1plus` with signal 11 (exit 245 or -11,
  no output) while a plain `ngccc` compile of the file still works:
  `include/game/AParticleSystemTypes.h` crashed `AParticleSystemTypes.cpp` by including
  `game/AParticleSystemBase.h` next to `game/ASplashParticles.h`, which declares the
  same class.
- **Missing symbols in `ngcld`:** SN's linker can silently resolve a missing
  symbol to `0` or exit with code `99` and no error message after reading all
  objects (e.g. when a symbol is renamed in `symbols.txt` while a `Matching`
  unit still calls its old `__asm__("fn_...")` name). Always run
  `tools/check_link.py` to list missing symbols.
- **Small data (`r13` / `_SDA_BASE_`):** Globals of 8 bytes or less default to
  `.sdata`/`.sbss`/`.sdata2` (reached through `r13`). For an unknown global in
  `.bss`/`.data` (reached via `lis`/`addi`), declare it as an incomplete type
  (`class TUnkX; extern TUnkX lbl_X;`) so ProDG does not use `r13`.
- **Unreferenced bytes at the end of a unit's `.bss`:** a placeholder
  `static TUINT8 s_aUnk[N];` recreates them only when N is more than 8 (ProDG
  puts 8 bytes or less in `.sbss`). For 8 or fewer, end the unit's `.bss`
  range before them in `splits.txt` and leave them to dtk's automatic split
  (`game/ANTWorldEntity.cpp`: 8 bytes after `ms_oNameMap`).
- **Multi-file units:** Original splits end at each `_GLOBAL_.I` function, so a
  single unit can contain multiple original `.cpp` files when some lacked static
  initialisers (each original file generally starts `.rodata` with `"bad_alloc"`).
- **Truncated ProDG assembly output:** ProDG under `wibo` occasionally truncates
  its temporary assembly output (`FileNotFoundError` on `out_3.7.o` in `fncmp`,
  or `ngcas` crashing on a truncated label). Recompiling clears it; watch out
  for stale `.o` files hiding a missing include or truncated compile.
- **Compile errors with no message:** Some compile errors make ProDG stop
  writing its output partway through the file, with no message and exit code
  0, so `ninja` reports success. Using a member a header no longer declares
  (in `game/ASkinShaderHAL.cpp`) did it: the object ended inside an earlier
  function, whose symbol had size 0. After changing a shared header, check the
  units that use it with `fncmp` (a function compiled as 0 instructions is the
  sign).
  Defining a class under a name an included header already defines does the
  same (a local `ACollisionModelSet` next to `ACameraCollisionEdge.h` in
  `game/Unk7F055728.cpp`); rename the local class.

## Naming discipline and C library (`newlib`)

- **Name from the function's own code:** Never name a function solely from what
  a caller seems to expect (`strchr` and `strstr` were once swapped alongside
  two `TString8::Find` overloads and passed every check because both sides
  agreed). For overload pairs (`Find(char)` vs `Find(const char *)`, `const` vs
  non-`const` `operator[]`), verify both the callee's code and a caller's usage.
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

- **Verifying a unit's static initialiser:** under `-frepo` a template static
  member (and the static-init function that builds it) is emitted only in the
  unit that owns its `.bss` range. Before the unit is linked, compare it with
  `tools/fncmp.py SRC __static_initialization_and_destruction_0=fn_X
  _GLOBAL_.I.fn_Y=fn_I _GLOBAL_.D.fn_Y=fn_D -- -fno-repo`. (fncmp adds
  `-fno-repo` by itself for units configure.py builds with
  `cflags_game_norepo`.)
- **Which template statics a unit sets up:** without `-frepo`, a template's
  static data member gets a static-init entry in every unit that
  instantiates a function using it. An inline member of a *plain* class
  counts even when nothing calls it: its body is compiled with the class, so
  every unit including the header sets up the static. When the original
  units each set up only the statics they use, the classes with those inline
  members were templates too (Nicktoons Unite, the particle page arrays in
  `include/game/ASplashParticles.h`: three classes became `TPagedArray<T, Size>`).
- **A helper that must not be emitted:** a private inline member of a class whose
  vtable is in the unit is emitted out of line (`-fno-weak`) even when every call
  is inlined; declare it `TSTRIPPED` in the class and define it `inline` before
  its first use in the `.cpp`.
- **Indexed stores:** `p[i] = x` gives `stwx rX, idx, base` (index first);
  `T **pSlot = p + i; *pSlot = x` gives `stwx rX, base, idx`.
- **`subfic r0,rX,0 ; adde rY,r0,rX`** is `rX == 0` (m2c prints it as
  `(0 - x) + x + carry`); `xori r3,r3,1` after a call is `== 0` of a 0/1 value.
- **State range tests:** "state in 0-2 or 15-16" written as `a >= 0 && (a <= 2 ||
  (a <= 0x10 && a >= 0xF))` is merged into an unsigned range compare; a
  `switch (state) { case 0: case 1: case 2: case 15: case 16: return 1; }` gives
  the original's separate compares.
- **Stores of constants** to different fields come out in an order unrelated to
  the source (the scheduler reorders them); search the permutations of the
  statements (4 statements: 24 compiles) before giving up on a store-order
  difference.
- **Virtuals read r4/r5 that the callers never set:** write the function as a
  free function with the `__asm__` label and parameters, and keep the member
  declaration without them.
- **Float `> 0` with the zero case out of line:** `if (!(a <= 0.0f)) {compute}
  else {zero}` gives `cror un,eq,lt ; bso zero` with the computation inline.

- **Store order of a constructor follows the members' offsets:** the original
  source assigns members in declaration order (offset order). Writing the
  stores in any other order makes GCC's scheduler emit a different, hard to
  predict order (`AGUIFader`'s 26 stores, `SetPulseLimits`'s three: only the
  offset order matched; try it first before permuting). It is not a rule:
  `ASpriteShader`'s constructor only matched with OpenToshi-like grouping
  (counts, materials, limits, flags, render state...), found with a
  statement-order hill climb (move one line at a time, keep the best).
- **A member object of a class with a renamed destructor:** `fn_7F2AE610` is
  the destructor of the picture `T2GUIRectangle`. Calling it by hand in a derived
  class's destructor adds a second call for the member; renaming the symbol
  to `_._14T2GUIRectangle` and declaring `virtual ~T2GUIRectangle();` makes the
  compiler emit the one call (`bl _._14T2GUIRectangle` with r4 = 2).
- **Drafts show the automatic destructor calls; don't write them:** an m2c
  draft of a destructor ends with the member destructors (flag 2), the
  `TSingleton` clear and the base destructor call. Writing any of them in the
  body (`this->Base::~Base()`, `m_oMember.~T()`, `TNodeList` cleanup loops)
  runs them twice and makes the function far too long. Write only the
  user-written part (APhaseSoldierSummon, AWalkerShield, ASSeqState,
  ASpriteShader all matched once those were removed).
- **Calls on a member object are direct:** `m_oPicture.GetDimensions(...)`
  compiles to a direct call of the base function (not a vtable call) when the
  member's class does not override it, so the original's `bl fn_7F2AC9C4` on
  `this + 0xB4` comes from a member, not a pointer.

---

*Per-unit decompilation findings live in [`unit_notes.md`](unit_notes.md).*
- **Inline virtuals of a base class that derived units also include:** a function with an `__asm__("fn_...")` label cannot have a body inside the class (parse error). Name the function by its mangled name in `symbols.txt` instead, and put the in-class bodies under an `#ifdef` that only the owning unit defines; the other units see plain declarations (otherwise each derived unit emits a copy). The owning unit then emits them after its template instances and before the destructor of a template member's class, as the original does (defining them `inline` in the `.cpp` after the class puts a template class's destructor before them).
- **One set of loads, two sets of stores:** when the original loads a
  vector's four words once and stores them to a member *and* to an unused
  stack slot, the copy went through an inline setter that takes the
  `TVector4` by value (`void SetX(TVector4 v) { m_vX = v; }`): the by-value
  temporary is stored, and the member gets the same registers. A plain
  assignment gives only the member's stores; a named local copy stores the
  local and reloads it (APlayerEntity slot 11, `SetRespawnPoint`).
- **Tails that share a store:** when three branches end in `m_a = 0` and
  (two of them) `m_a = 0; m_b = 0`, and the original shares one `stw m_a`
  among all three while emitting `m_b`'s store first, write the two-store
  tails as `m_a = 0; m_b = 0;` (APlayerEntity slot 11's lever reset).
- **Iterators passed by value:** the original's `T2DynamicVector<T>` `Erase`/`Insert` take the iterator by value (the caller passes a stack copy). Write `Iterator itCopy(it); vec.Erase(itCopy);`. A discarded `Erase` result shares the stack temporary with the loop condition's `End()`.
- **Iterator passed by reference:** a call that passes a named iterator's own stack address (no copy first) means a reference parameter. `T2DList<T>::InsertBefore` takes `const Iterator &` (mangled `RC`): the sound manager's sorted insert passes its loop iterator directly. Temporaries look the same either way.
- **An `inline` helper around a call stops the frame address from being kept in a register (CSE barrier):** `TMatrix44::MatToQuat(q, m)` written directly, with `&q` also passed to a later call, makes GCC keep `fp+offset` in a callee-saved register across the call (one extra `stmw` register, every later offset differs). The original does not: wrap the first call in `inline void GetRotation(TQuaternion &, const TMatrix44 &)`. A by-value return of the inline function adds a copy; an out-parameter does not (`Unk7F089CDC::Unk8`).
- **Temporaries of nested vector operators:** `vPos = a + b * f;` (one expression, `operator+` and `operator*` inline) gives a return-slot temporary for the assignment (lowest address), one for the `operator*` result, and the inlined bodies' own locals above them, each copied once. A named `TVector4 vDelta = b * f;` followed by `vPos = a + vDelta;` adds a copy.
- **Alignment 16 of a base class with a `TVector4` first member:** the derived class's data starts at the next 16 (0x30 for a 0x28-byte base), but the vtable pointer stays at 0x24. Use `__attribute__((aligned(16)))` on the member (`ATargetMarker::m_vPos`); a padding member would move the vtable.
- **`""` and the error string in `.rodata`:** `TRenderName.h` alone gives `"bad_alloc"`, `""`, `"[ERROR]..."`; `TSkeleton.h` alone gives `"bad_alloc"`, `"[ERROR]..."`; `TSkeleton.h` then `TRenderName.h` gives `"bad_alloc"`, `"[ERROR]..."`, `""`. Match the order of the original's `.rodata`.
- **Offering a template instance with an inline destructor:** a template function is emitted by the first unit whose code uses it, even in an inline function that is never emitted. Defining `inline Foo::~Foo() {}` in a unit's `.cpp` (when the header declares it out of line) makes that unit offer the member vector's `Clear` (`ACleftMarkers.cpp`, `AParticleMarker.cpp`).
- **A float constant with no code:** a 0.0f (or `""`) before the first function's constants, with no instruction reading it, is a function the linker removed: add a `TSTRIPPED` function that returns it (`Unk7F0873E0Stripped`, `Unk7F08AB2CStripped`).
- **A temporary `TVector4` copied into a model field (`m_vUnk20 = TVector4(...)`) is compiled differently in the original (direct frame loads and stores, no register for its address) than by this compiler (loads through a register or the last store through a register).** Not solved: named locals, `Set`, one shared local and per-block locals were tried (`Unk7F089CDC::Unk8`, `Unk7F087768`).
- **The same for a local `TRenderContext::PROJECTIONPARAMS` filled field by field (`ABINKMoviePlayer::BeginRender`):** this compiler keeps `addi r27, r1, 0x8` from the start and passes `mr r4, r27`; the original passes `addi r4, r1, 0x8` at the call. The register comes from the inline `TVector2()` constructor's `this`: with `TVector2`'s constructors removed (a test only), the function matches. So the original's `TVector2` (or its use here) had no constructor call; not solved without changing the shared header.

- **`!(x > 0.0f)` is the skip form that compiles to a lone `bgt`** (the state machines in `fn_7F1DBDFC`, `fn_7F1DD090`): writing `x <= 0.0f` adds the `cror un,eq,lt`. Use it where the original has `fcmpu; bgt`.
- **A `TClass *pClass = &T::ms_oClass;` local before `obj->GetClass()->IsA(pClass)`** makes ProDG load the class address (`lis/addi` into a callee-saved register) before the virtual call, as in the original. Passing `&T::ms_oClass` directly loads it after the call.
- **A pointer loop that ends with a signed `cmpw ptr, end` was written as a counted loop** (`for (i = 0; i <= 4; i++) ... table[i]`): GCC replaces the counter with the pointer and keeps the signed compare, while a loop written over the pointer compares with `cmplw` (Nicktoons Unite! `GetCollisionMask`, the collision group names).
- **`(n - 1) * 2` inside a larger expression is folded** (to `n * 2 - 2`, or the multiply is reassociated with its neighbour). When the original computes `subi rX,n,1; add rX,rX,rX`, the product is a local of its own (`TINT iPerRow = (n - 1) * 2;`) used in the expression.
- **A fixed-count loop over a member array: down-counter or end pointer.** `for (i = 0; i < 3; i++) if (pObj->m_ap[i]) ...` with the element read into a local through the object pointer gives the original's down-counter (`li r30,3 ... subic. r30,r30,1; bne`); taking the array into a local first (`T **pp = pObj->m_ap;` then `pp[i]`) gives an end-pointer compare (`cmpw r31,r29; ble`) instead (game/Unk7F055728.cpp's FX material loops).
- **Indexed loops over two parallel arrays** (`for (i = 0; i < 2; i++) a[i]...b[i]`) come out as two pointer inductions with a signed `cmpw`; if the original has `li rN, lbl_...@sda21` pairs and `cmpw ptr, end; ble`, write the plain counted loop over a `static const TFLOAT s_af[2]`.
- **Stack slot order:** aggregates get their frame slot when they are declared (first declared, lowest address); an address-taken scalar such as `TFLOAT fLength` passed by reference gets its slot at the end of the function, above everything else. A `TMatrix44 m = TMatrix44::IDENTITY; ... m.m_f41 = start` is how the translation row of such a matrix overlaps a separate-looking vector copy in the asm. The same holds for a by-value call result: `TVector4 vTry = Owner()->Get() + vDir * f;` gives `vTry` its slot before the call's temporary, while a named `TVector4 vCentre = Owner()->Get();` on the line before puts `vCentre` first. When the asm keeps several copies of one vector in separate slots (`0x28 -> 0x8 -> 0x18`), declaring the copies (`TVector4 vTest; TVector4 vPos;`) at the top of the function and assigning them later reproduces it; initialising each at its use lets GCC reuse dead inline temporaries' slots (AGndMotorComponent fn_7F0B6D54).
  - **An 8-byte plain struct or two-pointer array is not an "aggregate" here:** it fits a register pair, so like an address-taken scalar it gets its slot where its address is first taken as a whole (`h(ev)`, `&ev`; `ev[0] = p` doesn't count), and such objects are laid out in that order, lowest first, whatever the declaration order. A 12-byte struct, or an 8-byte one with a user-declared copy constructor or destructor, gets its slot at the declaration, below all of them. So when a two-word event sits below `TINT iX, iY` whose addresses go to a call before the event is filled, the event type has a user copy constructor (TGUIScreen's `TGUIRolloverEvent`). An empty default constructor or a two-argument one alone doesn't change the slot.
- **A small local matrix built from setters vs member stores:** `m.m_aVectors[0].Set(x, y)` on a stack local puts `&m.m_aVectors[0]` in a register and stores through it; direct member stores (`m.m_aVectors[0].x = x;`) are frame-relative. When the original computes the destination (`&obj->m_oTransform`) and loads the scale once before building the local, take both into locals first. A 0.0 held in a saved FPR from entry and used only for the local's zeros is a `TFLOAT fZero = 0.0f;` declared at the top. (HUD constructors split from game/Unk7F202744, see unit_notes.)
- **Block-local slots are reused:** a vector declared inside a `{ }` block (an `if` body) frees its 16-byte slot when the block ends, and the next vector declared afterwards (even at function level) takes the freed slot. So one slot in the asm that holds several unrelated vectors (AGndMotorComponent fn_7F0B7290's 0x38: a platform move, a facing vector, a brake direction, then the hit position) is several block-local variables, not one reused `vTemp`. Inline temporaries (`v * f`) also take freed slots, and a named variable declared later can land in a slot that a temporary used earlier.
- **The object of a call is loaded after its by-value arguments:** for `GetOwner()->F(v * dt, ...)` where `F` takes a `TVector4` by value, ProDG builds the argument copy first and loads `this->m_pOwner` last. When the original loads the owner before the multiply (`lwz r30,0xc(r28)` before `bl Multiply`), read it into a local first: `ANTCharEntity *pOwner = GetOwner(); pOwner->F(...)`. A by-value vector argument shows as the product being built in one slot and copied word by word into another just before the call.
- **Indexing a vector's components:** `v.AsArray()[i]` (an inline member returning `(TFLOAT *)this`, as in OpenToshi) makes ProDG keep `&v` in a saved register across the loop (`addi r28,r1,0x38` once, then `lfsx f0,r28,rI`); a cast `((const TFLOAT *)&v)[i]` folds the frame offset into each access and leaves no such register (AGndMotorComponent fn_7F0B6918).
- **`memset` then field stores is a brace initialiser:** `T o = { a, b, c };` for an aggregate with fewer initialisers than bytes (padding, missing members) makes GCC clear the whole object with a `memset` library call (`crclr cr1eq; bl memset`) and then store the members; a member with a constructor (a `TPString8` copy) is built after the clear, so it sees zeroes. `T o; memset(&o, 0, sizeof o);` runs the member constructors before the `memset` instead. An aggregate may have members with constructors in C++98 (no user-declared constructors, bases or virtuals needed). (ANTCharEntity `ACharCollisionHits::AddHit`.)
- **Padding that the copies skip is alignment:** if the original's compiler-generated `operator=` copies only some words of a struct (gaps at 0x4-0xF before a vector), the gap is alignment, not a padding member (a `TUINT8 m_aUnk[0xC]` member is copied too). `TVector4 m_v __attribute__((aligned(16)));` reproduces it; ProDG doesn't align stack locals past 8, so frames don't change.
- **`T::GetSingleton()->F(...)` vs `T::ms_pSingleton->F(...)`:** when the arguments contain calls (`*Owner()->Box()`), an inline `GetSingleton()` call in the object expression is precomputed with them, left to right, so the singleton is loaded first into a saved register (`lwz r30,lbl_801958E8` before the argument's virtual call); a plain `ms_pSingleton->` is loaded last, straight into r3 (ANTCharEntity fn_7F0777E4, AGndMotorComponent fn_7F0B7290).
- **An array base kept in a register:** `T &operator[](int i) { T *p = m_aItems; return p[i]; }` makes ProDG keep `&array.m_aItems[0]` (from the constructor loop) in a saved register and index it with `mulli; lwzx base,off`; `return m_aItems[i];` folds the member offset into the index instead (`addi off,off,0x10; lwzx this,off`).
- **A negated vector with `w` copied through** (`lfs f11,0xc(r9) ... stfs f11,0xc(r9)`) is `v.Set(-v.x, -v.y, -v.z, v.w)`; `Negate3()` leaves `w` alone and gives different code.
- **Float static initialisers that must stay run-time:** `static TFLOAT s = 50.0f * 0.0174532942f;` is folded. `static inline TFLOAT DegreesToRadians(TFLOAT d) { return d * 0.0174532942f; }` and `static TFLOAT s = DegreesToRadians(50.0f);` gives the original's `lfs; lfs; fmuls; stfs` in the `__static_initialization_and_destruction_0`.
- **A member destructor inlined into another** (`~APulsingTwinEffect` into `~AWalkerGrabBeam`): define the base and derived destructors in the class body (`virtual ~X() {}`). Out of line they become calls. The class keeps its vtable store (the base's), which is the first store in the inlined body.

## A float constant used several times in a constructor

When the original keeps 255.0f (or 0.0f) in a float register for a whole constructor (`lfs f30, lbl_...` before the first call), writing the constant as a literal in each expression makes GCC load it just before its first use and changes the whole register allocation. Declaring `TFLOAT fScale = 255.0f;` at the top of the function and using `fScale` everywhere reproduces the hoisted load (`AHudIcon`'s constructor went from 83 to 11 differing instructions). The same holds for `0.0f`. A local `1.0f` does the opposite: it hoists the `lfs` as well, while the original only hoists the `lis`.

- **Where that local is declared decides where the load goes.** When the
  original loads a constant into a saved FPR between two calls, before any
  use there (`AGUIMenuSlider::Init`: `lfs f29` right after one call, used
  only after two more), declare the local in that stretch:
  `TFLOAT fKnobStart = 0.0f;` just after the first call. As a literal at
  its first use, the load sat after the later calls (20 instructions off);
  declared at the top of the function, it moved too early; a `const` local
  there instead keeps only the address high half in a saved register.
- **A local that needs a stack slot at its declaration:** an object whose class has a constructor gets its slot where it is declared. A plain struct (like `TDList<T>::Iterator`, a pointer) that is passed by reference later gets its slot where the address is first taken, after the locals of the loop body before it, and the usual tricks (a pointer to it, a helper struct with a constructor, `for` forms) didn't move it (`ASoundBank::ReadEntries`).
- **`if (f(x) == -2) { while (f(x) == -2) ... }`:** the original's shape for a wait loop that starts with a test and then `b .L_test` into the loop; a plain `while` has no first test.
- **An inline constructor keeps `&local` in a register:** a `TNativeFileInfo` (TString8 and two ints) with an inline constructor that zeroes the two ints (`ASoundFileInfo`) makes ProDG keep its address in a saved register for the constructor, the call and the destructor; the plain struct is addressed from `r1` each time. The constructor can be empty and belong to a member: a local `TRenderContext::PROJECTIONPARAMS` whose centre and scale were `TVector2`s (empty `TVector2() {}`) kept `addi r29, r1, 8` from its declaration to the call; with plain float pairs it is `addi r4, r1, 8` at the call (AGUIDisplayContext::BeginScene, ABINKMoviePlayer::BeginRender).
- **An inline getter on a local keeps `&local` for a later call:** `oToken.GetType()` (inline, returns `m_eType`) instead of reading `oToken.m_eType` gives the inline call a `this`, so `&oToken` stays in a pseudo (`mr r19, r30` after the copy) and a later `Error(oToken, ...)` passes `mr r4, r19`; with the field reads that call recomputes `addi r4, r1, 8`, scheduled before `mr r3, r22` (PPropertyReader::GetValue, 2 off until every type test used `GetType()`, as OpenBarnyard writes it).
- **`v.Data()[i].f = Call(...)` vs `v.At(i).f = Call(...)`:** an inline accessor that returns the element pointer (`T *Data()`) puts the base in a pseudo before the call, and the index add (`add r9, r28, r29`) comes after the call at the store; with `At(i)` (or pointer arithmetic written out) the whole element address is computed before the call. If the original loads the base before a call and adds the index after it, use `Data()[i]` (APropShakable::PostCreate).
- **An inline wrapper's reference parameter keeps `&local` too:** `TVector4::DotProduct3(m_v, vNormal)` (static inline over the out-of-line `m_v.DotProduct3(vNormal)`) puts `&vNormal` in a pseudo (`addi r30, r1, 0x18; mr r4, r30`) that the following `TVector4 vReflect = vNormal;` copies from; calling the member directly passes `addi r4, r1, 0x18` and recomputes the address after the call (APropInteractable::UpdatePhysics, 16 off until both dot products used `DotProduct3`).
- **`v *= f` vs `v.Multiply(f)` (and `/=` vs `Divide`):** the operators are inlines over the same out-of-line call, but the extra inline level changes which registers and stack-slot addresses GCC keeps around the call. A tree-wide `tools/trysub.py` run (OpenBarnyard's `operator*=` / `operator/=`) matched Unk7F0B6614 fn_7F0B856C and AModelLight::BlendWithGlobal outright and brought TMath fn_7F290F14 from 267 to 19 differing instructions. When a near miss calls `Multiply(f)`, `Divide(f)` or `DotProduct3(v)` directly, try the operator or `DotProduct3` form.
- **An explicit empty virtual destructor stores the vtable:** a derived class without a written destructor gets an implicit one that doesn't set the vtable pointer before calling the base destructor; `virtual ~X() {}` does (the original's `fn_7F0446C4` and its siblings).
- **`#include <new>` in a unit that only has data:** without it the object has no "bad_alloc" at the start of `.rodata`, and the linked rodata is 8 bytes short (the unit's `.rodata` range starts at the string).
- **Several "bad_alloc" strings in one unit's `.rodata` mean several source files; none before the first function means the first file has no `<new>`.** A unit whose floats come before "bad_alloc" (0x7F1E37D8's first five functions) is a file without `<new>` followed by one with it: split `splits.txt` at the first function of the second file and move `.ctors`/`.dtors` with it.
- **Two consecutive stores of one kind come out in reverse source order:** `a = TNULL; b = TNULL;` emits `b` first when both are plain members (APlacedParticle's stop, AEntityFollowParticle's constructor); `Set(index, value)` needs the float assigned first to get the `stw` before the `stfs`. A chain `a = b = c = 0.0f` doesn't give a different order than three statements.
- **A class with an explicit `__asm__` label on its destructor breaks array destruction:** `AFleabotBoss`'s `m_aLegs[2]` failed with "no matching function for call to `__dt (int)`". Declare the destructor plainly and rename the symbol afterwards.

- **A non-polymorphic member array of a class with a non-virtual destructor is destroyed with flag 2; a base class gets 0.** An element type that *derives* from the effect class passes 0 to the base's destructor in the array's destructor loop; one that has it as a *member* (`AShrinkRayBeam::m_oBeam`) passes 2, as the original does.
- **`!(a < b)` in an early return gives the `blt`-to-the-next-test form** (`if (!(-lim < pos)) return GetFloat();`), which `a >= b` does not: the second form branches the other way with a `cror`. `TRandom::GetFloatMinMax(-1.0f, 1.0f)` is the `fadds f0,f0,f0` doubling plus a -1.0f loaded in each branch; `GetFloat() + fMinusOne` hoists the constant into a register.
- **A pointer variable per lookup stops GCC from folding the field offset into the base** (`pTo = &m_aoBeams[pBeam->m_iUnkA0]; pTo->m_pUnkA4` gives `add; lwz 0xA4(rX)`, where `m_aoBeams[idx].m_pUnkA4` gives `addi base,0xA4; lwzx`). Two induction pointers in a loop (`pFollower` returned, `pCheck` tested) come from keeping both variables in the source.
- **`x & (1 << k)` as a test becomes `sraw; andi. 1` unless the 1 is hoisted into a register by the loop** (the original has `li rN,1; slw r0,rN,k; and.`): not reproduced yet (`AShrinkRayEffect::SpreadBeams`).
## Findings from the walk-bar and TGUIElement units

- A `switch` over an enum with a case that does nothing keeps its compare tree: `case ElementType_Undefined: break;` in `TGUIElement::Assign` is what makes the original's `beq`, `ble`, `cmpwi 2` (without the case GCC tests `1` and `2` directly).
- `if (p) { ...; return x; } Error(...); return y;` puts the error block first in the output (the branch skips it); `if (!p) { Error(...); return y; } ...` puts it last. Pick the source order that gives the original's layout. `if (!p) { A } else { B }` likewise emits A first.
- `TString8::Format` returns `*this`: `TGUIManager::Error(str.Format(...))` leaves the address in r3 for the call (no reload), `str.Format(...); Error(str)` reloads it.
- A converting `static_cast` from a base to a derived pointer adds a null test; `(D *)((TUINT8 *)p - 0x10)` doesn't. The original's virtual calls on an `AEnemy` held as an `ANTCharEntity *` have no test.
- The list scheduler emits equally ready stores in a rotated order: the last two stores of a constructor come first, so write them earlier in the source. A float store whose value comes later in the chain (an `fsubs`) and one from an earlier load swap when written in the other order.
- A member struct with a user-declared `operator=` copies field by field; a plain structure is copied as one block (`lwz` of words 0, 3, 1, 2). `m_oRect = other` for a 16-byte plain struct gives the original's order.
- A static array of strings set from a table in the same static initialiser is: array constructor loop, then a loop of `SetString(table[i])` (`TPString8StaticArray<N>`).

## Out-of-line inline members and vtables of a unit's classes (Unk7F1D3A94)
- The in-class (inline) virtual functions of several classes, and their implicit destructors, are emitted after all the out-of-line functions, class by class in the order the classes are defined; the vtables come out in the reverse order. A string returned by an in-class function is written to `.rodata` when the class is parsed (before the strings of the out-of-line functions), even though the code comes last.
- A dtk `.rodata` label can swallow the start of the next unit's data: `lbl_80099C80` held the end of a neighbour and `"bad_alloc"` of the next unit, so the unit's real range starts at its `"bad_alloc"` and not at the first string. The string is 8-aligned only when the unit has 8-aligned data (doubles, vtables); a unit with only 4-aligned data starts at a 4-aligned `"bad_alloc"` (game/AMemoryPools.cpp at 0x80042F34). Check `0x6261645F` words before trusting a range start; a start with the wrong alignment shifts every 8-aligned vtable.
- A class that derives from `TSingleton<T>` has the 4 empty-base bytes at 0 and its constructor stores the singleton before it writes the vtable pointer (so a plain `ms_pSingleton = this` in the body is the wrong shape).
- `TVector4::Negate3()` for a flipped direction and `T2GUIElement::SetFlag(flag, bool)` (the shared store with `cmpwi 1`) are what the original code used; a test written as a value first (`TBOOL b = TTRUE; if (x == 1) b = TFALSE; if (b) ...`) makes ProDG keep the pointer induction and drop the counter.
- **A class whose first base is `TNodeList<T>::TNode` stores `this+4`, `this+8`, then 0 at `this+0` (before the member constructors).** That is the order the effect slot `APowerupEffect`'s constructor has; hand-written `m_pNext(this), ...` initialisers come out in declaration order instead.
- **A `switch` with only a few case nodes is a linear chain of range tests; with enough nodes GCC builds a compare tree** (`cmpwi 5; beq; bgt ...`). An empty `case 0: break;` is a node: the 12-case start function of `APowerupEffect` needs it to get the original's tree, and `case 0: break; case 1 ... 3: ...; case 4 ... 11: ...` gives `cmpwi 3; bgt; cmpwi 1; bge A; b end; cmpwi 11; bgt end; b B`.
- **A static `const float` array walked by a loop is one `.sdata2` object** (`li r5, sym@sda21` then `addi r5,r5,4` and a compare with `sym+4`): a loop that reads two constants through a pointer means an array, not two literals. Give it a global name with `__asm__("lbl_...")` and make its symbol the full array size.
- **A loop that tests `x != 0` on an invariant (`a_rModel.Length() != 0`) is unswitched** into two loops; the null assignment of a `TRef` in the else loop then reuses the saved condition register (`mfcr`/`mtcrf`) for its increment test. The same function with the test as the loop's first statement is not unswitched.
- **Named locals and operator temporaries share stack slots in a fixed order:** `TVector4 vA = X * a;` allocates `vA` first and the call's return temporary second, and a later `TVector4 vB = Y * b;` takes the first temporary's freed slot for `vB`. A local assigned later (`vSum = vA + vB;` declared before) is allocated at its declaration, which is how the original has `vPosition` at 0x8 and `vAround` at 0x18 below the temporaries.

## Source files merged in one unit, and which headers a file includes

- A unit whose `.rodata` has several `"bad_alloc"` strings is several source files; the code boundaries are found from what the rodata between two `"bad_alloc"`s holds: the float constants are in function order, the vtables come after them (a vtable for a class with all-inline virtuals comes before the constants of its inline members), and a file's own static-initialiser strings come last. A file with only a `"bad_alloc"` has code that needs no data.
- **Every included header can add to `.rodata`**: the `[ERROR] %s is to long...` text and the `TTextureFactoryHAL`/`TTextureResourceHAL` strings come from the stripped inline members of headers (`TSkeleton.h`, `TRenderName.h`, `ANTEntityManager.h`, `TTexture*`...). A linked unit has to include exactly the headers the original file did; check with `build/binutils/powerpc-eabi-objdump -s -j .rodata` on a manual `ngccc` compile before linking. The `[ERROR]` text starts 8-aligned after an empty `""` (one byte at +0xC after `"bad_alloc"`) and 4-aligned (+0xC) otherwise.
- **A second base's vtable**: ProDG reuses the base's own vtable when the derived class overrides nothing from it, and a fresh copy has the subobject offset (e.g. `-0x18`) in slot 0. A local vtable with the base's exact slots and a 0 in slot 0 is an intermediate class; give it one `inline virtual` slot redeclared with the base function's `__asm__` name and no body (game/AAIMoveProbe.cpp, `AMoveProbeFunctor`). Local vtables of classes with only inline virtuals come out in the reverse order of the class declarations.
- **Functions after the static initialiser:** a unit-local helper class (a collision query built on the stack) whose destructor and overrides sit *after* `__static_initialization_and_destruction_0` has only inline virtual functions and no `#pragma interface`. ProDG then writes its vtable and the inline functions as local copies at the end of the unit (destructor first, then the other members), and inlines the destructor (a single vtable store) where a local object goes out of scope. Declaring any virtual non-inline makes it the key function and moves it before the static initialiser (Nicktoons Unite `AFreezeRayFunctor`, game/AProjectileFreezeRay). That includes a virtual redeclared only to give it a base function's `__asm__` name: drop such declarations and let the slot inherit the base's (AProjectileFlare's `AFlareCollisionFunctor`).
- **A class with only inline virtual functions** (`#pragma interface` header + `#pragma implementation "NAME.h"` in one unit): the unit emits the vtable, then the inline members in declaration order. Definitions with `__asm__` labels have to be `inline` outside the class body.
- **A base class that must not emit its own vtable**: don't define its virtuals as `Base::Fn` (that makes the base's vtable appear in `.rodata`). Declare the slots in the derived class (same asm labels) and define them `inline` after it: they are emitted with the derived vtable, in declaration order.
- **A first base class with an inline constructor for the singleton store**: `ms_pSingleton = this` before the vtable pointer store means an empty base (`ACollisionManager2Singleton`).
- **Min of three floats through pointer variables** (`pfY = &v.y; pfZ = &v.z; pfMax = pfY; if (!(*pfY >= *pfZ)) pfMax = pfZ; pfR = &v.x; if (!(*pfR >= *pfMax)) pfR = pfMax;`) gives the original's loads-then-addresses order; the `&v.y`-then-`v.y >= v.z` form makes an `lfsu`.

## Findings from the camera controller unit (Init)

- A switch tree with the original's `cmpwi 4; beq; blt` shape (the case below 4 reached without its own compare) came out only after adding an empty `case 5: break;`: the extra node makes 4 the pivot of the upper half. The jump to the end is merged, so the case costs no code. Why: GCC 2.95 splits a switch's cases by count (the middle case becomes the pivot) unless every case value is printable ASCII (-1..127 with no control character), in which case it weighs them with a character cost table. Small state numbers such as 2, 3, 6, 7 are control characters, so the count rule applies and one extra case moves the pivot (Nicktoons Unite `AGoddardSaveState::OnUpdate`: an empty `case 1:` turns pivot 3 into the original's pivot 2).
- **The character cost table only applies to integer switch indexes.** A switch over an enum type always splits its cases by count, even when every case value is printable ASCII. So when an int switch over values such as -1, 8, 9 picks the wrong pivot, try switching over an enum. In Nicktoons Unite, `ADoomsdayTrooperBehaviour::ChooseAttack` returns `TUnkAttackId`, and slot 14's switch over it gets the original's pivot 8; switched as an int, the pivot is 9.
- A local that must live on the stack (floats the original stores and reloads around calls) is best declared as a `TVector3` and assigned member by member; plain `TFLOAT` locals stay in callee-saved registers. Stack slot order follows declaration order, so declare scratch vectors (`vDelta`) before the ones copied from the camera.
- A literal bound to a `const T &` (e.g. passed to `TMath::Max`) makes ProDG copy it through a memory temporary with `lwz`/`stw` (integer registers), as the original does for such temporaries; a plain `1.0f` is kept in a float register. Don't fake that with a meaningless call such as `TMath::Max(1.0f, 1.0f)` (tried in fn_7F072400 and removed: not natural code).
- Loops over a `T2DList` with the original's `bl Begin; bl End` shape need `Iterator it; Iterator end;` declared first (their default constructor zero-stores both) and `it = list.Begin(); end = list.End();` (each result is built in a temporary, then copied).
- `T2DList::Begin()` and `End()` are out-of-line copies (the two-word and four-word functions at the end of a unit's list copies); `Iterator(const T2DList *)` and `Iterator(Node *)` are not what the original calls there.
- `if (a) {A} else {B}` puts B first in the object when the test is written the other way round; when the original's else-branch directly follows the loop, write the condition as the negation (`if (uiArea >= uiAreas) {B} else {A}`).

## Idioms found in the Unk7F21863C pieces
- A loop `for (i = 0; i < 4; i++) v[i].Rotate(a)` is strength-reduced to a pointer that is compared with the end pointer using a signed `cmpw ... ble` (Unk7F21B410's corners); a pointer loop written with `<=` gives `cmplw`.
- A float local initialised from a constant in a constructor's mem-initialiser list (`m_fTime(0.0f)`) is loaded into a callee-saved float register before the base constructor call; the same constant assigned in the body is loaded after it.
- `if (!(a <= b))` is what gives `fcmpu; cror un,eq,lt; bso` (skip when the compare is not strictly greater); `a > b` gives a plain `ble`.
- A virtual call through `((T *)((TUINT8 *)base + 0xB8))->F()` folds the offset into the vtable load (`lwz r9,0x100(r3)`); the original's `addi r3,r3,0xB8; lwz r9,0x48(r3)` needs a named local pointer first.
- Two floats copied from one object to another are `dst->Set(src->x, src->y)`; a plain struct copy of an 8-byte class becomes two `lwz`/`stw`.
- Functions that return a pointer or `0` can differ in where the `li r3,0` goes (before the `beq` or in a block after the success path); it was not reproduced by early return, an extra result variable or an else branch (AParticleManager's `TakeEffect` and `StartEffect`).
- `TString8 oName;` calls the one-argument constructor with a null allocator (`__8TString8P11T2Allocator`); `TString8 oName(TNULL)` picks the `(TINT, T2Allocator *)` one.
## Switch on an unsigned value, struct copy forms, and statement-order hill climbs (particle units)

- `switch (a_uiMode)` with a `TUINT` selector and a `case 0` makes the tree `cmpwi 1; beq; cmplwi 1; blt; cmpwi 2; beq ...`; a `TINT` selector gives `cmpwi 1; beq; bgt; ...`. When the original has `cmplwi rN, 1; blt`, the selector is unsigned.
- A local `TVector2 v = *p;` (the user-declared copy constructor, float loads and stores through the stack slot) keeps the local's address out of a register; `TVector2 v; v = *p;` (implicit `operator=`, word copies) makes GCC hoist `&v` into a register used by every later call. Which one the original used shows in whether the second store goes to `4(rN)` or to `0x14(r1)`. Even with identical copies, the choice moves the floating-point registers of the arithmetic that follows (`TMath::LineVsLine2D`: `TVector2 vLine1 = a_rcEnd1; vLine1 -= a_rcStart1;` matches, declare-then-assign is 14 instructions off in register numbers only).
- `TArray<T *>::Resize` takes the minimum through `TArrayMin` (the `if` form: `mr; lwz; lwzu; cmpw` with the operands swapped against the original in the page arrays). The ternary form `a <= b ? a : b` in a private array class gives the original's registers (`TParticleBlockArray`, `TBlockPointerArray`).
- A run of independent member stores in a reset function (28 default values in `ASplashParticles::Unk12`) has one source order that gives the original's schedule, and the original's `addi rN, r31, off` pointer registers show an inline `TVector4::Set(...)` of a member vector. Find the order by script: compile each swap of two statements with `tools/fncmp.py FILE SYM TARGET -q -- -fno-repo`, keep the swap if the differing count drops, repeat until it stops (about 2 rounds of 400 compiles, each 0.6 s).
- A block of independent local computations (positions from a rectangle and margins) has one source order whose register allocation matches: the scheduler hides the order, but the register numbers follow it (which value gets the volatile `r12` and which a saved register). Write every permutation as a whole file and run `tools/fncmp.py SRC SYM SYM --sweep FILES...` (720 orders of 6 statements compile in about 5 s; split more than ~2000 files into chunks, or the argument list is too long). Five GUI `Paint` functions went from about 40 to 2 differing instructions this way.
- A field read through an inline accessor (`oOffset.GetWidth()`) uses the object's address register (`lwz r0, 0x8(r30)`, `this` of the accessor); the plain field read (`oOffset.m_iWidth`) addresses the stack directly (`lwz r0, 0x10(r1)`).

## Findings from the named animation unit (Unk7F022DFC / ANamedAnimation)

- **`extsh r3,r3; mr r11,r3; sth r3,N(rX); cmpwi r11,-1`** after a call whose result is a short sequence number comes from an *inline function that returns `TINT16`* (`static inline TINT16 Id(...) { return p->GetId(...); } m_s = Id(...); if (m_s == -1)`). A `TINT16` local, an `(TINT16)` cast or a short return type on the callee itself give `extsh r3,r3; sth; cmpwi r3,-1` (no copy) or `extsh r11,r3`.
- A **dynamic vector without a virtual destructor** (the word after its five data words is an ordinary member) is a `T2DynamicVectorData` subclass with its member functions defined outside the class (`T2DataVector`): the instances are then the original's out-of-line `Clear`/`Reserve`/`Grow`/`Capacity`/`Iterator`/`InsertBefore` copies, in the order the unit first needed them.
- A **stripped function's `printf` text** sits after the float constants of the functions written before it; keep a `TSTRIPPED` member at the end of the unit and don't include headers with `TSTRIPPED` inline members that add strings (`AAnimationBreakpointSound.h`: an empty string).
- A constructor that is called out of line by other units (`fn_7F023748`) and builds a global in the same unit is a normal non-inline constructor (the global's `__static_initialization_and_destruction_0` calls it); callers that wrote `Initialise()` after the declaration get the same call from the constructor.

## The game's operator delete and include order

- `toshi/TMemory.h` defines the game's global `operator delete` inline (it calls `TFree`). A unit whose destructors free the object (`andi. r0, flag, 1; bl TFree`) must include it: without it the call goes to `__builtin_delete`, which nothing defines (ngcld resolves it to 0; `tools/check_link.py` reports it).
- Include `toshi/TMemory.h` **before** any header whose inline code deletes something. If GCC sees a use of `operator delete` first, it later emits the inline definition as a local out-of-line function `__builtin_delete` at the end of `.text`: the object grows by one function, every later address shifts, and the build fails the `OK` check (game/ALocaleEnumMap.cpp, the locale name table).

## Addends written into data words

- ProDG's assembler writes `RELA` relocations and *also* stores the addend in the relocated word of a data section: a static pointer to a string at `.rodata+0xC` holds `0x0000000C` in the object. ngcld uses only the `RELA` addend (the game links the same either way), but dtk's objects of the original hold 0 there, so objdiff counted the bytes as different and code that loads such a pointer (`lwz r0, s_wsz@sda21`) failed the strict report. `tools/prodg_cc.py` now zeroes those words after compiling (`clear_data_addends`, only `R_PPC_ADDR32` in non-code sections, only when the word equals the addend). A full rebuild with it still gives both `OK`s.
- Wide string literals: `L"..."` makes 4-byte characters here. Write them with `TS16_LITERAL("\000a\000b\000")` (the last `\000` and the implicit terminator make the 16-bit null).

## Findings from the GUI system unit (AGUISystem)

- **A temporary passed to an inline function by `const T &` gets its address in a register.** `m_pTextureFactory->SetPath(TString8("..."))` with an inline `SetPath(const TString8 &a_rPath) { m_oUnk14 = a_rPath; }` gives the original's `addi r29, r1, 0x8` once and `mr r4, r29` / `mr r3, r29` for the assignment and the destructor. Writing the assignment out (`m_oUnk14 = TString8(...)`, or a named local in a block) gives `addi rX, r1, 0x8` at each use, and the full-expression temporary also took an extra 8-byte stack slot.
- **Order of locals decides which saved register each loop constant gets.** `TClass *pClass = &X::ms_oClass; const TCHAR *szName = "..."; Create(pClass, szName, TNULL);` inside the loop matched the original's `r22`/`r21` for the two `lis` halves; the literal arguments in the call, or the locals in the other order, swap them.
- **A run of zero stores in a constructor body came out rotated:** with `a = 0; b = 0; ...; z = 0;` the compiler emitted `z` first and then `a`.. in order. To get the original's order, the store that must come first was written last (`AGUISystem::AGUISystem`, the stores at 0xB0-0xD4).
- **A 16-byte aligned member rounds the class size up.** The original allocates `TViewport` with 0x440 bytes and its subclass's data starts at 0x440, while its vtable pointer is at 0x430: the projection matrix in its render context is `__attribute__((aligned(16)))`, which pads the class from 0x434 to 0x440.
- A template's static member that should be a plain defined object in a `-fno-repo` unit (here `TSingleton<AGUISystem>::ms_pSingleton` in `.sdata`) needs an explicit specialisation: `template <> AGUISystem *TSingleton<AGUISystem>::ms_pSingleton = TNULL;`. Without it nothing is emitted.

## Findings from ATimmy

- **A global's full address in a saved register (`lis r9; addi r30, r9, X@l`, then `mr r5, r30` and later `mr r4, r30`)** comes from passing the global by reference to an inline function that uses it twice or passes it on. Written directly at both calls, GCC shares only the `lis` and repeats the `addi` at each use. ATimmy slot 141: `static inline AToshiAnimationRef *FindAnim(AAnimatableObject *a_pAnim, const TPString8 &a_rName)`.
- **Global first in `==` gives `cmpw r0, r11`:** `g_strX.m_oString == pFrame->m_strName` loads the global into r0 and compares it first; the other order gives `cmpw r11, r0`.
- **A known zero reused for a store:** after `cmpwi r28, 0; bne` the compiler stores `r28` for a later `= 0` on that path (`stw r28, 0x524(r31)`); the source has a plain `= 0`.
- **`new T` with the wrong `li r3, N`** means the class's declared size is wrong: pad the header class to the original's size.

## Findings from AGhost

- **The order of a virtual function's float and integer parameters shows in the caller's scheduling.** Floats go to f1/f2 and integers to r4/r5/... whatever their order, so a wrong order still links, but the caller's argument set-up is scheduled in parameter order: `lfs f1` before `mr r7` means the float parameter comes before the pointer one. AEnemy's slot 173 matched in all four callers only with `(const TVector4 &, TFLOAT, TFLOAT, TINT, TINT, TVector4)`; trying the orders of the later parameters found it.
- **A by-value `TVector4` parameter:** the caller copies the vector (`TVector4::VEC_ZERO`'s four words) to its stack and passes the copy's address. A named `TVector4 vZero = VEC_ZERO;` passed by const reference gives the same copy but keeps its stack slot for the rest of the function.
- **Temporaries in an `if` condition live until the end of the `if` statement.** When the original reuses the stack slots of a call's temporary arguments for later locals, the call was its own statement: `ACollisionObject *pHit = pCollision->CollideRaySolidFast(GHOST_CHAR->GetCentre(), ...); if (pHit == TNULL)` (AGhost `MeleeSwing`, AGhostPirate `MeleeSwing`). The reverse: when a call's temporary in a branch gets a new slot instead of the condition temporary's, the call is in that `if`'s `else`. If the original reaches that one copy of the call from two tests (a null pointer and a failed facing test), the source repeats the null test in a second `if` (`if (p) { v = ...; } if (p && Dot(v, Get()) > 0) {...} else Call(Get());`); jump threading merges the null paths (APlayerEntity `fn_7F0A07C4`).
- **`a == 5 || a == 6` becomes one range check** (`addi r9, r9, -5; cmplwi r9, 1`); a local, a switch, `!=` with `&&` or the constant first all fold the same way. The original's separate `cmpwi 5; beq; cmpwi 6; bne` comes from an inline getter (`GetUnk430() == 5 || GetUnk430() == 6`, AGhost slot 179), as the vault's "adjacent-constant compares" note says. Inside a longer `||` chain (`x == 0x83 || a == 5 || a == 6`) the tests also stay separate.
- **Two shapes of `TVector4` subtraction:** in most of the game (ADanny, Unk7F06A114, Init, AGhost slot 138) each difference is stored as soon as it is computed, which is the header's `operator-`. In AGhost `OnPlayerAttack` and `OnShieldHit` and AGhostPirate `MeleeSwing` all three differences are computed before any store. A `Set(x - o.x, ...)` operator- gives that shape but loses six verified functions elsewhere, so the header keeps the first form; the source of the second shape is still unknown.
- **`!(a >= b) ? a : b` in a `TFLOAT` local** gives `fmr f13, f0; fcmpu; cror un, eq, gt; bso; fmr f13, f31` (the default value first). `TMath::Min` (by reference) forces both values to memory.
- **An override that ignores its arguments still declares them** when a caller passes them: AGhost slot 179 passes its three arguments to AGhostBehaviour's slot 67, which only calls another member.

## Findings from ASSeqController

- An object whose class has a user copy constructor is given an 8-byte
  aligned stack slot, even when it is one pointer. A user destructor alone
  (an empty `~Iterator() {}`) keeps the object in memory but packs it at 4.
- `TDList<T>::Iterator` has an empty destructor and compares through
  `operator T *()` (OpenJPOG's). With a `TBOOL operator!=` the loop test
  becomes `li 1 / cmpw / li 0 / cmpwi`; with the conversion GCC tests the two
  pointers directly and copies the test to the top of the loop.
- A temporary that an inline member function is called on (`Get().GetId()`,
  `Get().GetMesh().Length()`) keeps its stack slot until the end of the
  enclosing statement, including every `else if` of an `if` chain. Reading a
  member of the temporary directly (`Get().m_strId.m_pBuffer`) frees the slot
  after the condition. The slot offsets of later temporaries show which form
  the original used.
- `a || b` where both sides build temporaries with destructors adds cleanup
  flags (`li rN,1`); two `if`/`else if` tests with the same body do not.
- A by-value class parameter: the caller copies a named object to its stack
  and passes the copy's address, but passes a function's returned temporary
  straight through. A copy before a call is the sign of a by-value parameter.

## Findings from AMiniFleabot

- An inline accessor that returns a reference (`const TVector4
  &GetTranslation() const`) puts the member's address in a register before
  the other operands are evaluated (`addi r28,r31,0x70` before a call,
  then loads through r28). Reading the member directly folds the offset
  into each load. The register holding `&member` is the sign.
- A file-local inline that takes the entity pointer
  (`GetModelRef(ANTWorldEntityAnimated *)`) gives the base pointer its own
  register (`addi r9,r31,0x10; lwz r11,0xd0(r9); mr r28,r9`) that a later
  `ANTCharEntity *pChar = this` shares. Reading `m_pAnimD0` directly folds
  the base offset into the load.
- A float constant held in a callee-saved register across a call it is
  not an argument of (`lfs f31,...` before the call, `fmr f1,f31` after)
  is a local initialised before the call: `TFLOAT f = 0.0f; Call1();
  Call2(f);`. A literal argument is loaded after the call.
- A literal passed to a `const TFLOAT &` parameter gets a temporary at the
  top of the frame (after every local), not a named slot.
- A `TVector4 v = Func();` constructs in place; the original's copy from a
  temporary (`lwz` from 0x28, `stw` to 0x18) comes from a declaration
  followed by an assignment (`TVector4 v; v = Func();`).


## Findings from AEnemy

- A virtual call through a base subobject puts `this+0x10` in a
  callee-saved register. A field read through `ANTCharEntity *pChar = this`
  declared in the same block reuses it (`lwz r0,0x294(r29)`); a `pChar`
  declared earlier in the function gets its own register and a copy
  (`addi r27,r31,16; mr r29,r27`). Declare `pChar` just before its first
  use, once per block, and keep the virtual calls on `this`.
- Two `TBitField::Set(n, TFALSE)` calls in a row compile to one
  `rlwinm` (both bits cleared at once) through a register holding the
  word's address; `m_Values[0] &= ~mask` uses an offset from `this`.
- `switch (x) { case 4: case 5: case 6: ...; case 7: case 8: case 9: ... }`
  gives `cmpwi 4; blt; cmpwi 6; bgt; ...`. The `if (x >= 4)` form gives
  `cmpwi 3; ble`.
- Members set in the constructor's mem-initialiser list are stored before
  the next member's constructor runs (a `TBitField` clearing loop); set in
  the body, they are stored after every member constructor.
- A local object constructed in one statement from a `?:` expression (a
  two-argument constructor) gets its stack slot before the locals of an
  inline function called inside that expression (`FindComponent`'s
  iterator); declared first and assigned field by field, its slot comes
  after them.
- A comparison result used by a later call (`Start(i, fSide >= 0.0f)`)
  and computed before a `switch`/`if` chain must be a `TBOOL` local
  computed before the chain: written in the call, it is computed after
  the chain and cross-jumped with other cases' calls.
- `TBOOL b = TTRUE; if (!(x & m)) b = TFALSE; if (b)` gives the original's
  `li r11,1; andi.; bne; li r11,0; cmpwi r11,0`; the `b = TFALSE` first
  form puts `li 0` first.
- An inline parameter is not constant-folded, so a helper like
  `(a_fUpper - a_fLower) * GetFloat()` called with `(0.0f, 100.0f)` keeps the
  `fsubs` of two loaded constants (`TRandom::GetFloatRange`).

## Findings from AEnemyBehaviour

- **Inline constants aren't canonicalised:** `i < m_aTasks.GetCapacity()`
  (an inline returning 5) keeps `cmpwi 5; bge`; a literal `4 >= i` style
  compare gives `cmpwi 4; bgt`. GCC 2.95 inlines at the RTL level, after the
  tree folding that would rewrite the constant.
- **Prologue parameter copies follow the declaration order:** the moves
  that save incoming parameters (`mr r27,r4`, `fmr f31,f1`) come in the
  order the parameters are declared, across the int and float register
  files. If the original copies a float before an int, the float was
  declared first. The registers stay the same, so callers keep working;
  only the mangled name and the source order of arguments change.
  (APopperVacuum `Update(TFLOAT, TVector4 *, TVector4 *, const
  TVector4 &)`; AWeapon `HitEntitiesInFront(const TVector4 &, TFLOAT, TINT,
  TFLOAT)`, which also fixed the call in AWeaponCleftBoyWonder.)
- **Indexed-access operand order:** `p[i]` through a pointer local gives
  `lwzx rD,rIdx,rBase`; a member array indexed directly, an inline
  `T &operator[]`, or `T *pElem = &p[i]; *pElem` gives `lwzx rD,rBase,rIdx`;
  Toshi's `(T *)(i * sizeof(T) + (TUINT)m_pData)` (dynamic vector
  `At`/`PushBack`) gives `add rD,rOff,rBase`. A lone swapped indexed load
  or `add` is usually one of these (19 functions matched this way).
  Calling an inline member function on an element of a member array
  (`m_pParameters[i].GetName()`, `m_pRootComponents[i].GetMarginLeft()`)
  also gives `add rD,rOff,rBase`; the field read directly, a pointer local
  or a reference local give base first. Index again at every use instead of
  caching the element (TGUIStyle `Serialise`, `HitTest`, `Paint`,
  `DeclareParameter`).
- **Write a counted loop over a member array as `for (i = 0; i < n; i++) a[i].F();`:**
  GCC strength-reduces it to the pointer and count-down form the
  disassembly shows (`addi rP,rP,size; subic. rN,rN,1; bne`), but a
  hand-written pointer `do { if (p->G() == 0) p->F(); p++; } while (--i)`
  lets the scheduler hoist the call's `mr r3,rP` above the `bne` (two lines
  off). (ADPL1RatCatchingState's three rat loops.)
  The same holds with no array: a `subic. rN,rN,1; bne` loop around a call
  that counts 1024 times is `for (i = 0; i < 1024; i++)`. A hand-written
  `for (i = 1024; i != 0; i--)` gives the same loop but gives the counter
  its register before the body's constants (`li r30,0x400` before
  `li r29,0`, not after). (AAINodeHash::AddFreeRefs.)
- **A local holding the constant isn't canonicalised either:** `TINT iFirst =
  0x16; ... x >= iFirst` keeps `cmpwi 0x16; bge`, where `x >= 0x16` becomes
  `cmpwi 0x15; bgt` (the value is propagated at RTL level, after folding).
  When the original's `bge`/`blt` constant is not the one a literal would
  give and no inline is in sight, try a local declared at the top of the
  function (ANTCharEntity `fn_7F079990`, ACalamitous `PlayStateAnimation`; the
  permuter found both as a dummy temporary).
- **`T2Array::operator[]`** (a member array behind an inline accessor)
  computes the array's address first (`addi rB,this,off; slwi; lwzx rD,rB,rI`)
  and doesn't fold `[n - 1]` into the displacement (`subi; slwi; lwzx`). A
  plain member array gives `slwi; add; lwz off(r)`. `APlayerManager`'s player
  array is one (`GetPlayer`'s base/index register order).
- **A member array of `TString8` (or any class with a destructor) in a
  `T2Array<T, N>`:** the owner's destructor runs the array's element
  destructors in a loop either way, but a plain `TString8 m_a[16]` keeps the
  array's address in r0 (`addic. r0,r30,off` and a later `mr r29,r0`) while
  the inlined `T2Array` destructor puts it straight in a saved register
  (`addic. r29,r30,off`). Through `operator[]`, a `m_a[i].m_iStrLen` test
  becomes `clrrwi.`; the original's `srwi.` is `m_a[i].Length()`
  (ABikiniBottomRebelEntity, ATriggerCounter).
- **A struct element with a constructor** makes the containing class's
  constructor build the array with a counted (`mtctr`/`bdnz`) pointer loop.
- **`TBitField::IsSet(n)` with a constant bit** compiles to
  `addi r9,this,0x1c; lwzx r0,r9,rZ`, where rZ is any register already known
  to be 0 (an `IsA` result after its `beq`, or a loop flag).
- **`bool b = expr;`** gives `li 1; test; bne; li 0`, and `!b` for a `bool`
  gives `xori r3,r3,1`. `bool` is 4 bytes with this compiler, so a field
  read with `lwz` then `xori 1` is a `bool`.
- **`p->IsA(&X::ms_oClass)`** (TObject's inline) loads the class address into
  a saved register before the `GetClass` call; `p->GetClass()->IsA(...)`
  loads it after. `IsExactly` is `GetClass() == &X::ms_oClass`.
- **`p->IsExactly(v[i])`** loads `v[i]` before the `GetClass` call (the
  inline's argument is evaluated first); `p->GetClass() == v[i]` loads it
  after.
- **A search loop whose found block sits inside the loop** (the earlier
  `if (empty) found = true;` and every other match jump into it):
  APropTrigger's class check is `if (!match1) { if (!IsA) continue; if
  (!match2) continue; } bFound = TTRUE; break;`. Writing each match as
  `if (match) { bFound = TTRUE; break; }` lays the loop out differently
  (the found block moves before the loop or after it).
- **An unused postfix `it++`** that returns a copy still stores the old node
  to a stack temporary; `++it` doesn't. Give iterators both and use the one
  the original's code shows.
- **Return order:** `if (p == NULL) return -1; return F(p);` lays out the
  `F` path first; write the test the other way round for the other order.
- **A singleton held in a local** before a call whose result indexes it
  (`APlayerManager *p = ms_pSingleton; p->GetPlayer(F(x))`) is loaded before
  the call into a saved register; written inline, it is loaded after.
- **A flag computed in an inline helper** (`return a || helper();` where the
  helper has its own `TBOOL` local) gets a different register from the same
  flag as a local of the caller: the two flags' registers swap.
- **Pointer parameters:** a parameter declared `TINT` and cast to
  `const TVector4 *` gives a different float register order from a real
  `const TVector4 *` parameter (the `(TINT)&v` call sites become `&v`).
- **`v.Negate3(v)`** (Barnyard's two-argument form on the same vector)
  schedules the preceding copy differently from the one-argument `Negate3()`.
- **A merged duplicate tail keeps its argument move.** `if (a || b) {F();
  return 1;} else if (c) {G(); return 0;} else {F(); return 1;}` puts `G`
  first, `F` once at the end, and keeps `mr r3,r31` before both calls:
  the calls follow labels at reload time, so the `this` copy in r3 isn't
  reused. `if (!a && !b && c) {G(); return 0;} F(); return 1;` drops the
  move before `G`.
- **`if (!(f >= c))`** (and `!(f <= 0)`) compiles to `cror un,eq,gt; bso`
  to the else block; `f < c` gives `bge` instead. A `TBOOL` local declared
  (and set to 0) first in the function is set with `li` before the first
  call, into a saved register.
- **A class passed by value mangles with `G`:** `f(ADeviceCommand)` is
  `f__...G14ADeviceCommand`, not `...14ADeviceCommand`. The caller copies the
  object to a stack temporary and passes its address (a returned temporary
  is passed without the copy).
- **`if (p) return p->F(); return 0;`** puts the null case first
  (`bne; li r3,0; b`); `if (p == NULL) return 0; return p->F();` puts it
  last.
- **`T *p = a ? a : F();`** into a new local, then `if (p == NULL) return`,
  keeps one null test that later code can reuse: a base-class conversion of
  `p` in a loop (`p != q` with `q` of a base type at offset 0x18) reads the
  saved test from `cr4` (`mfcr`/`mtcrf` in the prologue/epilogue). Writing
  `if (!a) a = F(); if (!a) return` on the parameter lets GCC thread the
  first test into the second (`mr.` twice), and the loop tests again.
- **Stack slots of locals follow declaration order, and a local declared
  after a statement reuses that statement's freed temporary slot** (same
  type). Where a local is declared decides the frame layout: in slot 51,
  `TVector4 vDir = a - b;` right after `*a_pOut = F();` reuses `F`'s return
  slot, and `vTry`, `vPoint` and `vHit` declared together after `vDir` give
  the original's 0x100 frame. `x = a + b` into an existing variable takes
  two copies (temporary, then a copy for `operator=`); `T x = a + b` takes
  one.
- **Loop exits:** `if (ok) { ...; return TTRUE; } Mark(); /* next */` puts the
  success blocks out of line as the original does; `if (!ok) { Mark();
  continue; }` before the success code moves the failing block instead.

## Findings from ACalamitous

- **Reading a member vector through a `const T &` local** makes an inlined
  `operator-` load x, y and z first and then store them; reading the member
  directly interleaves the loads and stores.
- **`if (a) X; else if (b) X;`** keeps the `1` of a later `1 << i` in a
  register (two uses); `if (a || b) X;` folds it into `rotlw`.
- **Bit-field setters on a `u16`:** `x = (TUINT16)((x & ~(3 << 2)) | (0 << 2))`
  (the GameCube SDK's `CARDSetIconSpeed` macro shape) keeps the 32-bit mask
  `rlwinm rN,rN,0,30,27`; the same update without the cast (`x &= ~0xC`,
  `(x | 3) & ~0xC`) gives `andi. rN,rN,0xFFF3` (game/GCSaveFileState.cpp).
- **A zero test before a `switch`:** `cmpwi 0; beq end` followed by the
  compare tree of the other values is `if (x == 0) break; switch (x) {...}`;
  `case 0: break;` puts 0 inside the tree instead (GCDeleteFileState::Unk27).
- **Storing one of two constants through a pointer:** `if (c) p->m = -2;
  else p->m = -3;` gives `cmpwi; li r0,-3; bne; li r0,-2; stw r0`. The `?:`
  form loads the first constant into another register before the compare.
- **Which copy cross-jumping keeps:** when whole `case` blocks are
  identical, GCC keeps the last one in source order and turns the earlier
  copies into jumps to it. So when a switch's early cases jump forward into
  another case's block, write every case in full, in the order of the blocks
  that survive (`GCCheckCardState::Unk27`: four nested switches, each `case 0`,
  `case -13: case -6`, `case -5`, `case -2`, `default`). A copy that differs
  only in the register holding a pointer stays, and jumps into the later block
  after its first differing store.
- **Switch case order sets the block layout:** the order the cases are
  written in is the order of their blocks (UpdateTurretFire: 0, 2, 1, 3;
  SetState: 0xAA, 0xA2, 0xA1, 0xA3...0xA7, 0xA9, 0xA8).
- **`TObject::IsA` inline vs `GetClass()->IsA(...)`:** the inline loads the
  class address before the virtual `GetClass` call; the explicit form after.
- **`0.010000001f` in `.rodata`** is `0.1f * 0.1f` folded.
- **A by-value accessor** (`TVector4 GetUnk1A0() const`) makes a temporary
  copy; a reference accessor or a direct read does not.
- **`memset` declared `extern "C" void *memset(void *, int, unsigned, ...)`**
  gives the `crclr` before the call that the original has.
- **The base conversion of `this` has no null check.** A cast of another
  pointer (`(ANTWorldEntity *)a_pBoss`, or `(ANTWorldEntity &)*a_pBoss`)
  does. When the original calls a base-class inline on a parameter with no
  null check, the call is inside an inline member of the derived class
  (`a_pBoss->GetSchedule()` returning `FindComponent<...>()`).
- **A one-word clearing loop in a constructor**
  (`li i,0; ...; stw 0,0(p); subi p,p,4; addic. i,i,-1; bge`) is a
  `TBitField<32>` member's constructor; the members before it in the
  constructor's body are member initialisers.
- **A pointer kept in a second register** (`addi r30,r31,0x10; mr r28,r30`)
  is a local `Base *p = this` declared after the first uses of `this`
  converted to that base: the earlier uses take r30, the later ones r28.
- **Loops over a component list that keep the iterator and the end on the
  stack** (`stw r0,0x54(r1); stw r25,0x50(r1)`) declare the end as its own
  iterator (`Iterator end = &m_oRoot; ... it != end`), as `FindComponent`
  does; `it != &m_oRoot` keeps both in registers.
- **Early `return TFALSE` that branches to a shared `li r3,0` at the end:**
  the original nests the work under the opposite test and has one
  `return TFALSE` at the end. Two early returns put `li r3,0` before each
  branch.
- **Unresolved:** slot 6's component-flag loops index the `TBitField<32>`
  at 0x50 of the sequence slot with `1 << i` and no word-index division,
  but the clear branch still uses `lwzx` with a register known to be 0.
  Neither `TBitField::Set` (division) nor a raw `m_Values[0]` (no index
  register) matches.
- **dtk misses an `@ha` relocation** when a cross-jumped tail separates it
  from its `@l` (two paths share the `lfs ...@l(r9)`): add it with
  `add_relocations` in `config.yml`.

## Findings from ACrocker, APlankton, APropDoor and the prop units

- **A reference to a member vector** (`const TVector4 &rcPosition =
  m_vTranslation;`) lets the scheduler hoist the member's y/z loads above
  stores to stack locals (APlankton Unk180, MoveToDestination, ACrocker
  Tick). It also fixed APropSwitchSlamRepeating's distance test.
- **Assignment vs initialisation:** `TVector4 v; v = c ? A : B;` goes
  through an address register; `TVector4 v = ...` does not.
- **An if/else with two `operator-` expansions** (cross-jumped) matches where
  a ternary of lvalues does not.
- **Arrays of empty-constructor types** (`TVector4`, `TMatrix44`) each emit an
  empty count loop: count the loops to tell arrays from single locals.
- **Locals declared per `case`** share one stack slot; one declared outside
  the `switch` keeps its own. An explicit empty `case N: break;` reshapes the
  binary search tree of the switch.
- **`for (...) { if (!x) { ...; break; } }`** matches where the same loop
  with `return` does not.
- **`!(x <= K)`** gives `cror un,eq,lt` + `bso`; `!(x >= K)` gives
  `cror un,eq,gt`.
- **`x *= 2.0f`** compiles to `fadds f0,f0,f0` (no constant).
- **A field reached through an inline accessor that returns a reference**
  (`m.AsBasisVector4(BASISVECTOR_UP).w *= 2.0f`) puts the sub-object's
  address in a register (`addi r9,r31,0x20; lfs f0,0xc(r9)`); the plain
  field (`m.m_f24`) folds the offset (APlankton's constructor, APropDoor's
  slot 34).
  With several rows set one after another, the accessor also derives one
  row's address from another (`addi r9,r11,32`); `((TVector4 *)&m)[r].Set(...)`
  gives every row its own `addi rN,r30,off` and folds element 0 into
  `stfs f0,off(r30)` (ASkyDome's constructor).
- **Calling a method and then storing a field on one array element in a
  loop:** `a[i].F(); a[i].m_p = x;` makes two induction pointers (a `stwx`);
  an inline setter (`a[i].SetOwner(x)`) shares one pointer and keeps the
  count-down loop.
- **A temporary passed to an inline operator's `const &` parameter is
  copied** into its own stack slot (`rcPosition + VEC_NEGY * y`: the
  product's x/y/z copied as words, w later), which the original showed.
- **TRef copy vs TRef from a pointer:** the copy constructor stores the
  null *before* it reads the source pointer; `TRef(T *)` reads the pointer
  first (an inline's argument is evaluated before its body). The order in
  the original told that `AToshiAnimationInterface::m_pNamedAnimationSet` is a
  `TRef<ANamedAnimationSet>` member (its destructor's release is then the
  member's own: after jump threading it has the shape of `Release()`).
- **A TRef returned by value and used as a call temporary**
  (`x.GetNamedAnimationSet()`, `m_pAnimD0->GetModelRef()->F()`) is built in
  the call's return slot: no register holds its address, and each later
  TRef in the same stack slot computes its own (`addi r28,r1,8;
  mr r25,r28`). A named local TRef makes one hoisted address register
  that every later TRef in that slot reuses. For a raw pointer, a small
  inline that returns `TRef<T>(p)` gives the same return-slot form.
- **Call temporaries vs a block:** `if (m_p->F(&s, GetModelRef()->G(), v)
  == 1)` loads `m_p` before the TRef temporary is built; a block with a
  named TRef loads it after.
- **Inside a `new` expression the allocation comes first:**
  `m_p = new A(TPString8::Create(...GetModelRef()...), this);` calls
  `TMalloc` before the pool and the model ref (APropTrampPlatform).
- **Members a TPString8 member's constructor sets** are stored before the
  constructor body's stores; put the plain members in the initialiser list
  to get the original's store order (APropTrampPlatform).
- **Unused float constants between two functions' pools** are stripped
  members: a `TSTRIPPED` function returning the constant restores them
  (APropDoor: `0.0f` after the per-frame update's, `-1.0f` after slot 34's).

## Unit boundaries, `.sdata` sizes and string alignment

- **Every unit's `.rodata` starts with `"bad_alloc"`.** A `"bad_alloc"` in a
  gap between two units' `.rodata` marks a unit of its own. ATimmyWeapon's
  first two functions (the "PowerupData" loader) were such a unit
  (game/APowerupDataFile.cpp), and a second `"bad_alloc"` right after it is a
  unit with no code at all (game/Unk8008C860.cpp, which also owns 8 zero
  bytes of `.sdata`).
- **`.sdata` holds objects of up to 8 bytes.** A 12-byte object goes to
  `.data` and the code addresses it with `lis`/`addi`, so an `@sda21`
  access proves the object is at most 8 bytes.
- **The "[ERROR] %s is to long" string after `"bad_alloc"`** is 8-aligned
  (4 zero bytes between) when `toshi/TRenderName.h` is the first header after
  `<new>`; through `toshi/TSkeleton.h` first it is only 4-aligned.
- **Inline members defined in a header leak their strings into every unit
  that includes it.** Define a stripped inline whose strings belong to one
  unit in that unit's `.cpp` (ARibbonParticlesView's two ribbon strings live in
  APickupSolid.cpp).
  This includes a constructor's member initialisers: `ASSeqActor()
  : m_strUnk8("") {}` in `ANTWorldEntity.h` put an unused `""` into the
  `.rodata` of every includer and shifted four linked units by 8 bytes.
  Declare such a constructor in the class and define it `inline` in the one
  `.cpp` that uses it.
- **Emission order:** a member declared in the class with an inline body is
  emitted after the static initialiser in declaration order, so swap the
  declarations to swap them (APropSwitchTarget). Defining an empty virtual
  out of line early in the `.cpp` emits it there; `inline` after the class
  moves it to the group after the static initialiser (ATimmyWeapon).
- **Copies called, not inlined, and where they land:** a copy constructor
  declared in the class but defined `inline` at the end of the `.cpp`, after
  the functions that copy the struct, is called from them and written after
  the static initialiser. A large implicit constructor (a struct of nine
  sub-structs, 0x478 bytes of code) isn't inlined either and is written
  there too, as `__<len><Name>`. GCC 2.95 also doesn't inline a member into
  an inline function defined before it in the class: put `operator=` before
  a copy constructor written as `{ *this = o; }` to inline both (the message
  box's pieces and background in game/AMessageBoxHudElement.cpp).
- **Small effect classes with their own `"bad_alloc"` block are their own
  units.** Two `"bad_alloc"` blocks in what looked like one unit's `.rodata`
  (AShieldInvulnerability) means two source files: the impact effect
  AInvulnerabilityImpact is game/AInvulnerabilityImpact.cpp. Like the other effect units
  (Unk7F1EDF54, Unk7F1F31EC) it has no `<new>`, and its range starts at its
  own string, after the `"bad_alloc"` and padding.
- **An unowned `"bad_alloc"` + `"[ERROR]"` + TTexture block right before a
  unit's floats belongs to that unit** (Unk7F1E37D8 includes `<new>` and
  `toshi/TTextureFactory.h`; its old "no `<new>`" comment was wrong).
- **`ngcld` exits 99 with no message** when a linked unit defines a function
  under its mangled name while `symbols.txt` still calls it `fn_...`: the
  original-bytes objects still reference the `fn_` name, and
  `tools/check_link.py` doesn't report it. Rename the symbols before linking
  (Unk7F1E37D8's T2Vector `Begin`/`End`).
- **The same silent exit 99 from a false pointer:** dtk reads a word of a
  binary data blob that happens to equal an address inside a unit's
  `.rodata` as a pointer, and makes a label there (APhaseSoldierSummon's
  vtable got `lbl_8009C282`, at an odd offset). Once the unit is linked from
  source no object defines that label. Add the word's address to
  `block_relocations` in `config.yml` and merge the label back into the real
  object in `symbols.txt`. `tools/check_link.py` now reads every object in the
  link (original-bytes ones too) and names such a label.

## Findings from the shield, weapon and GUI units

- **A `TSTRIPPED` inline member defined in a class's header still emits its
  float constants in the class's own `.cpp`** (an `AParticle::UpdateAge`
  helper put a `-1.0f` into AParticle.cpp's `.rodata`). A helper inline that
  only one unit uses belongs in that unit's `.cpp` (`static inline`).
- **An inline helper changes load order against written-out code.** The
  particle-ageing code in Unk7F1E37D8's fn_7F1E3D3C loads the member before
  the `-1.0f` only through an inline function, and AWeaponBubbleWand's
  in-place `TransformVector(v, m, v)` passes the vector's address as
  `addi r3; mr r5, r3` only through an inline wrapper (a direct call reuses
  a saved address register).
- **Call an inline on the member itself, not through a local pointer to the
  member**: `m_oUnkD0.m_vUnk10.Set(...)` (ACrystalCentre) and
  `m_oTransform.GetTranslation(v)` (Unk7F2AE940) give the original's store
  and load order; `TVector4 *p = &m_oUnkD0.m_vUnk10; p->x = ...` does not.
- **Stack slots of block-scoped aggregates are shared.** Three
  `T2GUITransform` scales and a `PPropertyValue` temporary all live at
  `0x8(r1)` in Unk7F219740's constructor: each transform is in its own
  `{ }` block. A float whose address is taken (`GetDimensions(fW, fH)`) gets
  its slot after the aggregates, in declaration order.
- **`&array[i]` of a member array: (i*size + this) + offset needs a
  reference.** The C++ front end turns `&m_aArr[i]` (and `m_aArr + i`) into
  pointer arithmetic, which folds the member offset into the index first:
  `slwi; addi rX,rX,0x70; add rX,this,rX`. The original's `slwi; add
  rX,rX,this; addi rX,rX,0x70` is an array reference whose address is
  taken by binding a reference: pass `m_aArr[i]` to an inline taking
  `T &` (AParticle's `SetMatrix`). A local reference
  (`T &r = m_aArr[i]; p = &r;`) does not help.
- **A clamped int stored as a byte: go through a `TUINT8` local.** The TGUI
  components' `Paint` clamps the alpha in memory (`TMath::Clip(iAlpha, 0,
  255)` takes a reference) and stores its low byte, read with `lbz
  0x43(r1)`. `oColour.m_uiAlpha = TUINT8(ComputeAlphaFunction(t))` reads the
  whole word (`lwz`), and every form that truncates the variable itself
  keeps `&iAlpha` in a saved register. `TUINT8 uiAlpha =
  ComputeAlphaFunction(t); oColour.m_uiAlpha = uiAlpha;` (or a helper with a
  `TUINT8` parameter) gives the `lbz` from r1: combine narrows the load of
  the returned int into the byte register.

## Findings from the ghost units and AFairy

- **A struct copied from a by-value parameter uses direct stack loads.**
  Copying a call's or an inline operator's returned `TVector4` straight into
  a reference or member (`a_rOut = GetCentre();`,
  `p->m_vUnk10 = a + b;`) reads the temporary through a base register
  (`addi r9,r1,8; lwz r8,8(r1); lwz r0,12(r9)...`), so GCC tail-merges the
  copy with a matching one or reloads the words. When the original reads all
  four words with `lwz rN,off(r1)` (or reuses the registers it just stored),
  the value went through a by-value parameter of a small inline:
  `static inline void CopyVector(TVector4 &o, TVector4 v) { o = v; }`
  (ABoxGhost, AFlyingDutchman slot 61) or
  `SetPosition(AParticle *p, TVector4 v) { p->m_vUnk10 = v; }` (AFairy). A
  named local (`TVector4 v = f(); o = v;`) does not help: it is the same
  temporary.
- **Keep such helpers out of class headers.** An inline member function in a
  class header is emitted out of line in the class's own unit (an
  `AParticle::SetUnk10` grew AParticle.cpp by 0x28 bytes); use a
  `static inline` in the one `.cpp`.
- **A by-value return through an inline helper gives two struct copies.**
  `mOut = Multiply(mLocal, mBone)` with
  `static inline TMatrix44 Multiply(a, b) { TMatrix44 r; r.Multiply(a, b); return r; }`
  copies the result to a temporary and then into `mOut` (two 16-word loops),
  and puts the temporaries after the declared matrices on the stack (the
  ghost units' slot 61).
- **Lerps with constant ends were written so `(b - a)` folds.** Constants
  like `0.19999998f` (`1.0f - 0.8f`) and `0.20000005f` (`1.2f - 1.0f`) in
  `.rodata` come from `a + (b - a) * t` with literal `a` and `b`; an inline
  function with float parameters subtracts at run time, so AFairy uses a
  macro. `TRandom::GetFloatMinMax(-1.0f, 1.0f)` does fold (its `2.0f`
  multiply becomes `fadds f0,f0,f0`).
- **A unit's zero-initialised pointer that sits among the template statics
  at the end of `.sbss`** (with `_t14TGlobalEmitter...` and `__sn_` guards,
  not in the unit's own `.sbss` range) is a common symbol: a static class
  member defined without an initialiser (`AEnemyLOSCollisionFunctor
  *AEnemyBehaviour::ms_pLOSCallback;`, `nm` shows `C`). A file-scope
  `static` goes into the unit's `.sbss`, and a plain global without
  `static` is `B` (C++ has no tentative definitions), so both move the
  `r13` offsets of everything after them when the unit links.
- **Function-local statics with a non-constant initialiser** (an `extern
  const` float) are zero-filled with `memset` and then stored field by
  field behind a `.sbss` guard. The compiled names are `NAME.N` for the
  object and `_.tmp_0.N+1` for the guard (AGhostPirate's colour table).
  `N` counts the declarations compiled before it in the unit, so adding or
  removing an earlier function, local or include shifts it, and the names
  in `symbols.txt` stop pairing (objdiff shows `NAME.1966` against
  `NAME.1975`). Rename the symbols to the current numbers after such a
  change (Unk7F1D08E0 and AAINetworkCreationState had drifted by 9 and 18).
- **Base sub-object pointers:** in the AGhost classes `ANTCharEntity` sits
  at `this + 0x10`. Taking `static_cast<ANTCharEntity *>(static_cast<AEnemy *>(this))`
  into a local before `new` gives the original's early
  `addi rN,r31,0x10`; members reached through `this` fold the offset
  (`stw r0,0x18c(r31)`).
- **Deferred inline functions are emitted in source order** after the
  static initialiser (AGhostGuard's three trailing inlines).

## Findings from the bomb projectile units

- **Consecutive stores often come out in reverse source order.** Two
  member stores (`m_pUnk48[0] = a; m_pUnk48[1] = b;`) or the x/y/z of a
  vector can be emitted last-first. Try every order of the statements
  before changing anything else.
- **In a longer run of stores of one constant, the last one moves to the
  top.** `a = 0; b = 0; ... h = 0;` comes out as `h, a, b, ..., g`, and when
  the run starts with a halfword store the first statement gets its own
  `li rN,0`. So find the store the original emits first and write it last
  (the ribbon particles' state clear and constructor, game/Unk7F229810).
- **`TObject::IsA(cls)` and `GetClass()->IsA(cls)` differ.** The inline
  wrapper loads the class address (`lis/addi`) before the `GetClass()`
  call; the spelled-out form loads it after.
- **A reference cast has no null check.** `TObject &rObject = *p;
  X &r = static_cast<X &>(rObject);` adjusts the pointer directly, while
  `&static_cast<X &>(*p)` and a pointer `static_cast` keep the
  `cmpwi/beq` null test. When the original reloads the pointer at each use
  (a field read inside a condition, `lwz r9,0x34(r31); lwz r0,0x29c(r9)`),
  a named local changes the registers; an inline function that casts its
  reference parameter (`static inline X &AsX(TObject &a_r) { return
  static_cast<X &>(a_r); }`, called as `AsX(*p->m_pObj).m_iField`) gives the
  bare offset with nothing else changed.
- **Argument order follows variables, not literals.** A mask held in a local
  (`TINT iMask = -0x93;`) is loaded where the original loads it; the same
  literal written in the call moves to the end of the argument setup. A
  ternary written inside the call puts the vtable load before the ternary.
- **One call, arguments set in both arms:** when the original sets the
  arguments (including `this`) in each arm of a test and branches to one
  shared `bl` (`mr r4, rA; mr r3, r30; b L` / `mr r3, r30; li r4, -1; L: bl`),
  the source made the call twice: `if (c) p = f(a); else p = f(b);`.
  Cross-jumping merges the two calls. `f(c ? a : b)`, or a local set in an
  `if`/`else`, gives one argument setup with `li; bne; mr` instead
  (`AProjectileDoomsdayLaser::Unk03`).
- **`v.Set(-v.x, -v.y, -v.z, v.w)`** gives the original's in-place
  `fneg` sequence where a `Negate3()` method call does not.
- **Inline members of a class with a vtable are emitted in that class's
  unit** even when only another unit calls them (`FollowBone` in the
  FleabotBomb header grew its unit by 0x10). A plain struct without a
  vtable (`ACollisionHitListIterator`) does not emit its inline operators.
  Their float constants follow the vtable in `.rodata`, even when the
  function is `TSTRIPPED`. So an inline helper the original has no copy of
  belongs to a class whose vtable is in another unit: the TGUI components'
  `ComputeAlphaFunction`/`ComputeSizeFunction` are `TGUIComponent`
  members (as in OpenBarnyard), not members of each component, or each
  unit gets a stray `255.0f` after its vtable.
- **A stripped function's float constant can sit before the vtable.** When
  the last function's constant pool ends 4 bytes early, a single stripped
  stand-in (`TSTRIPPED TFLOAT StrippedNegOne() { return -1.0f; }`) fills
  it; the word after it is the vtable's 8-byte alignment padding, so do not
  add a second constant for a trailing `0`.

## Findings from the projectile, pickup and weapon units (second round)

- **A TRef getter's result kept as a raw pointer:** `ANamedAnimationSet
  *pSet = x.m_oUnk18.GetNamedAnimationSet();` builds the TRef temporary,
  copies its pointer to a saved register and releases the temporary at the
  end of the statement; later calls use the register (`mr r3,r28`). A named
  `TRef` block with `pSet = oSet.Get();` inside gives a different order.
- **A `const` float defined after its use is loaded, not folded.** A
  namespace-scope `static const TFLOAT` defined above the function is folded
  into a `.rodata` literal; `extern const TFLOAT lbl_X;` above and
  `const TFLOAT lbl_X = 2.0f;` at the end of the file gives the original's
  `lfs fN, lbl_X@sda21(r0)` from `.sdata2` (APickupMega). The unit then owns
  that `.sdata2` word in `splits.txt`. The same holds for an integer
  (`lwz rN, lbl_X@sda21(r0)`: `g_iSaveFileBytes` in game/GCFindFileState.cpp).
  A small `const char` array goes to `.sdata2` with a brace initialiser
  (`{ '7', '8' }`) but to `.rodata` with a string initialiser (`"78"`)
  (game/GCLoadFileState.cpp).
- **Float tests and their branches:** for a jump past an `if` body,
  `x > c` gives `ble`, while `!(x <= c)` gives `cror un,eq,lt; bso`
  (likewise `x < c` gives `bge`, `!(x >= c)` gives `cror un,eq,gt; bso`).
  Two tests that share one `Unk06(); return;` body with the first branching
  *into* it are one `if (A || !(B))` (AProjectilePocketPoofer).
- **A temporary argument is built after the object pointer is loaded;** a
  block-scoped named object (`{ TString8 s(p, 0); i = q->m_p->F(s); }`) is
  built first and the pointer loaded after (APickupMega's locator loop).
- **Returning a named local** (`TVector4 v = m.GetTranslation(); return v;`)
  stores the words to the return slot and to the local; `return
  m.GetTranslation();` stores only to the return slot (AWeaponStarFlinger).
- **A by-value inline parameter is copied into its own slot;** a named
  block-scoped vector initialised from an expression and passed by `const &`
  is read through a saved address register (AProjectileDrip's drag step:
  `{ TVector4 vStep = v * -k * dt; m_vUnk20.Add(vStep); }`).
- **Function order is not checked by `fncmp`.** A unit whose functions all
  verify can still fail the checksum because two definitions are swapped;
  compare the `.o` symbol order with `symbols.txt` before linking.

## Findings from the hidden-file splits (AFriendEntity, AAnimationBreakpoint, AFadeTransitionState)

- **Signs that one unit holds more than one source file:** two
  `"bad_alloc"` strings inside one unit's `.rodata`; template instances
  (`__t15T2DynamicVector...`, `T2DList` copies) followed by another class's
  `GetClass` (template instances only come at the end of a file); or a
  vtable/string block whose functions sit in the middle of a range. The
  file before the boundary ends with its template instances; the next one
  starts with its `TDEFINE_CLASS` functions. A file without constants has
  only `"bad_alloc"` (12 bytes, padded to 16) as its `.rodata`, so it
  needs `<new>` but none of the headers that add the `[ERROR]` or HAL
  strings.
- Splitting a range moves `.ctors`/`.dtors`, `.bss` (`ms_oClass`) and the
  `.rodata` block to the file that owns the static initialiser; a `.sdata`
  pointer to a string goes with the file whose `.rodata` holds the string.
  `dtk` refuses a split inside a symbol: shrink the crossing `lbl_` and add
  a new label at the boundary.
- **String pointer tables: `.data` or `.rodata`:** `const TCHAR *const
  a[] = {"x", "y"};` goes to `.rodata` (after the strings), `const TCHAR
  *a[]` (pointers not const) to `.data`. If the original has the table in
  `.data` and its `.rodata` has only the strings, drop the second `const`
  (TGUIElement's `ms_csa...NameStr`, game/TGUIElement.cpp).
- **Where a constant array lands in `.rodata`:** a file `static const TFLOAT a[3]` is
  written at the end of the unit's `.rodata` (after the vtables and the
  static initialiser's constants); a class static member
  (`const TFLOAT AClass::ms_afX[3] = {...};`) is written where it is defined,
  among the functions' constants. Define it after `TDEFINE_CLASS`, or the
  `_GLOBAL_.I/.D` pair takes the array's name (game/APropDoorElectric.cpp).
  A function-local `static const TFLOAT a[4]` is also written in place,
  among the constants of the function that declares it; an array the
  original has between two functions' constants is usually one
  (AGiantClam `GetTurnSettings`, `s_afUnk800667A8`).
  A small one (8 bytes or less) goes to `.sdata2` instead, but ProDG
  still writes an unused copy of its initialiser into `.rodata` among the
  function's constants. If the original reads the table through `r13` and
  has no such copy, it was a file-level `static const` (game/AShrinkAimEffect.cpp).
- **Inline virtuals and template destructors:** inline virtual members
  defined before the constructor are emitted before the template
  destructors it pulls in (a `T2DynamicVector<T>` member's virtual
  destructor); defined after the class's out-of-line functions, they come
  after them. Move the definitions to match the original's order
  (AGiantClam `Unk145`, `CanBeFrozen`).
- `_GLOBAL_.I/.D.<name>` is named after the file's first global, which for
  a class file is `GetClass__C<class>`; rename the pair after a split.
  An initialised global variable counts too: defined above `GetClass` it
  names the pair (`_GLOBAL_.I.s_fAPlayerBehaviourSpeed`), so a unit's
  `.sdata` definitions go after the first function when the original's
  pair is named after `GetClass` (APlayerBehaviour).
- **A 1-byte stack temporary passed as `this` (`stb r27,0x20(r1)` with
  `r27 = 0`, then `addi r3,r1,0x20`)** is a value-initialised empty functor,
  `SortResults()(a, b)`: OpenToshi's `T2SortedVector::FindInsertionPoint`.
  Each call gets its own byte (0x20, 0x21). `Push` initialises
  `bNotUnique = TFALSE` before `FindInsertionPoint` stores `TFALSE` again,
  which explains two stores of 0 to the same slot. Scalars whose address is
  taken (`const T &` value, `TBOOL &` flag) get their slots after the
  aggregate temporaries.
- **A float constant one bit above the expected value (0x3F23D70B, not
  0.64f = 0x3F23D70A) is a folded product:** `0.8f * 0.8f`.
- A `TBOOL` set to `TFALSE` and then, under `if (call())`, to a float
  comparison (`b = c <= f(x)`) compiles to `li rN,0` before the call and
  `fcmpu`/`cror`/`mfcr`/`clrlwi`; two later `if (b == TTRUE)` tests share
  one compare in `cr4` (AProjectileCleft).
- `&m_aArray[i]` is turned into pointer arithmetic by the front end and
  emits `addi rX,rX,offset; add rX,this,rX`; the original's
  `add rX,rX,this; addi rX,rX,offset` (AProjectileCleft and
  AProjectileFreezeRay trail matrices) is not reproduced by references,
  casts, accessors or `+ i` forms; only an explicit integer sum gives it.

## Findings from the near-miss pass (TViewport, GetHitVertices, sound banks)

- **A constant read through a named array (`extern const TFLOAT lbl[]`,
  `lbl[0]`) schedules differently from a literal:** TViewport's constructor
  loaded `-1.0f` one instruction late until `SetWidth(-1.0f)` used a literal.
  When the constant is in the unit's own `.rodata`, write the literal.
- **OpenBarnyard's one-argument `TMatrix44::Multiply(rhs)`** (`TMatrix44 temp
  = *this; Multiply(temp, rhs);`) copies through the `this` pseudo: the
  64-byte copy loop uses `r9` for the source and `r11` for the destination,
  and the call recomputes `addi r4,r1,temp`. A plain `TMatrix44 tmp = *p;
  p->Multiply(tmp, x)` swaps the two registers. GetHitVertices has it as a
  file-local static inline helper.
- **Adding an inline function to a widely included header renumbers
  function-local statics** (`s_aColours.837` became `.840` in AGhostPirate):
  the `NAME.N` suffix counts declarations in the translation unit. The
  linked binary doesn't change, but `symbols.txt` names stop pairing. Put a
  helper that only one file needs into that file.
- **`TSTRIPPED inline` functions in a header put their strings in every
  file that includes it** (ATerrainInterface.h's "Database" and
  "POOL_ATerrainInterface"). A file that only needs a class from such a
  header needs the class moved to its own header.
- **Constants of stripped functions:** GCC folds `x * 1.0f`, so a stripped
  stand-in that must leave `1.0f` in `.rodata` should add it (`x + 1.0f`).
  Constants are pooled per function in order of first use.
- **Inline destructors defined in the class are emitted after everything
  else;** the sound banks (Unk7F044684) define each one out of line right
  after its constructor, as the original's order shows. An unused inline
  constructor in the same header was emitted too, so it is now only
  declared.
- **Float loop tests:** `while (a < b)` gives `bge` (exit) at the top and
  `blt` at the bottom; `while (!(a >= b))` gives `cror eq,gt` + `bso` at the
  top and `cror` + `bns` at the bottom. The rotated `while` lets the body
  reuse the test's load of `b` (one register across the back edge); a
  `do { } while` after an `if` reloads it. Update has `cror` at the top,
  `blt` at the bottom and the reuse, which none of these forms gives.
- **A member array destroyed in a singleton destructor:** the original has
  two shapes. ACrystal (static `ms_pSingleton`) computes the array start in
  `r0` and copies it (`addic. r0,this,off` ... `mr r29,r0`); AShockwaveManager and
  AWaterSplashManager (`TSingleton<T>`) use `addic. r30,r29,off` directly. ProDG
  3.5-3.8.1 give only the first shape for both.

- **`u16 field = u16 + u32` loads only the low half of the u32:** the front end narrows the sum to 16 bits, so a `TUINT` member is read with `lhz +2`. The original's `lwz` and full `add` come from a sum the front end can't see into, such as an inline function that returns `TUINT` (`field = GetMeshVertex(v)`; inlining is done on RTL, after the narrowing). A local `TUINT` temporary does the same but doesn't schedule the same way (game/AParticleQuadBatch.cpp).
- **A post-increment argument of an inline function gives `mr rT, rV; clrlwi rT, rT, 16`:** the old value is copied before the parameter's conversion, and CSE doesn't merge it with another conversion of the same variable. Passing `v` twice without the increment gives one `clrlwi` and a `mr` of its result instead (game/AParticleQuadBatch.cpp, `SetIndex(i++, v++)`).
- **Order of inline functions that only a vtable needs (end of a unit):** GCC 2.95 (`cp/decl2.c`, `finish_file`) writes saved inline functions in the order their bodies were finished (`mark_inline_for_output`), keeping those a written vtable references. A template class's in-class member is finished when it is first used, not when its vtable is written. So an inline constructor in a header can pull in a template's destructor early: in game/AGameStateController.cpp, `AInputCommandArray`'s inline constructor in `AInputMapManager.h` finished `~T2DynamicVector<int>` before the event's `ThrowGlobal`, and the two came out swapped. Defining that constructor inline in the unit, after `ThrowGlobal`, fixed it. Vtables themselves come out in the reverse of their classes' declaration order.
- **A base class's vtable and destructor too late at the end of a unit:** when a base class has only inline virtuals and its derived classes' constructors are inlined into out-of-line functions, the inlined constructors only store the derived vtable, so nothing out of line uses the base vtable. GCC then writes the base vtable after the inline functions' constants and its destructor after every other inline function. The original usually has the base vtable with the others and its destructor first: an out-of-line function (removed by the linker) used it. A `TSTRIPPED` stand-in that calls the destructor directly, `p->TBase::~TBase();`, gives both (game/AMusicManager.cpp, game/AAssetStreaming.cpp). Declaring the destructor in the class and defining it in the .cpp gets the order right, but the derived destructors then call it instead of inlining it.
- **`__asm__` labels on class template members are ignored:** the instance gets the template-mangled name (`Pop__t14T2DynamicStack1Z...`) and the call goes unresolved. Put the functions that have fixed names (a non-template class's constructor, `Push`, `Pop`) in a non-template base class and derive the template from it (ALevelArea.h).
- **Out-of-line-looking functions mixed in with template instances at the end of a unit** were template instances themselves (written in the order first needed) or `inline` functions defined after their callers (written last, as called local copies). game/ATextureLibraryManager.cpp has both.
- **An inline virtual used by another unit's vtable means `#pragma interface`:** if a derived class's vtable in unit B points at a base class's inline function (or compiler-written destructor) whose global copy is in unit A, the base class's header had `#pragma interface` and unit A `#pragma implementation`. Without it, A's copies are local and B can't link to them (game/AUpgradePanel.cpp).
- **Template functions another unit calls, in a `-fno-repo` unit:** with `-fno-weak` and no repository, an implicit template instance is a local symbol, so the link fails (`ngcld` exits 99 silently; GNU `powerpc-eabi-ld -T build/GNOE78/main_vm.elf.ld` names the undefined reference). An explicit instantiation of just those members (`template void T2DynamicVector<TINT>::Clear();`) makes them global and leaves the others in place.
- **A dtk gap before a unit's small-data range can vanish as padding:** 4 unreferenced bytes at 0x8019564C before game/AGameStateController.cpp's `.sdata` weren't linked until the split line had `align:4`, and every later `r13` offset moved by 4. If `bindiff` shows many 1-byte differences in `r13` offsets, check for a gap right before a newly assigned range.
- **Start a unit's `.rodata` range at its `"bad_alloc"`, not at the padding before it:** the string is 8-aligned, so when the unit before ends on a 4-byte boundary there are 4 bytes of padding first. A range that includes them still links byte for byte (the linker aligns the object to 8), but dtk's split of the original then starts 4 bytes earlier than the compiled `.rodata`, and objdiff's strict report pairs every constant 4 bytes off (`toshi/TScheduler.cpp`: the constructor and `Update` at 98-99% until the range moved from 0x800AE264 to 0x800AE268; split the label that crosses the new start with `link_unit.py`'s `split_labels`).
- **Subtracting the translation through `GetTranslation()`:** `a - GetTranslation()` (the inline accessor returning `const TVector4 &`) loads the entity's y and z before the other operand and keeps `this + 0x60` in its own register; `a - m_vTranslation` interleaves the loads. ANTCharEntity's fn_7F07B1D0 and fn_7F07DBD4 only match with the accessor, on both sides when both are entities.
- **How many times a vector result is copied tells the form:** `(a - b).MagnitudeSq()` and `TVector4 v = a - b;` copy the operator's result once (into the temporary or the variable); `TVector4 v; v = a - b;` copies it twice (result, return temporary, then `operator=`), as in ANTCharEntity's trail sampler fn_7F07EC88.
- **`if (a != 0) x = a; else x = m;` vs `if (a == 0) a = m;`:** the if/else into a new local gives the original's `mr r0,rA; cmpwi rA,0; bne; lwz r0,...` (the switch value in r0, the argument kept in its saved register); assigning to the parameter, `?:`, or a copied local all reuse the argument's register (fn_7F07F1A4).
- **A vector built from another's x, y and z then negated:** `v.Set(o.AsVector3()); v.Negate3(); v.w = 1.0f;` gives `stfs x; fneg; stfs y; fneg; ...` with the w store last; without the `w` assignment after `Negate3()` (Set's own `w = 1.0f`) the w store is scheduled first.
- **`&member_struct` in a saved register before a loop:** when the original computes `addi rN,this,off` (a member object's address) just before a loop and uses it only after, the source reads the member's pointer through an inline getter of the member object (`m_oComponents.GetNavigator()`): the getter's `this` is the address, and the loop pass hoists it. Reading the pointer member directly folds the offset into the load (ANTCharEntity slots 6 and 11).
- **A local pointer to a member object that the match seems to need (`T *p = &m_oX; p->Update(); f(p->m_fY);`) is usually an inline member function of that object's class:** the inline's `this` keeps `this + off` in its own register the same way. `m_oX.Update(); f(m_oX.GetY());` matched in APickupSphere and APickupInvulnerability (`AOscillatingValue::GetValue`, `AKeyframedSpeed::IsFinished`/`GetValue`, `AGroundParticle::HasParticle`). A new inline in a class whose vtable a Matching unit emits must be `TSTRIPPED` and defined after the class, or that unit gains an out-of-line copy.
- **A call's vector result built straight into a stack parameter, then stored through a pointer loaded after the call:** a by-value parameter of an inline setter (`static inline void SetCentre(ACollisionObject *p, TVector4 v) { p->m_vUnk10 = v; }`). `p->m = f();` loads `p` before the call; a named local copies through a register.
- **A pointer argument to a temporary, `f(g(), &(a - b))`:** GCC 2.95 accepts the address of a temporary, and the call then evaluates in argument order: the virtual function's vtable entry, `g()`, and only then the vector (built in one slot and copied into another). A named local, `TVector4 v = a - b; f(g(), &v);`, builds the vector before the vtable load and the `g()` call. (ANTCharEntity slot 33 `fn_7F07B414`, AEnemy `fn_7F0BDD88`.)
- **An unchecked downcast that is then tested:** `subic. rN,rP,0x18; beq` tests the result of `p - 0x18`, which a `static_cast` to the derived class never gives (it tests `p` first). The source did the pointer arithmetic itself (a small inline helper returning `(Derived *)((TUINT8 *)p - 0x18)`) and compared that with `TNULL`. (ANTCharEntity slot 33.)
- **An empty case can leave no compare and still shape the tree:** `case 5: break;` at the top of a switch whose cases are 0-5 gets its `cmpwi 5; beq end` removed by jump optimisation (the branch goes where the fall-through goes), but it is still a node when the tree is built. With it, the upper half [3, 4, 5] splits at 4 (`cmpwi 4; beq case4; blt case3`); without it, [3, 4] gives `cmpwi 3; beq; cmpwi 4; beq` (`AUpgradeMenuPanel::Tick`). When the original uses a `blt`/`bgt` straight to a case, look for such a missing empty case.
- **A case with its own copy of another case's body is its own tree node:** `case 1: case 2: case 3: X; break;` is one range node (1-3), but `case 1: X; break;` written apart from `case 2: case 3: X; break;` is two nodes, though cross-jumping later leaves one copy of `X`. The node count moves the root of the balanced compare tree, so a root or a `cmpwi 1; beq` the original has and the build lacks can mean a split case (ANTCharEntity slot 25, `fn_7F07AF30`).
- **A reference-returning helper passed straight as an argument** (`p->F(name, TMath::Max(a, b))`) loads `p` before the compare; a float local (`TFLOAT f = TMath::Max(a, b); p->F(name, f);`) loads it after the compare and dereferences the chosen pointer at the call (ANTCharEntity `fn_7F07C86C`).
- **A frame smaller than the build's, with two objects at one offset:** the original ended the first object's scope with `{ }` before the second was declared, so ProDG gave both the same slot (ANTCharEntity `fn_7F07BFF8`: the vectors, then the `TRef`).
- **A base class's inline virtual called by name** (`ANTWorldEntity::SetState(a_iState, a_fTime);`) gives the base's store order inside an override; writing the same stores out may schedule them differently (ANTCharEntity slots 25 and 61).
- **Small structs passed by value:** a plain 8-byte struct passed by value is loaded into registers at the callee's entry (`lwz rA,0(r5); lwz rB,4(r5)`). The original keeps the pointer and copies the struct word by word into a new stack copy when passing it on, which needs a user copy constructor that copies the whole object (`T(const T &o) { *this = o; }`); a member-by-member float copy gives `lfs`/`stfs` (game/ACamera.cpp `AHudPair`).
- **Int and float parameter order:** ints and floats take registers from separate sequences, so `(TINT, TINT, TFLOAT, TFLOAT)` and `(TINT, TFLOAT, TINT, TFLOAT)` use the same registers. The order still shows in a caller: the argument moves before a call are scheduled in parameter order, so try the interleavings when only those moves differ. The callee's prologue shows it too: it copies the incoming registers to saved ones in parameter order (`mr r28,r4; fmr f28,f1; fmr f29,f2; mr r27,r5` is `(TINT, TFLOAT, TFLOAT, TINT)`, GetRandomThrowVelocity). A scan of every near-miss diff for a float/int move swapped just before a `bl` found six callees declared in the wrong order (AProjectileVlad, AModelInstance, ANTCharEntity, Unk7F1DB3D8, AGUIDisplayContext); the parameter names were ours, so rename the symbol with the new mangling. When every later position matches (AGUIDisplayContext::DrawTexturedQuad), say so in a comment.
- **A float `while` loop whose first test is the exact reverse of its last** (`cror eq,gt` + `bso` at the top, `blt` at the bottom) only comes from a file built with `-ffast-math`: see docs/compiler.md, "`-ffast-math` in some files".
- **Loop bound in a local (`blt N` vs `ble N-1`):** combine rewrites
  `i < 691` into `i <= 690` (`cmpwi 690; ble`). When the original ends a
  loop with `cmpwi N; blt` (the full bound and `blt`), the bound was a local
  variable: `TINT iEnd = 0x2B3; for (i = 0x293; i < iEnd; i++)`. The
  constant reaches the compare only after combine, so it stays `<`. (Sound
  manager OnCreate and Reset, whose counter lives on the stack for a
  `const TINT &` call.)
- **A member struct's fields stored through their own pointer register:**
  when the original writes a member struct's fields as
  `addi r11,this,off; stw rA,off(this); stw rB,8(r11); ...` (the first
  field through `this`, the rest through the new register), the source
  called an inline member of the struct (`m_oUnk2C.Reset()`); the same
  stores written field by field all go through `this`. In the same
  constructor the other scalars had to be in the initialiser list, not the
  body, to get the original's store order. (Music manager constructor
  `fn_7F039DC4`.)
- **A loop entered with `b` to a test at its bottom:** GCC 2.95's
  `expand_end_loop` moves the code from the loop's start up to its first
  conditional jump to the loop's end label to the bottom, and enters the
  loop with a `b` to it. So when the original's loop is `b TEST; BODY; INC;
  TEST: ...; bne BODY`, the source's first exit from the loop is a plain
  `if (...) break;` and everything before it ends up in TEST. A block such
  as `{ i = -1; break; }` is not a conditional jump to the end, so the
  rotation runs on to a later `break` and the layout changes. The voice
  search `GetFreeCue` (game/Unk7F037D6C.cpp) needed `if (i == iLast)
  break;` with the found case as `goto found;` past the `i = -1`.
- **An inline helper that returns a value costs a register copy:** a
  helper such as `p = Find(name); if (!p) p = Play(name); return p;` called
  as `pRef = Helper(name);` keeps its own `p` and copies it into `pRef` at
  the end (`mr. r3,r3` and a later `mr r30,r3`). The original's code with
  the same body written out at each call site gives `mr. r30,r3` straight
  into `pRef`. GCC's cross-jumping then merges the written-out copies'
  identical tails, so the original shows one shared find-or-play block
  that each `case` jumps to after loading its own name. A float parameter
  of such a helper is also loaded at the inline's entry and kept in an
  `f` register across the calls, instead of right before its use. (AJimmy's
  move helpers `PlayBlasterAnimation` and `PlayFlareGunAnimation`.)
- **A reference local in a loop keeps a separate pointer induction
  variable:** in `for (i = 0; i < 4; i++) { Entry &rEntry = m_aEntries[i];
  if (rEntry.f <= 0) { ...; return i; } }` GCC's loop pass keeps the entry
  pointer and `i * sizeof(Entry)` as two registers, each stepped by `addi`.
  Writing `pEntry = &m_aEntries[i];` (or using `m_aEntries[i]` directly)
  instead computes the pointer with `add rP, rThis, rOffset` in each pass.
  (`AAttackSlots::TakeSlot` in game/AJimmy.cpp.)
- **A zeroing loop before a constructor's body can be the array's element
  constructor:** a loop over a member array that runs before the body
  (interleaved with the vtable store) comes from the element type's own
  constructor, not from code in the body.
- **A by-value class parameter can be what makes a store reuse registers:**
  `p->v = a + b;` (TVector4 with a user copy constructor) copies the sum's
  temporary into `p->v` through a pointer register (`addi r7, r1, 8; lwz r0,
  12(r7)`, only the first word taken from a register). An inline setter
  taking the vector by value, `void SetPosition(TVector4 v) { m_v = v; }`,
  stores the same four loaded registers into the parameter's slot and into
  `m_v`, with no reloads (AParticle in Timmy's shield units).
- **Copying a member through a const-reference accessor changes the load
  order:** `TVector4 v = GetTranslation();` (returns `const TVector4 &`) and
  `TVector4 v = m_vTranslation;` schedule the four word loads differently
  around a following `v.y += h;` (AShieldTimmy's slot 11).
- **One variable reused by two loops gets one register for both:** a
  pointer declared at function scope and assigned in two loops
  (`AProjectile *p;` then `p = it; ++it; p->F();` and `p = list.Back();
  ... calls ...`) lives across calls in the second loop, so the first loop
  also keeps it in a callee-saved register (`mr r30, r3` at the loop top,
  where `r3` held the comparison's load). A separate block-local pointer in
  the first loop uses a scratch register and no copy (AProjectileManager's
  destructor).
- **A temporary made in an `if` condition keeps its stack slot through the
  body's first statement:** `if (!p || !(Dot(Get(), v) >= k)) { v = F();
  TVector4 a = G(); ... }` puts `F()`'s temporary in a fresh slot (the
  condition's temporary is freed only after that statement), and `a` then
  reuses `F()`'s. Written as a separate `if (p) { TVector4 f = Get(); if
  (...) return v; }`, the facing's slot is free again and the body's
  vectors move down a slot. Stack slot reuse in a function is a strong hint
  about where temporaries and block-scoped variables were.
- **A class returned by value ends with `mr r3, rN`:** the callee returns
  the hidden return-slot pointer it was given. A `void F(T &out, ...)`
  declaration compiles the same at the callers (`T v; F(v, ...)` and `T v =
  F(...)` both pass `&v` in r3) but not in the callee, and `T &F(T &out,
  ...)` changes the order of the callers' argument set-up.
- **An inline accessor in a call's argument list is evaluated before the
  stack arguments are stored:** for a call with more than eight integer
  arguments, `F(..., TNULL, 0, p->m_iMask, 0x27)` stores the constant stack
  arguments first and loads `p->m_iMask` after them (the loads can't move
  above the stores), while `F(..., TNULL, 0, p->GetMask(), 0x27)` (an
  inline `return m_iMask;`) loads it first, like any call-type argument.
  When the original loads a member before storing constant stack
  arguments, look for an accessor (APlayerEntity slot 149).
- **Two flags in swapped saved registers** (APlayerEntity slot 173): the
  declaration order of the two locals does not change which gets r24 and
  which r25. decomp-permuter "fixed" it by wrapping one assignment in
  `do { } while (0)`, which is banned here; that hints the register goes by
  how heavily GCC weights each variable (uses against live length), not by
  declaration order. Moving a flag's initialisation to the top of the
  function changes the scheduling instead (75 words off). An inline helper
  computing the flag also did not swap them in this case.

## Findings from AAISteer::AttemptSteer (stack slots of vector temporaries)

- **An inline operator returning a class by value costs one copy when it
  initialises a variable and two when it is assigned:** `TVector4 v = a - b;`
  copies the operator's local into `v`; `m = a - b;` copies it into a
  return temporary and then into `m`. Count the copies in the disassembly to
  tell the two apart.
- **Variables of a nested block get their stack slots when the block is
  entered, before its first statement runs.** A `TVector4 vCross` declared
  after `TVector4 vToBlocker = a - b;` in the same `if` block takes a slot
  before the operator's local does. When the original's `CrossProduct`
  output shares the operator's slot, `vCross` was in an inner scope (an inner
  `{ }` block gives it). Variables of the function's own body are allocated
  where they are declared (AAISteer::AddNPCConstraint).
- **One expression versus a named intermediate moves the slots:**
  `g = p + Dir() * d;` allocates `operator+`'s return temporary first (the
  lowest free slot), then `operator*`'s; with `TVector4 vMove = Dir() * d;`
  `vMove` takes the lowest free slot instead. A frame 16 bytes smaller than
  the original's, with the temporaries in other slots, is the sign.
- **The left operand of an overloaded operator is loaded before the right
  operand's calls only through an inline call:** `pEntity->GetTranslation() +
  f()` loads `pEntity` into a saved register before `f()`; `pEntity->m_vTranslation
  + f()` loads it after.
- **Assignment copies padding, copy construction does not:** a struct whose
  0x2C bytes of members are aligned to 16 (`__attribute__((aligned(16)))`)
  is assigned with a block move of 0x30 bytes but copy-constructed member by
  member (0x2C bytes). A trailing `TUINT8 m_aUnk2C[4]` member instead makes
  the copy constructor copy those four bytes in a byte loop (AIMoveGoal_t).
- **`addi rB,rP,off; li rN,0; lbzx/stbx rB,rN` is a bit-set indexed by a
  bit number:** `a[b / 8] |= TUINT8(1 << (b % 8))` with `a` an array (an
  array member, or an array reference parameter of an inline function) keeps
  the zero index in a register; the same through a pointer
  (`(&m_uiFlags)[b / 8]`) folds to `lbz off(rP)`. Two such sets in a row
  (bits 0 and 3) become one `ori 9`. A free inline function taking
  `TUINT8 (&a)[1]` puts the base in the first register like a member
  function's `this` would. A clearing loop written in place through a
  pointer is strength-reduced (`stb; subic.; subi; bge`); the same loop in an
  inline function, or over the array, uses `stbx` (AAIWaypoint flags,
  AAISteer::AttemptSteer).
- **A `crclr` before a call means the callee returns a class by value; a
  constructor call never has one.** A small out-of-line body that looks
  like an iterator constructor (`lwz r0,0(r4); mr r9,r3; stw r0,0(r9)`) is
  just as likely a `Begin() const` copy (hidden return pointer in r3,
  `this` in r4). If its calls have `crclr`, it is the by-value function
  (Nicktoons Unite!: two `T2DList<AAIWaypoint>::Iterator` "constructors"
  were `Begin()` and another by-value member).
  The reverse also holds: a by-value return of a class with a user-declared
  copy constructor (non-POD) goes through an invisible reference and its
  calls have no `crclr`. A function that writes an 8-byte iterator through
  r3 and returns r3, called without `crclr`, returns a non-POD by value
  (game/AFollowPositions's `fn_7F0A8644`).
- **The order of the saved argument copies gives the order of mixed
  parameters:** the prologue copies parameters to saved registers in
  declaration order across both register files, so `fmr f31,f1` before
  `mr r28,r6` means the float parameter comes before the pointer in r6
  (Nicktoons Unite!'s `BuildPathLocal(AAINode *, void *, TFLOAT, const
  TVector4 *)`, de Blob's has the same order).
- **A bit-test helper's result negated into a variable:** with `return (x &
  m) != 0;`, `TBOOL b = !Test(...)` combines into `mfcr`/`rlwinm`. Written
  as `if ((x & m) == 0) return TFALSE; return TTRUE;`, it keeps the
  original's `li rN,1; andi.; bne; li rN,0` and an `xori rN,rN,1` for the
  `!`. `if (x & m) return TTRUE; return TFALSE;` gives `li rN,0; beq;
  li rN,1` instead.
- **`!(flags & 1)` on a `TUINT8` member as an `if` test can give `xori`;
  `(flags & 1) == 0` gives the plain `andi.; bne`.**
- **An empty `case N: break;` changes a switch's compare tree.** Cases
  {0, 1, 2} plus a `default` that does nothing gave `cmpwi 0; blt; cmpwi 1;
  ble; cmpwi 2; bne`. Adding `case 3: break;` gave the original's `cmpwi 2;
  beq; bgt; cmpwi 0; blt` (Nicktoons Unite! AAINavigator tick).
- **One `if` with `||` puts an early `return` inline:** `if (a || b)
  return TFALSE; ...; return TTRUE;` keeps `li r3,0; b end` right after
  the tests. Two separate `if`s (or `&&` around the body) move the false
  return to the end of the function.
- **The same holds the other way round:** `if (p != TNULL) { ...; return
  TTRUE; } return TFALSE;` puts the false return straight after the test.
  `if (p == TNULL) return TFALSE;` moves it to the end.
- `obj->Set(TVector4(0, 0, 0, pSingleton->m_pData->m_fScale));` (a temporary
  argument) loads the singleton into r9 and the member pointer into r11; a
  named `TVector4 vScale(...)` local passed by name swaps them
  (`Unk7F1D9410`, three functions).
- `p->SetAlpha(m_iOn != 0 ? 1.0f : 0.0f);` loads `p` before testing `m_iOn`;
  a float local set before the call tests first.
- `L""` and `""` are separate `.rodata` constants (narrow strings are merged,
  the 4-byte wide one is not): a zero word between two strings, after an
  earlier `""`, is usually an `L""` from a header parsed between them
  (`Unk7F00F128`: `TRenderName.h`, `AGUIMenu.h`, `TTextureFactory.h`).
- Vtable `$$` on a constructor can mean wrongly named functions in
  `symbols.txt`, not wrong code: `tools/vtcheck.py` now compares tables that
  still have `lbl_` names in the original. A derived class with nothing to
  destroy has a destructor that stores only the base vtable, so two
  destructors look alike; each vtable's slot 1 says which is which.
- **A constant object with a constructor is built at run time.**
  `static const TVector4 s_v(1, 0.1f, 2.5f, 9);` goes to `.bss` with a
  constructor call in the static initialiser. A 16-byte `.rodata` constant
  copied as one block (`lwz` words 0, 3, 1, 2) is a plain
  `static const TFLOAT s_af[4]` read as `*(const TVector4 *)s_af`.
- **Case ranges kept apart in the compare tree are separate cases.**
  `cmpwi 9; blt; cmpwi 0xb; ble A; cmpwi 0xe; bgt end` (then `A`) is
  `case 9..0xB:` and `case 0xC..0xE:` with the same code, merged afterwards
  by cross-jumping; one combined range gives a different tree pivot. A case
  body placed right after its own test (`cmpwi 0x1d; bne next; ...; b shared`)
  is a case with its own copy of the shared code (AEnemySchedule).
- **A by-value return's hidden slot is allocated when the call is expanded,
  before the arguments.** A callee written as `static Node **F(Node **a_pOut,
  ...)` with a declared `Node *pOut` gives the caller a different stack slot
  order from the original's `Iterator F(...)` (an Iterator with a user copy
  constructor), even when every other instruction matches. If only a call's
  out-pointer and argument slots are shuffled, declare the callee as
  returning the class (ANTEntityManager's id map: Begin, End, Insert).
- **`it != Iterator(list.End())` keeps `End()` inside the loop.** Comparing
  against a temporary Iterator (with a constructor and destructor) recomputes
  `addi r0, rThis, 8` on every pass; `it != list.End()` against the raw node
  pointer lets loop optimisation hoist it into a saved register
  (ANTEntityManager `Update`).

## Findings from the platform units (APropPlatform)
- **Constructor member order:** when the original sets every scalar member in declaration order, then calls the constructor of a later member (here a dynamic vector at 0x230) and only then sets the members after it, the scalars are member initialisers. Body assignments put the member constructor's call first.
- **Address of a member kept in a register:** `lwz rX, 0x10(r23)` with `r23 = this + 0x230` (the address passed to an earlier call on the member) means the member's field is read through an inline member function of the member's class (`m_oEntries.GetEntries()[i]`); a direct `m_oEntries.m_pEntries[i]` folds to `this + 0x240`. An inline `operator[](i)` is not it: the index becomes its own pseudo and `[i - 1]` stops folding into a negative displacement.
- **Read before the increment:** with the list pointer read through such an inline, `list[++i]` reads the list pointer before storing `i` (as the original does); `i++; list[i]` reads it after the store (the compiler can't move a load through a register past the store).
- **Float tests in an `||` of `&&`s:** each half shows its own form: `!(a <= b)` (`cror un,eq,lt`), `a >= b` jumping to the body (`cror un,eq,gt; bso`), `!(a >= b)` and `!(a > b)` (plain `bgt` past the body). Write each comparison in the form its branch shows; `a > b` gives `ble` and `a <= b` gives `cror ...; bns`.
- **Two-level clamp written per component:** `if (!(x <= -e) && x < 0) x = -e; else if (!(x >= e) && !(x <= 0)) x = e;` shares one `stfs` for both stores. A shared `static inline` helper taking `TFLOAT &` gives the same first component but addresses the others through a pointer (`lfsu`).
- **Base-class virtuals called through `this` vs data through a base pointer:** in a class whose `ANTCharEntity` part is at +0x10, the original's `lwz r9, 0x24(r31)` (vtable from `this`) with `add r3, r30, r3` (`r30 = this + 0x10`) is a call written without the `pChar` local (`SetVisible(0)`); data reads through `pChar` use `r30`. Calling through `pChar->` loads the vtable from `r30 + 0x14` instead.
- **A local holding a call result whose argument is a temporary:** `p = Find(TPString8::Create(...)); m_a[i] = p;` stores after the temporary's destructor; `m_a[i] = Find(TPString8::Create(...));` stores before it.
- **Early `return false` for a failed test:** `if (!f()) return false; ... return expr;` gives `beq` to a shared `li r3,0` at the end. `if (f()) { ... return expr; } return false;` loads `li r3,0` before the `beq` instead.
- **Inline `TObject::IsA(pClass)`:** the original loading `&X::ms_oClass` into a saved register before the `GetClass()` call is the inline `obj.IsA(&X::ms_oClass)`; `obj.GetClass()->IsA(&X::ms_oClass)` loads the class address after the call.
- **Base call in the `else`:** an override whose original tests `!= N` with `bne` to a base-class call at the end of the function is `if (x == N) { ... } else Base::F();`; an early `if (x != N) { Base::F(); return; }` puts the base call first.
- **Small object in `.sdata2` reached with `lis`/`addi`:** a call that passes an 8-byte table with absolute addressing although the table sits in `.sdata2` means the table was declared without a size (`extern const T a[];`) where it is used and defined later in the unit. A sized declaration gives `li rN, a@sda21`. Define such tables after the unit's first global function so the `_GLOBAL_.I/.D` names stay the same.
- **Empty `case` labels in a switch:** a compare tree that sends values to the default code through an explicit range test (`cmpwi 0x12; bge default`) can be a `case 0x12: case 0x13: break;`. The order of the case bodies in the original follows the source order of the cases.


## A small struct with a destructor gets 8-byte stack slots

- A one-word iterator struct (`struct It { Entry *m_pNode; };`) is an
  integer-mode value: its locals and call-result temporaries get 4-byte
  slots next to each other. Give it a destructor (`~It() {}`, even an
  empty one) and every local or temporary of it takes an 8-byte-aligned
  slot. When the original's frame has such a value at 0x8 and the next
  temporary at 0x10 (and a call's result at 0x18), the type had a
  destructor.
- The destructor also changes a function that returns the struct:
  `It oRef; oRef.m_pNode = x; return oRef;` then builds a local and copies
  it (7 instructions instead of 4). Construct it in the return statement
  instead (`return It(x);` with an `It(Entry *)` constructor).
- Nicktoons Unite `ADeathZone::RemovePlayers` (the death-zone list iterator).

## Findings from AWalkerShield, AWeaponShrinkGun and APhaseSoldierSummon

- **A method called through an inline operator reuses a saved register.**
  `oAverage /= iCount;` (inline `operator/=` calling `Divide`) passes
  `mr r3, r28` where `r28` already holds `&oAverage`; `oAverage.Divide(iCount)`
  recomputes `addi r3, r1, 8`.
- **Dividing by a literal 0.5 becomes `x + x`.** Where the original keeps
  `fdivs` by a constant (`lfs` of 0.5 from `.rodata`), the divisor is a plain
  local (`TFLOAT fHalf = 0.5f;`): GCC folds `x / 0.5f` into `x * 2` and then
  `x + x`, but not a division by a variable.
- **A float wrap loop that stores once:** `if (!(m <= 1.0f)) { TFLOAT f = m;
  do f -= 1.0f; while (f > 1.0f); m = f; }` gives `stfs; fcmpu; cror; bso`
  over a register loop and one store after it. A `while` on the member stores
  every pass.
- **Reading a singleton per branch:** a `APlayerData *p =
  Singleton->m_pUnk34;` hoisted above an `if`/`switch` loads it before the
  test; the original reads `ms_pSingleton->m_pUnk34->m_f...` inside each branch.
- **A constant set inside an inline method is loaded late.** `p->m_iCount++;
  p->m_fTime = 1.5f;` written out loads 1.5 (`lis`/`lfs`) before the count's
  update; the same two statements in an inline member (`m_oTimer.Restart()`)
  load it after the count's store, and the struct's address stays in one
  register (`addi r11, r10, 0x42c; lwz 4(r11); stw 4(r11); stfs 0x42c(r10)`).
  The permuter shows it as "the value comes from an inline function".
- **Block order of a two-value tail:** `if (!a || !b) return 1; return 2;` puts
  `li r3, 1; b end` before `li r3, 2`; `if (a && b) return 2; return 1;` and the
  `?:` form put the 2 first and save an instruction.

## An int constant converted to float at run time

- `li r0,32; xoris r0,r0,0x8000; ... lfd; fsub; frsp` converts a constant
  int at run time. A literal, or a variable whose value CSE can see in the
  same block, is folded to a float constant (and a bit cast of it to an int
  constant). The original's form is an int local set once (`TINT iPage =
  32;`) before a loop and converted after it: CSE loses the value at the
  loop, and the later constant propagation cannot simplify a conversion, so
  reload rematerialises the `li`. Assigning one variable several times
  keeps it in a saved register instead (no rematerialised `li`). Nicktoons
  Unite!'s particle manager start-up (the page shift from `(TFLOAT)iPage`).
- An int local converted in the same block can stay a run-time conversion
  too: `TINT iMax = 0xFF;` then `/ (TFLOAT)iMax` four times (the GUI
  element's GetColour, `li r10,0xff; xoris; ... fsub; frsp` once, shared by
  the four divisions) matches, while `/ (TFLOAT)0xFF` or `/ 255.0f` fold to
  a float constant (50 instructions instead of 56). So a runtime-converted
  constant is worth trying as a named int local even without a loop.
- `new Block[n]` where `Block` is a struct of 32 elements with a
  constructor builds with two nested loops (one per block, a `bdnz` over 32
  inside); `new T[n][32]` builds with one flat loop of `n * 32`.
- **Duplicated tails merge only with one variable:** a jump from inside a
  loop to a block after the loop's fall-through code, the two ending the
  same way, is `for (...) if (found) { p = A(); Tail(p); return x; } p =
  B(); Tail(p); return x;`. With `p` one variable for both paths
  (`mr r8,r10` on the found path), GCC merges the tails; two variables
  leave two copies (particle manager's `GetBatch`).
- **A search loop with an early exit: inline with `return`, not `break`.**
  `for (TUINT8 i = 0; i <= 3; i++) if (a[i] == x) { a[i] = y; break; }`
  written in the function makes GCC peel the first test (`lbz off(rThis)`
  before the loop, indexed loads after). The same loop in an inline member
  that `return`s instead of `break`ing compiles as one plain loop
  (`lbzx` from index 0), as the original has (Nicktoons Unite!
  `APlayerManager::ReplaceUnk2DC`).
- **A counted fill loop written forwards comes out backwards.**
  `for (TINT i = 0; i < 4; i++) a[i] = 4;` on a member array compiles to a
  `bdnz` loop that starts at the last element and steps down
  (`addi r9,rBase,3; stb; subi r9,r9,1`); a loop written backwards gives an
  indexed store instead.
- **Unexplained zeroed stack words or a gap in the frame can be unused locals.**
  An unused local with an inline constructor keeps its stack slot and its
  constructor's stores (two `TDList<T>::Iterator`s: `stw r0,0x8(r1)` and
  `0xc(r1)` with nothing reading them); an unused `TVector4` (empty
  constructor) leaves only 16 bytes of frame. Look at sibling functions of
  the same unit: Nicktoons Unite!'s regions reader has a 32-byte gap
  exactly where the cameras reader keeps its target and eye. Locals whose
  constructor emits code (as the iterators above) are real and stay; ones
  that emit nothing are not written here (see "Frame gaps" below).
- **Frame gaps (`FRAMEGAP`):** when the original's frame has a slot no
  instruction touches and only an unused local reproduces it, the project
  does not write that local (CLAUDE.md, "No padding locals"). The spot gets a
  `// FRAMEGAP:` comment saying the slot's size and offset, and the function
  is logged `parked`. Find them with `rg FRAMEGAP src/`; the aim is to find
  what real code left the slot (a temporary, an inline's local, a block
  scope).
  The older padding locals were removed the same way (12 files; APlayerBehaviour
  and AGiantClam stopped linking). A second opinion (the Neon review) judged
  most of them likely dead locals in the original source, so the gaps may
  come back later as an owner-approved exception with their own tag; until
  then they stay parked.
- **Constants passed to inline functions inside a loop end up in saved
  registers.** `mat->SetTextureNum(3); mat->SetTexture(1, TNULL);` puts 3
  and 0 in callee-saved registers before the loop (`li r21,3; li r22,0`);
  the same stores written as `mat->m_iNumTex = 3;` load each constant with
  `li r0` at its use. The `SetTexture(1, ...)` store also goes through the
  array's address (`addi r9,r9,0x14; stw r22,4(r9)`).
- **Copying x, y and z of a local vector through a reference keeps each
  load after the previous store.** `dst.Set((const TVector3 &)v)` (an inline
  that reads `a_rcVec.x` etc. and sets w to `1.0f`) gives `lfs x; stfs x;
  lfs y; stfs y; ...`, still addressing the local through `r1`;
  `dst.Set(v.x, v.y, v.z, 1.0f)` loads all three first. Through a helper
  such as `v.AsVector3()` GCC keeps `&v` in a saved register instead.
- **A product stored to a member: through a named local or not changes the
  order.** `TFLOAT f = a * k; p[i].m_f = f;` loads `a` before the array
  pointer (`lfs; lwz; fmuls; add; stfs`); `p[i].m_f = a * k;` loads the
  pointer first and swaps later registers.
- **Locals in `{ }` blocks share stack slots; locals declared one after
  another at function scope don't.** When the original's frame grows with
  each repeated section (each section's locals sitting where the previous
  section's argument copies were), declare the locals at function scope with
  different names instead of wrapping each section in a block.
- **No anonymous structs in GCC 2.95 C++** (`anonymous class type not used to
  declare any objects`). To give a word two names (a pointer in some blocks,
  a float in another), use one anonymous union per word:
  `union { void *m_pUnk00; TFLOAT m_fUnk00; };`. An inline accessor that
  returns a reference to a reinterpreted view changes the scheduling.
- **A value picked in an if/else and passed on once:** when both arms of the
  original compute the whole expression and share the tail from the middle
  (each arm: loads, the constant, the first multiply; then one shared
  `fctiwz`... sequence), assign the whole expression to one local in each arm
  (`if (c) uiColour = PACK(a); else uiColour = PACK(b); f(uiColour);`).
  Picking the inputs first gives one sequence after the join; calling `f` in
  both arms isn't merged (`AInGameMessageScreen::ShowMessage`).

## Default stores a struct's constructor leaves behind

- An inline constructor whose fields are themselves class objects (here
  `TColor` colours, each with its own constructor) stores the defaults
  frame-relative (`stw rX, 0x14(r1)`) when the struct is a local. Flow then
  deletes the defaults that a later assignment overwrites.
- With plain `TUINT32` fields in the mem-initialiser list, the same stores
  go through a base register (`addi r9, r1, 8; stw rX, 0xc(r9)`), so they
  are not seen as dead. The constants stay live and are hoisted into saved
  registers, which grows the frame (`AGUIMenuSlider::Init`: 608 vs 600
  instructions, frame 224 vs 200).
- A struct used both ways may be two types in the original: the slider's
  local text record has `TColor` fields, while the text entry's own copy of
  it (at 0xC4, built by the entry's constructor through `this`) needs plain
  fields to match. Here the record and the style are separate structs, and
  the style's `operator=` takes the record.

## An inline helper's pointer parameters keep a local's address in a register

- An inline helper that writes through pointer parameters
  (`Parts(c, &fR, &fG, &fB, &fA)`) leaves `&fR` (`addi rN, r1, 8`) in a
  pseudo; a later call taking `fR` by reference in both arms of an if/else
  then reuses it, computed once before the branch. The original computes
  the address in each arm: write the assignments in the function itself
  (`TFLOAT fR = ...;`). Nicktoons Unite!'s front-end colour step
  (BlendColour: one instruction more, 161 off, until the helper went).

## A float constant kept in a saved register from the top of a function

- When the original loads a pool constant (`lfs f31, 255.0`) at the very
  top, before calls it isn't used across, look for an earlier, folded use
  of the same constant. A struct's inline constructor default such as
  `m_uiColour = Colour(0.0f, 0.0f, 0.0f, 1.0f)` folds to `0xFF`, but its
  `255.0f` load stays as a pseudo that CSE reuses for later `x * 255.0f`.
  That pseudo now lives across calls, so it gets a saved FPR, and the first
  scheduling pass (which may move a set across a call only when its pseudo
  already crosses one) lifts the load to the top.
- Written without that earlier use, the load sits right before its first
  use in a volatile register (`lfs f9`), and the pool order changes. The
  folded default also names 1.0 and 255.0 in the pool at that point.
  Nicktoons Unite!'s on/off entry set-up (fn_7F2109F4: 49 off until the
  picture record's default colour was built this way).

## An array element type's empty constructor and destructor show in the code

- `delete[] p` of items with a destructor, even an empty inline one, reads
  the count word before the items (`lwz r0, -0x8(r11)`), walks the items
  backwards in an empty loop and frees `p - 8`; `new T[n]` allocates
  `n * size + 8` and stores the count. Without a destructor `delete[]` is a
  plain free of `p`. So an empty loop before `TFree(p - 8)` means the item
  type declares a destructor.
- An empty inline constructor on the items matters even when the `new T[n]`
  is dead: in an inline array constructor called with size 0
  (`TArray<T>(10, 0)`: `if (m_iNumAllocElements > 0) m_pData = new T[...];
  else m_pData = TNULL;`) the branch is only removed after the first
  scheduling pass, so each array's stores stay in order (count, grow size,
  allocated count, then data) and two arrays are not interleaved. Without
  the constructor the branch folds early and the scheduler mixes the two
  arrays' stores. Nicktoons Unite!'s HUD manager (AInGameHud: its
  destructor matched once the icon items had both).

## Struct copies into locals, and loop counters

- **A nested plain struct member is block-copied.** The implicit copy
  constructor copies scalar members one at a time (load, store, load,
  store) but a plain struct member as a block (all its loads, then all its
  stores). Three loads in a row before their stores mean those fields are
  one struct member (game/AShadowManager.cpp's `AEntityShadow::m_oLink`).
- **Copy-initialising a local struct from a reference stores through the
  local's address.** `TVector3 v = m.AsBasisVector4(i).AsVector3();` (the
  implicit copy constructor, so `&v` is taken) copies the first word to
  `off(r1)` and the rest through a register holding `r1+off`, and makes `v`
  addressable for the rest of the function. Copied from a by-value return
  (`static inline TVector3 Row(...) { return ...; }`,
  `TVector3 GetPosition() const { return m_vPosition; }`), all words go to
  `off(r1)` directly. Binding the local to a `const T &` (an `operator-=`
  or other inline taking a reference) has the same effect as the copy
  constructor; write those uses per component.
- **`mr rS, r9` in every branch, then `rS` passed after the join: GCSE
  carried a frame address across.** When each branch of an `if` chain
  forms `r1+off` (an inline member's `this`) and the code after the join
  needs the same address, GCSE (`-fgcse`, on at `-O2`) copies it into one
  saved register in each branch. That only says the slot is the same, not
  the variable: in AVladFistAttack's `fn_7F1E9F34` the original declares a
  separate `TVector4 vOffset` in each branch (one in an inner `{ }` block)
  and the camera point and the velocity after it are new locals
  (`TVector4 vCamera = ...;`, `TVector4 vVelocity = VEC_POSY * f;`) that
  take the freed slot. One function-level `vOffset` assigned three times
  copied through address registers and left 298 instructions different;
  the block-scoped form matched.
- **`(const TVector3 &)v` vs `v.AsVector3()` as a call argument:** the
  inline accessor's `this` makes GCC reuse a saved register already holding
  `&v` (`mr r5,r27`); the reference cast forms the address again at the
  call (`addi r5,r1,8`), as the original's sound call in `fn_7F1E9F34` did.
- **A matrix copied to a local and passed to the next call: an inline
  helper re-forms its address.** `TMatrix44 m = a_r; a_r.Multiply(m, b);`
  keeps the block copy's start pointer for the call (`addi r9,r1,72` ...
  `mr r4,r9`). The original's `addi r4,r1,0x48` again at the call comes from
  the copy inside an inline member (Toshi's one-argument
  `TMatrix44::Multiply(const TMatrix44 &)`: copy `*this`, then the
  two-argument Multiply).
- **An 8-byte local object passed by address to several calls: a
  destructor decides whether its address stays in a register.** A class of
  8 bytes or less with no user-declared destructor or copy constructor is a
  register (DImode) candidate: each `&obj` is an `ADDRESSOF`, CSE merges
  them into one pseudo, and the address lives in a saved register
  (`addi r29,r1,8` once, then `mr r3,r29` at each call). With a declared
  destructor (even empty `~T() {}`) the object is an ordinary stack slot and
  every call forms `addi r3,r1,8` again (Nicktoons Unite!'s
  ARenderer::RenderGUIObject and its 8-byte GUI walker).
- **A local saved and restored around a call: plain assignments keep its
  address in a saved register.** `vOld = p->m_v; ... p->m_v = vOld;` with
  struct assignments (block moves) puts `r1+off` in a pseudo at the save,
  CSE reuses it at the restore, and it lives across the call in a saved
  register (`stw rN,4(r25)` with `r25 = r1+off`). When both copies go
  through inline functions with reference parameters (the local
  copy-initialised through a user-declared `T(const T &o) { *this = o; }`,
  and restored through an inline setter `void SetX(const T &v) { m_x = v; }`)
  every word is addressed as `off(r1)` and only the source object's field
  address stays in a register. A struct whose class has no user-declared
  copy constructor (implicit, bitwise) still gets the register (Nicktoons
  Unite!'s TLightingNode::Render: TVector3 needed one). Adding one to a
  shared class changes every class that contains it: their implicit copy
  constructors become memberwise and copy float members through FPRs, so
  give those a `*this = o` copy constructor too (TSphere).
- **Pointer-out stand-ins for by-value returns.** A function the original
  declares as returning a class by value takes the return slot in r3 and
  `this` in r4. Modelled as `T *T::F(Owner *a_pOwner, ...)` returning `this`
  (or as a constructor of a cursor class), the callee compiles the same, but
  callers load r4 before r3, put the temporaries in other slots, and don't
  share a slot between an `End()` temporary and a later discarded result.
  When a caller of such a function is a near miss, rewrite the callee as a
  member returning by value (Nicktoons Unite!'s fixed arrays: `Begin`,
  `End`, `Remove(Iterator)`).
- **A discarded by-value class result: a destructor puts its slot address in
  a saved register.** Repeated `tree.Insert(k, v);` statements whose
  non-POD result is dropped pass the return slot as `addi r3,r1,off` before
  each call. When the type has a declared destructor (even empty `~T() {}`),
  the slot's address is computed once (`addi r3,r1,8; mr r30,r3`) and every
  later call does `mr r3,r30`. Pointer-out forms (`Ret *f(Ret *pOut, ...)`)
  give the same callee but load the arguments in the other order
  (r4 before r3).
- **An inline iterator's copy constructor decides whether a by-value
  argument stays in memory.** With a member-by-member copy constructor the
  result of an inlined search is stored straight into the by-value
  argument's slot and the argument is read back from memory; with the
  implicit (block) copy GCC moves it through registers. Changing a shared
  iterator this way changes every user's code, so give the one container
  its own iterator class (Nicktoons Unite!'s floating-number HUD array).
- **A `for` loop with its own counter is turned into `mtctr`/`bdnz`; a
  counter shared with the function's other loops (`TINT i;` at the top,
  `for (i = 0; i < n; i++)`) is reversed into `subic. rN,rN,1; bne`
  instead.**
- **`mulli rD,rA,255` means the factor was not a literal when the multiply
  was expanded.** `x * 255` with a literal becomes `slwi rT,rA,8;
  subf rD,rA,rT`; the same product with the 255 coming from an inline
  function's argument (or `(TINT)(1.0f * 255.0f)`, folded later) stays a
  `mulli`. A run of `mulli ...,0xff` points at an inline blend taking its
  amount as a parameter (Nicktoons Unite!'s fn_7F054764 colour blend).
- **A user-declared copy constructor moves small structs into memory.** An
  8-byte class without one (an `{index, array}` iterator) can be kept in a
  register pair; when an inline function takes its address it gets a stack
  slot only at the end of RTL generation, past every other temporary, so
  the frame and all later temporaries' offsets shift. Declaring a copy
  constructor (even member-by-member) makes the class addressable: its
  locals and temporaries get ordinary slots in source order, reused like
  any other statement temporary. A temporary or block local that the
  original keeps between other temporaries' slots points at a copy
  constructor (Nicktoons Unite!'s TArray::Iterator, PPropertyReader's
  LoadProperty).
  The same goes for a repeated temporary: twelve `Push(T(id, f()))`
  statements of an 8-byte `T` without a copy constructor get twelve stack
  slots; with one they share a single slot (AAbilityPod's constructor).
- **A constant held in a saved register across a call means an extra
  inline level.** In `Push(T(9, GetString(x)))` the inline constructor's
  constant argument is substituted, so `li rN,9` comes after the call.
  When the constant first passes through an inline function's parameter
  (`AddHint(9, 0x83)`, whose body builds `T(a_iId, GetString(a_iString))`),
  it is copied into a pseudo before the call and stays in a saved
  register (`li r27,9` before the call, `stw r27` after it).
- **A 2-word struct copied word by word (`lwz; stw; lwz; stw`) has a
  user-written member-wise `operator=`.** The implicit assignment of such a
  struct is a block copy (both loads, then both stores).
- **One zero register for stores of different widths means a chained
  assignment.** `a16 = 0; b32 = 0; c16 = 0;` loads 0 into one register for
  the halfword stores and another for the word store; `b32 = 0; a16 = c16
  = 0;` (or any chain mixing them) stores all three from one `li r0,0`
  (Nicktoons Unite!'s AMilkParticles::Unk11; three different chain orders
  give the same code).
- **A `mr r3,rX` hoisted above a loop's exit `beq` means the function returns `void`:**
  when a loop calls a method on the same object at its top, the original's
  bottom test can read `bl IsEmpty; cmpwi r3,0; mr r3,rX; beq top` (no
  `mr` at the loop top). If the source returns a value (even `rX`
  itself), r3 is live on the exit path and the `mr` stays at the loop top
  plus one more at the exit, one instruction longer. (Unk7F05EF50's four
  pool drains.)
- **An empty counted loop right after a store is a constructor:** `li r0,0;
  stw r0,0(r3); li r0,N; mtctr r0; bdnz .; blr` is `T() : m_iFirst(0) {}`
  where a later member is an array of N elements with an empty inline
  constructor (a `TVector4` inside): GCC 2.95 keeps the per-element loop
  with nothing in it. The permuter matches it with `do { } while (0);`
  between the store and an empty loop; that boundary is the init list's
  end. (ACrockerBehaviour's waypoint table.)
- **A switch whose compare tree starts at the larger value:** with every
  case value in -1..127, GCC 2.95 balances the tree with its character cost
  table (`estimate_case_costs`), so two cases 0x2A and 0x57 test 0x2A first
  and then 0x57. The original's `cmpwi 0x57; beq; bgt default; cmpwi 0x2A;
  beq; b default` comes from one more case label on the default's body
  (`case 0x59: default:`); the label adds no code. Look for the value in a
  sibling switch of the same class. (AGhostPirateSchedule.)
- **`static const` vs `extern const` arrays in `.rodata`:** a file-scope
  `static const` table is written at the end of the unit's `.rodata` (after
  the class name string); an `extern const` one is written where it is
  defined.
- **A switch branch that lands inside another case's code:** when a compare
  (`blt`, `beq`) jumps into the body of a different case, GCC's
  cross-jumping merged two identical bodies: look for a missing case that
  does the same thing (AJellyFish's `case 0x2F` plays the same animation as
  an inner `case 4`). To find a missing label, compile the switch with each
  candidate extra value and compare the compare tree with the original's
  (a small script over -5..0x60 takes one compile).

## Findings from APhaseSoldier and ACamera's HUD elements

- **An inline wrapper changes register use:** `vPos /= 2.0f` (inline
  `operator/=` calling `Divide`) recomputes `&vPos` (`addi r3,r1,N`) for each
  call, while a direct `vPos.Divide(2.0f)` next to another use keeps `&vPos`
  in a saved register (one more instruction and one more `stmw` register).
- **`delete m_pX` on a member rereads it:** `if (m_pX) { m_pX->Remove();
  delete m_pX; m_pX = 0; }` reloads `m_pX` and tests it again before the
  virtual destructor call (the call in between may have changed it). Copying
  the member into a local first tests it once.
- **`a[i]` in a loop with calls reloads the slot:** a `for (i = 0; i < 6;
  i++)` over a member array whose body makes calls loads `m_a[i]` again after
  each call; a local copy of the element loads it once.
- **A static aggregate with a non-constant member:** a function-local static
  POD struct with a brace initialiser that names a variable is built by the
  guarded initialiser as `memset(&s, 0, sizeof s)` then member stores. A
  `TFLOAT[4]` static with the same initialiser, or a class with a
  constructor, gives different code.
- **By-value struct return:** r3 is the result slot and r4 `this`; the
  mangled name has no trace of it. The struct's copy decides the copy-out:
  `*this = other` (word `lwz/stw`) versus member-wise floats (`lfs/stfs`).
- **Locals and freed temporary slots:** a temporary's stack slot is free at
  the end of its statement, and the next declared local takes it; declaring a
  local before a statement that makes temporaries moves it to the lower slot.
- **Inline float colour helpers:** `MakeColour(r, g, b, a)` with int
  arguments and a float helper `Colour(fR, fG, fB, 1.0f)` that converts inside
  give the same instructions with the green and blue registers swapped.

## Findings from AGhostSchedule and AGhostRatSchedule

- **A getter called at every use:** when the original calls a small getter
  (`GetGhost()`, 2-3 instructions) before each use instead of once, write the
  call at each use. When both the object and an argument come from the getter,
  the object (and its vtable entry) is read first, then the getter is called
  again for the argument.
- **Separate cases with identical bodies:** two `beq`s from the compare tree to
  one block (instead of one range test) are two `case`s whose bodies were merged
  by cross-jumping; write them as separate cases.
- **Tables declared before their definition:** external-linkage `const` tables
  declared `extern const T a[];` and defined later are written to `.rodata` in
  definition order before the code's constants, and an 8-byte one lands in
  `.sdata2` but is reached with `lis`/`addi`.
- **4 unreferenced bytes between two linked units' `.bss`:** compiled ProDG
  objects align `.bss` to 4, but dtk treats a 4-byte gap before an 8-aligned
  split as padding and links nothing there. End the first unit's range before
  the gap and add `align:4` to the next unit's `.bss` split line; dtk then
  links the gap as padding.
- **`!(x > y)` with an XZ distance:** `if (!(TVector4::DistanceSqXZ(a, b) > m))`
  gives `fcmpu; bgt else`, with z's subtraction before x's square.
- **Returning a vector by value:** a member function whose own code takes r4 as
  `this` and writes through r3 returns a struct by value
  (`TVector4 FindDashPosition()`); the mangled name has no parameter for it.


### Findings from the behaviour units (AGiantClam, AFleabotBoss, AWalker, ACrocker, AZombie)

- **A call in one argument:** when one argument of a call is itself a call
  (`Hash->Query(&pos, &count, &cb, ..., Range())`), ProDG works out the
  other non-constant arguments (`&pos`, `&count`) before that call and keeps
  them in saved registers. If the original computes `&count` right at the
  call, read the singleton, the position pointer and the inner call's result
  into locals first and pass the locals.
- **`if (!(a < b)) { X } else { Y }`:** gives a plain `blt Y` with X as the
  fall-through. Use it when the original's fall-through is the "not less"
  path and the other block is placed later (for example shared with other
  identical stores). `!(a <= b)` gives `cror un,eq,lt` + `bso`; a plain
  `a < b` gives `bge`.
- **CSE substitutes registers that hold the same constant:** after
  `if (iRoll == 1)`, storing `iRoll` may come out as a store of another
  register known to hold 1 (here the task variable, initialised to 1). Doing
  the other assignment first (`iTask = 0x55; m_iUnk128 = iRoll;`) keeps the
  store of `r3`.
- **Range tests:** `x >= 0 && x <= 2` is folded to one unsigned compare
  (`cmplwi`). A `switch` with `case 0`/`case 1: case 2:` gives the signed
  tree (`cmpwi 0; beq; blt default; cmpwi 2; bgt default`), and its case-0
  store can be cross-jumped with an identical store elsewhere.
- **Vector temporaries:** `v = a - b;` (a declared earlier) puts the inline
  `operator-` result in one slot, its return temporary in a second and then
  copies into `v`; passing `a - b` straight to a `const TVector4 &` parameter
  later reuses the same two slots. Vectors declared inside an `if` block free
  their space for later temporaries (a `FindComponent` iterator after the
  block reuses the first one).
- **Function order:** a class with no user-declared destructor gets an
  implicit one emitted at the end of the unit; when the original has the
  destructor right after the constructor, declare and define it. Member
  functions defined `inline` in the .cpp are emitted after the static
  initialiser (as `GetSightRange` is in several behaviour units).
- **Stand-in constants:** an out-of-line stand-in puts its constant before
  the vtable; an inline one (defined in the header) puts it after the class
  name.

### Findings from AEnemySchedule (schedule slots 16 and 17)

- **Where a shared tail lands:** when several `case`s end with the same call
  (`UpdateMoveTask(dt)`), ProDG cross-jumps them into one copy placed at the last
  occurrence in source order. A statement after the `switch` puts the copy at
  the end of the function instead. If the original's copy sits inside a case
  (here right after case 0x1D's own call), write `f(dt); return;` in each case
  that uses it and nothing after the switch.
- **A sum passed straight to a `const &` parameter:** `g(pos + v, ...)` and
  `TVector4 t = pos + v; g(t, ...)` give the same instructions, but the first
  loads the object pointer for `pos` earlier (between the `fadds` of the
  previous statement). A few scheduling differences around a vector sum fed to
  a call: try passing the expression directly.
- **`if (!(a > b)) { ...; return; } X;`** gives `bgt X` with the block falling
  through, for an original that jumps forward on `bgt` to a call placed after
  the other path.
- **`.sdata2` objects, sized or not:** a declaration with a size before the use
  (`extern const TINT a[1];`) gives `li rX, a@sda21`; a declaration without a
  size gives `lis`/`addi`, even for the same section. Both can be defined later
  to fix their order.
- **A 4-byte `.sdata2` object followed by another unit's data:** a "pair"
  whose second word looks like a stray int (`{0x10, 0x37}`) may be a 4-byte
  array followed by the next unit's object. Check who uses the next word.

### Findings from ACrockerBehaviour, AAIDefaultSchedules and APlayerSchedule

- **A float constant one unit off in the last place:** a pool constant like
  0x3C23D70B (0.010000001) where `0.01f` gives 0x3C23D70A is a folded
  product, here `0.1f * 0.1f`. Check the original's bytes when a `$$` sits on
  a float load.
- **A constant's address half in a saved register:** when the original loads
  `lis rN, const@ha` into a saved register right after an earlier call and
  uses it after a later call, name the constant as a `const` local at the top
  of the function (`const TFLOAT fLimit = 0.1f * 0.1f;`).
- **Separate pointer locals for separate tables:** two lists passed to many
  calls in turn are two locals (`pList`, `pHit`); one local reassigned gives
  one register fewer (r29-r31 instead of r28-r30).
- **Explicit cases that do nothing:** a compare tree that tests a range (here
  3-4) on its way to the default comes from listed cases
  (`case 3: case 4: break;`); without them the tree is shorter.
- **Two identical "else" paths keep the condition's compare:** see
  AEnemyBehaviour's slot 42 in unit_notes (not solved).
- **Temporaries versus address-taken locals in the frame:** a local whose
  address is taken gets its stack slot late (after all temporaries), while a
  temporary made by binding a converted pointer to a `T *const &` parameter
  gets its slot when the expression is expanded. If the original has the slot
  early, pass the value through a reference-taking inline helper.
- **Declaring a vector before the loop:** `TVector4 v; v = VEC_POSZ;` inside a
  loop, or vectors declared at the top of the function, change which pointer
  gets which saved register; try both when only register numbers differ in a
  loop.
- **A reference to a member taken inside the loop body copies its base.**
  `for (...) { const TVector4 &rPos = pOwner->m_vTranslation; ... }` makes
  the loop's own copy of the owner pointer (`mr r8,r11`), reads `x` as
  `0x60(r8)` and `y`/`z` through a hoisted `addi r10,r8,0x60`. The same
  reference declared before the loop reuses the register from an earlier
  test with no copy. Try both when the original has a lone `mr` before a
  loop (APlayerBehaviour `CheckOffScreen`).
- **`TMatrix44` has a user-declared copy constructor (`*this = other`), like
  `TVector4`.** With only the implicit one, `TMatrix44 m2 = m;` is a block
  copy whose loop takes the source address into the first register
  (`mr r9,src; mr r11,dst`); through `operator=` the destination comes first,
  as in the original (APickupUnlimitedPower slot 14, and one ASyndicateGrunt
  constructor started matching with no other change).
- **Two blocks the original repeats are written out twice:** GCC 2.95 at
  `-O2` does not unroll loops, so `if (a[0]) ...; if (a[1]) ...;` in the
  asm (no counter, no hoisted base) is written that way in the source.
- **`a_iCount > i` vs `i < a_iCount`:** with `i = 0` and a sum in another
  register holding 0, `i < n` compares that register with `n` (`cmpw
  rSum,rN`); `n > i` folds the 0 and compares `n` with an immediate
  (`cmpwi rN,0; ble`). Use the form whose compare matches (APickupUnlimitedPower
  `ARewardPickups::TakePickup`).
- **Base-pointer local read early, virtual calls on `this`:** in a class
  whose base sits at `this + 0x10`, the original sometimes computes
  `addi rB,this,16` in the first block, then calls virtuals by loading the
  vtable through `this` (`lwz r9,0x24(this)`) and adjusting with `rB`. That
  comes from `ANTCharEntity *pChar = this;` used for an early member read
  (`pChar->m_vTranslation`, `pChar->m_oComponents.GetMotor()`), with the
  later virtual calls written on `this`. Calling them on `pChar` loads the
  vtable through `pChar` (`lwz r9,0x14(rB)`); with no early `pChar` read the
  `addi` lands just before the first call (APlankton and ADoomsdayTrooper
  slot 25).

## A global read as a struct member is not moved above a pointer store

A load of a global scalar (`extern TINT g` or `static TINT g`) can be moved
above an earlier store through `this` (for example `m_p = new X(...);
m_p->F(g);` loads `g` before storing `m_p`, keeping the new pointer in a copy
`mr r0,r3`). If the same word is read as a member of a struct global
(`g_oColour.m_uiValue`), GCC 2.95 keeps the load after the store. A global
set at start-up from a struct temporary (`static TINT g = TColor(0xFFC4007F)
.m_uiValue;`) keeps the dynamic initialiser and gives the scalar read.

## An inline function's strings are written where it is defined

A string literal in an inline member function goes into `.rodata` at the
point where the compiler reads the function's definition, even when the
function itself is emitted at the end of the file (an inline virtual that
the unit's vtable needs). So the string's place among the other strings
follows the `#include` order, while the function's place in the code
follows the order of the out-of-class `inline` definitions. Every unit that
includes the header gets the string, used or not. A function-local `static
const` array is likewise written among that function's constants, while a
file-level one is written at the end. This holds for a `static inline`
helper in the `.cpp` that nothing calls: its strings still land where it
is defined (an unused `GetCalamitousBoss()` put `"CalamitousBoss"` ahead
of `RemoveUnusedActors`'s other strings in ASSeqController).

## Fixing `.rodata` when a fully matched unit won't link

When every function of a unit verifies but the unit can't link, compare
its sections word by word with the original (relocated words masked) and
look at what is missing, extra, or in another order:

- **The strings after `"bad_alloc"`** come from inline functions in the
  headers, in `#include` order. TRenderName.h writes `""` then
  `"[ERROR] %s is to long..."`; TSkeleton.h writes only the `"[ERROR]"`
  message; TTextureFactory.h writes `"TTextureFactoryHAL"` and
  `"TTextureResourceHAL"`. So `""` before `"[ERROR]"` means TRenderName.h
  came first (APropPlayerTeleport), `"[ERROR]"` before `""` means
  AAnimatableObject.h (TSkeleton.h) came first (Unk7F0C4D80), and missing
  TTexture names mean TTextureFactory.h is missing. A header that pulls
  in `<new>` gives `"bad_alloc"` to a unit whose original has none
  (ACameraHelper had to stop including AApplication.h through ACamera.h).
- **A function-local `static const TCHAR *p = "..."`** goes into `.sdata`,
  and its string is written at the declaration's place among the
  function's strings (ASBL1BoulderChaseState's "Bstart"/"Bend").
- **An unreferenced constant first in the unit** (ACameraHelper's -0.9f)
  also fixes the alignment: a unit whose 8-aligned vtable sits 4 bytes
  after the start begins 4 bytes before its first referenced constant.
- **A second `"bad_alloc"` inside one unit's range** means two source
  files: AShieldBob's impact effect (`game/ABobShieldImpact.cpp`) ends with
  its vtable before AShieldVlad's own `"bad_alloc"`.
- **An out-of-line copy the original lacks**, such as an inline `const`
  member used only by other units, is declared `TSTRIPPED` and defined
  `inline` after the class (APropSnapTo::CanSnap).
  The `TSTRIPPED` copy is still compiled at the end of the file, so its
  float constants land at the end of `.rodata`, after the vtables. When the
  original has nothing there, the helper was not a member: a file-local
  `static inline` function taking the object gives the same inlined code and
  no copy (game/AUpgradeMenuPanel.cpp's resize helper).
- **A header's strings sit where it is included.** When a header's `L""` or
  `[ERROR]` text is in the original's `.rodata` after some functions'
  constants, include that header just before the first function that needs
  it (forward-declare its classes in the other headers if they only hold
  pointers) (game/AUpgradeMenuPanel.cpp and `game/AGUIMenu.h`).
- **An inline destructor in the `.cpp`** is emitted at the end of the
  file; the original's place right after the constructor needs it out of
  line (AFxGlow).
- **A constant that sits too early in a function's pool** was named by an
  inlined call whose use of it then folded away. ProDG inlines at the RTL
  level, so a constant argument gets its pool entry when the call is
  expanded, before `1.0f * 255.0f` folds to a constant; a later use of the
  same value reuses that early entry. Opaque white with a computed alpha
  (`(TINT)(a * 255.0f) | 0xFFFFFF00`) is `Unk7F211480Colour(1.0f, 1.0f,
  1.0f, a)` from `toshi/TColor.h` (AProjectileFlareFalling, AScreenRingEffect,
  whose register choice changed too).
- **A GUI translation changed in place** (`t.m_aVectors[2].y += d`) is
  `t.SetTranslation(t.m_aVectors[2].x, t.m_aVectors[2].y + d)`: the store of
  the unchanged x is dropped, and the register choice and store order of a
  preceding `SetIdentity` follow the original (GCSaveLoadState,
  AInGameQuitScreen, AInGamePlayerScreen).
- **dtk can miss a relocation**: a `lis` whose paired `lfs` sits after a
  branch is left without one, and fncmp shows `~~` on an identical
  instruction. Add it under `add_relocations` in `config.yml` (APropPortal).
- **A missing `toshi/TMemory.h`** makes a deleting destructor call
  `__builtin_delete` instead of `TFree`; fncmp doesn't flag it (`??`), but
  ngcld can't link the unit.
- **Function order:** a one-piece `tools/splitunit.py` spec
  (`{"keep": U, "pieces": [{"name": U, "vm": FIRST_CODE, "ro": [LO, HI]}]}`)
  rewrites a unit with its definitions in original address order, taking
  each declaration along with its first user (`reorder_defs.py` can't handle
  one-line definitions). Add forward declarations where a call now comes
  before its callee (ACalamitous, ABob, AVlad, ACrocker).
  It also moves file-level declarations and constants (e.g. `const TFLOAT`
  in `.sdata2`) up to where they are first needed, and that can change what
  GCC inlines: AParticleEmitter's `fn_7F231638` stopped inlining a template
  `PushBack`. objdiff won't flag this when the function wasn't counted yet,
  so run `fncmp --all -q` before and after a reorder; if a function got
  worse, move only the functions that are out of place by hand.
- **`{0, 0, 0, &_._t15T2DynamicVector1Z..., 0, 0}` before a unit's own
  vtable** is a second template vtable copy, not a cleanup record (see the
  bullet on second copies above): name it in `symbols.txt`
  (AProjectileDoodleBob).
- **Functions after the static initialiser** are inline functions written
  out at the end (small virtuals defined in the class, or `inline` in the
  `.cpp`); their constants come after the vtables. An out-of-line one in
  source order needs `inline` (APlayerEntity, ANTCharEntity).
- **Deferred inline order** is definition order: the original's search
  callbacks' `Unk1` before a class defined later (APlayerEntity).
- **Unreferenced -1.0f (or 0.0f, 1.0f) right before the vtables** is the
  constant of a removed function: a `static TSTRIPPED` stand-in at the end
  of the file gives it (most player and enemy units).
- **A `static const` table** (internal linkage) waits for the end of the
  unit: one the original writes where it is defined is `extern const`
  (ANTCharEntity's trail times), and one written with a function's strings
  is a static of that function (ACalamitous's cage names).
- **An inline getter that converts an int to a float** leaves its
  int-to-float double in the unit that writes the class's vtable even when
  `TSTRIPPED`: define it in its only reader's `.cpp` instead
  (ANTCharEntity::GetUnk17C in ABarHudElement.cpp).

## Neighbouring case labels become a range test

`case 0x6F: case 0x70:` sharing one body is compiled as a range test
(`subi`/`cmplwi` or `cmpwi 0x70; ... cmpwi 0x6F; blt`). When the original
tests each value with its own `cmpwi`/`beq` and both jump to one body, the
source had two `case` blocks with identical bodies, which cross-jumping
merged into one. Likewise, a float constant that the original loads into
a saved register just before an inline call (such as a random draw that
can call `Isaac`) is often an inline function's parameter evaluated at
entry: `GetFloatMinMax(3.0f, 5.0f)` loads 3.0 first, where
`GetFloat() * 2.0f + 3.0f` loads it after the call.
- **Bit toggle shape:** `if (m_Values[i / 32] & bit) m_Values[i / 32] &= ~bit; else m_Values[i / 32] |= bit;`
  (index computed like Toshi's `TBitField::Set`) keeps two separate stores:
  the clear path stores straight to `off(rThis)`, the set path uses
  `stwx rV,rP,rT` where `rT` is the tested bit (known zero there) and `rP`
  comes from `mr rP,rThis; lwzu rV,off(rP)`. A pointer-based toggle
  (`*p & bit`) merges the stores into one; an `^=` gives no branch at all.
- **Vtable order follows class definition order (reversed):** two classes
  in one unit whose vtables both land there come out last-defined first.
  To put a small helper's vtable before the main class's (ADanny's enemy
  callback), define the helper after the main class (for example in the
  `.cpp` after the header include).
- **Two constant stores in an if/else become "load one, maybe the other,
  one shared `ori`/store":** when the original shows
  `lwz r0,flag; cmpwi r0,0; lis r0,HI_A; beq L; lis r0,HI_B; L: ori r0,r0,LO; stw r0,...`
  (the second constant reuses `r0` right after the compare), the source
  stored a whole constant in each arm:
  `if (m_bEnabled) p->m = 0xFF00FF; else p->m = 0x7F00FF;`. Cross-jumping
  after register allocation shares the `ori`/`stw` tail, so both arms use
  `r0`. A colour picked into a local first (`c = b ? 0xFF0000 : 0x7F0000;
  p->m = c | 0xFF;`) is merged before allocation: the `lis` is scheduled
  above the compare and gets another register (AGUIFramedText fn_7F215554).
- **A constant's place in the pool follows where its value is first
  named, not where it is used:** fncmp can say VERIFIED while the pool
  order is wrong. ASkinShaderHAL::StartFlush passes 1.0 to a call after
  computing a colour with 255.0; the original's pool has 1.0 first, which
  `TFLOAT fNear = 1.0f;` declared before the colour code gives (a literal
  in the call puts it after 255.0). Same instructions either way.
- **A last test that returns the flag (`li r3,0; beq end; li r3,1; b end`
  with a separate `li r3,0` for the earlier failure):** an `if / else if /
  else` chain of returns, `if (!A()) return FALSE; else if (!B()) return
  FALSE; else return TRUE;`. Nested ifs give a shared `li r3,0` after one
  branch; `return B() ? TRUE : FALSE`, `B() != FALSE` and `!!B()` give
  `li r3,1; bne; li r3,0` (TGUIWidget::Serialise).
