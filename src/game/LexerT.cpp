// Unit 0x7F2B66C0-0x7F2B9E7C: the Toshi text-file lexer, OpenBarnyard's
// TFileLexerUTF8, registered as "LexerT" in this game (see the TClass name
// below). Its class, Token and the lookahead helpers are in main's
// include/toshi/TFileLexerUTF8.h. The TViewport SKU hooks at the start of the
// unit belong to toshi/TViewport.cpp and are not defined here.

#include <new>
#include "toshi/TFileLexerUTF8.h"
#include "toshi/TFile.h"
#include "toshi/TStringManager.h"

// External helpers that have no declaration in a Toshi decompilation.
extern void Unk7F2B2504() __asm__("GetX__9TViewport");

TClass *TFileLexerUTF8::GetClass() const { return &ms_oClass; }
TObject *TFileLexerUTF8::CreateTObject() { return new TFileLexerUTF8(); }
TObject *TFileLexerUTF8::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) TFileLexerUTF8(); }
void TFileLexerUTF8::InitialiseClass() {}
void TFileLexerUTF8::DeinitialiseClass() {}
TClass TFileLexerUTF8::ms_oClass("LexerT", &TObject::ms_oClass, TFileLexerUTF8::CreateTObject,
    TFileLexerUTF8::CreateTObjectInPlace, TFileLexerUTF8::InitialiseClass,
    TFileLexerUTF8::DeinitialiseClass, 0x10000, sizeof(TFileLexerUTF8), 4);

// The GameCube compiler rounds a lookahead size up to a power of two with
// the exponent of the float made from the signed 16-bit value 2 * size - 1.
static inline TUINT32 LexerFloatBits(TFLOAT a_fValue)
{
    return *(TUINT32 *)&a_fValue;
}

static inline TINT LexerRoundUpToPowerOfTwo(TINT a_iSize)
{
    TFLOAT fValue = (TFLOAT)((a_iSize << 1) - 1);
    return 1 << (((TINT)LexerFloatBits(fValue) >> 23) - 0x7F);
}


void TFileLexerUTF8::DefinePlatformSymbols()
{
    Define("TOSHI_SKU_GC");
    Define("TOSHI_REGION_US");
    Define("USER_USER_NAME");
}

TFileLexerUTF8::TFileLexerUTF8()
    : m_pFile(TNULL), m_bOutputComments(TFALSE), m_iStringMode(0), m_iCharLookaheadSize(0),
      m_iCharLookaheadMask(0), m_piCharLookahead(TNULL), m_iCharLookaheadBack(0), m_iCharLookaheadFront(0),
      m_iLine(0), m_iTokenLookaheadSize(1), m_iTokenLookaheadMask(1), m_pLookaheadTokens(new Token[1]),
      m_iTokenLookaheadBuffered(0), m_iTokenLookaheadFront(0), m_iTokenLookaheadBack(0),
      m_aDefines(10, 0), m_oEmitter(this)
{
    m_oFlags.Set(FLAG_ALLOWPREPROCESSOR, TTRUE);
    DefinePlatformSymbols();
}

TFileLexerUTF8::TFileLexerUTF8(TFile *a_pInputStream, TINT a_iTokenLookaheadSize)
    : m_pFile(a_pInputStream), m_bOutputComments(TFALSE), m_iStringMode(0), m_iCharLookaheadSize(0),
      m_iCharLookaheadMask(0), m_piCharLookahead(TNULL), m_iCharLookaheadBack(0), m_iCharLookaheadFront(0),
      m_iLine(0), m_iTokenLookaheadSize(0), m_iTokenLookaheadMask(0), m_pLookaheadTokens(TNULL),
      m_iTokenLookaheadBuffered(0), m_iTokenLookaheadFront(0), m_iTokenLookaheadBack(0),
      m_aDefines(10, 0), m_oEmitter(this)
{
    m_oFlags.Set(FLAG_ALLOWPREPROCESSOR, TTRUE);
    m_iTokenLookaheadSize = LexerRoundUpToPowerOfTwo(a_iTokenLookaheadSize);
    m_iTokenLookaheadMask = m_iTokenLookaheadSize - 1;
    m_pLookaheadTokens = new Token[m_iTokenLookaheadSize];

    SetInputStream(m_pFile);
    DefinePlatformSymbols();
}

