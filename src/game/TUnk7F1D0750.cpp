// Unit 0x7F1D0750-0x7F1D08E0: the upgrade prompt TUnk7F1D0750.
#include <new>
#include "game/TUnk7F1D08E0.h"
#include "game/AWeaponUpgradeState.h"
#include "game/TUnk80195C40.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D1C.h"
#include "game/AWeaponGhostFist.h"
#include "game/ASoundManager.h"
#include "toshi/TMath.h"

// --- TUnk7F1D0750 ---

TUnk7F1D0750::TUnk7F1D0750(AWeaponUpgradeState *a_pState, TINT a_iUnk)
    : TUnk7F1CEFE4(a_pState), m_iUnk50(13), m_iUnk90(g_oTheApp.m_unk70), m_iUnk94(0), m_iUnk98(a_iUnk),
      m_pUnk9C(TNULL), m_iUnkA0(0)
{
    OpenSaveState();
}

TUnk7F1D0750::~TUnk7F1D0750()
{
}

void TUnk7F1D0750::SetAnswer(TINT a_iUnk)
{
    if (a_iUnk != 0)
        m_iUnkA0 = 1;
    else
        m_iUnkA0 = 2;
}

void TUnk7F1D0750::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnkA0 != 0) {
        if (m_iUnkA0 == 1) {
            m_pUnk4C->OnAnswer(7);
        } else {
            m_pUnk4C->OnAnswer(m_iUnk98 != 0 ? 6 : 7);
        }
    }
}

void TUnk7F1D0750::OpenSaveState()
{
    AGoddardSaveState *pState = new AGoddardSaveState();
    m_pUnk9C = pState;
    pState->Unk7F1D77BC((TINT)this);
    AGameStateController::ms_pSingleton->Unk7F011918(m_pUnk9C);
}

TBOOL TUnk7F1D0750::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    return TFALSE;
}

TINT TUnk7F1D0750::GetAnswer()
{
    return m_iUnk50;
}
