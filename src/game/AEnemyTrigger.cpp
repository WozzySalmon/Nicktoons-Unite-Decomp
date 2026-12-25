// Unit 0x7F0C7748-0x7F0C877C (was game/AEnemyTrigger.cpp): AEnemyTrigger
// (include/game/AEnemyTrigger.h). A world entity that spawns enemy waves.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AEnemyTrigger.h"
#include "game/APickupKinds.h"
#include "game/AGameplayData.h"
#include "game/ASSeqController.h"
#include "game/AEnemyManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

extern T2GlobalAllocator g_oGlobalAllocator;


static TPString8Static s_strAEnemyTrigger = "";

TDEFINE_CLASS(AEnemyTrigger, ANTWorldEntity, 0x10000, 16);

AEnemyTrigger::AEnemyTrigger()
    : ATriggerUtil()
    , m_oWaves(&g_oGlobalAllocator, 0xA, 0xA)
    , m_bTriggerOnce(1)
    , m_strStopper()
    , m_iTriggerState(0)
    , m_iEnemyWavesCount(1)
    , m_iWavesTriggered(0)
    , m_iTriggered(0)
    , m_iNumEntries(0)
    , m_fSpawnTime(0.01f)
    , m_iSpawnedInWave(1)
    , m_iCurrentWave(0)
{
    AEnemyTriggerPair *pPair = m_aPairs.GetArray();
    for (TINT i = 0; i < 20; i++) {
        pPair->m_pEnemy = TNULL;
        pPair->m_pWave = TNULL;
        pPair++;
    }
    m_szNextWaypoint = 0;
    m_ucEntityBits |= 0x40;
}

AEnemyTrigger::~AEnemyTrigger()
{
    m_oWaves.Clear();
}

void AEnemyTrigger::Tick(TFLOAT a_fDeltaTime)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() != 0)
        return;

    TINT iState = m_iTriggerState;
    if (iState == 1) {
        if (m_iTriggered == 0)
            UpdateSpawning(a_fDeltaTime);
    } else if (iState == 2) {
        TBOOL bAllDead = 1;
        for (TINT i = 0; i < 20; i++) {
            if (m_aPairs[i].m_pEnemy != TNULL) {
                if (m_aPairs[i].m_pEnemy->IsSpawned() != 1) {
                    m_aPairs[i].m_pWave->m_iState = 2;
                    AEnemyManager::ms_pSingleton->ReturnEnemy(m_aPairs[i].m_pEnemy);
                    m_aPairs[i].m_pEnemy->m_pTrigger = TNULL;
                    m_aPairs[i].m_pEnemy = TNULL;
                } else {
                    bAllDead = 0;
                }
            } else if (m_aPairs[i].m_pWave != TNULL) {
                if (m_aPairs[i].m_pWave->m_iState == 3) {
                    bAllDead = 0;
                } else if (m_aPairs[i].m_pWave->m_iState == 4) {
                    SpawnEnemy(&m_aPairs[i], m_aPairs[i].m_pWave);
                    bAllDead = 0;
                }
            }
        }
        if (bAllDead == 1) {
            m_iTriggerState = 0;
            m_iWavesTriggered++;
            if (m_iWavesTriggered < m_iEnemyWavesCount) {
                m_iTriggerState = 1;
            } else if (m_bTriggerOnce == 1) {
                m_iTriggerState = 3;
                ATriggerUtil::TriggerAllTargets(this);
            }
        }
    }
    ANTWorldEntity::Tick(a_fDeltaTime);
}

void AEnemyTrigger::UpdateSpawning(TFLOAT a_fDeltaTime)
{
    TFLOAT fTime = m_fSpawnTime - a_fDeltaTime;
    m_fSpawnTime = fTime;
    if (fTime <= 0.0f) {
        TINT iCount = m_iSpawnedInWave;
        TFLOAT fDenom = (TFLOAT)(double)iCount;
        m_fSpawnTime = AGameplayData::ms_pSingleton->m_pGeneral->m_fEnemySpawnTime / fDenom;
        m_iSpawnedInWave = iCount + 1;
        AEnemyTriggerEntry *pWave = &m_oWaves[m_iCurrentWave];
        TINT iState = pWave->m_iState;
        if (iState == 0 || iState == 4 || iState == 3 ||
            (iState == 2 && (m_bTriggerOnce == 0 || m_iWavesTriggered < m_iEnemyWavesCount))) {
            SpawnEnemy(&m_aPairs[m_iCurrentWave], pWave);
        }
        m_iCurrentWave++;
        if (m_iCurrentWave >= m_iNumEntries) {
            m_iTriggerState = 2;
            m_fSpawnTime = 0.01f;
            m_iSpawnedInWave = 1;
            m_iCurrentWave = 0;
        }
    }
}

void AEnemyTrigger::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (a_pActivator != TNULL) {
        const TString8 &strSelf = m_strStopper.GetString8();
        TINT iCompare;
        {
            TPString8 strOther(a_pActivator->m_strEntityName);
            iCompare = strSelf.CompareNoCase(strOther.GetString8().m_pBuffer, -1);
        }
        if (iCompare == 0) {
            m_bTriggerOnce = 1;
            m_iTriggered = 1;
        }
    }
    // A switch over the four states: its decision tree (> 2, >= 1, == 0)
    // stays only with a third case node above 2 whose body differs from
    // the 1-2 range's when the switch is expanded (here the return), so the
    // jump optimiser can't fold it into one == 0 test.
    switch (m_iTriggerState) {
    case 0:
        m_iTriggerState = 1;
        break;
    case 1:
    case 2:
        break;
    case 3:
        return;
    }
}

