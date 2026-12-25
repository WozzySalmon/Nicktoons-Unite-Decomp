// Unit 0x7F21171C-0x7F211D54: AGUIMenuButton.
#include <new>
#include "toshi/TRenderName.h"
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

void ShakeCallback(void *a_pUnk, TFLOAT *a_pfX, TFLOAT *a_pfY);
TFLOAT T2GUIFont_GetLinesMargin(void *a_pFont) __asm__("GetLinesMargin__9T2GUIFont");

AGUIMenuButton::AGUIMenuButton()
    : m_iHighlighted(0), m_iChosen(0), m_iNoFrame(0)
{
}

AGUIMenuButton::~AGUIMenuButton()
{
    TFree(m_oStyle.m_wszText);
}

// The style's assignment returns a copy (the original's stack copy of all
// 0x28 bytes, never used).
AGUIMenuButtonStyle AGUIMenuButtonStyle::operator=(const AGUIMenuButtonRecord &a_rRecord)
{
    m_pFont = a_rRecord.m_pFont;
    TFree(m_wszText);
    m_wszText = TStringManager::String16Duplicate(a_rRecord.m_wszText, -1);
    m_fMargin = a_rRecord.m_fMargin;
    m_fScale = a_rRecord.m_fScale;
    m_fSelectedScale = a_rRecord.m_fSelectedScale;
    m_uiSelectedColour = a_rRecord.m_uiSelectedColour;
    m_uiColour = a_rRecord.m_uiColour;
    m_uiDisabledColour = a_rRecord.m_uiDisabledColour;
    m_uiChosenColour = a_rRecord.m_uiChosenColour;
    m_fWidth = a_rRecord.m_fWidth;
    return *this;
}

void AGUIMenuButton::Create(const AGUIMenuButtonRecord *a_pRecord)
{
    m_oStyle = *a_pRecord;
    T2GUITextBox *pText = &m_oText;
    m_oStyle.m_fWidth = a_pRecord->m_fWidth;
    pText->SetFont(m_oStyle.m_pFont, m_oStyle.m_fWidth);
    pText->SetText(a_pRecord->m_wszText);
    pText->SetColour(a_pRecord->m_uiSelectedColour);
    pText->SetScale(a_pRecord->m_fScale);
}

void AGUIMenuButton::SetText(const TWCHAR *a_wszText)
{
    T2GUITextBox *pText = &m_oText;
    pText->m_iHeightDirty = 1;
    pText->m_wszText = (void *)a_wszText;
    TFree(m_oStyle.m_wszText);
    m_oStyle.m_wszText = TStringManager::String16Duplicate(a_wszText, -1);
}

void AGUIMenuButton::Highlight()
{
    if (m_bEnabled != 0) {
        T2GUITextBox *pText = &m_oText;
        pText->SetScale(m_oStyle.m_fSelectedScale);
        if (m_iChosen == 1) {
            m_oText.SetColour(m_oStyle.m_uiChosenColour);
        } else {
            m_oText.SetColour(m_oStyle.m_uiSelectedColour);
        }
        m_oText.SetLayoutWidth(m_oStyle.m_fWidth * m_oStyle.m_fSelectedScale);
        m_iHighlighted = 1;
    }
}

void AGUIMenuButton::Unhighlight()
{
    T2GUITextBox *pText = &m_oText;
    pText->SetScale(m_oStyle.m_fScale);
    pText->SetLayoutWidth(m_oStyle.m_fWidth);
    pText->m_iColour = m_bEnabled == 1 ? m_oStyle.m_uiColour : m_oStyle.m_uiDisabledColour;
    m_iHighlighted = 0;
    m_iChosen = 0;
}

void AGUIMenuButton::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
    if (a_bEnabled == 1) {
        m_oText.m_iColour = m_oStyle.m_uiColour;
        return;
    }
    m_oText.m_iColour = m_oStyle.m_uiDisabledColour;
}

void AGUIMenuButton::SetChosen(TINT a_iUnk)
{
    m_iChosen = a_iUnk;
    m_oText.m_iColour = m_oStyle.m_uiChosenColour;
}

void AGUIMenuButton::Render()
{
    T2GUIElement::Render();
    if (m_iHighlighted != 0 && m_iNoFrame == 0) {
        m_oText.RenderWithCallback((void *)ShakeCallback);
        return;
    }
    m_oText.RenderWithCallback(TNULL);
}

TFLOAT AGUIMenuButton::GetMarginTop()
{
    return T2GUIFont_GetLinesMargin(m_oStyle.m_pFont) + m_oStyle.m_fMargin;
}

TFLOAT AGUIMenuButton::GetMarginBottom()
{
    return T2GUIFont_GetLinesMargin(m_oStyle.m_pFont) + m_oStyle.m_fMargin;
}

void AGUIMenuButton::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.GetDimensions(a_rfWidth, a_rfHeight);
    a_rfWidth *= m_oStyle.m_fSelectedScale;
}

void AGUIMenuButton::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oText.SetLayoutWidth(a_fWidth * m_oStyle.m_fSelectedScale);
    T2GUIElement::SetDimensions(a_fWidth, a_fHeight);
}

void AGUIMenuButton::UpdateEntry(TFLOAT a_fUnk)
{
    AGUIMenuEntry::UpdateEntry(a_fUnk);
}

// The selected text's shake: a random offset from -1 to 1 on each axis (the
// text's per-character callback).
void ShakeCallback(void *a_pUnk, TFLOAT *a_pfX, TFLOAT *a_pfY)
{
    *a_pfX = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
    *a_pfY = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
}

TINT AGUIMenuButton::HasText()
{
    return 1;
}
