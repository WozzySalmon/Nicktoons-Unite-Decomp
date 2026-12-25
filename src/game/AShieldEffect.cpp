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

extern AModelManager *g_pModelManager __asm__("g_pModelManager");
extern const TFLOAT g_fPi __asm__("g_fPi");

AShieldEffect::AShieldEffect(const TString8 &a_rName, TFLOAT a_fUnk)
    : m_fEffectTime(0.0f), m_iRunning(0), m_iHitSound(-1), m_iAttacker(0), m_fRadius(a_fUnk)
{
    m_refModel0 = g_pModelManager->CreateInstance(a_rName);
    m_refModel0->SetMatrix(TMatrix44::IDENTITY);
    m_refModel0->SetVisible(0);
    m_refModel0->SetBlendModeAlpha();
    m_refModel0->m_vScale = TVector4(a_fUnk, a_fUnk, a_fUnk, 1.0f);
    m_refModel10 = g_pModelManager->CreateInstance(TString8("fx_shieldflash", 0));
    m_refModel10->SetMatrix(TMatrix44::IDENTITY);
    m_refModel10->SetVisible(0);
    m_refModel10->SetBlendModeAlpha();
}

AShieldEffect::~AShieldEffect()
{
    AModelInstance *pModel10 = m_refModel10.Get();
    if (pModel10) {
        m_refModel10 = TNULL;
        g_pModelManager->DestroyInstance(pModel10);
    }
    AModelInstance *pModel0 = m_refModel0.Get();
    if (pModel0) {
        m_refModel0 = TNULL;
        g_pModelManager->DestroyInstance(pModel0);
    }
}

void AShieldEffect::SetPosition(const TVector4 &a_rcPosition)
{
    m_refModel0->SetPosition(a_rcPosition);
    m_refModel10->SetPosition(a_rcPosition + m_vec20);
}

void AShieldEffect::Start(const TVector4 &a_rcPosition, TVector4 *a_pUnk, void *a_pUnk2)
{
    TVector4 vDir = *a_pUnk;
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
    m_vec20 = (vDir * m_fRadius) * 0.775f;
    mTransform.SetTranslation(a_rcPosition + m_vec20);
    m_refModel10->SetMatrix(mTransform);
    m_refModel10->SetVisible(1);
    m_refModel10->SetOpacity(0.0f);
    m_iRunning = 1;
    m_iAttacker = (TINT)a_pUnk2;
    m_fEffectTime = 0.75f;
    if (m_iHitSound != -1)
        ASoundManager::ms_pSingleton->PlayCue3D(m_iHitSound, a_pUnk->AsVector3(), -1.0f);
}

void AShieldEffect::Stop()
{
    m_iRunning = 0;
    m_iAttacker = 0;
    m_refModel0->SetVisible(0);
    m_refModel10->SetVisible(0);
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
        m_refModel10->SetOpacity(fAlpha);
        TFLOAT fScale;
        if (m_fEffectTime >= 0.5025f)
            fScale = (1.0f - (m_fEffectTime - 0.5025f) * 4.040404f) * 1.5f + 1.0f;
        else
            fScale = m_fEffectTime * 1.7910447f + 1.6f;
        fScale *= m_fRadius;
        m_refModel10->m_vScale = TVector4(fScale, fScale, fScale, 1.0f);
        TMatrix44 mTransform;
        m_refModel10->GetMatrix(mTransform);
        TFLOAT fTurn = a_fDeltaTime * 0.25f;
        mTransform.RotateZ2(g_fPi * fTurn);
        m_refModel10->SetMatrix(mTransform);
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

void AShieldEffect::SetScale(TFLOAT a_fUnk)
{
    m_fRadius = a_fUnk;
    m_refModel0->m_vScale = TVector4(a_fUnk, a_fUnk, a_fUnk, 1.0f);
}
