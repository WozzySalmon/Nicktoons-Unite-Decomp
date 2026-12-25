// game/AEffectManagers.cpp (0x7F1D8960-0x7F1D8D04): the effects manager
// (include/game/AEffectManagers.h). Its .rodata is only "bad_alloc"; the floor
// marker after it is game/AEntityShadow.cpp.

#include <new>
#include "toshi/TMemory.h"
#include "game/AEffectManagers.h"
#include "game/AWeatherManager.h"

// The ten effect managers' classes, each with the virtual destructor
// that `delete` calls (its vtable pointer is the last word of the object) and
// the constructor and update function the manager calls. Other units still
// have these as the original's code.
class AIceCubeManagerView { // g_pIceCubeManager
public:
    TUINT8 m_aUnk00[0x14];
    virtual ~AIceCubeManagerView();
};
class AWaterSplashManagerView { // g_pWaterSplashManager
public:
    TUINT8 m_aUnk00[0x204];
    virtual ~AWaterSplashManagerView();
};
class AFollowerEffectManagerView { // g_pFollowerEffectManager
public:
    TUINT8 m_aUnk00[0x48];
    virtual ~AFollowerEffectManagerView();
};
class AGlowManagerViewPart { // AGlowManager (singleton at 0x80195D48)
public:
    TUINT8 m_aUnk00[0x1170];
    virtual ~AGlowManagerViewPart();
};
class AShadowManagerViewPart { // g_pShadowManager
public:
    TUINT8 m_aUnk00[0x1C];
    virtual ~AShadowManagerViewPart();
};
class ACrystalPoolView { // the crystals
public:
    TUINT8 m_aUnk00[0x288];
    virtual ~ACrystalPoolView();
};
class APowerupEffectManagerView { // the pickups
public:
    TUINT8 m_aUnk00[0x1210];
    virtual ~APowerupEffectManagerView();
};
class ASpawnRingManagerView { // g_pSpawnRingManager
public:
    TUINT8 m_aUnk00[0x5F4];
    virtual ~ASpawnRingManagerView();
};
class AExplosionManagerView { // g_pExplosionManager
public:
    TUINT8 m_aUnk00[0x610];
    virtual ~AExplosionManagerView();
};

extern AIceCubeManagerView *g_pIceCubeManager __asm__("g_pIceCubeManager");
extern ACrystalPoolView *g_pCrystalPool __asm__("_t10TSingleton1Z12ACrystalPool.ms_pSingleton");
extern AWaterSplashManagerView *g_pWaterSplashManager __asm__("_t10TSingleton1Z19AWaterSplashManager.ms_pSingleton");
extern AFollowerEffectManagerView *g_pFollowerEffectManager __asm__("g_pFollowerEffectManager");
extern AGlowManagerViewPart *g_pGlowManager __asm__("_t10TSingleton1Z12AGlowManager.ms_pSingleton");
extern AShadowManagerViewPart *g_pShadowManager __asm__("_t10TSingleton1Z14AShadowManager.ms_pSingleton");
extern APowerupEffectManagerView *g_pPowerupEffectManager __asm__("_t10TSingleton1Z21APowerupEffectManager.ms_pSingleton");
extern ASpawnRingManagerView *g_pSpawnRingManager __asm__("_t10TSingleton1Z17ASpawnRingManager.ms_pSingleton");
extern AExplosionManagerView *g_pExplosionManager __asm__("_t10TSingleton1Z17AExplosionManager.ms_pSingleton");
extern AWeatherManager *g_pWeatherManager __asm__("_t10TSingleton1Z15AWeatherManager.ms_pSingleton");

void *AShadowManager_Construct(void *) __asm__("__14AShadowManager");
void *AGlowManager_Construct(void *) __asm__("__12AGlowManager");
void *AFollowerEffectManager_Construct(void *) __asm__("__22AFollowerEffectManager");
void *AWaterSplashManager_Construct(void *) __asm__("__19AWaterSplashManager");
void *ACrystalPool_Construct(void *) __asm__("__12ACrystalPool");
void *AIceCubeManager_Construct(void *) __asm__("__15AIceCubeManager");
void *APowerupEffectManager_Construct(void *) __asm__("__21APowerupEffectManager");
void *ASpawnRingManager_Construct(void *) __asm__("__17ASpawnRingManager");
void *AExplosionManager_Construct(void *) __asm__("__17AExplosionManager");
void *AWeatherManager_Construct(void *) __asm__("__15AWeatherManager");

