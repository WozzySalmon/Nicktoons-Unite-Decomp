#ifndef GAME_TUNK80195B70_H
#define GAME_TUNK80195B70_H

#include "toshi/Defines.h"

// The object whose pointer is at lbl_80195B70 (a table of attack ranges, to
// judge by APopperBehaviour's slot 14 and AProjectilePopperMine). Only the
// fields read here are declared.
class TUnk80195B70Inner {
public:
    TFLOAT m_fUnk0;       // 0x0
    TFLOAT m_fUnk4;       // 0x4
    TFLOAT m_fUnk8;       // 0x8
    TFLOAT m_fUnkC;       // 0xC: projectile speeds
    TFLOAT m_fUnk10;      // 0x10: the mine's search radius
    TUINT8 m_aUnk14[0xC]; // 0x14..0x1F
    TFLOAT m_fUnk20;      // 0x20: the mine's roll speed
    TFLOAT m_fUnk24;      // 0x24
};

class TUnk80195B70 {
public:
    TUnk80195B70Inner *m_pUnk0; // 0x0
    TUnk80195B70Inner *m_pUnk4; // 0x4

    static TUnk80195B70 *ms_pSingleton __asm__("lbl_80195B70");
};

#endif
