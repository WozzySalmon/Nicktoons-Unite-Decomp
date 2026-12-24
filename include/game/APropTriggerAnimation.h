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

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2

    TPString8 m_strAnimationName; // 0x100
    TFLOAT m_fSpeed;              // 0x104
    TINT m_iUnk108;              // 0x108
    TINT m_iUnk10C;              // 0x10C
    TINT m_iUnk110;              // 0x110
    TFLOAT m_fUnk114;            // 0x114
    TFLOAT m_fUnk118;            // 0x118
    TFLOAT m_fUnk11C;            // 0x11C
    TINT m_iState120;            // 0x120
    TUINT8 m_aUnk124[0xC];       // 0x124..0x12F
};

#endif