TFileLexerUTF8::~TFileLexerUTF8()
{
    if (m_piCharLookahead)
        delete[] m_piCharLookahead;
    if (m_pLookaheadTokens)
        delete[] m_pLookaheadTokens;
    // The emitter's and the defines' own destructors do the rest.
}

// The value is built in place and then assigned: the original tests the
// placement address for null, stores 0 and compares it with the new string.
inline TFileLexerUTF8::Token::Token(TokenType a_eType, TINT a_iLine, const TPString8 &a_rcString)
    : m_eType(a_eType), m_iLine(a_iLine)
{
    new (&m_uValue.pString) TPString8();
    *(TPString8 *)&m_uValue.pString = a_rcString;
}

static inline TBOOL IsAlpha(TINT a_iChar)
{
    TINT8 iChar = (TINT8)a_iChar;
    return iChar >= 0 && ((iChar >= 'a' && iChar <= 'z') || (iChar >= 'A' && iChar <= 'Z'));
}

static inline TBOOL IsAlNum(TINT a_iChar)
{
    TINT8 iChar = (TINT8)a_iChar;
    return iChar >= 0 && ((iChar >= 'a' && iChar <= 'z') || (iChar >= 'A' && iChar <= 'Z') ||
                          (iChar >= '0' && iChar <= '9'));
}

static inline TBOOL IsDigit(TINT a_iChar)
{
    TINT8 iChar = (TINT8)a_iChar;
    return iChar >= 0 && iChar >= '0' && iChar <= '9';
}

static inline TBOOL IsXDigit(TINT a_iChar)
{
    TINT8 iChar = (TINT8)a_iChar;
    return iChar >= 0 && ((iChar >= '0' && iChar <= '9') || (iChar >= 'a' && iChar <= 'f') ||
                          (iChar >= 'A' && iChar <= 'F'));
}

// The whitespace test of skipWhiteSpace: a macro, so each use of its
// argument is evaluated again. The original passes `iChar = peek()`: the
// character is read once for the 9-13/space tests (the two range tests stay
// two compares, being on separate reads) and read again after the join for
// the sign test.
#define LEXER_ISSPACE(c) (((((c) & 0xFF) >= 9 && ((c) & 0xFF) <= 13) || ((c) & 0xFF) == ' ') && !((TCHAR)(c) & ~0xFF))
#define LEXER_ISALPHA(c) \
    (((((c) & 0xFF) >= 'a' && ((c) & 0xFF) <= 'z') || (((c) & 0xFF) >= 'A' && ((c) & 0xFF) <= 'Z')) && !((TCHAR)(c) & ~0xFF))
#define LEXER_ISDIGIT(c) (((c) & 0xFF) >= '0' && ((c) & 0xFF) <= '9' && !((TCHAR)(c) & ~0xFF))
#define LEXER_ISXDIGIT(c) \
    (((((c) & 0xFF) >= '0' && ((c) & 0xFF) <= '9') || (((c) & 0xFF) >= 'A' && ((c) & 0xFF) <= 'F') || \
      (((c) & 0xFF) >= 'a' && ((c) & 0xFF) <= 'f')) && !((TCHAR)(c) & ~0xFF))

static inline TCHAR ToLower(TINT a_iChar)
{
    return (IsAlpha(a_iChar) && a_iChar >= 'A' && a_iChar <= 'Z') ? TCHAR(a_iChar + 32) : TCHAR(a_iChar);
}

void TFileLexerUTF8::SetCharacterLookaheadSize(TINT a_iLookaheadSize)
{
    m_iCharLookaheadSize = LexerRoundUpToPowerOfTwo(a_iLookaheadSize);
    m_iCharLookaheadBack = 0;
    m_iCharLookaheadFront = 0;
    m_iCharLookaheadMask = m_iCharLookaheadSize - 1;
    m_piCharLookahead = new TINT[m_iCharLookaheadSize];

    for (TINT i = 0; i < m_iCharLookaheadSize; i++)
        m_piCharLookahead[i] = m_pFile->GetCChar();
}

void TFileLexerUTF8::SetInputStream(TFile *a_pInputStream)
{
    m_iLine = 1;
    m_pFile = a_pInputStream;

    m_oPreprocessorStack.Clear();
    *m_oPreprocessorStack.Top() = TTRUE;

    m_oFlags.SetBit(FLAG_ALLOWPREPROCESSOR, ComputePreprocessorAllow());

    SetCharacterLookaheadSize(3);
}

