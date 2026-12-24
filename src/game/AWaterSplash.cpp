// Unit 0x7F1E0E88-0x7F1E14E0: a water splash, AWaterSplash
// (include/game/AWaterSplashManager.h), and the drip name lookup.

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/AWaterSplashManager.h"
#include "game/TUnk7F1E147C.h"
#include "game/AModelInstance.h"
#include "game/AModelManager.h"
#include "game/ARandom.h"

// The model manager at AApplication+0x40.
extern AModelManager *g_pModelManager __asm__("g_pModelManager");
extern const TFLOAT g_fHalfPi;
extern const TFLOAT g_fTwoPi;

AWaterSplash::AWaterSplash()
{
    m_fScale = -1.0f;
    m_fTimer = -1.0f;
}

AWaterSplash::~AWaterSplash()
{
    AModelInstance *pModel = m_oModel;
    if (pModel) {
        m_oModel = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
}

void AWaterSplash::Init(TINT a_iKind)
{
    m_iKind = a_iKind;
    switch (a_iKind) {
    case KIND_WATER:
        m_oModel = g_pModelManager->CreateInstance(TString8("fx_watersplash"));
        break;
    case KIND_TOXIC:
        m_oModel = g_pModelManager->CreateInstance(TString8("fx_watersplashtoxic"));
        break;
    default:
        m_oModel = g_pModelManager->CreateInstance(TString8("fx_watersplash"));
        break;
    }
    m_oModel->SetVisible(0);
    m_oModel->SetBlendModeAlpha();
}

void AWaterSplash::Start(const TVector4 &a_rPosition, const TVector4 &a_rNormal, TFLOAT a_fScale)
{
    m_fScale = a_fScale;
    m_fTimer = 0.6f;
    TMatrix44 oMatrix = TMatrix44::IDENTITY;
    oMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION) = a_rPosition;
    oMatrix.LookAtDirection(a_rNormal, TVector4::VEC_POSX);
    oMatrix.RotateX2(-g_fHalfPi);
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    TFLOAT fTwoPi = g_fTwoPi;
    oMatrix.RotateY2(fTwoPi * pRandom->GetFloat());
    m_oModel->SetMatrix(oMatrix);
}

void AWaterSplash::Update(TFLOAT a_fDeltaTime)
{
    if (m_fTimer <= 0.0f)
        return;
    if (m_fTimer == 0.6f)
        m_oModel->SetVisible(1);
    m_fTimer -= a_fDeltaTime;
    if (m_fTimer <= 0.0f) {
        m_oModel->SetVisible(0);
        return;
    }
    TFLOAT fTime = m_fTimer * 1.6666666f;
    m_oModel->SetOpacity(fTime);
    TFLOAT fGrow = 1.0f - fTime;
    TVector4 vScale;
    vScale.x = vScale.y = fGrow;
    if (m_iKind == KIND_WATER) {
        TFLOAT f = fGrow + fGrow - 1.0f;
        vScale.z = TMath::Max(0.0001f, 1.0f - f * f);
    } else {
        TFLOAT f = fGrow * 1.4f - 0.7f;
        vScale.z = TMath::Max(0.0001f, 0.49f - f * f);
    }
    vScale.w = 1.0f;
    vScale.Multiply(m_fScale);
    m_oModel->m_vScale = vScale;
}

TINT GetDripKind(const char *a_szName)
{
    static const TCHAR *s_aszNames[2] = { "drip_water", "drip_greensludge" };
    for (TINT i = 0; i < 2; i++) {
        if (TStringManager::String8CompareNoCase(s_aszNames[i], a_szName, -1) == 0)
            return i;
    }
    return 0;
}
