#ifndef GAME_APROPTRIGGERANIMATION_H
#define GAME_APROPTRIGGERANIMATION_H

#include "game/APropTrigger.h"
#include "game/AEntityParams.h"
#include "toshi/TPString8.h"

// APropTrigger that plays an animation on the first prop in its trigger list
// (include/game/APropTrigger.h is a placeholder for the still undecompiled
// parent). Its own data starts at 0x100, after the parent's 0x100 bytes.
class APropTriggerAnimation : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropTriggerAnimation();
    virtual ~APropTriggerAnimation();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2

    TPString8 m_strAnimationName; // 0x100
    TFLOAT m_fSpeed;              // 0x104
    TINT m_iLoop;              // 0x108
    TINT m_iTriggerOnce;              // 0x10C
    TINT m_iPlaying;              // 0x110
    TFLOAT m_fTimeLeft;            // 0x114
    TFLOAT m_fDelay;            // 0x118
    TFLOAT m_fDelayTime;            // 0x11C
    TINT m_iState120;            // 0x120
    TUINT8 m_aUnk124[0xC];       // 0x124..0x12F
};

#endif
