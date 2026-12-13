# Unit notes: `toshi/PPropertyReader.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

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

## PPropertyReader: AddDefinitionBlock (near-miss, 3 of 468) and the definition array

<!-- archive: L17728-L17736 -->
m_aDefinitionBlocks is a `TSortedArray<DefinitionBlock, DefinitionBlockSort>`
(see docs/toshi_engine.md); with it the destructor and fn_7F28A854 (the
array's out-of-line destructor, renamed) verify. AddDefinitionBlock takes a
reference to the array, declares `bNotUnique = TFALSE` before building the
record (DefinitionBlock now has a default and a (name, block) constructor),
then calls `Insert(FindInsertionPoint(...))`. Left: in the final store of the
record's TRef the original keeps `&item + 4` as `4(r31)` (no `lwzu`).

## toshi/PPropertyReader: GetValue (near-miss, 2 instructions)

<!-- archive: L17739-L17742 -->
- Written from OpenBarnyard's `$NicktoonsPS2`-annotated GetValue. The original
  has a single `return TTRUE` at the bottom (one shared token-destructor block):
  the four value kinds are an `if`/`else if` chain, and only the failures return
  early. Returning `TTRUE` inside each branch duplicates the destructor.

<!-- archive: L17743-L17745 -->
- The list loop `break`s on both close braces and assigns `a_rValue = pArray`
  once after it. `TArray::PushBack()` (new, made-up name) grows by one and
  returns the new element; there is no `PPropertyValue()` temporary.

<!-- archive: L17746-L17748 -->
- The locale warning formats into a temporary `TString8()` (destroyed before
  `a_rValue = 0`). Nicktoons calls `T2Locale::ms_pSingleton->GetString` with no
  index check, and tests `m_bAssertOnError != TTRUE`.

<!-- archive: L17749-L17753 -->
- Left: the "Expected identifier after '$'" Error takes `&oToken` with a fresh
  `addi r4,r1,8`; the original reuses the register `oToken = GetNextToken()`
  left it in (r19). Tried `if/else if/else`, a `switch`, an explicit `TString8`
  and `assign()`: no change or worse.

## toshi/PPropertyReader: LoadProperty (VERIFIED)

<!-- archive: L17756-L17761 -->
- Written from OpenBarnyard's `$NicktoonsPS2`-annotated LoadProperty.
  Nicktoons differences: an invalid `#include` reports the error and does
  **not** return; it falls out of the include block, and the include token
  then ends the block as a token that can't start a property (returns
  `TTRUE`). A failed LoadInclude returns `TFALSE`; a good one reads the token
  and `continue`s (the success path comes first).

<!-- archive: L17762-L17765 -->
- The EOF error formats into a temporary `TString8()` (destroyed before the
  block line is popped) and reads the line with `m_aBlockLines.Back()`: an
  iterator built on the array (index 0, the token type register is reused for
  the 0) and then given index `Size() - 1`, at stack 0x38.

<!-- archive: L17766-L17772 -->
- It only verifies once `TArray::Iterator` has a member-by-member copy
  constructor: without one the iterator is a register pair whose stack slot
  is made at the end of the frame, and every later temporary moves (the
  comment loop's GetNextToken temporary must be at 0x50, the PeekNextToken
  one at 0x40). Checked over every unit: no VERIFIED function changed; 35
  near-misses moved (16 fewer differing instructions, 13 more; summed
  differ 14216 -> 14122).

<!-- archive: L17773-L17776 -->
- The switch on the operator token is in OPENBRACE, DOT, SEMI, EQUAL order;
  the line passed to AddCommentedProperty is read once (`iLine`) after the
  comment loop.

## toshi/PPropertyReader: GetValue matches (+2916)

<!-- archive: L21657-L21663 -->
- `GetValue` matches once every token type test calls the inline
  `Token::GetType()` (OpenBarnyard's form) rather than reading `m_eType`; the
  inline call keeps `&oToken` in r19, which the `$` branch's `Error` call
  reuses. `Load` (53 off, block order of the `Warning` path vs the EOF return)
  is the only differing function left; GetType() and if/else/early-return/for
  forms don't move it.

