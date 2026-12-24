#ifndef GAME_APROPLEVER_H
#define GAME_APROPLEVER_H

#include "game/APropSwitch.h"

class ANamedAnimation;

// The pullable lever (0x1A0 bytes): a switch with a named animation played
// when it is pulled. The code is in src/game/APropLever.cpp.
class APropLever : public APropSwitch {
    TDECLARE_CLASS();

public:
    APropLever();
    virtual ~APropLever();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pUnk, TINT a_iKey, TVector4 *a_pOut); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual TINT HasGlow() { return 0; } // slot 85: fn_7F156AE8, inline

    // Builds the named animation from the model's set (fn_7F15686C).
    void CreateAnimations();

    ANamedAnimation *m_pLeverAnimation; // 0x190: the named animation
    TFLOAT m_fUnk194;        // 0x194
    TUINT8 m_aUnk198[0x8];   // 0x198..0x19F
};

#endif
