// Unit 0x7F1D7108-0x7F1D7268: TUnk7F1D7108, the save/load slot list of
// AGoddardSaveState (include/game/AGoddardSaveState.h).

#include <new>
#include "game/AGoddardSaveState.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AGoddardSlotSelect.h"
#include "toshi/TUtil.h"
#include "toshi/TStringManager.h"

TUnk7F1D7108::TUnk7F1D7108(AGoddardSaveState *a_pState, TUnk7F240314 *a_pMemory)
    : SaveLoadSKU(a_pMemory, 1)
{
    m_pUnkAC = a_pState;
    m_pUnkB0 = a_pMemory;
}

void TUnk7F1D7108::OnRemoval()
{
    SaveLoadSKU::OnRemoval();

    switch (m_iResult) {
    case 1: {
        AGoddardSlotSelect *pSelect = new AGoddardSlotSelect();
        pSelect->Init(m_pUnkAC, m_pUnkB0);
        AGameStateController::ms_pSingleton->Unk7F011918(pSelect);
        break;
    }
    case -2:
        m_pUnkAC->SetStep(6);
        break;
    case -9:
        m_pUnkAC->SetStep(2);
        break;
    case -7:
        m_pUnkAC->DeleteMemory();
        m_pUnkAC->SetStep(4);
        break;
    default:
        m_pUnkAC->DeleteMemory();
        m_pUnkAC->SetStep(4);
        break;
    }
}

TUnk7F1D7108::~TUnk7F1D7108()
{
}
