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
extern void Unk7F2B2504() __asm__("fn_7F2B2504");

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
    TFLOAT fValue = (TFLOAT)(TINT16)(a_iSize * 2 - 1);
    return 1 << (((TINT)LexerFloatBits(fValue) >> 23) - 0x7F);
}


void TFileLexerUTF8::DefinePlatformSymbols()
{
    Define("TOSHI_SKU_GC");
    Define("TOSHI_REGION_US");
    Define("USER_USER_NAME");
}

TFileLexerUTF8::TFileLexerUTF8()
{
    m_pFile = TNULL;
    m_bOutputComments = TFALSE;
    m_iStringMode = 0;
    m_iCharLookaheadSize = 0;
    m_iCharLookaheadMask = 0;
    m_piCharLookahead = TNULL;
    m_iCharLookaheadBack = 0;
    m_iCharLookaheadFront = 0;
    m_iLine = 0;
    m_pLookaheadTokens = new Token[1];
    m_iTokenLookaheadBuffered = 0;
    m_iTokenLookaheadFront = 0;
    m_iTokenLookaheadBack = 0;
    m_oPreprocessorStack.m_iTop = 0;
    new (&m_aDefines) TArray<TPString8>(10, 0);
    new (&m_oEmitter) TGenericEmitter(this);
    m_uiFlags = FLAGS_ALLOWPREPROCESSOR;

    DefinePlatformSymbols();
}

