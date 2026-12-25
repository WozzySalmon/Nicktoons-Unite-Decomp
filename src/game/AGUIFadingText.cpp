// Unit 0x7F20E4B0-0x7F20E668: AGUIFadingText.
#include <new>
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
#include "game/AGUIMenu.h"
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

// ---- AGUIFadingText: an animated text ----

AGUIFadingText::AGUIFadingText()
{
}

AGUIFadingText::~AGUIFadingText()
{
}

void AGUIFadingText::SetUpText(TINT a_iFont, const TWCHAR *a_wszText, TFLOAT a_fScale)
{
    m_iFont = a_iFont;
    T2GUITextBox *pText = &m_oText;
    T2GUITextBox_SetFont(pText, (void *)m_iFont, a_fScale);
    pText->m_wszText = (void *)a_wszText;
    pText->m_iHeightDirty = 1;
}

void AGUIFadingText::Render()
{
    m_oText.RenderWithCallback(TNULL);
    T2GUIElement::Render();
}

void AGUIFadingText::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.T2GUITextBox::GetDimensions(a_rfWidth, a_rfHeight);
}

void AGUIFadingText::SetBaseColour(TUINT32 a_uiColour)
{
    m_oText.m_iColour = a_uiColour;
    AGUIFader::SetBaseColour(a_uiColour);
}

TUINT32 AGUIFadingText::GetBaseColour()
{
    return m_oText.m_iColour;
}

void AGUIFadingText::SetAnimatedAlpha(TFLOAT a_fAlpha)
{
    m_oText.SetAlpha(a_fAlpha);
}

TFLOAT AGUIFadingText::GetAnimatedAlpha()
{
    return m_oText.GetAlpha();
}
