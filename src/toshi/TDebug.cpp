// Unit 0x7F28E518-0x7F28E5DC (split from toshi/TDebug.cpp): Toshi's
// debug print, as in OpenBarnyard (TDebug_FinalPrintf).

#include <new>
#include <stdarg.h>
#include "toshi/TDebug.h"
#include "dolphin/os.h"

// SN's C library and Nintendo's SDK (main.dol): vsprintf and OSReport.
extern "C" TINT fn_800091F8(TCHAR *a_szBuffer, const TCHAR *a_szFormat, va_list a_vArgs);

// The scratch buffer (OpenBarnyard's TDebug_ScratchMem); TString16 uses it too.
TCHAR TDebug::ms_szScratchMem[0x400];

void TDebug_FinalPrintf(const TCHAR *a_szFormat, ...)
{
    TCHAR *pBuffer = TDebug::ms_szScratchMem;
    va_list vArgs;
    va_start(vArgs, a_szFormat);
    fn_800091F8(pBuffer, a_szFormat, vArgs);
    OSReport("%s", pBuffer);
}
