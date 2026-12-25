// Unit 0x7F01DBCC-0x7F01F00C: APlayerMarkerHudElement, the overlay-shadow HUD element
// ("OverShadowTopBit"/"OverShadowBottomBit"; split out of game/ACamera.cpp).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ACamera.h"
#include "game/AApplication.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TRenderInterface.h"
#include "game/AGUIFader.h"
#include "game/AGUIPictureEntry.h"
#include "game/APlayerMarkerHudElement.h"
#include "game/AGUIFadingText.h"
#include "game/AGUIPicture.h"
#include "game/AInGameHud.h"
#include "game/T2GUIFont.h"
#include "game/AFonts.h"

// A colour from its channels, as 0xRRGGBBAA (see game/AWeaponUpgradeList.cpp).
static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

APlayerMarkerHudElement::APlayerMarkerHudElement(TINT a_iCharacter)
    : AHudElement(2)
{
    m_iFadingOut = 0;
    m_fFadeOutDelay = 0.0f;
    m_iCharacter = a_iCharacter;
    m_pText = TNULL;
    m_iMarkerShown = 0;
    m_iTextShown = 0;
    m_iArrowShown = 0;
    m_iUnk38 = 1;
    m_iBobOffset = 0;
    m_pArrowRect = TNULL;
    m_pSecondArrowRect = TNULL;
    m_pPicture1 = TNULL;
    m_iBobDirection = 1;
    m_pPicture2 = TNULL;
}

APlayerMarkerHudElement::~APlayerMarkerHudElement()
{
}

TBOOL APlayerMarkerHudElement::OnAttach()
{
    m_pFont = g_pLargeFont;
    m_pText = new AGUIFadingText();
    m_pText->SetUpText(m_pFont, (const TWCHAR *)L"", 0.0f);
    m_pText->SetAttachment(0, 4);
    m_pText->m_uiVisibilityMask = 1;
    m_pText->SetFlag(1, TFALSE);
    m_pText->m_oText.m_iColour = MakeColourFromFloats(AGameplayData::ms_pSingleton->GetHud()->m_fMarkerRed,
                                                         AGameplayData::ms_pSingleton->GetHud()->m_fMarkerGreen,
                                                         AGameplayData::ms_pSingleton->GetHud()->m_fMarkerBlue, 1.0f);
    SetMarkerText((const TWCHAR *)L"");
    m_pPicture1 = new AGUIPicture();
    m_pPicture2 = new AGUIPicture();
    m_pPicture1->SetEnabled(TTRUE);
    m_pPicture2->SetEnabled(TTRUE);
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    m_pPicture1->RemoveFromParent();
    m_pPicture1->SetAttachment(0, 0);
    m_pPicture2->RemoveFromParent();
    m_pPicture2->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pPicture2);
    pRoot->AddChildTail(m_pPicture1);
    pRoot->AddChildTail(m_pText);
    return TTRUE;
}

void APlayerMarkerHudElement::OnDetach()
{
    if (m_pText != TNULL) {
        m_pText->RemoveFromParent();
        delete m_pText;
        m_pText = TNULL;
    }
    if (m_pPicture1 != TNULL) {
        m_pPicture1->RemoveFromParent();
        delete m_pPicture1;
        m_pPicture1 = TNULL;
    }
    if (m_pPicture2 != TNULL) {
        m_pPicture2->RemoveFromParent();
        delete m_pPicture2;
        m_pPicture2 = TNULL;
    }
}

