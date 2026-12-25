# ProDG notes: Constructors, destructors, and by-value ABI

Split verbatim from [`docs/archive/prodg_notes.md`](../archive/prodg_notes.md). See [`INDEX.md`](INDEX.md) for the full topic/rule map.

## Constructors, destructors, and by-value ABI

<!-- archive: L108-L113 -->
- **A destructor that loads 0 into a saved register before its first call**
  (`li r30,0` ... calls ... `stw r30,singleton@sda21`) runs member
  destructors before the base's `ms_pSingleton = TNULL`: list members that
  clear themselves (`T2SList`, `~T2SList() { Clear(); }`), not `Clear()`
  calls written in the body (those leave `li r0,0` next to the store).
  (game/ARenderer.cpp `_._18AStaticMeshManager`, game/AGUIAnimatedPicture.cpp.)

<!-- archive: L114-L119 -->
- **Constructors return `this`:** `m_p = new T; if (!m_p->Init()) return;`
  reuses `r3`. So an out-of-line function that fills an object but ends with
  `r3` clobbered by a call (no `mr r3, rThis` before `blr`), or that assigns a
  member with `operator=` instead of constructing it, is a method, not a
  constructor (AWeaponPhaseShift's `fn_7F1948BC`, once misnamed
  `__11AWeaponSlotiPCciii`).

<!-- archive: L120-L125 -->
- **One destruction loop per member array:** a class with `T m_a[4]; T m_b[4];`
  destroys them with two loops, each guarded by an `addic.` null test of the
  array's address; `T m_a[4][4]` gives one flat loop over all sixteen. Four
  loops of four in the original (and four construction loops counting down
  from 3) mean four separate array members (AWeaponPhaseShift's
  `AWeaponSet`).

<!-- archive: L126-L127 -->
- **Member initialisation order:** Members are initialised in declaration order;
  write them in the initialiser list (one member per word, not as an array loop).

<!-- archive: L128-L133 -->
- **Stores through `this+N` mean a sub-object with its own constructor:** when a
  constructor computes `addi rX, r31, N` once and reaches several fields as
  `off(rX)` (instead of `off+N(r31)`), and a later member array's constructor
  loop runs after those stores, the fields are a nested struct whose inline
  constructor does the work. Member initialisers or body assignments on flat
  fields address them from `this` and build the array first.

<!-- archive: L134-L141 -->
- **A destructor that stores only its base's vtables:** when an inline base
  destructor follows the derived destructor's own vtable stores with no call
  in between, ProDG deletes the derived stores as dead (same address, stored
  again). An empty derived destructor then compiles to a byte copy of the base
  destructor: it stores the *base's* vtables and calls the grandparent's
  destructor. A function in class D's vtable that writes another class's
  vtables is this case: give D a data-less base with an inline destructor
  (APropPickupable and APropInteractable share `ACarryableProp`).

<!-- archive: L142-L147 -->
- **Member arrays of a class with a destructor:** the outer loop that builds a
  2-D member array ends with `cmpwi rN, -1; bne` when the element class has a
  destructor as well as a constructor (with only a constructor it ends
  `mr. rN, rM; bge`). The containing class's destructor then destroys the
  array in GCC's own loop, starting with a null test on the array's address
  (`addic. r0, rThis, off; beq`), and walks it backwards.

<!-- archive: L148-L152 -->
- **An interface base that declares no destructor:** when the derived class
  declares the only (inline) virtual destructor, the base's implicit
  destructor is trivial: the derived destructor stores only its own vtable,
  never calls a base destructor, and the destructor is the last vtable slot.
  Declaring `virtual ~Base()` in the base adds a base-destructor call instead.

<!-- archive: L153-L159 -->
- **Derived constructors and base vtable stores:** A derived constructor stores
  the base vtable, then its own. GCC eliminates the first store as dead unless
  a memory read occurs between them (e.g. a base constructor loading a float
  constant like `m_fFrequency(1.0f)` keeps it; an empty base constructor does
  not). Two vtable stores in a row in the original mean the base constructor
  does work after its vtable store — put that work in the base constructor, not
  the derived body.
- **The vtable store comes before the member constructors:** GCC 2.95
  stores a class's own vtable pointer after its bases are built and before
  its members are. When the original stores the vtable before calling the
  constructors of members (`TString16` at 0x3C-0x5C), those members belong
  to the class with the vtable, not to a base class without one
  (AGUIMenu: a made-up base holding all the data stored the vtable
  after the strings).

<!-- archive: L160-L162 -->
- **Destructor in-charge flag:** Destructors take a hidden flag (`2` = destroy
  only, `3` = destroy and free). `delete p;` on a class with a destructor
  compiles to `if (p) p->~T(3)`.

<!-- archive: L163-L169 -->
- **`if (p) delete p;` is not the same code as `delete p;`:** the extra test
  is merged away, but it still changes what the compiler remembers across the
  join: after `m_p->RemoveFromParent(); delete m_p;` the 0 stored by the next
  `RemoveFromParent` is reused from a saved register, while the `if (m_p)`
  form loads it again with `li r0,0` (one extra instruction).
  `AGUIMenu`'s destructor needs the plain form for its last two members
  and the `if` form for the members before them.

<!-- archive: L170-L175 -->
- **Member object vs base class (destructor and constructor shape):** a class
  whose destructor calls another class's destructor with the constant `2`, then
  frees itself (`andi. r0, flag, 1; TFree`), and whose constructor stores its
  own vtable pointer *before* calling the other class's constructor, holds
  that class as a *member*; with a *base* class GCC passes the in-charge flag
  on and stores the vtable after the base constructor.

