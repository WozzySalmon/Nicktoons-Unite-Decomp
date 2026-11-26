#ifndef TOSHI_TUTIL_H
#define TOSHI_TUTIL_H

#include "toshi/Defines.h"

// Toshi's utility functions (names as in OpenBarnyard).
class TUtil {
public:
    static void *MemCopy(void *a_pDst, const void *a_pSrc, TUINT a_uiSize); // fn_7F2983EC, calls memcpy
};

#endif
