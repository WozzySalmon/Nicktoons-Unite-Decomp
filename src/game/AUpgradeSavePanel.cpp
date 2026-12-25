// Unit 0x7F1D0750-0x7F1D08E0: the upgrade prompt AUpgradeSavePanel.
#include <new>
#include "game/AWeaponUpgradeList.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AWeaponManager.h"
#include "game/APlayerEntity.h"
#include "game/APlayerManager.h"
#include "game/ATokenManager.h"
#include "game/AWeaponGhostFist.h"
#include "game/ASoundManager.h"
#include "toshi/TMath.h"
#include "game/AGameStateController.h"

// --- AUpgradeSavePanel ---

AUpgradeSavePanel::AUpgradeSavePanel(AWeaponUpgradeState *a_pState, TINT a_iSucceeded)
    : AUpgradePanel(a_pState), m_iPanelAnswer(13), m_iSaveSlot(g_oTheApp.m_iSaveSlot), m_iUnk94(0), m_iSucceeded(a_iSucceeded),
      m_pSaveState(TNULL), m_iAnswer(0)
{
    OpenSaveState();
}

AUpgradeSavePanel::~AUpgradeSavePanel()
{
}

void AUpgradeSavePanel::SetAnswer(TINT a_iAnswer)
{
    if (a_iAnswer != 0)
        m_iAnswer = 1;
    else
        m_iAnswer = 2;
}

void AUpgradeSavePanel::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iAnswer != 0) {
        if (m_iAnswer == 1) {
            m_pState->OnAnswer(7);
        } else {
            m_pState->OnAnswer(m_iSucceeded != 0 ? 6 : 7);
        }
    }
}

void AUpgradeSavePanel::OpenSaveState()
{
    AGoddardSaveState *pState = new AGoddardSaveState();
    m_pSaveState = pState;
    pState->SetOpener((TINT)this);
    AGameStateController::ms_pSingleton->PushState(m_pSaveState);
}

TBOOL AUpgradeSavePanel::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return TFALSE;
}

TINT AUpgradeSavePanel::GetAnswer()
{
    return m_iPanelAnswer;
}