TBOOL TFileLexerUTF8::ComputePreprocessorAllow()
{
    for (TINT i = 0; i < m_oPreprocessorStack.Size(); i++) {
        if (*m_oPreprocessorStack.At(i) == 0)
            return TFALSE;
    }
    return TTRUE;
}

TBOOL TFileLexerUTF8::Expect(TokenType a_eType)
{
    Token oToken = GetNextToken();
    if (oToken.GetType() != a_eType)
        return TFALSE;
    return TTRUE;
}

TBOOL TFileLexerUTF8::Expect(TokenType a_eType, Token &a_rToken)
{
    a_rToken = GetNextToken();
    return a_rToken.GetType() == a_eType;
}

TFileLexerUTF8::Token TFileLexerUTF8::PeekNextToken(TINT a_iDistance)
{
    // Toshi 1.0's loop is an unguarded do/while; this one is guarded.
    if (a_iDistance >= m_iTokenLookaheadBuffered) {
        while (m_iTokenLookaheadBuffered <= a_iDistance) {
            TINT iBack = m_iTokenLookaheadBack;
            m_pLookaheadTokens[iBack] = get_next_token();
            m_iTokenLookaheadBack = (m_iTokenLookaheadBack + 1) & m_iTokenLookaheadMask;
            m_iTokenLookaheadBuffered++;
        }
    }

    m_oToken = m_pLookaheadTokens[(m_iTokenLookaheadFront + a_iDistance) & m_iTokenLookaheadMask];
    return Token(m_oToken);
}

TFileLexerUTF8::Token TFileLexerUTF8::GetNextToken()
{
    if (m_iTokenLookaheadBuffered > 0) {
        m_oToken = m_pLookaheadTokens[m_iTokenLookaheadFront];
        m_iTokenLookaheadFront = (m_iTokenLookaheadFront + 1) & m_iTokenLookaheadMask;
        m_iTokenLookaheadBuffered--;
    } else {
        m_oToken = get_next_token();
    }
    return Token(m_oToken);
}


// Word buffer shared by get_next_token and skipWhiteSpace. The original has
// 0x804 bytes here (from the start of the label to the next one in .bss).
static TCHAR s_acTFileLexerUTF8WordBuffer[0x804];

extern TINT Unk800080D0(const TCHAR *, const TCHAR *, ...) __asm__("fn_800080D0");
extern TCHAR CharToLower(TINT) __asm__("CharToLower__14TStringManageri");

