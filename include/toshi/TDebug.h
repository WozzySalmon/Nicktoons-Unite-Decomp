#ifndef TOSHI_TDEBUG_H
#define TOSHI_TDEBUG_H

#include "toshi/Defines.h"

// Formats into the shared 0x400-byte scratch buffer (g_szDebugScratch) and
// writes it to the debug output (OSReport). As OpenBarnyard's.
void TDebug_FinalPrintf(const TCHAR *a_szFormat, ...);

#endif
