// Unit 0x7F22E53C-0x7F22E870 (was game/AParticleDrag.cpp): AParticleDrag
// (include/game/AParticleDrag.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc", so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "game/AParticleDrag.h"
#include "game/AParticleTest.h"
#include "game/AParticle.h"
#include "toshi/PPropertyReader.h"

// Pooled strings (TPString8Initialiser tables fill them in).
extern TPString8 g_strMaxSpeed __asm__("g_strMaxSpeed");
extern TPString8 g_strRate __asm__("g_strRate");

TDEFINE_CLASS(AParticleDrag, AParticleAffector, 0x10000, 4);

void AParticleDrag::Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType)
{
    AParticleAffector::Create(a_pProperties, a_pEmitterType);
    a_pProperties->GetRequiredPropertyValue(m_fRate, g_strRate);
    a_pProperties->GetRequiredPropertyValue(m_fMaxSpeed, g_strMaxSpeed);
}

// The vector copies are scheduled differently: the original loads and
// stores the particle's velocity in order (0, 4, 8, 0xC) and keeps its
// address in r30; here they come out as 0, 8, 0xC, 4 with the address in
// r29 (see docs/prodg_notes.md).
void AParticleDrag::Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime)
{
    if (m_pTest && m_pTest->Test(a_pParticle) != TTRUE)
        return;

    TVector4 vVelocity = a_pParticle->m_vVelocity;
    TVector4 vTarget = vVelocity;
    vTarget.Normalise();
    vTarget.Multiply(m_fMaxSpeed);

    TFLOAT fT = a_fDeltaTime * m_fRate;
    vVelocity.Lerp4(vVelocity, vTarget, TMath::Min(fT, 1.0f));
    a_pParticle->m_vVelocity = vVelocity;
}
