// Unit 0x7F00D43C-0x7F00DD40: ASaveLoadScreen, the main menu's save/load
// screen (include/game/AMainMenuScreen.h), and the load object it opens.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "game/AMainMenuScreen.h"
#include "game/AMainMenuDialogState.h"
#include "game/AApplication.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/ASoundManager.h"
#include "game/ALivesManager.h"
#include "game/ATokenManager.h"
#include "toshi/T2Locale.h"
#include "game/AGameStateController.h"
#include "game/ALocaleString.h"

// The object the load entry opens (0xB4 bytes). When the base is done:
// with result 1, the load screen if a slot holds a game (else the screen
// says so, step 8); otherwise the screen goes back to its menu.
class AFrontEndLoad : public SaveLoadSKU {
public:
    AFrontEndLoad(ASaveLoadScreen *a_pScreen, ASaveFile *a_pMemory);
    virtual ~AFrontEndLoad() {}
    virtual void OnRemoval();

    ASaveLoadScreen *m_pScreen;   // 0xAC
    ASaveFile *m_pMemory;   // 0xB0
};

AFrontEndLoad::AFrontEndLoad(ASaveLoadScreen *a_pScreen, ASaveFile *a_pMemory)
    : SaveLoadSKU(a_pMemory, 1)
{
    m_pScreen = a_pScreen;
    m_pMemory = a_pMemory;
}

void AFrontEndLoad::OnRemoval()
{
    SaveLoadSKU::OnRemoval();

    if (m_iResult == 1) {
        TBOOL bFound = TFALSE;
        for (TINT i = 0; i <= 2; i++) {
            if (m_pMemory->m_pSaveData->GetSlot(i)->m_iState) {
                bFound = TTRUE;
                break;
            }
        }

        if (bFound) {
            ALoadGameScreen *pNext = new ALoadGameScreen(m_pScreen->m_pState, m_pMemory);
            m_pScreen->SwitchTo(pNext);
        } else {
            m_pScreen->DeleteMemory();
            m_pScreen->SetStep(8);
        }
    } else {
        m_pScreen->DeleteMemory();
        m_pScreen->SetStep(0);
    }
}

ASaveLoadScreen::ASaveLoadScreen(AFrontEndMainMenuState *a_pState, TBOOL a_bCheck)
    : AMainMenuScreen(a_pState, 2)
{
    m_pMemory = TNULL;
    m_iSaveAnswer = 0;
    m_iAnswer = 1;
    m_iStep = a_bCheck ? 2 : 0;
    m_pSelf = this;
}

void SetSaveMenuStep2(void *a_pData);
void SetSaveMenuStep4(void *a_pData);

void ASaveLoadScreen::Open()
{
    ASoundManager::ms_pSingleton->SetMuted(TFALSE);

    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_NEWGAME), SetSaveMenuStep2, &m_pSelf, 0, -1.0f, -1.0f)
        ->SetEnabled(TTRUE);
    m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_LOAD), SetSaveMenuStep4, &m_pSelf, 0, -1.0f, -1.0f);
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_PLAYMENU));
    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);

    m_iHintText = 3;
    AMainMenuScreen::Open();
}

ASaveLoadScreen::~ASaveLoadScreen()
{
}

void ASaveLoadScreen::Close()
{
}

TBOOL ASaveLoadScreen::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

void ASaveLoadScreen::UseSlotZero()
{
    TINT iSlot = 0;

    m_pMemory->m_pSaveData->GetSlot(iSlot)->m_oData.Init();
    m_pMemory->m_pSaveData->GetSlot(iSlot)->m_iState = 1;

    // Take the slots, but keep the options.
    AGameSettings oOptions = g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings;
    g_oTheApp.m_pSaveFile->CopyFrom(m_pMemory);
    g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings = oOptions;

    TUtil::MemCopy(g_oTheApp.m_pProgress, &m_pMemory->m_pSaveData->GetSlot(iSlot)->m_oData, sizeof(AGameProgress));
    ATokenManager::ms_pSingleton->LoadFromSave();
    ALivesManager::ms_pSingleton->LoadFromSave();
    g_oTheApp.m_iSaveSlot = iSlot;
}

