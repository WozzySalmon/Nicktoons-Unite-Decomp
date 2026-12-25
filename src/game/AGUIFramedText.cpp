// Unit 0x7F214FF0-0x7F215A70: AGUIFramedText.
#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/APlasmaBackground.h"
#include "game/AGUIFader.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"
#include "game/AHudIcon.h"
#include "game/AGUIMaterialPicture.h"
#include "game/AHudHealthIcon.h"
#include "game/AHudLivesCounter.h"
#include "game/AHudCharacterIcon.h"
#include "game/AHudPlayerIcon.h"
#include "game/AHudEnergyIcon.h"
#include "game/AHudWeaponIcon.h"
#include "game/ACharacterHud.h"
#include "game/AHudCountIcon.h"
#include "game/AButtonHint.h"
#include "game/AButtonHintRow.h"
#include "game/AHudPlayerIconRow.h"
#include "game/ARandom.h"
#include "game/AGUIMenuButton.h"
#include "game/AGUISpinEntry.h"
#include "toshi/TStringManager.h"
#include "game/AWeaponManager.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/AHudData.h"
#include "game/T2GUIPolygon.h"
#include "game/AMessageBoxHudElement.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/AMenuFont.h"
#include "toshi/T2Locale.h"
#include "game/AInGameHud.h"
#include "game/APlayerEntity.h"
#include "game/ATokenManager.h"
#include "game/AGUIQuestionBox.h"
#include "game/ALivesManager.h"
#include "toshi/PPropertyReader.h"
#include "game/AGUIFrame.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/A2GUIRenderer.h"

TFLOAT T2GUIFont_GetLinesMargin(void *a_pFont) __asm__("GetLinesMargin__9T2GUIFont");

void ShakeTextCallback(void *a_pUnk, TFLOAT *a_pfX, TFLOAT *a_pfY);

// ---- AGUIFramedText: the menu's text box ----

AGUIFramedText::AGUIFramedText()
    : m_pFont(TNULL)
{
    m_fMargin = 0.0f;
    m_fTextScale = 0.5f;
    m_fSelectedScale = 0.75f;
    m_iSelected = 0;
    m_pwszCopy = TNULL;
    m_iFixedColour = 0;
    m_iFixedHeight = 0;
}

AGUIFramedText::~AGUIFramedText()
{
    m_pFrame->RemoveFromParent();
    if (m_pFrame)
        delete m_pFrame;
    for (TINT i = 0; i < 2; i++) {
        m_apKnob[i]->RemoveFromParent();
        if (m_apKnob[i])
            delete m_apKnob[i];
    }
    TFree(m_pwszCopy);
}

