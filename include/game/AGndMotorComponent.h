#ifndef GAME_AGNDMOTORCOMPONENT_H
#define GAME_AGNDMOTORCOMPONENT_H

#include "game/AMotorComponent.h"
#include "game/AAIJumpTrajectory.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class ANTCharEntity;
class ANTWorldEntity;
class AAIMoveProbe;

// cos 50 degrees (0.6427876), and a tuning value (0.05) in .sdata.
extern const TFLOAT g_fProbeGroundCos;
extern TFLOAT g_fGroundSkin;

// The motor component at AActor::m_pMotor, and the component the owner's
// list is searched for (0x190 bytes): it moves its owner (an
// ANTWorldEntity, ANTEntityComponent's m_pUnk0C) on the ground, with a
// velocity (0x30), gravity and the AI's walk, jump and fly goals. de Blob's
// AGndMotorComponent (OpenToshi) is a relative with another layout. The
// code is in src/game/AGndMotorComponent.cpp. The inline virtual functions are emitted after
// the unit's static initialiser in the order of their definitions below.
class AGndMotorComponent : public AMotorComponent {
    TDECLARE_CLASS();

public:
    AGndMotorComponent();
    virtual ~AGndMotorComponent();

    virtual void Unk6();
    // The owner became visible (TTRUE) or hidden: the time step (0x8)
    // becomes 0 or 1/30.
    virtual void OnVisibilityChanged(TBOOL a_bVisible);
    virtual void ResetComponent();
    virtual void Tick(TFLOAT a_fDeltaTime);

