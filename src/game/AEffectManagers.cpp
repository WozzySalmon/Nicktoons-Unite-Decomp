// game/AEffectManagers.cpp (0x7F1D8960-0x7F1D8D04): the effects manager
// (include/game/AEffectManagers.h). Its .rodata is only "bad_alloc"; the floor
// marker after it is game/AEntityShadow.cpp.

#include <new>
#include "toshi/TMemory.h"
#include "game/AEffectManagers.h"
#include "game/AWeatherManager.h"
#include "game/AIceCubeManager.h"
#include "game/AWaterSplashManager.h"
#include "game/AFollowerEffectManager.h"
#include "game/ACrystalPool.h"
#include "game/APowerupEffectManager.h"
#include "game/ASpawnRingManager.h"
#include "game/AExplosionManager.h"
#include "game/AShadowManager.h"

AEffectManagers *AEffectManagers::ms_pSingleton = TNULL;

AEffectManagers::AEffectManagers()
{
    AEffectManagers::ms_pSingleton = this;
    new AShadowManager;
    new AGlowManager;
    new AFollowerEffectManager;
    new AWaterSplashManager;
    new ACrystalPool;
    new AIceCubeManager;
    new APowerupEffectManager;
    new ASpawnRingManager;
    new AExplosionManager;
    new AWeatherManager;
}

AEffectManagers::~AEffectManagers()
{
    delete AIceCubeManager::ms_pSingleton;
    delete ACrystalPool::ms_pSingleton;
    delete AWaterSplashManager::ms_pSingleton;
    delete AFollowerEffectManager::ms_pSingleton;
    delete AGlowManager::ms_pSingleton;
    delete AShadowManager::ms_pSingleton;
    delete APowerupEffectManager::ms_pSingleton;
    delete ASpawnRingManager::ms_pSingleton;
    delete AExplosionManager::ms_pSingleton;
    delete AWeatherManager::ms_pSingleton;
    AEffectManagers::ms_pSingleton = TNULL;
}

void AEffectManagers::UpdateManagers(TFLOAT a_fDeltaTime)
{
    AShadowManager::ms_pSingleton->Update();
    AGlowManager::ms_pSingleton->Update(a_fDeltaTime);
    AWaterSplashManager::ms_pSingleton->Update(a_fDeltaTime);
    ACrystalPool::ms_pSingleton->Update(a_fDeltaTime);
    AIceCubeManager::ms_pSingleton->Update(a_fDeltaTime);
    APowerupEffectManager::ms_pSingleton->Update(a_fDeltaTime);
    ASpawnRingManager::ms_pSingleton->Update(a_fDeltaTime);
    AExplosionManager::ms_pSingleton->Update(a_fDeltaTime);
    AWeatherManager::ms_pSingleton->Update(a_fDeltaTime);
}

void AEffectManagers::UpdateManagerBillboards()
{
    AFollowerEffectManager::ms_pSingleton->UpdateFollowers();
    AGlowManager::ms_pSingleton->UpdateBillboards();
    AExplosionManager::ms_pSingleton->UpdateBillboards();
}
