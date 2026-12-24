#ifndef GAME_APROPCALAMITOUSBARRIER_H
#define GAME_APROPCALAMITOUSBARRIER_H

#include "game/AWorldPropAnimated.h"
#include "game/AModelInstance.h"
#include "game/ALinearPair.h"
#include "toshi/TRef.h"

class AEntityParams;

// A world prop that hides the player behind three animated, fading models
// (0x1F0 bytes, 16-aligned). Its code is in
// src/game/APropCalamitousBarrier.cpp.
class APropCalamitousBarrier : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropCalamitousBarrier();
    virtual ~APropCalamitousBarrier(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    TINT m_iBarrierState;             // 0x170: 0 idle, 1 fading, 2 opened
    TFLOAT m_fFadeTime;           // 0x174: time in the fade
    TFLOAT m_fFadeCycleTime;           // 0x178: "FadeCycleTime"
    TFLOAT m_fCycleTime;           // 0x17C: accumulated UV scroll time
    TFLOAT m_fAlphaRangeMin;           // 0x180: "AlphaRangeMin"
    TFLOAT m_fAlphaRangeMax;           // 0x184: "AlphaRangeMax"
    ALinearPair m_oScroll;     // 0x188: the first model's UV scroll
    TRef<AModelInstance> m_aModels19C[3]; // 0x19C..0x1AF
    ALinearPair m_aScrolls[3];  // 0x1A8..0x1E3: the other models' UV scroll
    TUINT8 m_aUnk1E4[0xC];      // 0x1E4: unknown (CreateTObject allocates 0x1F0)
};

#endif
