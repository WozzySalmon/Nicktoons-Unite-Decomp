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
class AWaterSplashManagerView { // lbl_80195D60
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
class AShadowManagerViewPart { // lbl_80195D40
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
class ASpawnRingManagerView { // lbl_80195DA8
public:
    TUINT8 m_aUnk00[0x5F4];
    virtual ~ASpawnRingManagerView();
};
class AExplosionManagerView { // lbl_80195DB8
public:
    TUINT8 m_aUnk00[0x610];
    virtual ~AExplosionManagerView();
};

extern AIceCubeManagerView *g_pIceCubeManager __asm__("g_pIceCubeManager");
extern ACrystalPoolView *lbl_7F1FBFBC __asm__("_t10TSingleton1Z12ACrystalPool.ms_pSingleton");
extern AWaterSplashManagerView *lbl_80195D60 __asm__("_t10TSingleton1Z19AWaterSplashManager.ms_pSingleton");
extern AFollowerEffectManagerView *g_pFollowerEffectManager __asm__("g_pFollowerEffectManager");
extern AGlowManagerViewPart *lbl_80195D48 __asm__("_t10TSingleton1Z12AGlowManager.ms_pSingleton");
extern AShadowManagerViewPart *lbl_80195D40 __asm__("_t10TSingleton1Z14AShadowManager.ms_pSingleton");
extern APowerupEffectManagerView *lbl_7F1F9CB0 __asm__("_t10TSingleton1Z21APowerupEffectManager.ms_pSingleton");
extern ASpawnRingManagerView *lbl_80195DA8 __asm__("_t10TSingleton1Z17ASpawnRingManager.ms_pSingleton");
extern AExplosionManagerView *lbl_80195DB8 __asm__("_t10TSingleton1Z17AExplosionManager.ms_pSingleton");
extern AWeatherManager *lbl_80195DC0 __asm__("_t10TSingleton1Z15AWeatherManager.ms_pSingleton");

void *Unk7F1D9410Ctor(void *) __asm__("__14AShadowManager");
void *Unk7F1D9754Ctor(void *) __asm__("__12AGlowManager");
void *Unk7F1F8550Ctor(void *) __asm__("__22AFollowerEffectManager");
void *Unk7F1E14E0Ctor(void *) __asm__("__19AWaterSplashManager");
void *Unk7F1FBFBCCtor(void *) __asm__("__12ACrystalPool");
void *Unk7F1FD52CCtor(void *) __asm__("__15AIceCubeManager");
void *Unk7F1F9CB0Ctor(void *) __asm__("__21APowerupEffectManager");
void *Unk7F1FE320Ctor(void *) __asm__("__17ASpawnRingManager");
void *Unk80195DB8Ctor(void *) __asm__("__17AExplosionManager");
void *Unk7F1FFB9CCtor(void *) __asm__("__15AWeatherManager");

void Update(void *) __asm__("Update__14AShadowManager");
void UpdateGlows(void *, TFLOAT) __asm__("Update__12AGlowManagerf");
void Unk7F1E15E8(void *, TFLOAT) __asm__("Update__19AWaterSplashManagerf");
void UpdateCrystals(void *, TFLOAT) __asm__("Update__12ACrystalPoolf");
void Unk7F1FD618(void *, TFLOAT) __asm__("Update__15AIceCubeManagerf");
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
    Unk7F1D9410Ctor(TMalloc(0x20, TNULL, TNULL, -1));
    Unk7F1D9754Ctor(TMalloc(0x1174, TNULL, TNULL, -1));
    Unk7F1F8550Ctor(TMalloc(0x4C, TNULL, TNULL, -1));
    Unk7F1E14E0Ctor(TMalloc(0x208, TNULL, TNULL, -1));
    Unk7F1FBFBCCtor(TMalloc(0x28C, TNULL, TNULL, -1));
    Unk7F1FD52CCtor(TMalloc(0x18, TNULL, TNULL, -1));
    Unk7F1F9CB0Ctor(TMalloc(0x1220, TNULL, TNULL, -1));
    Unk7F1FE320Ctor(TMalloc(0x5F8, TNULL, TNULL, -1));
    Unk80195DB8Ctor(TMalloc(0x620, TNULL, TNULL, -1));
    Unk7F1FFB9CCtor(TMalloc(0x8C, TNULL, TNULL, -1));
}

AEffectManagers::~AEffectManagers()
{
    delete g_pIceCubeManager;
    delete lbl_7F1FBFBC;
    delete lbl_80195D60;
    delete g_pFollowerEffectManager;
    delete lbl_80195D48;
    delete lbl_80195D40;
    delete lbl_7F1F9CB0;
    delete lbl_80195DA8;
    delete lbl_80195DB8;
    delete lbl_80195DC0;
    AEffectManagers::ms_pSingleton = TNULL;
}

void AEffectManagers::UpdateManagers(TFLOAT a_fDeltaTime)
{
    Update(lbl_80195D40);
    UpdateGlows(lbl_80195D48, a_fDeltaTime);
    Unk7F1E15E8(lbl_80195D60, a_fDeltaTime);
    UpdateCrystals(lbl_7F1FBFBC, a_fDeltaTime);
    Unk7F1FD618(g_pIceCubeManager, a_fDeltaTime);
    Update(lbl_7F1F9CB0, a_fDeltaTime);
    UpdateRats(lbl_80195DA8, a_fDeltaTime);
    UpdateExplosions(lbl_80195DB8, a_fDeltaTime);
    UpdateWeather(lbl_80195DC0, a_fDeltaTime);
}

void AEffectManagers::UpdateManagerBillboards()
{
    UpdateFollowers(g_pFollowerEffectManager);
    UpdateGlowBillboards(lbl_80195D48);
    UpdateExplosionBillboards(lbl_80195DB8);
}
