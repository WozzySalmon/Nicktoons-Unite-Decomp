// Unit 0x7F20E260-0x7F20E4B0: AGUIFadingPicture.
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
#include "game/AFonts.h"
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

// ---- AGUIFadingPicture: an animated picture ----

AGUIFadingPicture::AGUIFadingPicture()
{
}

AGUIFadingPicture::~AGUIFadingPicture()
{
}

void AGUIFadingPicture::Tick(TFLOAT a_fDeltaTime)
{
    AGUIFader::Tick(a_fDeltaTime);
    m_oPicture.T2GUIElement::Tick(a_fDeltaTime);
}

void AGUIFadingPicture::SetSize(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Create(a_fWidth, a_fHeight);
}

void AGUIFadingPicture::SetPicture(T2GUITextureSection *a_pMaterial)
{
    m_oPicture.SetMaterial(a_pMaterial);
}

void AGUIFadingPicture::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oPicture.GetOwnDimensions(a_rfWidth, a_rfHeight);
}

void AGUIFadingPicture::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.SetOwnDimensions(a_fWidth, a_fHeight);
    SetOwnDimensions(a_fWidth, a_fHeight);
}

void AGUIFadingPicture::Render()
{
    m_oPicture.Render();
    T2GUIElement::Render();
}

void AGUIFadingPicture::SetBaseColour(TUINT32 a_uiColour)
{
    m_oPicture.m_iColour = a_uiColour;
    AGUIFader::SetBaseColour(a_uiColour);
}

TUINT32 AGUIFadingPicture::GetBaseColour()
{
    return m_oPicture.m_iColour;
}

void AGUIFadingPicture::SetAnimatedAlpha(TFLOAT a_fAlpha)
{
    m_oPicture.SetAlpha(a_fAlpha);
}

TFLOAT AGUIFadingPicture::GetAnimatedAlpha()
{
    return m_oPicture.GetAlpha();
}
