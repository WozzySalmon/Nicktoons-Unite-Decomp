#ifndef GAME_AWALKER_H
#define GAME_AWALKER_H

#include "game/AEnemyBoss.h"
#include "game/AWalkerBehaviour.h"
#include "game/AWalkerShield.h"
#include "game/AWalkerShockwave.h"
#include "game/AWalkerGrabBeam.h"
#include "game/AWalkerChains.h"
#include "game/AParticleTrail.h"
#include "toshi/TVector4.h"

class AAIBehaviour;
class AAnimatableObject;
class AAnimationBreakpoint;
class AAnimationEvent;
class AAnimationBreakpointFrame;

// The walking boss (0xB20 bytes, align 16, TClass parent AEnemyBoss). It
// owns two shockwaves, a shield, a movement helper, an attack state block
// and a camera/search effect. Its main vtable is lbl_8006ABF0, the
// ATriggerUtil base's lbl_8006ABD0 and its TObject vtable lbl_8006B198.
// The code is in src/game/AWalker.cpp (was game/AWalker.cpp).
class AWalker : public AEnemyBoss {
    TDECLARE_CLASS();

public:
    AWalker();
    virtual ~AWalker(); // slot 1

    // Virtual slots, named after AEnemyBoss's / ANTWorldEntity's slot.
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnDeath(); // slot 46
    virtual void UpdateAttachments(); // slot 55
    virtual TBOOL UpdateSequenceAnimation(void *a_pUnk); // slot 76
    virtual void StartKnockback(TINT a_iKind, const TVector4 *a_pDirection); // slot 98 (inline)
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145 (inline)
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual void ApplyDamage(TINT a_iLifeChange, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition); // slot 150
    virtual void SetFrozen(TINT a_iFrozen); // slot 156

    // Helpers, all before the unit's static initialiser.
    void SetCaughtPlayer(TINT a_iPlayerCaught, TINT a_iCaughtPlayer);
    void UpdatePhase(TFLOAT a_fDeltaTime);
    void SetPhase(TINT a_iState);
    void GrabPlayerInHand();
    void PickFarthestPoint();
    void SummonMinions();
    void FindPoints();

    AWalkerShockwave m_aShockwaves[2];       // 0x410
    AWalkerGrabBeam m_oGrabBeam;                  // 0x6F0
    AWalkerChains m_oChains;                  // 0x780
    AWalkerShield m_oShield890;              // 0x890
    TINT m_iPlayerCaught;                          // 0xA50
    TINT m_iAttacking;                          // 0xA54
    TINT m_iRightFootBone;                         // 0xA58: "c_r_foot"
    TINT m_iLeftFingerBone;                         // 0xA5C: "c_l_finger0"
    TINT m_iRightFingerBone;                         // 0xA60: "c_r_finger0"
    TINT m_iLeftHandBone;                         // 0xA64: "c_l_hand"
    TINT m_iHeadBone;                         // 0xA68: "c_head"
    TINT m_iHitCount;                          // 0xA6C
    TINT m_iDamageLeft;                          // 0xA70
    TINT m_iCurrentPoint;                          // 0xA74: the current point index
    TFLOAT m_fPhaseTime;                        // 0xA78
    TFLOAT m_fFidgetTime;                        // 0xA7C
    TVector4 m_vStepDirection;                      // 0xA80
    TINT m_iCaughtPlayer;                          // 0xA90
    ANTWorldEntity *m_pRoofPoint;            // 0xA94
    ANTWorldEntity *m_apGhostPoints[4];        // 0xA98: the ghost-point names
    ANTWorldEntity *m_apWalkPoints[4];         // 0xAA8: the four points
    TINT m_aiPointsVisited[4];                     // 0xAB8: one flag per point
    TINT m_iPhase;                        // 0xAC8
    TUINT8 m_aUnkACC[0x4];                   // 0xACC..0xACF
    AParticleTrail m_oTrail;                  // 0xAD0..0xB13: the effect block
    TUINT8 m_aUnkB14[0xC];                   // 0xB14..0xB1F
};

// The original's inline virtual functions, emitted after its static
// initialiser in this order.
inline TINT AWalker::GetEnemyType() { return 0x12; }
inline void AWalker::StartKnockback(TINT /*a_iUnk*/, const TVector4 * /*a_pUnk*/) { static_cast<ANTCharEntity *>(this)->StartKnockback1(); }

#endif