TFileLexerUTF8::Token TFileLexerUTF8::get_next_token()
{
    if (m_oFlags.IsSet(FLAG_EOF))
        return Token(TFileLexer::TOKEN_EOF, m_iLine);

    TBOOL bInclude = TFALSE;
    skipWhiteSpace(&bInclude);

    TINT iChar = peek();

    if (iChar == -1)
        return Token(TFileLexer::TOKEN_EOF, m_iLine);

    if (bInclude && iChar != '"') {
        ThrowError("Have #include without quoted file name");
        return Token(TFileLexer::TOKEN_EOF, 0);
    }

    if (m_oFlags.IsSet(FLAG_COMMENTS)) {
        TINT iLength = 0;

        if (peek(0) == '/') {
            if (peek(1) == '/') {
                advance(2);
                iChar = peek();
                while (iChar != '\n' && iChar != '\r') {
                    s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                    advance();
                    iChar = peek();
                }
                s_acTFileLexerUTF8WordBuffer[iLength] = '\0';
                return Token(TFileLexer::TOKEN_COMMENT, m_iLine, TPString8::Create(TUnk80196050::GetTPString8Pool(), s_acTFileLexerUTF8WordBuffer));
            }

            if (peek(1) == '*') {
                TINT iDepth = 1;
                advance(2);
                while (TTRUE) {
                    if (iChar == -1) {
                        ThrowError("Unterminated block comment /* ... */");
                        return Token(TFileLexer::TOKEN_EOF, 0);
                    }
                    iChar = peek(0);
                    if (iChar == '*' && peek(1) == '/') {
                        iDepth--;
                        advance(2);
                    } else if (iChar == '/' && peek(1) == '*') {
                        iDepth++;
                        s_acTFileLexerUTF8WordBuffer[iLength++] = '/';
                        s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(peek(1));
                        advance(2);
                    } else {
                        if (iChar == '\n')
                            m_iLine++;
                        s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                        advance();
                    }
                    if (iDepth == 0) {
                        s_acTFileLexerUTF8WordBuffer[iLength] = '\0';
                        return Token(TFileLexer::TOKEN_COMMENT, m_iLine, TPString8::Create(TUnk80196050::GetTPString8Pool(), s_acTFileLexerUTF8WordBuffer));
                    }
                }
            }
        }
    }

    if (LEXER_ISALPHA((TCHAR)iChar) || iChar == '_') {
        TBOOL bLowerCase = m_oFlags.IsSet(FLAG_LOWERCASE);
        TINT iLength = 1;

        if (bLowerCase)
            s_acTFileLexerUTF8WordBuffer[0] = CharToLower((TCHAR)iChar);
        else
            s_acTFileLexerUTF8WordBuffer[0] = TCHAR(iChar);
        advance();

        while (LEXER_ISALPHA(iChar = peek()) || LEXER_ISDIGIT(iChar = peek()) || iChar == '_' ||
               (iChar == '\\' && m_iStringMode == 1)) {
            s_acTFileLexerUTF8WordBuffer[iLength++] = bLowerCase ? CharToLower((TCHAR)iChar) : TCHAR(iChar);
            advance();
        }

        s_acTFileLexerUTF8WordBuffer[iLength] = '\0';
        return Token(TFileLexer::TOKEN_IDENT, m_iLine, TPString8::Create(TUnk80196050::GetTPString8Pool(), s_acTFileLexerUTF8WordBuffer));
    }

    if (LEXER_ISDIGIT((TCHAR)iChar) || iChar == '-' || (iChar == '.' && LEXER_ISDIGIT(peek(1)))) {
        TBOOL bHasDigits = iChar != '-' && iChar != '.';
        TINT iLength = 0;
        TBOOL bFloat = TFALSE;
        TBOOL bHex = TFALSE;
        TBOOL bUnsigned = TFALSE;

        if (iChar == '.') {
            s_acTFileLexerUTF8WordBuffer[0] = '0';
            bFloat = TTRUE;
            iLength = 1;
        }

        s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
        advance();

        if (peek() == 'x' || peek() == 'X') {
            bHex = TTRUE;
            iLength = 0;
            if (LEXER_ISXDIGIT(peek(1))) {
                advance();
                bHasDigits = TTRUE;
                while (LEXER_ISXDIGIT(iChar = peek())) {
                    s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                    advance();
                }
                if (iChar == 'u') {
                    bUnsigned = TTRUE;
                    advance();
                }
            }
        } else {
            // One loop: a suffix ends it with a break, so loop.c moves the
            // f/u blocks and the exponent error (jumps out of the loop) next
            // to their targets, as in the original.
            while (TTRUE) {
                while (LEXER_ISDIGIT(iChar = peek())) {
                    s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                    bHasDigits = TTRUE;
                    advance();
                }
                if (iChar == '.') {
                    if (!bFloat) {
                        s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                        bFloat = TTRUE;
                        advance();
                    } else {
                        ThrowError("Floating point number has multiple decimal places");
                        return Token(TFileLexer::TOKEN_EOF, 0);
                    }
                } else if (iChar == 'f' && bHasDigits) {
                    bFloat = TTRUE;
                    advance();
                    break;
                } else if (iChar == 'u' && bHasDigits) {
                    bUnsigned = TTRUE;
                    advance();
                    break;
                } else if ((iChar == 'e' || iChar == 'E') && bHasDigits) {
                    s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                    advance();
                    iChar = peek();
                    if (iChar != '+' && iChar != '-') {
                        ThrowError("Exponential number not of form e+ or e-");
                        return Token(TFileLexer::TOKEN_EOF, 0);
                    }
                    do {
                        s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                        advance();
                    } while (LEXER_ISDIGIT(iChar = peek()));
                    if (iChar == 'f')
                        advance();
                    bFloat = TTRUE;
                    break;
                } else if (iChar == '#') {
                    s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                    advance();
                    while (LEXER_ISALPHA(iChar = peek())) {
                        s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                        advance();
                    }
                    bFloat = TTRUE;
                    break;
                } else {
                    break;
                }
            }
        }

        s_acTFileLexerUTF8WordBuffer[iLength] = '\0';

        if (!bHasDigits)
            return Token(TFileLexer::TOKEN_HYPHEN, m_iLine);

        if (bUnsigned == TTRUE) {
            if (bHex == TTRUE) {
                TUINT32 uiValue;
                Unk800080D0(s_acTFileLexerUTF8WordBuffer, "%x", &uiValue);
                return Token(m_iLine, uiValue);
            } else {
                TUINT32 uiValue;
                Unk800080D0(s_acTFileLexerUTF8WordBuffer, "%u", &uiValue);
                return Token(m_iLine, uiValue);
            }
        }
        if (bHex == TTRUE) {
            TINT iValue;
            Unk800080D0(s_acTFileLexerUTF8WordBuffer, "%x", &iValue);
            return Token(m_iLine, iValue);
        }
        if (bFloat == TTRUE) {
            TFLOAT fValue;
            Unk800080D0(s_acTFileLexerUTF8WordBuffer, "%f", &fValue);
            return Token(m_iLine, fValue);
        }

        TINT iValue = 0;
        TINT i = s_acTFileLexerUTF8WordBuffer[0] == '-';
        while (s_acTFileLexerUTF8WordBuffer[i] != '\0') {
            iValue = iValue * 10 + s_acTFileLexerUTF8WordBuffer[i] - '0';
            i++;
        }
        if (s_acTFileLexerUTF8WordBuffer[0] == '-')
            iValue = -iValue;
        return Token(m_iLine, iValue);
    }

    if (iChar == '"') {
        TINT iLength = 0;
        advance();
        iChar = peek();

        if (iChar != '"') {
            TINT iPrevChar;
            do {
                if (iChar == '\\' && m_iStringMode == 0) {
                    advance();
                    iChar = peek();
                    if (iChar == '\n')
                        m_iLine++;
                    else if (iChar == 'n')
                        iChar = '\n';
                    s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                    advance();
                    iPrevChar = 0;
                } else {
                    if (iChar == '\n')
                        m_iLine++;
                    s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                    advance();
                    iPrevChar = TCHAR(iChar);
                }
                iChar = peek();
            } while (iChar != '"' || (iPrevChar == '\\' && m_iStringMode == 0));
        }

        advance();
        s_acTFileLexerUTF8WordBuffer[iLength] = '\0';
        TokenType eType = bInclude ? TFileLexer::TOKEN_INCLUDE : TFileLexer::TOKEN_STRING;
        return Token(eType, m_iLine, TPString8::Create(TUnk80196050::GetTPString8Pool(), s_acTFileLexerUTF8WordBuffer));
    }

    switch (iChar) {
        case ';': advance(); return Token(TFileLexer::TOKEN_SEMI, m_iLine);
        case ':': advance(); return Token(TFileLexer::TOKEN_COLON, m_iLine);
        case ',': advance(); return Token(TFileLexer::TOKEN_COMMA, m_iLine);
        case '.': advance(); return Token(TFileLexer::TOKEN_DOT, m_iLine);
        case '*': advance(); return Token(TFileLexer::TOKEN_ASTERISK, m_iLine);
        case '$': advance(); return Token(TFileLexer::TOKEN_DOLLAR, m_iLine);
        case '[': advance(); return Token(TFileLexer::TOKEN_OPENSQR, m_iLine);
        case ']': advance(); return Token(TFileLexer::TOKEN_CLOSESQR, m_iLine);
        case '{': advance(); return Token(TFileLexer::TOKEN_OPENBRACE, m_iLine);
        case '}': advance(); return Token(TFileLexer::TOKEN_CLOSEBRACE, m_iLine);
        case '(': advance(); return Token(TFileLexer::TOKEN_OPENPAREN, m_iLine);
        case ')': advance(); return Token(TFileLexer::TOKEN_CLOSEPAREN, m_iLine);
        case '<': advance(); return Token(TFileLexer::TOKEN_LESSTHAN, m_iLine);
        case '>': advance(); return Token(TFileLexer::TOKEN_GREATERTHAN, m_iLine);
        case '=': advance(); return Token(TFileLexer::TOKEN_EQUAL, m_iLine);
        case '!': advance(); return Token(TFileLexer::TOKEN_EXCLAMATION, m_iLine);
        case '-': advance(); return Token(TFileLexer::TOKEN_HYPHEN, m_iLine);
        case '#':
            ThrowError("Found '#' in wrong place.  '#ifdef' statements must be at the start of a new line.");
            return Token(TFileLexer::TOKEN_EOF, 0);
        default: {
            TCHAR szError[128];
            TStringManager::String8Format(szError, sizeof(szError), "Invalid character 0x%04x '%c'", iChar, iChar);
            ThrowError(szError);
            return Token(TFileLexer::TOKEN_EOF, 0);
        }
    }
}