    // The speed: the velocity's length in the XZ plane.
    virtual TFLOAT GetCurrentSpeed();
    virtual TFLOAT GetMaxSpeed();
    virtual void SetMaxSpeed(TFLOAT a_fMaxSpeed);
    virtual TINT FindGroundContact(TFLOAT a_fDistance, void *a_pResult);
    virtual TBOOL IsOnGround();
    // m_iGroundState is 1.
    virtual TBOOL IsOnTerrain();
    virtual void GetVelocity(TVector4 &a_rOut);
    virtual void SetVelocity(const TVector4 &a_rVec);
    virtual void SetGroundFriction(TFLOAT a_fFriction);
    virtual void SetGroundTraction(TFLOAT a_fTraction);
    virtual TFLOAT GetFriction();
    virtual TFLOAT GetTraction();
    virtual const TVector4 &GetMoveDirection();
    virtual TVector4 &GetFacing();
    virtual void SetFacing(const TVector4 &a_rVec);
    virtual void StopImmediate();
    // Moves towards a_rcGoal: a_eMoveType 0 walks (slot 52), 1 jumps, 2
    // flies; 0 for any other type.
    virtual TINT MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType);
    // Stores the vector's two values at 0x40 and 0x48.
    virtual void SetStick(const TVector2 &a_rVec, TFLOAT a_fDeltaTime);
    virtual void Jump(TINT a_iForce);
    virtual void Push(const TVector4 &a_rVec, TFLOAT a_fTime, TFLOAT a_fMinSpeedY);
    virtual TFLOAT GetPushTime();
    virtual TINT CanJump();
    virtual void SetJumpDisabled(TINT a_iDisabled);
    virtual void SetPushForce(const TVector4 &a_rVec, TFLOAT a_fTime);
    virtual const TVector4 &GetJumpOverride();
    virtual TINT IsMovementLocked();
    virtual void SetMovementLocked(TINT a_iLocked);
    virtual TBOOL IsGravityEnabled();
    virtual void SetGravityDisabled(bool a_bDisabled);
    virtual TBOOL IsSlidingEnabled();
    virtual void SetSlidingDisabled(bool a_bDisabled);
    virtual void SetGravityScale(TFLOAT a_fScale);
    virtual void SetFaceVelocity(TINT a_iFaceVelocity);
    virtual void SetSteeringEnabled(TINT a_iEnabled);
    virtual TINT IsSteeringEnabled();
    virtual TVector4 GetGroundNormal();
    // Slot 47: clears the push (0x110 and 0x120).
    virtual void ClearPush();
    // Slot 48: stores !a_iUnk at 0x140 (ADanny's state 0x13 turns it on and off).
    virtual void SetSkiddingDisabled(bool a_bDisabled);
    virtual TINT IsSkiddingEnabled();
    virtual TINT IsJumpDisabled();
    virtual void SetIgnoresPlayerSpeed(TINT a_iIgnoresPlayerSpeed);
    virtual void CheckGround();
    // Slot 53: the walk of MoveToGoal (MoveToGoal passes its goal and delta time on):
    // turns and speeds up towards the goal, then asks the move probe
    // (CheckGroundMove) whether the step is free.
    virtual TINT WalkToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime);

    // Pushes the owner out of an entity it overlaps, along the axis of the
    // smallest overlap, then tries the spots around it (AGndMotorComponent::TrySpotAround).
    void PushOutOfEntity();
    // Tries the next spot around the owner (a_riTry counts the tries: 16
    // directions on 6 rings); -1 once the owner has been moved there.
    void TrySpotAround(TINT &a_riTry);
    void UpdatePlayerVelocity(TFLOAT a_fDeltaTime);
    void UpdateAIVelocity(TFLOAT a_fDeltaTime);
    // Moves the owner to a_rcPosition; a move in X/Z turns m_vMoveDirection that way.
    void MoveOwnerTo(const TVector4 &a_rcPosition);
    // The owner's AI behaviour picks AGndMotorComponent::UpdateAIVelocity or
    // AGndMotorComponent::UpdatePlayerVelocity (AGndMotorComponent::UpdateMovement passes its delta
    // time on).
    void UpdateWalk(TFLOAT a_fDeltaTime);
    // Follows the jump curve m_oJump while it runs.
    void UpdateJumpCurve(TFLOAT a_fDeltaTime);
    // Moves the owner by the velocity against the world and tells the
    // entities hit (their slots 32 and 33).
    void MoveOwner(TFLOAT a_fDeltaTime);
    void UpdateMovement(TFLOAT a_fDeltaTime);
    // Steers the X/Z velocity towards a_rcDirection.
    void SteerTowards(TFLOAT a_fDeltaTime, const TVector4 &a_rcDirection);
    // Empty.
    void Unk7F0BAA7C();
    // Whether a_pEntity is a trampoline-like prop (an anemone asks its slot
    // 85).
    TBOOL IsTrampoline(ANTWorldEntity *a_pEntity);
    // The jump and the flight of MoveToGoal.
    TINT JumpToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime);
    TINT FlyToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime);

    // The owner (ANTEntityComponent's m_pUnk0C).
    TSTRIPPED ANTCharEntity *GetOwner();

    TUINT8 m_aUnk18[0x20 - 0x18]; // 0x18
    TVector4 m_vFacing;            // 0x20: VEC_POSX at first
    TVector4 m_vVelocity;         // 0x30: VEC_POSX at first
    TVector4 m_vAcceleration;            // 0x40: VEC_POSX at first
    TVector4 m_vMoveDirection;            // 0x50: VEC_POSX at first
    TFLOAT m_fMaxSpeed;              // 0x60: 0.75
    TFLOAT m_fSpeed;              // 0x64: 0, kept at most m_fMaxSpeed
    TFLOAT m_fGroundFriction;              // 0x68: from the motor data
    TFLOAT m_fAirFriction;              // 0x6C: from the motor data
    TFLOAT m_fGravity;              // 0x70: 20
    TFLOAT m_fGroundTraction;              // 0x74: from the motor data
    TFLOAT m_fAirTraction;              // 0x78: 1
    AAIMoveProbe *m_pMoveProbe;   // 0x7C: the owner's (ResetComponent finds it)
    TINT m_iGroundState;                // 0x80
    TFLOAT m_fGroundDistance;              // 0x84: -1
    TFLOAT m_fSlope;              // 0x88
    ANTWorldEntity *m_pGroundEntity;     // 0x8C: the entity stood on (APlayerBehaviour checks it)
    TVector4 m_vGroundNormal;            // 0x90: GetGroundNormal returns it
    TVector4 m_vJumpOverride;            // 0xA0
    TFLOAT m_fJumpOverrideTime;              // 0xB0: m_vJumpOverride's time
    TUINT8 m_aUnkB4[0xC0 - 0xB4]; // 0xB4
    AAIJumpTrajectory m_oJump;         // 0xC0: the jump's trajectory
    TINT m_iMovementLocked;               // 0x100
    TFLOAT m_fGravityScale;             // 0x104: 1
    TINT m_iPushTries;               // 0x108: -1
    TINT m_iUnk10C;               // 0x10C: -1
    TFLOAT m_fPushTime;             // 0x110: the push's time
    TUINT8 m_aUnk114[0xC];        // 0x114
    TVector4 m_vPush;           // 0x120: the push
    TBOOL m_bFaceVelocity;              // 0x130: 1
    TBOOL m_bSteering;              // 0x134: 1
    TBOOL m_bGravity;              // 0x138: 1 (SetGravityDisabled stores the opposite)
    TBOOL m_bSliding;              // 0x13C: 1 (SetSlidingDisabled stores the opposite)
    TBOOL m_bSkidding;              // 0x140: 1 (slot 48 stores the opposite)
    TINT m_iJumpDisabled;               // 0x144
    TFLOAT m_fMovingTime;             // 0x148
    TUINT8 m_aUnk14C[0x4];        // 0x14C
    TVector4 m_vSmoothedFacing;           // 0x150
    TFLOAT m_fLastMoveTime;             // 0x160: the delta time of the last move
    TINT m_iLastMoveType;               // 0x164: the type of the last move
    TINT m_iIgnoresPlayerSpeed;               // 0x168
    TINT m_iHitWall;               // 0x16C: read by AWeaponQuarterBackGear
    TVector4 m_vWallNormal;           // 0x170: read by AWeaponQuarterBackGear
    TINT m_iDashing;               // 0x180
    TUINT8 m_aUnk184[0x190 - 0x184];
};