TBOOL APlayerMarkerHudElement::Show()
{
    ShowMarker(1);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void APlayerMarkerHudElement::Hide()
{
    ShowMarker(0);
    m_bCurrentlyVisible = TFALSE;
}

void APlayerMarkerHudElement::ShowMarker(TINT a_iMarkerShown)
{
    m_iMarkerShown = a_iMarkerShown;
    if (a_iMarkerShown != 1 || AInGameHud::ms_pSingleton->IsFlyThroughPlaying() != 1)
        ShowText(a_iMarkerShown);
}

void APlayerMarkerHudElement::StartFadeOut(TINT a_iFadingOut, TFLOAT a_fFadeOutDelay)
{
    m_iFadingOut = a_iFadingOut;
    m_fFadeOutDelay = a_fFadeOutDelay;
}

void APlayerMarkerHudElement::UpdateFadeOut(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = 0.0f;
    if (m_iTextShown == 1)
        fValue = m_pText->m_oText.GetAlpha();
    else if (m_iArrowShown == 1)
        fValue = (TINT)(TUINT8)m_pPicture1->m_oPicture.m_iColour;
    else
        return;
    fValue -= a_fDeltaTime * AGameplayData::ms_pSingleton->GetHud()->m_fMarkerFadeSpeed;
    TMath::Clip(fValue, 0.0f, 1.0f);
    if (m_iTextShown == 1)
        m_pText->m_oText.SetAlpha(fValue);
    if (m_iArrowShown == 1)
        SetArrowOpacity(fValue);
    if (fValue <= 0.0f) {
        m_iFadingOut = 0;
        ShowText(0);
        ShowArrow(0);
    }
}

void APlayerMarkerHudElement::SetTextX(TINT a_iTextX)
{
    TFLOAT fX, fY;
    m_pText->GetDimensions(fX, fY);
    ClampToScreenX(&a_iTextX, (TINT)fX);
    T2GUITransform &rTransform = m_pText->GetTransform();
    rTransform.SetTranslation((TFLOAT)a_iTextX, rTransform.m_aVectors[2].y);
}

void APlayerMarkerHudElement::SetTextY(TINT a_iTextY)
{
    TFLOAT fX, fY;
    m_pText->GetDimensions(fX, fY);
    ClampToScreenY(&a_iTextY, (TINT)fY);
    T2GUITransform &rTransform = m_pText->GetTransform();
    rTransform.SetTranslation(rTransform.m_aVectors[2].x, (TFLOAT)a_iTextY);
}

TINT APlayerMarkerHudElement::IsMarkerShown()
{
    return m_iMarkerShown;
}

void APlayerMarkerHudElement::SetMarkerText(const TWCHAR *a_wszText)
{
    if (m_pText != TNULL) {
        m_pText->m_oText.SetText(a_wszText);
        m_pText->m_oText.SetFixedSize(1, m_pFont->GetTextWidth(a_wszText, 1.0f), m_pFont->GetLineHeight());
    }
}

void APlayerMarkerHudElement::Update(TFLOAT a_fDeltaTime)
{
    if (m_fFadeOutDelay < 0.0f || (m_fFadeOutDelay -= a_fDeltaTime) < 0.0f) {
        if (m_iFadingOut == 1)
            UpdateFadeOut(a_fDeltaTime);
    }
    if (IsMarkerShown() == 1) {
        TVector4 vDir = reinterpret_cast<ANTCharEntity *>(m_iCharacter)->GetCameraOffset();
        TVector4 vFlat(vDir.x, 0.0f, vDir.z, 1.0f);
        TFLOAT fAngle = vDir.GetAngleBetweenVector(vFlat);
        TFLOAT fScale = TMath::Abs(fAngle * (180.0f / g_fPi)) * 0.011111111f + 1.0f;
        TFLOAT fX = AGameplayData::ms_pSingleton->GetHud()->m_fMarkerOffset * fScale;
        if (m_iArrowShown == 1)
            fX = AGameplayData::ms_pSingleton->GetHud()->m_fMarkerOffset2 * fScale;
        TFLOAT fPlayer = reinterpret_cast<ANTCharEntity *>(m_iCharacter)->GetCameraDistance();
        TMath::Clip(fPlayer, AGameplayData::ms_pSingleton->GetHud()->m_fMarkerMinDistance,
                    AGameplayData::ms_pSingleton->GetHud()->m_fMarkerMaxDistance);
        AHudTuning *pInner = AGameplayData::ms_pSingleton->GetHud();
        m_fHeightScale = ((pInner->m_fMarkerFar - pInner->m_fMarkerNear) * (fPlayer / pInner->m_fMarkerMaxDistance) + pInner->m_fMarkerNear + fX) * 0.5f;
        if (m_iTextShown == 1) {
            SetTextX((TINT)GetHeadScreenPosition().x);
            SetTextY((TINT)GetHeadScreenPosition().y);
        }
        if (m_iArrowShown == 1)
            PlaceArrow(GetHeadScreenPosition().x, GetHeadScreenPosition().y, a_fDeltaTime);
    }
}

TVector2 APlayerMarkerHudElement::GetHeadScreenPosition()
{
    ANTCharEntity *pChar = reinterpret_cast<ANTCharEntity *>(m_iCharacter);
    TVector4 vPos = pChar->m_vTranslation;
    TVector4 vOffset = TVector4::VEC_NEGY * (pChar->GetHalfSize()->y * m_fHeightScale);
    TVector2 vScreen(0.0f, 0.0f);
    TVector4 vTop = vPos + vOffset;
    if (ARenderer::ms_pSingleton->ConvertWorldToScreenClipped(&vTop, (TVector4 *)&vScreen, 0.0f, 0.0f, 0.0f, 0.0f) == 0)
        ShowText(1);
    else
        ShowText(0);
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    AGUISystem::ms_pSingleton->m_pRootElement->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = fWidth / pMode->m_iWidth;
    TFLOAT fScaleY = fHeight / pMode->m_iHeight;
    vScreen.x *= fScaleX;
    vScreen.y *= fScaleY;
    return vScreen;
}

void APlayerMarkerHudElement::FlashText()
{
    ShowText(1);
    m_pText->m_oText.SetAlpha(1.0f);
    StartFadeOut(1, AGameplayData::ms_pSingleton->m_pHud->m_fMarkerFadeTime);
}

TFLOAT APlayerMarkerHudElement::UnkStripped(const TCHAR **a_ppTop, const TCHAR **a_ppBottom, TINT a_iValue)
{
    *a_ppTop = "OverShadowTopBit";
    *a_ppBottom = "OverShadowBottomBit";
    return (TFLOAT)a_iValue;
}

void APlayerMarkerHudElement::ShowText(TINT a_iTextShown)
{
    m_iTextShown = a_iTextShown;
    if (a_iTextShown == 1) {
        ShowArrow(0);
        m_pText->m_uiFlags |= 1;
    } else {
        m_pText->m_uiFlags &= ~1;
    }
}

void APlayerMarkerHudElement::ShowArrow(TINT a_iArrowShown)
{
    m_iArrowShown = a_iArrowShown;
    if (m_pPicture1 != TNULL) {
        if (a_iArrowShown == 1)
            m_pPicture1->m_uiFlags |= 1;
        else
            m_pPicture1->m_uiFlags &= ~1;
        if (a_iArrowShown == 1) {
            ShowText(0);
            m_pPicture1->m_oPicture.m_iColour = -1;
        }
    }
    if (m_pPicture2 != TNULL) {
        if (a_iArrowShown == 1)
            m_pPicture2->m_uiFlags |= 1;
        else
            m_pPicture2->m_uiFlags &= ~1;
        if (a_iArrowShown == 1)
            m_pPicture2->m_oPicture.m_iColour = -1;
    }
}

void APlayerMarkerHudElement::PlaceArrow(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fDeltaTime)
{
    TINT iX = (TINT)a_fX;
    TINT iY = (TINT)a_fY;
    if (m_pPicture1 != TNULL && m_pArrowRect != TNULL) {
        iY -= m_piArrowLayout[0];
        if (ClampToScreenX(&iX, m_pArrowRect->GetWidth()) == TTRUE)
            m_pPicture1->SetTransform((TFLOAT)iX, (TFLOAT)iY, 0.0f);
        if (ClampToScreenY(&iY, m_pArrowRect->GetHeight()) == TTRUE)
            m_pPicture1->SetTransform((TFLOAT)iX, (TFLOAT)iY, 0.0f);
    }
    if (m_pPicture2 != TNULL && m_pSecondArrowRect != TNULL) {
        iX = (TINT)a_fX;
        if (ClampToScreenX(&iX, m_pSecondArrowRect->GetWidth()) == TTRUE)
            m_pPicture2->SetTransform((TFLOAT)iX, (TFLOAT)iY, 0.0f);
        iY += m_piArrowLayout[1];
        UpdateBob(iY, a_fDeltaTime);
        if (ClampToScreenY(&iY, m_pSecondArrowRect->GetHeight()) == TTRUE)
            m_pPicture2->SetTransform((TFLOAT)iX, (TFLOAT)iY, 0.0f);
    }
}

void APlayerMarkerHudElement::SetArrowOpacity(TFLOAT a_fArrowOpacity)
{
    if (m_pPicture1 != TNULL)
        m_pPicture1->m_oPicture.m_iColour = MakeColour(0xFF, 0xFF, 0xFF, (TINT)(a_fArrowOpacity * 255.0f));
    if (m_pPicture2 != TNULL)
        m_pPicture2->m_oPicture.m_iColour = MakeColour(0xFF, 0xFF, 0xFF, (TINT)(a_fArrowOpacity * 255.0f));
}

void APlayerMarkerHudElement::UpdateBob(TINT &a_rValue, TFLOAT a_fUnk)
{
    switch (m_iBobDirection) {
    case 0:
        m_iBobOffset -= (TINT)((TFLOAT)AHudData::ms_pSingleton->m_pMarker->m_iMarkerBobSpeed * a_fUnk);
        break;
    case 1:
        m_iBobOffset += (TINT)((TFLOAT)AHudData::ms_pSingleton->m_pMarker->m_iMarkerBobSpeed * a_fUnk);
        break;
    }
    a_rValue += m_iBobOffset;
    TMath::Clip(m_iBobOffset, 0, m_piArrowLayout[2]);
    if (m_iBobOffset == 0)
        m_iBobDirection = 1;
    if (m_piArrowLayout[2] == m_iBobOffset)
        m_iBobDirection = 0;
}

TBOOL APlayerMarkerHudElement::ClampToScreenX(TINT *a_pValue, TINT a_iUnk)
{
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    TFLOAT f0, f1;
    pRoot->GetDimensions(f0, f1);
    TINT iValue = *a_pValue;
    TINT iWidth = (TINT)f0;
    if (iValue < 0 || iValue > iWidth)
        return TFALSE;
    TINT iStep = (TINT)((TFLOAT)a_iUnk * 0.5f);
    if (iValue + iStep > iWidth - g_iGUIMarginRight) {
        *a_pValue = iWidth - g_iGUIMarginRight - iStep;
        return TTRUE;
    }
    if (iValue - iStep < g_iGUIMarginLeft) {
        *a_pValue = g_iGUIMarginLeft + iStep;
        return TTRUE;
    }
    return TTRUE;
}

TBOOL APlayerMarkerHudElement::ClampToScreenY(TINT *a_pValue, TINT a_iUnk)
{
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    TFLOAT f0, f1;
    pRoot->GetDimensions(f0, f1);
    TINT iHeight = (TINT)f1;
    TINT iStep = (TINT)((TFLOAT)a_iUnk * 0.5f);
    TINT iValue = *a_pValue;
    TINT iTop = iValue - iStep;
    if (iValue < 0 || iValue > iHeight)
        return TFALSE;
    if (iTop < 0) {
        *a_pValue = g_iGUIMarginTop + iStep;
        return TTRUE;
    }
    return iTop + a_iUnk <= iHeight - g_iGUIMarginBottom;
}
