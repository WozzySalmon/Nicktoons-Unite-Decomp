// Unit 0x7F1E1E94-0x7F1E20F8: APlacedParticle (include/game/APlacedParticle.h), a
// particle placed by hand each time it is updated.
#include "game/APlacedParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TMemory.h"

extern TPString8 lbl_80196E1C __asm__("lbl_80196E1C");

APlacedParticle::APlacedParticle()
    : m_pUnk04(TNULL)
    , m_pUnk00(TNULL)
    , m_vUnk10(TVector4::VEC_ZERO)
{
    m_iUnk20 = -0x38;
    m_fUnk24 = 1.0f;
}

APlacedParticle::~APlacedParticle()
{
    Stop();
}

void APlacedParticle::SetSize(TFLOAT a_fUnk)
{
    m_fUnk24 = a_fUnk;
    UpdateParticle();
}

void APlacedParticle::SetColour(TINT a_iUnk)
{
    m_iUnk20 = a_iUnk;
    UpdateParticle();
}

void APlacedParticle::SetPosition(TVector4 &a_rVec)
{
    m_vUnk10 = a_rVec;
    UpdateParticle();
}

void APlacedParticle::Start()
{
    AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(lbl_80196E1C, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    if (pSystem)
        m_pUnk00 = pSystem->GetEmitter(lbl_80196E1C);
    UpdateParticle();
}

void APlacedParticle::Stop()
{
    if (m_pUnk04)
        m_pUnk04->Reset();
    m_pUnk04 = TNULL;
    m_pUnk00 = TNULL;
}

void APlacedParticle::UpdateParticle()
{
    if (m_pUnk00) {
        if (m_pUnk04)
            m_pUnk04->Reset();
        m_pUnk04 = m_pUnk00->EmitOne();
        if (m_pUnk04) {
            m_pUnk04->m_fUnk5C = m_fUnk24;
            m_pUnk04->m_vUnk10 = m_vUnk10;
            m_pUnk04->m_uiColour = m_iUnk20;
        }
    }
}

// A function the linker removed: its constants -1.0 and 0.0 stay in .rodata
// after the constructor's 1.0.
TSTRIPPED static TFLOAT Unk7F1E1E94_StrippedConstants(TFLOAT a_fValue)
{
    return a_fValue == -1.0f ? 0.0f : a_fValue;
}
