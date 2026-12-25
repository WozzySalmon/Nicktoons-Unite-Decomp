// Unit 0x7F21FFD0-0x7F2204E4: the particle effect that wraps an
// AParticleSystemGeneric ("ParticleSystemType") and the list node that makes
// one.
#include <new>
#include "game/ASplashParticles.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TMemory.h"
#include "toshi/TNodeList.h"
#include "toshi/TObject.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TString8.h"
#include "game/AGenericParticles.h"
#include "game/AGenericParticlesInline.h"



void AParticleSystemOwner::Unused() { this->AParticleSystemOwner::~AParticleSystemOwner(); }

void AGenericParticleSettings::V1(const PProperties *a_pProperties)
{
    m_oType.Create(a_pProperties);
}

void AGenericParticleSettings::V2(TUINT32 a_uiColour)
{
    m_oType.m_oEmitterType.TintColours(a_uiColour);
}

void AGenericParticles::ApplySettings(void *a_pNode)
{
    AGenericParticleSettings *pNode = (AGenericParticleSettings *)a_pNode;
    TVector4 vA = TVector4::VEC_ZERO;
    TVector4 vB = TVector4::VEC_POSX;
    AParticleSystemCreateData oData(vA, vB, 0);
    AParticleSystemGeneric *pSystem = &m_oSystem;
    pSystem->SetOwner(this);
    AParticleSystemType *pType = &pNode->m_oType;
    pSystem->m_pType = pType;
    pSystem->Init(&oData);
    pType->AddSystem(pSystem);
    SetMaterial(pType->m_oEmitterType.m_pMaterial);
    pSystem->Update(0.0f);
    pSystem->Start();
}

AGenericParticles::AGenericParticles()
{
    m_pNode = TNULL;
}

AGenericParticles::~AGenericParticles()
{
    m_pNode = TNULL;
}

TBOOL AGenericParticles::IsInView()
{
    return m_oSystem.m_pEmitter->GetCount() > 0;
}

void AGenericParticles::InitParticles()
{
    m_pNode = TNULL;
}

void AGenericParticles::Reset()
{
    if (m_pNode) {
        m_pNode->V1(&m_oSystem);
        m_pNode = TNULL;
    }
    TVector4 vA = TVector4::VEC_ZERO;
    TVector4 vB = TVector4::VEC_POSX;
    m_oSystem.Reset();
    m_uiRenderCount = 0;
    m_uiCount = 0;
    m_iUnk20 = 0;
}

void AGenericParticles::Render()
{
    AParticleSystemGeneric *pSystem = &m_oSystem;
    pSystem->m_pEmitter->SetRenderCount(m_uiRenderCount);
    pSystem->Render();
}

TBOOL AGenericParticles::Update(TFLOAT a_fDelta)
{
    AParticleSystemGeneric *pSystem = &m_oSystem;
    pSystem->Update(a_fDelta);
    m_uiCount = pSystem->m_pEmitter->GetCount();
    return pSystem->m_bFinished ^ 1;
}
