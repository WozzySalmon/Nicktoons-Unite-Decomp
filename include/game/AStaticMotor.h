#ifndef GAME_ASTATICMOTOR_H
#define GAME_ASTATICMOTOR_H

#include "game/AMotorComponent.h"

// A motor that doesn't move (0x30 bytes): every function gives a zero or
// does nothing, except a vector at 0x20 (VEC_POSZ at first) that can be set
// and read. Its functions are all inline, emitted after the static
// initialiser in the order of their definitions below (not the vtable's),
// and keep their addresses' names, so they are defined after the class. The code is in
// src/game/AStaticMotor.cpp.
class AStaticMotor : public AMotorComponent {
    TDECLARE_CLASS();

public:
    AStaticMotor();
    virtual ~AStaticMotor();

    virtual TFLOAT GetCurrentSpeed();
    virtual TFLOAT GetMaxSpeed();
    virtual void SetMaxSpeed(TFLOAT a_fUnk);
    virtual TINT FindGroundContact(TFLOAT a_fUnk, void *a_pUnk);
    virtual TBOOL IsOnGround();
    virtual TBOOL IsOnTerrain();
    virtual void GetVelocity(TVector4 &a_rOut);
    virtual void SetVelocity(const TVector4 &a_rVec);
    virtual void SetGroundFriction(TFLOAT a_fUnk);
    virtual void SetGroundTraction(TFLOAT a_fUnk);
    virtual TFLOAT GetFriction();
    virtual TFLOAT GetTraction();
    virtual const TVector4 &GetMoveDirection();
    virtual TVector4 &GetFacing();
    virtual void SetFacing(const TVector4 &a_rVec);
    virtual void StopImmediate();
    virtual TINT MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType);
    virtual void SetStick(const TVector2 &a_rVec, TFLOAT a_fDeltaTime);
    virtual void Jump(TINT a_iUnk);
    virtual void Unk47();
    virtual TFLOAT GetPushTime();
    virtual void SetPushForce(const TVector4 &a_rVec, TFLOAT a_fUnk);
    virtual const TVector4 &GetJumpOverride();
    virtual TINT IsMovementLocked();
    virtual void SetMovementLocked(TINT a_iUnk);
    virtual void SetGravityScale(TFLOAT a_fUnk);
    virtual void SetFaceVelocity(TINT a_iUnk);
    virtual TBOOL IsGravityEnabled();
    virtual void SetGravityDisabled(bool a_bUnk);
    virtual TBOOL IsSlidingEnabled();
    virtual void SetSlidingDisabled(bool a_bUnk);
    virtual TVector4 GetGroundNormal();

    TUINT8 m_aUnk18[0x8]; // 0x18
    TVector4 m_vFacing;    // 0x20
};

inline TFLOAT AStaticMotor::GetCurrentSpeed() { return 0.0f; }
inline TFLOAT AStaticMotor::GetMaxSpeed() { return 0.0f; }
inline void AStaticMotor::SetMaxSpeed(TFLOAT a_fUnk) {}
inline TINT AStaticMotor::FindGroundContact(TFLOAT a_fUnk, void *a_pUnk) { return 0; }
inline TBOOL AStaticMotor::IsOnGround() { return TFALSE; }
inline TBOOL AStaticMotor::IsOnTerrain() { return TFALSE; }
inline void AStaticMotor::GetVelocity(TVector4 &a_rOut) { a_rOut = TVector4::VEC_ZERO; }
inline void AStaticMotor::SetVelocity(const TVector4 &a_rVec) {}
inline void AStaticMotor::SetGroundFriction(TFLOAT a_fUnk) {}
inline void AStaticMotor::SetGroundTraction(TFLOAT a_fUnk) {}
inline TFLOAT AStaticMotor::GetFriction() { return 0.0f; }
inline TFLOAT AStaticMotor::GetTraction() { return 0.0f; }
inline const TVector4 &AStaticMotor::GetMoveDirection() { return TVector4::VEC_ZERO; }
inline TVector4 &AStaticMotor::GetFacing() { return m_vFacing; }
inline void AStaticMotor::SetFacing(const TVector4 &a_rVec) { m_vFacing = a_rVec; }
inline void AStaticMotor::StopImmediate() {}
inline TINT AStaticMotor::MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType) { return 0; }
inline void AStaticMotor::SetStick(const TVector2 &a_rVec, TFLOAT a_fDeltaTime) {}
inline void AStaticMotor::Jump(TINT a_iUnk) {}
inline void AStaticMotor::Unk47() {}
inline TFLOAT AStaticMotor::GetPushTime() { return 0.0f; }
inline void AStaticMotor::SetPushForce(const TVector4 &a_rVec, TFLOAT a_fUnk) {}
inline const TVector4 &AStaticMotor::GetJumpOverride() { return TVector4::VEC_ZERO; }
inline TINT AStaticMotor::IsMovementLocked() { return 1; }
inline void AStaticMotor::SetMovementLocked(TINT a_iUnk) {}
inline void AStaticMotor::SetGravityScale(TFLOAT a_fUnk) {}
inline void AStaticMotor::SetFaceVelocity(TINT a_iUnk) {}
inline TBOOL AStaticMotor::IsGravityEnabled() { return TFALSE; }
inline void AStaticMotor::SetGravityDisabled(bool a_bUnk) {}
inline TBOOL AStaticMotor::IsSlidingEnabled() { return TFALSE; }
inline void AStaticMotor::SetSlidingDisabled(bool a_bUnk) {}
// Returned through a reference: `return TVector4::VEC_NEGY` loads the first
// word before taking the vector's address.
inline TVector4 AStaticMotor::GetGroundNormal()
{
    const TVector4 &rVec = TVector4::VEC_NEGY;
    return rVec;
}

#endif
