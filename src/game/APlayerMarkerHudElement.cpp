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

// A colour from its channels, as 0xRRGGBBAA (see game/AWeaponUpgradeList.cpp).
static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

APlayerMarkerHudElement::APlayerMarkerHudElement(TINT a_iUnk)
    : AHudElement(2)
{
    m_iFadingOut = 0;
    m_fFadeOutDelay = 0.0f;
    m_iCharacter = a_iUnk;
    m_pElement28 = TNULL;
    m_iMarkerShown = 0;
    m_iTextShown = 0;
    m_iArrowShown = 0;
    m_iUnk38 = 1;
    m_iBobOffset = 0;
    m_pArrowRect = TNULL;
    m_pSecondArrowRect = TNULL;
    m_pElement44 = TNULL;
    m_iBobDirection = 1;
    m_pElement48 = TNULL;
}

APlayerMarkerHudElement::~APlayerMarkerHudElement()
{
}

TBOOL APlayerMarkerHudElement::OnAttach()
{
    m_pFont = ALargeFont::ms_pSingleton;
    m_pElement28 = new AGUIFadingText();
    m_pElement28->SetUpText((TINT)m_pFont, (const TWCHAR *)L"", 0.0f);
    m_pElement28->SetAttachment(0, 4);
    m_pElement28->m_uiVisibilityMask = 1;
    m_pElement28->SetFlag(1, TFALSE);
    m_pElement28->m_oText.m_uiColour = Unk7F211480Colour(AGameplayData::ms_pSingleton->GetHud()->m_fMarkerRed,
                                                         AGameplayData::ms_pSingleton->GetHud()->m_fMarkerGreen,
                                                         AGameplayData::ms_pSingleton->GetHud()->m_fMarkerBlue, 1.0f);
    SetMarkerText((const TWCHAR *)L"");
    m_pElement44 = new AGUIPicture();
    m_pElement48 = new AGUIPicture();
    m_pElement44->SetEnabled(TTRUE);
    m_pElement48->SetEnabled(TTRUE);
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
    m_pElement44->RemoveFromParent();
    m_pElement44->SetAttachment(0, 0);
    m_pElement48->RemoveFromParent();
    m_pElement48->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pElement48);
    pRoot->AddChildTail(m_pElement44);
    pRoot->AddChildTail(m_pElement28);
    return TTRUE;
}

