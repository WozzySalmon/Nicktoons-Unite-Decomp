#ifndef TOSHI_TFILELEXERUTF8_H
#define TOSHI_TFILELEXERUTF8_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"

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

// The lexer of the .gui files (OpenBarnyard's File/TFileLexerUTF8.h). Only
// the parts the property blocks use are declared. The functions keep their
// addresses: the lexer itself isn't decompiled yet.
class TFileLexerUTF8 {
public:
    class Token {
    public:
        Token() : m_eType(TFileLexer::TOKEN_EOF), m_iLine(0) {}
        // OpenBarnyard's Token destructor: identifiers, strings, comments
        // and #include names hold a pooled string. Written out here because
        // ProDG emits a call for a helper function even at -O2.
        ~Token()
        {
            if (m_eType == TFileLexer::TOKEN_IDENT || m_eType == TFileLexer::TOKEN_STRING ||
                m_eType == TFileLexer::TOKEN_COMMENT || m_eType == TFileLexer::TOKEN_INCLUDE)
                ((TPString8 *)&m_uValue)->~TPString8();
        }

        TFileLexer::TOKEN GetType() const { return m_eType; }

        TFileLexer::TOKEN m_eType; // 0x0
        TINT m_iLine;              // 0x4
        union {
            TINT m_iValue;
            TFLOAT m_fValue;
            TPooledString8 *m_pString;
        } m_uValue; // 0x8
    };

    // The lookahead function fills in a token through its first argument.
    // Declaring it as a static member with that argument gives the same call
    // as the game's, with no hidden result object, and lets a named Token be
    // constructed (and destroyed) by the caller.
    struct TokenTypeResult {
        TFileLexer::TOKEN m_eType;
        TUINT8 m_aPadding[8];
    };
    static void Unk7F2B6FAC(void *a_pResult, TFileLexerUTF8 *a_pLexer, TINT a_iDistance)
        __asm__("fn_7F2B6FAC");

    TBOOL Expect(TFileLexer::TOKEN a_eType) __asm__("fn_7F2B6DEC");
    Token GetNextToken() __asm__("fn_7F2B70E0");
    Token PeekNextToken(TINT a_iDistance) __asm__("fn_7F2B6FAC");
};

#endif
