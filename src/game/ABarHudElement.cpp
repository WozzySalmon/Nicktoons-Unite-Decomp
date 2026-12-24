// Unit 0x7F015F80-0x7F016E88: ABarHudElement, the health bar HUD element
// (include/game/ABarHudElement.h). The two containers before it are their
// own units (TUnk7F015BD8.cpp, TUnk7F015E8C.cpp).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ABarHudElement.h"

// The character's two counters as floats (declared in ANTCharEntity.h).
inline TFLOAT ANTCharEntity::GetMaxHealthFloat() const { return (TFLOAT)m_iMaxHealth; }
inline TFLOAT ANTCharEntity::GetHealthFloat() const { return (TFLOAT)m_iHealth; }

TDEFINE_CLASS_NORUNTIME(ABarHudElement, AHudElement, 0x10000, 1);


ABarHudElement::~ABarHudElement()
{
}

TBOOL ABarHudElement::OnAttach()
{
    SetCentreX(m_fUnk18);
    SetY(m_fUnk1C);
    return TTRUE;
}

// Constants of functions the linker removed (TSTRIPPED) that the original
// has here: an unread 0.0f, 1.0f pair.
static TSTRIPPED TFLOAT ABarHudElement_StrippedConstants(TBOOL a_bUnk)
{
    return a_bUnk ? 0.0f : 1.0f;
}

void ABarHudElement::SetCentreX(TFLOAT a_fValue)
{
    m_fUnk18 = a_fValue - (TFLOAT)m_iUnk74 * 0.5f;
}

// An unread int-to-float conversion constant, from another removed function.
static TSTRIPPED TFLOAT ABarHudElement_StrippedToFloat(TINT a_iValue) { return (TFLOAT)a_iValue; }

void ABarHudElement::SetY(TFLOAT a_fValue) { m_fUnk1C = a_fValue; }
void ABarHudElement::SetBarScaleX(TFLOAT a_fValue) { m_fUnk7C = a_fValue; }
void ABarHudElement::SetBarScaleY(TFLOAT a_fValue) { m_fUnk80 = a_fValue; }
void ABarHudElement::SetFrameScaleX(TFLOAT a_fValue) { m_fUnk84 = a_fValue; }
void ABarHudElement::SetFrameScaleY(TFLOAT a_fValue) { m_fUnk88 = a_fValue; }

void ABarHudElement::SetFrameColour(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4)
{
    TGUIColour *pColour = &m_oColour8C;
    pColour->m_uiRed = (TUINT8)(a_f1 * 255.0f);
    pColour->m_uiGreen = (TUINT8)(a_f2 * 255.0f);
    pColour->m_uiBlue = (TUINT8)(a_f3 * 255.0f);
    pColour->m_uiAlpha = (TUINT8)(a_f4 * 255.0f);
}

void ABarHudElement::SetBarColour(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4)
{
    TGUIColour *pColour = &m_oColour90;
    pColour->m_uiRed = (TUINT8)(a_f1 * 255.0f);
    pColour->m_uiGreen = (TUINT8)(a_f2 * 255.0f);
    pColour->m_uiBlue = (TUINT8)(a_f3 * 255.0f);
    pColour->m_uiAlpha = (TUINT8)(a_f4 * 255.0f);
}

void ABarHudElement::ResetFrameColour()
{
    TGUIColour *pDst = &m_oColour8C;
    TGUIColour *pSrc = &m_oColour94;
    pDst->m_uiRed = pSrc->m_uiRed;
    pDst->m_uiGreen = pSrc->m_uiGreen;
    pDst->m_uiBlue = pSrc->m_uiBlue;
    pDst->m_uiAlpha = pSrc->m_uiAlpha;
}

void ABarHudElement::ResetBarColour()
{
    TGUIColour *pDst = &m_oColour90;
    TGUIColour *pSrc = &m_oColour98;
    pDst->m_uiRed = pSrc->m_uiRed;
    pDst->m_uiGreen = pSrc->m_uiGreen;
    pDst->m_uiBlue = pSrc->m_uiBlue;
    pDst->m_uiAlpha = pSrc->m_uiAlpha;
}

void ABarHudElement::ResetColours()
{
    ResetBarColour();
    ResetFrameColour();
}

void ABarHudElement::SetFlashing(TINT a_iValue)
{
    m_iUnk20 = a_iValue;
    if (a_iValue == 0) {
        ResetBarColour();
        m_oColour90.m_uiAlpha = (TUINT8)a_iValue;
    }
}

void ABarHudElement::UpdateFlash()
{
    TFLOAT f = (TFLOAT)m_oColour90.GetAlpha() * 0.00392156886f;
    TFLOAT f1 = (TFLOAT)m_oColour90.GetRed() * 0.00392156886f;
    TFLOAT f2 = (TFLOAT)m_oColour90.GetGreen() * 0.00392156886f;
    TFLOAT f3 = (TFLOAT)m_oColour90.GetBlue() * 0.00392156886f;
    if (f <= 0.0f) {
        f = 0.0f;
        TUnk80195668::ms_iValue = 1;
    }
    TFLOAT fLow = m_oColour8C.GetAlpha() * 0.00392156886f;
    if (f >= fLow) {
        f = fLow;
        TUnk80195668::ms_iValue = 0;
    }
    if (TUnk80195668::ms_iValue == 1)
        f = f + 0.2f;
    else
        f = f - 0.2f;
    TMath::Clip(f, 0.0f, fLow);
    SetBarColour(f1, f2, f3, f);
}

