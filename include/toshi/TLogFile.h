#ifndef TOSHI_TLOGFILE_H
#define TOSHI_TLOGFILE_H

#include "toshi/Defines.h"

// Toshi's log file (as in OpenBarnyard), declared with only what TUtil
// uses. The code is in game/Unk7F28ED54.cpp.
class TLogFile {
public:
    ~TLogFile(); // fn_7F28F0F4: Close, then free

    // Writes the type counts ("%s count = %d\n") and closes the file.
    void Close(); // fn_7F28F134
    // Writes one line: a_iType, the application and directory names, then
    // the formatted text.
    void Log(TINT a_iType, const TCHAR *a_szApp, const TCHAR *a_szDir, const TCHAR *a_szFormat, ...) __asm__("fn_7F28F2B0");
};

#endif
