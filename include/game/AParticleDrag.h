#ifndef GAME_APARTICLEDRAG_H
#define GAME_APARTICLEDRAG_H

#include "game/AParticleAffector.h"

// Slows a particle (0x1C bytes): moves its velocity towards MaxSpeed in its
// own direction, by Rate per second. Its constructor is implicit, its
// destructor inline. The code is in src/game/AParticleDrag.cpp.
class AParticleDrag : public AParticleAffector {
    TDECLARE_CLASS();

public:
    virtual ~AParticleDrag() {}

    virtual void Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType) __asm__("fn_7F22E5E4");
    virtual void Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime) __asm__("fn_7F22E634");

    TFLOAT m_fMaxSpeed; // 0x14
    TFLOAT m_fRate;     // 0x18
};

#endif