void TFileLexerUTF8::skipWhiteSpace(TBOOL *a_pbInclude)
{
    *a_pbInclude = TFALSE;

    while (TTRUE) {
        TBOOL bNewLine = TFALSE;
        TINT iChar;

        while (LEXER_ISSPACE(iChar = peek()) || iChar == 0xFEFF) {
            advance();
            if (iChar == '\n') {
                bNewLine = TTRUE;
                m_iLine++;
            } else {
                bNewLine = TFALSE;
            }
        }

        if (!m_oFlags.IsSet(FLAG_ALLOWPREPROCESSOR)) {
            // Inside a disabled block: everything up to the next '#' at the
            // start of a line.
            iChar = peek();
            while (iChar != '#' || !bNewLine) {
                advance();
                if (iChar == '\n') {
                    bNewLine = TTRUE;
                    m_iLine++;
                } else {
                    bNewLine = TFALSE;
                }
                iChar = peek();
            }
        }

        if (bNewLine && peek() == '#') {
            advance();
            TINT iLength = 0;
            while (!LEXER_ISSPACE(iChar = peek()) && iChar != -1) {
                s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                advance();
            }
            s_acTFileLexerUTF8WordBuffer[iLength] = '\0';

            enum DIRECTIVE {
                DIRECTIVE_IFDEF,
                DIRECTIVE_IFNDEF,
                DIRECTIVE_ELSE,
                DIRECTIVE_ENDIF,
                DIRECTIVE_STOP,
                DIRECTIVE_INCLUDE,
            };
            DIRECTIVE eDirective;

            if (TStringManager::String8Compare(s_acTFileLexerUTF8WordBuffer, "ifdef", -1) == 0)
                eDirective = DIRECTIVE_IFDEF;
            else if (TStringManager::String8Compare(s_acTFileLexerUTF8WordBuffer, "ifndef", -1) == 0)
                eDirective = DIRECTIVE_IFNDEF;
            else if (TStringManager::String8Compare(s_acTFileLexerUTF8WordBuffer, "else", -1) == 0)
                eDirective = DIRECTIVE_ELSE;
            else if (TStringManager::String8Compare(s_acTFileLexerUTF8WordBuffer, "endif", -1) == 0)
                eDirective = DIRECTIVE_ENDIF;
            else if (TStringManager::String8Compare(s_acTFileLexerUTF8WordBuffer, "stop", -1) == 0)
                eDirective = DIRECTIVE_STOP;
            else if (TStringManager::String8Compare(s_acTFileLexerUTF8WordBuffer, "include", -1) == 0)
                eDirective = DIRECTIVE_INCLUDE;
            else {
                TString8 strError;
                ThrowError(strError.Format("Unknown preprocessor command '#%s'", s_acTFileLexerUTF8WordBuffer));
                continue;
            }

            switch (eDirective) {
                case DIRECTIVE_IFDEF:
                case DIRECTIVE_IFNDEF: {
                    while ((iChar = peek()) == ' ')
                        advance();
                    iLength = 0;
                    while (!LEXER_ISSPACE(iChar = peek()) && iChar != -1) {
                        s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                        advance();
                    }
                    s_acTFileLexerUTF8WordBuffer[iLength] = '\0';

                    if (iChar == -1) {
                        ThrowError("Unexpected EOF while processing preprocessor directive");
                        continue;
                    }

                    if (IfDef(s_acTFileLexerUTF8WordBuffer)) {
                        if (eDirective == DIRECTIVE_IFDEF)
                            m_oPreprocessorStack.Push(TTRUE);
                        else
                            m_oPreprocessorStack.Push(TFALSE);
                    } else {
                        if (eDirective == DIRECTIVE_IFDEF)
                            m_oPreprocessorStack.Push(TFALSE);
                        else
                            m_oPreprocessorStack.Push(TTRUE);
                    }
                    m_oFlags.SetBit(FLAG_ALLOWPREPROCESSOR, ComputePreprocessorAllow());
                    break;
                }
                case DIRECTIVE_ELSE:
                    if (m_oPreprocessorStack.IsEmpty()) {
                        ThrowError("Unexpected #else directive");
                        continue;
                    }
                    *m_oPreprocessorStack.Top() = *m_oPreprocessorStack.Top() ^ 1;
                    m_oFlags.SetBit(FLAG_ALLOWPREPROCESSOR, ComputePreprocessorAllow());
                    break;
                case DIRECTIVE_ENDIF:
                    if (m_oPreprocessorStack.IsEmpty()) {
                        ThrowError("Unexpected #endif directive");
                        continue;
                    }
                    m_oPreprocessorStack.Pop();
                    m_oFlags.SetBit(FLAG_ALLOWPREPROCESSOR, ComputePreprocessorAllow());
                    break;
                case DIRECTIVE_STOP:
                    if (m_oFlags.IsSet(FLAG_ALLOWPREPROCESSOR)) {
                        for (TINT i = 0; i < m_iTokenLookaheadSize; i++)
                            m_pLookaheadTokens[i] = Token(TFileLexer::TOKEN_EOF, m_iLine);
                        m_piCharLookahead[m_iCharLookaheadBack] = -1;
                        m_oFlags.Set(FLAG_EOF, TTRUE);
                        return;
                    }
                    break;
                case DIRECTIVE_INCLUDE:
                    while ((iChar = peek()) == ' ')
                        advance();
                    *a_pbInclude = TTRUE;
                    return;
            }

            iChar = peek();
            while (iChar != '\n' && iChar != -1) {
                advance();
                iChar = peek();
            }
            continue;
        }

        if (m_oFlags.IsSet(FLAG_COMMENTS))
            return;

        // A line comment.
        if (peek(0) == '/' && peek(1) == '/') {
            advance(1);
            do
                advance();
            while (peek(0) != -1 && peek(0) != '\n');
            continue;
        }

        if (peek(0) != '/' || peek(1) != '*')
            return;

        // A block comment; they nest.
        TINT iDepth = 1;
        advance(2);
        do {
            if (peek(0) == -1) {
                ThrowError("Unterminated block comment /* ... */");
                return;
            }
            if (peek(0) == '*' && peek(1) == '/') {
                iDepth--;
                advance(2);
            } else if (peek(0) == '/' && peek(1) == '*') {
                iDepth++;
                advance(2);
            } else {
                if (peek(0) == '\n')
                    m_iLine++;
                advance();
            }
        } while (iDepth != 0);
    }
}

