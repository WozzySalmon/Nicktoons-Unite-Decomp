# Unit notes: `game/LexerT.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9942-L9954 -->
- `game/LexerT.cpp` (was `game/Unk7F2B6120.cpp`) has its real source but stays
  NonMatching: 14 of the 38 functions in the unit VERIFY, 4 are UNVERIFIED
  (code identical, only local/link names), and 20 differ. It is the same lexer
  as main's `TFileLexerUTF8`: identical token layout (type/line/4-byte value),
  the same `GetNextToken` at 0x7F2B70E0 and `PeekNextToken` at 0x7F2B6FAC, and
  OpenBarnyard's note that Nicktoons registers this class's TClass as
  `"LexerT"`. The source uses and extends main's
  `include/toshi/TFileLexerUTF8.h`, which now holds the full single
  `TFileLexerUTF8` definition (no `#ifdef`/dual-definition macro). Inline
  members that the original linker stripped out of this unit are declared
  `TSTRIPPED` in the class and defined `inline` after it in the header, so
  other units that include the header (directly, or through
  `PPropertyReader.h`/`PPropertyWriter.h`) keep the same codegen.

<!-- archive: L9955-L9960 -->
- `TFileLexerUTF8::Token` keeps OpenBarnyard's `m_uValue` union (`iValue`,
  `uiValue`, `fValue`, `pString`); the string is reached as a `TPString8`
  through `GetStringRef()`, exactly as in OpenBarnyard. Construction,
  `assign` and the destructor use `TPString8::operator=` and
  `TPString8::~TPString8()`, so ProDG emits the reference counting itself;
  there is no hand-written `IncRefCount`/`DecRefCount`/`Delete` left.

<!-- archive: L9961-L9965 -->
- `Unk7F2B6FAC` is the original address of `PeekNextToken`; its declaration in
  the shared header keeps the static `Unk7F2B6FAC` name with
  `__asm__("PeekNextToken__14TFileLexerUTF8i")` for
  `TGUITextureSectionBlock.cpp`, while `PeekNextToken` is defined in this unit
  under its mangled name.

<!-- archive: L9966-L9972 -->
- The six TViewport SKU hooks at 0x7F2B6120-0x7F2B66BC (`fn_7F2B6120`,
  `fn_7F2B6148`, `fn_7F2B614C`, `fn_7F2B6150`, `fn_7F2B66B8`, `fn_7F2B66BC`)
  are not part of this unit: they are in the separate unit
  `toshi/TViewport_GC.cpp` (was `game/Unk7F2B6120.cpp`, 0x7F2B6120-0x7F2B66C0). Their
  `__asm__` labels are in `include/toshi/TViewport.h` and their symbols are
  `fn_` names. `TUnk7F2B3F60::Update` keeps its label on slot 4 of that
  object's vtable (`fn_7F2B3FCC`), which `BeginSKU` calls.

<!-- archive: L9973-L9979 -->
- `get_next_token`, `Define` and `IfDef` are written in full from
  OpenBarnyard's `TFileLexerUTF8.cpp` (comment handling, preprocessor
  directives, the sorted `TArray<TPString8>` insert and the number scanning).
  They still differ: 1085 vs 1489, 255 vs 293 and 45 vs 77 instructions. The
  gaps are in the inlined character-class tests and in the compiler's
  register allocation, not missing source blocks. The first differing lines
  are the prologues / branch order.

<!-- archive: L9980-L9986 -->
- This unit's `.rodata` is 0x800B1978-0x800B1CF0 (the lexer file's own
  `"bad_alloc"`, with its vtable at 0x800B1CC0 and class name `"LexerT"` at
  0x800B1CE8). The earlier source file's block, 0x800B1908-0x800B1978
  (`"bad_alloc"`, the TRenderName `"[ERROR] %s is to long..."` string and the
  conversion constants `lbl_800B1958/1960/1968/196C/1970` used by `BeginSKU`),
  belongs to `game/Unk7F2B6120.cpp`, which has no `.rodata` range yet, so no
  unit owns that block.

<!-- archive: L9987-L9990 -->
- Names: class, token, preprocessor stack and method names from OpenBarnyard's
  `TFileLexerUTF8` (the same class, registered as `"LexerT"`); TViewport slot
  names from `include/toshi/TViewport.h`; `TUnk7F2B3F60::Update` from its
  vtable; helpers with addresses only where no Toshi decomp names them.

