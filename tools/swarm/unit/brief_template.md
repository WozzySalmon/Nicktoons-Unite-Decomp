You are decompiling one unit of Nicktoons Unite! (GameCube) for a matching
decompilation. The project rules are in your system prompt (CLAUDE.md).
Your working directory is a git worktree of your own: {WT}
Write files only inside it. You may read anything under /root/tools
(OpenBarnyard, OpenJPOG, OpenToshi) for reference.

## Your task

The unit `{UNIT}` ({SIZE} bytes of code) is a generated stub: it only
registers its class(es), with a placeholder layout. Write its real source.

{CLASSES}

Functions in the unit (from `python3 tools/class_units.py {UNIT}`):
{FUNCS}

{EXAMPLES}

Steps:
1. Read `build/context.md` first — it already has the pre-generated `strrefs`,
   `m2c` drafts for every function in this unit, `vtdiff`/`vtdecl` output (if
   applicable), and `include/` grep hits for symbols referenced by
   `build/GNOE78/asm/{UNIT_S}`. Read `build/GNOE78/asm/{UNIT_S}` for full
   instruction details, and look the class up in OpenBarnyard/OpenJPOG for
   names and logic.
2. Write the source in `src/{UNIT}` (replace the stub) and the class in a
   new header `include/game/CLASS.h` (or include/toshi/ for a T* engine
   class). Use the project's existing headers and classes; extend them
   when you need more (see the rules). Declare functions YOUR unit defines
   WITHOUT `__asm__` labels (`__asm__` labels are only for other units'
   functions).
3. Compare ALL functions at once (compiles once, takes <1s):
   `python3 tools/fncmp.py src/{UNIT} --all`
   It prints a summary table (including `[as MANGLED]` names to put in
   `link.json`'s `"renames"`) and diffs for every mismatching function (pass
   `-q` for summary only). For a single function or subset you can also run
   `tools/fncmp.py src/{UNIT} SYMBOL TARGET` or
   `tools/fncmp.py src/{UNIT} SYM1=TGT1 SYM2=TGT2 ...`.
   Only VERIFIED (exit code 0) counts. UNVERIFIED means a callee is
   declared by a C++ name: declare that external callee with the original's
   name (`__asm__("fn_...")`) instead. `_GLOBAL_.I`/`_GLOBAL_.D` stay
   UNVERIFIED until the unit is linked; that is expected.
   A `$$` on a constructor's or destructor's vtable load means the vtable's
   words differ: run `ninja`, then `python3 tools/vtcheck.py {UNIT}` to
   see which slot. A slot
   that holds the parent's function means your override's name or
   arguments differ from main's declaration of that slot: use main's slot
   name and arguments (check the parent function's code in the original
   for the arguments it reads). Never keep a non-virtual copy beside it.
   A `$$` on an `lfs`/`lfd` means the constant's value differs: read the
   original's bytes at the label it loads (`fncmp.original_bytes`, below)
   and use that exact value (one shield passed 0.35f where the original has
   1.4f; a sound played at 7.0f instead of 2500.0f).
4. Function order matters for linking: GCC writes inline functions (those
   defined in the class body, or declared `inline`) after the static
   initialiser. A function that comes after
   `__static_initialization_and_destruction_0` in the original's .s file
   must be inline; one before it must not.
