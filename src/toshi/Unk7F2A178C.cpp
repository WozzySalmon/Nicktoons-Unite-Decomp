// Unit 0x7F2A178C-0x7F2A1950: the GameCube's versions of three Microsoft C
// library functions that Toshi's PC code calls (_wcsnicmp, _wcsicmp and
// _itoa: OpenBarnyard's T2String16::CompareNoCase and T2String8::IntToString
// call them). Their real names and linkage aren't known, so they keep their
// address names.

#include <new>
#include "toshi/Defines.h"

extern "C" TINT fn_80007FF0(TCHAR *a_szBuffer, const TCHAR *a_szFormat, ...); // sprintf

// A-Z to a-z; other characters stay as they are.
static inline TWCHAR ToLower16(TWCHAR a_wcChar)
{
    return (a_wcChar >= 'A' && a_wcChar <= 'Z') ? a_wcChar + ('a' - 'A') : a_wcChar;
}

// _wcsnicmp: compares at most a_uiCount characters without case. The first
// characters are compared twice (the pointers are only moved after the
// second read), which changes nothing in the result.
TINT fn_7F2A178C(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TUINT a_uiCount) __asm__("fn_7F2A178C");
TINT fn_7F2A178C(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TUINT a_uiCount)
{
    TWCHAR wcA = ToLower16(*a_wszA);
    TWCHAR wcB = ToLower16(*a_wszB);
    if (a_uiCount == 0)
        return 0;
    while (wcA == wcB && wcA != 0) {
        wcA = ToLower16(*a_wszA++);
        wcB = ToLower16(*a_wszB++);
        if (a_uiCount-- == 0)
            return 0;
    }
    return wcA - wcB;
}

// _wcsicmp: compares two strings without case.
TINT fn_7F2A183C(const TWCHAR *a_wszA, const TWCHAR *a_wszB) __asm__("fn_7F2A183C");
TINT fn_7F2A183C(const TWCHAR *a_wszA, const TWCHAR *a_wszB)
{
    TWCHAR wcA = ToLower16(*a_wszA);
    TWCHAR wcB = ToLower16(*a_wszB);
    while (wcA == wcB && wcA != 0) {
        wcA = ToLower16(*a_wszA++);
        wcB = ToLower16(*a_wszB++);
    }
    return wcA - wcB;
}

// _itoa: writes a_iValue into a_szBuffer in base 8, 10 or 16 (any other
// base leaves the buffer as it is) and returns a_szBuffer.
TCHAR *fn_7F2A18BC(TINT a_iValue, TCHAR *a_szBuffer, TINT a_iRadix) __asm__("fn_7F2A18BC");
TCHAR *fn_7F2A18BC(TINT a_iValue, TCHAR *a_szBuffer, TINT a_iRadix)
{
    switch (a_iRadix) {
    case 8:
        fn_80007FF0(a_szBuffer, "%o", a_iValue);
        break;
    case 10:
        fn_80007FF0(a_szBuffer, "%d", a_iValue);
        break;
    case 16:
        fn_80007FF0(a_szBuffer, "%x", a_iValue);
        break;
    }
    return a_szBuffer;
}
