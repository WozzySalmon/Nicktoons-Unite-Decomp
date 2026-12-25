#ifndef GAME_AWEATHERMANAGER_H
#define GAME_AWEATHERMANAGER_H

#include "toshi/TSingleton.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "toshi/Defines.h"
#include "toshi/TNodeList.h"
#include "game/AWeaponWaterSprayImpl.h"

class ANTWorldEntity;
class TVector4;

// One of the fifteen (target, timer) pairs at 0xC of AWeatherManager.
struct AWeatherEmitterTimer {
    AParticleEmitter *m_pTarget; // 0x0
    TFLOAT m_fTimer; // 0x4
};

// The 0x90-byte owner of fifteen timed targets, a TSingleton; the functions keep their addresses' names.
class AWeatherManager : public TSingleton<AWeatherManager> {
public:
    AWeatherManager();
    ~AWeatherManager();
    void SetWeather(TINT a_iType);
    void Update(TFLOAT a_fDeltaTime);
    void UpdateFrames();
    void SpawnNearCamera();
    void SpawnAt(const TVector4 &a_rPosition);

    // 0x0: the empty TSingleton base still takes 4 bytes
    TFLOAT m_fSpawnTime;      // 0x4
    TFLOAT m_fFrameTime;      // 0x8
    AWeatherEmitterTimer m_aTargets[15]; // 0xC..0x83
    TINT m_iActive;        // 0x84: active
    TINT m_iCurrentType;        // 0x88: current type
    TUINT8 m_aUnk8C[0x4]; // 0x8C..0x8F

};

#endif