5. Link the unit (this is the real test: it compares every byte, data
   included). Write `link.json` in the worktree root and run
   `python3 tools/link_unit.py link.json`, then
   `python3 configure.py && rm -f build/GNOE78/ok && ninja`. It must print
   `build/GNOE78/main.dol: OK` and `build/GNOE78/vmtext.bin: OK`, and
   `python3 tools/check_link.py` must report 0 missing names.
   Never edit config/ or configure.py by hand: link_unit.py does it.
   Example, AParticleGravity's link.json:
   ```
   {"unit": "game/Unk7F22E870.cpp", "name": "game/AParticleGravity.cpp", "matching": true,
    "ranges": {".rodata": ["0x800A69D8", "0x800A6AB8"], ".bss": ["0x8012D724", "0x8012D754"]},
    "renames": {"fn_7F22E8E0": "__16AParticleGravity"}}
   ```
   - "name": the class's name (one class), or keep the Unk name.
   - ".rodata": from the unit's `"bad_alloc"` block (a label just before
     its vtable and floats, after the previous unit's class name string)
     to where the next unit's `"bad_alloc"` block starts. Suggested from
     symbols.txt: {RODATA_HINT}. Check it in
     config/GNOE78/symbols.txt and with the bytes.
   - ".bss": its TClass object(s) (`ms_oClass`, 0x30 bytes each), plus any
     other statics of the unit. Suggested: {BSS_HINT}.
   - Labels that cross your ranges' start or end are cut there by
     link_unit.py itself. "split_labels" is only for other cuts inside
     your range (e.g. `["0x800A7850"]`).
   - "renames": EVERY function your unit defines — constructor
     (`fn_` to `__{MANGLED}`), compiler-written destructor (`fn_` to
     `_._{MANGLED}`), AND every member/virtual function defined in your
     `.cpp`. Never put `__asm__("fn_...")` on functions defined in your own
     unit (`__asm__` labels are only for OTHER units' functions); instead
     declare your own functions without `__asm__` and map each original
     `fn_` name to its compiled mangled name (shown by `fncmp.py --all` or
     `build/binutils/powerpc-eabi-objdump -t`). If a class's vtable label
     in symbols.txt is an `lbl_` name, rename it to `_vt.{MANGLED}` (for
     that class's own mangled name) as well.
   After link_unit.py, the unit's file is `src/game/NAME.cpp`, and the
   targets are in `build/GNOE78/asm/game/NAME.s` once ninja has run (so
   the static initialiser's target becomes
   `game/NAME:__static_initialization_and_destruction_0`).
   A T* engine class (header in include/toshi/) goes in `toshi/NAME.cpp`.
   If the OK check fails, compare your object's `.rodata` with the
   original's bytes:
   `python3 -c "import sys; sys.path.insert(0,'tools'); import fncmp; print(fncmp.original_bytes(0xSTART, 0xSIZE).hex())"`
   against `build/binutils/powerpc-eabi-objdump -s -j .rodata build/GNOE78/obj/game/NAME.o`
   (vtable slots are zero in the object; the linker fills them). Usual
   causes: a function that should be inline (or not), the order of
   strings and constants, a missing include that brings strings, a wrong
   TClass alignment or size. If you can't make it pass, set
   "matching": false in link.json, run `python3 tools/link_unit.py link.json`
   again, and say so.

## Known solutions (use these before inventing your own)

- Bytes in `.rodata` that no code uses (floats, strings) are the data of
  functions the original linker removed. Give them with a `TSTRIPPED`
  stand-in function that uses those values, with a comment saying it is a
  stand-in (src/game/AWeaponGhostPhaseable.cpp, src/game/AMotorComponent.cpp).
  Never write float bytes, or any other data, as a string literal of raw
  bytes or a char array: write the data as what it is (floats, ints,
  structs, string literals).
- Four zero bytes right after `"bad_alloc"` (before the first string,
  float or table) are the `""` of a removed inline member: declare
  `const TCHAR *UnkStripped() TSTRIPPED;` in your class and define it
  `inline const TCHAR *T::UnkStripped() { return ""; }` after the class
  (include/game/AGorillaSchedule.h). A stripped float stand-in goes out of
  line in the .cpp, after the function whose constants it follows (an
  inline one's constant comes after the vtable). Don't fold such bytes
  into a struct of your own data.
- A global your unit defines (a task table, an `extern const` array) gets
  a name with your class in it (`s_aPlanktonStunnedTasks`, not
  `s_aStunnedTasks`): SN's linker silently binds two units' globals of the
  same name to one of them. Strings are plain string literals (a local
  `const char *` when the original loads one address twice), never
  char arrays wrapped in structs.
- A function's float constants are plain literals in its code (`0.04f`,
  `-1.0f`). GCC writes each function's constants into `.rodata` before the
  next ones, in function order, and loads them with lis/lfs. Never gather
  your unit's constants in a struct, and never name your unit's own data
  `lbl_XXXXXXXX` or give it an `__asm__("lbl_...")` label: that hides wrong
  values from fncmp. Your unit's own objects (a static member, a table) are
  defined under their C++ names, with a link.json rename from the lbl_ name.
- The game's world entities (the owner of an `ANTEntityComponent`, the
  objects with a component list at 0x28, a translation at 0x60 and a vtable
  pointer at 0x14) are `ANTWorldEntity` (include/game/ANTWorldEntity.h,
  TObject at 0x18). Use that class; give a slot you call its type there
  and add members you read there. The players are `APlayerEntity`
  (include/game/APlayerEntity.h, slots 72-198), reached through
  `TUnk80195D14::ms_pSingleton->m_apPlayers[i]` (include/game/TUnk80195D14.h).
  Never write your own "view" class of an entity. An override copies the
  shared slot's declaration exactly (same name, return type and argument
  types; e.g. slot 11 `Unk7F082B5C(TFLOAT a_fDeltaTime)`, slot 12
  `Unk7F083FF4(const TMatrix44 &a_rcTransform)`, slot 14
  `Unk7F084118(const TVector4 &a_rcPosition)`, slot 32
  `Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk)`, slot 34
  `Unk7F0828CC(class TUnk7F069E78 *a_pProperties)`, slot 43
  `Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)`, slot 61
  `Unk7F084724(TVector4 &a_rOut)`, slot 66
  `Unk7F082B04(const TVector4 &a_rcColour)`, APropTrigger's slot 72
  `TBOOL Unk7F153FCC(TObject &a_rObject)`, the object slot 32 got): a different argument list
  makes a new slot and shifts the whole vtable. If the original reads an
  argument the shared declaration lacks, say so in your report: never bind
  two declarations to one label. A class passed by value (`TPString8`
  included) is built by the caller and destroyed by the callee: write the
  parameter as a by-value class, not a hand-made holder class. A function your unit
  defines is declared without an `__asm__` label and renamed in link.json.
