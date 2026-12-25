#ifndef GAME_AMOTORCOMPONENT_H
#define GAME_AMOTORCOMPONENT_H

#include "game/ANavigatingComponent.h"
#include "game/AIMoveGoal.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"

// The base of the components that move an entity (AStaticMotor,
// AGndMotorComponent...): 36 more virtual functions, 26 of them pure, and
// no data of its own (its TClass gives 0x18 bytes). No Toshi decomp has it,
// so the functions keep their numbers in the vtable or their addresses'
// names. The types come from AStaticMotor's and AGndMotorComponent's
// versions (the argument registers that AGndMotorComponent's read; TBOOL
// where a value is 0 or 1). The code is in src/game/AMotorComponent.cpp.
class AMotorComponent : public ANavigatingComponent {
    TDECLARE_CLASS();

public:
    AMotorComponent();
    virtual ~AMotorComponent();

    virtual TFLOAT GetCurrentSpeed() = 0;
    virtual TFLOAT GetMaxSpeed() = 0;
    virtual void SetMaxSpeed(TFLOAT a_fMaxSpeed) = 0;
    virtual TINT FindGroundContact(TFLOAT a_fDistance, void *a_pResult) = 0;
    // AGndMotorComponent::IsOnGround reads no floating-point argument (only the word at 0x80
    // and the two floats at 0x84/0x88), and the callers pass none: this
    // slot takes no argument.
    virtual TBOOL IsOnGround() = 0;
    virtual TBOOL IsOnTerrain() = 0;
    virtual void GetVelocity(TVector4 &a_rOut) = 0;
    virtual void SetVelocity(const TVector4 &a_rVec) = 0;
    virtual void SetGroundFriction(TFLOAT a_fFriction) = 0;
    virtual void SetGroundTraction(TFLOAT a_fTraction) = 0;
    virtual TFLOAT GetFriction() = 0;
    virtual TFLOAT GetTraction() = 0;
    virtual const TVector4 &GetMoveDirection() = 0;
    virtual TVector4 &GetFacing() = 0;
    virtual void SetFacing(const TVector4 &a_rVec) = 0;
    virtual void StopImmediate() = 0;
    // AGndMotorComponent's reads only the second and third arguments.
    virtual TINT MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType) = 0;
    // Every caller passes its delta time in f1 (ADanny passes 0.0f, AGhostPirate 0.7f).
    virtual void SetStick(const TVector2 &a_rVec, TFLOAT a_fDeltaTime);
    virtual void Jump(TINT a_iForce);
    virtual void Push(const TVector4 &a_rVec, TFLOAT a_fTime, TFLOAT a_fMinSpeedY);
    virtual TFLOAT GetPushTime() = 0;
    virtual TINT CanJump();
    virtual void SetJumpDisabled(TINT a_iDisabled);
    virtual void SetPushForce(const TVector4 &a_rVec, TFLOAT a_fTime);
    virtual const TVector4 &GetJumpOverride();
    virtual TINT IsMovementLocked() = 0;
    virtual void SetMovementLocked(TINT a_iLocked) = 0;
    virtual TBOOL IsGravityEnabled() = 0;
    virtual void SetGravityDisabled(bool a_bDisabled) = 0;
    virtual TBOOL IsSlidingEnabled() = 0;
    virtual void SetSlidingDisabled(bool a_bDisabled) = 0;
    virtual void SetGravityScale(TFLOAT a_fScale) = 0;
    virtual void SetFaceVelocity(TINT a_iFaceVelocity) = 0;
    virtual void SetSteeringEnabled(TINT a_iEnabled);
    virtual TINT IsSteeringEnabled();
    virtual TVector4 GetGroundNormal() = 0;
};

// Inline, emitted after AMotorComponent.cpp's static initialiser.
inline void AMotorComponent::SetStick(const TVector2 &a_rVec, TFLOAT a_fDeltaTime) {}
inline void AMotorComponent::Jump(TINT a_iForce) {}
inline void AMotorComponent::Push(const TVector4 &a_rVec, TFLOAT a_fTime, TFLOAT a_fMinSpeedY) {}
inline TINT AMotorComponent::CanJump() { return 0; }
inline void AMotorComponent::SetJumpDisabled(TINT a_iDisabled) {}
inline void AMotorComponent::SetPushForce(const TVector4 &a_rVec, TFLOAT a_fTime) {}
inline const TVector4 &AMotorComponent::GetJumpOverride() { return TVector4::VEC_ZERO; }
inline void AMotorComponent::SetSteeringEnabled(TINT a_iEnabled) {}
inline TINT AMotorComponent::IsSteeringEnabled() { return 0; }

#endif