void TFileLexerUTF8::Define(const TCHAR *a_szDefinition)
{
    TPString8 strDefinition = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_szDefinition);
    TBOOL bFound;
    DefineArray::Iterator it = m_aDefines.FindInsertIndex(strDefinition, bFound);
    if (!bFound)
        m_aDefines.InsertAt(it, strDefinition);
}

TBOOL TFileLexerUTF8::IfDef(const TCHAR *a_szDefinition)
{
    TArray<TPString8>::Iterator it = m_aDefines.Begin();
    TArray<TPString8>::Iterator end = m_aDefines.End();
    for (; it.Index() != end.Index(); ++it) {
        if (TStringManager::String8Compare(a_szDefinition, (*it).GetString(), -1) == 0)
            return TTRUE;
    }
    return TFALSE;
}

void TFileLexerUTF8::fillLookAhead()
{
    while (m_iCharLookaheadFront != m_iCharLookaheadBack) {
        m_piCharLookahead[m_iCharLookaheadFront] = m_pFile->GetCChar();
        m_iCharLookaheadFront = (m_iCharLookaheadFront + 1) & m_iCharLookaheadMask;
    }
}

void TFileLexerUTF8::Token::assign(const Token &a_rOther)
{
    // Release the string if the new value isn't one; start an empty one if
    // it is and the old value wasn't.
    if (IsStringType(m_eType) && !IsStringType(a_rOther.m_eType))
        GetString() = (TPooledString8 *)TNULL;
    else if (!IsStringType(m_eType) && IsStringType(a_rOther.m_eType))
        new (&GetString()) TPString8();

    m_eType = a_rOther.m_eType;
    m_iLine = a_rOther.m_iLine;

    switch (m_eType) {
        case TFileLexer::TOKEN_IDENT:
        case TFileLexer::TOKEN_STRING:
        case TFileLexer::TOKEN_COMMENT:
        case TFileLexer::TOKEN_INCLUDE:
            GetString() = a_rOther.GetString();
            break;
        case TFileLexer::TOKEN_INTEGER:
            m_uValue.iValue = a_rOther.m_uValue.iValue;
            break;
        case TFileLexer::TOKEN_UINTEGER:
            m_uValue.uiValue = a_rOther.m_uValue.uiValue;
            break;
        case TFileLexer::TOKEN_FLOAT:
            m_uValue.fValue = a_rOther.m_uValue.fValue;
            break;
    }
}

