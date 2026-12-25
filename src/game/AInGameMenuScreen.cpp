// Unit 0x7F1CAEC0-0x7F1CBA30: the in-game menu's base screen.

#include <new>
#include "toshi/TRenderName.h"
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


AInGameMenuScreen::AInGameMenuScreen(AInGameMainMenuState *a_pState, TINT a_iNumItems)
{
    m_pState = a_pState;
    m_iUnk08 = -1;
    m_pMenu = TNULL;
    m_pElement = TNULL;
    m_pDevice = TNULL;
    m_iHintText = 2;
    m_wszName = (const TWCHAR *)L"";

    if (a_iNumItems > 0) {
        TFLOAT fWidth, fHeight;
        T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
        pRoot->GetDimensions(fWidth, fHeight);

        T2GUIElement *pElement = new T2GUIElement();
        m_pElement = pElement;
        pElement->m_iPivot = pElement->m_iAnchor = 4;
        const TFLOAT fScale = 0.75f;
        m_pElement->SetDimensions(fWidth * fScale, fHeight);
        pRoot->AddChildTail(m_pElement);

        m_pMenu = new AGUIMenu(a_iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth * fScale, fHeight);
    }
}

AInGameMenuScreen::~AInGameMenuScreen()
{
    if (m_pMenu) {
        delete m_pMenu;
        m_pMenu = TNULL;
    }
    T2GUIElement *pElement = m_pElement;
    if (pElement) {
        pElement->RemoveFromParent();
        delete m_pElement;
        m_pElement = TNULL;
    }
}

void AInGameMenuScreen::Open()
{
    if (m_pMenu->m_pTitle != TNULL) {
        AHudMenuData *pColours = AHudData::ms_pSingleton->m_pMenu;
        m_pMenu->m_pTitle->SetColourB((TINT)(pColours->m_afTitleColour[0] * 255.0f) << 24 |
                                     (TINT)(pColours->m_afTitleColour[1] * 255.0f) << 16 |
                                     (TINT)(pColours->m_afTitleColour[2] * 255.0f) << 8 | 0xFF);
    }

    T2GUIElement *pBar = m_pMenu->m_pTitleText;
    if (pBar != TNULL) {
        AHudMenuData *pColours = AHudData::ms_pSingleton->m_pMenu;
        pBar->m_iColour = (TINT)(pColours->m_afBarColour[0] * 255.0f) << 24 |
                         (TINT)(pColours->m_afBarColour[1] * 255.0f) << 16 |
                         (TINT)(pColours->m_afBarColour[2] * 255.0f) << 8 | 0xFF;
    }

    if (HasScrollText())
        UpdateScrollText();
}

void AInGameMenuScreen::SwitchTo(AInGameMenuScreen *a_pNext)
{
    m_pState->SetMenu(a_pNext);
    Close();
    delete this;
}

void AInGameMenuScreen::SetDevice(TInputDevice *a_pDevice)
{
    if (m_pDevice != a_pDevice) {
        TINT iPlayer = 5;
        m_pDevice = a_pDevice;
        TBOOL bPlayers = APlayerManager::IsSingletonCreated();
        if (bPlayers == TTRUE && a_pDevice != TNULL) {
            TClass *pClass = &TInputDeviceController::ms_oClass;
            if (a_pDevice->GetClass()->IsA(pClass) == TTRUE) {
                iPlayer = APlayerManager::ms_pSingleton->GetPlayerIndex(m_pDevice);
                TClass *pGCClass = &TInputGCDeviceController::ms_oClass;
                if (a_pDevice->GetClass()->IsA(pGCClass) == TTRUE) {
                    TInputDeviceController *pController = (TInputDeviceController *)a_pDevice;
                    FormatTagsValue(m_wszPortText, 0x40, 0x3E6, PPropertyValue(pController->GetPortIndex() + 1));
                    FormatTagsValue(m_wszTitleText, 0x40, 0x3E7, PPropertyValue(m_wszPortText, 0));
                }
            }
        }
        switch (iPlayer) {
        case 0:
            m_wszName = T2Locale::ms_pSingleton->GetString(0x62);
            break;
        case 1:
            m_wszName = T2Locale::ms_pSingleton->GetString(0x63);
            break;
        case 2:
            m_wszName = T2Locale::ms_pSingleton->GetString(0x64);
            break;
        case 3:
            m_wszName = T2Locale::ms_pSingleton->GetString(0x65);
            break;
        default:
            m_wszName = (const TWCHAR *)L"";
            break;
        }
    }
}

TBOOL AInGameMenuScreen::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu == TNULL ? TFALSE : m_pMenu->ProcessInput(a_pEvent);
}

void AInGameMenuScreen::SetMenuMusic(TINT a_iOn)
{
    if (a_iOn == 1) {
        AMusicManager *pMusic = AMusicManager::ms_pSingleton;
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        pMusic->m_iPlaysNext = 0;
        pSound->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "Music"), 1);
    } else {
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        pSound->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "Music"), 0);
        AMusicManager::ms_pSingleton->m_iPlaysNext = 1;
    }
}

void AInGameMenuScreen::SetMenuPaused(TINT a_iOn)
{
    if (a_iOn == 1) {
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame"), 1);
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "VO"), 1);
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "GUI"), 1);
    } else {
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame"), 0);
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "VO"), 0);
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "GUI"), 0);
    }
}

void AInGameMenuScreen::UpdateScrollText()
{
    if (m_pMenu != TNULL) {
        AInputMapManagerView::ms_pSingleton->PushInputMap(m_pState->m_pInputMap);
        AButtonHintTexts oData;
        AButtonHintTexts *pData = &oData;
        GetMenuText(m_iHintText, pData);
        AButtonHintTexts oCopy = *pData;
        m_pMenu->SetScrollText(&oCopy);
        AInputMapManagerView::ms_pSingleton->PopInputMap();
    }
}

void AInGameMenuScreen::RebuildMenu(TINT a_iNumItems)
{
    if (m_pMenu)
        delete m_pMenu;
    m_pMenu = TNULL;
    TFLOAT fWidth, fHeight;
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
    pRoot->GetDimensions(fWidth, fHeight);
    if (m_pElement)
        delete m_pElement;
    T2GUIElement *pElement = new T2GUIElement();
    m_pElement = pElement;
    pElement->m_iPivot = pElement->m_iAnchor = 4;
    m_pElement->SetDimensions(fWidth * 0.75f, fHeight);
    pRoot->AddChildTail(m_pElement);
    const TFLOAT fScale = 1.0f;
    m_pMenu = new AGUIMenu(a_iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
    m_pMenu->SetMargins(0.9f, fScale);
}

void AInGameMenuScreen::OnInputEvent(const TInputInterface::InputEvent *a_pEvent)
{
}

TBOOL AInGameMenuScreen::OnDeviceRemoved(void *a_pUnk)
{
    return TFALSE;
}

TBOOL AInGameMenuScreen::OnDeviceInserted(void *a_pUnk)
{
    return TFALSE;
}

TBOOL AInGameMenuScreen::HasScrollText()
{
    return TTRUE;
}
