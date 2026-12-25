// Unit 0x7F237FAC-0x7F238270 (was game/AParticleAgeTest.cpp): AParticleAgeTest
// (include/game/AParticleAgeTest.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleAgeTest.h"
#include "toshi/PPropertyReader.h"

// Pooled strings (TPString8Initialiser tables fill them in).
extern TPString8 g_strMinAge __asm__("g_strMinAge");
extern TPString8 g_strMaxAge __asm__("g_strMaxAge");

TDEFINE_CLASS(AParticleAgeTest, AParticleTest, 0x10000, 4);

AParticleAgeTest::AParticleAgeTest()
    : m_fMinAge(0.0f), m_fMaxAge(-1.0f)
{
}

void AParticleAgeTest::Create(AParticleAffector *a_pAffector, const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    AParticleTest::Create(a_pAffector, a_pProperties, a_pEmitterType);
    a_pProperties->GetRequiredPropertyValue(m_fMinAge, g_strMinAge);
    a_pProperties->GetOptionalPropertyValue(m_fMaxAge, g_strMaxAge);
}
