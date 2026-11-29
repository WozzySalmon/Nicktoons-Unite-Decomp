#ifndef GAME_APARTICLEFRACTIONTEST_H
#define GAME_APARTICLEFRACTIONTEST_H

#include "game/AParticleTest.h"

// A test that passes a randomly chosen fraction of the particles (0xC bytes):
// "PassFraction" (default unset, required) is read by Create, and Test passes
// a particle when a random float in [0, 1) is not greater than it. The
// destructor is implicit (the inline AParticleTest destructor). The code is
// in src/game/AParticleFractionTest.cpp.
class AParticleFractionTest : public AParticleTest {
    TDECLARE_CLASS();

public:
    virtual void Create(AParticleAffector *a_pAffector, const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
        __asm__("fn_7F238318");
    virtual TBOOL Test(const AParticle *a_pParticle) __asm__("fn_7F238420");

    TFLOAT m_fPassFraction; // 0x8: "PassFraction" (required)
};

#endif