TFileLexerUTF8::TFileLexerUTF8(TFile *a_pInputStream, TINT a_iTokenLookaheadSize)
{
    m_pFile = a_pInputStream;
    m_bOutputComments = TFALSE;
    m_iStringMode = 0;
    m_iCharLookaheadSize = 0;
    m_iCharLookaheadMask = 0;
    m_piCharLookahead = TNULL;
    m_iCharLookaheadBack = 0;
    m_iCharLookaheadFront = 0;
    m_iLine = 0;
    m_iTokenLookaheadSize = 0;
    m_iTokenLookaheadMask = 0;
    m_iTokenLookaheadBuffered = 0;
    m_iTokenLookaheadFront = 0;
    m_iTokenLookaheadBack = 0;
    m_oPreprocessorStack.m_iTop = 0;
    new (&m_aDefines) TArray<TPString8>(10, 0);
    new (&m_oEmitter) TGenericEmitter(this);
    m_uiFlags = FLAGS_NONE;

    m_iTokenLookaheadSize = LexerRoundUpToPowerOfTwo(a_iTokenLookaheadSize);
    m_iTokenLookaheadMask = m_iTokenLookaheadSize - 1;
    m_uiFlags |= FLAGS_ALLOWPREPROCESSOR;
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
    m_oEmitter.Destroy();
    for (TINT i = m_aDefines.Size() - 1; i >= 0; i--)
        m_aDefines[i].~TPString8();
    m_aDefines.FreeData();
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

static inline TBOOL IsSpace(TINT a_iChar)
{
    TINT8 iChar = (TINT8)a_iChar;
    return iChar >= 0 && ((iChar >= 9 && iChar <= 13) || iChar == ' ');
}

static inline TCHAR ToLower(TINT a_iChar)
{
    return (IsAlpha(a_iChar) && a_iChar >= 'A' && a_iChar <= 'Z') ? TCHAR(a_iChar + 32) : TCHAR(a_iChar);
}

void TFileLexerUTF8::SetCharacterLookaheadSize(TINT a_iLookaheadSize)
{
    m_iCharLookaheadBack = 0;
    m_iCharLookaheadFront = 0;
    TINT iSize = LexerRoundUpToPowerOfTwo(a_iLookaheadSize);
    m_iCharLookaheadMask = iSize - 1;
    m_iCharLookaheadSize = iSize;
    m_piCharLookahead = new TINT[iSize];

    for (TINT i = 0; i < m_iCharLookaheadSize; i++)
        m_piCharLookahead[i] = m_pFile->GetCChar();
}

void TFileLexerUTF8::SetInputStream(TFile *a_pInputStream)
{
    m_iLine = 1;
    m_pFile = a_pInputStream;

    m_oPreprocessorStack.Clear();
    *m_oPreprocessorStack.Top() = TTRUE;

    TINT iState = ComputePreprocessorAllow();
    TINT *pFlags = (TINT *)&m_uiFlags;
    if (iState) {
        *pFlags |= FLAGS_ALLOWPREPROCESSOR;
    } else {
        pFlags[iState] &= ~FLAGS_ALLOWPREPROCESSOR;
    }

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
    if (oToken.m_eType != a_eType)
        return TFALSE;
    return TTRUE;
}

TBOOL TFileLexerUTF8::Expect(TokenType a_eType, Token &a_rToken)
{
    Token oToken = GetNextToken();
    a_rToken = oToken;
    return a_rToken.m_eType == a_eType;
}

TFileLexerUTF8::Token TFileLexerUTF8::PeekNextToken(TINT a_iDistance)
{
    while (a_iDistance >= m_iTokenLookaheadBuffered) {
        TINT iBack = m_iTokenLookaheadBack;
        m_pLookaheadTokens[iBack] = get_next_token();
        m_iTokenLookaheadBack = (m_iTokenLookaheadBack + 1) & m_iTokenLookaheadMask;
        m_iTokenLookaheadBuffered++;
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
extern TCHAR CharToLower(TINT) __asm__("fn_7F2961C4");

TFileLexerUTF8::Token TFileLexerUTF8::get_next_token()
{
    if (m_uiFlags & FLAGS_EOF)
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

    if (m_uiFlags & FLAGS_COMMENTS) {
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

    if (IsAlpha(iChar) || iChar == '_') {
        TBOOL bLowerCase = (m_uiFlags & FLAGS_LOWERCASE) != 0;
        TINT iLength = 1;

        s_acTFileLexerUTF8WordBuffer[0] = bLowerCase ? CharToLower(iChar) : TCHAR(iChar);
        advance();

        while (TTRUE) {
            iChar = peek();
            if (!IsAlNum(iChar) && iChar != '_' && (iChar != '\\' || m_iStringMode != 1))
                break;
            s_acTFileLexerUTF8WordBuffer[iLength++] = bLowerCase ? CharToLower(iChar) : TCHAR(iChar);
            advance();
        }

        s_acTFileLexerUTF8WordBuffer[iLength] = '\0';
        return Token(TFileLexer::TOKEN_IDENT, m_iLine, TPString8::Create(TUnk80196050::GetTPString8Pool(), s_acTFileLexerUTF8WordBuffer));
    }

    TBOOL bHasDigits;

    if (IsDigit(iChar) || iChar == '-') {
        bHasDigits = iChar != '-';
    } else if (iChar == '.' && IsDigit(peek(1))) {
        bHasDigits = TFALSE;
    } else if (iChar == '"') {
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
        return Token(bInclude ? TFileLexer::TOKEN_INCLUDE : TFileLexer::TOKEN_STRING, m_iLine,
                     TPString8::Create(TUnk80196050::GetTPString8Pool(), s_acTFileLexerUTF8WordBuffer));
    } else {
        TokenType eType;

        switch (iChar) {
            case '!': eType = TFileLexer::TOKEN_EXCLAMATION; break;
            case '#':
                ThrowError("Found '#' in wrong place.  '#ifdef' statements must be at the start of a new line.");
                return Token(TFileLexer::TOKEN_EOF, 0);
            case '$': eType = TFileLexer::TOKEN_DOLLAR; break;
            case '(': eType = TFileLexer::TOKEN_OPENPAREN; break;
            case ')': eType = TFileLexer::TOKEN_CLOSEPAREN; break;
            case '*': eType = TFileLexer::TOKEN_ASTERISK; break;
            case ',': eType = TFileLexer::TOKEN_COMMA; break;
            case '.': eType = TFileLexer::TOKEN_DOT; break;
            case ':': eType = TFileLexer::TOKEN_COLON; break;
            case ';': eType = TFileLexer::TOKEN_SEMI; break;
            case '<': eType = TFileLexer::TOKEN_LESSTHAN; break;
            case '=': eType = TFileLexer::TOKEN_EQUAL; break;
            case '>': eType = TFileLexer::TOKEN_GREATERTHAN; break;
            case '[': eType = TFileLexer::TOKEN_OPENSQR; break;
            case ']': eType = TFileLexer::TOKEN_CLOSESQR; break;
            case '{': eType = TFileLexer::TOKEN_OPENBRACE; break;
            case '}': eType = TFileLexer::TOKEN_CLOSEBRACE; break;
            default: {
                TCHAR szError[128];
                TStringManager::String8Format(szError, sizeof(szError), "Invalid character 0x%04x '%c'", iChar, iChar);
                ThrowError(szError);
                return Token(TFileLexer::TOKEN_EOF, 0);
            }
        }
        advance();
        return Token(eType, m_iLine);
    }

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
    iChar = peek();

    if (iChar == 'x' || iChar == 'X') {
        iLength = 0;
        bHex = TTRUE;
        if (IsXDigit(peek(1))) {
            bHasDigits = TTRUE;
            while (TTRUE) {
                advance();
                iChar = peek();
                if (!IsXDigit(iChar))
                    break;
                s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
            }
            if (iChar == 'u') {
                bUnsigned = TTRUE;
                advance();
            }
        }
    } else {
        while (TTRUE) {
            iChar = peek();
            if (IsDigit(iChar)) {
                bHasDigits = TTRUE;
            } else if (iChar == '.') {
                if (bFloat) {
                    ThrowError("Floating point number has multiple decimal places");
                    return Token(TFileLexer::TOKEN_EOF, 0);
                }
                bFloat = TTRUE;
            } else {
                break;
            }
            s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
            advance();
        }

        if (iChar == 'f' && bHasDigits) {
            bFloat = TTRUE;
            advance();
        } else if (iChar == 'u' && bHasDigits) {
            bUnsigned = TTRUE;
            advance();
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
                iChar = peek();
            } while (IsDigit(iChar));
            bFloat = TTRUE;
            if (iChar == 'f')
                advance();
        } else if (iChar == '#') {
            s_acTFileLexerUTF8WordBuffer[iLength++] = '#';
            advance();
            while (IsAlpha(peek())) {
                s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(peek());
                advance();
            }
            bFloat = TTRUE;
        }
    }

    s_acTFileLexerUTF8WordBuffer[iLength] = '\0';

    if (!bHasDigits)
        return Token(TFileLexer::TOKEN_HYPHEN, m_iLine);

    if (bUnsigned) {
        TUINT32 uiValue = 0;
        Unk800080D0(s_acTFileLexerUTF8WordBuffer, bHex ? "%x" : "%u", &uiValue);
        return Token(m_iLine, uiValue);
    }
    if (bHex) {
        TINT iValue = 0;
        Unk800080D0(s_acTFileLexerUTF8WordBuffer, "%x", &iValue);
        return Token(m_iLine, iValue);
    }
    if (bFloat) {
        TFLOAT fValue = 0.0f;
        Unk800080D0(s_acTFileLexerUTF8WordBuffer, "%f", &fValue);
        return Token(m_iLine, fValue);
    }

    TINT iValue = 0;
    TBOOL bNegate = s_acTFileLexerUTF8WordBuffer[0] == '-';
    const TCHAR *pcChar = &s_acTFileLexerUTF8WordBuffer[bNegate ? 1 : 0];
    while (*pcChar != '\0')
        iValue = iValue * 10 + *(pcChar++) - '0';
    return Token(m_iLine, bNegate ? -iValue : iValue);
}


void TFileLexerUTF8::skipWhiteSpace(TBOOL *a_pbInclude)
{
    *a_pbInclude = TFALSE;

    while (TTRUE) {
        TBOOL bNewLine = TFALSE;
        TINT iChar = peek();

        while (IsSpace(iChar) || iChar == 0xFEFF) {
            advance();
            if (iChar == '\n') {
                bNewLine = TTRUE;
                m_iLine++;
            } else {
                bNewLine = TFALSE;
            }
            iChar = peek();
        }

        TBOOL bDirective;
        if (!(m_uiFlags & FLAGS_ALLOWPREPROCESSOR)) {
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
            bDirective = TTRUE;
        } else {
            bDirective = bNewLine;
        }

        if (bDirective && peek() == '#') {
            advance();
            TINT iLength = 0;
            iChar = peek();
            while (!IsSpace(iChar) && iChar != -1) {
                s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                advance();
                iChar = peek();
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
                strError.Format("Unknown preprocessor command '#%s'", s_acTFileLexerUTF8WordBuffer);
                ThrowError(strError.GetString());
                continue;
            }

            switch (eDirective) {
                case DIRECTIVE_IFDEF:
                case DIRECTIVE_IFNDEF: {
                    if (peek() == ' ') {
                        do advance(); while (peek() == ' ');
                    }
                    iLength = 0;
                    iChar = peek();
                    while (!IsSpace(iChar) && iChar != -1) {
                        s_acTFileLexerUTF8WordBuffer[iLength++] = TCHAR(iChar);
                        advance();
                        iChar = peek();
                    }
                    s_acTFileLexerUTF8WordBuffer[iLength] = '\0';

                    if (iChar == -1) {
                        ThrowError("Unexpected EOF while processing preprocessor directive");
                        continue;
                    }

                    TBOOL bDefined = IfDef(s_acTFileLexerUTF8WordBuffer);
                    TINT iState = (eDirective == DIRECTIVE_IFNDEF) ? !bDefined : bDefined;
                    m_oPreprocessorStack.Push(iState);
                    break;
                }
                case DIRECTIVE_ELSE:
                    if (m_oPreprocessorStack.IsEmpty()) {
                        ThrowError("Unexpected #else directive");
                        continue;
                    }
                    *m_oPreprocessorStack.Top() = *m_oPreprocessorStack.Top() ^ 1;
                    break;
                case DIRECTIVE_ENDIF:
                    if (m_oPreprocessorStack.IsEmpty()) {
                        ThrowError("Unexpected #endif directive");
                        continue;
                    }
                    m_oPreprocessorStack.Pop();
                    break;
                case DIRECTIVE_STOP:
                    if (m_uiFlags & FLAGS_ALLOWPREPROCESSOR) {
                        for (TINT i = 0; i < m_iTokenLookaheadSize; i++)
                            m_pLookaheadTokens[i] = Token(TFileLexer::TOKEN_EOF, m_iLine);
                        m_piCharLookahead[m_iCharLookaheadBack] = -1;
                        m_uiFlags |= FLAGS_EOF;
                        return;
                    }
                    break;
                case DIRECTIVE_INCLUDE:
                    if (peek() == ' ') {
                        do advance(); while (peek() == ' ');
                    }
                    *a_pbInclude = TTRUE;
                    return;
            }

            if (eDirective != DIRECTIVE_STOP) {
                if (ComputePreprocessorAllow())
                    m_uiFlags |= FLAGS_ALLOWPREPROCESSOR;
                else
                    m_uiFlags &= ~FLAGS_ALLOWPREPROCESSOR;
            }

            iChar = peek();
            while (iChar != '\n' && iChar != -1) {
                advance();
                iChar = peek();
            }
            continue;
        }

        if (m_uiFlags & FLAGS_COMMENTS)
            return;
        if (peek(0) != '/')
            return;
        if (peek(1) == '/') {
            advance(1);
            do {
                advance();
                iChar = peek(0);
            } while (iChar != -1 && iChar != '\n');
            continue;
        }
        if (peek(1) != '*')
            return;

        TINT iDepth = 1;
        advance(2);
        while (TTRUE) {
            iChar = peek(0);
            if (iChar == -1) {
                ThrowError("Unterminated block comment /* ... */");
                return;
            }
            if (iChar == '*' && peek(1) == '/') {
                iDepth--;
                advance(2);
            } else if (iChar == '/' && peek(1) == '*') {
                iDepth++;
                advance(2);
            } else {
                if (peek(0) == '\n')
                    m_iLine++;
                advance();
            }
            if (iDepth == 0)
                break;
        }
    }
}


void TFileLexerUTF8::Define(const TCHAR *a_szDefinition)
{
    TPString8 strDefinition = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_szDefinition);

    TINT iLow = 0;
    TINT iHigh = m_aDefines.Size() - 1;
    TBOOL bFound = TFALSE;

    while (iHigh >= iLow) {
        TINT iMiddle = (iLow + iHigh) / 2;
        TINT iCompare = -m_aDefines[iMiddle].Compare(strDefinition);
        if (iCompare < 0) {
            iHigh = iMiddle - 1;
        } else if (iCompare > 0) {
            iLow = iMiddle + 1;
        } else {
            bFound = TTRUE;
            break;
        }
    }
    if (bFound)
        return;

    if (m_aDefines.m_iNumAllocElements < m_aDefines.Size() + 1) {
        TINT iGrowSize = (m_aDefines.GetGrowSize() > 1) ? m_aDefines.GetGrowSize() : 1;
        m_aDefines.Resize(m_aDefines.m_iNumAllocElements + iGrowSize);
    }

    TINT iSize = m_aDefines.Size();
    m_aDefines.SetSize(iSize + 1);
    new (&m_aDefines[iSize]) TPString8();

    for (TINT i = iSize - 1; i >= iLow; i--)
        m_aDefines[i + 1] = m_aDefines[i];

    m_aDefines[iLow] = strDefinition;
}

TBOOL TFileLexerUTF8::IfDef(const TCHAR *a_szDefinition)
{
    TINT iIndex = (m_aDefines.Size() == 0) ? -1 : 0;
    while (iIndex != -1) {
        TPooledString8 *pString = m_aDefines.m_pData[iIndex].m_pPtr;
        const TCHAR *szString = pString ? pString->GetString() : TPString8::ms_sEmpty.m_pBuffer;
        if (TStringManager::String8Compare(a_szDefinition, szString, -1) == 0)
            return TTRUE;
        iIndex++;
        if (iIndex >= m_aDefines.Size() || iIndex == 0)
            iIndex = -1;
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
    if (IsStringType(m_eType)) {
        if (!IsStringType(a_rOther.m_eType))
            GetString() = (TPooledString8 *)TNULL;
    } else if (IsStringType(a_rOther.m_eType)) {
        m_uValue.pString = TNULL;
    }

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
        case TFileLexer::TOKEN_UINTEGER:
            m_uValue.iValue = a_rOther.m_uValue.iValue;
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