- Behaviours (`AAIBehaviour`, include/game/AAIBehaviour.h, and
  `AEnemyBehaviour`, include/game/AEnemyBehaviour.h): slot 35 is
  `Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)`.
  To find the owner's first component of a class, use
  `((ANTWorldEntity *)m_pUnk0C)->FindComponent<T>()` (it returns TNULL when
  there is none); to walk a component list yourself, use
  `T2SList<ANTEntityComponent>::Iterator` (include/toshi/T2SList.h). Never
  write your own iterator struct or convert list nodes with byte arithmetic.
- An entity class you derive from or construct (an actor, a prop, an
  enemy) gets its parent from those headers: `ANTWorldEntityAnimated`
  (include/game/ANTWorldEntityAnimated.h, 0x150 bytes, constructors
  fn_7F08494C with a pooled name and fn_7F084BA4) is the parent of the
  AActor* classes; `ANTCharEntity` (include/game/ANTCharEntity.h, 0x2E0
  bytes, constructor fn_7F078DE0, slots 81-144) derives from it and is the
  parent of the characters; `AEnemy` (include/game/AEnemy.h, 0x400 bytes,
  constructor fn_7F0BC9DC, vtable lbl_8005C838, slots 145-178; a 0x10-byte
  list node first, so its vtable pointer is at 0x24 and TObject at 0x28) is
  the parent of the enemies. Run vtdiff against each to see which one your
  parent derives from (the one with the fewest differences in the shared
  slots). `python3 tools/vtdecl.py CHILD_VT PARENT_VT HEADERS...` prints the
  declarations themselves (see its docstring). For a parent nobody has written yet, make a header for
  it that derives from the nearest shared one and declares only the slots
  whose function differs from that parent's vtable, plus its new slots:
  `python3 tools/vtdiff.py CHILD_VTABLE PARENT_VTABLE` lists them (for
  example `lbl_80055178`, ANTWorldEntityAnimated's, against the default
  `lbl_80054DD8`, ANTWorldEntity's). Never copy all of an ancestor's slots
  into a flat placeholder class with its own vptr base.
- More shared parents: `ANTWorldEntityStaticMesh` (include/game/
  ANTWorldEntityStaticMesh.h, 0x100 bytes, vtable lbl_80055498),
  `AWorldPropStatic` (AWorldPropStatic.h, 0x110 bytes, lbl_8007A528) and
  `AWorldPropAnimated` (AWorldPropAnimated.h, 0x170 bytes, lbl_8007A1A8; the
  props), `APropDoor` (APropDoor.h, 0x1A0 bytes, lbl_8007A940), `APickup2`
  (APickup2.h, 0x180 bytes, lbl_8007C168; the pickups), and
  `AAIBehaviour` (AAIBehaviour.h, 0xE0 bytes, an ANTEntityComponent, vtable
  lbl_800977B0; the AI behaviours). `TUnk7F13ED24` (a list, then a vtable
  pointer) is the later base of the props and AEnemy. Check the TClass
  parent of your class's parent (its stub's `TClass ...ms_oClass("...",
  &PARENT::ms_oClass`): derive from that class, and from its header if one
  exists.
