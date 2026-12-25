// Unit 0x7F2017A8-0x7F201FD8 (was game/ASBL1RebelFindingState.cpp): ASBL1RebelFindingState
// (include/game/ASBL1RebelFindingState.h).
#include <new>
// TRenderName.h's "[ERROR]" string follows "bad_alloc" in this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/T2Locale.h"
#include "toshi/T2SList.h"
#include "toshi/PPropertyReader.h"
#include "game/ASBL1RebelFindingState.h"
#include "game/ABikiniBottomRebelEntity.h"
#include "game/ANTEntityManager.h"
#include "game/ASubquestItemManager.h"
#include "game/AWorldStateView.h"
#include "game/ACounterHudElement.h"
#include "game/AHudData.h"

extern T2GlobalAllocator g_oGlobalAllocator __asm__("g_oGlobalAllocator");

// game/ATextFormat.cpp: formats locale text a_iText with one argument.
void FormatTags(TWCHAR *a_wszOutString, TINT a_iOutSize, TINT a_iText, const PPropertyValue &a_rcArg1) __asm__("FormatTags__FPUsiiRC14PPropertyValue");

TDEFINE_CLASS(ASBL1RebelFindingState, AMiniGameState, 0x10000, 4);

ASBL1RebelFindingState::ASBL1RebelFindingState()
    : m_iState(4), m_vecRebels(&g_oGlobalAllocator, 4, 4)
{
    m_fTimer = 0.0f;
    ResetState();
}

ASBL1RebelFindingState::~ASBL1RebelFindingState()
{
}

void ASBL1RebelFindingState::OnInsertion()
{
    ASubquestItemManager::ms_pSingleton->m_iCurrentItem = 0;
    ASubquestItemManager::ms_pSingleton->ClearTokens();
    AWorldStateView::ms_pSingleton->m_pCounter->Show();
    AWorldStateView::ms_pSingleton->m_pCounter->UpdateCounter();
    AWorldStateView::ms_pSingleton->m_pCounter->ShowCounter(1);

    T2SList<ANTWorldEntity>::Iterator it = ANTEntityManager::ms_pSingleton->m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = ANTEntityManager::ms_pSingleton->m_oEntities.End();
    for (; it != end; it++) {
        ANTWorldEntity *pEntity = it;
        TClass *pClass = &ABikiniBottomRebelEntity::ms_oClass;
        if (pEntity->GetClass()->IsA(pClass)) {
            ABikiniBottomRebelEntity *pRebel = (ABikiniBottomRebelEntity *)(ANTWorldEntity *)it;
            m_vecRebels.PushBack(pRebel);
        }
    }

    FormatTags(m_wszText, 0x40, 0xBF, PPropertyValue(m_vecRebels.Size()));
    ShowMessage(m_wszText, AHudData::ms_pSingleton->m_pMessageBox->m_fBoxGhostTime, 400);
    AMiniGameState::OnInsertion();
}

void ASBL1RebelFindingState::OnRemoval()
{
    AMiniGameState::OnRemoval();
}

TBOOL ASBL1RebelFindingState::UpdateGame(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 0:
        StartGame();
        break;
    case 1:
        if (AreAllRebelsFound() == TTRUE)
            OnAllFound();
        break;
    case 2:
        break;
    case 3:
        UpdateEndTimer(a_fDeltaTime);
        return TFALSE;
    case 4:
        // The state the constructor sets before resetting it to 0.
        break;
    }
    return TTRUE;
}

void ASBL1RebelFindingState::ResetState()
{
    m_iState = 0;
}

TBOOL ASBL1RebelFindingState::AreAllRebelsFound()
{
    for (TINT i = 0; i < m_vecRebels.Size(); i++) {
        if (m_vecRebels.At(i)->m_iFound == 0)
            return TFALSE;
    }
    return TTRUE;
}

void ASBL1RebelFindingState::StartGame()
{
    m_iState = 1;
    StopOtherMiniGames();
}

void ASBL1RebelFindingState::OnAllFound()
{
    ShowMessage(T2Locale::ms_pSingleton->GetString(0xC2), AHudData::ms_pSingleton->m_pMessageBox->m_fBoxGhostTime, 400);
    m_iState = 3;
    m_fTimer = 4.0f;
}

void ASBL1RebelFindingState::UpdateEndTimer(TFLOAT a_fDeltaTime)
{
    m_fTimer -= a_fDeltaTime;
    if (m_fTimer <= 0.0f) {
        m_vecRebels.Clear();
        AWorldStateView::ms_pSingleton->m_pCounter->ShowCounter(0);
        m_bRunning = TFALSE;
    }
}

void ASBL1RebelFindingState::StopOtherMiniGames()
{
    T2DList<AGameState> &rStates = m_pOwnerState->m_ChildStates;
    T2DList<AGameState>::Iterator it, itEnd;
    if (!rStates.IsEmpty()) {
        for (it = rStates.Begin(), itEnd = rStates.End(); it != itEnd; ++it) {
            if (((AGameState *)it)->GetClass()->IsA(&AMiniGameState::ms_oClass)) {
                AGameState *pState = it;
                if (pState != this)
                    ((AMiniGameState *)pState)->m_bRunning = TFALSE;
            }
        }
    }
}
