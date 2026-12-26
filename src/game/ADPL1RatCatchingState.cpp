// Unit 0x7F20046C-0x7F200984: ADPL1RatCatchingState, the rat-catching
// mini-game state.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ADPL1RatCatchingState.h"
#include "game/AHudData.h"
#include "game/AExplosionManager.h"
#include "game/ACounterHudElement.h"
#include "game/ANTEntityManager.h"
#include "game/ASubquestItemManager.h"
#include "game/AActorBoxGhost.h"
#include "game/ATextFormat.h"
#include "game/ALocaleString.h"

// Functions and data defined in other files.

TDEFINE_CLASS(ADPL1RatCatchingState, AMiniGameState, 0, 4);

ADPL1RatCatchingState::ADPL1RatCatchingState() : AMiniGameState()
{
    m_iState = 0;
    m_pRatRoomDoor = TNULL;
    m_pBoxDoor = TNULL;
    m_pBoxGhost = TNULL;
    m_pRatRoomDoor = ANTEntityManager::ms_pSingleton->FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "RatRoomDoor"));
    if (m_pRatRoomDoor != TNULL)
        m_pRatRoomDoor->OnTriggered(TNULL, TNULL);
    m_pBoxDoor = ANTEntityManager::ms_pSingleton->FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "OvershadowBoxDoor"));
    AActorBoxGhost *pBoxGhost = static_cast<AActorBoxGhost *>(ANTEntityManager::ms_pSingleton->FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "BoxGhost")));
    if (pBoxGhost != TNULL)
        m_pBoxGhost = pBoxGhost;
    ASubquestItemManager::ms_pSingleton->m_iCurrentItem = 0;
    ASubquestItemManager::ms_pSingleton->ClearTokens();
}

ADPL1RatCatchingState::~ADPL1RatCatchingState() {}

void ADPL1RatCatchingState::OnInsertion()
{
    ANickToonsWorldState::ms_pSingleton->m_pCounterHud->Show();
    ANickToonsWorldState::ms_pSingleton->m_pCounterHud->UpdateCounter();
    ANickToonsWorldState::ms_pSingleton->m_pCounterHud->ShowCounter(1);
    AMiniGameState::OnInsertion();
}

TBOOL ADPL1RatCatchingState::UpdateGame(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 0:
        ANickToonsWorldState::ms_pSingleton->m_pCounterHud->UpdateCounter();
        if (ASubquestItemManager::ms_pSingleton->GetTokenTotal() > 9) {
            {
                FormatTags(m_wszMessage, 0x80, ALocaleString::INGAME_RATCATCHING_FINISHED, PPropertyValue(10));
            }
            ShowMessage(m_wszMessage, AHudData::ms_pSingleton->m_pMessageBox->m_fBoxGhostTime, 400);
            m_iState = 1;
            m_fTimer = 4.0f;
            if (m_pBoxDoor != TNULL)
                m_pBoxDoor->OnTriggered(TNULL, TNULL);
        }
        return TTRUE;
    case 1:
        m_fTimer -= a_fDeltaTime;
        if (m_fTimer <= 0.0f) {
            if (m_pBoxGhost != TNULL)
                m_pBoxGhost->OnGameWon();
            ANickToonsWorldState::ms_pSingleton->m_pCounterHud->ShowCounter(0);
            ASubquestItemManager::ms_pSingleton->m_iCurrentItem = 0xB;
            ASubquestItemManager::ms_pSingleton->ClearTokens();
            m_pOwnerState->RemoveChildState(this);
            return TFALSE;
        }
        return TTRUE;
    }
    return TTRUE;
}
