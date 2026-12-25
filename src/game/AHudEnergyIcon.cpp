// Unit 0x7F20B0CC-0x7F20B2E8: AHudEnergyIcon.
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

// ---- AHudEnergyIcon: another character's icon ----

AHudEnergyIcon::AHudEnergyIcon(ANTCharEntity *a_pOwner, const TCHAR *a_szName, TINT a_iIndex)
    : AHudIcon((TINT)a_pOwner, a_szName)
{
    m_pOwner = (APlayerEntity *)a_pOwner;
    m_iIndex = a_iIndex;
}

AHudEnergyIcon::~AHudEnergyIcon()
{
}

void AHudEnergyIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pOwner) {
        SetFraction(m_iIndex, (TFLOAT)m_pOwner->m_iEnergy / (TFLOAT)m_pOwner->m_iMaxEnergy);
        TFLOAT fEnergy = (TFLOAT)m_pOwner->m_iEnergy;
        TFLOAT fMax = (TFLOAT)m_pOwner->m_iMaxEnergy;
        TBOOL bBelowHalf = fEnergy < fMax * 0.5f;
        TBOOL bBelowQuarter = fEnergy < fMax * 0.25f;
        if (m_iAboveHalf == 1) {
            if (bBelowHalf == TTRUE) {
                StartFades(m_pOwner->m_iHudElement);
                SetFadesRunning(m_pOwner->m_iHudElement, 1);
                m_iAboveHalf = 0;
            }
        } else if (bBelowHalf == TFALSE) {
            m_iAboveHalf = 1;
        }
        if (m_iAboveQuarter == 1) {
            if (bBelowQuarter == TTRUE) {
                StartFades(m_pOwner->m_iHudElement);
                SetFadesRunning(m_pOwner->m_iHudElement, 1);
                m_iAboveQuarter = 0;
            }
        } else if (bBelowQuarter == TFALSE) {
            m_iAboveQuarter = 1;
        }
        AHudIcon::Tick(a_fDeltaTime);
    }
}
