#ifndef GAME_AGNDMOTORCOMPONENT_H
#define GAME_AGNDMOTORCOMPONENT_H

#include "game/AMotorComponent.h"
#include "game/TUnk7F1ACC00.h"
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
    virtual void Unk7(TBOOL a_bVisible);
    virtual void Unk8() __asm__("fn_7F0B9DD8");
    virtual void Unk9(TFLOAT a_fDeltaTime) __asm__("fn_7F0B9224");

    // The speed: the velocity's length in the XZ plane.
    virtual TFLOAT Unk11() __asm__("fn_7F0BADA4");
    virtual TFLOAT Unk12() __asm__("fn_7F0BAB20");
    virtual void Unk13(TFLOAT a_fUnk) __asm__("fn_7F0BAC74");
    virtual TINT Unk14(TFLOAT a_fUnk, void *a_pUnk) __asm__("fn_7F0BA594");
    virtual TBOOL Unk15() __asm__("fn_7F0BAB28");
    // m_iUnk80 is 1.
    virtual TBOOL Unk16() __asm__("fn_7F0BAB64");
    virtual void Unk17(TVector4 &a_rOut) __asm__("fn_7F0BAD4C");
    virtual void Unk18(const TVector4 &a_rVec) __asm__("fn_7F0BAD74");
    virtual void Unk19(TFLOAT a_fUnk) __asm__("fn_7F0BADD0");
    virtual void Unk20(TFLOAT a_fUnk) __asm__("fn_7F0BADD8");
    virtual TFLOAT Unk21() __asm__("fn_7F0BAC7C");
    virtual TFLOAT Unk22() __asm__("fn_7F0BACD0");
    virtual const TVector4 &Unk23() __asm__("fn_7F0BADC8");
    virtual TVector4 &Unk24() __asm__("fn_7F0BAD9C");
    virtual void Unk25(const TVector4 &a_rVec) __asm__("fn_7F0BAD24");
    virtual void Unk26() __asm__("fn_7F0B94C8");
    // Moves towards a_rcGoal: a_eMoveType 0 walks (slot 52), 1 jumps, 2
    // flies; 0 for any other type.
    virtual TINT Unk27(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType);
    // Stores the vector's two values at 0x40 and 0x48.
    virtual void Unk7F0BB14C(const TVector2 &a_rVec, TFLOAT a_fDeltaTime) __asm__("fn_7F0B94B4");
    virtual void Unk7F0BB150(TINT a_iUnk) __asm__("fn_7F0B9F88");
    virtual void Unk7F0BB154(const TVector4 &a_rVec, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F0BA4B8");
    virtual TFLOAT Unk31() __asm__("fn_7F0BABAC");
    virtual TINT Unk7F0BB158() __asm__("fn_7F0BA29C");
    virtual void Unk7F0BB160(TINT a_iUnk) __asm__("fn_7F0BAC5C");
    virtual void Unk7F0BB164(const TVector4 &a_rVec, TFLOAT a_fUnk) __asm__("fn_7F0BA568");
    virtual const TVector4 &Unk7F0BB168() __asm__("fn_7F0BABA4");
    virtual TINT Unk36() __asm__("fn_7F0BABF0");
    virtual void Unk37(TINT a_iUnk) __asm__("fn_7F0BABF8");
    virtual TBOOL Unk38() __asm__("fn_7F0BAC20");
    virtual void Unk39(bool a_bUnk) __asm__("fn_7F0BAC28");
    virtual TBOOL Unk40() __asm__("fn_7F0BAC34");
    virtual void Unk41(bool a_bUnk) __asm__("fn_7F0BAC3C");
    virtual void Unk42(TFLOAT a_fUnk) __asm__("fn_7F0BAC00");
    virtual void Unk43(TINT a_iUnk) __asm__("fn_7F0BAC08");
    virtual void Unk7F0BB174(TINT a_iUnk) __asm__("fn_7F0BAC10");
    virtual TINT Unk7F0BB178() __asm__("fn_7F0BAC18");
    virtual TVector4 Unk46() __asm__("fn_7F0BAB78");
    // Slot 47: clears the push (0x110 and 0x120).
    virtual void Unk7F0BABB4() __asm__("fn_7F0BABB4");
    // Slot 48: stores !a_iUnk at 0x140 (ADanny's state 0x13 turns it on and off).
    virtual void Unk7F0BAC48(bool a_bUnk) __asm__("fn_7F0BAC48");
    virtual TINT Unk7F0BAC54() __asm__("fn_7F0BAC54");
    virtual TINT Unk7F0BAC64() __asm__("fn_7F0BAC64");
    virtual void Unk7F0BAC6C(TINT a_iUnk) __asm__("fn_7F0BAC6C");
    virtual void Unk7F0B6F5C() __asm__("fn_7F0B6F5C");
    // Slot 53: the walk of Unk27 (Unk27 passes its goal and delta time on):
    // turns and speeds up towards the goal, then asks the move probe
    // (CheckGroundMove) whether the step is free.
    virtual TINT Unk7F0B957C(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime) __asm__("fn_7F0B957C");

    // Pushes the owner out of an entity it overlaps, along the axis of the
    // smallest overlap, then tries the spots around it (fn_7F0B6D54).
    void Unk7F0B6918() __asm__("fn_7F0B6918");
    // Tries the next spot around the owner (a_riTry counts the tries: 16
    // directions on 6 rings); -1 once the owner has been moved there.
    void Unk7F0B6D54(TINT &a_riTry);
    void Unk7F0B7290(TFLOAT a_fDeltaTime) __asm__("fn_7F0B7290");
    void Unk7F0B856C(TFLOAT a_fDeltaTime) __asm__("fn_7F0B856C");
    // Moves the owner to a_rcPosition; a move in X/Z turns m_vUnk50 that way.
    void Unk7F0B717C(const TVector4 &a_rcPosition);
    // The owner's AI behaviour picks fn_7F0B856C or fn_7F0B7290 (fn_7F0B8FF8
    // passes its delta time on).
    void Unk7F0B8EA0(TFLOAT a_fDeltaTime);
    // Follows the jump curve m_oJump while it runs.
    void Unk7F0B8EDC(TFLOAT a_fDeltaTime);
    // Moves the owner by the velocity against the world and tells the
    // entities hit (their slots 32 and 33).
    void Unk7F0B8BC0(TFLOAT a_fDeltaTime) __asm__("fn_7F0B8BC0");
    void Unk7F0B8FF8(TFLOAT a_fDeltaTime) __asm__("fn_7F0B8FF8");
    // Steers the X/Z velocity towards a_rcDirection.
    void Unk7F0B90F8(TFLOAT a_fDeltaTime, const TVector4 &a_rcDirection);
    // Empty.
    void Unk7F0BAA7C();
    // Whether a_pEntity is a trampoline-like prop (an anemone asks its slot
    // 85).
    TBOOL Unk7F0BA184(ANTWorldEntity *a_pEntity);
    // The jump and the flight of Unk27.
    TINT Unk7F0B9AEC(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime) __asm__("fn_7F0B9AEC");
    TINT Unk7F0BA764(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime) __asm__("fn_7F0BA764");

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
    AAIMoveProbe *m_pMoveProbe;   // 0x7C: the owner's (Unk8 finds it)
    TINT m_iUnk80;                // 0x80
    TFLOAT m_fUnk84;              // 0x84: -1
    TFLOAT m_fUnk88;              // 0x88
    ANTWorldEntity *m_pUnk8C;     // 0x8C: the entity stood on (APlayerBehaviour checks it)
    TVector4 m_vUnk90;            // 0x90: Unk46 returns it
    TVector4 m_vUnkA0;            // 0xA0
    TFLOAT m_fUnkB0;              // 0xB0: m_vUnkA0's time
    TUINT8 m_aUnkB4[0xC0 - 0xB4]; // 0xB4
    TUnk7F1ACC00 m_oJump;         // 0xC0: the jump's trajectory
    TINT m_iUnk100;               // 0x100
    TFLOAT m_fUnk104;             // 0x104: 1
    TINT m_iUnk108;               // 0x108: -1
    TINT m_iUnk10C;               // 0x10C: -1
    TFLOAT m_fUnk110;             // 0x110: the push's time
    TUINT8 m_aUnk114[0xC];        // 0x114
    TVector4 m_vUnk120;           // 0x120: the push
    TBOOL m_bUnk130;              // 0x130: 1
    TBOOL m_bUnk134;              // 0x134: 1
    TBOOL m_bUnk138;              // 0x138: 1 (Unk39 stores the opposite)
    TBOOL m_bUnk13C;              // 0x13C: 1 (Unk41 stores the opposite)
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

inline TFLOAT AGndMotorComponent::Unk12() { return m_fUnk60; }
inline TBOOL AGndMotorComponent::Unk15()
{
    TBOOL bResult = TFALSE;
    if (m_iUnk80 > 0)
        bResult = m_fUnk84 <= m_fUnk88 * g_fUnk801981D0 + g_fUnk80195A9C;
    return bResult;
}
inline TBOOL AGndMotorComponent::Unk16() { return m_iUnk80 == 1; }
inline TVector4 AGndMotorComponent::Unk46() { return m_vUnk90; }
inline const TVector4 &AGndMotorComponent::Unk7F0BB168() { return m_vUnkA0; }
inline TFLOAT AGndMotorComponent::Unk31() { return m_fUnk110; }
inline void AGndMotorComponent::Unk7F0BABB4()
{
    m_fUnk110 = 0.0f;
    m_vUnk120 = TVector4::VEC_ZERO;
}
inline TINT AGndMotorComponent::Unk36() { return m_iUnk100; }
inline void AGndMotorComponent::Unk37(TINT a_iUnk) { m_iUnk100 = a_iUnk; }
inline void AGndMotorComponent::Unk42(TFLOAT a_fUnk) { m_fUnk104 = a_fUnk; }
inline void AGndMotorComponent::Unk43(TINT a_iUnk) { m_bUnk130 = a_iUnk; }
inline void AGndMotorComponent::Unk7F0BB174(TINT a_iUnk) { m_bUnk134 = a_iUnk; }
inline TINT AGndMotorComponent::Unk7F0BB178() { return m_bUnk134; }
inline TBOOL AGndMotorComponent::Unk38() { return m_bUnk138; }
inline void AGndMotorComponent::Unk39(bool a_bUnk) { m_bUnk138 = !a_bUnk; }
inline TBOOL AGndMotorComponent::Unk40() { return m_bUnk13C; }
inline void AGndMotorComponent::Unk41(bool a_bUnk) { m_bUnk13C = !a_bUnk; }
inline void AGndMotorComponent::Unk7F0BAC48(bool a_bUnk) { m_bUnk140 = !a_bUnk; }
inline TINT AGndMotorComponent::Unk7F0BAC54() { return m_bUnk140; }
inline void AGndMotorComponent::Unk7F0BB160(TINT a_iUnk) { m_iUnk144 = a_iUnk; }
inline TINT AGndMotorComponent::Unk7F0BAC64() { return m_iUnk144; }
inline void AGndMotorComponent::Unk7F0BAC6C(TINT a_iUnk) { m_iUnk168 = a_iUnk; }
inline void AGndMotorComponent::Unk13(TFLOAT a_fUnk) { m_fUnk60 = a_fUnk; }
inline TFLOAT AGndMotorComponent::Unk21()
{
    if (Unk15())
        return m_fUnk68;
    return m_fUnk6C;
}
inline TFLOAT AGndMotorComponent::Unk22()
{
    if (Unk15())
        return m_fUnk74;
    return m_fUnk78;
}
inline void AGndMotorComponent::Unk25(const TVector4 &a_rVec) { m_vUnk20 = a_rVec; }
inline void AGndMotorComponent::Unk17(TVector4 &a_rOut) { a_rOut = m_vVelocity; }
inline void AGndMotorComponent::Unk18(const TVector4 &a_rVec) { m_vVelocity = a_rVec; }
inline TVector4 &AGndMotorComponent::Unk24() { return m_vUnk20; }
inline TFLOAT AGndMotorComponent::Unk11() { return m_vVelocity.MagnitudeXZ(); }
inline const TVector4 &AGndMotorComponent::Unk23() { return m_vUnk50; }
inline void AGndMotorComponent::Unk19(TFLOAT a_fUnk) { m_fUnk68 = a_fUnk; }
inline void AGndMotorComponent::Unk20(TFLOAT a_fUnk) { m_fUnk74 = a_fUnk; }

#endif
