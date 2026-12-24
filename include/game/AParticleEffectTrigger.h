#ifndef GAME_APARTICLEEFFECTTRIGGER_H
#define GAME_APARTICLEEFFECTTRIGGER_H

#include "game/AAnimationBreakpointParticles.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ANTWorldEntity.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

// A world entity (0xF0 bytes, alignment 16) that starts a particle effect of
// the named "Type" at its position. Slot 34 reads its six properties;
// slot 11 counts a timer down and restarts the effect, slot 19 and slot 43
// start or stop it from outside. The effect handle at 0xD0 is the object
// AParticleSystemGeneric's stop function is called on.
class AParticleEffectTrigger : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    AParticleEffectTrigger();
    virtual ~AParticleEffectTrigger();

    void *StartEffect(); // returns the effect handle
    void StopEffect(); // stops m_pEffect

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    AParticleSystemGeneric *m_pEffect;      // 0xD0: the running effect
    TFLOAT m_fCountdown;                // 0xD4: the countdown
    TFLOAT m_fMinTime;              // 0xD8, "MinTime"
    TFLOAT m_fMaxTime;              // 0xDC, "MaxTime"
    TPString8 m_strType;            // 0xE0, "Type"
    TBOOL m_bStartOn;               // 0xE4, "StartOn"
    TBOOL m_bTriggerOnce;           // 0xE8, "TriggerOnce"
    TBOOL m_bCounting;                 // 0xEC: set while counting down
};

#endif