inline ANTCharEntity *AGndMotorComponent::GetOwner() { return (ANTCharEntity *)m_pOwner; }

inline TFLOAT AGndMotorComponent::GetMaxSpeed() { return m_fMaxSpeed; }
inline TBOOL AGndMotorComponent::IsOnGround()
{
    TBOOL bResult = TFALSE;
    if (m_iGroundState > 0)
        bResult = m_fGroundDistance <= m_fSlope * g_fProbeGroundCos + g_fGroundSkin;
    return bResult;
}
inline TBOOL AGndMotorComponent::IsOnTerrain() { return m_iGroundState == 1; }
inline TVector4 AGndMotorComponent::GetGroundNormal() { return m_vGroundNormal; }
inline const TVector4 &AGndMotorComponent::GetJumpOverride() { return m_vJumpOverride; }
inline TFLOAT AGndMotorComponent::GetPushTime() { return m_fPushTime; }
inline void AGndMotorComponent::ClearPush()
{
    m_fPushTime = 0.0f;
    m_vPush = TVector4::VEC_ZERO;
}
inline TINT AGndMotorComponent::IsMovementLocked() { return m_iMovementLocked; }
inline void AGndMotorComponent::SetMovementLocked(TINT a_iLocked) { m_iMovementLocked = a_iLocked; }
inline void AGndMotorComponent::SetGravityScale(TFLOAT a_fScale) { m_fGravityScale = a_fScale; }
inline void AGndMotorComponent::SetFaceVelocity(TINT a_iFaceVelocity) { m_bFaceVelocity = a_iFaceVelocity; }
inline void AGndMotorComponent::SetSteeringEnabled(TINT a_iEnabled) { m_bSteering = a_iEnabled; }
inline TINT AGndMotorComponent::IsSteeringEnabled() { return m_bSteering; }
inline TBOOL AGndMotorComponent::IsGravityEnabled() { return m_bGravity; }
inline void AGndMotorComponent::SetGravityDisabled(bool a_bDisabled) { m_bGravity = !a_bDisabled; }
inline TBOOL AGndMotorComponent::IsSlidingEnabled() { return m_bSliding; }
inline void AGndMotorComponent::SetSlidingDisabled(bool a_bDisabled) { m_bSliding = !a_bDisabled; }
inline void AGndMotorComponent::SetSkiddingDisabled(bool a_bDisabled) { m_bSkidding = !a_bDisabled; }
inline TINT AGndMotorComponent::IsSkiddingEnabled() { return m_bSkidding; }
inline void AGndMotorComponent::SetJumpDisabled(TINT a_iDisabled) { m_iJumpDisabled = a_iDisabled; }
inline TINT AGndMotorComponent::IsJumpDisabled() { return m_iJumpDisabled; }
inline void AGndMotorComponent::SetIgnoresPlayerSpeed(TINT a_iIgnoresPlayerSpeed) { m_iIgnoresPlayerSpeed = a_iIgnoresPlayerSpeed; }
inline void AGndMotorComponent::SetMaxSpeed(TFLOAT a_fMaxSpeed) { m_fMaxSpeed = a_fMaxSpeed; }
inline TFLOAT AGndMotorComponent::GetFriction()
{
    if (IsOnGround())
        return m_fGroundFriction;
    return m_fAirFriction;
}
inline TFLOAT AGndMotorComponent::GetTraction()
{
    if (IsOnGround())
        return m_fGroundTraction;
    return m_fAirTraction;
}
inline void AGndMotorComponent::SetFacing(const TVector4 &a_rVec) { m_vFacing = a_rVec; }
inline void AGndMotorComponent::GetVelocity(TVector4 &a_rOut) { a_rOut = m_vVelocity; }
inline void AGndMotorComponent::SetVelocity(const TVector4 &a_rVec) { m_vVelocity = a_rVec; }
inline TVector4 &AGndMotorComponent::GetFacing() { return m_vFacing; }
inline TFLOAT AGndMotorComponent::GetCurrentSpeed() { return m_vVelocity.MagnitudeXZ(); }
inline const TVector4 &AGndMotorComponent::GetMoveDirection() { return m_vMoveDirection; }
inline void AGndMotorComponent::SetGroundFriction(TFLOAT a_fFriction) { m_fGroundFriction = a_fFriction; }
inline void AGndMotorComponent::SetGroundTraction(TFLOAT a_fTraction) { m_fGroundTraction = a_fTraction; }

#endif
