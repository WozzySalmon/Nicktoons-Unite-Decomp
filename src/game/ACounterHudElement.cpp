// Unit 0x7F01A1A0-0x7F01B184: ACounterHudElement, a HUD element
// (include/game/AFloatHudElement.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/AFloatHudElement.h"
#include "game/ALoadingScreenState.h"
#include "toshi/T2Locale.h"
#include "game/TUnk7F015928.h"
#include "game/AWorldStateView.h"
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

ACounterHudElement::ACounterHudElement()
    : AHudElement(0x100), m_iUnk18(0), m_pUnk1C(TNULL), m_pUnk20(TNULL), m_pUnk24(TNULL)
{
    m_iUnk5C = 0;
    m_fUnk60 = 0.0f;
    m_iUnkE4 = 0;
    m_vUnkE8.x = 0.0f;
    m_vUnkE8.y = 0.0f;
    m_iUnkF0 = 0;
    m_pUnk28 = TNULL;
    m_pUnk2C = TNULL;
    Unk7F0124B0(m_wszText, 0x40, 0x5E, PPropertyValue(0));
}

ACounterHudElement::~ACounterHudElement()
{
}

TBOOL ACounterHudElement::OnAttach()
{
    m_oStyle.m_pFont = (T2GUIFont *)ATitleFont::ms_pValue;

    m_pUnk28 = new T2GUITextBox();
    m_pUnk28->SetFont(m_oStyle.m_pFont, m_oStyle.m_pFont->GetTextWidth(m_wszText, 1.0f));
    m_pUnk28->SetText(m_wszText);
    m_pUnk28->SetFlag(1, TFALSE);

    m_pUnk2C = new T2GUITextBox();
    m_pUnk2C->SetFont(m_oStyle.m_pFont, m_oStyle.m_pFont->GetTextWidth(m_wszText, 1.0f));
    m_pUnk2C->SetText(m_wszText);
    m_pUnk2C->m_iUnk3C = 0xFF;
    TFLOAT fZero = 0.0f;
    m_pUnk2C->SetFlag(1, TFALSE);

    m_pUnk20 = new T2GUIRectangle();
    m_pUnk20->Create(1.0f, 1.0f);
    m_pUnk20->SetFlag(1, TFALSE);

    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection("TickBit");
    m_pUnk24 = new AGUIFadingPicture();
    m_pUnk24->SetSize((TFLOAT)(pSection->m_iUnk10 - pSection->m_iUnk08),
                          (TFLOAT)(pSection->m_iUnk14 - pSection->m_iUnk0C));
    m_pUnk24->SetAttachment(3, 5);
    m_pUnk24->SetPicture(pSection);
    TFLOAT fScale = 1.75f;
    m_pUnk24->SetFlag(1, TFALSE);
    m_pUnk24->m_fUnk84 = AHudData::ms_pSingleton->m_pUnk24->m_fUnk00;
    m_pUnk24->m_fUnk80 = AHudData::ms_pSingleton->m_pUnk24->m_fUnk04;
    T2GUITransform &rTransform = m_pUnk24->m_oTransform;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = fScale;
    oScale.m_aVectors[0].y = fZero;
    oScale.m_aVectors[1].x = fZero;
    oScale.m_aVectors[1].y = fScale;
    oScale.m_aVectors[2].x = fZero;
    oScale.m_aVectors[2].y = fZero;
    rTransform.PreMultiply(oScale);

    m_pUnk2C->RemoveFromParent();
    m_pUnk2C->SetAttachment(3, 3);
    m_pUnk28->RemoveFromParent();
    T2GUIElement *pRoot = AInGameHud::ms_pSingleton->m_pUnk28;
    m_pUnk28->SetAttachment(3, 3);
    m_pUnk20->RemoveFromParent();
    m_pUnk20->SetAttachment(2, 2);

    m_pUnk1C = new T2GUIRectangle();
    TFLOAT fWidth, fHeight;
    GetSize(fWidth, fHeight);
    m_pUnk1C->Create(fWidth, fHeight);
    m_pUnk1C->Show();
    m_pUnk1C->SetAttachment(2, 2);
    m_pUnk1C->m_iUnk3C = 0;
    m_pUnk1C->AddChildTail(m_pUnk20);
    m_pUnk1C->AddChildTail(m_pUnk2C);
    m_pUnk1C->AddChildTail(m_pUnk28);
    m_pUnk20->AddChildTail(m_pUnk24);
    pRoot->AddChildTail(m_pUnk1C);
    m_pUnk2C->SetTransform((TFLOAT)m_oStyle.m_iX, (TFLOAT)m_oStyle.m_iY, fZero);

    m_pUnk1C->m_oTransform.GetTranslation(m_vUnkE8);
    return TTRUE;
}

