// Unit 0x7F01A1A0-0x7F01B184: ACounterHudElement, a HUD element
// (include/game/AFloatHudElement.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/AFloatHudElement.h"
#include "game/ALoadingScreenState.h"
#include "toshi/T2Locale.h"
#include "game/AHudShownState.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TScheduler.h"
#include "game/ASSeqState.h"
#include "toshi/TMemory.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIText.h"
#include "game/T2GUITextBox.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextureSection.h"
#include "game/ASubquestItemManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUIFont.h"
#include "game/ACalamitous.h"
#include "game/AFreeCamera.h"
#include "game/ATextFormat.h"
#include "game/ALocaleString.h"

ACounterHudElement::ACounterHudElement()
    : AHudElement(0x100), m_iCounterShown(0), m_pFrame(TNULL), m_pBackground(TNULL), m_pIcon(TNULL)
{
    m_iFadingOut = 0;
    m_fFadeTime = 0.0f;
    m_iTokens = 0;
    m_vFramePosition.x = 0.0f;
    m_vFramePosition.y = 0.0f;
    m_iComplete = 0;
    m_pCount = TNULL;
    m_pCountShadow = TNULL;
    FormatTags(m_wszText, 0x40, ALocaleString::Collectables_Amount, PPropertyValue(0));
}

ACounterHudElement::~ACounterHudElement()
{
}

TBOOL ACounterHudElement::OnAttach()
{
    m_oStyle.m_pFont = g_pMediumFont;

    m_pCount = new T2GUITextBox();
    m_pCount->SetFont(m_oStyle.m_pFont, m_oStyle.m_pFont->GetTextWidth(m_wszText, 1.0f));
    m_pCount->SetText(m_wszText);
    m_pCount->SetFlag(1, TFALSE);

    m_pCountShadow = new T2GUITextBox();
    m_pCountShadow->SetFont(m_oStyle.m_pFont, m_oStyle.m_pFont->GetTextWidth(m_wszText, 1.0f));
    m_pCountShadow->SetText(m_wszText);
    m_pCountShadow->m_iColour = 0xFF;
    TFLOAT fZero = 0.0f;
    m_pCountShadow->SetFlag(1, TFALSE);

    m_pBackground = new T2GUIRectangle();
    m_pBackground->Create(1.0f, 1.0f);
    m_pBackground->SetFlag(1, TFALSE);

    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection("TickBit");
    m_pIcon = new AGUIFadingPicture();
    m_pIcon->SetSize((TFLOAT)(pSection->m_iRight - pSection->m_iLeft),
                          (TFLOAT)(pSection->m_iBottom - pSection->m_iTop));
    m_pIcon->SetAttachment(3, 5);
    m_pIcon->SetPicture(pSection);
    TFLOAT fScale = 1.75f;
    m_pIcon->SetFlag(1, TFALSE);
    m_pIcon->m_fAlphaDelay = AHudData::ms_pSingleton->m_pCounter->m_fFadeDelay;
    m_pIcon->m_fAlphaSpeed = AHudData::ms_pSingleton->m_pCounter->m_fFadeSpeed;
    T2GUITransform &rTransform = m_pIcon->m_oTransform;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = fScale;
    oScale.m_aVectors[0].y = fZero;
    oScale.m_aVectors[1].x = fZero;
    oScale.m_aVectors[1].y = fScale;
    oScale.m_aVectors[2].x = fZero;
    oScale.m_aVectors[2].y = fZero;
    rTransform.PreMultiply(oScale);

    m_pCountShadow->RemoveFromParent();
    m_pCountShadow->SetAttachment(3, 3);
    m_pCount->RemoveFromParent();
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pHudLayer;
    m_pCount->SetAttachment(3, 3);
    m_pBackground->RemoveFromParent();
    m_pBackground->SetAttachment(2, 2);

    m_pFrame = new T2GUIRectangle();
    TFLOAT fWidth, fHeight;
    GetSize(fWidth, fHeight);
    m_pFrame->Create(fWidth, fHeight);
    m_pFrame->Show();
    m_pFrame->SetAttachment(2, 2);
    m_pFrame->m_iColour = 0;
    m_pFrame->AddChildTail(m_pBackground);
    m_pFrame->AddChildTail(m_pCountShadow);
    m_pFrame->AddChildTail(m_pCount);
    m_pBackground->AddChildTail(m_pIcon);
    pRoot->AddChildTail(m_pFrame);
    m_pCountShadow->SetTransform((TFLOAT)m_oStyle.m_iX, (TFLOAT)m_oStyle.m_iY, fZero);

    m_pFrame->m_oTransform.GetTranslation(m_vFramePosition);
    return TTRUE;
}

