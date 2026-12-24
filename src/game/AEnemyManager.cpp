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
extern TTRB *lbl_80195B78 __asm__("lbl_80195B78");

extern void *lbl_80195B7C __asm__("lbl_80195B7C");

extern const TCHAR *lbl_80195B80 __asm__("lbl_80195B80");

extern TTRB *lbl_80195B30 __asm__("lbl_80195B30");

extern void *lbl_80195B34 __asm__("lbl_80195B34");

extern const TCHAR *lbl_80195B38 __asm__("lbl_80195B38");

extern TTRB *lbl_80195B24 __asm__("lbl_80195B24");

extern void *lbl_80195B28 __asm__("lbl_80195B28");

extern const TCHAR *lbl_80195B2C __asm__("lbl_80195B2C");

extern TTRB *lbl_80195B60 __asm__("lbl_80195B60");

extern void *lbl_80195B64 __asm__("lbl_80195B64");

extern const TCHAR *lbl_80195B68 __asm__("lbl_80195B68");

extern TTRB *lbl_80195B48 __asm__("lbl_80195B48");

extern void *lbl_80195B4C __asm__("lbl_80195B4C");

extern const TCHAR *lbl_80195B50 __asm__("lbl_80195B50");

extern TTRB *lbl_80195B3C __asm__("lbl_80195B3C");

extern void *lbl_80195B40 __asm__("lbl_80195B40");

extern const TCHAR *lbl_80195B44 __asm__("lbl_80195B44");

extern TTRB *lbl_80195AF8 __asm__("lbl_80195AF8");

extern void *lbl_80195AFC __asm__("lbl_80195AFC");

extern const TCHAR *lbl_80195B00 __asm__("lbl_80195B00");

extern TTRB *lbl_80195B54 __asm__("lbl_80195B54");

extern void *lbl_80195B58 __asm__("lbl_80195B58");

extern const TCHAR *lbl_80195B5C __asm__("lbl_80195B5C");

extern TTRB *lbl_80195B6C __asm__("lbl_80195B6C");

extern void *lbl_80195B70 __asm__("lbl_80195B70");

extern const TCHAR *lbl_80195B74 __asm__("lbl_80195B74");

// The TRB file helpers (game/ATRBLoad.cpp).
void LoadTRB(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName) __asm__("LoadTRB__FPP4TTRBPPvPCc");

void UnloadTRB(TTRB **a_ppTRB, void **a_ppSymbol) __asm__("UnloadTRB__FPP4TTRBPPv");

AEnemyManager::AEnemyManager()
{
    m_iUnk1B4 = 0;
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
            AEnemy *pEnemy = it->m_pUnk08;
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
            pNode->m_pUnk08 = pEnemy;
            pNode->m_pUnk08->Reset(0);
            pNode->m_pUnk08->SetInHash(0);
            pNode->m_pUnk08->m_oEnemyFlags2.Set(7, TTRUE);
            ANTEntityManager::ms_pSingleton->RemoveEntity(pNode->m_pUnk08);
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
        ANTEntityManager::ms_pSingleton->AddEntity(pNode->m_pUnk08);
        m_aoOut[a_iType].PushBack(pNode);
        pEnemy = pNode->m_pUnk08;
    }

    if (pEnemy == TNULL) {
        T2DList<AEnemyManagerNode>::Iterator it = m_aoOut[a_iType].Begin(), itEnd = m_aoOut[a_iType].End();
        for (; it != itEnd; ++it) {
            AEnemyManagerNode *pNode = it;
            if (pNode->m_pUnk08->m_oEnemyFlags2.IsSet(6) && pNode->m_pUnk08->m_pTrigger != TNULL) {
                pNode->m_pUnk08->m_pTrigger->RemoveEnemy(pNode->m_pUnk08);
                pNode->Remove();
                pEnemy = pNode->m_pUnk08;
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
        pEnemy->SetFrozen(m_iUnk1B4);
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
            if (it->m_pUnk08 == a_pEnemy) {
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
    if (m_iUnk1B4 != a_iValue) {
        for (TINT i = 0; i <= 26; i++) {
            for (T2DList<AEnemyManagerNode>::Iterator it = ms_pSingleton->m_aoOut[i].Begin(); it != ms_pSingleton->m_aoOut[i].End(); ++it)
                it->m_pUnk08->SetFrozen(a_iValue);
        }
        m_iUnk1B4 = a_iValue;
    }
}

// Tells every enemy of a type out in the level to go.
void AEnemyManager::RemoveAllOfType(TINT a_iIndex)
{
    T2DList<AEnemyManagerNode> *pList = &m_aoOut[a_iIndex];
    while (!pList->IsEmpty())
        pList->Back()->m_pUnk08->NotifyRemoved();
}

void AEnemyManager::LoadEnemyData(TINT a_iUnk)
{
    LoadTRB(&lbl_80195B78, &lbl_80195B7C, lbl_80195B80);
    LoadTRB(&lbl_80195B30, &lbl_80195B34, lbl_80195B38);
    LoadTRB(&lbl_80195B24, &lbl_80195B28, lbl_80195B2C);
    LoadTRB(&lbl_80195B60, &lbl_80195B64, lbl_80195B68);
    LoadTRB(&lbl_80195B48, &lbl_80195B4C, lbl_80195B50);
    LoadTRB(&lbl_80195B3C, &lbl_80195B40, lbl_80195B44);
    LoadTRB(&lbl_80195AF8, &lbl_80195AFC, lbl_80195B00);
    LoadTRB(&lbl_80195B54, &lbl_80195B58, lbl_80195B5C);
    LoadTRB(&lbl_80195B6C, &lbl_80195B70, lbl_80195B74);
}

void AEnemyManager::UnloadEnemyData(TINT a_iUnk)
{
    UnloadTRB(&lbl_80195B78, &lbl_80195B7C);
    UnloadTRB(&lbl_80195B30, &lbl_80195B34);
    UnloadTRB(&lbl_80195B24, &lbl_80195B28);
    UnloadTRB(&lbl_80195B60, &lbl_80195B64);
    UnloadTRB(&lbl_80195B48, &lbl_80195B4C);
    UnloadTRB(&lbl_80195B3C, &lbl_80195B40);
    UnloadTRB(&lbl_80195AF8, &lbl_80195AFC);
    UnloadTRB(&lbl_80195B54, &lbl_80195B58);
    UnloadTRB(&lbl_80195B6C, &lbl_80195B70);
}

ANTWorldEntity *AEnemyManager::FindWaitingEnemy(TINT a_iId)
{
    ANTWorldEntity *pFound = TNULL;
    for (TINT i = 0; i <= 26; i++) {
        for (T2DList<AEnemyManagerNode>::Iterator it = m_aoWaiting[i].Begin(), itEnd = m_aoWaiting[i].End(); it != itEnd; ++it) {
            ANTWorldEntity &rEntity = *it->m_pUnk08;
            if (rEntity.m_iEntityId == a_iId) {
                pFound = it->m_pUnk08;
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
            if (it->m_pUnk08->GetActorName()->CompareNoCase(a_rName, -1) == 0) {
                pFound = it->m_pUnk08;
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
static TSTRIPPED const TCHAR *Unk7F0C3DA8_StrippedName() { return "centreway"; }
static TSTRIPPED TFLOAT Unk7F0C3DA8_StrippedConstants(TINT a_iIndex)
{
    if (a_iIndex == 0)
        return -2.0f;
    if (a_iIndex == 1)
        return -5.0f;
    return 1.0f;
}
