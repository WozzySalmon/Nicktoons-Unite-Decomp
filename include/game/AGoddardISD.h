#ifndef GAME_AGODDARDISD_H
#define GAME_AGODDARDISD_H
class AAIBehaviour;
class AAnimatableObject;
class AAnimationEvent;
class AAnimationBreakpoint;

#include "game/AEnemy.h"
#include "game/AShadowManager.h"

// Goddard as a boss enemy (0x500 bytes, 16-aligned). The schedule reaches
// its ANTCharEntity part at 0x10 and calls StopBeam.
class AGoddardISD : public AEnemy {
    TDECLARE_CLASS();

public:
    AGoddardISD();
    virtual ~AGoddardISD(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnDeath(); // slot 46
    virtual TINT CanBeFrozen(); // slot 56
    virtual void PossessedAttack(); // slot 113
    virtual void PossessedChargeAttack(TINT a_iPressed); // slot 114
    virtual TFLOAT GetChargeTime(); // slot 115
    virtual void StartHitCooldown(); // slot 121
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145
    virtual void Reset(TINT a_iOpaque); // slot 147

    // Direct calls into other units that the original makes with arguments.

    void SetHoverSound(TBOOL a_bOn);
    void UpdateAttack(TFLOAT a_fDeltaTime);
    void FireAtTarget();
    void TraceBeam(const TVector4 &a_rFrom, const TVector4 &a_rDirection, TVector4 &a_rOut);
    void StopBeam();
    void FireMissile(TINT a_iUnk);
    void SetImmuneShield(TINT a_iImmune);

    TINT m_iClawActive; // 0x400
    TINT m_iImmune; // 0x404
    TINT m_iBone408; // 0x408
    TINT m_iBone40C; // 0x40C
    TINT m_iBone410; // 0x410
    TINT m_iBone414; // 0x414
    TINT m_iBeamState; // 0x418
    TUINT8 m_aUnk41C[0x4]; // 0x41C
    TVector4 m_vLaserSweep; // 0x420
    ABeamEffect m_oLaser; // 0x430
    ANTWorldEntityAnimated *m_pModel4F0; // 0x4F0
    TINT m_iSound4F4; // 0x4F4
    TUINT8 m_aUnk4F8[0x8]; // 0x4F8..0x4FF
};


#endif
