#ifndef TOSHI_TSTRINGMANAGER_H
#define TOSHI_TSTRINGMANAGER_H

#include "toshi/Defines.h"

// Toshi's string helpers. Names as in OpenBarnyard.
class TStringManager {
public:
    // strcmp, or strncmp when a_iLength isn't -1.
    static TINT String8Compare(const TCHAR *a_szA, const TCHAR *a_szB, TINT a_iLength = -1); // fn_7F295FC8
    // stricmp, or strnicmp when a_iLength isn't -1 (case-insensitive).
    static TINT String8CompareNoCase(const TCHAR *a_szA, const TCHAR *a_szB, TINT a_iLength = -1); // fn_7F295FF8
    static TINT String8ToInt(const TCHAR *a_szString); // fn_7F2961E4
    // strcpy, or strncpy when a_iLength isn't -1.
    static TCHAR *String8Copy(TCHAR *a_szDst, const TCHAR *a_szSrc, TINT a_iLength = -1); // fn_7F296028
    static TINT String8Length(const TCHAR *a_szString); // fn_7F296058, strlen
    static TINT String16Length(const TWCHAR *a_wszString); // fn_7F296334, 0 for TNULL
    // Copies a_iLength characters, keeping the low byte of each.
    static TCHAR *StringUnicodeToChar(TCHAR *a_szDst, const TWCHAR *a_wszSrc, TINT a_iLength); // fn_7F29656C
};

#endif
