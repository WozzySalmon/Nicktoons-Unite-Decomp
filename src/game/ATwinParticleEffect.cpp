// Unit 0x7F1E52B8-0x7F1E5474: two particle effects run together,
// ATwinParticleEffect (include/game/ATwinParticleEffect.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "game/ATwinParticleEffect.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleSystemGeneric.h"

// The ghost fist's pooled effect names (game/APooledStrings.cpp).
extern TPString8 g_strGhostFistChargeup;
extern TPString8 g_strGhostFistFire;

ATwinParticleEffect::ATwinParticleEffect()
    : m_pEffect1(TNULL)
    , m_pEffect2(TNULL)
    , m_pName1(&g_strGhostFistFire)
    , m_pName2(&g_strGhostFistChargeup)
{
}

ATwinParticleEffect::ATwinParticleEffect(const TPString8 *a_pName1, const TPString8 *a_pName2)
    : m_pEffect1(TNULL)
    , m_pEffect2(TNULL)
    , m_pName1(a_pName1)
    , m_pName2(a_pName2)
{
}

ATwinParticleEffect::~ATwinParticleEffect()
{
}

void ATwinParticleEffect::Start(const TVector4 &a_rPosition)
{
    if (m_pEffect1 || m_pEffect2)
        Stop();
    m_pEffect1 = AParticleManager::ms_pSingleton->StartEffect(*m_pName1, a_rPosition, TVector4::VEC_NEGY, TTRUE);
    m_pEffect2 = AParticleManager::ms_pSingleton->StartEffect(*m_pName2, a_rPosition, TVector4::VEC_NEGY, TTRUE);
}

void ATwinParticleEffect::Stop()
{
    if (m_pEffect1) {
        m_pEffect1->StopEmitting(0, 1);
        m_pEffect1 = TNULL;
    }
    if (m_pEffect2) {
        m_pEffect2->StopEmitting(0, 1);
        m_pEffect2 = TNULL;
    }
}

void ATwinParticleEffect::SetPosition(const TVector4 &a_rPosition)
{
    if (m_pEffect1)
        m_pEffect1->m_vPosition = a_rPosition;
    if (m_pEffect2)
        m_pEffect2->m_vPosition = a_rPosition;
}
