// Unit 0x7F1F0768-0x7F1F0CBC: AShieldGhostEffect, the "fx_dpshieldghost" model
// effect the Danny shield keeps three of (include/game/AShieldGhostEffect.h).
#include <new>
#include "game/AShieldDanny.h" // its stripped inline adds the "" after "bad_alloc"
#include "game/AShieldGhostEffect.h"
#include "game/AModelManager.h"
#include "game/ACameraCollisionEdge.h"

AShieldGhostEffect::AShieldGhostEffect()
    : m_fTime(0.0f)
{
    AModelManager *pMgr = AModelManager::ms_pSingleton;
    {
        TString8 sName("fx_dpshieldghost");
        m_pModel0 = pMgr->CreateInstance(sName);
    }
    m_pModel0->SetMatrix(TMatrix44::IDENTITY);
    m_pModel0->SetVisible(0);
    m_pModel0->SetBlendModeAlpha();
}

AShieldGhostEffect::~AShieldGhostEffect()
{
    AModelInstance *pModel = m_pModel0;
    if (pModel != TNULL) {
        m_pModel0 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void AShieldGhostEffect::SetModel(const TString8 &a_rName)
{
    AModelInstance *pModel = m_pModel0;
    if (pModel != TNULL) {
        m_pModel0 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    m_pModel0 = AModelManager::ms_pSingleton->CreateInstance(a_rName);
    m_pModel0->SetMatrix(TMatrix44::IDENTITY);
    m_pModel0->SetVisible(0);
    m_pModel0->SetBlendModeAlpha();
}

void AShieldGhostEffect::SetUp(const TMatrix44 &a_rcMatrix, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    m_pModel0->SetMatrix(a_rcMatrix);
    m_fTime = a_fUnk1 * 1.6f;
    TVector4 v(a_fUnk2, a_fUnk2, a_fUnk2, 1.0f);
    m_pModel0->m_vScale = v;
}

void AShieldGhostEffect::Start(const TVector4 &a_rcVec)
{
    m_pModel0->SetPosition(a_rcVec);
    m_pModel0->SetOpacity(GetOpacity());
    m_pModel0->SetVisible(1);
}

void AShieldGhostEffect::Stop()
{
    m_pModel0->SetVisible(0);
}

void AShieldGhostEffect::Update(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    if (m_fTime >= 1.6f)
        m_fTime -= 1.6f;
    m_pModel0->SetOpacity(GetOpacity());
    TMatrix44 matrix;
    m_pModel0->GetMatrix(matrix);
    matrix.RotateX2(g_fHalfPi * a_fDeltaTime);
    m_pModel0->SetMatrix(matrix);
}
TFLOAT AShieldGhostEffect::GetOpacity()
{
    TFLOAT fResult;
    if (m_fTime <= 0.8f)
        fResult = m_fTime * 0.85f;
    else
        fResult = (1.6f - m_fTime) * 0.85f;
    return fResult;
}

void AShieldGhostEffect::SetPosition(const TVector4 &a_rcVec)
{
    m_pModel0->SetPosition(a_rcVec);
}
