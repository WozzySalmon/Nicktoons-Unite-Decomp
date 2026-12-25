#ifndef GAME_ACROCKER_H
#define GAME_ACROCKER_H

#include "game/AEnemyBoss.h"
#include "game/AModelInstance.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AWanderingOffset.h"
#include "game/ALinearPair.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

class AAIBehaviour;
class AAnimatableObject;
class AAnimationEvent;
class AAnimationBreakpoint;
class ACrockerBehaviour;
class ACrockerSchedule;
class APlayerEntity;
class AHoverOffset;
class ACrockerWaypoints;
class AWaypointSearch;

// A boss with a wand, whose stages switch between power drain, rapid
// missiles, toy blasts and grunt spawning. It is 0x690 bytes, aligned to 16,
// and its parent is AEnemyBoss. Its vtable is _vt.8ACrocker.7TObject, its main table
// _vt.8ACrocker and its ATriggerUtil table _vt.8ACrocker.12ATriggerUtil. The code is in
// src/game/ACrocker.cpp (was game/ACrocker.cpp).
class ASSeq;

class ACrocker : public AEnemyBoss {
    TDECLARE_CLASS();

public:
    ACrocker();
    virtual ~ACrocker(); // slot 1

    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual TBOOL UpdateSeqCommand(TINT a_iType, void *a_pCommand, TFLOAT a_fDeltaTime); // slot 7
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void PreRenderUpdate(); // slot 22
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual TVector4 GetCentre(); // slot 29
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void PostCreate(); // slot 35
    virtual void UpdateAttachments(); // slot 55
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual void UpdateFacing(TFLOAT a_fDeltaTime); // slot 144
    virtual TINT GetEnemyType() { return 0x18; } // slot 145

    // Non-virtual helpers.
    void Unk7F10CDF8();
    void Unk7F10CEA4();
    static void UpdateAttachmentsCallback(void *a_pArg);
    void Unk7F10D0BC();
    void Unk7F10D0FC(TBOOL a_bOn);
    ACrockerBehaviour *Unk7F10D1C4();
    void Unk7F10D23C();
    void Unk7F10D3A4(TINT a_iUnk1, void *a_pUnk, TINT a_iUnk2);
    void Unk7F10E3CC();
    APlayerEntity *FindClosestFreePlayer(); // the closest player not yet targeted
    void CheckStageComplete();
    void UpdateHover(TFLOAT a_fDeltaTime);
    void StartWandEffect(TINT a_iEffect);
    void UpdateWandEffect();
    void StopWandEffect();
    void RestoreLife();
    void FindStageValves(TINT *a_pCount, ANTWorldEntity **a_pEntities) const;
    void SetStageValves(TINT a_iStageValves);
    TBOOL HasReachedHeight() const;
    TBOOL IsAtRechargePoint() const;
    void GetRechargePoint(TVector4 &a_rOut) const;
    void PickStrafeLine(TVector4 &a_rOut1, TVector4 &a_rOut2);
    void FireMissile(TINT a_iHand);
    void MoveToWaypoint();
    void MoveBelowRechargePoint();
    TBOOL IsAtStrafeEnd() const;
    TBOOL IsStrafeDone() const;
    void SetStageTime(TFLOAT a_fValue);
    TBOOL IsStageTimeUp() const;
    void UpdateRechargeEffect(TFLOAT a_fDeltaTime);
    void UpdateShieldEffects();
    void SetHoverSound(TBOOL a_bOn);
    void StartNextStage();
    void Unk7F111010();

    TINT m_iStage;                        // 0x410: stage
    TINT m_iAction;                        // 0x414: action
    TINT m_iLeftHandBone;                        // 0x418: left-hand bone
    TINT m_iRightHandBone;                        // 0x41C: right-hand bone
    TINT m_iLeftWandBone;                        // 0x420: left wand bone
    TINT m_iRightWandBone;                        // 0x424: right wand bone
    TINT m_iMissileBone;                        // 0x428: the wand's missile locator bone
    TINT m_iUnk42C;                        // 0x42C
    TUINT8 m_aUnk430[0x10];                // 0x430..0x43F
    TINT m_aiPlayerSlots[3];                    // 0x440..0x44B: player slots
    TINT m_iUnk44C;                        // 0x44C: -1 at first
    TINT m_iNumSpawns;                        // 0x450: spawn counts
    TINT m_iUnk454;
    TINT m_iUnk458;
    TUINT8 m_aUnk45C[0x4];
    // 0x460..0x54F: the spawn points of each stage (5, 5 and 4 are used).
    // The constructor's empty 3x5 loop is this array's TVector4 constructor.
    TVector4 m_aavSpawnPoints[3][5];
    TFLOAT m_fFlySpeed;                      // 0x550
    AParticleSystemGeneric *m_pEffect;            // 0x554: the active effect
    TINT m_iEffectKind;                        // 0x558: its kind
    TRef<AModelInstance> m_oWand560;       // 0x55C: wand model
    TRef<AModelInstance> m_oWand55C;       // 0x560: wand model
    TRef<AModelInstance> m_oRecharge564;   // 0x564: recharge effect model
    TFLOAT m_fRechargeTime;                      // 0x568
    TINT m_iPelvisBone;                        // 0x56C: pelvis bone
    ALinearPair m_oRechargeFade;                // 0x570
    TINT m_iRightFootBone;                        // 0x584: right-foot bone
    TINT m_iLeftFootBone;                        // 0x588: left-foot bone
    AParticleSystemGeneric *m_pShieldEffectA;            // 0x58C: shield effect
    AParticleSystemGeneric *m_pShieldEffectB;            // 0x590: shield effect
    TUINT8 m_aUnk594[0xC];                // 0x594..0x5AF
    TVector4 m_vFallTarget;                    // 0x5A0
    AWanderingOffset m_oWanderOffset;                // 0x5B0
    TUINT8 m_aUnk5F4[0xC];                 // 0x5F4..0x5FF
    TVector4 m_vFallVelocity;                    // 0x600
    TVector4 m_vAimPoint;                    // 0x610: aim point
    TVector4 m_vAimDirection;                    // 0x620: aim direction
    TBOOL m_bVulnerable;                       // 0x630
    TINT m_iUnk634;                        // 0x634
    TINT m_iStageComplete;                        // 0x638
    TFLOAT m_fTargetHeight;                      // 0x63C
    TVector4 m_vStrafePoint;                    // 0x640: strafe point
    TVector4 m_vStrafeDirection;                    // 0x650: strafe direction
    TFLOAT m_fStrafeDistance;                      // 0x660
    TINT m_iStrafeStarted;                        // 0x664
    TBOOL m_bFacingLocked;                       // 0x668
    TFLOAT m_fStageTime;                      // 0x66C
    TFLOAT m_fStrafeSpeed;                      // 0x670
    AHoverOffset *m_pHover;               // 0x674
    ACrockerWaypoints *m_pWaypoints;               // 0x678: waypoint records
    AWaypointSearch *m_pWaypointSearch;               // 0x67C: the waypoint chooser
    TINT m_iSoundCue;                        // 0x680: sound
    TUINT8 m_aUnk684[0xC];                 // 0x684..0x68F

};

// The time limit of the stage-1 pattern: 11.5 at stage 2, else 8.5 (defined
// in ACrocker's unit, used by ACrockerSchedule).
TFLOAT GetStageHeight(const ACrocker *a_pBoss);

#endif
