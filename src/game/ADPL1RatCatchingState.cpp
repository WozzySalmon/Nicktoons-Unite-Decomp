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

void Unk7F0124B0(void *a_pOut, TINT a_i1, TINT a_i2, PPropertyValue *a_pValue) __asm__("FormatTags__FPUsiiRC14PPropertyValue");

// The rats' shared particle emitter and how many rats use it.
extern AParticleEmitter *lbl_80195DB0 __asm__("lbl_80195DB0");

extern TINT lbl_80195DB4 __asm__("lbl_80195DB4");

// 2 pi, a constant in .sdata2 that several units read.
extern const TFLOAT lbl_801984D0;

// The name of the bubbles effect.
extern TPString8 lbl_80196E44;

// The name of the rats' shadow emitter.
extern TPString8 lbl_80196F40 __asm__("lbl_80196F40");

TDEFINE_CLASS(ADPL1RatCatchingState, AMiniGameState, 0, 4);

ADPL1RatCatchingState::ADPL1RatCatchingState() : AMiniGameState()
{
    m_iState5C = 0;
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_pUnk6C = TNULL;
    m_pUnk64 = ANTEntityManager::ms_pSingleton->FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "RatRoomDoor"));
    if (m_pUnk64 != TNULL)
        m_pUnk64->OnTriggered(TNULL, TNULL);
    m_pUnk68 = ANTEntityManager::ms_pSingleton->FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "OvershadowBoxDoor"));
    AActorBoxGhost *pBoxGhost = static_cast<AActorBoxGhost *>(ANTEntityManager::ms_pSingleton->FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), "BoxGhost")));
    if (pBoxGhost != TNULL)
        m_pUnk6C = pBoxGhost;
    ASubquestItemManager::ms_pSingleton->m_iUnk14 = 0;
    ASubquestItemManager::ms_pSingleton->ClearTokens();
}

ADPL1RatCatchingState::~ADPL1RatCatchingState() {}

void ADPL1RatCatchingState::OnInsertion()
{
    AWorldStateView::ms_pSingleton->m_pUnk60->Show();
    AWorldStateView::ms_pSingleton->m_pUnk60->UpdateCounter();
    AWorldStateView::ms_pSingleton->m_pUnk60->ShowCounter(1);
    AMiniGameState::OnInsertion();
}

TBOOL ADPL1RatCatchingState::UpdateGame(TFLOAT a_fDeltaTime)
{
    switch (m_iState5C) {
    case 0:
        AWorldStateView::ms_pSingleton->m_pUnk60->UpdateCounter();
        if (ASubquestItemManager::ms_pSingleton->GetTokenTotal() > 9) {
            {
                PPropertyValue value(10);
                void *pVec = &m_vecUnk70;
                Unk7F0124B0(pVec, 0x80, 0xAF, &value);
            }
            ShowMessage((const TWCHAR *)&m_vecUnk70, AHudData::ms_pSingleton->m_pUnk30->m_fUnk58, 400);
            m_iState5C = 1;
            m_fTimer60 = 4.0f;
            if (m_pUnk68 != TNULL)
                m_pUnk68->OnTriggered(TNULL, TNULL);
        }
        return TTRUE;
    case 1:
        m_fTimer60 -= a_fDeltaTime;
        if (m_fTimer60 <= 0.0f) {
            if (m_pUnk6C != TNULL)
                m_pUnk6C->OnGameWon();
            AWorldStateView::ms_pSingleton->m_pUnk60->ShowCounter(0);
            ASubquestItemManager::ms_pSingleton->m_iUnk14 = 0xB;
            ASubquestItemManager::ms_pSingleton->ClearTokens();
            m_pOwnerState->RemoveChildState(this);
            return TFALSE;
        }
        return TTRUE;
    }
    return TTRUE;
}
