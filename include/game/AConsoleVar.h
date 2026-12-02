#ifndef GAME_ACONSOLEVAR_H
#define GAME_ACONSOLEVAR_H

#include "toshi/Defines.h"

// OpenToshi's AConsoleVar. This build's object is 0x0C bytes: type, value
// and name. Its constructor and destructor are fn_7F24587C/fn_7F245894.
class AConsoleVar {
public:
    AConsoleVar(const TCHAR *a_szName, TINT a_iValue) __asm__("fn_7F24587C");
    AConsoleVar(const TCHAR *a_szName, TFLOAT a_fValue) __asm__("fn_7F24584C");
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