- Schedules: `AAISchedulePure` and `AAISchedule` (include/game/AAISchedule.h,
  AAISchedule 0x40 bytes, vtable lbl_80098010, an ANTEntityComponent) and
  `APlayerSchedule` (APlayerSchedule.h). AEnemySchedule derives from AAISchedule.
- A `.rodata` table of `0, 0, 0, fn_X, ...` words that code stores at an
  object's offset 0 is a vtable: the object is an instance of a class with
  virtual functions (often a small callback passed to a search). Declare
  the class; never a struct with a table pointer or function pointers.
  With the vtable pointer at 0 and data after it, the class derives from
  an interface with no data that declares the virtual functions.
- Never add a function to a shared class that the original doesn't have
  (an overload of TRandom::GetFloat, a TRef::Set...) to get a register or
  an instruction order: report the difference instead.
- Calling another unit's constructor or destructor: declare them as what
  they are. A constructor may keep the original's label
  (`TUnk7F1E52B8() __asm__("fn_7F1E52B8");`). A destructor may not (ProDG
  then drops the call): declare `~TUnk7F1E52B8();` without a label and
  rename the original's function to the compiled name with
  `python3 tools/rename.py fn_7F1E52F8 _._12TUnk7F1E52B8` (the length
  prefix is the class name's length). Never call a constructor or a
  destructor as an ordinary member function with a flag argument, and
  never write a destructor as one.
- A class whose virtual functions are all inline or pure gets its vtable and
  inline destructor written in your unit only if something there uses
  them. A `TSTRIPPED` function that calls the destructor directly
  (`p->TUnkX::~TUnkX();`) does that without adding data
  (src/game/AGUIEffectManager.cpp).
- A template's static data member with a constructor (a TGlobalEmitter
  listener list), built behind an `if (++__sn... == 1)` counter in the
  static initialiser: see toshi/TGlobalEmitter.cpp and
  game/AGUIGameHudChange.cpp (compiled with `cflags_game_norepo`).
- A counted pointer is TRef<T> (include/toshi/TRef.h); a singleton is
  TSingleton<T>; a vector add is TVector4::Add. Look in include/ before
  writing a helper class. A model the original counts (the count at 0, a
  delete through the vtable at 0xB8) is a `TRef<AModelInstance>` member:
  `m_pX = p;`, `m_pX = TNULL;`, never counting by hand (docs/prodg_notes.md,
  "Counted models").
