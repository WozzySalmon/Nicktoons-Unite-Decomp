#ifndef GAME_AMINIFLEABOT_H
#define GAME_AMINIFLEABOT_H

#include "game/AEnemy.h"
#include "game/AAIJumpTrajectory.h"
#include "game/AParticleBurst.h"
#include "game/ALinearPair.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

class AAIBehaviour;
class AAnimatableObject;
class AAnimationBreakpoint;
class AAnimationEvent;
class AMiniFleabotBehaviour;
class AModelInstance;
class TPString8;
class AProjectileFleabotBomb;

// The mini fleabot enemy (0x510 bytes, align 16; TClass parent AEnemy), in
// src/game/AMiniFleabot.cpp. Its main vtable is _vt.12AMiniFleabot, its
// ATriggerUtil base's _vt.12AMiniFleabot.12ATriggerUtil and its TObject base's
// _vt.12AMiniFleabot.7TObject. The ANTEntityComponent owner pointer is the AEnemy part at +0x10.
// The four floats at 0x470..0x48C are its attack timers, the two model refs at
// 0x47C/0x480 are the shockwave and volume light, and the projectile it is
// currently firing is at 0x478.
class AMiniFleabot : public AEnemy {
    TDECLARE_CLASS();

public:
    AMiniFleabot();
    virtual ~AMiniFleabot(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnDeath(); // slot 46
    virtual TINT CanBeFrozen(); // slot 56
    virtual void GetTurnSettings(TINT a_iState, TVector4 &a_rOut); // slot 126
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual TBOOL CanBeKnockedDown(); // slot 104
    virtual TBOOL CanBeLaunched(); // slot 105
    virtual void UpdateJump(TFLOAT a_fDeltaTime); // slot 179 (new)

    // Non-virtual helpers, all before the static initialiser.
    // Clears the word at 0x478 when it is set (AMiniFleabotSchedule's slot 14,
    // for id 0x63).
    void StopJumpEffect();
    void PlanJump();
    void StartShockwave();
    void UpdateShockwave(TFLOAT a_fDeltaTime);
    void StopShockwave();
    // Not in the original's code, only its -1.0f is in the .rodata (as in
    // ADoomsdayTrooper).
    TFLOAT UnkStrippedMinusOne() TSTRIPPED;

    TINT m_iJumping; // 0x400
    TINT m_iJumpsToLure; // 0x404: set to 1 by AMiniFleabotBehaviour's slot 57
    TINT m_iJumpsBack; // 0x408
    TINT m_iLineOfSight; // 0x40C: the line-of-sight flag
    TINT m_iFootBone; // 0x410: the "c_r_foot" locator
    TINT m_iGunBone; // 0x414: the "ch_locator_gun" locator
    TUINT8 m_aUnk418[0x8]; // 0x418..0x41F
    AAIJumpTrajectory m_oJump; // 0x420..0x45F: the flight planner
    TVector4 m_vJumpStart;     // 0x460..0x46F: where the jump started
    TFLOAT m_fAttackTime;       // 0x470: the attack timer
    TFLOAT m_fAttackRunning;       // 0x474: how long the attack has been running
    // 0x478: the bomb being fired (PlayStateAnimation creates it with type 0x18 and
    // sets its owner and bone; StopJumpEffect calls its slot 7).
    AProjectileFleabotBomb *m_pBomb;
    TRef<AModelInstance> m_oModelRefs[2]; // 0x47C: [0] shockwave, [1] volume light
    TFLOAT m_fPulseTime; // 0x484: time since the pulse started
    TFLOAT m_fPulseGrowth; // 0x488: how fast it grows
    TFLOAT m_fPulseScale; // 0x48C: its scale
    ALinearPair m_oPulse; // 0x490..0x4A3: two animated values
    TUINT8 m_aUnk4A4[0xC];  // 0x4A4..0x4AF
    AParticleBurst m_oShockwave; // 0x4B0..0x507: the shockwave effect
    TUINT8 m_aUnk504[0xC];  // 0x504..0x50F
};

#endif