void AEnemyTrigger::SpawnEnemy(AEnemyTriggerPair *a_pPair, AEnemyTriggerEntry *a_pWave)
{
    AEnemy *pEnemy = AEnemyManager::ms_pSingleton->SpawnEnemy(
        a_pWave->m_iEnemy, a_pWave->m_vPosition, a_pWave->m_qRotation,
        a_pWave->m_ucUnk30, a_pWave->m_ucUnk31, a_pWave->m_pNextWaypoint,
        a_pWave->m_ucPickup, a_pWave->m_pTarget, 1);
    AEnemyTriggerPair *pPair = a_pPair;
    pPair->m_pEnemy = pEnemy;
    if (pPair->m_pWave == TNULL)
        pPair->m_pWave = a_pWave;
    if (pPair->m_pEnemy != TNULL) {
        pPair->m_pWave->m_iState = 1;
        pPair->m_pEnemy->m_pTrigger = this;
    } else {
        pPair->m_pWave->m_iState = 4;
    }
}

void AEnemyTrigger::RemoveEnemy(AEnemy *a_pEnemy)
{
    for (TINT i = 0; i < 20; i++) {
        if (m_aPairs[i].m_pEnemy == a_pEnemy) {
            m_aPairs[i].m_pWave->m_iState = 3;
            AEnemyManager::ms_pSingleton->ReturnEnemy(m_aPairs[i].m_pEnemy);
            m_aPairs[i].m_pEnemy->m_pTrigger = TNULL;
            m_aPairs[i].m_pEnemy = TNULL;
            return;
        }
    }
}

void AEnemyTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    ATriggerUtil::ProcessParams(a_pProperties);
    AEntityParamList *pList = a_pProperties->GetList();
    if (pList == TNULL)
        return;

    const char *szPickupType = 0;
    a_pProperties->GetString(szPickupType, "PickupType");

    TINT iIndex;
    for (iIndex = 0; iIndex < pList->m_iCount && iIndex <= 0x13; iIndex++) {
        AEntityParams *pDesc = &pList->m_pEntries[iIndex];
        TPString8 strUnused(TNULL);
        const TClass *pClass = TClass::Find(pDesc->m_szClassName, &ANTWorldEntity::ms_oClass);
        if (pClass == TNULL)
            continue;

        AEnemyTriggerEntry oEntry;
        oEntry.m_iEnemy = GetEnemyType(pClass);
        TMatrix44::MatToQuat(oEntry.m_qRotation, *pDesc->m_pMatrix);
        oEntry.m_vPosition = *pDesc->m_pVector;
        oEntry.m_ucUnk30 = 1;
        oEntry.m_ucUnk31 = 1;

        pDesc->GetString(oEntry.m_strTargetName, "Target");
        pDesc->GetString((const char *&)oEntry.m_pNextWaypoint, "NextWaypoint");

        if (szPickupType != TNULL) {
            oEntry.m_ucPickup = (TINT8)PickRandomPickup(GetPickupKind(szPickupType));
        }
        m_iNumEntries++;
        m_oWaves.PushBack(oEntry);
    }

    ANTWorldEntity::ProcessParams(a_pProperties);
    ReserveEnemies();
    a_pProperties->GetIntAsBool(m_bTriggerOnce, "TriggerOnce");
    a_pProperties->GetString(m_strStopper, "Stopper");
    a_pProperties->GetString(m_szNextWaypoint, "NextWaypoint");
    a_pProperties->GetInt(m_iEnemyWavesCount, "EnemyWavesCount");
}

void AEnemyTrigger::PostCreate()
{
    for (TINT i = 0; i < m_oWaves.Size(); i++) {
        // The wave's name, then the entity it names.
        if (m_oWaves.Data()[i].m_pNextWaypoint != TNULL)
            m_oWaves.Data()[i].m_pNextWaypoint = ANTWorldEntity::FindEntity(
                TPString8::Create(TStringPools::GetTPString8Pool(), (const TCHAR *)m_oWaves.Data()[i].m_pNextWaypoint, 0));
        void *pEntity = m_oWaves.Data()[i].m_pNextWaypoint;
        if (pEntity == TNULL && m_szNextWaypoint != 0) {
            ANTWorldEntity *pFound =
                ANTWorldEntity::FindEntity(TPString8::Create(TStringPools::GetTPString8Pool(), m_szNextWaypoint, 0));
            if (pFound != TNULL)
                m_oWaves.Data()[i].m_pNextWaypoint = pFound;
        }
        if (!((const TString8 *)m_oWaves.Data()[i].m_strTargetName)->IsEmpty())
            m_oWaves.Data()[i].m_pTarget = ANTWorldEntity::FindEntity(TPString8::Create(
                TStringPools::GetTPString8Pool(), ((const TString8 *)m_oWaves.Data()[i].m_strTargetName)->m_pBuffer, 0));
        else
            m_oWaves.Data()[i].m_pTarget = TNULL;
    }
    m_szNextWaypoint = 0;
}

// How many enemies of each type the waves hold: cleared when it is made (the
// original clears it through its own pointer). The name is a guess.
struct AEnemyTypeCounts {
    AEnemyTypeCounts() { TUtil::MemClear(m_aCounts, sizeof(m_aCounts)); }
    TINT &operator[](TINT a_iType) { return m_aCounts[a_iType]; }

    TINT m_aCounts[27];
};

void AEnemyTrigger::ReserveEnemies()
{
    AEnemyTypeCounts oCounts;
    for (TINT i = 0; i < m_oWaves.Size(); i++)
        oCounts[m_oWaves.At(i).m_iEnemy]++;

    ANTEntityManager *pManager = ANTEntityManager::ms_pSingleton;
    for (TINT i = 0; i < 27; i++) {
        TINT iCount = oCounts[i];
        if (iCount > 0)
            pManager->ReserveEnemyType(i, iCount + 4, 0);
    }
}
