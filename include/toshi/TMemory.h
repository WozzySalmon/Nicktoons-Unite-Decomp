#ifndef TOSHI_TMEMORY_H
#define TOSHI_TMEMORY_H

#include "toshi/Defines.h"

// Toshi's allocator (fn_7F29D590): size, memory block (TNULL for the default
// block), source file and line (TNULL and -1 in the game's code).
extern "C" void *fn_7F29D590(TUINT a_uiSize, void *a_pMemBlock, const TCHAR *a_szFile, TINT a_iLine);

// The game replaces the global operator new; every `new` inlines this call.
inline void *operator new(TUINT a_uiSize)
{
    return fn_7F29D590(a_uiSize, TNULL, TNULL, -1);
}

#endif