void APlayerMarkerHudElement::OnDetach()
{
    if (m_pElement28 != TNULL) {
        m_pElement28->RemoveFromParent();
        delete m_pElement28;
        m_pElement28 = TNULL;
    }
    if (m_pElement44 != TNULL) {
        m_pElement44->RemoveFromParent();
        delete m_pElement44;
        m_pElement44 = TNULL;
    }
    if (m_pElement48 != TNULL) {
        m_pElement48->RemoveFromParent();
        delete m_pElement48;
        m_pElement48 = TNULL;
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

void APlayerMarkerHudElement::ShowMarker(TINT a_iUnk)
{
    m_iMarkerShown = a_iUnk;
    if (a_iUnk != 1 || AInGameHud::ms_pSingleton->IsFlyThroughPlaying() != 1)
        ShowText(a_iUnk);
}

void APlayerMarkerHudElement::StartFadeOut(TINT a_iUnk, TFLOAT a_fUnk)
{
    m_iFadingOut = a_iUnk;
    m_fFadeOutDelay = a_fUnk;
}

void APlayerMarkerHudElement::UpdateFadeOut(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = 0.0f;
    if (m_iTextShown == 1)
        fValue = T2GUIElement_GetAlpha(&m_pElement28->m_oText);
    else if (m_iArrowShown == 1)
        fValue = (TINT)(TUINT8)m_pElement44->m_iUnk94;
    else
        return;
    fValue -= a_fDeltaTime * AGameplayData::ms_pSingleton->GetHud()->m_fMarkerFadeSpeed;
    TMath::Clip(fValue, 0.0f, 1.0f);
    if (m_iTextShown == 1)
        T2GUIElement_SetAlpha(&m_pElement28->m_oText, fValue);
    if (m_iArrowShown == 1)
        SetArrowOpacity(fValue);
    if (fValue <= 0.0f) {
        m_iFadingOut = 0;
        ShowText(0);
        ShowArrow(0);
    }
}

void APlayerMarkerHudElement::SetTextX(TINT a_iUnk)
{
    TFLOAT fX, fY;
    m_pElement28->GetDimensions(fX, fY);
    ClampToScreenX(&a_iUnk, (TINT)fX);
    T2GUITransform &rTransform = m_pElement28->GetTransform();
    rTransform.SetTranslation((TFLOAT)a_iUnk, rTransform.m_aVectors[2].y);
}

void APlayerMarkerHudElement::SetTextY(TINT a_iUnk)
{
    TFLOAT fX, fY;
    m_pElement28->GetDimensions(fX, fY);
    ClampToScreenY(&a_iUnk, (TINT)fY);
    T2GUITransform &rTransform = m_pElement28->GetTransform();
    rTransform.SetTranslation(rTransform.m_aVectors[2].x, (TFLOAT)a_iUnk);
}

TINT APlayerMarkerHudElement::IsMarkerShown()
{
    return m_iMarkerShown;
}

void APlayerMarkerHudElement::SetMarkerText(const TWCHAR *a_wszText)
{
    if (m_pElement28 != TNULL) {
        T2GUITextBoxView *pText = &m_pElement28->m_oText;
        pText->m_wszText = a_wszText;
        pText->m_iUnk5C = 1;
        T2GUITextBox_SetFixedSize(&m_pElement28->m_oText, 1, T2GUIFont_GetTextWidth(m_pFont, a_wszText, 1.0f), T2GUIFont_GetLineHeight(m_pFont));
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
        AHudTuning *pInner = (AHudTuning *)AGameplayData::ms_pSingleton->GetHud();
        m_fHeightScale = ((pInner->m_fMarkerFar - pInner->m_fMarkerNear) * (fPlayer / pInner->m_fMarkerMaxDistance) + pInner->m_fMarkerNear + fX) * 0.5f;
        if (m_iTextShown == 1) {
            SetTextX((TINT)GetHeadScreenPosition().x);
            SetTextY((TINT)GetHeadScreenPosition().y);
        }
        if (m_iArrowShown == 1)
            PlaceArrow(GetHeadScreenPosition().x, GetHeadScreenPosition().y, a_fDeltaTime);
    }
}

AHudPair APlayerMarkerHudElement::GetHeadScreenPosition()
{
    ANTCharEntity *pChar = reinterpret_cast<ANTCharEntity *>(m_iCharacter);
    TVector4 vPos = pChar->m_vTranslation;
    TVector4 vOffset = TVector4::VEC_NEGY * (pChar->GetHalfSize()->y * m_fHeightScale);
    AHudPair vScreen(0.0f, 0.0f);
    TVector4 vTop = vPos + vOffset;
    if (ARenderer::ms_pSingleton->ConvertWorldToScreenClipped(&vTop, (TVector4 *)&vScreen, 0.0f, 0.0f, 0.0f, 0.0f) == 0)
        ShowText(1);
    else
        ShowText(0);
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    AGUISystemView::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = fWidth / pMode->m_iWidth;
    TFLOAT fScaleY = fHeight / pMode->m_iHeight;
    vScreen.x *= fScaleX;
    vScreen.y *= fScaleY;
    return vScreen;
}

void APlayerMarkerHudElement::FlashText()
{
    ShowText(1);
    T2GUIElement_SetAlpha(&m_pElement28->m_oText, 1.0f);
    StartFadeOut(1, AGameplayData::ms_pSingleton->m_pHud->m_fMarkerFadeTime);
}

TFLOAT APlayerMarkerHudElement::UnkStripped(const TCHAR **a_ppTop, const TCHAR **a_ppBottom, TINT a_iValue)
{
    *a_ppTop = "OverShadowTopBit";
    *a_ppBottom = "OverShadowBottomBit";
    return (TFLOAT)a_iValue;
}

void APlayerMarkerHudElement::ShowText(TINT a_iUnk)
{
    m_iTextShown = a_iUnk;
    if (a_iUnk == 1) {
        ShowArrow(0);
        m_pElement28->m_uiFlags |= 1;
    } else {
        m_pElement28->m_uiFlags &= ~1;
    }
}

void APlayerMarkerHudElement::ShowArrow(TINT a_iUnk)
{
    m_iArrowShown = a_iUnk;
    if (m_pElement44 != TNULL) {
        if (a_iUnk == 1)
            m_pElement44->m_uiFlags |= 1;
        else
            m_pElement44->m_uiFlags &= ~1;
        if (a_iUnk == 1) {
            ShowText(0);
            m_pElement44->m_iUnk94 = -1;
        }
    }
    if (m_pElement48 != TNULL) {
        if (a_iUnk == 1)
            m_pElement48->m_uiFlags |= 1;
        else
            m_pElement48->m_uiFlags &= ~1;
        if (a_iUnk == 1)
            m_pElement48->m_iUnk94 = -1;
    }
}

void APlayerMarkerHudElement::PlaceArrow(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fDeltaTime)
{
    TINT iX = (TINT)a_fX;
    TINT iY = (TINT)a_fY;
    if (m_pElement44 != TNULL && m_pArrowRect != TNULL) {
        iY -= m_piArrowLayout[0];
        if (ClampToScreenX(&iX, m_pArrowRect->GetWidth()) == TTRUE)
            m_pElement44->SetTransform((TFLOAT)iX, (TFLOAT)iY, 0.0f);
        if (ClampToScreenY(&iY, m_pArrowRect->GetHeight()) == TTRUE)
            m_pElement44->SetTransform((TFLOAT)iX, (TFLOAT)iY, 0.0f);
    }
    if (m_pElement48 != TNULL && m_pSecondArrowRect != TNULL) {
        iX = (TINT)a_fX;
        if (ClampToScreenX(&iX, m_pSecondArrowRect->GetWidth()) == TTRUE)
            m_pElement48->SetTransform((TFLOAT)iX, (TFLOAT)iY, 0.0f);
        iY += m_piArrowLayout[1];
        UpdateBob(iY, a_fDeltaTime);
        if (ClampToScreenY(&iY, m_pSecondArrowRect->GetHeight()) == TTRUE)
            m_pElement48->SetTransform((TFLOAT)iX, (TFLOAT)iY, 0.0f);
    }
}

void APlayerMarkerHudElement::SetArrowOpacity(TFLOAT a_fUnk)
{
    if (m_pElement44 != TNULL)
        m_pElement44->m_iUnk94 = MakeColour(0xFF, 0xFF, 0xFF, (TINT)(a_fUnk * 255.0f));
    if (m_pElement48 != TNULL)
        m_pElement48->m_iUnk94 = MakeColour(0xFF, 0xFF, 0xFF, (TINT)(a_fUnk * 255.0f));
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
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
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
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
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
