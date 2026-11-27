#ifndef TOSHI_TMUTEX_H
#define TOSHI_TMUTEX_H

#include "toshi/Defines.h"

// Toshi's mutex (names as in OpenBarnyard). On the GameCube it holds an
// OSMutex (0x18 bytes). Its functions are in toshi/TString.cpp's unit.
class TMutex {
public:
    TBOOL Create() __asm__("fn_7F2A1038");                // OSInitMutex
    TBOOL Destroy() __asm__("fn_7F2A105C");               // returns TTRUE
    TBOOL Lock(TUINT a_uiFlags = 0) __asm__("fn_7F2A1064"); // bit 0: OSTryLockMutex
    TBOOL Unlock() __asm__("fn_7F2A10A8");

    TUINT m_oMutex[0x18 / 4]; // OSMutex
};

// Locks a mutex for as long as it lives (as in OpenBarnyard). The constructor
// and destructor are inline; Create and Destroy are out of line
// (game/Unk7F296B00.cpp). Create isn't the constructor: it returns Lock()'s
// result, not `this`, and Destroy is called without an in-charge flag.
class TMutexLock {
public:
    TMutexLock(TMutex *a_pMutex) { Create(a_pMutex); }
    ~TMutexLock() { Destroy(); }

    TBOOL Create(TMutex *a_pMutex);
    void Destroy();

    TMutex *m_pMutex;
};

#endif
