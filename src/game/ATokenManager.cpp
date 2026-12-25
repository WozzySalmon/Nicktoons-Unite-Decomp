// Unit 0x7F1C76B4-END: ATokenManager.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/ALevelWorldView.h"
#include "game/ACameraController.h"
#include "game/AApplication.h"
#include "game/AAIScheduleManager.h"
#include "game/AAITargetRegistry.h"
#include "game/ASubquestItemManager.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerManager.h"
#include "game/AAINetwork.h"
#include "game/AJoinManager.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/AHudData.h"
#include "game/APlayerInputComponent.h"
#include "game/ALivesManager.h"
#include "game/AGameplayData.h"
#include "toshi/TStringManager.h"
#include "game/ATokenManager.h"
#include "toshi/TUtil.h"
#include "game/AInputDeviceManager.h"
#include "toshi/TMath.h"

ATokenManager::ATokenManager()
{
    // Near miss: the original loads the size (li r4) before the address
    // (addi r3); every form tried (the array, &m_aiOld[0], GetArray(), the
    // capacity) gives the other order.
    TUtil::MemClear(&m_aiOld[0], sizeof(m_aiOld));
    LoadFromSave();
}

ATokenManager::~ATokenManager()
{
    ms_pSingleton = TNULL;
}

void ATokenManager::AddTokens(TINT a_iIndex, TINT a_iDelta)
{
    m_aiOld[a_iIndex] += a_iDelta;
    m_aiOld[a_iIndex] = TArray<TINT>::TArrayMin(999, m_aiOld[a_iIndex]);
    StoreToSave();
}

void ATokenManager::RemoveTokens(TINT a_iIndex, TINT a_iAmount)
{
    m_aiOld[a_iIndex] -= a_iAmount;
    m_aiOld[a_iIndex] = TArray<TINT>::TArrayMax(0, m_aiOld[a_iIndex]);
    StoreToSave();
}

TINT ATokenManager::GetTokens(TINT a_iIndex)
{
    return m_aiOld[a_iIndex];
}

void ATokenManager::ShareTokens(TINT a_iIndex)
{
    TINT iTotal = m_aiOld[a_iIndex];
    TINT iPlayers = APlayerManager::ms_pSingleton->GetNumControlled();
    TBOOL bGaveRest = TFALSE;
    TINT iShare = TMath::FloorToInt((TFLOAT)iTotal / (TFLOAT)iPlayers);
    TINT iRest = iTotal - iShare * iPlayers;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->FindByCharacter(i);
        if (pPlayer != TNULL && pPlayer->IsPlayerControlled()) {
            m_aiOld[i] += iShare;
            if (!bGaveRest) {
                m_aiOld[i] += iRest;
                bGaveRest = TTRUE;
            }
            TMath::Clip(m_aiOld[a_iIndex], 0, 999);
        }
    }
    m_aiOld[a_iIndex] = 0;
}

void ATokenManager::StoreToSave()
{
    AGameProgress *pData = g_oTheApp.m_pProgress;
    TINT16 iTotal = 0;
    for (TINT i = 0; i < 4; i++) {
        TUINT16 uiValue = GetOld(i);
        iTotal += uiValue;
    }
    pData->m_aProgress[0] = iTotal;
}

void ATokenManager::LoadFromSave()
{
    m_aiOld[0] = g_oTheApp.m_pProgress->m_aProgress[0];
}