<!-- archive: L176-L179 -->
- **Inline vs implicit destructors:** `virtual ~T() {}` stores its own vtable
  pointer and calls the base destructor with the in-charge flag; an implicit
  destructor does not store its own vtable pointer (though an inlined base
  destructor still stores the base's).

<!-- archive: L180-L186 -->
- **Implicit destructor of a member's class is called, not inlined:** a member
  whose class derives from a template with an inline destructor
  (`class TResourceTree : public TNodeTree<TResource> {}`) gets an implicit
  destructor that GCC writes out of line (`_._13TResourceTree`) and calls from
  the owner's destructor. Writing `~TResourceTree() {}` inlines the whole
  `DeleteAll` loop into the owner's destructor, as the original does
  (`TRenderInterface::~TRenderInterface`).

<!-- archive: L187-L189 -->
- **Copy constructors with default arguments:** `T(const T &, T2Allocator * = TNULL)`
  counts as the copy constructor: returning `T` by value calls it
  (`fn(ret, &local, 0)`), not a bitwise copy. Default arguments matter.

<!-- archive: L190-L194 -->
- **By-value class parameters:** A class passed by value (such as `TPString8`)
  is constructed by the caller in the caller's stack frame, passed by address,
  and destroyed by the callee (caller emits no destructor after the call;
  callee ends with the parameter's destructor). Write such parameters by value,
  not as references to hand-made holders.

<!-- archive: L195-L198 -->
- **Temporaries vs scoped locals:** A temporary with a destructor
  (`F(TPString8(...))`) keeps its own stack slot until the function ends. One
  stack slot reused across several objects means named locals in separate `{ }`
  blocks.

<!-- archive: L199-L201 -->
- **File-scope objects:** A file-scope object (`AApplication g_oTheApp;`) makes
  GCC emit `__static_initialization_and_destruction_0` and
  `_GLOBAL_.I.<first_global_symbol>` / `_GLOBAL_.D.<first_global_symbol>`.

<!-- archive: L202-L205 -->
- **`__asm__` labels on destructors:** Never put `__asm__("fn_...")` on a
  destructor. On a non-virtual destructor ProDG silently drops destructor calls
  (`delete p` only frees, locals aren't destroyed); on a virtual destructor,
  derived classes and classes holding it as a member fail to compile.

<!-- archive: L206-L208 -->
- **Member arrays of a class with a constructor:** `T m_a[4];` is built and
  destroyed in a counted loop. Four calls in a row in the original (one per
  table at fixed offsets) mean four separate members.

<!-- archive: L209-L216 -->
- **A hand-written fill loop is often an inlined constructor:** an array whose
  element type has an inline constructor is filled by a count-down loop
  (`li rN,count; mtctr; ...; bdnz`, the same as `for (i = N; i != 0; --i, ++p)`).
  If several units fill a local's array with the same constant values before
  using it, give the element type (and the holder) a constructor instead of
  writing the loop. Units that only matched with a pointer alias to the local
  (`T *p = &oLocal;`) often match without it once the constructor is real
  (ACollisionHitRecord / ACollisionHitList in 34 game units).

<!-- archive: L217-L222 -->
- **`delete[]` in an inline function:** A `delete[]` of a class array inside an
  inline member function in a header makes ProDG emit an out-of-line
  `operator delete[]` (`__builtin_vec_delete`, 0x20 bytes) in every unit that
  uses it. The same code written in the calling function emits nothing extra.
  The original linker would have dropped such an unused copy, so either form
  can be the original's (`TOrderTable`'s destructor uses the second).

<!-- archive: L223-L228 -->
- **Class `operator new`/`delete` that call a free function:** With the class's
  vtable in the unit, `-fno-weak` emits out-of-line copies of inline
  `operator new`/`delete` even though every call is inlined; the original
  linker dropped them. Declare them `TSTRIPPED` in the class and define them
  inline after it (the GUI classes and `TGUINew`/`TGUIDelete`).

## Codegen, scheduling, and matching idioms

<!-- archive: L435-L437 -->
- **Inline base-class constructor for member init order:** a non-polymorphic
  base with an inline constructor that has an init list makes its field stores
  come before the `TString16` members' constructors (`TUnk7F210220`).

<!-- archive: L506-L514 -->
- **Function-local statics:** `static T s;` with a destructor gives a guard
  word after the object in `.sbss` (`_.tmp_N.NNN`), and the first call
  registers the destructor with `atexit` through a local `__tcf_N` placed
  just before the function. Both data names keep the compiler's numbers.
  Those numbers come from a label counter that counts every label the unit
  compiles before the static, headers included, so a header change shifts
  them (PPropertyValue's `s_strEmpty.681` became `.708`). The build still
  matches, but `fncmp` reports `@@`/`??` on the static: rename it in
  `symbols.txt` to the number in the current object (`objdump -t`).

<!-- archive: L525-L529 -->
- **Constant tables of classes:** a `static const TVector4 t[] = {TVector4(...),
  ...}` is built by the static initialiser (the class has constructors). A
  table in `.rodata` is a float array (`static const TFLOAT t[8][4]`), cast to
  `const TVector4 *` where used. Nested `{TVector4(...), TVector4(...)}` rows
  in a 2D array of a class don't compile at all.

<!-- archive: L634-L638 -->
- **A static array of pointers filled with `&obj` constants** is emitted as
  data, not code. When the original fills the array at start-up (a run of
  `li`/`stwu` in the static initialiser), set the elements in the constructor
  of a small file-scope object.

<!-- archive: L639-L643 -->
- **Struct returned by value:** `GetHitNormal` (a `TVector4` result) matches only
  as `TVector4 f(void *)`: the result is built in the hidden r3 slot. Returning
  it through a pointer argument (`TVector4 *f(TVector4 *out, ...)`) reads it back
  through a register that the original doesn't have. A call `vNormal = f(x)` into
  an existing local passes `&vNormal` as the hidden argument directly.

<!-- archive: L712-L720 -->
- **A class destructor written after the unit's template instances:** when
  the original has a class's (virtual) destructor at the very end of a unit,
  after the `-frepo` template functions the unit was given (`Begin`, `End`,
  a vector's destructor), define the destructor `inline` in the `.cpp`.
  GCC then defers it with the other inline functions and writes it last,
  with the class's vtable as a local copy. An explicit specialisation that
  must sit between two functions can be declared at the top and defined
  later (game/AShadowManager.cpp).

## Naming discipline and C library (`newlib`)

<!-- archive: L955-L959 -->
- **A member object of a class with a renamed destructor:** `fn_7F2AE610` is
  the destructor of the picture `T2GUIRectangle`. Calling it by hand in a derived
  class's destructor adds a second call for the member; renaming the symbol
  to `_._14T2GUIRectangle` and declaring `virtual ~T2GUIRectangle();` makes the
  compiler emit the one call (`bl _._14T2GUIRectangle` with r4 = 2).

<!-- archive: L960-L966 -->
- **Drafts show the automatic destructor calls; don't write them:** an m2c
  draft of a destructor ends with the member destructors (flag 2), the
  `TSingleton` clear and the base destructor call. Writing any of them in the
  body (`this->Base::~Base()`, `m_oMember.~T()`, `TNodeList` cleanup loops)
  runs them twice and makes the function far too long. Write only the
  user-written part (APhaseSoldierSummon, AWalkerShield, ASSeqState,
  ASpriteShader all matched once those were removed).

<!-- archive: L993-L993 -->
- **Offering a template instance with an inline destructor:** a template function is emitted by the first unit whose code uses it, even in an inline function that is never emitted. Defining `inline Foo::~Foo() {}` in a unit's `.cpp` (when the header declares it out of line) makes that unit offer the member vector's `Clear` (`ACleftMarkers.cpp`, `AParticleMarker.cpp`).

<!-- archive: L1016-L1017 -->
- **A member destructor inlined into another** (`~APulsingTwinEffect` into `~AWalkerGrabBeam`): define the base and derived destructors in the class body (`virtual ~X() {}`). Out of line they become calls. The class keeps its vtable store (the base's), which is the first store in the inlined body.

## A float constant used several times in a constructor

<!-- archive: L1037-L1037 -->
- **An explicit empty virtual destructor stores the vtable:** a derived class without a written destructor gets an implicit one that doesn't set the vtable pointer before calling the base destructor; `virtual ~X() {}` does (the original's `fn_7F0446C4` and its siblings).

<!-- archive: L1041-L1042 -->
- **A class with an explicit `__asm__` label on its destructor breaks array destruction:** `AFleabotBoss`'s `m_aLegs[2]` failed with "no matching function for call to `__dt (int)`". Declare the destructor plainly and rename the symbol afterwards.

<!-- archive: L1043-L1043 -->
- **A non-polymorphic member array of a class with a non-virtual destructor is destroyed with flag 2; a base class gets 0.** An element type that *derives* from the effect class passes 0 to the base's destructor in the array's destructor loop; one that has it as a *member* (`AShrinkRayBeam::m_oBeam`) passes 2, as the original does.

## Findings from the walk-bar and TGUIElement units

<!-- archive: L1054-L1054 -->
- A member struct with a user-declared `operator=` copies field by field; a plain structure is copied as one block (`lwz` of words 0, 3, 1, 2). `m_oRect = other` for a 16-byte plain struct gives the original's order.

<!-- archive: L1055-L1056 -->
- A static array of strings set from a table in the same static initialiser is: array constructor loop, then a loop of `SetString(table[i])` (`TPString8StaticArray<N>`).

## Findings from the camera controller unit (Init)

<!-- archive: L1085-L1085 -->
- Loops over a `T2DList` with the original's `bl Begin; bl End` shape need `Iterator it; Iterator end;` declared first (their default constructor zero-stores both) and `it = list.Begin(); end = list.End();` (each result is built in a temporary, then copied). The same holds for a `T2SList` (inline `Begin`/`End`): `li r0,0; stw r0,0xc(r1); stw r0,0x8(r1)`, then the loop reads both iterators from the stack and tests the `TBOOL` that `operator!=` returns (`li r11,1; cmpw; bne; li r11,0; cmpwi r11,0`). That is `Iterator it; Iterator itEnd; for (it = l.Begin(), itEnd = l.End(); it != itEnd; it++)`. A following `while (l.Begin() != l.End()) delete PopFront();` whose test reads `Begin` through the list's address in a register (`addi r31,r28,0x328` ... `lwz r0,0(r31)`) is the list's inline `l.DeleteAll()` (AStaticMeshManager `ClearItems`).

## Idioms found in the Unk7F21863C pieces

<!-- archive: L1091-L1091 -->
- A float local initialised from a constant in a constructor's mem-initialiser list (`m_fTime(0.0f)`) is loaded into a callee-saved float register before the base constructor call; the same constant assigned in the body is loaded after it.

<!-- archive: L1096-L1096 -->
- `TString8 oName;` calls the one-argument constructor with a null allocator (`__8TString8P11T2Allocator`); `TString8 oName(TNULL)` picks the `(TINT, T2Allocator *)` one.

## Switch on an unsigned value, struct copy forms, and statement-order hill climbs (particle units)

<!-- archive: L1100-L1100 -->
- A local `TVector2 v = *p;` (the user-declared copy constructor, float loads and stores through the stack slot) keeps the local's address out of a register; `TVector2 v; v = *p;` (implicit `operator=`, word copies) makes GCC hoist `&v` into a register used by every later call. Which one the original used shows in whether the second store goes to `4(rN)` or to `0x14(r1)`. Even with identical copies, the choice moves the floating-point registers of the arithmetic that follows (`TMath::LineVsLine2D`: `TVector2 vLine1 = a_rcEnd1; vLine1 -= a_rcStart1;` matches, declare-then-assign is 14 instructions off in register numbers only).

## Findings from the named animation unit (Unk7F022DFC / ANamedAnimation)

<!-- archive: L1109-L1109 -->
- A **dynamic vector without a virtual destructor** (the word after its five data words is an ordinary member) is a `T2DynamicVectorData` subclass with its member functions defined outside the class (`T2DataVector`): the instances are then the original's out-of-line `Clear`/`Reserve`/`Grow`/`Capacity`/`Iterator`/`InsertBefore` copies, in the order the unit first needed them.

<!-- archive: L1111-L1112 -->
- A constructor that is called out of line by other units (`fn_7F023748`) and builds a global in the same unit is a normal non-inline constructor (the global's `__static_initialization_and_destruction_0` calls it); callers that wrote `Initialise()` after the declaration get the same call from the constructor.

## Findings from the GUI system unit (AGUISystem)

<!-- archive: L1127-L1127 -->
- **A run of zero stores in a constructor body came out rotated:** with `a = 0; b = 0; ...; z = 0;` the compiler emitted `z` first and then `a`.. in order. To get the original's order, the store that must come first was written last (`AGUISystem::AGUISystem`, the stores at 0xB0-0xD4).

## Findings from AGhost

<!-- archive: L1144-L1144 -->
- **Two shapes of `TVector4` subtraction:** in most of the game (ADanny, Unk7F06A114, Init, AGhost slot 138) each difference is stored as soon as it is computed, which is the header's `operator-`. In AGhost `OnPlayerAttack` and `OnPossessedHit` and AGhostPirate `MeleeSwing` all three differences are computed before any store. A `Set(x - o.x, ...)` operator- gives that shape but loses six verified functions elsewhere, so the header keeps the first form; the source of the second shape is still unknown.

## Findings from ASSeqController

<!-- archive: L1150-L1152 -->
- An object whose class has a user copy constructor is given an 8-byte
  aligned stack slot, even when it is one pointer. A user destructor alone
  (an empty `~Iterator() {}`) keeps the object in memory but packs it at 4.

<!-- archive: L1153-L1156 -->
- `TDList<T>::Iterator` has an empty destructor and compares through
  `operator T *()` (OpenJPOG's). With a `TBOOL operator!=` the loop test
  becomes `li 1 / cmpw / li 0 / cmpwi`; with the conversion GCC tests the two
  pointers directly and copies the test to the top of the loop. The same
  holds for `TArray<T>::Iterator`: `for (; it.Index() != itEnd.Index(); ++it)`
  gives the original's top test against -1 (TGUIWidgetInfo::AddStateVars).

<!-- archive: L1163-L1164 -->
- `a || b` where both sides build temporaries with destructors adds cleanup
  flags (`li rN,1`); two `if`/`else if` tests with the same body do not.

## Findings from AMiniFleabot

<!-- archive: L1187-L1191 -->
- A `TVector4 v = Func();` constructs in place; the original's copy from a
  temporary (`lwz` from 0x28, `stw` to 0x18) comes from a declaration
  followed by an assignment (`TVector4 v; v = Func();`).

## Findings from AEnemy

<!-- archive: L1206-L1208 -->
- Members set in the constructor's mem-initialiser list are stored before
  the next member's constructor runs (a `TBitField` clearing loop); set in
  the body, they are stored after every member constructor.

## Findings from AEnemyBehaviour

<!-- archive: L1275-L1282 -->
- **A member array of `TString8` (or any class with a destructor) in a
  `T2Array<T, N>`:** the owner's destructor runs the array's element
  destructors in a loop either way, but a plain `TString8 m_a[16]` keeps the
  array's address in r0 (`addic. r0,r30,off` and a later `mr r29,r0`) while
  the inlined `T2Array` destructor puts it straight in a saved register
  (`addic. r29,r30,off`). Through `operator[]`, a `m_a[i].m_iStrLen` test
  becomes `clrrwi.`; the original's `srwi.` is `m_a[i].Length()`
  (ABikiniBottomRebelEntity, ATriggerCounter).

<!-- archive: L1283-L1284 -->
- **A struct element with a constructor** makes the containing class's
  constructor build the array with a counted (`mtctr`/`bdnz`) pointer loop.

<!-- archive: L1317-L1318 -->
- **`v.Negate3(v)`** (Barnyard's two-argument form on the same vector)
  schedules the preceding copy differently from the one-argument `Negate3()`.

<!-- archive: L1329-L1332 -->
- **A class passed by value mangles with `G`:** `f(ADeviceCommand)` is
  `f__...G14ADeviceCommand`, not `...14ADeviceCommand`. The caller copies the
  object to a stack temporary and passes its address (a returned temporary
  is passed without the copy).

## Findings from ACalamitous

<!-- archive: L1385-L1386 -->
- **A by-value accessor** (`TVector4 GetLookAtCopy() const`) makes a temporary
  copy; a reference accessor or a direct read does not.

<!-- archive: L1394-L1397 -->
- **A one-word clearing loop in a constructor**
  (`li i,0; ...; stw 0,0(p); subi p,p,4; addic. i,i,-1; bge`) is a
  `TBitField<32>` member's constructor; the members before it in the
  constructor's body are member initialisers.

## Findings from ACrocker, APlankton, APropDoor and the prop units

<!-- archive: L1424-L1425 -->
- **Assignment vs initialisation:** `TVector4 v; v = c ? A : B;` goes
  through an address register; `TVector4 v = ...` does not.

<!-- archive: L1428-L1429 -->
- **Arrays of empty-constructor types** (`TVector4`, `TMatrix44`) each emit an
  empty count loop: count the loops to tell arrays from single locals.

<!-- archive: L1454-L1459 -->
- **TRef copy vs TRef from a pointer:** the copy constructor stores the
  null *before* it reads the source pointer; `TRef(T *)` reads the pointer
  first (an inline's argument is evaluated before its body). The order in
  the original told that `AToshiAnimationInterface::m_pNamedAnimationSet` is a
  `TRef<ANamedAnimationSet>` member (its destructor's release is then the
  member's own: after jump threading it has the shape of `Release()`).

<!-- archive: L1473-L1475 -->
- **Members a TPString8 member's constructor sets** are stored before the
  constructor body's stores; put the plain members in the initialiser list
  to get the original's store order (APropTrampPlatform).

- **A counted pointer's destructor is an assignment of null** (TRef):
  `~TRef() { *this = (T *)TNULL; }`, with an `operator=` that releases
  without emptying the pointer, then stores and tests it for the increment.
  The original compares the pointer with 0 first and keeps the folded
  increment test, which ends a CSE block. TPString8 has the same shapes
  because it holds a `TRef<TPooledString8>` (next note). The
  release-and-empty form (`if (p) { release; p = 0; }`) left
  ANTCharEntity's fn_7F07C2F0 and ASSeqState::OnRemoval short and
  AFrontEndMovieState's fn_7F00793C 217 instructions off. Changing it also
  changed: `if (p) delete p;` became `delete p;`
  (AControllerRemovedState::OnRemoval); an unused empty string is
  `TPString8 s(TNULL);` (AZombieBase); and the numbers in local static
  names (`s_oFilter.2070`) moved, so rename them in `symbols.txt` (any
  header change that adds declarations moves them).

- **An implicit destructor is called out of line when what it destroys
  holds a member of a class template.** GCC 2.95 inlines an implicit
  (compiler-written) destructor, except when destroying its members or
  bases destroys an array whose elements contain a member of a
  class-template type with a destructor (a `TRef<T>`, directly or inside a
  TPString8): then it emits the destructor out of line and calls it
  (`TSortedArray<TGUIStateVarInfo>`'s from ~TGUIWidgetInfo). A template
  base class or a non-template member doesn't do it, and the compile
  flags don't matter. Where the original inlines such a destructor, the
  class declares one (`~S() {}`): PPropertyReader::DefinitionBlock,
  TFileLexerUTF8::DefineArray. A call to `_._t12TSortedArray...` or another
  implicit destructor in the original is the sign.

## Findings from the projectile, pickup and weapon units (second round)

<!-- archive: L1712-L1714 -->
- **Returning a named local** (`TVector4 v = m.GetTranslation(); return v;`)
  stores the words to the return slot and to the local; `return
  m.GetTranslation();` stores only to the return slot (AWeaponStarFlinger).

## Findings from the hidden-file splits (AFriendEntity, AAnimationBreakpoint, AFadeTransitionState)

<!-- archive: L1735-L1739 -->
- Splitting a range moves `.ctors`/`.dtors`, `.bss` (`ms_oClass`) and the
  `.rodata` block to the file that owns the static initialiser; a `.sdata`
  pointer to a string goes with the file whose `.rodata` holds the string.
  `dtk` refuses a split inside a symbol: shrink the crossing `lbl_` and add
  a new label at the boundary.

<!-- archive: L1759-L1764 -->
- **Inline virtuals and template destructors:** inline virtual members
  defined before the constructor are emitted before the template
  destructors it pulls in (a `T2DynamicVector<T>` member's virtual
  destructor); defined after the class's out-of-line functions, they come
  after them. Move the definitions to match the original's order
  (AGiantClam `Unk145`, `CanBeFrozen`).

## Findings from the near-miss pass (TViewport, GetHitVertices, sound banks)

<!-- archive: L1815-L1819 -->
- **Inline destructors defined in the class are emitted after everything
  else;** the sound banks (Unk7F044684) define each one out of line right
  after its constructor, as the original's order shows. An unused inline
  constructor in the same header was emitted too, so it is now only
  declared.

<!-- archive: L1826-L1831 -->
- **A member array destroyed in a singleton destructor:** the original has
  two shapes. ACrystal (static `ms_pSingleton`) computes the array start in
  `r0` and copies it (`addic. r0,this,off` ... `mr r29,r0`); AShockwaveManager and
  AWaterSplashManager (`TSingleton<T>`) use `addic. r30,r29,off` directly. ProDG
  3.5-3.8.1 give only the first shape for both.

<!-- archive: L1834-L1834 -->
- **Order of inline functions that only a vtable needs (end of a unit):** GCC 2.95 (`cp/decl2.c`, `finish_file`) writes saved inline functions in the order their bodies were finished (`mark_inline_for_output`), keeping those a written vtable references. A template class's in-class member is finished when it is first used, not when its vtable is written. So an inline constructor in a header can pull in a template's destructor early: in game/AGameStateController.cpp, `AInputCommandArray`'s inline constructor in `AInputMapManager.h` finished `~T2DynamicVector<int>` before the event's `ThrowGlobal`, and the two came out swapped. Defining that constructor inline in the unit, after `ThrowGlobal`, fixed it. Vtables themselves come out in the reverse of their classes' declaration order.

<!-- archive: L1835-L1835 -->
- **A base class's vtable and destructor too late at the end of a unit:** when a base class has only inline virtuals and its derived classes' constructors are inlined into out-of-line functions, the inlined constructors only store the derived vtable, so nothing out of line uses the base vtable. GCC then writes the base vtable after the inline functions' constants and its destructor after every other inline function. The original usually has the base vtable with the others and its destructor first: an out-of-line function (removed by the linker) used it. A `TSTRIPPED` stand-in that calls the destructor directly, `p->TBase::~TBase();`, gives both (game/AMusicManager.cpp, game/AAssetStreaming.cpp). Declaring the destructor in the class and defining it in the .cpp gets the order right, but the derived destructors then call it instead of inlining it.

<!-- archive: L1836-L1836 -->
- **`__asm__` labels on class template members are ignored:** the instance gets the template-mangled name (`Pop__t14T2DynamicStack1Z...`) and the call goes unresolved. Put the functions that have fixed names (a non-template class's constructor, `Push`, `Pop`) in a non-template base class and derive the template from it (ALevelArea.h).

<!-- archive: L1843-L1843 -->
- **How many times a vector result is copied tells the form:** `(a - b).MagnitudeSq()` and `TVector4 v = a - b;` copy the operator's result once (into the temporary or the variable); `TVector4 v; v = a - b;` copies it twice (result, return temporary, then `operator=`), as in ANTCharEntity's trail sampler fn_7F07EC88.

<!-- archive: L1856-L1856 -->
- **Small structs passed by value:** a plain 8-byte struct passed by value is loaded into registers at the callee's entry (`lwz rA,0(r5); lwz rB,4(r5)`). The original keeps the pointer and copies the struct word by word into a new stack copy when passing it on, which needs a user copy constructor that copies the whole object (`T(const T &o) { *this = o; }`); a member-by-member float copy gives `lfs`/`stfs` (game/ACamera.cpp `AHudPair`).

<!-- archive: L1903-L1906 -->
- **A zeroing loop before a constructor's body can be the array's element
  constructor:** a loop over a member array that runs before the body
  (interleaved with the vtable store) comes from the element type's own
  constructor, not from code in the body.

## Findings from the platform units (APropPlatform)

<!-- archive: L2072-L2072 -->
- **Constructor member order:** when the original sets every scalar member in declaration order, then calls the constructor of a later member (here a dynamic vector at 0x230) and only then sets the members after it, the scalars are member initialisers. Body assignments put the member constructor's call first.

<!-- archive: L2078-L2078 -->
- **A local holding a call result whose argument is a temporary:** `p = Find(TPString8::Create(...)); m_a[i] = p;` stores after the temporary's destructor; `m_a[i] = Find(TPString8::Create(...));` stores before it.

## An int constant converted to float at run time

<!-- archive: L2145-L2147 -->
- `new Block[n]` where `Block` is a struct of 32 elements with a
  constructor builds with two nested loops (one per block, a `bdnz` over 32
  inside); `new T[n][32]` builds with one flat loop of `n * 32`.

## Default stores a struct's constructor leaves behind

<!-- archive: L2223-L2226 -->
- An inline constructor whose fields are themselves class objects (here
  `TColor` colours, each with its own constructor) stores the defaults
  frame-relative (`stw rX, 0x14(r1)`) when the struct is a local. Flow then
  deletes the defaults that a later assignment overwrites.

<!-- archive: L2227-L2231 -->
- With plain `TUINT32` fields in the mem-initialiser list, the same stores
  go through a base register (`addi r9, r1, 8; stw rX, 0xc(r9)`), so they
  are not seen as dead. The constants stay live and are hoisted into saved
  registers, which grows the frame (`AGUIMenuSlider::Init`: 608 vs 600
  instructions, frame 224 vs 200).

<!-- archive: L2232-L2237 -->
- A struct used both ways may be two types in the original: the slider's
  local text record has `TColor` fields, while the text entry's own copy of
  it (at 0xC4, built by the entry's constructor through `this`) needs plain
  fields to match. Here the record and the style are separate structs, and
  the style's `operator=` takes the record.

## An array element type's empty constructor and destructor show in the code

<!-- archive: L2266-L2271 -->
- `delete[] p` of items with a destructor, even an empty inline one, reads
  the count word before the items (`lwz r0, -0x8(r11)`), walks the items
  backwards in an empty loop and frees `p - 8`; `new T[n]` allocates
  `n * size + 8` and stores the count. Without a destructor `delete[]` is a
  plain free of `p`. So an empty loop before `TFree(p - 8)` means the item
  type declares a destructor.
- `delete p` of a class with a destructor, even an empty inline one, tests
  `p` first (`mr. r3,r3; beq` around the `TFree` call); without one it calls
  `TFree` straight away. AModelLoader's `T2DList<AMaterialNodeRef>::DeleteAll`
  has the test, so the node type declares `~AMaterialNodeRef() {}`.

<!-- archive: L2272-L2281 -->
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

<!-- archive: L2346-L2354 -->
- **Pointer-out stand-ins for by-value returns.** A function the original
  declares as returning a class by value takes the return slot in r3 and
  `this` in r4. Modelled as `T *T::F(Owner *a_pOwner, ...)` returning `this`
  (or as a constructor of a cursor class), the callee compiles the same, but
  callers load r4 before r3, put the temporaries in other slots, and don't
  share a slot between an `End()` temporary and a later discarded result.
  When a caller of such a function is a near miss, rewrite the callee as a
  member returning by value (Nicktoons Unite!'s fixed arrays: `Begin`,
  `End`, `Remove(Iterator)`).

<!-- archive: L2355-L2362 -->
- **A discarded by-value class result: a destructor puts its slot address in
  a saved register.** Repeated `tree.Insert(k, v);` statements whose
  non-POD result is dropped pass the return slot as `addi r3,r1,off` before
  each call. When the type has a declared destructor (even empty `~T() {}`),
  the slot's address is computed once (`addi r3,r1,8; mr r30,r3`) and every
  later call does `mr r3,r30`. Pointer-out forms (`Ret *f(Ret *pOut, ...)`)
  give the same callee but load the arguments in the other order
  (r4 before r3).

<!-- archive: L2363-L2369 -->
- **An inline iterator's copy constructor decides whether a by-value
  argument stays in memory.** With a member-by-member copy constructor the
  result of an inlined search is stored straight into the by-value
  argument's slot and the argument is read back from memory; with the
  implicit (block) copy GCC moves it through registers. Changing a shared
  iterator this way changes every user's code, so give the one container
  its own iterator class (Nicktoons Unite!'s floating-number HUD array).

<!-- archive: L2380-L2393 -->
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

<!-- archive: L2417-L2423 -->
- **An empty counted loop right after a store is a constructor:** `li r0,0;
  stw r0,0(r3); li r0,N; mtctr r0; bdnz .; blr` is `T() : m_iFirst(0) {}`
  where a later member is an array of N elements with an empty inline
  constructor (a `TVector4` inside): GCC 2.95 keeps the per-element loop
  with nothing in it. The permuter matches it with `do { } while (0);`
  between the store and an empty loop; that boundary is the init list's
  end. (ACrockerBehaviour's waypoint table.)

## Findings from APhaseSoldier and ACamera's HUD elements

<!-- archive: L2461-L2463 -->
- **By-value struct return:** r3 is the result slot and r4 `this`; the
  mangled name has no trace of it. The struct's copy decides the copy-out:
  `*this = other` (word `lwz/stw`) versus member-wise floats (`lfs/stfs`).

## Findings from AGhostSchedule and AGhostRatSchedule

<!-- archive: L2490-L2491 -->
- **`!(x > y)` with an XZ distance:** `if (!(TVector4::DistanceSqXZ(a, b) > m))`
  gives `fcmpu; bgt else`, with z's subtraction before x's square.

<!-- archive: L2492-L2496 -->
- **Returning a vector by value:** a member function whose own code takes r4 as
  `this` and writes through r3 returns a struct by value
  (`TVector4 FindDashPosition()`); the mangled name has no parameter for it.

## Findings from the behaviour units (AGiantClam, AFleabotBoss, AWalker, ACrocker, AZombie)

<!-- archive: L2525-L2529 -->
- **Function order:** a class with no user-declared destructor gets an
  implicit one emitted at the end of the unit; when the original has the
  destructor right after the constructor, declare and define it. Member
  functions defined `inline` in the .cpp are emitted after the static
  initialiser (as `GetSightRange` is in several behaviour units).

## Findings from ACrockerBehaviour, AAIDefaultSchedules and APlayerSchedule

<!-- archive: L2592-L2597 -->
- **`TMatrix44` has a user-declared copy constructor (`*this = other`), like
  `TVector4`.** With only the implicit one, `TMatrix44 m2 = m;` is a block
  copy whose loop takes the source address into the first register
  (`mr r9,src; mr r11,dst`); through `operator=` the destination comes first,
  as in the original (APickupUnlimitedPower slot 14, and one ASyndicateGrunt
  constructor started matching with no other change).


## Findings from PPropertyReader

- **A local's destructor right after an error call, then a jump to shared
  cleanup code, is a `goto` out of the local's scope.** In
  `PPropertyReader::Load` the original destroys `oNextToken` straight after
  `Warning(...)` and branches to the common `Close(); return TFALSE;`, with
  the success return (`return TTRUE;`, the outer token's destructor) placed
  after that block. ProDG runs a scope's cleanups where a `goto` or `return`
  leaves it, so `{ Token t = ...; if (bad) { ...; Warning(...); goto failed; } }
  return TTRUE; ... failed: Close();` gives that layout. An if/else with the
  return in the else puts the return block first and shares one destructor
  block (53 differ); OpenBarnyard's early return puts the success path before
  the warning (114). On the success path the token's type is known to be EOF,
  so its destructor's type test folds away entirely.

- **A class's inline virtual destructor after the static initialiser: a
  stripped function used its constructor.** TGUIInputContext's unit ends
  with `__static_initialization_and_destruction_0`, then
  `ContextCommandInfo`'s deleting destructor, then the inline virtuals of
  its own vtable. The destructor is inline (no key function), so GCC 2.95
  writes the class's vtable and the destructor only in a file that uses
  the constructor; in the original that was `AddContextCommand`
  (`new ContextCommandInfo(id)`), which the linker stripped. A `TSTRIPPED`
  definition of it gives the same vtable and order. The same unit's
  constructor needed `InputMapping() {}`: the inlined `TArray(10, 0)`
  keeps the loop notes of its dead `new T[n]` element loop, and they end
  the scheduling region before `mr r3,this` (the permuter had found
  `do { } while (0);` in the body, which does the same).

## The flag of a temporary destroyed only on one path (AInputMapManager)

- **A temporary in the second operand of `&&` (or `?:`) gets a cleanup flag:**
  `li rF,0` before the condition, `li rF,1` once the temporary is built, and
  `cmpwi rF,0` before its destructor. GCC 2.95 (`expand_decl_cleanup`) puts
  the `li rF,0` right after the last *unconditional* cleanup of the block, not
  where the `&&` starts. In `it != m.End() && (it->GetSecond().m_iFlags & f)`
  (a by-value `GetSecond()` of a struct with a `TPString8`) the flag is cleared
  after the `End()` call; with `m.IsValid(it) && ...` (an inline that calls
  `End()`) it is cleared before it, the flag lives across the call and takes
  a saved register (AInputMapManager::GetEventCommands, 66 to 45 differ).
  When the original clears the flag after a call that ours makes after the
  clear, look for the call inside an inline in ours.

- **A sorted-array push of a small struct item: copy constructor, member-wise
  `operator=`, position by value.** When the original's inlined push stores
  the item into the array one word at a time (`lwz r0,0(rB); stwx r0,...;
  lwz r0,4(rB); stw r0,4(...)`) and reuses one stack slot for the item in
  every push, give the item a member-by-member copy constructor (BLKmode:
  one reused slot, no `ADDRESSOF` register pair per push) and a member-wise
  `operator=` (the implicit one loads both words first). When the original
  reads the insert position's index back from its stack slot
  (`lwz r9,0x10(r1)`) after the gap code, the insert takes the iterator by
  value (OpenBarnyard's `T2Vector::InsertBefore(Iterator, const T &)`); a
  `const Iterator &` keeps the slot's address in a saved register. An item
  variable set field by field before each push stores straight to the stack
  (`stw r9,12(r1)`); a constructed temporary stores its constructor's
  arguments through its address register (Nicktoons Unite! HUD icon tables,
  70% and 76% to 99.7%).

## Findings from TGUIWindow's focus map

- **Several error blocks in a loop, each with its own copy of the scope's
  destructors before a branch to the next one (`lwz r11,0x18(r1); ...;
  bl Delete; stw rZ,0x18(r1); b NEXT`):** each block ends with `continue`.
  Like a `goto`, a `continue` runs the cleanups of the scopes it leaves at
  the jump; a block that falls off the end of an `if`/`else` shares the one
  cleanup at the end of the loop body instead. Cross-jumping then merges
  identical tails into one block's copy. With `continue` after every error
  (OpenBarnyard's form) TGUIWindow::DeserialiseFocusMap went from 551 to
  564 instructions (the original's count), 545 to 324 differing.
- **Copying a derived struct as two words, then the third (`lwz r11,0;
  lwz r12,4; stw; stw; lwz r0,8; stw`), where yours loads all three
  first:** the struct has a user-written `operator=` that assigns the base
  (`Base::operator=(o)`, one 8-byte block move) and then the member. The
  implicit `operator=` copies the whole object as one block (all loads,
  then all stores). Same unit: the focus map's copies in
  `TSortedArray::InsertGap` and in `NotifyDescendantRemoval`'s erase loop.
- **An entry built from a key without the key's default stores:** a
  constructor that assigns the base in its body (`N(const K &k) {
  K::operator=(k); }`) first runs `K()`'s member initialisers (`li r0,6;
  stw` here); `N(const K &k, W *n) : K(k), m_n(n) {}` copies the key
  straight in. The original used both: the first for a search key
  (`GetFocusNeighbour`), the second for the entry it inserts.

## Findings from AGUISoundFactory's lookups

- **A key's destructor reading the key's address from a register copy
  (`addi r28,r1,0x10; mr r18,r28` before a loop, then `mr r3,r18; li r4,2;
  bl _._X`) while its constructor calls use `addi r3,r1,0x10` directly:**
  the key is a named local of an inline function that builds it and
  returns the search result (`static inline Iterator FindSound(Array &a,
  const PPropertyName &n) { Key oKey(n); return a.Find(oKey); }`). A
  destructor inlined inside another inline function keeps `this` in a
  pseudo, so the destructor's address is set into a register at the end;
  GCSE's partial redundancy pass finds the same frame address already in
  the search's key pointer and copies it into a new register right after
  that computation. A temporary or local in the function itself gives
  `addi r3,r1,N` at the destructor. A temporary built inside the helper
  (`return a.Find(Key(n));`) also gives the copy, but routes the
  constructor calls through the register too (the inlined constructor
  returns `this`, the temporary's value). `Find` taking the key by value
  changes nothing: g++ 2.95 destroys a by-value parameter in the callee,
  but inlining maps the parameter's address back to the caller's constant
  frame address. AGUISoundFactory's two lookups went from 143 differing
  to matching.

## Findings of 2026-12-24 (the last near misses)

- **The compiler's own copy constructor is a call only when it has more than about
  80 instructions before optimisation;** a smaller one is inlined. Padding
  written as an array adds a copy loop: use `__attribute__((aligned(16)))` on
  the next member instead (AEnemyTrigger).
