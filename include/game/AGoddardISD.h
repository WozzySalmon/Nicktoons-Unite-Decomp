#ifndef GAME_AGODDARDISD_H
#define GAME_AGODDARDISD_H
class AAnimationBreakpoint;

#include "game/AEnemy.h"
#include "game/AShadowManagerView.h"

// Goddard as a boss enemy (0x500 bytes, 16-aligned). The schedule reaches
// its ANTCharEntity part at 0x10 and calls StopBeam.
class AGoddardISD : public AEnemy {
    TDECLARE_CLASS();

public:
    AGoddardISD();
    virtual ~AGoddardISD(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pUnk, TINT a_iState, TVector4 *a_pOut); // slot 33
    virtual void OnDeath(); // slot 46
    virtual TINT CanBeFrozen(); // slot 56
    virtual void PossessedAttack(); // slot 113
    virtual void PossessedChargeAttack(TINT a_iUnk); // slot 114
    virtual TFLOAT GetChargeTime(); // slot 115
    virtual void StartHitCooldown(); // slot 121
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual void *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145
    virtual void Reset(TINT a_iUnk); // slot 147

    // Direct calls into other units that the original makes with arguments.

    void SetHoverSound(TBOOL a_bOn);
    void UpdateAttack(TFLOAT a_fDeltaTime);
    void FireAtTarget();
    void TraceBeam(const TVector4 &a_rFrom, const TVector4 &a_rDirection, TVector4 &a_rOut);
    void StopBeam();
    void FireMissile(TINT a_iUnk);
    void SetImmuneShield(TINT a_iUnk);
    // Inline: the copy reads the vector from its frame slot (UpdateAttack).
    void SetUnk4D0(const TVector4 &a_rVec) TSTRIPPED;

    TINT m_iClawActive; // 0x400
    TINT m_iImmune; // 0x404
    TINT m_iBone408; // 0x408
    TINT m_iBone40C; // 0x40C
    TINT m_iBone410; // 0x410
    TINT m_iBone414; // 0x414
    TINT m_iBeamState; // 0x418
    TUINT8 m_aUnk41C[0x4]; // 0x41C
    TVector4 m_vLaserSweep; // 0x420
    AShadowManagerView m_oLaser; // 0x430..0x4CF
    TVector4 m_vUnk4D0; // 0x4D0
    TUINT8 m_aUnk4E0[0x10]; // 0x4E0..0x4EF
    ANTWorldEntityAnimated *m_pModel4F0; // 0x4F0
    TINT m_iSound4F4; // 0x4F4
    TUINT8 m_aUnk4F8[0x8]; // 0x4F8..0x4FF
};

inline void AGoddardISD::SetUnk4D0(const TVector4 &a_rVec) { m_vUnk4D0 = a_rVec; }

#endif
