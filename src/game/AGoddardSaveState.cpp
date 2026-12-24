// Unit 0x7F1D7268-0x7F1D78B4: AGoddardSaveState
// (include/game/AGoddardSaveState.h). Its slot list is ASlotSave.cpp.

#include <new>
#include "game/AGoddardSaveState.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AGoddardSlotSelect.h"
#include "toshi/TUtil.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(AGoddardSaveState, ANTGameState, 0, 4);

AGoddardSaveState::AGoddardSaveState()
{
    m_iStep = 0;
    m_pUnk5C = TNULL;
    m_iUnk60 = 0;
    m_iUnk64 = 0;
    m_iUnk68 = 2;

    void *pInputMap = AInputMapManagerView::ms_pSingleton->GetInputMap(
        TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pInputMap;
}

AGoddardSaveState::~AGoddardSaveState()
{
}

void AGoddardSaveState::StartSave()
{
    m_pUnk5C->m_pUnkC->m_aSlots[0].m_iState = 1;
    TUtil::MemCopy(&m_pUnk5C->m_pUnkC->m_aSlots[0].m_oData, g_oTheApp.m_pProgress, 0x38);

    TINT iZero = 0;
    AGameSettings oUnk = g_oTheApp.m_pSaveFile->m_pUnkC->m_oSettings;
    g_oTheApp.m_pSaveFile->CopyFrom(m_pUnk5C);
    g_oTheApp.m_pSaveFile->m_pUnkC->m_oSettings = oUnk;
    g_oTheApp.m_unk70 = iZero;
}

void AGoddardSaveState::SetStep(TINT a_iStep)
{
    m_iStep = a_iStep;
    if (a_iStep == 0) {
        m_pUnk5C = TNULL;
        m_iUnk60 = 0;
        m_iUnk68 = 2;
    }
}

void AGoddardSaveState::DeleteMemory()
{
    if (m_pUnk5C)
        delete m_pUnk5C;
    m_pUnk5C = TNULL;
}

TBOOL AGoddardSaveState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iStep == 5) {
        if (m_iUnk64)
            ((AUpgradeSavePanel *)m_iUnk64)->SetAnswer(1);
        RemoveSelf();
        return TTRUE;
    }
    if (m_iStep == 4) {
        if (m_iUnk64)
            ((AUpgradeSavePanel *)m_iUnk64)->SetAnswer(0);
        RemoveSelf();
        return TTRUE;
    }

    AGameState::OnUpdate(a_fDeltaTime);

    switch (m_iStep) {
    case 0: {
        m_pUnk5C = new ASaveFile(0x2000, 0x20, 0x2040, 0);
        ASlotSave *pList = new ASlotSave(this, m_pUnk5C);
        pList->Unk32();
        AGameStateController::ms_pSingleton->Unk7F011918(pList);
        m_iStep = 1;
        break;
    }
    case 6:
        AddChildState(new AQuestionDialogState(0x3CC, &m_iUnk68, 2, 0));
        m_iStep = 7;
        break;
    case 7:
        switch (m_iUnk68) {
        case 0:
            m_iStep = 2;
            break;
        case 1:
            delete m_pUnk5C;
            m_pUnk5C = TNULL;
            if (m_iUnk64)
                ((AUpgradeSavePanel *)m_iUnk64)->SetAnswer(0);
            RemoveSelf();
            return TTRUE;
        }
        break;
    case 2: {
        StartSave();
        delete m_pUnk5C;
        m_pUnk5C = TNULL;
        ASavePrompt *pMenu = new ASavePrompt(&m_iUnk60, g_oTheApp.m_pSaveFile);
        pMenu->SaveGame();
        AGameStateController::ms_pSingleton->Unk7F011918(pMenu);
        m_iStep = 3;
        break;
    }
    case 1: // waiting for the save list to finish
        break;
    case 3:
        if (m_iUnk60 == 2) {
            m_iStep = 0;
        } else {
            if (m_iUnk64)
                ((AUpgradeSavePanel *)m_iUnk64)->SetAnswer(0);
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

void AGoddardSaveState::SetOpener(TINT a_iUnk)
{
    m_iUnk64 = a_iUnk;
}
