#ifndef GAME_ASHIELDJIMMY_H
#define GAME_ASHIELDJIMMY_H

#include "game/AShield.h"
#include "game/AJimmyShieldImpact.h"
#include "game/AShieldTurningEffect.h"

// Jimmy's shield (0x1B0 bytes, TClass parent AShield), the parent of
// AShieldCalamitous. The six slots that differ from AShield's are 1, 11, 14,
// 81, 82 and 83. The 0x10-byte effects at 0x180 are implicit members.
class AShieldJimmy : public AShield {
    TDECLARE_CLASS();

public:
    AShieldJimmy(void *a_pUnk, TFLOAT a_fUnk); // fn_7F1EE01C
    virtual ~AShieldJimmy(); // slot 1: fn_7F1EE124

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82
    virtual void OnShieldBroken(const TVector4 &a_rPosition, const TVector4 &a_rDirection); // slot 83

    AShieldTurningEffect m_aTurningEffects[3]; // 0x180, 0x190, 0x1A0
};

#endif
