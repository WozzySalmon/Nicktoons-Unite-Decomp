// Unit 0x7F204B5C-0x7F204C60: AGUIMaterialPicture.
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

// ---- AGUIMaterialPicture: an animated picture from a material ----

AGUIMaterialPicture::AGUIMaterialPicture(const TCHAR *a_szName)
{
    T2GUITextureSection *pEntry = T2GUITextureSectionManager_GetTextureSection(a_szName);
    SetSize((TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft), (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop));
    m_iAnchor = 0;
    m_iPivot = 4;
    SetPicture(pEntry);
    m_uiFlags &= ~1;
}

AGUIMaterialPicture::~AGUIMaterialPicture()
{
}
