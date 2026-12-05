#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F1F5F20.h"
#include "game/TUnk7F05EF50.h"
#include "toshi/TMatrix44.h"

TUnk7F1F5F20::TUnk7F1F5F20()
{
    m_fAlpha = 1.0f;
}

TUnk7F1F5F20::~TUnk7F1F5F20()
{
    if (m_oModel) {
        AModelInstance *pModel = m_oModel;
        m_oModel = TNULL;
        TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
    }
}

void TUnk7F1F5F20::SetModel(const TString8 &a_rName)
{
    m_oModel = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(a_rName);
    m_oModel->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_oModel->Unk7F05C010(0);
    m_oModel->Unk7F05C808();
}

void TUnk7F1F5F20::SetTimes(TFLOAT a_fStart, TFLOAT a_fFadeInEnd, TFLOAT a_fFadeOutStart, TFLOAT a_fEnd)
{
    m_fStart = a_fStart;
    m_fFadeInEnd = a_fFadeInEnd;
    m_fFadeOutStart = a_fFadeOutStart;
    m_fEnd = a_fEnd;
}

void TUnk7F1F5F20::SetScales(TFLOAT a_fStart, TFLOAT a_fMiddle, TFLOAT a_fEnd)
{
    m_fScaleStart = a_fStart;
    m_fScaleMiddle = a_fMiddle;
    m_fScaleEnd = a_fEnd;
}

void TUnk7F1F5F20::SetAlpha(TFLOAT a_fAlpha)
{
    m_fAlpha = a_fAlpha;
}

void TUnk7F1F5F20::Start(const TVector4 &a_rPosition, TFLOAT a_fScale)
{
    m_oModel->Unk7F05BEC0(a_rPosition);
    m_fScale = a_fScale;
}

void TUnk7F1F5F20::Hide()
{
    m_oModel->Unk7F05C010(0);
}

void TUnk7F1F5F20::Update(TFLOAT a_fTime)
{
    if (m_fStart >= a_fTime)
        return;
    if (!(m_fEnd > a_fTime)) {
        m_oModel->Unk7F05C010(0);
        return;
    }
    m_oModel->Unk7F05C010(1);

    TFLOAT fAlpha;
    if (!(m_fFadeInEnd <= a_fTime))
        fAlpha = (a_fTime - m_fStart) / (m_fFadeInEnd - m_fStart);
    else if (!(m_fFadeOutStart <= a_fTime))
        fAlpha = 1.0f;
    else
        fAlpha = 1.0f - (a_fTime - m_fFadeOutStart) / (m_fEnd - m_fFadeOutStart);
    m_oModel->Unk7F05C5A0(m_fAlpha * fAlpha);

    TFLOAT fScale;
    if (!(m_fFadeOutStart <= a_fTime))
        fScale = m_fScaleStart + (m_fScaleMiddle - m_fScaleStart) * ((a_fTime - m_fStart) / (m_fFadeOutStart - m_fStart));
    else
        fScale = m_fScaleMiddle + (m_fScaleEnd - m_fScaleMiddle) * ((a_fTime - m_fFadeOutStart) / (m_fEnd - m_fFadeOutStart));
    fScale *= m_fScale;
    m_oModel->m_vUnk20 = TVector4(fScale, fScale, fScale, 1.0f);
}
