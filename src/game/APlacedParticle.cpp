// Unit 0x7F1E1E94-0x7F1E20F8: APlacedParticle (include/game/APlacedParticle.h), a
// particle placed by hand each time it is updated.
#include "game/APlacedParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TMemory.h"

extern TPString8 g_strAbilityPodGlowShadow __asm__("g_strAbilityPodGlowShadow");

APlacedParticle::APlacedParticle()
    : m_pParticle(TNULL)
    , m_pEmitter(TNULL)
    , m_vPosition(TVector4::VEC_ZERO)
{
    m_iColour = -0x38;
    m_fSize = 1.0f;
}

APlacedParticle::~APlacedParticle()
{
    Stop();
}

void APlacedParticle::SetSize(TFLOAT a_fUnk)
{
    m_fSize = a_fUnk;
    UpdateParticle();
}

void APlacedParticle::SetColour(TINT a_iUnk)
{
    m_iColour = a_iUnk;
    UpdateParticle();
}

void APlacedParticle::SetPosition(TVector4 &a_rVec)
{
    m_vPosition = a_rVec;
    UpdateParticle();
}

void APlacedParticle::Start()
{
    AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(g_strAbilityPodGlowShadow, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (pSystem)
        m_pEmitter = pSystem->GetEmitter(g_strAbilityPodGlowShadow);
    UpdateParticle();
}

void APlacedParticle::Stop()
{
    if (m_pParticle)
        m_pParticle->Reset();
    m_pParticle = TNULL;
    m_pEmitter = TNULL;
}

void APlacedParticle::UpdateParticle()
{
    if (m_pEmitter) {
        if (m_pParticle)
            m_pParticle->Reset();
        m_pParticle = m_pEmitter->EmitOne();
        if (m_pParticle) {
            m_pParticle->m_fSize = m_fSize;
            m_pParticle->m_vPosition = m_vPosition;
            m_pParticle->m_uiColour = m_iColour;
        }
    }
}

// A function the linker removed: its constants -1.0 and 0.0 stay in .rodata
// after the constructor's 1.0.
TSTRIPPED static TFLOAT APlacedParticle_StrippedConstants(TFLOAT a_fValue)
{
    return a_fValue == -1.0f ? 0.0f : a_fValue;
}
