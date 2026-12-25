#ifndef GAME_APOPPERDATA_H
#define GAME_APOPPERDATA_H

#include "toshi/Defines.h"

// The object whose pointer is at g_pPopperData (a table of attack ranges, to
// judge by APopperBehaviour's slot 14 and AProjectilePopperMine). Only the
// fields read here are declared.
class TUnk80195B70Inner {
public:
    union {
        TINT m_iUnk0;     // 0x0
        TFLOAT m_fUnk0;   // 0x0
    };
    TFLOAT m_fUnk4;       // 0x4
    TFLOAT m_fUnk8;       // 0x8
    TFLOAT m_fDroppedMineRange;       // 0xC: projectile speeds
    TFLOAT m_fMineRadius;      // 0x10: the mine's search radius
    TFLOAT m_fMineThrowSpeed;      // 0x14
    TFLOAT m_fUnk18;      // 0x18
    TFLOAT m_fUnk1C;      // 0x1C
    TFLOAT m_fMineGravity;      // 0x20: the mine's roll speed
    TFLOAT m_fUnk24;      // 0x24
};

class APopperData {
public:
    TUnk80195B70Inner *m_pTuning; // 0x0
    TUnk80195B70Inner *m_pRanges; // 0x4

    static APopperData *ms_pSingleton __asm__("g_pPopperData");
};

#endif
