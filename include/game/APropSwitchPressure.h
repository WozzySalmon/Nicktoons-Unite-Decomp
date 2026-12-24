#ifndef GAME_APROPSWITCHPRESSURE_H
#define GAME_APROPSWITCHPRESSURE_H

#include "game/APropSwitch.h"

class TPString8;
class ANamedAnimation;

// The pressure switch (0x1B0 bytes, alignment 16), in
// src/game/APropSwitchPressure.cpp. Slot 32 counts down a press, slot 11
// advances it, and slot 35 builds its two named animations. The names of
// the slots come from ANTWorldEntity.h; the other functions are named
// after their addresses.
class APropSwitchPressure : public APropSwitch {
    TDECLARE_CLASS();

public:
    APropSwitchPressure();
    virtual ~APropSwitchPressure();

    void PlayAnimationFromSamePoint(const TPString8 &a_rName);

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PostCreate();                    // slot 35
    virtual TBOOL CanInteract() { return TFALSE; } // slot 48

    ANamedAnimation *m_pPressAnimation1; // 0x190: the two named animations
    ANamedAnimation *m_pPressAnimation2; // 0x194
    TINT m_iPressState;          // 0x198: the press state
    TINT m_iUnk19C;          // 0x19C
    TFLOAT m_fPressTime;        // 0x1A0: the countdown
    TINT m_aUnk1A4[3];       // 0x1A4..0x1AF
};

#endif
