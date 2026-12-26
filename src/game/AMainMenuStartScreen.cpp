// Unit 0x7F00B874-0x7F00BD3C: AMainMenuStartScreen, the main menu's first screen
// (include/game/AMainMenuScreen.h), and the save/load menu object it opens.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AMainMenuScreen.h"
#include "game/AApplication.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/ASoundManager.h"
#include "game/AInGameMainMenuState.h"
#include "toshi/T2Locale.h"
#include "game/AGameStateController.h"
#include "game/ALocaleString.h"

// The save/load menu object the third step opens (0xB0 bytes, vtable
// 0x80044700). Its code is inline: only its destructor and OnRemoval are out
// of line, after the screen's code.
class AFrontEndCardCheck : public SaveLoadSKU {
public:
    AFrontEndCardCheck(AMainMenuStartScreen *a_pScreen)
        : SaveLoadSKU(g_oTheApp.m_pSaveFile, 1)
    {
        m_pScreen = a_pScreen;
    }
    virtual ~AFrontEndCardCheck() {}

    // When the base is done: the screen goes to step 6, and unless the
    // result is an error other than -1, -2, -3 or -7, the in-game menu
    // state starts.
    virtual void OnRemoval()
    {
        SaveLoadSKU::OnRemoval();

        TINT iResult = m_iResult;

        if (iResult < 0) {
            switch (iResult) {
            case -1:
            case -2:
            case -3:
            case -7:
                break;
            default:
                m_pScreen->SetStep(6);
                return;
            }
        }

        m_pScreen->SetStep(6);
        AInGameMainMenuState *pState = new AInGameMainMenuState(0);
        AGameStateController::ms_pSingleton->PushState(pState);
    }

    AMainMenuStartScreen *m_pScreen; // 0xAC
};

AMainMenuStartScreen::AMainMenuStartScreen(AFrontEndMainMenuState *a_pState)
    : AMainMenuScreen(a_pState, 3)
{
    m_iStep = 6;
    m_pSelf = this;
}

void SetMainMenuStep1(void *a_pData);
void SetMainMenuStep3(void *a_pData);
void SetMainMenuStep5(void *a_pData);

void AMainMenuStartScreen::Open()
{
    ASoundManager::ms_pSingleton->SetMuted(TFALSE);

    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_PLAYGAME), SetMainMenuStep1, &m_pSelf, 0, -1.0f, -1.0f)
        ->SetEnabled(TTRUE);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_OPTIONS), SetMainMenuStep3, &m_pSelf, 0, -1.0f, -1.0f);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_EXTRA), SetMainMenuStep5, &m_pSelf, 0, -1.0f, -1.0f);
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_MAINMENU));
    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);

    m_iHintText = 3;
    AMainMenuScreen::Open();
    SetMenuMusic(1);
}

AMainMenuStartScreen::~AMainMenuStartScreen()
{
}

void AMainMenuStartScreen::Close()
{
}

TBOOL AMainMenuStartScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

void AMainMenuStartScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iStep = 0;

    switch (m_iStep) {
    case 1:
        SwitchTo(new ASaveLoadScreen(m_pState, 0));
        break;
    case 3: {
        AFrontEndCardCheck *pSaveLoad = new AFrontEndCardCheck(this);
        pSaveLoad->CheckCard();
        m_pState->m_iStopsSounds = 0;
        AGameStateController::ms_pSingleton->PushState(pSaveLoad);
        m_iStep = 4;
        break;
    }
    case 4:
        break;
    case 5:
        SwitchTo(new AExtrasScreen(m_pState));
        break;
    }
}

void AMainMenuStartScreen::OnActivate()
{
    if (m_pMenu)
        m_pMenu->Show(TTRUE);
}

void AMainMenuStartScreen::OnDeactivate()
{
    if (m_pMenu)
        m_pMenu->Show(TFALSE);
}

// The three entries' callbacks: a_pData is the screen's m_pSelf.
void SetMainMenuStep1(void *a_pData)
{
    (*static_cast<AMainMenuStartScreen **>(a_pData))->m_iStep = 1;
}

void SetMainMenuStep3(void *a_pData)
{
    (*static_cast<AMainMenuStartScreen **>(a_pData))->m_iStep = 3;
}

void SetMainMenuStep5(void *a_pData)
{
    (*static_cast<AMainMenuStartScreen **>(a_pData))->m_iStep = 5;
}
