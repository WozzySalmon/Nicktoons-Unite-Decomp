#ifndef TOSHI_TFILELEXERUTF8_H
#define TOSHI_TFILELEXERUTF8_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TObject.h"
#include "toshi/TFile.h"
#include "toshi/TArray.h"
#include "toshi/TEvent.h"
#include "toshi/TBitField.h"

// The token types of Toshi's text lexers, with the values and names from
// OpenBarnyard (File/TFileLexer.h). This game's token type 0x12 is IDENT and
// 0x13 is STRING, as the PProperty blocks' loops show.
class TFileLexer {
public:
    enum TOKEN {
        TOKEN_EOF,
        TOKEN_SEMI,
        TOKEN_COLON,
        TOKEN_COMMA,
        TOKEN_DOT,
        TOKEN_ASTERISK,
        TOKEN_DOLLAR,
        TOKEN_OPENSQR,
        TOKEN_CLOSESQR,
        TOKEN_OPENBRACE,
        TOKEN_CLOSEBRACE,
        TOKEN_OPENPAREN,
        TOKEN_CLOSEPAREN,
        TOKEN_LESSTHAN,
        TOKEN_GREATERTHAN,
        TOKEN_EQUAL,
        TOKEN_EXCLAMATION,
        TOKEN_HYPHEN,
        TOKEN_IDENT,
        TOKEN_STRING,
        TOKEN_INTEGER,
        TOKEN_UINTEGER,
        TOKEN_FLOAT,
        TOKEN_COMMENT,
        TOKEN_INCLUDE
    };
};

// The lexer of the .gui files (OpenBarnyard's TFileLexerUTF8, registered as
// "LexerT" in this game). Full declaration, used by this unit and by the
// property blocks.
class TFileLexerUTF8 : public TObject
{
public:
    TDECLARE_CLASS();

    typedef TFileLexer::TOKEN TokenType;

    class Token {
    public:
        Token() : m_eType(TFileLexer::TOKEN_EOF), m_iLine(0) {}
        Token(TokenType a_eType, TINT a_iLine) : m_eType(a_eType), m_iLine(a_iLine) {}
        // Inline, defined in LexerT.cpp (it needs <new>).
        Token(TokenType a_eType, TINT a_iLine, const TPString8 &a_rcString);
        Token(TINT a_iLine, TINT a_iValue) : m_eType(TFileLexer::TOKEN_INTEGER), m_iLine(a_iLine)
        {
            m_uValue.iValue = a_iValue;
        }
        Token(TINT a_iLine, TUINT32 a_uiValue) : m_eType(TFileLexer::TOKEN_UINTEGER), m_iLine(a_iLine)
        {
            m_uValue.uiValue = a_uiValue;
        }
        Token(TINT a_iLine, TFLOAT a_fValue) : m_eType(TFileLexer::TOKEN_FLOAT), m_iLine(a_iLine)
        {
            m_uValue.fValue = a_fValue;
        }
        Token(const Token &a_rOther) : m_eType(TFileLexer::TOKEN_EOF) { assign(a_rOther); }
        // OpenBarnyard's: the types whose value is a pooled string.
        static TBOOL IsStringType(TokenType a_eType)
        {
            return a_eType == TFileLexer::TOKEN_IDENT || a_eType == TFileLexer::TOKEN_STRING ||
                   a_eType == TFileLexer::TOKEN_COMMENT || a_eType == TFileLexer::TOKEN_INCLUDE;
        }
        // Defined before ~Token: GCC inlines only the inline functions it has
        // already compiled.

        ~Token()
        {
            if (IsStringType(m_eType))
                ((TPString8 *)&m_uValue.pString)->~TPString8();
        }
        Token &operator=(const Token &a_rOther)
        {
            assign(a_rOther);
            return *this;
        }

        void assign(const Token &a_rOther);
        TString8 tostring() const TSTRIPPED;

