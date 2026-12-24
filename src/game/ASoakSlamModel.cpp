#include <new>
#include "toshi/TMemory.h"
#include "game/ASoakSlamModel.h"
#include "game/AModelManager.h"
#include "toshi/TMatrix44.h"

ASoakSlamModel::ASoakSlamModel()
{
    m_fAlpha = 1.0f;
}

ASoakSlamModel::~ASoakSlamModel()
{
    if (m_oModel) {
        AModelInstance *pModel = m_oModel;
        m_oModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
}

void ASoakSlamModel::SetModel(const TString8 &a_rName)
{
    m_oModel = AModelManager::ms_pSingleton->CreateInstance(a_rName);
    m_oModel->SetMatrix(TMatrix44::IDENTITY);
    m_oModel->SetVisible(0);
    m_oModel->SetBlendModeAlpha();
}

void ASoakSlamModel::SetTimes(TFLOAT a_fStart, TFLOAT a_fFadeInEnd, TFLOAT a_fFadeOutStart, TFLOAT a_fEnd)
{
    m_fStart = a_fStart;
    m_fFadeInEnd = a_fFadeInEnd;
    m_fFadeOutStart = a_fFadeOutStart;
    m_fEnd = a_fEnd;
}

void ASoakSlamModel::SetScales(TFLOAT a_fStart, TFLOAT a_fMiddle, TFLOAT a_fEnd)
{
    m_fScaleStart = a_fStart;
    m_fScaleMiddle = a_fMiddle;
    m_fScaleEnd = a_fEnd;
}

void ASoakSlamModel::SetAlpha(TFLOAT a_fAlpha)
{
    m_fAlpha = a_fAlpha;
}

void ASoakSlamModel::Start(const TVector4 &a_rPosition, TFLOAT a_fScale)
{
    m_oModel->SetPosition(a_rPosition);
    m_fScale = a_fScale;
}

void ASoakSlamModel::Hide()
{
    m_oModel->SetVisible(0);
}

void ASoakSlamModel::Update(TFLOAT a_fTime)
{
    if (m_fStart >= a_fTime)
        return;
    if (m_fEnd <= a_fTime) {
        m_oModel->SetVisible(0);
        return;
    }
    m_oModel->SetVisible(1);

    TFLOAT fAlpha;
    if (m_fFadeInEnd > a_fTime)
        fAlpha = (a_fTime - m_fStart) / (m_fFadeInEnd - m_fStart);
    else if (m_fFadeOutStart > a_fTime)
        fAlpha = 1.0f;
    else
        fAlpha = 1.0f - (a_fTime - m_fFadeOutStart) / (m_fEnd - m_fFadeOutStart);
    m_oModel->SetOpacity(m_fAlpha * fAlpha);

    TFLOAT fScale;
    if (m_fFadeOutStart > a_fTime)
        fScale = m_fScaleStart + (m_fScaleMiddle - m_fScaleStart) * ((a_fTime - m_fStart) / (m_fFadeOutStart - m_fStart));
    else
        fScale = m_fScaleMiddle + (m_fScaleEnd - m_fScaleMiddle) * ((a_fTime - m_fFadeOutStart) / (m_fEnd - m_fFadeOutStart));
    fScale *= m_fScale;
    m_oModel->m_vScale = TVector4(fScale, fScale, fScale, 1.0f);
}
