// Unit 0x7F0C3DA8-0x7F0C4D80: the enemy pool AEnemyManager
// (include/game/AEnemyManager.h) and the list functions it uses (T2DList<> copies,
// include/toshi/T2DList.h). The old game/AEnemyManager.cpp also held the knock
// animations (game/AHitAnimations.cpp); each has its own "bad_alloc" in .rodata.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AEnemyManager.h"
#include "game/AEnemy.h"
#include "game/AEnemyTrigger.h"
#include "game/ANTEntityManager.h"
#include "game/ASpawnedEnemyView.h"
#include "game/AToyPool.h"
#include "game/ASpawnRingManager.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/ASyndicateGrunt.h"
#include "game/ASyndicateGruntMelee.h"
#include "game/ASyndicateGruntBomber.h"
#include "game/ASyndicateGruntW.h"
#include "game/ASyndicateGruntUWMelee.h"
#include "game/ASyndicateGruntUWBomber.h"
#include "game/ADoomsdayTrooper.h"
#include "game/ADoomsdayTrooperUW.h"
#include "game/ADoomsdayTrooperShielded.h"
#include "game/ADoomsdayTrooperShieldedUW.h"
#include "game/AGhostPirate.h"
#include "game/AGiantClam.h"
#include "game/APhaseSoldier.h"
#include "game/AGoddardISD.h"
#include "game/AGhostGuard.h"
#include "game/AGhostGeneric.h"
#include "game/AGhostRat.h"
#include "game/AVlad.h"
#include "game/AWalker.h"
#include "game/AMiniFleabot.h"
#include "game/AFleabotBoss.h"
#include "game/APlankton.h"
#include "game/ACrocker.h"
#include "game/ACalamitous.h"
#include "game/AJackFenton.h"
#include "game/APopper.h"
#include "toshi/TTRB.h"
#include "toshi/TUtil.h"
#include "toshi/TString8.h"
#include "game/APlayerBehaviour.h"

// The nine TRB files of the enemies (a TRB, its "Main" symbol and the file's
// name for each), in the original's .sdata.
extern TTRB *g_pGruntDataTRB __asm__("g_pGruntDataTRB");

extern void *g_pvGruntData __asm__("g_pGruntData");

extern const TCHAR *g_szGruntDataFile __asm__("g_szGruntDataFile");

extern TTRB *g_pGhostPirateDataTRB __asm__("g_pGhostPirateDataTRB");

extern void *g_pvGhostPirateData __asm__("g_pGhostPirateData");

extern const TCHAR *g_szGhostPirateDataFile __asm__("g_szGhostPirateDataFile");

extern TTRB *g_pGhostDataTRB __asm__("g_pGhostDataTRB");

extern void *g_pvGhostData __asm__("g_pGhostData");

extern const TCHAR *g_szGhostDataFile __asm__("g_szGhostDataFile");

extern TTRB *g_pPhaseSoldierDataTRB __asm__("g_pPhaseSoldierDataTRB");

extern void *g_pvPhaseSoldierData __asm__("g_pPhaseSoldierData");

extern const TCHAR *g_szPhaseSoldierDataFile __asm__("g_szPhaseSoldierDataFile");

extern TTRB *g_pGoddardISDDataTRB __asm__("g_pGoddardISDDataTRB");

extern void *g_pvGoddardISDData __asm__("g_pGoddardISDData");

extern const TCHAR *g_szGoddardISDDataFile __asm__("g_szGoddardISDDataFile");

extern TTRB *g_pGhostRatDataTRB __asm__("g_pGhostRatDataTRB");

extern void *g_pvGhostRatData __asm__("g_pGhostRatData");

extern const TCHAR *g_szGhostRatDataFile __asm__("g_szGhostRatDataFile");

extern TTRB *g_pDoomsdayTrooperDataTRB __asm__("g_pDoomsdayTrooperDataTRB");

extern void *g_pvDoomsdayTrooperData __asm__("g_pDoomsdayTrooperData");

extern const TCHAR *g_szDoomsdayTrooperDataFile __asm__("g_szDoomsdayTrooperDataFile");

extern TTRB *g_pMiniFleabotDataTRB __asm__("g_pMiniFleabotDataTRB");

extern void *g_pvMiniFleabotData __asm__("g_pMiniFleabotData");

extern const TCHAR *g_szMiniFleabotDataFile __asm__("g_szMiniFleabotDataFile");

extern TTRB *g_pPopperDataTRB __asm__("g_pPopperDataTRB");

extern void *g_pvPopperData __asm__("g_pPopperData");

extern const TCHAR *g_szPopperDataFile __asm__("g_szPopperDataFile");

// The TRB file helpers (game/ATRBLoad.cpp).
void LoadTRB(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName) __asm__("LoadTRB__FPP4TTRBPPvPCc");

