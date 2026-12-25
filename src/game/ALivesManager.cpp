// Unit 0x7F1C5420-0x7F1C55BC: ALivesManager.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/ALevelWorld.h"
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

ALivesManager *ALivesManager::ms_pSingleton = TNULL;
TBOOL ALivesManager::ms_bInfiniteLives = TFALSE;

ALivesManager::ALivesManager()
{
    LoadFromSave();
}

ALivesManager::~ALivesManager()
{
    ms_pSingleton = TNULL;
}

void ALivesManager::AddLives(TINT a_iValue)
{
    m_iLives += a_iValue;
    StoreToSave();
}

void ALivesManager::RemoveLives(TINT a_iValue)
{
    if (ms_bInfiniteLives == 0) {
        m_iLives -= a_iValue;
        StoreToSave();
    }
}

void ALivesManager::LoadFromSave()
{
    m_iLives = g_oTheApp.m_pProgress->m_aProgress[1];
}

void ALivesManager::Reset()
{
    m_iLives = AGameplayData::ms_pSingleton->m_pGeneral->m_iLives;
    StoreToSave();
}

TBOOL ALivesManager::IsOut()
{
    return m_iLives < 0;
}

TINT ALivesManager::GetLives()
{
    return ms_bInfiniteLives != 0 ? 99 : m_iLives;
}

void ALivesManager::SetInfiniteLives(TBOOL a_bValue)
{
    ms_bInfiniteLives = a_bValue;
}

void ALivesManager::StoreToSave()
{
    AGameProgress *pData = g_oTheApp.m_pProgress;
    pData->m_aProgress[1] = TArray<TINT>::TArrayMax(0, m_iLives);
}
