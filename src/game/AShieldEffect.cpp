// Unit 0x7F1ED53C-0x7F1EDF54: AShieldEffect, the base of the shield effects
// (include/game/AShieldEffect.h): two "fx_shieldflash" models that flash and
// grow around a point.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AShieldEffect.h"
#include "game/ASoundManager.h"
#include "game/AModelManager.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"

extern const TFLOAT g_fPi;

AShieldEffect::AShieldEffect(const TString8 &a_rName, TFLOAT a_fRadius)
    : m_fEffectTime(0.0f), m_iRunning(0), m_iHitSound(-1), m_iAttacker(0), m_fRadius(a_fRadius)
{
    m_refModel0 = AModelManager::ms_pSingleton->CreateInstance(a_rName);
    m_refModel0->SetMatrix(TMatrix44::IDENTITY);
    m_refModel0->SetVisible(0);
    m_refModel0->SetBlendModeAlpha();
    m_refModel0->m_vScale = TVector4(a_fRadius, a_fRadius, a_fRadius, 1.0f);
    m_refModel = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_shieldflash", 0));
    m_refModel->SetMatrix(TMatrix44::IDENTITY);
    m_refModel->SetVisible(0);
    m_refModel->SetBlendModeAlpha();
}

AShieldEffect::~AShieldEffect()
{
    AModelInstance *pModel10 = m_refModel.Get();
    if (pModel10) {
        m_refModel = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel10);
    }
    AModelInstance *pModel0 = m_refModel0.Get();
    if (pModel0) {
        m_refModel0 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel0);
    }
}

void AShieldEffect::SetPosition(const TVector4 &a_rcPosition)
{
    m_refModel0->SetPosition(a_rcPosition);
    m_refModel->SetPosition(a_rcPosition + m_vOffset);
}

void AShieldEffect::Start(const TVector4 &a_rcPosition, TVector4 *a_pHitPosition, void *a_pAttacker)
{
    TVector4 vDir = *a_pHitPosition;
    vDir.Substract(a_rcPosition);
    vDir.Normalise();
    vDir.w = 1.0f;
    TMatrix44 mTransform;
    mTransform.SetTranslation(a_rcPosition);
    if (TMath::Abs(TVector4::DotProduct3(vDir, TVector4::VEC_NEGY)) > 0.9f)
        mTransform.LookAtDirection(vDir, TVector4::VEC_POSZ);
    else
        mTransform.LookAtDirection(vDir, TVector4::VEC_NEGY);
    m_refModel0->SetMatrix(mTransform);
    m_refModel0->SetVisible(1);
    m_refModel0->SetOpacity(0.0f);
    m_vOffset = (vDir * m_fRadius) * 0.775f;
    mTransform.SetTranslation(a_rcPosition + m_vOffset);
    m_refModel->SetMatrix(mTransform);
    m_refModel->SetVisible(1);
    m_refModel->SetOpacity(0.0f);
    m_iRunning = 1;
    m_iAttacker = (TINT)a_pAttacker;
    m_fEffectTime = 0.75f;
    if (m_iHitSound != -1)
        ASoundManager::ms_pSingleton->PlayCue3D(m_iHitSound, a_pHitPosition->AsVector3(), -1.0f);
}

void AShieldEffect::Stop()
{
    m_iRunning = 0;
    m_iAttacker = 0;
    m_refModel0->SetVisible(0);
    m_refModel->SetVisible(0);
    m_fEffectTime = 0.0f;
}

void AShieldEffect::Update(TFLOAT a_fDeltaTime)
{
    if (m_fEffectTime > 0.0f) {
        m_fEffectTime -= a_fDeltaTime;
        if (m_fEffectTime <= 0.0f) {
            AShieldEffect::Stop();
            return;
        }
        TFLOAT fAlpha;
        if (m_fEffectTime >= 0.675f)
            fAlpha = 1.0f - (m_fEffectTime - 0.675f) * 13.333336f;
        else if (m_fEffectTime >= 0.5025f)
            fAlpha = 1.0f;
        else
            fAlpha = m_fEffectTime * 1.9900497f;
        m_refModel0->SetOpacity(fAlpha);
        m_refModel->SetOpacity(fAlpha);
        TFLOAT fScale;
        if (m_fEffectTime >= 0.5025f)
            fScale = (1.0f - (m_fEffectTime - 0.5025f) * 4.040404f) * 1.5f + 1.0f;
        else
            fScale = m_fEffectTime * 1.7910447f + 1.6f;
        fScale *= m_fRadius;
        m_refModel->m_vScale = TVector4(fScale, fScale, fScale, 1.0f);
        TMatrix44 mTransform;
        m_refModel->GetMatrix(mTransform);
        TFLOAT fTurn = a_fDeltaTime * 0.25f;
        mTransform.RotateZ2(g_fPi * fTurn);
        m_refModel->SetMatrix(mTransform);
    }
}

TFLOAT AShieldEffect::GetOpacity()
{
    TFLOAT fResult;
    if (m_fEffectTime <= 0.0f)
        fResult = 0.5f;
    else if (m_fEffectTime >= 0.5025f)
        fResult = (1.0f - (m_fEffectTime - 0.5025f) * 4.040404f) * 0.5f + 0.5f;
    else
        fResult = m_fEffectTime * 0.99502486f + 0.5f;
    return fResult;
}

void AShieldEffect::SetScale(TFLOAT a_fRadius)
{
    m_fRadius = a_fRadius;
    m_refModel0->m_vScale = TVector4(a_fRadius, a_fRadius, a_fRadius, 1.0f);
}