void UnloadTRB(TTRB **a_ppTRB, void **a_ppSymbol) __asm__("UnloadTRB__FPP4TTRBPPv");

AEnemyManager::AEnemyManager()
{
    m_iAllFrozen = 0;
    new AShockwaveManager();
    new AToyPool();
    LoadEnemyData(-1);
}

AEnemyManager::~AEnemyManager()
{
    for (TINT i = 0; i < 27; i++)
        m_aoOut[i].DeleteAll();

    for (TINT i = 0; i <= 26; i++) {
        T2DList<AEnemyManagerNode>::Iterator it = m_aoWaiting[i].Begin();
        T2DList<AEnemyManagerNode>::Iterator itEnd = m_aoWaiting[i].End();
        for (; it != itEnd; ++it) {
            AEnemy *pEnemy = it->m_pEnemy;
            if (pEnemy)
                delete pEnemy;
        }
        m_aoWaiting[i].DeleteAll();
    }

    UnloadEnemyData(-1);
    if (AShockwaveManager::ms_pSingleton)
        delete AShockwaveManager::ms_pSingleton;
    if (AToyPool::ms_pSingleton)
        delete AToyPool::ms_pSingleton;
    // ms_pSingleton is cleared by ~TSingleton.
}

void AEnemyManager::Update(TFLOAT a_fDeltaTime)
{
    AShockwaveManager::ms_pSingleton->Update(a_fDeltaTime);
}

// Makes a_iCount enemies of a_iKey's type and lines them up waiting.
void AEnemyManager::CreateEnemies(TINT a_iKey, TINT a_iCount)
{
    TClass *pClass = TNULL;
    switch (a_iKey) {
    case 0:
        pClass = &ASyndicateGrunt::ms_oClass;
        break;
    case 1:
        pClass = &ASyndicateGruntMelee::ms_oClass;
        break;
    case 2:
        pClass = &ASyndicateGruntBomber::ms_oClass;
        break;
    case 3:
        pClass = &ASyndicateGruntW::ms_oClass;
        break;
    case 4:
        pClass = &ASyndicateGruntUWMelee::ms_oClass;
        break;
    case 5:
        pClass = &ASyndicateGruntUWBomber::ms_oClass;
        break;
    case 6:
        pClass = &ADoomsdayTrooper::ms_oClass;
        break;
    case 7:
        pClass = &ADoomsdayTrooperUW::ms_oClass;
        break;
    case 8:
        pClass = &ADoomsdayTrooperShielded::ms_oClass;
        break;
    case 9:
        pClass = &ADoomsdayTrooperShieldedUW::ms_oClass;
        break;
    case 10:
        pClass = &AGhostPirate::ms_oClass;
        break;
    case 11:
        pClass = &AGiantClam::ms_oClass;
        break;
    case 12:
        pClass = &AJellyFishHarvester::ms_oClass;
        break;
    case 13:
        pClass = &APhaseSoldier::ms_oClass;
        break;
    case 14:
        pClass = &AGoddardISD::ms_oClass;
        break;
    case 15:
        pClass = &AGhostGuard::ms_oClass;
        break;
    // Cases 16 and 25 come after the next ones in the original's code.
    case 17:
        pClass = &AVlad::ms_oClass;
        break;
    case 18:
        pClass = &AWalker::ms_oClass;
        break;
    case 19:
        pClass = &AGhostRat::ms_oClass;
        break;
    case 16:
        pClass = &AGhostGeneric::ms_oClass;
        break;
    case 20:
        pClass = &AJackFenton::ms_oClass;
        break;
    case 21:
        pClass = &AMiniFleabot::ms_oClass;
        break;
    case 22:
        pClass = &AFleabotBoss::ms_oClass;
        break;
    case 23:
        pClass = &APopper::ms_oClass;
        break;
    case 24:
        pClass = &ACrocker::ms_oClass;
        break;
    case 26:
        pClass = &ACalamitous::ms_oClass;
        break;
    case 25:
        pClass = &APlankton::ms_oClass;
        break;
    }

    if (pClass != TNULL) {
        for (TINT i = 0; i < a_iCount; i++) {
            AEnemyManagerNode *pNode = new AEnemyManagerNode;
            // The cast is made once, with its null check, before the store.
            AEnemy *pEnemy = static_cast<AEnemy *>(ANTEntityManager::ms_pSingleton->CreateEntity(pClass));
            pNode->m_pEnemy = pEnemy;
            pNode->m_pEnemy->Reset(0);
            pNode->m_pEnemy->SetInHash(0);
            pNode->m_pEnemy->m_oEnemyFlags2.Set(7, TTRUE);
            ANTEntityManager::ms_pSingleton->RemoveEntity(pNode->m_pEnemy);
            m_aoWaiting[a_iKey].PushBack(pNode);
        }
    }
}

