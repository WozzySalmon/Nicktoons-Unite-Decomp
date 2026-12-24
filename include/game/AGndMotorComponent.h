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
extern const TFLOAT g_fUnk801981D0 __asm__("lbl_801981D0");
extern TFLOAT g_fUnk80195A9C __asm__("lbl_80195A9C");

// The motor component at AActor::m_pMotor, and the component the owner's
// list is searched for (0x190 bytes): it moves its owner (an
// ANTWorldEntity, ANTEntityComponent's m_pUnk0C) on the ground, with a
// velocity (0x30), gravity and the AI's walk, jump and fly goals. de Blob's
// AGndMotorComponent (OpenToshi) is a relative with another layout. The
// code is in src/game/Unk7F0B6614.cpp; the functions not written yet keep
// their addresses' names. The inline virtual functions are emitted after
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
    virtual void SetMaxSpeed(TFLOAT a_fUnk);
    virtual TINT FindGroundContact(TFLOAT a_fUnk, void *a_pUnk) __asm__("fn_7F0BA594");
    virtual TBOOL IsOnGround();
    // m_iUnk80 is 1.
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
    // Moves towards a_rcGoal: a_eMoveType 0 walks (slot 52), 1 jumps, 2
    // flies; 0 for any other type.
    virtual TINT MoveToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType);
    // Stores the vector's two values at 0x40 and 0x48.
    virtual void SetStick(const TVector2 &a_rVec, TFLOAT a_fDeltaTime);
    virtual void Jump(TINT a_iUnk);
    virtual void Push(const TVector4 &a_rVec, TFLOAT a_fUnk1, TFLOAT a_fUnk2);
    virtual TFLOAT GetPushTime();
    virtual TINT CanJump();
    virtual void Unk7F0BB160(TINT a_iUnk);
    virtual void SetPushForce(const TVector4 &a_rVec, TFLOAT a_fUnk);
    virtual const TVector4 &Unk7F0BB168();
    virtual TINT IsMovementLocked();
    virtual void SetMovementLocked(TINT a_iUnk);
    virtual TBOOL IsGravityEnabled();
    virtual void SetGravityDisabled(bool a_bUnk);
    virtual TBOOL IsSlidingEnabled();
    virtual void SetSlidingDisabled(bool a_bUnk);
    virtual void SetGravityScale(TFLOAT a_fUnk);
    virtual void SetFaceVelocity(TINT a_iUnk);
    virtual void Unk7F0BB174(TINT a_iUnk);
    virtual TINT Unk7F0BB178();
    virtual TVector4 GetGroundNormal();
    // Slot 47: clears the push (0x110 and 0x120).
    virtual void Unk7F0BABB4();
    // Slot 48: stores !a_iUnk at 0x140 (ADanny's state 0x13 turns it on and off).
    virtual void Unk7F0BAC48(bool a_bUnk);
    virtual TINT Unk7F0BAC54();
    virtual TINT Unk7F0BAC64();
    virtual void Unk7F0BAC6C(TINT a_iUnk);
    virtual void CheckGround();
    // Slot 53: the walk of MoveToGoal (MoveToGoal passes its goal and delta time on):
    // turns and speeds up towards the goal, then asks the move probe
    // (CheckGroundMove) whether the step is free.
    virtual TINT WalkToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime) __asm__("fn_7F0B957C");

    // Pushes the owner out of an entity it overlaps, along the axis of the
    // smallest overlap, then tries the spots around it (fn_7F0B6D54).
    void PushOutOfEntity();
    // Tries the next spot around the owner (a_riTry counts the tries: 16
    // directions on 6 rings); -1 once the owner has been moved there.
    void TrySpotAround(TINT &a_riTry);
    void UpdatePlayerVelocity(TFLOAT a_fDeltaTime) __asm__("fn_7F0B7290");
    void UpdateAIVelocity(TFLOAT a_fDeltaTime) __asm__("fn_7F0B856C");
    // Moves the owner to a_rcPosition; a move in X/Z turns m_vUnk50 that way.
    void MoveOwnerTo(const TVector4 &a_rcPosition);
    // The owner's AI behaviour picks fn_7F0B856C or fn_7F0B7290 (fn_7F0B8FF8
    // passes its delta time on).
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
    TINT JumpToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime) __asm__("fn_7F0B9AEC");
    TINT FlyToGoal(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime) __asm__("fn_7F0BA764");

    // The owner (ANTEntityComponent's m_pUnk0C).
    TSTRIPPED ANTCharEntity *GetOwner();

    TUINT8 m_aUnk18[0x20 - 0x18]; // 0x18
    TVector4 m_vUnk20;            // 0x20: VEC_POSX at first
    TVector4 m_vVelocity;         // 0x30: VEC_POSX at first
    TVector4 m_vUnk40;            // 0x40: VEC_POSX at first
    TVector4 m_vUnk50;            // 0x50: VEC_POSX at first
    TFLOAT m_fUnk60;              // 0x60: 0.75
    TFLOAT m_fUnk64;              // 0x64: 0, kept at most m_fUnk60
    TFLOAT m_fUnk68;              // 0x68: from the motor data
    TFLOAT m_fUnk6C;              // 0x6C: from the motor data
    TFLOAT m_fUnk70;              // 0x70: 20
    TFLOAT m_fUnk74;              // 0x74: from the motor data
    TFLOAT m_fUnk78;              // 0x78: 1
    AAIMoveProbe *m_pMoveProbe;   // 0x7C: the owner's (ResetComponent finds it)
    TINT m_iUnk80;                // 0x80
    TFLOAT m_fUnk84;              // 0x84: -1
    TFLOAT m_fUnk88;              // 0x88
    ANTWorldEntity *m_pUnk8C;     // 0x8C: the entity stood on (APlayerBehaviour checks it)
    TVector4 m_vUnk90;            // 0x90: GetGroundNormal returns it
    TVector4 m_vUnkA0;            // 0xA0
    TFLOAT m_fUnkB0;              // 0xB0: m_vUnkA0's time
    TUINT8 m_aUnkB4[0xC0 - 0xB4]; // 0xB4
    AAIJumpTrajectory m_oJump;         // 0xC0: the jump's trajectory
    TINT m_iUnk100;               // 0x100
    TFLOAT m_fUnk104;             // 0x104: 1
    TINT m_iUnk108;               // 0x108: -1
    TINT m_iUnk10C;               // 0x10C: -1
    TFLOAT m_fUnk110;             // 0x110: the push's time
    TUINT8 m_aUnk114[0xC];        // 0x114
    TVector4 m_vUnk120;           // 0x120: the push
    TBOOL m_bUnk130;              // 0x130: 1
    TBOOL m_bUnk134;              // 0x134: 1
    TBOOL m_bUnk138;              // 0x138: 1 (SetGravityDisabled stores the opposite)
    TBOOL m_bUnk13C;              // 0x13C: 1 (SetSlidingDisabled stores the opposite)
    TBOOL m_bUnk140;              // 0x140: 1 (slot 48 stores the opposite)
    TINT m_iUnk144;               // 0x144
    TFLOAT m_fUnk148;             // 0x148
    TUINT8 m_aUnk14C[0x4];        // 0x14C
    TVector4 m_vUnk150;           // 0x150
    TFLOAT m_fUnk160;             // 0x160: the delta time of the last move
    TINT m_iUnk164;               // 0x164: the type of the last move
    TINT m_iUnk168;               // 0x168
    TINT m_iUnk16C;               // 0x16C: read by AWeaponQuarterBackGear
    TVector4 m_vUnk170;           // 0x170: read by AWeaponQuarterBackGear
    TINT m_iUnk180;               // 0x180
    TUINT8 m_aUnk184[0x190 - 0x184];
};