void ACounterHudElement::OnDetach()
{
    if (m_pUnk24) {
        m_pUnk24->RemoveFromParent();
        delete m_pUnk24;
        m_pUnk24 = TNULL;
    }
    if (m_pUnk20) {
        m_pUnk20->RemoveFromParent();
        delete m_pUnk20;
        m_pUnk20 = TNULL;
    }
    if (m_pUnk28) {
        m_pUnk28->RemoveFromParent();
        delete m_pUnk28;
        m_pUnk28 = TNULL;
    }
    if (m_pUnk2C) {
        m_pUnk2C->RemoveFromParent();
        delete m_pUnk2C;
        m_pUnk2C = TNULL;
    }
    if (m_pUnk1C) {
        m_pUnk1C->RemoveFromParent();
        delete m_pUnk1C;
        m_pUnk1C = TNULL;
    }
}

TBOOL ACounterHudElement::Show()
{
    ShowCounter(1);
    TUnk7F015928::ms_pSingleton->m_iUnk8 = 1;
    if (m_iUnkF0 == 1)
        ShowComplete(1);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void ACounterHudElement::Hide()
{
    ShowCounter(0);
    TUnk7F015928::ms_pSingleton->m_iUnk8 = 0;
    AWorldStateView::ms_pSingleton->m_HUDParams.SetFlags(AWorldStateView::ms_pSingleton->m_HUDParams.m_uiFlags & 0xFFFFFEFF);
    if (m_pUnk24 != TNULL) {
        TINT iSaved = m_iUnkF0;
        ShowComplete(0);
        m_iUnkF0 = iSaved;
    }
    m_bCurrentlyVisible = TFALSE;
}

void ACounterHudElement::ShowCounter(TINT a_iValue)
{
    if (m_pUnk28 && m_pUnk2C && m_pUnk20) {
        m_iUnk18 = a_iValue;
        if (a_iValue == 1) {
            m_pUnk20->Show();
            m_pUnk28->Show();
            m_pUnk2C->Show();
        } else {
            if (m_pUnk20->IsVisible() == TTRUE)
                m_pUnk20->SetFlag(1, TFALSE);
            if (m_pUnk28->IsVisible() == TTRUE)
                m_pUnk28->SetFlag(1, TFALSE);
            if (m_pUnk2C->IsVisible() == TTRUE)
                m_pUnk2C->SetFlag(1, TFALSE);
        }
    }
}

void ACounterHudElement::ShowComplete(TINT a_iValue)
{
    m_iUnkF0 = a_iValue;
    if (a_iValue == 1) {
        m_pUnk28->SetFlag(1, TFALSE);
        m_pUnk2C->SetFlag(1, TFALSE);
    } else if (m_pUnk20 && m_pUnk20->IsVisible() == TTRUE) {
        m_pUnk28->Show();
        m_pUnk2C->Show();
    }
    m_pUnk24->SetFlag(1, a_iValue);
}

void ACounterHudElement::StartFadeOut(TINT a_iValue)
{
    m_iUnk5C = a_iValue;
    m_fUnk60 = AHudData::ms_pSingleton->m_pUnk24->m_fUnk00;
    if (m_pUnk24)
        m_pUnk24->SetAlphaAnimation(a_iValue, 0, 1);
}

void ACounterHudElement::UpdateFadeOut(TFLOAT a_fDeltaTime)
{
    TUINT32 uiCountColour = m_pUnk28->m_iUnk3C;
    TUINT32 uiShadowColour = m_pUnk2C->m_iUnk3C;
    TUINT32 uiBackColour = m_pUnk20->m_iUnk3C;
    TINT iMax = 0xFF;
    TFLOAT fAlpha = (TFLOAT)(TINT)(uiCountColour & 0xFF) / (TFLOAT)iMax;
    TFLOAT fCountRed = (TFLOAT)(TINT)(uiCountColour >> 24) / (TFLOAT)iMax;
    TFLOAT fShadowRed = (TFLOAT)(TINT)(uiShadowColour >> 24) / (TFLOAT)iMax;
    TFLOAT fBackRed = (TFLOAT)(TINT)(uiBackColour >> 24) / (TFLOAT)iMax;
    fAlpha -= a_fDeltaTime * AHudData::ms_pSingleton->m_pUnk24->m_fUnk04;
    TMath::Clip(fAlpha, 0.0f, 1.0f);
    if (fAlpha <= 0.0f) {
        m_iUnk5C = 0;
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
    m_pUnk20->m_iUnk3C = uiBackColour;
    m_pUnk28->m_iUnk3C = uiCountColour;
    m_pUnk2C->m_iUnk3C = uiShadowColour;
}

void ACounterHudElement::SetCounterText(const TWCHAR *a_wszText)
{
    m_pUnk28->SetText(a_wszText);
    m_pUnk2C->SetText(a_wszText);
    m_pUnk28->SetLayoutWidth(m_oStyle.m_pFont->GetTextWidth(a_wszText, 1.0f));
    m_pUnk2C->SetLayoutWidth(m_oStyle.m_pFont->GetTextWidth(a_wszText, 1.0f));
}

void ACounterHudElement::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk18 != 1)
        return;
    TBOOL bRaised = TUnk7F015928::ms_pSingleton->m_iUnk4 == 1 && TUnk7F015928::ms_pSingleton->m_iUnk8 == 1;
    if (bRaised == TTRUE) {
        T2GUITransform &rTransform = m_pUnk1C->m_oTransform;
        rTransform.SetTranslation(m_vUnkE8.x, m_vUnkE8.y + AHudData::ms_pSingleton->m_pUnk24->m_fUnk08);
    } else {
        m_pUnk1C->m_oTransform.SetTranslation(m_vUnkE8.x, m_vUnkE8.y);
    }
    if (m_fUnk60 >= 0.0f) {
        m_fUnk60 -= a_fDeltaTime;
        if (m_fUnk60 >= 0.0f)
            return;
    }
    if (m_iUnk5C == 1)
        UpdateFadeOut(a_fDeltaTime);
}

