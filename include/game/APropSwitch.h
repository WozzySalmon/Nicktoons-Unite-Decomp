#ifndef GAME_APROPSWITCH_H
#define GAME_APROPSWITCH_H

#include "game/AWorldPropAnimated.h"

// A switch prop (0x190 bytes, alignment 16), in game/APropSwitch.cpp. The
// two slots it adds (84 and 85) are written after the static initialiser
// (inline).
class APropSwitch : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropSwitch(); // fn_7F156BE0
    APropSwitch(const TPString8 &a_rName); // fn_7F156C5C
    virtual ~APropSwitch(); // slot 1: fn_7F156CEC

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11: fn_7F156E9C
    virtual void PreRenderUpdate(); // slot 22: fn_7F157188
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33: fn_7F1571A8
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34: fn_7F156D34
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43: fn_7F156E90
    virtual TBOOL CanInteract(); // slot 48: fn_7F156E48
    void UpdateGlow(TFLOAT a_fDeltaTime); // fn_7F156F48
    void Press(); // fn_7F1571D0

    // Slot 84: the countdown state. Slot 85 is tested before the model's
    // sound state is changed; the base class always returns 1.
    virtual void SetSwitchState(TINT a_iUnk) { m_iSwitched = a_iUnk; } // slot 84
    virtual TINT HasGlow() { return 1; } // slot 85

    TINT m_iSwitched;   // 0x170
    TINT m_iTriggerOnce;   // 0x174
    TFLOAT m_fDelay; // 0x178
    TFLOAT m_fDelayLeft; // 0x17C
    TFLOAT m_fUseDelay; // 0x180
    TFLOAT m_fBlinkTime; // 0x184
    TINT m_iBlinkOn;   // 0x188
    TINT m_iActivated;   // 0x18C
};

#endif