void Update(void *) __asm__("Update__14AShadowManager");
void UpdateGlows(void *, TFLOAT) __asm__("Update__12AGlowManagerf");
void AWaterSplashManager_Update(void *, TFLOAT) __asm__("Update__19AWaterSplashManagerf");
void UpdateCrystals(void *, TFLOAT) __asm__("Update__12ACrystalPoolf");
void AIceCubeManager_Update(void *, TFLOAT) __asm__("Update__15AIceCubeManagerf");
void Update(void *, TFLOAT) __asm__("Update__21APowerupEffectManagerf");
void UpdateRats(void *, TFLOAT) __asm__("Update__17ASpawnRingManagerf");
void UpdateExplosions(void *, TFLOAT) __asm__("Update__17AExplosionManagerf");
void UpdateWeather(void *, TFLOAT) __asm__("Update__15AWeatherManagerf");
void UpdateFollowers(void *) __asm__("UpdateFollowers__22AFollowerEffectManager");
void UpdateGlowBillboards(void *) __asm__("UpdateBillboards__12AGlowManager");
void UpdateExplosionBillboards(void *) __asm__("UpdateBillboards__17AExplosionManager");

AEffectManagers::AEffectManagers()
{
    AEffectManagers::ms_pSingleton = this;
    AShadowManager_Construct(TMalloc(0x20, TNULL, TNULL, -1));
    AGlowManager_Construct(TMalloc(0x1174, TNULL, TNULL, -1));
    AFollowerEffectManager_Construct(TMalloc(0x4C, TNULL, TNULL, -1));
    AWaterSplashManager_Construct(TMalloc(0x208, TNULL, TNULL, -1));
    ACrystalPool_Construct(TMalloc(0x28C, TNULL, TNULL, -1));
    AIceCubeManager_Construct(TMalloc(0x18, TNULL, TNULL, -1));
    APowerupEffectManager_Construct(TMalloc(0x1220, TNULL, TNULL, -1));
    ASpawnRingManager_Construct(TMalloc(0x5F8, TNULL, TNULL, -1));
    AExplosionManager_Construct(TMalloc(0x620, TNULL, TNULL, -1));
    AWeatherManager_Construct(TMalloc(0x8C, TNULL, TNULL, -1));
}

AEffectManagers::~AEffectManagers()
{
    delete g_pIceCubeManager;
    delete g_pCrystalPool;
    delete g_pWaterSplashManager;
    delete g_pFollowerEffectManager;
    delete g_pGlowManager;
    delete g_pShadowManager;
    delete g_pPowerupEffectManager;
    delete g_pSpawnRingManager;
    delete g_pExplosionManager;
    delete g_pWeatherManager;
    AEffectManagers::ms_pSingleton = TNULL;
}

void AEffectManagers::UpdateManagers(TFLOAT a_fDeltaTime)
{
    Update(g_pShadowManager);
    UpdateGlows(g_pGlowManager, a_fDeltaTime);
    AWaterSplashManager_Update(g_pWaterSplashManager, a_fDeltaTime);
    UpdateCrystals(g_pCrystalPool, a_fDeltaTime);
    AIceCubeManager_Update(g_pIceCubeManager, a_fDeltaTime);
    Update(g_pPowerupEffectManager, a_fDeltaTime);
    UpdateRats(g_pSpawnRingManager, a_fDeltaTime);
    UpdateExplosions(g_pExplosionManager, a_fDeltaTime);
    UpdateWeather(g_pWeatherManager, a_fDeltaTime);
}

void AEffectManagers::UpdateManagerBillboards()
{
    UpdateFollowers(g_pFollowerEffectManager);
    UpdateGlowBillboards(g_pGlowManager);
    UpdateExplosionBillboards(g_pExplosionManager);
}
