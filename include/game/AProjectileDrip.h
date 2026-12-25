#ifndef GAME_APROJECTILEDRIP_H
#define GAME_APROJECTILEDRIP_H

#include "game/AParticle.h"
#include "game/AProjectile.h"

// A 0x60-byte projectile named by the unit's "AProjectileDrip" string: an
// AProjectile with a target vector at 0x20, a target particle at 0x44, two
// tuning floats at 0x48/0x4C and a sound index at 0x50. Its update traces a
// line to the ground and plays a splash there. The code is in
// src/game/AProjectileDrip.cpp.
class AProjectileDrip : public AProjectile {
    TDECLARE_CLASS();

public:
    AProjectileDrip();
    virtual ~AProjectileDrip();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    // Stand-in for a function the original's linker removed. Its -1.0
    // constant stays in .rodata before the vtable.
    TSTRIPPED TFLOAT StrippedNegOne();


    // ADripEmitter passes 0, the particle, its gravity, friction and type
    // (the type is evaluated first, so it is the last argument).
    void SetUp(ACollisionObject *a_pIgnoredObject, AParticle *a_pUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2);

    ACollisionObject *m_pIgnoredObject;        // 0x40
    AParticle *m_pParticle;   // 0x44
    TFLOAT m_fGravity;       // 0x48
    TFLOAT m_fDrag;       // 0x4C
    TINT m_iSplashType;         // 0x50
    TUINT8 m_aUnk54[0xC];  // 0x54
};

#endif