- A placeholder for another unit's object (a class you only need a few
  members or functions of) goes in its own header, named after its
  constructor or its pointer: include/game/TUnk<ADDRESS>.h (see
  include/game/TUnk80195C20.h, TUnk8019599C.h). First look in include/ for
  one that exists (`grep -rn "8019599C" include/`) and extend it; never
  define the same object again in your own header.
- A call through an object's vtable is a virtual function call: declare
  the class with virtual functions in the right slots. Never a struct of
  function pointers, an `m_iAdjust` this-delta or a hand-stored vtable
  pointer.
- Avoid `goto`: write natural C++ control flow (`switch` with `break` and a
  shared `return`, `if`/`else`, early `return`) — the automatic reviewer
  flags `goto` in `.cpp` files.
- Before ending your turn, run the self-check:
  `python3 /root/projects/nu-swarm/self_check.py {UNIT}`
  and fix every finding it prints so your job lands without needing extra
  revision rounds.

## Rules (breaking one makes your whole result unusable)

1. Files you may create or change: `src/{UNIT}` (moved by link_unit.py),
   new headers under include/, `link.json` and `notes.md` in the
   worktree root. In existing headers you may add declarations, inline
   functions and members. You may change an existing declaration only
   when the original's code proves it wrong (say a virtual function that
   takes an argument the header doesn't have): then fix the declaration
   itself and list the change in your report. Never change config/,
   configure.py, tools/, docs/ or another src/ file by hand.
2. Never run git commit, push, checkout, reset, stash, clean or rebase.
3. No inline assembly. The only `__asm__` allowed is a name label on a
   declaration: `__asm__("fn_7F...")` or `__asm__("lbl_80...")`.
4. No tricks that only exist to force a match: no `volatile`, no
   `extern "C"` declarations of game functions (declare them as the
   member functions they are, on the right class, with an `__asm__`
   label), no free function standing in for a member function, no
   `#pragma`, no `__attribute__`, no argument the callee doesn't read
   (check its code before declaring its parameters). Don't define a class in your .cpp that
   is (or belongs in) a header: put what you need in its header, and
   create a placeholder header for it if it has none
   (include/game/AParticleEmitterType.h is an example).
5. Names: virtual functions take their names from the parent's header.
   A name is allowed only if a Toshi decomp (the same class there) or a
   string in the code gives it; say which for each one. Everything else
   gets an address name: a function `Unk7F0351C4()` (its address) with
   `__asm__("fn_7F0351C4")`, a member by its offset (`m_pUnk34`,
   `m_fUnk1C`), a new virtual function by its slot (`Unk08`), a class
   `TUnk7F123456`. Descriptive guesses ("Factory", "Widget", "Owner",
   "SetTarget") are invented names and make the result unusable, even
   when they seem to fit.
6. Comments state only what you checked. Don't copy a sibling's comment
   unless you confirmed it holds here (the TTextureFactory.h include
   comment, for one, holds only if your unit's .rodata has those
   strings).
7. If a function won't match after a real effort, keep your closest
   version, set "matching": false, and in your report paste the fncmp
   summary and the first differing lines exactly as printed. Don't
   explain a difference you haven't tested.

## notes.md

Write the findings worth keeping (for docs/prodg_notes.md) in `notes.md`,
in the style of that file's per-unit entries: a bullet that starts with
`` `game/NAME.cpp` (was `{UNIT}`) is linked `` (or "has its real source
but stays NonMatching: ..."), what the class does, and anything
surprising about matching it. Keep it short.

## Final report

Your last message is your report, in plain text:
- Linked (both OKs) or NonMatching, and why.
- One line per function: address, C++ declaration, the fncmp result.
- Every change to a file outside your own, and why.
- Where each name you used came from.
- Problems you noticed in the tools or docs (report them, don't fix them).
