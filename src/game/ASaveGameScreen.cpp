// Unit 0x7F00F7F0-0x7F00FBB4: ASaveGameScreen, the main menu's save screen
// (include/game/AMainMenuScreen.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "game/AMainMenuScreen.h"
#include "game/AMainMenuDialogState.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSaveState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/AApplication.h"
#include "game/ALivesManager.h"
#include "game/ATokenManager.h"
#include "toshi/T2Locale.h"
#include "game/AGameStateController.h"
#include "game/ALocaleString.h"

ASaveGameScreen::ASaveGameScreen(AFrontEndMainMenuState *a_pState, ASaveFile *a_pMemory)
    : ASaveSlotScreen(a_pState, a_pMemory, TFALSE)
{
    m_iSaveAnswer = 0;
    m_iSlotState = 0;
    m_iStep = 0;
}

ASaveGameScreen::~ASaveGameScreen()
{
}

void ASaveGameScreen::Update(TFLOAT a_fDeltaTime)
{
    ASaveSlotScreen::Update(a_fDeltaTime);

    if (!m_pMemory)
        return;

    switch (m_iStep) {
    case 1: {
        AMainMenuDialogState *pQuestion = new AMainMenuDialogState(ALocaleString::MEMCARD_SAVE_CONFIRM, &m_iAnswer, 2, 0);
        m_pState->m_iStopsSounds = 0;
        AGameStateController::ms_pSingleton->PushState(pQuestion);
        m_iStep = 3;
        break;
    }
    case 2: {
        AMainMenuDialogState *pQuestion = new AMainMenuDialogState(ALocaleString::MEMCARD_OVERWRITE_CONFIRM, &m_iAnswer, 2, 0);
        m_pState->m_iStopsSounds = 0;
        AGameStateController::ms_pSingleton->PushState(pQuestion);
        m_iStep = 3;
        break;
    }
    case 3:
        if (m_iAnswer == 1) {
            // No: back to choosing a slot.
            m_iStep = 0;
        } else {
            m_pMemory->m_pSaveData->GetSlot(m_iSlot)->m_oData.Init();
            m_iSlotState = m_pMemory->m_pSaveData->GetSlot(m_iSlot)->m_iState;
            m_pMemory->m_pSaveData->GetSlot(m_iSlot)->m_iState = 1;

            // Take the slots, but keep the options.
            AGameSettings oOptions = g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings;
            g_oTheApp.m_pSaveFile->CopyFrom(m_pMemory);
            g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings = oOptions;

            TUtil::MemCopy(g_oTheApp.m_pProgress, &m_pMemory->m_pSaveData->GetSlot(m_iSlot)->m_oData, sizeof(AGameProgress));
            ATokenManager::ms_pSingleton->LoadFromSave();
            ALivesManager::ms_pSingleton->LoadFromSave();
            g_oTheApp.m_iSaveSlot = m_iSlot;

            ASavePrompt *pSave = new ASavePrompt(&m_iSaveAnswer, g_oTheApp.m_pSaveFile);
            pSave->SaveGame();
            m_pState->m_iStopsSounds = 0;
            AGameStateController::ms_pSingleton->PushState(pSave);
            m_iStep = 4;
        }
        break;
    case 4:
        switch (m_iSaveAnswer) {
        case 0:
            m_iStep = 0;
            m_pMemory->m_pSaveData->GetSlot(m_iSlot)->m_iState = m_iSlotState;
            break;
        case 2:
            delete m_pMemory;
            SwitchTo(new ASaveLoadScreen(m_pState, 1));
            break;
        default:
            if (m_pMemory)
                delete m_pMemory;
            m_pState->StartLevel(0xE);
            SwitchTo(TNULL);
            break;
        }
        break;
    }
}

void ASaveGameScreen::Open()
{
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(ALocaleString::FE_MENU_NEWGAME));
    ASaveSlotScreen::Open();
}

void ASaveGameScreen::OnSlotChosen()
{
    if (m_pMemory->m_pSaveData->GetSlot(m_iSlot)->m_iState)
        m_iStep = 2;
    else
        m_iStep = 1;
}
