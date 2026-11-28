#ifndef GAME_APARTICLEAGETEST_H
#define GAME_APARTICLEAGETEST_H

#include "game/AParticleTest.h"
#include "game/AParticle.h"

// Passes particles whose age is in [MinAge, MaxAge) (0x10 bytes); a
// MaxAge of -1 (the default) means no upper end, and the fraction then
// runs to the particle's lifetime. Its destructor is implicit; Test and
// GetFraction are inline. The code is in src/game/AParticleAgeTest.cpp.
class AParticleAgeTest : public AParticleTest {
    TDECLARE_CLASS();

public:
    AParticleAgeTest();

    virtual void Create(AParticleAffector *a_pAffector, const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
        __asm__("fn_7F238070");
    virtual TBOOL Test(const AParticle *a_pParticle) __asm__("fn_7F238188");
    virtual TFLOAT GetFraction(const AParticle *a_pParticle) __asm__("fn_7F2381DC");

    TFLOAT m_fMinAge; // 0x8: "MinAge" (required), 0 at first
    TFLOAT m_fMaxAge; // 0xC: "MaxAge" (optional), -1 at first
};

// The tests are written as `!(a < b)`: each failing comparison jumps to
// the shared `return TFALSE`.
inline TBOOL AParticleAgeTest::Test(const AParticle *a_pParticle)
{
    TFLOAT fAge = a_pParticle->m_fAge;
    if (m_fMaxAge != -1.0f) {
        if (!(fAge < m_fMinAge) && !(fAge >= m_fMaxAge))
            return TTRUE;
    } else if (fAge >= m_fMinAge)
        return TTRUE;
    return TFALSE;
}

// Both branches load the start (it is set in each).
inline TFLOAT AParticleAgeTest::GetFraction(const AParticle *a_pParticle)
{
    TFLOAT fStart, fEnd;
    if (m_fMaxAge != -1.0f) {
        fStart = m_fMinAge;
        fEnd = m_fMaxAge;
    } else {
        fStart = m_fMinAge;
        fEnd = a_pParticle->m_fLifeTime;
    }
    return (a_pParticle->m_fAge - fStart) / (fEnd - fStart);
}

#endif