inline ANTCharEntity *AGndMotorComponent::GetOwner() { return (ANTCharEntity *)m_pUnk0C; }

inline TFLOAT AGndMotorComponent::GetMaxSpeed() { return m_fUnk60; }
inline TBOOL AGndMotorComponent::IsOnGround()
{
    TBOOL bResult = TFALSE;
    if (m_iUnk80 > 0)
        bResult = m_fUnk84 <= m_fUnk88 * g_fUnk801981D0 + g_fUnk80195A9C;
    return bResult;
}
inline TBOOL AGndMotorComponent::IsOnTerrain() { return m_iUnk80 == 1; }
inline TVector4 AGndMotorComponent::GetGroundNormal() { return m_vUnk90; }
inline const TVector4 &AGndMotorComponent::Unk7F0BB168() { return m_vUnkA0; }
inline TFLOAT AGndMotorComponent::GetPushTime() { return m_fUnk110; }
inline void AGndMotorComponent::Unk7F0BABB4()
{
    m_fUnk110 = 0.0f;
    m_vUnk120 = TVector4::VEC_ZERO;
}
inline TINT AGndMotorComponent::IsMovementLocked() { return m_iUnk100; }
inline void AGndMotorComponent::SetMovementLocked(TINT a_iUnk) { m_iUnk100 = a_iUnk; }
inline void AGndMotorComponent::SetGravityScale(TFLOAT a_fUnk) { m_fUnk104 = a_fUnk; }
inline void AGndMotorComponent::SetFaceVelocity(TINT a_iUnk) { m_bUnk130 = a_iUnk; }
inline void AGndMotorComponent::Unk7F0BB174(TINT a_iUnk) { m_bUnk134 = a_iUnk; }
inline TINT AGndMotorComponent::Unk7F0BB178() { return m_bUnk134; }
inline TBOOL AGndMotorComponent::IsGravityEnabled() { return m_bUnk138; }
inline void AGndMotorComponent::SetGravityDisabled(bool a_bUnk) { m_bUnk138 = !a_bUnk; }
inline TBOOL AGndMotorComponent::IsSlidingEnabled() { return m_bUnk13C; }
inline void AGndMotorComponent::SetSlidingDisabled(bool a_bUnk) { m_bUnk13C = !a_bUnk; }
inline void AGndMotorComponent::Unk7F0BAC48(bool a_bUnk) { m_bUnk140 = !a_bUnk; }
inline TINT AGndMotorComponent::Unk7F0BAC54() { return m_bUnk140; }
inline void AGndMotorComponent::Unk7F0BB160(TINT a_iUnk) { m_iUnk144 = a_iUnk; }
inline TINT AGndMotorComponent::Unk7F0BAC64() { return m_iUnk144; }
inline void AGndMotorComponent::Unk7F0BAC6C(TINT a_iUnk) { m_iUnk168 = a_iUnk; }
inline void AGndMotorComponent::SetMaxSpeed(TFLOAT a_fUnk) { m_fUnk60 = a_fUnk; }
inline TFLOAT AGndMotorComponent::GetFriction()
{
    if (IsOnGround())
        return m_fUnk68;
    return m_fUnk6C;
}
inline TFLOAT AGndMotorComponent::GetTraction()
{
    if (IsOnGround())
        return m_fUnk74;
    return m_fUnk78;
}
inline void AGndMotorComponent::SetFacing(const TVector4 &a_rVec) { m_vUnk20 = a_rVec; }
inline void AGndMotorComponent::GetVelocity(TVector4 &a_rOut) { a_rOut = m_vVelocity; }
inline void AGndMotorComponent::SetVelocity(const TVector4 &a_rVec) { m_vVelocity = a_rVec; }
inline TVector4 &AGndMotorComponent::GetFacing() { return m_vUnk20; }
inline TFLOAT AGndMotorComponent::GetCurrentSpeed() { return m_vVelocity.MagnitudeXZ(); }
inline const TVector4 &AGndMotorComponent::GetMoveDirection() { return m_vUnk50; }
inline void AGndMotorComponent::SetGroundFriction(TFLOAT a_fUnk) { m_fUnk68 = a_fUnk; }
inline void AGndMotorComponent::SetGroundTraction(TFLOAT a_fUnk) { m_fUnk74 = a_fUnk; }

#endif