// Spawns an enemy of a type (the first waiting one, or else the one that has
// been out the longest and can be taken from its trigger).
ASpawnedEnemyView *AEnemyManager::SpawnEnemy(TINT a_iType, const TVector4 &a_rVec, const TQuaternion &a_rQuat,
                                        TINT a_iUnk30, TINT a_iUnk31, void *a_pUnk40, TINT a_iUnk32,
                                        void *a_pUnk38, TINT a_iUnk)
{
    AEnemy *pEnemy = TNULL;
    if (!m_aoWaiting[a_iType].IsEmpty()) {
        AEnemyManagerNode *pNode = m_aoWaiting[a_iType].PopBack();
        ANTEntityManager::ms_pSingleton->AddEntity(pNode->m_pEnemy);
        m_aoOut[a_iType].PushBack(pNode);
        pEnemy = pNode->m_pEnemy;
    }

    if (pEnemy == TNULL) {
        T2DList<AEnemyManagerNode>::Iterator it = m_aoOut[a_iType].Begin(), itEnd = m_aoOut[a_iType].End();
        for (; it != itEnd; ++it) {
            AEnemyManagerNode *pNode = it;
            if (pNode->m_pEnemy->m_oEnemyFlags2.IsSet(6) && pNode->m_pEnemy->m_pTrigger != TNULL) {
                pNode->m_pEnemy->m_pTrigger->RemoveEnemy(pNode->m_pEnemy);
                pNode->Remove();
                pEnemy = pNode->m_pEnemy;
                ANTEntityManager::ms_pSingleton->AddEntity(pEnemy);
                m_aoOut[a_iType].PushBack(pNode);
                break;
            }
        }
    }

    if (pEnemy != TNULL) {
        TMatrix44 oMatrix;
        oMatrix.SetFromQuaternion(a_rQuat);
        ANTEntityManager::Unk7F081A60(oMatrix);
        pEnemy->SetMatrix(oMatrix);
        pEnemy->SetPosition(a_rVec);
        pEnemy->m_iMinPickups = a_iUnk30;
        pEnemy->m_iMaxPickups = a_iUnk31;
        pEnemy->m_uiPickupKind = a_iUnk32;
        pEnemy->AddTarget(static_cast<ANTWorldEntity *>(a_pUnk38));
        if (a_pUnk40 != TNULL)
            pEnemy->m_oComponents.GetBehaviour()->SetPathNode(static_cast<ANTWorldEntity *>(a_pUnk40));
        pEnemy->Reset(1);
        pEnemy->SetInHash(1);
        pEnemy->UpdateAttachments();
        pEnemy->SetFrozen(m_iAllFrozen);
        pEnemy->SetEntityBit6();
        if (a_iUnk == 1)
            ASpawnRingManager::ms_pSingleton->Spawn(static_cast<ANTWorldEntity *>(pEnemy));
    }
    return reinterpret_cast<ASpawnedEnemyView *>(pEnemy);
}

// Takes an enemy that was out in the level back into the waiting list of its type.
void AEnemyManager::ReturnEnemy(AEnemy *a_pEnemy)
{
    AEnemyManagerNode *pFound = TNULL;
    for (TINT i = 0; i <= 26; i++) {
        // The iterators are declared before the inner loop: with them in
        // its init, ProDG drops the pFound test after the outer loop.
        T2DList<AEnemyManagerNode>::Iterator it = m_aoOut[i].Begin(), itEnd = m_aoOut[i].End();
        for (; it != itEnd; ++it) {
            if (it->m_pEnemy == a_pEnemy) {
                pFound = it;
                break;
            }
        }
        if (pFound)
            break;
    }

    if (pFound) {
        pFound->Remove();
        a_pEnemy->Reset(0);
        a_pEnemy->SetInHash(0);
        a_pEnemy->ClearEntityBit6();
        ANTEntityManager::ms_pSingleton->RemoveEntity(a_pEnemy);
        m_aoWaiting[a_pEnemy->GetEnemyType()].PushBack(pFound);
    }
}

TINT AEnemyManager::GetNumOut(TINT a_iId)
{
    return m_aoOut[a_iId].Size();
}

TINT AEnemyManager::GetNumWaiting(TINT a_iId)
{
    return m_aoWaiting[a_iId].Size();
}

// BLOCKED(header): slot 156 takes the value in the original (r4 = a_iValue);
// AEnemy.h declares it without a parameter (see header_queue.jsonl).
void AEnemyManager::SetAllFrozen(TINT a_iValue)
{
    if (m_iAllFrozen != a_iValue) {
        for (TINT i = 0; i <= 26; i++) {
            for (T2DList<AEnemyManagerNode>::Iterator it = ms_pSingleton->m_aoOut[i].Begin(); it != ms_pSingleton->m_aoOut[i].End(); ++it)
                it->m_pEnemy->SetFrozen(a_iValue);
        }
        m_iAllFrozen = a_iValue;
    }
}

