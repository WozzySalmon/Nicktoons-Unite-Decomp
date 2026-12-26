// Unit 0x7F00AFB8-0x7F00B204: ALoadGameScreen, the main menu's load screen
// (include/game/AMainMenuScreen.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TUtil.h"
#include "game/AMainMenuScreen.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/AApplication.h"
#include "game/ALivesManager.h"
#include "game/ATokenManager.h"
#include "toshi/T2Locale.h"
#include "game/ALocaleString.h"

ALoadGameScreen::ALoadGameScreen(AFrontEndMainMenuState *a_pState, ASaveFile *a_pMemory)
    : ASaveSlotScreen(a_pState, a_pMemory, TTRUE)
{
    m_iStep = 1;
}

ALoadGameScreen::~ALoadGameScreen()
{
}

void ALoadGameScreen::Update(TFLOAT a_fDeltaTime)
{
    ASaveSlotScreen::Update(a_fDeltaTime);

    if (m_pMemory && m_iStep == 0) {
        // Take the slots, but keep the options.
        AGameSettings oOptions = g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings;
        g_oTheApp.m_pSaveFile->CopyFrom(m_pMemory);
        g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings = oOptions;

        ASaveSlot *pSlot = m_pMemory->m_pSaveData->GetSlot(m_iSlot);
        if (pSlot->m_iState == 0)
            pSlot->m_oData.Init();

        TUtil::MemCopy(g_oTheApp.m_pProgress, &m_pMemory->m_pSaveData->GetSlot(m_iSlot)->m_oData, sizeof(AGameProgress));
        ATokenManager::ms_pSingleton->LoadFromSave();
        ALivesManager::ms_pSingleton->LoadFromSave();
        g_oTheApp.m_iSaveSlot = m_iSlot;

        if (m_pMemory->m_pSaveData->GetSlot(m_iSlot)->m_iState == 0) {
            if (m_pMemory)
                delete m_pMemory;
            m_pState->StartLevel(0xE);
            SwitchTo(TNULL);
        } else {
            SwitchTo(new ALevelSelectScreen(m_pState, m_pMemory));
        }
    }
}

void ALoadGameScreen::Open()
{
    m_pMenu->SetHint(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_LOAD));
    ASaveSlotScreen::Open();
}

void ALoadGameScreen::OnSlotChosen()
{
    m_iStep = 0;
}
