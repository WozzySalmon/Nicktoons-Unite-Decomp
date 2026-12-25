// Unit 0x7F1D7108-0x7F1D7268: ASlotSave, the save/load slot list of
// AGoddardSaveState (include/game/AGoddardSaveState.h).

#include <new>
#include "game/AGoddardSaveState.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AGoddardSlotSelect.h"
#include "toshi/TUtil.h"
#include "toshi/TStringManager.h"
#include "game/AGameStateController.h"

ASlotSave::ASlotSave(AGoddardSaveState *a_pState, ASaveFile *a_pMemory)
    : SaveLoadSKU(a_pMemory, 1)
{
    m_pSaveState = a_pState;
    m_pSaveFile = a_pMemory;
}

void ASlotSave::OnRemoval()
{
    SaveLoadSKU::OnRemoval();

    switch (m_iResult) {
    case 1: {
        AGoddardSlotSelect *pSelect = new AGoddardSlotSelect();
        pSelect->Init(m_pSaveState, m_pSaveFile);
        AGameStateController::ms_pSingleton->PushState(pSelect);
        break;
    }
    case -2:
        m_pSaveState->SetStep(6);
        break;
    case -9:
        m_pSaveState->SetStep(2);
        break;
    case -7:
        m_pSaveState->DeleteMemory();
        m_pSaveState->SetStep(4);
        break;
    default:
        m_pSaveState->DeleteMemory();
        m_pSaveState->SetStep(4);
        break;
    }
}

ASlotSave::~ASlotSave()
{
}
