// Unit 0x7F1F8024-0x7F1F8380: the walker shield's flame model (AShieldFlame,
// include/game/AShieldFlame.h).
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AShieldFlame.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "game/AModelManager.h"
#include "toshi/TMemory.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"

extern AModelManager *g_pModelManager __asm__("g_pModelManager");
// Three colour words the constructor stores each time it runs.
extern TUINT32 g_auiFlameColours[3] __asm__("g_auiFlameColours");

AShieldFlame::AShieldFlame()
    : m_pModel(TNULL)
{
    {
        AModelManager *pManager = g_pModelManager;
        TString8 oName("fx_walkershieldflame", 0);
        m_pModel = pManager->CreateInstance(oName);
    }
    m_pModel->SetBlendModeAlpha();
    g_auiFlameColours[0] = 0xFF0000FF;
    g_auiFlameColours[1] = 0x00FF00FF;
    g_auiFlameColours[2] = 0x0000FFFF;
}

AShieldFlame::~AShieldFlame()
{
    AModelInstance *pModel = m_pModel;
    if (pModel) {
        m_pModel = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
}

void AShieldFlame::Set(TINT a_iIndex, TFLOAT a_fValue)
{
    m_fValue = a_fValue;
    m_iIndex = a_iIndex;
}

void AShieldFlame::SetVisible(TINT a_iUnk)
{
    m_pModel->SetVisible(a_iUnk);
}

void AShieldFlame::SetMatrix(const TMatrix44 &a_rMatrix)
{
    m_pModel->SetMatrix(a_rMatrix);
}

void AShieldFlame::SetPosition(const TVector4 &a_rPosition)
{
    m_pModel->SetPosition(a_rPosition);
}

void AShieldFlame::UpdateRipple(TFLOAT a_fFirst, TFLOAT a_fSecond)
{
    TFLOAT fTime = a_fFirst + m_fValue;
    if (fTime >= 0.5f)
        fTime -= 0.5f;
    TFLOAT fScale = (fTime + fTime) * 0.65f + 1.0f;
    TVector4 vScale(fScale, fScale, 1.0f, 1.0f);
    m_pModel->m_vScale = vScale;
    TFLOAT fAlpha;
    if (fTime < 0.33f)
        fAlpha = fTime * 3.0303030014f;
    else
        fAlpha = 1.0f - (fTime - 0.33f) * 5.8823533058f;
    m_pModel->SetOpacity(a_fSecond * fAlpha);
}
