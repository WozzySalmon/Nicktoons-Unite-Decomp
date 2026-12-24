// Unit 0x7F1CAEC0-0x7F1CBA30: the in-game menu's base screen.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TPString8.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F1CAEC0.h"
#include "game/TUnk7F1CBB30.h"
#include "game/TUnk7F1CEA3C.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F1D08E0.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/AMusicManager.h"
#include "game/TUnk7F1C84DC.h"
#include "game/AInGameMainMenuState.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F20BF94.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195698.h"
#include "toshi/TMath.h"
#include "game/AGoddardSaveState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AInputMapManager.h"
#include "game/ASSeqState.h"
#include "game/T2GUITextureSection.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk801956A0.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk7F02FA7C.h"
#include "game/AControllerRemovedState.h"


TUnk7F1CAEC0::TUnk7F1CAEC0(AInGameMainMenuState *a_pState, TINT a_iNumItems)
{
    m_pState = a_pState;
    m_iUnk08 = -1;
    m_pMenu = TNULL;
    m_pElement = TNULL;
    m_pDevice = TNULL;
    m_iUnk118 = 2;
    m_wszName = (const TWCHAR *)L"";

    if (a_iNumItems > 0) {
        TFLOAT fWidth, fHeight;
        T2GUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
        pRoot->GetDimensions(fWidth, fHeight);

        T2GUIElement *pElement = new T2GUIElement();
        m_pElement = pElement;
        pElement->m_iUnk30 = pElement->m_iUnk2C = 4;
        const TFLOAT fScale = 0.75f;
        m_pElement->SetDimensions(fWidth * fScale, fHeight);
        pRoot->AddChildTail(m_pElement);

        m_pMenu = new TUnk7F20EFA4(a_iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth * fScale, fHeight);
    }
}

TUnk7F1CAEC0::~TUnk7F1CAEC0()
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

void TUnk7F1CAEC0::Open()
{
    if (m_pMenu->m_pUnk38 != TNULL) {
        TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
        m_pMenu->m_pUnk38->SetColourB((TINT)(pColours->m_afUnk2C[0] * 255.0f) << 24 |
                                     (TINT)(pColours->m_afUnk2C[1] * 255.0f) << 16 |
                                     (TINT)(pColours->m_afUnk2C[2] * 255.0f) << 8 | 0xFF);
    }

    T2GUIElement *pBar = m_pMenu->m_pUnk2C;
    if (pBar != TNULL) {
        TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
        pBar->m_iUnk3C = (TINT)(pColours->m_afUnk38[0] * 255.0f) << 24 |
                         (TINT)(pColours->m_afUnk38[1] * 255.0f) << 16 |
                         (TINT)(pColours->m_afUnk38[2] * 255.0f) << 8 | 0xFF;
    }

    if (Unk12())
        UpdateScrollText();
}

void TUnk7F1CAEC0::SwitchTo(TUnk7F1CAEC0 *a_pNext)
{
    m_pState->SetMenu(a_pNext);
    Close();
    delete this;
}

void TUnk7F1CAEC0::SetDevice(TInputDevice *a_pDevice)
{
    if (m_pDevice != a_pDevice) {
        TINT iPlayer = 5;
        m_pDevice = a_pDevice;
        TBOOL bPlayers = TUnk80195D14::IsSingletonCreated();
        if (bPlayers == TTRUE && a_pDevice != TNULL) {
            TClass *pClass = &TInputDeviceController::ms_oClass;
            if (a_pDevice->GetClass()->IsA(pClass) == TTRUE) {
                iPlayer = TUnk80195D14::ms_pSingleton->GetPlayerIndex(m_pDevice);
                TClass *pGCClass = &TInputGCDeviceController::ms_oClass;
                if (a_pDevice->GetClass()->IsA(pGCClass) == TTRUE) {
                    TInputDeviceController *pController = (TInputDeviceController *)a_pDevice;
                    Unk7F0124B0(m_wszUnk18, 0x40, 0x3E6, PPropertyValue(pController->GetPortIndex() + 1));
                    Unk7F0124B0(m_wszUnk98, 0x40, 0x3E7, PPropertyValue(m_wszUnk18, 0));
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

TBOOL TUnk7F1CAEC0::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu == TNULL ? TFALSE : m_pMenu->ProcessInput(a_pEvent);
}

void TUnk7F1CAEC0::SetMenuMusic(TINT a_iOn)
{
    if (a_iOn == 1) {
        AMusicManager *pMusic = AMusicManager::ms_pSingleton;
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        pMusic->m_iUnk44 = 0;
        pSound->PauseCategory(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"), 1);
    } else {
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        pSound->PauseCategory(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"), 0);
        AMusicManager::ms_pSingleton->m_iUnk44 = 1;
    }
}

void TUnk7F1CAEC0::SetMenuPaused(TINT a_iOn)
{
    if (a_iOn == 1) {
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"), 1);
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO"), 1);
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI"), 1);
    } else {
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"), 0);
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO"), 0);
        ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI"), 0);
    }
}

void TUnk7F1CAEC0::UpdateScrollText()
{
    if (m_pMenu != TNULL) {
        TUnk801956AC::ms_pSingleton->Unk7F02D464(m_pState->m_pInputMap);
        TUnk7F2103A4 oData;
        TUnk7F2103A4 *pData = &oData;
        GetMenuText(m_iUnk118, pData);
        TUnk7F2103A4 oCopy = *pData;
        m_pMenu->SetScrollText(&oCopy);
        TUnk801956AC::ms_pSingleton->Unk7F02D4A8();
    }
}

void TUnk7F1CAEC0::RebuildMenu(TINT a_iNumItems)
{
    if (m_pMenu)
        delete m_pMenu;
    m_pMenu = TNULL;
    TFLOAT fWidth, fHeight;
    T2GUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    pRoot->GetDimensions(fWidth, fHeight);
    if (m_pElement)
        delete m_pElement;
    T2GUIElement *pElement = new T2GUIElement();
    m_pElement = pElement;
    pElement->m_iUnk30 = pElement->m_iUnk2C = 4;
    m_pElement->SetDimensions(fWidth * 0.75f, fHeight);
    pRoot->AddChildTail(m_pElement);
    const TFLOAT fScale = 1.0f;
    m_pMenu = new TUnk7F20EFA4(a_iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
    m_pMenu->SetMargins(0.9f, fScale);
}

void TUnk7F1CAEC0::OnInputEvent(const TInputInterface::InputEvent *a_pEvent)
{
}

TBOOL TUnk7F1CAEC0::OnDeviceRemoved(void *a_pUnk)
{
    return TFALSE;
}

TBOOL TUnk7F1CAEC0::OnDeviceInserted(void *a_pUnk)
{
    return TFALSE;
}

TBOOL TUnk7F1CAEC0::Unk12()
{
    return TTRUE;
}
