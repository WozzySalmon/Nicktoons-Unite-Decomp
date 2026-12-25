#ifndef GAME_APPROPPRISMMAIN_H
#define GAME_APPROPPRISMMAIN_H

#include "game/AWorldPropStatic.h"
#include "game/AModelInstance.h"
#include "game/ALinearPair.h"
#include "toshi/TRef.h"

class AEntityParams;

// A static prism prop (0x150 bytes). Its two models ("tt_clprisin" and
// "tt_clprisfl") and two animated values drive a prism effect. The code is
// in src/game/APropPrismMain.cpp.
class APropPrismMain : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropPrismMain();
    virtual ~APropPrismMain(); // slot 1

    // The names are those of the shared slots in ANTWorldEntity.h: fncmp
    // pairs this unit's functions at slots 11, 34 and 35.
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35

    // Starts or stops the sound at 0x144 (an address name: the function at
    // fn_7F1351BC has no name in the game or in the Toshi decomps).
    void SetHumSound(TBOOL a_bEnable);

    TRef<AModelInstance> m_pModel110; // 0x110: "tt_clprisin"
    TRef<AModelInstance> m_pModel114; // 0x114: "tt_clprisfl"
    TFLOAT m_fSpinTime;            // 0x118
    ALinearPair m_oGlowScroll;      // 0x11C
    ALinearPair m_oBeamScroll;      // 0x130
    TINT m_iSound144;            // 0x144
    TUINT8 m_aUnk148[8];         // 0x148
};

#endif
