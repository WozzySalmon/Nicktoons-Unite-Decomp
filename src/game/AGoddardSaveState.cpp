// Unit 0x7F1D7268-0x7F1D78B4: AGoddardSaveState
// (include/game/AGoddardSaveState.h). Its slot list is ASlotSave.cpp.

#include <new>
#include "game/AGoddardSaveState.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AGoddardSlotSelect.h"
#include "toshi/TUtil.h"
#include "toshi/TStringManager.h"
#include "game/AGameStateController.h"
#include "game/ALocaleString.h"

TDEFINE_CLASS(AGoddardSaveState, ANTGameState, 0, 4);

AGoddardSaveState::AGoddardSaveState()
{
    m_iStep = 0;
    m_pSaveFile = TNULL;
    m_iPromptAnswer = 0;
    m_iPanel = 0;
    m_iQuestionAnswer = 2;

    AInputMap *pInputMap = AInputMapManager::ms_pSingleton->FindMap(
        TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pInputMap;
}

AGoddardSaveState::~AGoddardSaveState()
{
}

void AGoddardSaveState::StartSave()
{
    m_pSaveFile->m_pSaveData->m_aSlots[0].m_iState = 1;
    TUtil::MemCopy(&m_pSaveFile->m_pSaveData->m_aSlots[0].m_oData, g_oTheApp.m_pProgress, 0x38);

    TINT iZero = 0;
    AGameSettings oUnk = g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings;
    g_oTheApp.m_pSaveFile->CopyFrom(m_pSaveFile);
    g_oTheApp.m_pSaveFile->m_pSaveData->m_oSettings = oUnk;
    g_oTheApp.m_iSaveSlot = iZero;
}

void AGoddardSaveState::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    if (a_iStep == 0) {
        m_pSaveFile = TNULL;
        m_iPromptAnswer = 0;
        m_iQuestionAnswer = 2;
    }
}

void AGoddardSaveState::DeleteMemory()
{
    if (m_pSaveFile)
        delete m_pSaveFile;
    m_pSaveFile = TNULL;
}

TBOOL AGoddardSaveState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iStep == 5) {
        if (m_iPanel)
            ((AUpgradeSavePanel *)m_iPanel)->SetAnswer(1);
        RemoveSelf();
        return TTRUE;
    }
    if (m_iStep == 4) {
        if (m_iPanel)
            ((AUpgradeSavePanel *)m_iPanel)->SetAnswer(0);
        RemoveSelf();
        return TTRUE;
    }

    AGameState::OnUpdate(a_fDeltaTime);

    switch (m_iStep) {
    case 0: {
        m_pSaveFile = new ASaveFile(0x2000, 0x20, 0x2040, 0);
        ASlotSave *pList = new ASlotSave(this, m_pSaveFile);
        pList->StartSaving();
        AGameStateController::ms_pSingleton->PushState(pList);
        m_iStep = 1;
        break;
    }
    case 6:
        AddChildState(new AQuestionDialogState(ALocaleString::MEMCARD_LOAD_CONFIRMCREATE, &m_iQuestionAnswer, 2, 0));
        m_iStep = 7;
        break;
    case 7:
        switch (m_iQuestionAnswer) {
        case 0:
            m_iStep = 2;
            break;
        case 1:
            delete m_pSaveFile;
            m_pSaveFile = TNULL;
            if (m_iPanel)
                ((AUpgradeSavePanel *)m_iPanel)->SetAnswer(0);
            RemoveSelf();
            return TTRUE;
        }
        break;
    case 2: {
        StartSave();
        delete m_pSaveFile;
        m_pSaveFile = TNULL;
        ASavePrompt *pMenu = new ASavePrompt(&m_iPromptAnswer, g_oTheApp.m_pSaveFile);
        pMenu->SaveGame();
        AGameStateController::ms_pSingleton->PushState(pMenu);
        m_iStep = 3;
        break;
    }
    case 1: // waiting for the save list to finish
        break;
    case 3:
        if (m_iPromptAnswer == 2) {
            m_iStep = 0;
        } else {
            if (m_iPanel)
                ((AUpgradeSavePanel *)m_iPanel)->SetAnswer(0);
            RemoveSelf();
            return TTRUE;
        }
        break;
    }
    return TTRUE;
}

void AGoddardSaveState::OnInsertion()
{
    AGameState::OnInsertion();
}

void AGoddardSaveState::OnRemoval()
{
    AGameState::OnRemoval();
}

void AGoddardSaveState::OnActivate()
{
}

void AGoddardSaveState::OnDeactivate()
{
}

TBOOL AGoddardSaveState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TBOOL bResult = AGameState::ProcessCommand(a_iCommand, a_pEvent);
    if (bResult == TFALSE)
        return TFALSE;
    return TTRUE;
}

void AGoddardSaveState::SetOpener(TINT a_iPanel)
{
    m_iPanel = a_iPanel;
}
