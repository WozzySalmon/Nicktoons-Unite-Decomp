#ifndef GAME_APROJECTILEDEBRIS_H
#define GAME_APROJECTILEDEBRIS_H

#include "game/AProjectile.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "toshi/TRef.h"

// A 0x70-byte, 16-aligned projectile that throws itself along a vector,
// bounces off surfaces and spins the model instance it draws with. The code
// is in src/game/AProjectileDebris.cpp. The two functions with address names
// set the model from a position and a particle effect name.
class AProjectileDebris : public AProjectile {
    TDECLARE_CLASS();
    // Stand-ins for inline members removed by the original linker; their
    // constants remain in this unit's .rodata (TSTRIPPED, Defines.h).
    static const TCHAR *UnkStripped1() TSTRIPPED;
    static TFLOAT UnkStripped2() TSTRIPPED;

public:
    AProjectileDebris();
    virtual ~AProjectileDebris();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20);
    virtual void Finish();
    virtual void OnLifeTimeEnd();

    void SetModel(const TString8 &a_rName, const TVector4 &a_rVec, const TVector4 &a_rDir);
    void SetMaterial(TINT a_iMaterial, TVector4 a_vScale);

    ANTWorldEntity *m_pThrower;     // 0x40: the entity the debris was thrown by
    TRef<AModelInstance> m_pModel; // 0x44: its counted model instance
    TINT m_iAlive;                // 0x48: 1 while the debris is alive
    TINT m_iBounces;                // 0x4C: bounce count
    TVector4 m_vScale;            // 0x50
    TFLOAT m_fSpin;              // 0x60: model spin
    TFLOAT m_fAngleY;              // 0x64
    TFLOAT m_fAngleZ;              // 0x68
    TFLOAT m_fFade;              // 0x6C: model fade, clamped to [0, 1]
};

#endif
