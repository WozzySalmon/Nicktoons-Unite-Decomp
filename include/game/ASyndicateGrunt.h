#ifndef GAME_ASYNDICATEGRUNT_H
#define GAME_ASYNDICATEGRUNT_H
class AAIBehaviour;
class AAnimatableObject;
class AAnimationEvent;
class AAnimationBreakpoint;

#include "game/AEnemy.h"

class AAnimationBreakpoint;
class AAnimationBreakpointFrame;
class TClass;
class AProjectileGruntBomb;

// ASyndicateGrunt (0x430 bytes) is registered in game/AToyPool.cpp. Its
// main vtable is _vt.15ASyndicateGrunt, whose only differences from AEnemy's
// _vt.6AEnemy are the overrides below (tools/vtdiff.py). Its constructor is
// ASyndicateGrunt::ASyndicateGrunt and its destructor ASyndicateGrunt::~ASyndicateGrunt.
class ASyndicateGrunt : public AEnemy {
    TDECLARE_CLASS();

public:

    ASyndicateGrunt(TINT a_iUnk0 = 0, TINT a_iGruntType = 0);
    virtual ~ASyndicateGrunt(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnDeath(); // slot 46
    virtual void StartKnockback1(); // slot 99
    virtual void StartKnockback2(const TVector4 &a_rcDirection); // slot 100
    virtual void StartKnockback3(const TVector4 &a_rcDirection); // slot 101
    virtual TBOOL CanBeKnockedDown(); // slot 104
    virtual TBOOL CanBeLaunched(); // slot 105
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
    virtual TINT GetEnemyType(); // slot 145: returns 0
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual TFLOAT GetAttackMemoryTime(); // slot 179

    // Clears the grunt's active projectile.
    void ClearProjectile();
    void CheckShockContact();

    TINT m_iGruntType;          // 0x400: the schedule's slot 16/19 reads this word
    TINT m_iBone404;         // 0x404: the named bone id
    TINT m_iShockActive;          // 0x408
    TINT m_iWantsRetreat;          // 0x40C: cleared by the schedule for id 0x3A
    TFLOAT m_fTimeSinceShot;        // 0x410
    TFLOAT m_fIdleDelay;        // 0x414
    TINT m_iUnk418;          // 0x418
    TFLOAT m_fBombHoldTime;        // 0x41C
    AProjectileGruntBomb *m_pBomb; // 0x420
    TINT m_iUnk424;          // 0x424
    TINT m_iUnk428;          // 0x428
    TUINT8 m_aUnk42C[4];     // 0x42C..0x42F
};

TINT GetEnemyType(const TClass *a_pClass);
TClass *GetEnemyClass(TINT a_iUnk);

#endif