        TokenType GetType() const TSTRIPPED;
        TINT GetLine() const TSTRIPPED;
        TFLOAT GetFloat() const { return m_uValue.fValue; }
        TINT GetInteger() const { return m_uValue.iValue; }
        TUINT32 GetUInteger() const { return m_uValue.uiValue; }
        const TPString8 &GetString() const { return *(const TPString8 *)&m_uValue.pString; }
        TPString8 &GetString() TSTRIPPED;

    public:
        TokenType m_eType; // 0x0
        TINT m_iLine;      // 0x4
        union {
            TINT iValue;
            TUINT32 uiValue;
            TFLOAT fValue;
            TPooledString8 *pString; // holds a TPString8
        } m_uValue; // 0x8
    };

    struct ParseError {
        TINT m_iLine;        // 0x0
        const TCHAR *m_szError; // 0x4

        ParseError &operator=(const ParseError &a_rOther) TSTRIPPED;
    };

    // The defined symbols, sorted. Define's code is a sorted array's insert
    // (as PPropertySortedArray's): a binary search that, on a match, moves
    // past the equal entries and reports it, then room is made at the
    // index. OpenBarnyard writes it out in Define with a plain TArray.
    class DefineArray {
    public:
        typedef TArray<TPString8>::Iterator Iterator;

        DefineArray(TINT a_iGrowSize, TINT a_iSize) : m_oArray(a_iGrowSize, a_iSize) {}
        // Declared: with the one GCC writes (its strings hold TRefs), it
        // would be called out of line from ~TFileLexerUTF8, not inlined.
        ~DefineArray() {}

        // Through an inline taking the entry by reference: the entry's
        // address is then the offset plus the base (`add rD, rIndex, rBase`).
        static TINT Compare(const TPString8 &a_rcEntry, const TPString8 &a_rcValue) { return a_rcEntry.Compare(a_rcValue); }

        Iterator FindInsertIndex(const TPString8 &a_rcValue, TBOOL &a_rbFound)
        {
            TINT iLow = 0;
            TINT iHigh = m_oArray.Size() - 1;
            a_rbFound = TFALSE;
            while (iLow <= iHigh) {
                TINT iMiddle = (iLow + iHigh) / 2;
                TINT iResult = -Compare(*(m_oArray.m_pData + iMiddle), a_rcValue);
                if (iResult < 0) {
                    iHigh = iMiddle - 1;
                } else if (iResult > 0) {
                    iLow = iMiddle + 1;
                } else {
                    TINT iIndex = iMiddle + 1;
                    while (iIndex <= iHigh) {
                        TINT iNextResult = -Compare(*(m_oArray.m_pData + iIndex), a_rcValue);
                        if (iNextResult != 0)
                            break;
                        iIndex++;
                    }
                    a_rbFound = TTRUE;
                    return m_oArray.IteratorAt(iIndex);
                }
            }
            return m_oArray.IteratorAt(iLow);
        }

        // Makes room for a_iCount entries at a_iIndex.
        void InsertEmpty(TINT a_iIndex, TINT a_iCount)
        {
            TINT i;
            if (m_oArray.m_iNumElements + a_iCount > m_oArray.m_iNumAllocElements) {
                TINT iNumAlloc = m_oArray.m_iNumAllocElements + TArray<TPString8>::TArrayMax(a_iCount, m_oArray.m_iGrowSize);
                TPString8 *pNewData = new TPString8[iNumAlloc];
                TINT iNumOld = m_oArray.m_iNumElements;
                if (m_oArray.m_pData) {
                    if (a_iIndex > 0) {
                        for (i = 0; i < a_iIndex; i++)
                            pNewData[i] = m_oArray.m_pData[i];
                    }
                    if (iNumOld - a_iIndex > 0) {
                        for (i = a_iIndex; i < iNumOld; i++)
                            pNewData[i + a_iCount] = m_oArray.m_pData[i];
                    }
                    delete[] m_oArray.m_pData;
                }
                m_oArray.m_iNumAllocElements = iNumAlloc;
                m_oArray.m_pData = pNewData;
                m_oArray.m_iNumElements += a_iCount;
            } else {
                if (a_iIndex < m_oArray.m_iNumElements) {
                    for (i = m_oArray.m_iNumElements - 1; i >= a_iIndex; i--)
                        m_oArray.m_pData[i + a_iCount] = m_oArray.m_pData[i];
                }
                m_oArray.m_iNumElements += a_iCount;
            }
        }