const TCHAR *TFileLexerUTF8::tostring(TokenType a_eType)
{
    switch (a_eType) {
        case TFileLexer::TOKEN_EOF: return "EOF";
        case TFileLexer::TOKEN_SEMI: return "SEMI";
        case TFileLexer::TOKEN_COLON: return "COLON";
        case TFileLexer::TOKEN_COMMA: return "COMMA";
        case TFileLexer::TOKEN_DOT: return "DOT";
        case TFileLexer::TOKEN_DOLLAR: return "DOLLAR";
        case TFileLexer::TOKEN_OPENSQR: return "OPENSQR";
        case TFileLexer::TOKEN_CLOSESQR: return "CLOSESQR";
        case TFileLexer::TOKEN_OPENBRACE: return "OPENBRACE";
        case TFileLexer::TOKEN_CLOSEBRACE: return "CLOSEBRACE";
        case TFileLexer::TOKEN_OPENPAREN: return "OPENPAREN";
        case TFileLexer::TOKEN_CLOSEPAREN: return "CLOSEPAREN";
        case TFileLexer::TOKEN_LESSTHAN: return "LESSTHAN";
        case TFileLexer::TOKEN_GREATERTHAN: return "GREATERTHAN";
        case TFileLexer::TOKEN_EQUAL: return "EQUAL";
        case TFileLexer::TOKEN_EXCLAMATION: return "EXCLAMATION";
        case TFileLexer::TOKEN_HYPHEN: return "HYPHEN";
        default: return "?????";
    }
}