<!-- archive: L11404-L11439 -->
- `toshi/PPropertyReader.cpp` (was `game/Unk7F287130.cpp`) has real source
  for `PPropertyReader`, OpenBarnyard's properties-file reader, but stays
  NonMatching: 18 of its 24 compared functions verify. The vtable is
  `_vt.15PPropertyReader`.
  - Not written yet: `AddDefinitionBlock` (0x750), `LoadProperty` (0xD14)
    and `GetValue` (0xB64) are empty bodies.
  - The destructor (written) calls `fn_7F28A854` (0xEC bytes, the
    `TArray<DefinitionBlock>` destructor, emitted after the static
    initialiser) out of line, while the `TArray<TINT>` destructor is inlined
    (`TFree` at 0x3C). Ours inlines both; an empty user destructor on
    `DefinitionBlock` or a `TArray` destructor without the `if` change nothing.
  - `Load` differs only in a loop over the loaded properties with an empty
    body before the "Unexpected data" warning: the original keeps both
    iterators on the stack (0x28, 0x2C) and compares without a bool.
  - `ResolveIncludePath` has 9 differences (the `this`/separator registers
    are swapped). `TMath::Max` (references, both slashes stored on the stack)
    and `+=` are the original's.
  - The lexer token's destructor calls `IsStringType` (the bool is kept in a
    register), and the emitter is a `TEmitter<PPropertyReader,
    PPropertyReaderParseError>` whose `Throw` takes a reference: with these,
    `Error`/`Warning`/`OnLexerParseError` verify. `Token::GetType()` keeps
    the original's two compares in `LoadPropertyName`.
  - The lexer's flags are a `TBitField<32>` (`FLAG_LOWERCASE` is bit 3):
    `Load` sets it with the indexed `lwzx`/`stwx`. `game/LexerT.cpp` now uses
    the same field (its constructors' zeroing loop and `SetInputStream`).
  - The reader passes its line number to
    `PProperties::AddCommentedProperty` in r7, so the function takes a
    fourth `TINT` that it never reads (symbols.txt already had the name
    with `i`).
  - `PPropertyName::GetString` (`fn_7F286DA8`) returns the pooled
    "name[subname]" string by value; the name/value case of `GetValue`
    builds a `PPropertyName` on the stack and passes its address to
    `PPropertyValue(PPropertyName *)` (`fn_7F28AC80`).
  - AAnimationBreakpoint's local reader now uses `Load` and the real
    destructor at the end of its scope (the original calls the
    PProperties destructor first, then the reader's).

## TFileLexerUTF8 (game/LexerT.cpp): constructors, destructor, Expect, Peek

<!-- archive: L15384-L15390 -->
- Both constructors match with every scalar member in the initialiser list
  (OpenBarnyard writes them in the body): the original sets them all before
  m_aDefines is built. PreprocessorStack has an inline constructor setting
  m_iTop (its store comes before m_oFlags' zeroing loop, a separate block).
  The default constructor sets the token lookahead size and mask to 1, as in
  OpenBarnyard; the other sets m_pLookaheadTokens to null first and sets the
  flag before computing the size.

<!-- archive: L15391-L15393 -->
- The round-up helper is `(TFLOAT)((a_iSize << 1) - 1)` (shift, no TINT16
  cast); SetCharacterLookaheadSize computes the size before clearing back and
  front.

<!-- archive: L15394-L15396 -->
- The destructor body is only the two delete[]s; the emitter's and TArray's
  own destructors (delete[] of the pooled strings) do the rest. Dropping the
  explicit FreeData there moves Define by 2 instructions (52.6% to 50.6%).

<!-- archive: L15397-L15397 -->
- SetInputStream uses TBitField::SetBit (direct store on the set path).

<!-- archive: L15398-L15400 -->
- Expect uses `GetType()` (with `m_eType` the token's address register
  differs); the two-argument Expect is `a_rToken = GetNextToken();` (the
  temporary dies before the type is compared).

<!-- archive: L15401-L15402 -->
- PeekNextToken: `if (a >= buffered) while (buffered <= a) {...}` (two entry
  tests in the original).

<!-- archive: L15403-L15406 -->
- Token::assign: `if (str(this) && !str(other)) release; else if (!str(this)
  && str(other)) new (&GetString()) TPString8();` (the placement new's null
  test is the `cmpwi r31,-8`), and TOKEN_INTEGER / TOKEN_UINTEGER as separate
  cases (GCC merges their code, but the switch tree keeps both nodes).

<!-- archive: L15407-L15409 -->
- IfDef walks m_aDefines with Begin()/End() iterators in the original (index
  -1 ends it); our iterator form scores the same as the index loop (44.5%):
  the original's Begin() stores the default (0, 0) inside each branch.

<!-- archive: L15410-L15417 -->
- Define (not done): the original isn't OpenBarnyard's. It searches with an
  inlined sorted find (binary search; on a match it scans forward while the
  next element compares equal, sets a found flag through a pointer, and
  returns a TArray Iterator) and inserts with an inlined counted insert
  (count 1 in a local; grows to alloc + max(count, grow) through references,
  zero-fills the new TPString8 buffer, copies [0, pos) then [pos, size) up by
  count). Neither helper exists in include/toshi/TArray.h yet.

## AWalker `Unk7F0F370C` (state change) verified

<!-- archive: L19511-L19514 -->
- LexerT `IfDef` and AGUITextureFactory `Unk7F037080`, `Unk7F037188` and
  `FindTextureID` verify with the TArray loop form `Iterator end = a.End();
  for (; it.Index() != end.Index(); ++it)` (see `docs/toshi_engine.md`).
  Both units stay NonMatching for their other functions.


- `skipWhiteSpace` (98.0%, 730 vs 731): the whitespace test is the
  `LEXER_ISSPACE` macro over `iChar = peek()`. Left: the original keeps a
  zero in r21 (the TBitField index of `Set(FLAG_EOF)` and the
  `Push(TFALSE)` temporary) and saves r18 (frame 0x88 vs 0x80). `tools/loopdump.sh` calls our first
  two inner loops "phony" (GCSE loads sit between their LOOP_BEG and entry
  jump); the 0xFEFF constant is still hoisted, by the outer loop. get_next_token
  (24%) and Define (52%) likely use the same macro style for their
  character tests (IsAlpha/IsDigit are inline functions here).
