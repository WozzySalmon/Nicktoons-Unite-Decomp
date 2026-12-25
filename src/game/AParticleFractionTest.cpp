// Unit 0x7F238270-0x7F238528 (was game/AParticleFractionTest.cpp):
// AParticleFractionTest (include/game/AParticleFractionTest.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AParticleFractionTest.h"
#include "toshi/PPropertyReader.h"
#include "game/ARandom.h"

// Pooled string (a TPString8Initialiser table fills it in).
extern TPString8 g_strPassFraction __asm__("g_strPassFraction");

TDEFINE_CLASS(AParticleFractionTest, AParticleTest, 0x10000, 4);

void AParticleFractionTest::Create(AParticleAffector *a_pAffector, const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    AParticleTest::Create(a_pAffector, a_pProperties, a_pEmitterType);
    a_pProperties->GetRequiredPropertyValue(m_fPassFraction, g_strPassFraction);
}

// Inline: the original emits it after the static initialiser and the
// destructor, with its constants after the class name.
inline TBOOL AParticleFractionTest::Test(const AParticle *a_pParticle)
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    return pRandom->GetFloat() <= m_fPassFraction;
}
