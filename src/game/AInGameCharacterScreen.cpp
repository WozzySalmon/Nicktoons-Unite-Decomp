// Unit 0x7F1CE810-0x7F1CEA3C: the start-up screen AInGameCharacterScreen.
#include <new>
#include "toshi/PPropertyReader.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TPString8.h"
#include "game/AGUIMenu.h"
#include "game/AInGameMenuScreen.h"
#include "game/AInGameOptionsScreen.h"
#include "game/AInGameMessageScreen.h"
#include "game/APlasmaBackground.h"
#include "game/AWeaponUpgradeList.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/AMusicManager.h"
#include "game/AInGameTwoEntryScreen.h"
#include "game/AInGameMainMenuState.h"
#include "game/ANickToonsWorldState.h"
#include "game/ALivesManager.h"
#include "game/AGUIFadingText.h"
#include "game/AHudPlayerIconRow.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/APlayerManager.h"
#include "game/AGUISystemView.h"
#include "game/AHudData.h"
#include "game/AWorldStateView.h"
#include "game/ACheatManager.h"
#include "toshi/TMath.h"
#include "game/AGoddardSaveState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AInputMapManager.h"
#include "game/ASSeqState.h"
#include "game/T2GUITextureSection.h"
#include "game/AMenuFont.h"
#include "game/AInputDeviceManager.h"
#include "game/AVibratorManager.h"
#include "game/AVibratorManager.h"
#include "game/AControllerRemovedState.h"

AInGameCharacterScreen::AInGameCharacterScreen(AInGameMainMenuState *a_pState)
    : AInGameMessageScreen(a_pState)
{
    m_pUnk138 = TNULL;
    m_pUnk138 = new T2GUIRectangle();
    m_pUnk138->SetAttachment(0, 6);
    m_pUnk138->m_uiFlags &= ~1;
    m_pUnk12C->AddChildTail(m_pUnk138);
}

AInGameCharacterScreen::~AInGameCharacterScreen()
{
    OnDeactivate();
    if (m_pUnk138) {
        m_pUnk138->RemoveFromParent();
        delete m_pUnk138;
        m_pUnk138 = TNULL;
    }
}

void AInGameCharacterScreen::ShowCharacterMessage(const TWCHAR *a_wszText, TINT a_iCharacter)
{
    ShowMessage(a_wszText);
    if (a_iCharacter) {
        T2GUITextureSection *pSection = ASSeqState::GetPortrait(a_iCharacter);
        m_pUnk138->Create(pSection->GetWidth(), pSection->GetHeight());
        // The material is read first; each corner's UV pair is copied
        // through TVector2's array constructor (a load and a store per float).
        T2GUIMaterial *pMaterial = pSection->GetMaterial();
        TVector2 v0(&pSection->m_fUnk1C);
        TVector2 v1(&pSection->m_fUnk24);
        TVector2 v2(&pSection->m_fUnk2C);
        TVector2 v3(&pSection->m_fUnk34);
        m_pUnk138->SetTextureAndUVs(pMaterial, &v0.x, &v1.x, &v2.x, &v3.x);
        m_pUnk138->m_uiFlags |= 1;
    }
}