// An unread 1.5f, from another removed function.
static TSTRIPPED TFLOAT ABarHudElement_StrippedConstant15() { return 1.5f; }

void ABarHudElement::UpdateFadeOut()
{
    TFLOAT f, f1, f2, f3;
    m_oColour90.Get(f, f1, f2, f3);
    TFLOAT fLow, fLow1, fLow2, fLow3;
    m_oColour8C.Get(fLow, fLow1, fLow2, fLow3);
    if (m_fUnkA4 > m_fUnkA0) {
        f = f - 0.02f;
        fLow = fLow - 0.02f;
        TMath::Clip(f, 0.0f, 1.0f);
        TMath::Clip(fLow, 0.0f, 1.0f);
        if (fLow <= 0.0f) {
            f = fLow = 0.0f;
            SetShown(0);
        }
        SetBarColour(f1, f2, f3, f);
        SetFrameColour(fLow1, fLow2, fLow3, fLow);
    }
}

void ABarHudElement::SetShown(TINT a_iValue)
{
    if (a_iValue == 1) {
        ResetColours();
    } else {
        m_oColour8C.m_uiAlpha = m_oColour90.m_uiAlpha = 0;
        m_iUnk20 = m_iUnk9C = 0;
    }
    m_iUnkA8 = a_iValue;
}

void ABarHudElement::OnDetach()
{
}

TBOOL ABarHudElement::Show()
{
    AGUIScreenView *pUnk = AGUISystemView::ms_pSingleton->m_pUnk4;
    m_oListener.Connect(&pUnk->m_oUnkC0, this, DrawCallback, 0);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void ABarHudElement::Hide()
{
    m_oListener.Disconnect();
    m_bCurrentlyVisible = TFALSE;
}

TBOOL ABarHudElement::DrawCallback(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((ABarHudElement *)a_pCaller)->Draw(a_pOwner, (TINT *)a_pData);
}

TBOOL ABarHudElement::Draw(void *a_pOwner, TINT *a_pData)
{
    if (*a_pData != 0)
        return TTRUE;
    TGUIDisplayContext *pContext = ((AGUISystemView *)a_pOwner)->m_pUnkCC;
    if (m_iUnk20 == 1 && m_iUnkA8 == 1)
        UpdateFlash();
    if (m_iUnk9C == 1)
        UpdateFadeOut();
    m_iUnk74 = (TINT)((TFLOAT)m_iUnk64 * m_fUnk7C);
    m_iUnk6C = (TINT)((TFLOAT)m_iUnk5C * m_fUnk84);
    m_iUnk78 = (TINT)((TFLOAT)m_iUnk68 * m_fUnk80);
    m_iUnk70 = (TINT)((TFLOAT)m_iUnk60 * m_fUnk88);
    m_oRect3C.Set((TINT)m_fUnk18, (TINT)m_fUnk1C, m_iUnk74, m_iUnk6C);
    m_oRect4C.Set((TINT)m_fUnk18, (TINT)m_fUnk1C, m_iUnk78, m_iUnk70);
    pContext->DrawFilledRectangle(m_oRect3C, m_oColour8C);
    pContext->DrawFilledRectangle(m_oRect4C, m_oColour90);
    return TTRUE;
}

void ABarHudElement::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT f = m_fUnkA4 + a_fDeltaTime;
    m_fUnkA4 = f;
    f = GetScreenX();
    SetCentreX(f);
    f = GetScreenY();
    SetY(f);
    UpdateScale();
    CheckLowLife();
}

TFLOAT ABarHudElement::GetScreenX()
{
    TVector4 vPos = m_pPlayer->GetTranslation();
    TVector4 vDir = TVector4::VEC_NEGY * (m_pPlayer->GetHalfSize()->y * 2.2f);
    TVector4 vOut;
    if (ARenderer::ms_pSingleton->ProjectToScreen(ACameraManager::ms_pSingleton->GetCurrentCamera(), &(vPos + vDir), &vOut) == 1)
        return vOut.x;
    return 0.0f;
}

TFLOAT ABarHudElement::GetScreenY()
{
    TVector4 vPos = m_pPlayer->GetTranslation();
    TVector4 vDir = TVector4::VEC_NEGY * (m_pPlayer->GetHalfSize()->y * 2.2f);
    TVector4 vOut;
    if (ARenderer::ms_pSingleton->ProjectToScreen(ACameraManager::ms_pSingleton->GetCurrentCamera(), &(vPos + vDir), &vOut) == 1)
        return vOut.y;
    return 0.0f;
}

void ABarHudElement::UpdateScale()
{
    TFLOAT f = m_pPlayer->GetCameraDistance();
    TMath::Clip(f, 1.0f, 10.0f);
    if (f < 1.5f)
        return;
    m_fDistanceScale = 5.0f / f;
    TFLOAT f2 = m_pPlayer->GetHealthFloat() / m_pPlayer->GetMaxHealthFloat();
    TMath::Clip(f2, 0.0f, 1.0f);
    SetBarScaleX(m_fDistanceScale);
    SetBarScaleY(m_fDistanceScale * f2);
    SetFrameScaleX(m_fDistanceScale);
    SetFrameScaleY(m_fDistanceScale);
}

void ABarHudElement::CheckLowLife()
{
    if (m_pPlayer->m_iHealth < m_pPlayer->m_iMaxHealth / 2)
        SetFlashing(1);
}