void ACounterHudElement::OnDetach()
{
    if (m_pIcon) {
        m_pIcon->RemoveFromParent();
        delete m_pIcon;
        m_pIcon = TNULL;
    }
    if (m_pBackground) {
        m_pBackground->RemoveFromParent();
        delete m_pBackground;
        m_pBackground = TNULL;
    }
    if (m_pCount) {
        m_pCount->RemoveFromParent();
        delete m_pCount;
        m_pCount = TNULL;
    }
    if (m_pCountShadow) {
        m_pCountShadow->RemoveFromParent();
        delete m_pCountShadow;
        m_pCountShadow = TNULL;
    }
    if (m_pFrame) {
        m_pFrame->RemoveFromParent();
        delete m_pFrame;
        m_pFrame = TNULL;
    }
}

TBOOL ACounterHudElement::Show()
{
    ShowCounter(1);
    AHudShownState::ms_pSingleton->m_iCounterShown = 1;
    if (m_iComplete == 1)
        ShowComplete(1);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void ACounterHudElement::Hide()
{
    ShowCounter(0);
    AHudShownState::ms_pSingleton->m_iCounterShown = 0;
    ANickToonsWorldState::ms_pSingleton->m_HUDParams.SetFlags(ANickToonsWorldState::ms_pSingleton->m_HUDParams.m_uiFlags & 0xFFFFFEFF);
    if (m_pIcon != TNULL) {
        TINT iSaved = m_iComplete;
        ShowComplete(0);
        m_iComplete = iSaved;
    }
    m_bCurrentlyVisible = TFALSE;
}

void ACounterHudElement::ShowCounter(TINT a_iValue)
{
    if (m_pCount && m_pCountShadow && m_pBackground) {
        m_iCounterShown = a_iValue;
        if (a_iValue == 1) {
            m_pBackground->Show();
            m_pCount->Show();
            m_pCountShadow->Show();
        } else {
            if (m_pBackground->IsVisible() == TTRUE)
                m_pBackground->SetFlag(1, TFALSE);
            if (m_pCount->IsVisible() == TTRUE)
                m_pCount->SetFlag(1, TFALSE);
            if (m_pCountShadow->IsVisible() == TTRUE)
                m_pCountShadow->SetFlag(1, TFALSE);
        }
    }
}

void ACounterHudElement::ShowComplete(TINT a_iValue)
{
    m_iComplete = a_iValue;
    if (a_iValue == 1) {
        m_pCount->SetFlag(1, TFALSE);
        m_pCountShadow->SetFlag(1, TFALSE);
    } else if (m_pBackground && m_pBackground->IsVisible() == TTRUE) {
        m_pCount->Show();
        m_pCountShadow->Show();
    }
    m_pIcon->SetFlag(1, a_iValue);
}

void ACounterHudElement::StartFadeOut(TINT a_iValue)
{
    m_iFadingOut = a_iValue;
    m_fFadeTime = AHudData::ms_pSingleton->m_pCounter->m_fFadeDelay;
    if (m_pIcon)
        m_pIcon->SetAlphaAnimation(a_iValue, 0, 1);
}

void ACounterHudElement::UpdateFadeOut(TFLOAT a_fDeltaTime)
{
    TUINT32 uiCountColour = m_pCount->m_iColour;
    TUINT32 uiShadowColour = m_pCountShadow->m_iColour;
    TUINT32 uiBackColour = m_pBackground->m_iColour;
    TINT iMax = 0xFF;
    TFLOAT fAlpha = (TFLOAT)(TINT)(uiCountColour & 0xFF) / (TFLOAT)iMax;
    TFLOAT fCountRed = (TFLOAT)(TINT)(uiCountColour >> 24) / (TFLOAT)iMax;
    TFLOAT fShadowRed = (TFLOAT)(TINT)(uiShadowColour >> 24) / (TFLOAT)iMax;
    TFLOAT fBackRed = (TFLOAT)(TINT)(uiBackColour >> 24) / (TFLOAT)iMax;
    fAlpha -= a_fDeltaTime * AHudData::ms_pSingleton->m_pCounter->m_fFadeSpeed;
    TMath::Clip(fAlpha, 0.0f, 1.0f);
    if (fAlpha <= 0.0f) {
        m_iFadingOut = 0;
        Hide();
        return;
    }

    TINT iCountRed = (TINT)(fCountRed * (TFLOAT)iMax);
    TINT iAlpha = (TINT)(fAlpha * (TFLOAT)iMax);
    TINT iShadowRed = (TINT)(fShadowRed * (TFLOAT)iMax);
    TINT iBackRed = (TINT)(fBackRed * (TFLOAT)iMax);
    uiCountColour = (iCountRed << 24) | (iCountRed << 16) | (iCountRed << 8) | iAlpha;
    uiShadowColour = (iShadowRed << 24) | (iShadowRed << 16) | (iShadowRed << 8) | iAlpha;
    uiBackColour = (iBackRed << 24) | (iBackRed << 16) | (iBackRed << 8) | iAlpha;
    m_pBackground->m_iColour = uiBackColour;
    m_pCount->m_iColour = uiCountColour;
    m_pCountShadow->m_iColour = uiShadowColour;
}

void ACounterHudElement::SetCounterText(const TWCHAR *a_wszText)
{
    m_pCount->SetText(a_wszText);
    m_pCountShadow->SetText(a_wszText);
    m_pCount->SetLayoutWidth(m_oStyle.m_pFont->GetTextWidth(a_wszText, 1.0f));
    m_pCountShadow->SetLayoutWidth(m_oStyle.m_pFont->GetTextWidth(a_wszText, 1.0f));
}

void ACounterHudElement::Update(TFLOAT a_fDeltaTime)
{
    if (m_iCounterShown != 1)
        return;
    TBOOL bRaised = AHudShownState::ms_pSingleton->m_iPictureShown == 1 && AHudShownState::ms_pSingleton->m_iCounterShown == 1;
    if (bRaised == TTRUE) {
        T2GUITransform &rTransform = m_pFrame->m_oTransform;
        rTransform.SetTranslation(m_vFramePosition.x, m_vFramePosition.y + AHudData::ms_pSingleton->m_pCounter->m_fRaisedY);
    } else {
        m_pFrame->m_oTransform.SetTranslation(m_vFramePosition.x, m_vFramePosition.y);
    }
    if (m_fFadeTime >= 0.0f) {
        m_fFadeTime -= a_fDeltaTime;
        if (m_fFadeTime >= 0.0f)
            return;
    }
    if (m_iFadingOut == 1)
        UpdateFadeOut(a_fDeltaTime);
}

void ACounterHudElement::UpdateCounter()
{
    ANickToonsWorldState::ms_pSingleton->m_HUDParams.SetFlags(ANickToonsWorldState::ms_pSingleton->m_HUDParams.m_uiFlags | 0x100);
    if (ASubquestItemManager::IsSingletonCreated() == TTRUE) {
        m_iTokens = ASubquestItemManager::ms_pSingleton->GetTokenTotal();
        FormatTags(m_wszText, 0x40, ALocaleString::Collectables_Amount, PPropertyValue(m_iTokens));
        SetCounterText(m_wszText);
        m_oStyle.m_pIcon = ASubquestItemManager::ms_pSingleton->GetIcon();
        m_oStyle.m_uiColour = ASubquestItemManager::ms_pSingleton->GetIconColour();
        if (m_oStyle.m_pIcon) {
            m_pBackground->Create((TFLOAT)(m_oStyle.m_pIcon->m_iRight - m_oStyle.m_pIcon->m_iLeft),
                                  (TFLOAT)(m_oStyle.m_pIcon->m_iBottom - m_oStyle.m_pIcon->m_iTop));
            m_pBackground->SetMaterial(m_oStyle.m_pIcon);
        }
        if (m_pCount && m_pCountShadow)
            m_pCount->m_iColour = m_oStyle.m_uiColour;
        UpdateSize();
        m_pBackground->SetAlpha(1.0f);
        m_pCount->SetAlpha(1.0f);
        m_pCountShadow->SetAlpha(1.0f);
        if (m_pIcon)
            m_pIcon->m_oPicture.SetAlpha(1.0f);
        m_iFadingOut = 0;
        m_fFadeTime = 0.0f;
    }
}

void ACounterHudElement::UpdateSize()
{
    TFLOAT fWidth, fHeight;
    GetSize(fWidth, fHeight);
    m_pFrame->SetDimensions(fWidth, fHeight);
}

void ACounterHudElement::GetSize(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fX1, fY1, fX2, fY2;
    m_pCount->GetDimensions(fX1, fY1);
    m_pBackground->GetDimensions(fX2, fY2);
    a_rfX = fX1 + fX2 + 4.0f;
    a_rfY = fY2;
}
