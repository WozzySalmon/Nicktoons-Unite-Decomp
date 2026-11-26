#ifndef TOSHI_TSTRINGMANAGER_H
#define TOSHI_TSTRINGMANAGER_H

#include "toshi/Defines.h"

// Toshi's string helpers. Names as in OpenBarnyard.
class TStringManager {
public:
    // strcmp, or strncmp when a_iLength isn't -1.
    static TINT String8Compare(const TCHAR *a_szA, const TCHAR *a_szB, TINT a_iLength = -1); // fn_7F295FF8
    static TINT String8ToInt(const TCHAR *a_szString); // fn_7F2961E4
};

#endif
