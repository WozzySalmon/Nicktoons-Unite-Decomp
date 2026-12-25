// Unit 0x7F237CD4-0x7F237FAC (was game/AParticleAgeFractionTest.cpp):
// AParticleAgeFractionTest (include/game/AParticleAgeFractionTest.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleAgeFractionTest.h"
#include "toshi/PPropertyReader.h"

// Pooled strings (TPString8Initialiser tables fill them in).
extern TPString8 g_strMinAgeFrac __asm__("g_strMinAgeFrac");
extern TPString8 g_strMaxAgeFrac __asm__("g_strMaxAgeFrac");

TDEFINE_CLASS(AParticleAgeFractionTest, AParticleTest, 0x10000, 4);

AParticleAgeFractionTest::AParticleAgeFractionTest()
    : m_fMinAgeFrac(0.0f), m_fMaxAgeFrac(-1.0f)
{
}

void AParticleAgeFractionTest::Create(AParticleAffector *a_pAffector, const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    AParticleTest::Create(a_pAffector, a_pProperties, a_pEmitterType);
    a_pProperties->GetRequiredPropertyValue(m_fMinAgeFrac, g_strMinAgeFrac);
    a_pProperties->GetOptionalPropertyValue(m_fMaxAgeFrac, g_strMaxAgeFrac);
}

// As AParticleAgeTest's (include/game/AParticleAgeTest.h).
TBOOL AParticleAgeFractionTest::Test(const AParticle *a_pParticle)
{
    TFLOAT fFraction = a_pParticle->m_fAge / a_pParticle->m_fLifeTime;
    if (m_fMaxAgeFrac != -1.0f) {
        if (fFraction >= m_fMinAgeFrac && fFraction < m_fMaxAgeFrac)
            return TTRUE;
    } else if (fFraction >= m_fMinAgeFrac)
        return TTRUE;
    return TFALSE;
}

TFLOAT AParticleAgeFractionTest::GetFraction(const AParticle *a_pParticle)
{
    TFLOAT fFraction = a_pParticle->m_fAge / a_pParticle->m_fLifeTime;
    TFLOAT fStart, fEnd;
    if (m_fMaxAgeFrac != -1.0f) {
        fStart = m_fMinAgeFrac;
        fEnd = m_fMaxAgeFrac;
    } else {
        fStart = m_fMinAgeFrac;
        fEnd = 1.0f;
    }
    TFLOAT fRange = fEnd - fStart;
    return (fFraction - fStart) / fRange;
}