void AGUIFramedText::SetText(AMenuFont *a_pFont, TFLOAT a_fWidth, const TWCHAR *a_wszText, TFLOAT a_fMargin,
                           TFLOAT a_fScale, TFLOAT a_fScaleSelected)
{
    m_fTextScale = a_fScale;
    m_fSelectedScale = a_fScaleSelected;
    m_fMargin = a_fMargin;
    m_fTextWidth = a_fWidth;
    m_pFont = a_pFont;
    T2GUITextBox *pText = &m_oText;
    T2GUITextBox_SetFont(pText, a_pFont, a_fWidth);
    pText->SetColour(Unk7F211480Colour(0.0f, 1.0f, 0.0f, 1.0f));
    pText->SetText(a_wszText);
    pText->SetScale(m_fTextScale);
    m_pFrame = new AGUIAnimatedPicture(3, 0.05f);
    T2GUITextureSection *pEntry = T2GUITextureSectionManager_GetTextureSection("zap1");
    m_pFrame->SetPictureSize((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_pFrame->m_oTransform.Scale(1.0f, AHudData::ms_pSingleton->m_pMenu->m_fTextFrameScale);
    m_pFrame->SetFramePicture(0, pEntry);
    T2GUITextureSection *pZap2 = T2GUITextureSectionManager_GetTextureSection("zap2");
    m_pFrame->SetFramePicture(1, pZap2);
    T2GUITextureSection *pZap3 = T2GUITextureSectionManager_GetTextureSection("zap3");
    m_pFrame->SetFramePicture(2, pZap3);
    for (TINT i = 0; i < 2; i++) {
        pEntry = T2GUITextureSectionManager_GetTextureSection("MenuKnob");
        m_apKnob[i] = new T2GUIRectangle();
        m_apKnob[i]->Create((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
        SetMaterial(m_apKnob[i], pEntry);
    }
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_apKnob[1]->GetUV(&vUV0, &vUV1, &vUV2, &vUV3);
    m_apKnob[1]->SetUV(&vUV1, &vUV0, &vUV3, &vUV2);
    TFree(m_pwszCopy);
    m_pwszCopy = TStringManager::String16Duplicate(a_wszText, -1);
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pFrame->SetDimensions(m_fTextWidth, fHeight);
}

void AGUIFramedText::Highlight()
{
    T2GUITextBox *pText = &m_oText;
    pText->m_fTextScale = m_fSelectedScale;
    pText->m_iHeightDirty = 1;
    if (m_iFixedColour == 0)
        pText->m_iColour = -1;
    pText->m_fWidth = m_fTextWidth * m_fSelectedScale;
    pText->m_iHeightDirty = 1;
    m_pFrame->RemoveFromParent();
    AGUIAnimatedPicture *pFrame = m_pFrame;
    pFrame->m_iPivot = pFrame->m_iAnchor = 4;
    AddChildTail(m_pFrame);
    m_apKnob[0]->RemoveFromParent();
    T2GUIRectangle *pKnob0 = m_apKnob[0];
    pKnob0->m_iAnchor = 3;
    pKnob0->m_iPivot = 4;
    AddChildTail(m_apKnob[0]);
    m_apKnob[1]->RemoveFromParent();
    T2GUIRectangle *pKnob1 = m_apKnob[1];
    pKnob1->m_iAnchor = 5;
    pKnob1->m_iPivot = 4;
    AddChildTail(m_apKnob[1]);
    m_iSelected = 1;
}

void AGUIFramedText::Unhighlight()
{
    m_pFrame->RemoveFromParent();
    for (TINT i = 0; i < 2; i++)
        m_apKnob[i]->RemoveFromParent();
    T2GUITextBox *pText = &m_oText;
    pText->m_fTextScale = m_fTextScale;
    pText->m_iHeightDirty = 1;
    pText->m_fWidth = m_fTextWidth;
    if (m_iFixedColour == 0) {
        if (m_bEnabled != 0)
            pText->m_iColour = 0xFF00FF;
        else
            pText->m_iColour = 0x7F00FF;
    }
    m_iSelected = 0;
}

void AGUIFramedText::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
    if (m_iFixedColour == 0)
        m_oText.m_iColour = (a_bEnabled != 0 ? 0xFF0000 : 0x7F0000) | 0xFF;
}

void AGUIFramedText::SetTextColour(TUINT32 a_uiColour, TINT a_iFixed)
{
    m_oText.m_iColour = a_uiColour;
    m_iFixedColour = a_iFixed;
    m_bEnabled = a_iFixed ^ 1;
}

void AGUIFramedText::Render()
{
    T2GUIElement::Render();
    if (m_iSelected != 0)
        m_oText.RenderWithCallback((void *)ShakeTextCallback);
    else
        m_oText.RenderWithCallback(TNULL);
}

void ShakeTextCallback(void *a_pUnk, TFLOAT *a_pfX, TFLOAT *a_pfY)
{
    *a_pfX = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
    *a_pfY = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
}

TFLOAT AGUIFramedText::GetMarginTop()
{
    return m_iFixedHeight != 0 ? m_fMargin : T2GUIFont_GetLinesMargin(m_pFont) + m_fMargin;
}

TFLOAT AGUIFramedText::GetMarginBottom()
{
    return m_iFixedHeight != 0 ? m_fMargin : T2GUIFont_GetLinesMargin(m_pFont) + m_fMargin;
}

void AGUIFramedText::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.T2GUITextBox::GetDimensions(a_rfWidth, a_rfHeight);
    a_rfWidth *= m_fSelectedScale;
    TFLOAT fFrameWidth, fFrameHeight;
    m_pFrame->GetDimensions(fFrameWidth, fFrameHeight);
    TFLOAT fKnobWidth, fKnobHeight;
    m_apKnob[0]->GetDimensions(fKnobWidth, fKnobHeight);
    TFLOAT fMinWidth = fKnobWidth * 0.5f + fFrameWidth;
    a_rfWidth = TMath::Max(a_rfWidth, fMinWidth);
}

void AGUIFramedText::SetEntryWidth(TFLOAT a_fWidth)
{
    TFLOAT fWidth, fHeight;
    m_pFrame->GetDimensions(fWidth, fHeight);
    m_pFrame->SetDimensions(a_fWidth, fHeight);
    GetDimensions(fWidth, fHeight);
    SetDimensions(a_fWidth, fHeight);
}

void AGUIFramedText::UpdateEntry(TFLOAT a_fUnk)
{
    AGUIMenuEntry::UpdateEntry(a_fUnk);
    m_pFrame->UpdateEntry(a_fUnk);
}

TINT AGUIFramedText::HasText()
{
    return 1;
}
