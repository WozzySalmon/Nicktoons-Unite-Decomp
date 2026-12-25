// Unit 0x7F22E870-0x7F22EBE8 (was game/AParticleGravity.cpp): AParticleGravity
// (include/game/AParticleGravity.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AParticleGravity.h"
#include "game/AParticleTest.h"
#include "game/AParticle.h"
#include "toshi/PPropertyReader.h"

// Pooled string (a TPString8Initialiser table fills it in).
extern TPString8 g_strGravity __asm__("g_strGravity");

TDEFINE_CLASS(AParticleGravity, AParticleAffector, 0x10000, 16);

AParticleGravity::AParticleGravity()
    : m_vGravity(0.0f, 9.8f, 0.0f, 1.0f)
{
}

void AParticleGravity::Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    AParticleAffector::Create(a_pProperties, a_pEmitterType);

    TFLOAT fGravity;

    if (a_pProperties->GetOptionalPropertyValue(fGravity, g_strGravity) == TTRUE)
        m_vGravity.Set(0.0f, fGravity, 0.0f, 1.0f);
}

void AParticleGravity::Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime)
{
    if (m_pTest && m_pTest->Test(a_pParticle) != TTRUE)
        return;

    TVector4 *pV = &a_pParticle->m_vVelocity;
    *pV = *pV + m_vGravity * a_fDeltaTime;
}
