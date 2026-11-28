#ifndef GAME_APARTICLETEST_H
#define GAME_APARTICLETEST_H

#include "toshi/TObject.h"

class PProperties;

// A particle as the tests see it: they only read its age and its lifetime.
// Its type is unknown.
struct TUnkParticle {
    TUINT8 m_aUnk00[0x54];
    TFLOAT m_fAge;      // 0x54
    TFLOAT m_fLifeTime; // 0x58
};

// A test of a particle (8 bytes), the base of AParticleAgeTest and
// AParticleAgeFractionTest. No Toshi decomp has it, so the functions keep
// their addresses' names, and the C++ names are guesses from the
// subclasses' versions. The code is in src/game/AParticleTest.cpp.
class AParticleTest : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AParticleTest() {}

    // Reads the test's properties (here only stores a_iUnk).
    virtual void Create(TINT a_iUnk, const PProperties *a_pProperties) __asm__("fn_7F23854C");
    // Whether the particle passes the test.
    virtual TBOOL Test(const TUnkParticle *a_pParticle) = 0;
    // Where the particle is in the test's range (0 at the start, 1 at the end).
    virtual TFLOAT GetFraction(const TUnkParticle *a_pParticle) __asm__("fn_7F23861C");

    TINT m_iUnk4; // 0x4
};

// Inline, emitted after the static initialiser (after the destructor).
inline TFLOAT AParticleTest::GetFraction(const TUnkParticle *a_pParticle)
{
    return 0.0f;
}

#endif
