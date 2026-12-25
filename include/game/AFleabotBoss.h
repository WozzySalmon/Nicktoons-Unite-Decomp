#ifndef GAME_AFLEABOTBOSS_H
#define GAME_AFLEABOTBOSS_H

#include "game/AEnemyBoss.h"
#include "game/AFleabotShockwave.h"
#include "game/AGroundParticle.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"

class AAIBehaviour;
class AAnimatableObject;
class AAnimationBreakpoint;
class AAnimationEvent;
class AFleabotBossBehaviour;
class AFleabotBossSchedule;
class AProjectileFleabotBossBomb;
class ADizzyStars;
class ANTWorldEntity;
class TPString8;
class TUnk7F0BF9E4;
class TPString8Static;
class TVector4;

// The fleabot boss (0x5B0 bytes), whose unit is game/AFleabotBoss.cpp. Its
// enemy part is at 0 (TObject at 0x28). From 0x410 it keeps the action and
// animation phase, a pair of leg controllers at 0x450, the projectile it has
// in flight, five waypoint entities and a particle helper at 0x530.
class AFleabotBoss : public AEnemyBoss {
    TDECLARE_CLASS();

public:
    AFleabotBoss();
    virtual ~AFleabotBoss();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual void OnDeath(); // slot 46
    virtual void StartKnockback(TINT a_iKind, const TVector4 *a_pDirection); // slot 98
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145
    virtual void NotifyRemoved(); // slot 146
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual void ApplyDamage(TINT a_iLifeChange, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition); // slot 150

    // Non-virtual helpers.
    void FindWaypoints();
    TVector4 GetWantedPosition();
    TVector4 GetWantedFacing();
    void CheckPhase(TFLOAT a_fDeltaTime);
    void SetPhase(TINT a_iState);
    void UpdateLaserSweep(TFLOAT a_fDeltaTime);
    void SpawnMinions();
    void RemoveLaser();

    // Inline; the linker dropped the unit's out-of-line copy.
    TINT GetPhase() const TSTRIPPED;

    TINT m_iPhase;      // 0x410
    TINT m_iShakeStep;      // 0x414
    TINT m_iStateAnimationPlaying;      // 0x418
    TINT m_iRecharging;      // 0x41C
    TINT m_iRightFootBone;      // 0x420
    TINT m_iMainBone;      // 0x424
    TINT m_iHitsSinceLanding;      // 0x428
    TINT m_iDamageLeft;      // 0x42C
    TINT m_iWaypoint;      // 0x430
    TFLOAT m_fPhaseTime;    // 0x434
    TFLOAT m_fBombHoldTime;    // 0x438
    TFLOAT m_fIdleDelay;    // 0x43C
    TFLOAT m_fShakeTime;    // 0x440
    TFLOAT m_fJumpTime;    // 0x444
    TFLOAT m_fHealTimer;    // 0x448
    TFLOAT m_fShakeStepTime;    // 0x44C
    AFleabotShockwave m_aLegs[2]; // 0x450, 0x4B0
    AProjectileFleabotBossBomb *m_pBomb; // 0x510
    ANTWorldEntity *m_apWaypoints[5]; // 0x514..0x527
    ANTWorldEntity *m_apHomeWaypoints[2];    // 0x528, 0x52C
    AGroundParticle m_oGroundParticle; // 0x530
    TRef<AModelInstance> m_oChargeUpEffect; // 0x5A0
    TRef<AModelInstance> m_pImpactModel; // 0x5A4
    TINT m_iChargeUpBone;          // 0x5A8
    TINT m_iOriginBone;          // 0x5AC
};

inline TINT AFleabotBoss::GetPhase() const { return m_iPhase; }

#endif
