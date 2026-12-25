#ifndef GAME_ASTATICMOTOR_H
#define GAME_ASTATICMOTOR_H

#include "game/AMotorComponent.h"

// A motor that doesn't move (0x30 bytes): every function gives a zero or does
// nothing, except a vector at 0x20 (VEC_POSZ at first) that can be set and
// read. Its functions are all inline, emitted after the static initialiser in
// the order of their definitions below (not the vtable's), so they are defined
// after the class. The code is in src/game/AStaticMotor.cpp.
class AStaticMotor : public AMotorComponent {
    TDECLARE_CLASS();

public:
    AStaticMotor();
    virtual ~AStaticMotor();

    virtual TFLOAT GetCurrentSpeed();
    virtual TFLOAT GetMaxSpeed();
    virtual void SetMaxSpeed(TFLOAT a_fMaxSpeed);
    virtual TINT FindGroundContact(TFLOAT a_fDistance, void *a_pResult);
    virtual TBOOL IsOnGround();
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
    virtual TINT MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType);
    virtual void SetStick(const TVector2 &a_rVec, TFLOAT a_fDeltaTime);
    virtual void Jump(TINT a_iForce);
    virtual void Unk47();
    virtual TFLOAT GetPushTime();
    virtual void SetPushForce(const TVector4 &a_rVec, TFLOAT a_fTime);
    virtual const TVector4 &GetJumpOverride();
    virtual TINT IsMovementLocked();
    virtual void SetMovementLocked(TINT a_iLocked);
    virtual void SetGravityScale(TFLOAT a_fScale);
    virtual void SetFaceVelocity(TINT a_iFaceVelocity);
    virtual TBOOL IsGravityEnabled();
    virtual void SetGravityDisabled(bool a_bDisabled);
    virtual TBOOL IsSlidingEnabled();
    virtual void SetSlidingDisabled(bool a_bDisabled);
    virtual TVector4 GetGroundNormal();

    TUINT8 m_aUnk18[0x8]; // 0x18
    TVector4 m_vFacing;    // 0x20
};

inline TFLOAT AStaticMotor::GetCurrentSpeed() { return 0.0f; }
inline TFLOAT AStaticMotor::GetMaxSpeed() { return 0.0f; }
inline void AStaticMotor::SetMaxSpeed(TFLOAT a_fMaxSpeed) {}
inline TINT AStaticMotor::FindGroundContact(TFLOAT a_fDistance, void *a_pResult) { return 0; }
inline TBOOL AStaticMotor::IsOnGround() { return TFALSE; }
inline TBOOL AStaticMotor::IsOnTerrain() { return TFALSE; }
inline void AStaticMotor::GetVelocity(TVector4 &a_rOut) { a_rOut = TVector4::VEC_ZERO; }
inline void AStaticMotor::SetVelocity(const TVector4 &a_rVec) {}
inline void AStaticMotor::SetGroundFriction(TFLOAT a_fFriction) {}
inline void AStaticMotor::SetGroundTraction(TFLOAT a_fTraction) {}
inline TFLOAT AStaticMotor::GetFriction() { return 0.0f; }
inline TFLOAT AStaticMotor::GetTraction() { return 0.0f; }
inline const TVector4 &AStaticMotor::GetMoveDirection() { return TVector4::VEC_ZERO; }
inline TVector4 &AStaticMotor::GetFacing() { return m_vFacing; }
inline void AStaticMotor::SetFacing(const TVector4 &a_rVec) { m_vFacing = a_rVec; }
inline void AStaticMotor::StopImmediate() {}
inline TINT AStaticMotor::MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType) { return 0; }
inline void AStaticMotor::SetStick(const TVector2 &a_rVec, TFLOAT a_fDeltaTime) {}
inline void AStaticMotor::Jump(TINT a_iForce) {}
inline void AStaticMotor::Unk47() {}
inline TFLOAT AStaticMotor::GetPushTime() { return 0.0f; }
inline void AStaticMotor::SetPushForce(const TVector4 &a_rVec, TFLOAT a_fTime) {}
inline const TVector4 &AStaticMotor::GetJumpOverride() { return TVector4::VEC_ZERO; }
inline TINT AStaticMotor::IsMovementLocked() { return 1; }
inline void AStaticMotor::SetMovementLocked(TINT a_iLocked) {}
inline void AStaticMotor::SetGravityScale(TFLOAT a_fScale) {}
inline void AStaticMotor::SetFaceVelocity(TINT a_iFaceVelocity) {}
inline TBOOL AStaticMotor::IsGravityEnabled() { return TFALSE; }
inline void AStaticMotor::SetGravityDisabled(bool a_bDisabled) {}
inline TBOOL AStaticMotor::IsSlidingEnabled() { return TFALSE; }
inline void AStaticMotor::SetSlidingDisabled(bool a_bDisabled) {}
// Returned through a reference: `return TVector4::VEC_NEGY` loads the first
// word before taking the vector's address.
inline TVector4 AStaticMotor::GetGroundNormal()
{
    const TVector4 &rVec = TVector4::VEC_NEGY;
    return rVec;
}

#endif
