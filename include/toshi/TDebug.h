#ifndef TOSHI_TDEBUG_H
#define TOSHI_TDEBUG_H

#include "toshi/Defines.h"

// Formats into the shared 0x400-byte scratch buffer (lbl_801759E0) and
// writes it to the debug output (OSReport). As OpenBarnyard's.
void TDebug_FinalPrintf(const TCHAR *a_szFormat, ...);

#endif
