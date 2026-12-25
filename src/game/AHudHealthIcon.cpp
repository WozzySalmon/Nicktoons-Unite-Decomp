// Unit 0x7F204C60-0x7F204E20: AHudHealthIcon.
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

// The camera HUD element at a player's 0x310 (class in game/ACamera.h, which
// this unit cannot include): its energy and second bars.
TINT GetHudWeaponIcon(TINT a_pHud) __asm__("GetWeaponIcon__20ACharacterHudElement");

// The camera HUD element at the player's 0x310 (class in game/ACamera.h, which
// this unit cannot include): flashes it.
void StartFades(TINT a_pHud) __asm__("StartFades__20ACharacterHudElement");

void SetFadesRunning(TINT a_pHud, TINT a_iFlag) __asm__("SetFadesRunning__20ACharacterHudElementi");

TINT GetHudHealthIcon(TINT a_pHud) __asm__("GetHealthIcon__20ACharacterHudElement");

// ---- AHudHealthIcon: a character's health icon ----

AHudHealthIcon::AHudHealthIcon(ANTCharEntity *a_pOwner, const TCHAR *a_szName, TINT a_iIndex)
    : AHudIcon((TINT)a_pOwner, a_szName)
{
    m_pOwner = a_pOwner;
    m_iIndex = a_iIndex;
}

AHudHealthIcon::~AHudHealthIcon()
{
}

// Sets the icon from the owner's health, and when the health drops below
// half shows the player's HUD warning once (again after it has risen).
void AHudHealthIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pOwner) {
        SetFraction(m_iIndex, (TFLOAT)m_pOwner->m_iHealth / (TFLOAT)m_pOwner->m_iMaxHealth);
        TBOOL bLow = (TFLOAT)m_pOwner->m_iHealth < (TFLOAT)m_pOwner->m_iMaxHealth * 0.5f;
        if (m_iWarnWhenLow == 1) {
            if (bLow == 1) {
                StartFades(((APlayerEntity *)m_pOwner)->m_iHudElement);
                SetFadesRunning(((APlayerEntity *)m_pOwner)->m_iHudElement, 1);
                m_iWarnWhenLow = 0;
            }
        } else if (bLow == 0) {
            m_iWarnWhenLow = 1;
        }
        AHudIcon::Tick(a_fDeltaTime);
    }
}
