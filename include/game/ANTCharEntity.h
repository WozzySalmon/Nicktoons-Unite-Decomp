#ifndef GAME_ANTCHARENTITY_H
#define GAME_ANTCHARENTITY_H
class AAIBehaviour;
class AAnimatableObject;
class AAnimationEvent;
class AAnimationBreakpoint;

#include "game/ANTWorldEntityAnimated.h"
#include "toshi/T2Array.h"

class TPString8;
class TUnk7F0BF9E4;
class TVector4;
class AEntityParams;
class ACharCollisionHits;
// The state block of a trail (0x30 bytes, cleared when made).
struct ATrailState {
    TINT m_iOn;          // 0x0
    TFLOAT m_fTimer;     // 0x4: counts down to the next sample
    TUINT8 m_aUnk08[8];  // 0x8
    TVector4 m_vMeanStep;   // 0x10: the weighted mean of the steps between the samples
    TVector4 m_vLastStep;   // 0x20: the last one long enough, flattened
};
class AWeaponTrail;

// A character entity (0x2E0 bytes): the player entities, the enemies and
// the other characters derive from it. Its unit, game/ANTCharEntity.cpp, is
// partly decompiled; its constructor is at 0x7F078DE0 and its destructor
// _._13ANTCharEntity (0x7F079338). Its main vtable is _vt.13ANTCharEntity: the first slots below are
// the ones whose function differs from ANTWorldEntityAnimated's (slot
// numbers as in ANTWorldEntity.h; tools/vtdiff.py lists them), then its new
// slots, 81-144, each under the name of its function. The types are guesses
// (void, no arguments) unless a comment gives the code that shows them: fix
// a slot's type here when your code calls it.
class ANTCharEntity : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    // The one a run-time created class's inline default constructor calls
    // (AZombieBase::CreateTObject).
    TSTRIPPED ANTCharEntity();
    ANTCharEntity(const TPString8 &a_rName);
    // ANTCharEntity::ReturnToSafePosition copies this character's vector at 0x2D0 into slot 14 and
    // clears the motor's vector; the death zones call it on entry and exit.
    void ReturnToSafePosition();
    virtual ~ANTCharEntity(); // slot 1

    virtual TBOOL StartSeqCommand(TINT a_iType, void *a_pCommand); // slot 5
    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual TBOOL UpdateSeqCommand(TINT a_iType, void *a_pCommand, TFLOAT a_fDeltaTime); // slot 7
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void PreRenderUpdate(); // slot 22
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual TVector4 GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor); // slot 31
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual bool IsResizing(); // slot 41
    virtual TINT IsResized(); // slot 42: AProjectileFlare tests the result
    // ANTCharEntity::IsCharacter returns 1 (AProjectileVlad tests the slot result).
    virtual TBOOL IsCharacter(); // slot 44
    virtual TINT IsDead(); // slot 45
    // APlanktonSchedule::UpdateTask compares this slot's float result with the task's time.
    virtual TINT IsPlayer(); // slot 50
    virtual void GetTargetPosition(TVector4 &a_rOut); // slot 61
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66
    virtual void OnStateTimedOut(); // slot 67
    virtual void StopActions(void *, TINT, const TVector4 *); // slot 68

    virtual TBOOL IsPlayerControlled(); // slot 81: AGameState tests it before adding a controller
    virtual TINT IsInvulnerable(); // slot 82
    virtual TBOOL SetInvulnerable(TINT a_iInvulnerable); // slot 83
    virtual TBOOL IsGuarded(); // slot 84
    virtual TINT GetPhasedOut(); // slot 85: AWeapon reads the result; AProjectileWaterBomb only hits a character whose result is null
    virtual TFLOAT GetAcceleration(); // slot 86: the original returns f1 (60.0f here)
    virtual TFLOAT GetDeceleration(); // slot 87: the original returns f1
    virtual TBOOL IsNearPathEnd(); // slot 88
    // ANTCharEntity::CanJumpBetween reads the two vectors in r4/r5 and returns a 0/1 result
    // (AAIPathFinder's extra jump precondition).
    virtual TBOOL CanJumpBetween(const TVector4 &a_rcStart, const TVector4 &a_rcGoal); // slot 89
    virtual TBOOL CanStandOn(ANTWorldEntity *a_pOther); // slot 90: AAIMoveProbe passes the entity of a collision object
    virtual TFLOAT GetSteerTime(); // slot 91: returns 1.5f
    virtual TINT GetMoveProbeFlags(); // slot 92: ANTCharEntity::GetMoveProbeFlags returns the word at 0x164
    virtual TINT GetTouchAttack(TINT); // slot 93: returns -1; ABob's maps 0x85/0x86 to 0x2B
    virtual TINT IsAttacking(); // slot 94: no caller sets r4
    // ANTCharEntity::SetWeapon stores r4 at 0x174; AWeaponPhaseShift's update passes 0.
    virtual TBOOL SetWeapon(TINT a_iState); // slot 95: returns 1
    virtual void SetScale(TFLOAT a_fScale); // slot 96
    virtual TINT IsShielding(); // slot 97: APropBreakable subtracts its result
    virtual void StartKnockback(TINT a_iKind, const TVector4 *a_pDirection); // slot 98
    virtual void StartKnockback1(); // slot 99
    virtual void StartKnockback2(const TVector4 &a_rcDirection); // slot 100: AEnemy passes a direction on
    virtual void StartKnockback3(const TVector4 &a_rcDirection); // slot 101: AEnemy passes a direction on
    virtual void StartKnockbackFall(TINT a_iState, const TVector4 &a_rcTarget); // slot 102
    // Slot 103: a jump of type a_iType (the state at 0x280 when 0).
    virtual void LaunchKnockback(TINT a_iType); // slot 103
    virtual TBOOL CanBeKnockedDown(); // slot 104
    virtual TBOOL CanBeLaunched(); // slot 105
    virtual TBOOL IsKnockedBack(); // slot 106
    virtual TINT Unk7F080474(); // slot 107: AGhost's Unk7F080474 and AGhostGuard's override return r3
    virtual void SetHoverTime(TFLOAT a_fHoverTime); // slot 108
    virtual void ShowPhased(TINT a_iState); // slot 109: ANTCharEntity::ShowPhased reads r4
    virtual TFLOAT GetFollowerSize(); // slot 110
    virtual TINT CanBeControlled(); // slot 111: the original returns 1
    // Slot 112: ANTCharEntity::HandleMessage passes 1 and the other entity, or 0 and TNULL;
    // AEnemy and AGhost pass r5 on untouched.
    virtual void SetControlled(TINT a_iOn, TObject *a_pOther); // slot 112
    virtual void PossessedAttack(); // slot 113
    // APlanktonSchedule::UpdateTask compares this slot's float result with the task's time.
    virtual void PossessedChargeAttack(TINT a_iReleased); // slot 114: returns nothing (the overrides leave f1 alone)
    virtual TFLOAT GetChargeTime(); // slot 115
    virtual TBOOL AttackDrawsHelp(); // slot 116: returns 1
    virtual TINT IsCallingForHelp(); // slot 117
    virtual void SetCallingForHelp(TINT a_iCallingForHelp); // slot 118
    virtual TINT CanBeKnockedBack(); // slot 119
    virtual void OnPossessed(); // slot 120
    virtual void StartHitCooldown(); // slot 121
    virtual void AddLife(TINT a_iLife); // slot 122
    virtual void *GetLifeStep(); // slot 123
    virtual TFLOAT Unk7F0804E0(); // slot 124
    virtual TFLOAT Unk7F0804EC(); // slot 125
    // ANTCharEntity::GetTurnSettings writes a four-float vector through r5 (the state in r4
    // selects which of two colour tables to copy); AGhostPirate's slot-126
    // override reads both.
    virtual void GetTurnSettings(TINT a_iState, TVector4 &a_rOut); // slot 126
    virtual TFLOAT GetTurnTolerance(); // slot 127
    virtual TVector4 GetHitFlashColour(); // slot 128
    virtual TBOOL IsBusy(); // slot 129: 0 in states 0-2 and 15-16, else 1
    virtual void CheckLanding(); // slot 130
    // Slot 11 passes the delta time; nothing reads it.
    virtual void UpdateJumpStates(TFLOAT a_fDeltaTime); // slot 131
    virtual void UpdateScale(TFLOAT a_fDeltaTime); // slot 132
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133 (ANTCharEntity::PlayStateAnimation reads r4)
    virtual AAIBehaviour *CreateBehaviour(); // slot 134: AGhostRat::CreateBehaviour returns the new behaviour
    virtual void *CreateMotor(); // slot 135
    virtual void CreateSchedule(); // slot 136
    virtual void *CreateActorComponent(); // slot 137
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138: ANTCharEntity::HandleAnimationEvents passes the breakpoint (r4) and an entry's word at 0xC (r5); the enemies (APhaseSoldier too) read the frame from r5
    virtual void OnAnimationStart(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 139
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    // AGhostRat's override AGhostRat::SetPhasedOut tests r4, and its schedule passes 0
    // or 1; the base declaration must have that argument.
    virtual void SetPhasedOut(TINT a_iPhasedOut); // slot 142
    virtual TINT Unk7F080548(); // slot 143
    virtual void UpdateFacing(TFLOAT a_fDeltaTime); // slot 144: reads f1
    void StartHitFlash();
    // Moves by a_rcMove against the world: returns the move made, writes the
    // new position to a_rvPosition and the hits to a_pHits when it is not
    // TNULL (AGndMotorComponent's UpdatePlayerVelocity passes TNULL once).
    TVector4 MoveAndCollide(TVector4 a_vMove, TVector4 &a_rvPosition, ACharCollisionHits *a_pHits);
    // The slide along the walls hit by a_rvMove from a_rcStart (up to 10
    // normals); returns whether a move is left.
    TBOOL SlideAlongWalls(const TVector4 &a_rcStart, TVector4 &a_rvMove, ACharCollisionHits *a_pHits);
    TINT CanGrow();
    // Returns the state it settles on.
    TINT ChooseKnockbackState(TINT a_iState, TINT a_iSet, const TVector4 *a_pTarget);
    // The distance from the camera (ACamera's overlay helper, the HUD bar).
    TFLOAT GetCameraDistance();
    // The offset from the camera.
    TVector4 GetCameraOffset();
    void GetTargetBonePosition(TVector4 &a_rOut);
    void UpdatePendingLife(TFLOAT a_fDeltaTime);
    void EnableTrail(TINT a_iIndex, TINT a_iOn);
    // Samples the trail a_iIndex (the slot-11 update calls it).
    void UpdateTrail(TINT a_iIndex, TFLOAT a_fDeltaTime);
    void ReturnToIdle(TINT a_iForce);
    // The animation listener at 0x210 calls this (ANTCharEntity::ConnectAnimationEvents connects
    // it).
    static TBOOL AnimationEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL HandleAnimationEvents(AAnimatableObject *a_pObject, class AAnimationEventList *a_pList);

    // Component setup helpers (their code is in game/ANTCharEntity.cpp).
    void CreateBaseComponents();
    void CreateInputComponent();
    void CreateAIComponents();
    void SetPlayerControlled(TINT a_iPlayerControlled);
    void TurnTowardsTarget();
    TPString8 GetJumpAnimation(TINT a_iMove);
    void ConnectAnimationEvents();
    // The state at 0x174 (the player characters' weapon). Read through the
    // getter, `GetWeapon() == 0 || GetWeapon() == 1` keeps two compares as
    // in ADanny's breakpoint handler (written on the member, GCC folds it
    // into one unsigned compare).
    // The character itself, from a derived class whose character part isn't at
    // its start (the name is a guess). Through it the compiler can't tell the
    // character from the stack, as in the original; `ANTCharEntity *p = this`
    // lets it do that (AGoddardISD::FireAtTarget, AMiniFleabot::OnAnimationBreakpoint,
    // AGhostRat's constructor).
    ANTCharEntity &GetChar() TSTRIPPED;
    // Read through a getter by AGhost (the call keeps `this` in a register).
    TINT GetPossessed() const TSTRIPPED;
    TObject *GetPossessor() const TSTRIPPED;
    TINT GetWeapon() const TSTRIPPED;
    // Defined in game/ABarHudElement.cpp, the only reader: the original's
    // ANTCharEntity has no constants for them.
    TFLOAT GetMaxHealthFloat() const TSTRIPPED;
    TFLOAT GetHealthFloat() const TSTRIPPED;
    // The movement speed with its boost (m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed):
    // AGhostPirate's constructor reads both through `this + 0x10`.
    TFLOAT GetMotorSpeed() const TSTRIPPED;

    TFLOAT m_fUnk150;        // 0x150
    TFLOAT m_fUnk154;        // 0x154
    TFLOAT m_fSpeed;        // 0x158: copied from the rat's tuning data
    TFLOAT m_fMoveSpeed;        // 0x15C: movement speed
    TFLOAT m_fSpeedBoost;        // 0x160 (read by the player behaviours)
    // AWeaponShrinkGun reads the aiming target here and calls this function
    // on the entity when no effect is active.

    TINT m_iMoveProbeFlags;                // 0x164
    TFLOAT m_fTimeSinceAttack;              // 0x168
    ANTWorldEntity *m_pAttackTarget;     // 0x16C
    AAIBehaviour *m_pEnemyBehaviour;               // 0x170: the Doomsday trooper's behaviour
    TINT m_iWeapon;          // 0x174: a state ATimmyBehaviour switches on
    TFLOAT m_fHitCooldown;        // 0x178: the escort's event cooldown
    TINT m_iMaxHealth;          // 0x17C (AEnemy's 0x18C)
    TINT m_iHealth;          // 0x180 (AEnemy's 0x190)
    class AHudElement *m_pMessageBox; // 0x184: a message box on the HUD
    TINT m_iHasHealthBar;          // 0x188
    TUINT8 m_aUnk18C[4];     // 0x18C..0x18F
    TINT m_iUnk190;          // 0x190
    TUINT8 m_aUnk194[0x18];  // 0x194..0x1AB
    TINT m_iChasers;          // 0x1AC: decremented by AGhostRat's helper
    TUINT8 m_aUnk1B0[0x60];  // 0x1B0..0x20F
    TGenericListener m_oListener210; // 0x210..0x223: the model's event listener
    TINT m_iPhasedOut;          // 0x224
    TFLOAT m_fHoverTime;        // 0x228
    TINT m_iInDeathZone;          // 0x22C: set to 1 on a character in a death zone
    TFLOAT m_fShrunkTime;        // 0x230: counted down by slot 132
    TFLOAT m_fTurnElapsed;        // 0x234
    TFLOAT m_fStartScale;        // 0x238: the scale slot 132 starts from
    TFLOAT m_fTargetScale;        // 0x23C: the scale it moves to
    TFLOAT m_fCurrentScale;        // 0x240 (0x250 in AEnemy's 0x10-based entities): the current scale
    TUINT8 m_aUnk244[0xC];   // 0x244..0x24F
    TVector4 m_vFullScale;      // 0x250: the model's full-size scale
    TFLOAT m_fScalingTime;        // 0x260: the time spent scaling
    TUINT8 m_aUnk264[0x270 - 0x264]; // 0x264..0x26F
    TVector4 m_vKnockback;      // 0x270..0x27F: the offset to the target
    TINT m_iKnockbackKind;          // 0x280: Jack clears it in slot 140
    TINT m_iPlayerControlled;          // 0x284
    TINT m_iUnk288;          // 0x288
    TINT m_iUnk28C;          // 0x28C
    TFLOAT m_fPendingLifeTimer;        // 0x290
    TINT m_iPendingLife; // 0x294: life still to be added (or taken, below 0) a step at a time
    // The two weapon-swing trails (made by ANTCharEntity::EnableTrail, sampled by
    // UpdateTrail): their state blocks and their lists of samples. Both are
    // T2Arrays: the destructor's loop index and UpdateTrail's list reloads
    // match only through operator[].
    // APropPlayerTeleport and AProjectileVlad test the second state.
    T2Array<ATrailState *, 2> m_apTrails; // 0x298
    T2Array<T2SList<AWeaponTrail> *, 2> m_apTrailPoints; // 0x2A0
    TFLOAT m_fInvulnerableDuration;        // 0x2A8
    TFLOAT m_fInvulnerableTime;        // 0x2AC
    TINT m_iJumpCut;          // 0x2B0
    TINT m_iPossessed;          // 0x2B4: blocks AGhostRat's interrupt
    // The entity whose component list AGiantClam walks (its TObject
    // subobject is at +0x18).
    TObject *m_pPossessor;      // 0x2B8
    TINT m_iUnk2BC;          // 0x2BC
    TINT m_iTargetBone;          // 0x2C0: Goddard copies a bone index here
    TINT m_iCallingForHelp;          // 0x2C4
    TFLOAT m_fHitFlashTime;        // 0x2C8
    TINT m_iDeathZoneTint;          // 0x2CC: set with m_iInDeathZone by ADeathZone
    TVector4 m_vTeleportPosition;      // 0x2D0: APropPlayerTeleport's new position

    // A by-value parameter: the caller copies the position to the stack
    // first (APropPlayerTeleport::UpdateTeleports).
    TSTRIPPED void SetTeleportPosition(TVector4 a_vPosition);
};

inline ANTCharEntity::ANTCharEntity()
{
}

inline void ANTCharEntity::SetTeleportPosition(TVector4 a_vPosition)
{
    m_vTeleportPosition = a_vPosition;
}

inline ANTCharEntity &ANTCharEntity::GetChar() { return *this; }
inline TINT ANTCharEntity::GetPossessed() const { return m_iPossessed; }
inline TObject *ANTCharEntity::GetPossessor() const { return m_pPossessor; }
inline TINT ANTCharEntity::GetWeapon() const { return m_iWeapon; }
inline TFLOAT ANTCharEntity::GetMotorSpeed() const { return m_fMoveSpeed * m_fSpeedBoost + m_fMoveSpeed; }

#endif
