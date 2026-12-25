#ifndef GAME_APROPSWITCH_H
#define GAME_APROPSWITCH_H

#include "game/AWorldPropAnimated.h"

// A switch prop (0x190 bytes, alignment 16), in game/APropSwitch.cpp. The
// two slots it adds (84 and 85) are written after the static initialiser
// (inline).
class APropSwitch : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropSwitch();
    APropSwitch(const TPString8 &a_rName);
    virtual ~APropSwitch(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual TBOOL CanInteract(); // slot 48
    void UpdateGlow(TFLOAT a_fDeltaTime);
    void Press();

    // Slot 84: the countdown state. Slot 85 is tested before the model's
    // sound state is changed; the base class always returns 1.
    virtual void SetSwitchState(TINT a_iSwitched) { m_iSwitched = a_iSwitched; } // slot 84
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