TString8 TFileLexerUTF8::Token::tostring() const
{
    TString8 strToken;

    switch (m_eType) {
        case TFileLexer::TOKEN_IDENT:
            strToken = TString8("IDENT:") + GetString();
            break;
        case TFileLexer::TOKEN_STRING:
            strToken = TString8("STRING:") + GetString();
            break;
        case TFileLexer::TOKEN_INCLUDE:
            strToken = TString8("INCLUDE:") + GetString();
            break;
        case TFileLexer::TOKEN_INTEGER: {
            TString8 strPrefix = strToken;
            strToken.Format("%sINTEGER:%d", strPrefix.GetString(), m_uValue.iValue);
            break;
        }
        case TFileLexer::TOKEN_UINTEGER: {
            TString8 strPrefix = strToken;
            strToken.Format("%sUINTEGER:%d", strPrefix.GetString(), m_uValue.iValue);
            break;
        }
        case TFileLexer::TOKEN_FLOAT: {
            TString8 strPrefix = strToken;
            strToken.Format("%sFLOAT:%f", strPrefix.GetString(), m_uValue.fValue);
            break;
        }
        default:
            strToken = TFileLexerUTF8::tostring(m_eType);
            break;
    }

    TString8 strResult;
    strResult.Format("Token[Line: %d, %s]", m_iLine, strToken.GetString());
    return strResult;
}

void TFileLexerUTF8::PreprocessorStack::Clear() { m_iTop = 0; }
TINT *TFileLexerUTF8::PreprocessorStack::Top() { return &m_aStates[m_iTop]; }
TINT TFileLexerUTF8::PreprocessorStack::Size() const { return m_iTop; }
TINT *TFileLexerUTF8::PreprocessorStack::At(TINT a_iIndex)
{
    TINT iIndex = m_iTop - a_iIndex;
    if (iIndex < 0)
        return &m_aStates[0];
    return &m_aStates[iIndex];
}
void TFileLexerUTF8::PreprocessorStack::Push(const TINT &a_rcState)
{
    m_iTop++;
    if (m_iTop < MAX_STATES)
        m_aStates[m_iTop] = a_rcState;
}
TBOOL TFileLexerUTF8::PreprocessorStack::IsEmpty() const { return m_iTop == 0; }
TINT *TFileLexerUTF8::PreprocessorStack::Pop()
{
    m_iTop--;
    if (m_iTop < 0)
        m_iTop = 0;
    return &m_aStates[m_iTop];
}

