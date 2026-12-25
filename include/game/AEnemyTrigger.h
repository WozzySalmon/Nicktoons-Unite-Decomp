#ifndef GAME_AENEMYTRIGGER_H
#define GAME_AENEMYTRIGGER_H

#include "toshi/T2Array.h"
#include "game/AEnemy.h"
#include "game/ANTWorldEntity.h"
#include "game/AEntityParamList.h"
#include "game/AEntityParams.h"
#include "game/ATriggerUtil.h"
#include "game/ANTEntityManager.h"
#include "toshi/T2Allocator.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TPString8.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

// One 0x50-byte entry of the waves vector. The first word holds the enemy
// type number (GetEnemyType) until the enemy is spawned, then its AEnemy
// pointer. The copy constructor is AEnemyTriggerEntry::AEnemyTriggerEntry.
class AEnemyTriggerEntry {
public:
    AEnemyTriggerEntry()
        : m_iEnemy(-1)
        , m_vPosition(TVector4::VEC_ZERO)
        , m_qRotation(g_oIdentityQuat)
        , m_ucUnk30(1)
        , m_ucUnk31(1)
        , m_ucPickup(2)
        , m_pTarget(TNULL)
        , m_iState(0)
        , m_pNextWaypoint(TNULL)
    {
    }

    TINT m_iEnemy; // 0x00: enemy type number, then the spawned AEnemy
    TVector4 m_vPosition __attribute__((aligned(16))); // 0x10
    TQuaternion m_qRotation; // 0x20
    TINT8 m_ucUnk30; // 0x30
    TINT8 m_ucUnk31; // 0x31
    TINT8 m_ucPickup; // 0x32
    TPString8 m_strTargetName; // 0x34
    ANTWorldEntity *m_pTarget; // 0x38: entity pointer, or type number when m_strTargetName gives an id
    TINT m_iState; // 0x3C: state (1 requested, 2 alive, 3 dead, 4 failed)
    void *m_pNextWaypoint; // 0x40: name, then the entity it names
};

typedef T2DynamicVector<AEnemyTriggerEntry> AEnemyTriggerWaveVector;

class AEnemyTriggerPair {
public:
    AEnemy *m_pEnemy; // 0x0
    AEnemyTriggerEntry *m_pWave; // 0x4
};

// A world entity that spawns enemy waves from its properties. Its main
// vtable is lbl_8005E058: vtdiff against ANTWorldEntity gives the overrides
// of slots 1, 11, 34, 35 and 43. The later base ATriggerUtil is at 0xD0.
class AEnemyTrigger : public ANTWorldEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    AEnemyTrigger();
    virtual ~AEnemyTrigger();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void PostCreate(); // slot 35
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    void UpdateSpawning(TFLOAT a_fDeltaTime);
    void SpawnEnemy(AEnemyTriggerPair *a_pPair, AEnemyTriggerEntry *a_pWave);
    void RemoveEnemy(AEnemy *a_pEnemy);
    void ReserveEnemies();

    TUINT8 m_aUnkD8[8]; // 0xD8
    AEnemyTriggerWaveVector m_oWaves; // 0xE0
    TBOOL m_bTriggerOnce; // 0xF8
    TPString8 m_strStopper; // 0xFC
    TINT m_iTriggerState; // 0x100
    TINT m_iEnemyWavesCount; // 0x104
    TINT m_iWavesTriggered; // 0x108
    TINT m_iTriggered; // 0x10C
    TINT m_iNumEntries; // 0x110
    TFLOAT m_fSpawnTime; // 0x114
    TINT m_iSpawnedInWave; // 0x118
    TINT m_iCurrentWave; // 0x11C
    T2Array<AEnemyTriggerPair, 20> m_aPairs; // 0x120
    const char *m_szNextWaypoint; // 0x1C0
    TUINT8 m_aUnk1C4[0xC]; // 0x1C4
};

#endif
