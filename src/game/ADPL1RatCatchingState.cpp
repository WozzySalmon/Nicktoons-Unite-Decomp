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

// Functions and data defined in other files (some still the original's
// code, so named by address).

void FormatTagsValue(void *a_pOut, TINT a_i1, TINT a_i2, PPropertyValue *a_pValue) __asm__("FormatTags__FPUsiiRC14PPropertyValue");

// The rats' shared particle emitter and how many rats use it.
extern AParticleEmitter *g_pExplosionGlowEmitter __asm__("g_pExplosionGlowEmitter");

extern TINT g_iNumExplosionEffects __asm__("g_iNumExplosionEffects");

// 2 pi, a constant in .sdata2 that several units read.
extern const TFLOAT g_fTwoPi;

// The name of the bubbles effect.
extern TPString8 g_strAmbientBubbles;

// The name of the rats' shadow emitter.
extern TPString8 g_strDropglowMegahealth __asm__("g_strDropglowMegahealth");

TDEFINE_CLASS(ADPL1RatCatchingState, AMiniGameState, 0, 4);

ADPL1RatCatchingState::ADPL1RatCatchingState() : AMiniGameState()
{
    m_iState5C = 0;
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
    AWorldStateView::ms_pSingleton->m_pCounter->Show();
    AWorldStateView::ms_pSingleton->m_pCounter->UpdateCounter();
    AWorldStateView::ms_pSingleton->m_pCounter->ShowCounter(1);
    AMiniGameState::OnInsertion();
}

TBOOL ADPL1RatCatchingState::UpdateGame(TFLOAT a_fDeltaTime)
{
    switch (m_iState5C) {
    case 0:
        AWorldStateView::ms_pSingleton->m_pCounter->UpdateCounter();
        if (ASubquestItemManager::ms_pSingleton->GetTokenTotal() > 9) {
            {
                PPropertyValue value(10);
                void *pVec = &m_wszMessage;
                FormatTagsValue(pVec, 0x80, 0xAF, &value);
            }
            ShowMessage((const TWCHAR *)&m_wszMessage, AHudData::ms_pSingleton->m_pMessageBox->m_fBoxGhostTime, 400);
            m_iState5C = 1;
            m_fTimer60 = 4.0f;
            if (m_pBoxDoor != TNULL)
                m_pBoxDoor->OnTriggered(TNULL, TNULL);
        }
        return TTRUE;
    case 1:
        m_fTimer60 -= a_fDeltaTime;
        if (m_fTimer60 <= 0.0f) {
            if (m_pBoxGhost != TNULL)
                m_pBoxGhost->OnGameWon();
            AWorldStateView::ms_pSingleton->m_pCounter->ShowCounter(0);
            ASubquestItemManager::ms_pSingleton->m_iCurrentItem = 0xB;
            ASubquestItemManager::ms_pSingleton->ClearTokens();
            m_pOwnerState->RemoveChildState(this);
            return TFALSE;
        }
        return TTRUE;
    }
    return TTRUE;
}
