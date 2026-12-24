// Unit 0x7F21FFD0-0x7F2204E4: the particle effect that wraps an
// AParticleSystemGeneric ("ParticleSystemType") and the list node that makes
// one.
#include <new>
#include "game/TUnk7F226548.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TMemory.h"
#include "toshi/TNodeList.h"
#include "toshi/TObject.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TString8.h"
#include "game/TUnk7F220120.h"

void TUnk7F2203C0::Unused() { this->TUnk7F2203C0::~TUnk7F2203C0(); }

void TUnk7F220354::V1(const PProperties *a_pProperties)
{
    m_oType.Create(a_pProperties);
}

void TUnk7F220354::V2(TUINT32 a_uiColour)
{
    m_oType.m_oEmitterType.TintColours(a_uiColour);
}

void TUnk7F220120::ApplySettings(void *a_pNode)
{
    TUnk7F220354 *pNode = (TUnk7F220354 *)a_pNode;
    TVector4 vA = TVector4::VEC_ZERO;
    TVector4 vB = TVector4::VEC_POSX;
    AParticleSystemCreateData oData(vA, vB, 0);
    AParticleSystemGeneric *pSystem = &m_oSystem;
    pSystem->SetOwner(this);
    AParticleSystemType *pType = &pNode->m_oType;
    pSystem->m_pType = pType;
    pSystem->Init(&oData);
    pType->AddSystem(pSystem);
    SetUnk24(pType->m_oEmitterType.m_iUnk10);
    pSystem->Update(0.0f);
    pSystem->Start();
}

TUnk7F220120::TUnk7F220120()
{
    m_pNode = TNULL;
}

TUnk7F220120::~TUnk7F220120()
{
    m_pNode = TNULL;
}

TBOOL TUnk7F220120::IsVisible()
{
    return m_oSystem.m_pEmitter->Unk7F233E38() > 0;
}

void TUnk7F220120::InitParticles()
{
    m_pNode = TNULL;
}

void TUnk7F220120::Reset()
{
    if (m_pNode) {
        m_pNode->V1(&m_oSystem);
        m_pNode = TNULL;
    }
    TVector4 vA = TVector4::VEC_ZERO;
    TVector4 vB = TVector4::VEC_POSX;
    m_oSystem.Reset();
    m_usUnk2 = 0;
    m_usCount = 0;
    m_iUnk20 = 0;
}

void TUnk7F220120::Render()
{
    AParticleSystemGeneric *pSystem = &m_oSystem;
    pSystem->m_pEmitter->Unk7F233E2C(m_usUnk2);
    pSystem->Render();
}

TBOOL TUnk7F220120::Update(TFLOAT a_fDelta)
{
    AParticleSystemGeneric *pSystem = &m_oSystem;
    pSystem->Update(a_fDelta);
    m_usCount = pSystem->m_pEmitter->Unk7F233E38();
    return pSystem->m_bFinished ^ 1;
}
