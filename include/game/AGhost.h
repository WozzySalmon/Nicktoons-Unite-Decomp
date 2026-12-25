#ifndef GAME_AGHOST_H
#define GAME_AGHOST_H
class AAIBehaviour;
class ANTWorldEntity;
class AAnimatableObject;
class AAnimationEvent;
class AAnimationBreakpoint;

#include "game/AEnemy.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class TPString8;
class AWeaponGhostPhaseable;

class AAnimationBreakpointFrame;

// The shared ghost base (0x470 bytes, TClass parent AEnemy), the common
// parent of the ghost enemies. Its code is in src/game/AGhost.cpp. The
// overrides and new slots come from tools/vtdecl.py on _vt.6AGhost against
// AEnemy's _vt.6AEnemy; the TObject vtable is _vt.6AGhost.7TObject and the
// ATriggerUtil base's is _vt.6AGhost.12ATriggerUtil. Slot 55 is pure in this class.
class AGhost : public AEnemy {
    TDECLARE_CLASS();

public:
    AGhost(const TPString8 &a_rName);
    virtual ~AGhost();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnPathObstructed(class ACollisionObject *a_pObstacle); // slot 16
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnDeath(); // slot 46
    virtual void UpdateAttachments() = 0; // slot 55: pure here
    virtual TINT CanBeFrozen(); // slot 56
    virtual TFLOAT GetDeceleration(); // slot 87
    virtual TBOOL SetWeapon(TINT a_iState); // slot 95
    virtual TINT Unk7F080474(); // slot 107
    virtual TINT CanBeControlled(); // slot 111
    virtual void SetControlled(TINT a_iOn, TObject *a_pOther); // slot 112
    virtual void PossessedAttack(); // slot 113
    virtual void PossessedChargeAttack(TINT a_iReleased); // slot 114
    virtual TFLOAT GetChargeTime(); // slot 115
    virtual void OnPossessed(); // slot 120
    virtual void StartHitCooldown(); // slot 121
    virtual void UpdateScale(TFLOAT a_fDeltaTime); // slot 132
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual void UpdateDeathFade(TFLOAT a_fTime, TFLOAT a_fDuration); // slot 152
    virtual void OnPlayerAttack(ANTWorldEntity *a_pEntity, TINT a_iAttack); // slot 155
    virtual TINT Stun(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition, TINT a_iForce); // slot 157
    virtual void Die(); // slot 166
    virtual void PutInPoofer(); // slot 167
    virtual void ReleaseFromPoofer(); // slot 168
    virtual void EndStun(); // slot 171
    virtual void OnHitBy(ANTWorldEntity *a_pEntity, TINT a_iAttack); // slot 174
    virtual TINT CanBePossessed(); // slot 176: returns 0 or 1
    // The zombie or prop the ghost hides in was hit: the ghost comes out and is
    // pushed away from a_pPosition.
    virtual void OnPossessedHit(void *a_pAttacker, TINT a_iAttack, const TVector4 *a_pPosition); // slot 179
    virtual void SetFloating(TINT a_iFloating); // slot 180
    virtual void Unk7F0D9464(TINT a_iUnk); // slot 181: sets m_iUnk434
    virtual void CreateComponents(); // slot 182
    virtual void ResetGhost(); // slot 183

    void UpdateDashVelocity(TFLOAT a_fDeltaTime);
    TFLOAT GetFreeDistanceAhead();
    void SetPhased(TINT a_iPhased);
    void SetGhostState(TINT a_iGhostState);
    TBOOL MatchTargetPhase();
    TBOOL AcceptsTarget(ANTWorldEntity *a_pEntity);
    void MeleeSwing();
    void StartRibbon();
    void StopRibbon();

    // Inline: slot 179 tests the state twice through it (two `cmpwi`s
    // instead of GCC's folded range check). Defined after the class: a
    // definition in the class body is also emitted out of line in this
    // class's own unit (-fno-weak), which the original doesn't have.
    TINT GetGhostState() const TSTRIPPED;

    // The ghost's weapon: AGhostGeneric has a mace, AGhostGuard a baton.
    AWeaponGhostPhaseable *m_pWeapon; // 0x400
    TINT m_iWeaponBone;            // 0x404: bone index of the mace locator
    // The constructor stores 0 here as an integer; AGhostBehaviour reads
    // the word as a float through its own view of the owner.
    TINT m_iUnk408;            // 0x408
    TINT m_iUnk40C;            // 0x40C
    TINT m_iUnk410;            // 0x410
    TINT m_iCanPossess;            // 0x414
    TFLOAT m_fPossessRange;          // 0x418
    TINT m_iWeaponBone2;            // 0x41C: bone index of the second locator
    TUINT m_uiRibbonColour;          // 0x420
    TFLOAT m_fRibbonScale;          // 0x424
    TINT m_iFloatStep;            // 0x428
    ANTWorldEntity *m_pPossessed;           // 0x42C: the possessed target
    TINT m_iGhostState;            // 0x430
    TINT m_iUnk434;            // 0x434: slot 107's result
    TFLOAT m_fUnk438;          // 0x438
    TFLOAT m_fChargeTime;          // 0x43C
    TINT m_iHitCount;            // 0x440
    TFLOAT m_fHitCountTime;          // 0x444
    TUINT8 m_aUnk448[0x8];     // 0x448..0x44F
    TVector4 m_vPushDirection;        // 0x450
    class ABoneRibbonParticles *m_pRibbon; // 0x460: the ribbon effect
    TFLOAT m_fPushSpeed;          // 0x464
    TFLOAT m_fPushSlowdown;          // 0x468
    TUINT8 m_aUnk46C[0x4];     // 0x46C..0x46F
};

inline TINT AGhost::GetGhostState() const
{
    return m_iGhostState;
}

#endif
