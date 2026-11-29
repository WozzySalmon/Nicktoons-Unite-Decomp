#ifndef GAME_TUNK8019599C_H
#define GAME_TUNK8019599C_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_8019599C (its own unit
// is still the original's code). Only the members other units read so far.
class TUnk8019599CInner {
public:
    TUINT8 m_aUnk00[0x68]; // 0x0
    TFLOAT m_fUnk68;       // 0x68
};

class TUnk8019599C {
public:
    TUINT8 m_aUnk00[0x34];       // 0x0
    TUnk8019599CInner *m_pUnk34; // 0x34

    static TUnk8019599C *ms_pSingleton __asm__("lbl_8019599C");
};

#endif