        void InsertAt(const Iterator &a_rIt, const TPString8 &a_rcValue)
        {
            InsertEmpty(a_rIt.Index(), 1);
            m_oArray[a_rIt.Index()] = a_rcValue;
        }

        Iterator Begin() { return m_oArray.Begin(); }
        Iterator End() { return m_oArray.End(); }

        TArray<TPString8> m_oArray;
    };

    // The older, top-index-first stack in OpenBarnyard (its methods are
    // out of line in this game: TFileLexerUTF8::PreprocessorStack::Clear and the ones after it).
    struct PreprocessorStack {
        static const TINT MAX_STATES = 32;

        // Inline (the lexer's constructors set m_iTop before building
        // m_aDefines), unlike the methods below.
        PreprocessorStack() : m_iTop(0) {}

        void Clear();
        TINT *Top();
        TINT Size() const;
        TINT *At(TINT a_iIndex);
        void Push(const TINT &a_rcState);
        TBOOL IsEmpty() const;
        TINT *Pop();

        TINT m_iTop;                  // 0x0
        TINT m_aStates[MAX_STATES];   // 0x4
    };

    typedef TEmitter<TFileLexerUTF8, ParseError> Emitter;

    // The bit numbers in m_oFlags (OpenBarnyard's FLAGS_ masks are 1 << these).
    enum FLAG {
        FLAG_COMMENTS = 0,
        FLAG_ALLOWPREPROCESSOR = 1,
        FLAG_EOF = 2,
        FLAG_LOWERCASE = 3,
    };

    TFileLexerUTF8();
    TFileLexerUTF8(TFile *a_pInputStream, TINT a_iTokenLookaheadSize);
    virtual ~TFileLexerUTF8();

    void Define(const TCHAR *a_szDefinition);
    void Undef(const TCHAR *a_szDefinition);
    TBOOL IfDef(const TCHAR *a_szDefinition);


    TBOOL Expect(TokenType a_eType);
    TBOOL Expect(TokenType a_eType, Token &a_rToken);

    Token GetNextToken();
    Token PeekNextToken(TINT a_iDistance);
    Token GetLastToken() TSTRIPPED;

    void SetCharacterLookaheadSize(TINT a_iLookaheadSize);
    void SetInputStream(TFile *a_pInputStream);

    Emitter *GetParseErrorEmitter() TSTRIPPED;
    // OpenBarnyard's; the property reader sets it from its own flag.
    void SetOutputComments(TBOOL a_bOutputComments) TSTRIPPED;
    // PPropertyReader::Load sets FLAG_LOWERCASE through the bit field.
    void SetFlag(FLAG a_eFlag, TBOOL a_bSet) TSTRIPPED;

    static const TCHAR *tostring(TokenType a_eType) TSTRIPPED;

protected:
    TBOOL ComputePreprocessorAllow();
    void DefinePlatformSymbols();

    Token get_next_token();
    void skipWhiteSpace(TBOOL *a_pbInclude);
    void fillLookAhead();

