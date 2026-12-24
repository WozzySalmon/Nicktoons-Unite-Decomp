#include <new>
#include "game/AScreenRingEffect.h"

inline const TCHAR *AScreenRingEffect::UnkStrippedHAL1() { return "TTextureFactoryHAL"; }
inline const TCHAR *AScreenRingEffect::UnkStrippedHAL2() { return "TTextureResourceHAL"; }
#include "game/AAnimationBreakpointParticles.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

// The start effect's name (a pooled string set elsewhere).
extern TPString8 g_strFlareExplosion __asm__("g_strFlareExplosion");

ADoubleRingEffect::ADoubleRingEffect() {}

ADoubleRingEffect::~ADoubleRingEffect() {}

void ADoubleRingEffect::Start(const TVector4 &a_rPosition)
{
    m_oRing.Start(a_rPosition);
    AParticleManager::ms_pSingleton->StartEffect(g_strFlareExplosion, a_rPosition, TVector4::VEC_NEGY, 1);
}

void ADoubleRingEffect::Stop()
{
    m_oRing.Stop();
}

void ADoubleRingEffect::Update(TFLOAT a_fDeltaTime)
{
    m_oRing.Update(a_fDeltaTime);
}

TBOOL ADoubleRingEffect::IsActive()
{
    return m_oRing.m_fTime != -1.0f;
}
