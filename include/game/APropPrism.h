#ifndef GAME_APROPRISM_H
#define GAME_APROPRISM_H

#include "game/AWorldPropStatic.h"
#include "game/AModelInstance.h"
#include "game/ALinearPair.h"
#include "toshi/TRef.h"

class AEntityParams;

// A static prism prop (0x180 bytes). The "PrismType" property names the
// eleven prism models and the beam model, built from "<type>prism",
// "tt_<type>beam" and "tt_<type>on". The prisms turn on when the player is
// close and off again when it moves away. Its code is in
// src/game/APropPrism.cpp.
class APropPrism : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropPrism();
    virtual ~APropPrism();

    virtual void Tick(TFLOAT a_fDeltaTime);     // slot 11
    virtual TINT IsVisible();                        // slot 17
    virtual void PreRenderUpdate();                        // slot 22
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate();                        // slot 35
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    void SetHumSound(TINT a_iUnk);
    void Activate();

    TRef<AModelInstance> m_apBeams[11]; // 0x110
    TRef<AModelInstance> m_pOnModel;      // 0x13C
    TFLOAT m_fSpinTime;                      // 0x140
    TFLOAT m_fActivateTime;                      // 0x144
    ALinearPair m_oBeamScroll;                // 0x148
    ALinearPair m_oGlowScroll;                // 0x15C
    TINT m_iActive;                        // 0x170
    TINT m_iSound;                        // 0x174: sound
    TUINT8 m_aUnk178[8];                   // 0x178..0x17F
};

#endif