    void ThrowError(const TCHAR *a_szError) TSTRIPPED;
    void advance() TSTRIPPED;
    void advance(TINT a_iDistance) TSTRIPPED;
    TINT peek() TSTRIPPED;
    TINT peek(TINT a_iDistance) TSTRIPPED;
    static TINT RoundUpToPowerOfTwo(TINT a_iValue) TSTRIPPED;

private:
    TFile *m_pFile;                   // 0x4
    TBOOL m_bOutputComments;          // 0x8
    TINT m_iStringMode;               // 0xC
    TINT m_iCharLookaheadSize;        // 0x10
    TINT m_iCharLookaheadMask;        // 0x14
    TINT *m_piCharLookahead;          // 0x18
    TINT m_iCharLookaheadBack;        // 0x1C
    TINT m_iCharLookaheadFront;       // 0x20
    TINT m_iLine;                     // 0x24
    TINT m_iTokenLookaheadSize;       // 0x28
    TINT m_iTokenLookaheadMask;       // 0x2C
    Token m_oToken;                   // 0x30
    Token *m_pLookaheadTokens;        // 0x3C
    TINT m_iTokenLookaheadBuffered;   // 0x40
    TINT m_iTokenLookaheadFront;      // 0x44
    TINT m_iTokenLookaheadBack;       // 0x48
    PreprocessorStack m_oPreprocessorStack; // 0x4C
    TINT m_aUnknown[2];               // 0xD0
    DefineArray m_aDefines;           // 0xD8
    // A TBitField: its constructor's zeroing loop and Set's indexed
    // lwzx/stwx are in the constructors, SetInputStream and
    // PPropertyReader::Load.
    TBitField<32> m_oFlags;           // 0xE8
    Emitter m_oEmitter;               // 0xEC


};

// Written out of line where the lexer's vtable is; the original linker
// dropped that copy.
inline TPString8 &TFileLexerUTF8::Token::GetString() { return *(TPString8 *)&m_uValue.pString; }


// GCC writes out-of-line copies of every inline member of a class whose
// vtable is emitted here; the original linker discarded these, leaving their
// strings in .rodata.
inline TFileLexerUTF8::TokenType TFileLexerUTF8::Token::GetType() const { return m_eType; }
inline TINT TFileLexerUTF8::Token::GetLine() const { return m_iLine; }
inline void TFileLexerUTF8::SetOutputComments(TBOOL a_bOutputComments) { m_bOutputComments = a_bOutputComments; }
inline void TFileLexerUTF8::SetFlag(FLAG a_eFlag, TBOOL a_bSet) { m_oFlags.Set(a_eFlag, a_bSet); }
inline TFileLexerUTF8::ParseError &TFileLexerUTF8::ParseError::operator=(const ParseError &a_rOther)
{
    m_iLine = a_rOther.m_iLine;
    m_szError = a_rOther.m_szError;
    return *this;
}
inline TFileLexerUTF8::Token TFileLexerUTF8::GetLastToken() { return Token(m_oToken); }
inline TFileLexerUTF8::Emitter *TFileLexerUTF8::GetParseErrorEmitter() { return &m_oEmitter; }
inline void TFileLexerUTF8::ThrowError(const TCHAR *a_szError)
{
    ParseError oError;
    oError.m_iLine = m_iLine;
    oError.m_szError = a_szError;
    m_oEmitter.Throw(oError);
}
inline void TFileLexerUTF8::advance()
{
    m_iCharLookaheadBack = (m_iCharLookaheadBack + 1) & m_iCharLookaheadMask;
    m_piCharLookahead[m_iCharLookaheadFront] = m_pFile->GetCChar();
    m_iCharLookaheadFront = m_iCharLookaheadBack;
}
inline void TFileLexerUTF8::advance(TINT a_iDistance)
{
    m_iCharLookaheadBack = (m_iCharLookaheadBack + a_iDistance) & m_iCharLookaheadMask;
    fillLookAhead();
}
inline TINT TFileLexerUTF8::peek() { return m_piCharLookahead[m_iCharLookaheadBack]; }
inline TINT TFileLexerUTF8::peek(TINT a_iDistance)
{
    return m_piCharLookahead[(m_iCharLookaheadBack + a_iDistance) & m_iCharLookaheadMask];
}
inline TINT TFileLexerUTF8::RoundUpToPowerOfTwo(TINT a_iValue)
{
    TINT iResult = 1;
    while (iResult < a_iValue)
        iResult <<= 1;
    return iResult;
}

#endif
