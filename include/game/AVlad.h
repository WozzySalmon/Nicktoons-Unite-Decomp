#ifndef GAME_AVLAD_H
#define GAME_AVLAD_H

#include "game/AEnemyBoss.h"
#include "game/ATwinParticleEffect.h"
#include "game/AVladFistAttack.h"
#include "game/ADizzyStars.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"

class AAIBehaviour;
class AAnimatableObject;
class AAnimationEvent;
class AAnimationBreakpoint;
class AAnimationBreakpointFrame;
class AShieldVlad;
class AVladBehaviour;
class AVladSchedule;

// Vlad, the boss (0x510 bytes, align 16). Its main vtable is _vt.5AVlad,
// the ATriggerUtil base's _vt.5AVlad.12ATriggerUtil and TObject's _vt.5AVlad.7TObject. The code
// is in src/game/AVlad.cpp.
class AVlad : public AEnemyBoss {
    TDECLARE_CLASS();

public:
    AVlad();
    virtual ~AVlad(); // slot 1

    virtual TBOOL SetInSequence(TINT a_iStart, class ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnDeath(); // slot 46
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual void SetFrozen(TINT a_iFrozen); // slot 156
    virtual TINT IsKnockedDown(); // slot 158
    virtual TFLOAT GetBossHealthFraction(); // slot 179
    virtual void FindPoints(); // slot 180

    void UpdatePhase();
    void SetPhase(TINT a_iState);
    void UpdateHandEffect(TFLOAT a_fDeltaTime);
    void FireAtTarget();
    // The current target (from the list at 0x480 or the behaviour's slot 21).
    ANTCharEntity *GetCurrentTarget();
    void SummonMinions();
    void ChoosePosition();
    void StopHelperEffect();
    TFLOAT GetAttackDelay();


    AShieldVlad *m_pShield410;          // 0x410
    TINT m_iPhaseActive;                     // 0x414
    TINT m_iHasFired;                     // 0x418
    TINT m_iUnk41C;                     // 0x41C
    TINT m_iRightHandBone;                     // 0x420: locator index of "c_r_hand"
    TINT m_iLeftHandBone;                     // 0x424: locator index of "c_l_hand"
    TINT m_iVolleyShot;                     // 0x428: the next shot of a volley, 1..5
    TINT m_iStunDamage;                     // 0x42C: the damage taken in state 2 (at ABossTuning::m_iUnkCC Vlad is stunned)
    TINT m_iNextTarget;                     // 0x430: the next target's index in m_oVec480
    TFLOAT m_fPhaseDelay;                   // 0x434
    TFLOAT m_fStunRecovery;                   // 0x438
    TFLOAT m_fInvisibleTime;                   // 0x43C
    TVector4 m_vVolleyTarget;                 // 0x440: the point a volley aims at
    TVector4 m_vStartPosition;                 // 0x450: the starting position (Vlad teleports back to it)
    ANTWorldEntity *m_apTeleportPoints[4];      // 0x460: the teleport points "Vlad_00" to "Vlad_03"
    ANTWorldEntity *m_apSummonPoints[4]; // 0x470: "Summon_00", "_01", "_03" and "_04"
    T2DynamicVector<ANTCharEntity *> m_oVec480; // 0x480: the players (the targets)
    TINT m_iAttackState;                     // 0x498: current attack state
    ATwinParticleEffect m_oFistEffect;             // 0x49C: the fist effects at the right hand
    ADizzyStars *m_pStunStars;            // 0x4AC: the dizzy stars (stunned)
    AVladFistAttack m_oFistAttack;             // 0x4B0: the fast fist attack
    TUINT8 m_aUnk508[0x8];              // 0x508..0x50F: no code seen using it (ACalamitous also leaves 8 bytes after its copy)
};


#endif