// Tells every enemy of a type out in the level to go.
void AEnemyManager::RemoveAllOfType(TINT a_iIndex)
{
    T2DList<AEnemyManagerNode> *pList = &m_aoOut[a_iIndex];
    while (!pList->IsEmpty())
        pList->Back()->m_pEnemy->NotifyRemoved();
}

void AEnemyManager::LoadEnemyData(TINT a_iUnk)
{
    LoadTRB(&g_pGruntDataTRB, &g_pvGruntData, g_szGruntDataFile);
    LoadTRB(&g_pGhostPirateDataTRB, &g_pvGhostPirateData, g_szGhostPirateDataFile);
    LoadTRB(&g_pGhostDataTRB, &g_pvGhostData, g_szGhostDataFile);
    LoadTRB(&g_pPhaseSoldierDataTRB, &g_pvPhaseSoldierData, g_szPhaseSoldierDataFile);
    LoadTRB(&g_pGoddardISDDataTRB, &g_pvGoddardISDData, g_szGoddardISDDataFile);
    LoadTRB(&g_pGhostRatDataTRB, &g_pvGhostRatData, g_szGhostRatDataFile);
    LoadTRB(&g_pDoomsdayTrooperDataTRB, &g_pvDoomsdayTrooperData, g_szDoomsdayTrooperDataFile);
    LoadTRB(&g_pMiniFleabotDataTRB, &g_pvMiniFleabotData, g_szMiniFleabotDataFile);
    LoadTRB(&g_pPopperDataTRB, &g_pvPopperData, g_szPopperDataFile);
}

void AEnemyManager::UnloadEnemyData(TINT a_iUnk)
{
    UnloadTRB(&g_pGruntDataTRB, &g_pvGruntData);
    UnloadTRB(&g_pGhostPirateDataTRB, &g_pvGhostPirateData);
    UnloadTRB(&g_pGhostDataTRB, &g_pvGhostData);
    UnloadTRB(&g_pPhaseSoldierDataTRB, &g_pvPhaseSoldierData);
    UnloadTRB(&g_pGoddardISDDataTRB, &g_pvGoddardISDData);
    UnloadTRB(&g_pGhostRatDataTRB, &g_pvGhostRatData);
    UnloadTRB(&g_pDoomsdayTrooperDataTRB, &g_pvDoomsdayTrooperData);
    UnloadTRB(&g_pMiniFleabotDataTRB, &g_pvMiniFleabotData);
    UnloadTRB(&g_pPopperDataTRB, &g_pvPopperData);
}

ANTWorldEntity *AEnemyManager::FindWaitingEnemy(TINT a_iId)
{
    ANTWorldEntity *pFound = TNULL;
    for (TINT i = 0; i <= 26; i++) {
        for (T2DList<AEnemyManagerNode>::Iterator it = m_aoWaiting[i].Begin(), itEnd = m_aoWaiting[i].End(); it != itEnd; ++it) {
            ANTWorldEntity &rEntity = *it->m_pEnemy;
            if (rEntity.m_iEntityId == a_iId) {
                pFound = it->m_pEnemy;
                break;
            }
        }
        if (pFound != TNULL)
            break;
    }
    return pFound;
}

ANTWorldEntity *AEnemyManager::FindWaitingEnemy(const TString8 &a_rName)
{
    ANTWorldEntity *pFound = TNULL;
    for (TINT i = 0; i <= 26; i++) {
        for (T2DList<AEnemyManagerNode>::Iterator it = m_aoWaiting[i].Begin(), itEnd = m_aoWaiting[i].End(); it != itEnd; ++it) {
            if (it->m_pEnemy->GetActorName()->CompareNoCase(a_rName, -1) == 0) {
                pFound = it->m_pEnemy;
                break;
            }
        }
        if (pFound != TNULL)
            break;
    }
    return pFound;
}

// Inline, so it is written after the T2DList instances, as in the original.
inline AEnemyManagerNode::~AEnemyManagerNode()
{
}


// The original's .rodata ends its function data with an unread "centreway"
// and -2.0f, -5.0f, 1.0f: a function the linker removed (TSTRIPPED). These
// stand-ins give them.
static TSTRIPPED const TCHAR *AEnemyManager_StrippedName() { return "centreway"; }
static TSTRIPPED TFLOAT AEnemyManager_StrippedConstants(TINT a_iIndex)
{
    if (a_iIndex == 0)
        return -2.0f;
    if (a_iIndex == 1)
        return -5.0f;
    return 1.0f;
}
