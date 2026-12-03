#ifndef GAME_ACONSOLEVAR_H
#define GAME_ACONSOLEVAR_H

#include "toshi/Defines.h"

// OpenToshi's AConsoleVar: a named setting. This build's object is 0x0C
// bytes: type (0 whole number, 1 float, 2 flag), value and name. The three
// constructors and the destructor are in game/AConsoleVar.cpp.
class AConsoleVar {
public:
    enum {
        TYPE_INT,
        TYPE_FLOAT,
        TYPE_BOOL,
    };

    AConsoleVar(const TCHAR *a_szName, TINT a_iValue);
    AConsoleVar(const TCHAR *a_szName, TFLOAT a_fValue);
    AConsoleVar(const TCHAR *a_szName, bool a_bValue);
    ~AConsoleVar();

    TBOOL GetBool() const { return m_bValue; }
    TINT GetInt() const { return m_iValue; }
    void SetInt(TINT a_iValue) { m_iValue = a_iValue; }

    TINT m_eType; // 0x00
    union {
        TINT m_iValue;
        TFLOAT m_fValue;
        TBOOL m_bValue;
    }; // 0x04
    const TCHAR *m_szName; // 0x08
};

#endif
