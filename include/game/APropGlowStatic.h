#ifndef GAME_APPROPGLOWSTATIC_H
#define GAME_APPROPGLOWSTATIC_H

#include "game/AWorldPropStatic.h"
#include "game/AGlowController.h"

class AEntityParams;

// A world prop whose glow fades in and out over time (0x130 bytes). The
// "MinGlow", "MaxGlow" and "GlowChangeAcc" properties set the glow's range
// and its rate of change; the prop's brightness is written to the object at
// 0x20. The code is in src/game/APropGlowStatic.cpp.
class APropGlowStatic : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropGlowStatic();
    virtual ~APropGlowStatic();

    // Virtual slots 34 and 11 of AWorldPropStatic (addresses' names from
    // include/game/ANTWorldEntity.h).
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void Tick(TFLOAT a_fDelta);

    static TFLOAT UnkStripped() TSTRIPPED;

    AGlowController m_oGlowController; // 0x110
    TFLOAT m_fMeanGlow;       // 0x128
    TUINT8 m_aUnk12C[4];    // 0x12C
};

#endif
