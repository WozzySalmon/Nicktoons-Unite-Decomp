#ifndef GAME_APARTICLETEST_H
#define GAME_APARTICLETEST_H

#include "toshi/TObject.h"

class PProperties;
class AParticle;
class AParticleAffector;
class AParticleEmitterType;

// A test of a particle (8 bytes), the base of AParticleAgeTest and
// AParticleAgeFractionTest. No Toshi decomp has it, so the functions keep
// their addresses' names, and the C++ names are guesses from the
// subclasses' versions. The code is in src/game/AParticleTest.cpp.
class AParticleTest : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AParticleTest() {}

    // Reads the test's properties (here only keeps the affector). The
    // affector (include/game/AParticleAffector.h) passes itself, its "Test"
    // block and the emitter type that made the affector.
    virtual void Create(AParticleAffector *a_pAffector, const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
        __asm__("fn_7F23854C");
    // Whether the particle passes the test.
    virtual TBOOL Test(const AParticle *a_pParticle) = 0;
    // Where the particle is in the test's range (0 at the start, 1 at the end).
    virtual TFLOAT GetFraction(const AParticle *a_pParticle) __asm__("fn_7F23861C");

    AParticleAffector *m_pAffector; // 0x4: the affector that made the test
};

// Inline, emitted after the static initialiser (after the destructor).
inline TFLOAT AParticleTest::GetFraction(const AParticle *a_pParticle)
{
    return 0.0f;
}

#endif