void ASaveLoadScreen::SetStep(TINT a_iStep)
{
    switch (a_iStep) {
    case 9: {
        AMainMenuDialogState *pQuestion = new AMainMenuDialogState(ALocaleString::MEMCARD_LOAD_CONFIRMCREATE, &m_iAnswer, 2, 1);
        m_pState->m_iStopsSounds = 0;
        AGameStateController::ms_pSingleton->PushState(pQuestion);
        break;
    }
    case 10: {
        DeleteMemory();
        g_oTheApp.m_iSaveSlot = 0;
        g_oTheApp.m_pProgress->Init();
        ASaveFileData *pData = g_oTheApp.m_pSaveFile->m_pSaveData;
        pData->GetSlot(0)->m_oData.Init();
        pData->GetSlot(0)->m_iState = 1;
        m_pState->StartLevel(0xE);
        SwitchTo(TNULL);
        return;
    }
    }
    m_iStep = a_iStep;
}

void ASaveLoadScreen::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iStep = 1;

    switch (m_iStep) {
    case 8: {
        AMainMenuDialogState *pMessage = new AMainMenuDialogState(ALocaleString::MEMCARD_LOAD_NODATA, TNULL, 1, 0);
        m_pState->m_iStopsSounds = 0;
        AGameStateController::ms_pSingleton->PushState(pMessage);
        m_iStep = 0;
        break;
    }
    case 1:
        SwitchTo(new AMainMenuStartScreen(m_pState));
        break;
    case 9:
        if (m_iAnswer == 0)
            m_iStep = 6;
        else
            SetStep(10);
        break;
    case 6: {
        UseSlotZero();
        if (m_pMemory)
            delete m_pMemory;
        m_pMemory = TNULL;
        ASavePrompt *pSave = new ASavePrompt(&m_iSaveAnswer, g_oTheApp.m_pSaveFile);
        pSave->SaveGame();
        m_pState->m_iStopsSounds = 0;
        AGameStateController::ms_pSingleton->PushState(pSave);
        m_iStep = 7;
        break;
    }
    case 7:
        switch (m_iSaveAnswer) {
        case 0:
            m_iStep = 0;
            break;
        case 2:
            m_iStep = 2;
            break;
        default:
            m_pState->StartLevel(0xE);
            SwitchTo(TNULL);
            break;
        }
        break;
    case 2: {
        m_pMemory = new ASaveFile(0x2000, 0x20, 0x2040, 0);
        AFrontEndSaveCheck *pSaveLoad = new AFrontEndSaveCheck(this, m_pMemory);
        pSaveLoad->LoadForNewGame();
        m_pState->m_iStopsSounds = 0;
        AGameStateController::ms_pSingleton->PushState(pSaveLoad);
        m_iStep = 3;
        break;
    }
    case 4: {
        m_pMemory = new ASaveFile(0x2000, 0x20, 0x2040, 0);
        AFrontEndLoad *pLoad = new AFrontEndLoad(this, m_pMemory);
        pLoad->LoadGame();
        m_pState->m_iStopsSounds = 0;
        AGameStateController::ms_pSingleton->PushState(pLoad);
        m_iStep = 5;
        break;
    }
    case 3:
    case 5:
    case 10:
        // Waiting for the save/load object (10: SetStep has already left).
        break;
    }
}

void ASaveLoadScreen::DeleteMemory()
{
    if (m_pMemory)
        delete m_pMemory;
    m_pMemory = TNULL;
}

void ASaveLoadScreen::OnActivate()
{
    if (m_pMenu)
        m_pMenu->Show(TTRUE);
}

void ASaveLoadScreen::OnDeactivate()
{
    if (m_pMenu)
        m_pMenu->Show(TFALSE);
}

// The two entries' callbacks: a_pData is the screen's m_pSelf.
void SetSaveMenuStep2(void *a_pData)
{
    (*static_cast<ASaveLoadScreen **>(a_pData))->m_iStep = 2;
}

void SetSaveMenuStep4(void *a_pData)
{
    (*static_cast<ASaveLoadScreen **>(a_pData))->m_iStep = 4;
}
