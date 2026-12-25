// Unit 0x7F08ADB0-0x7F08B260: a marker object that shows a model scaled by
// an animated value (include/game/AParticleMarker.h).

#include <new>
// The original's .rodata is "bad_alloc", the error string and "".
#include "toshi/TSkeleton.h"
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "game/AParticleMarker.h"
#include "game/AModelInstance.h"
#include "game/AModelManager.h"

AParticleMarker::AParticleMarker(TINT a_iKind, TPString8 a_oName, TINT a_iCount, TFLOAT a_fDuration, TFLOAT a_fScale)
    : ATargetMarker(a_iKind)
    , m_oCurve(a_fDuration)
{
    m_fScale = a_fScale;
    TFLOAT fStep = 1.0f / (TFLOAT)(TUINT)a_iCount;
    for (TUINT i = 0; i < (TUINT)a_iCount; i++)
        m_oCurve.Add((TFLOAT)i * fStep, 0.0f);
    CreateIconModel(a_oName);
}

AParticleMarker::~AParticleMarker()
{
    if (m_pMarkerModel)
        AModelManager::ms_pSingleton->DestroyInstance(m_pMarkerModel);
}

void AParticleMarker::CreateIconModel(TPString8 a_oName)
{
    m_pMarkerModel = AModelManager::ms_pSingleton->CreateInstance(*a_oName);
    m_pMarkerModel->m_iFlags |= 0x10;
    m_pMarkerModel->m_vHitColour = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
    m_pMarkerModel->SetUVWrap(0, 0);
}

void AParticleMarker::Reset()
{
    SetShown(0);
    ATargetMarker::Reset();
}

void AParticleMarker::UpdateModel()
{
    m_pMarkerModel->SetPosition(m_vPos);
    TFLOAT fScale = GetDistanceScale() * m_fScale;
    m_pMarkerModel->m_vScale = TVector4(fScale, fScale, fScale, 1.0f);
    m_pMarkerModel->SetOpacity(m_fOpacity);
    m_pMarkerModel->SetFXMeshValues(m_oCurve.m_fValue1, 0, m_oCurve.m_fValue2, 0);
    m_pMarkerModel->UpdateBillboard();
}

void AParticleMarker::Update(TFLOAT a_fDeltaTime)
{
    m_oCurve.Update(a_fDeltaTime);
}

void AParticleMarker::SetShown(TINT a_iShown)
{
    m_pMarkerModel->SetVisible(a_iShown);
    m_iShown = a_iShown;
}