void ACounterHudElement::UpdateCounter()
{
    AWorldStateView::ms_pSingleton->m_HUDParams.SetFlags(AWorldStateView::ms_pSingleton->m_HUDParams.m_uiFlags | 0x100);
    if (ASubquestItemManager::IsSingletonCreated() == TTRUE) {
        m_iUnkE4 = ASubquestItemManager::ms_pSingleton->GetTokenTotal();
        Unk7F0124B0(m_wszText, 0x40, 0x5E, PPropertyValue(m_iUnkE4));
        SetCounterText(m_wszText);
        m_oStyle.m_pUnk08 = ASubquestItemManager::ms_pSingleton->GetIcon();
        m_oStyle.m_uiColour = ASubquestItemManager::ms_pSingleton->GetIconColour();
        if (m_oStyle.m_pUnk08) {
            m_pUnk20->Create((TFLOAT)(m_oStyle.m_pUnk08->m_iUnk10 - m_oStyle.m_pUnk08->m_iUnk08),
                                  (TFLOAT)(m_oStyle.m_pUnk08->m_iUnk14 - m_oStyle.m_pUnk08->m_iUnk0C));
            m_pUnk20->SetMaterial(m_oStyle.m_pUnk08);
        }
        if (m_pUnk28 && m_pUnk2C)
            m_pUnk28->m_iUnk3C = m_oStyle.m_uiColour;
        UpdateSize();
        m_pUnk20->SetAlpha(1.0f);
        m_pUnk28->SetAlpha(1.0f);
        m_pUnk2C->SetAlpha(1.0f);
        if (m_pUnk24)
            m_pUnk24->m_oPicture.SetAlpha(1.0f);
        m_iUnk5C = 0;
        m_fUnk60 = 0.0f;
    }
}

void ACounterHudElement::UpdateSize()
{
    TFLOAT fWidth, fHeight;
    GetSize(fWidth, fHeight);
    m_pUnk1C->SetDimensions(fWidth, fHeight);
}

void ACounterHudElement::GetSize(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fX1, fY1, fX2, fY2;
    m_pUnk28->GetDimensions(fX1, fY1);
    ((T2GUITextBox *)m_pUnk20)->GetDimensions(fX2, fY2);
    a_rfX = fX1 + fX2 + 4.0f;
    a_rfY = fY2;
}
