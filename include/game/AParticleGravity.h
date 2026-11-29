#ifndef GAME_APARTICLEGRAVITY_H
#define GAME_APARTICLEGRAVITY_H

#include "game/AParticleAffector.h"
#include "toshi/TVector4.h"

// Adds gravity to a particle's velocity (AParticle's 0x20): (0, 9.8, 0, 1)
// by default, or (0, Gravity, 0, 1) when the property is present. The code
// is in src/game/AParticleGravity.cpp.
class AParticleGravity : public AParticleAffector {
    TDECLARE_CLASS();

public:
    AParticleGravity();
    virtual ~AParticleGravity() {}

    virtual void Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType) __asm__("fn_7F22E948");
    virtual void Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime) __asm__("fn_7F22E9B8");

    TUINT8 m_aUnk14[0xC]; // 0x14: padding (the original aligns the vector to 16)
    TVector4 m_vUnk20;    // 0x20
};

#endif
