// Unit 0x7F0C7748-0x7F0C877C (was game/Unk7F0C7748.cpp): AEnemyTrigger
// (include/game/AEnemyTrigger.h). A world entity that spawns enemy waves.
#include <new>
#include "toshi/TRenderName.h"
#include "game/AEnemyTrigger.h"
#include "game/TUnk7F16C240.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195F00.h"
#include "game/TUnk80195AE0.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

extern T2GlobalAllocator lbl_80197624;


static TPString8Static s_strAEnemyTrigger = "";

TDEFINE_CLASS(AEnemyTrigger, ANTWorldEntity, 0x10000, 16);

template <>
void T2DynamicVector<TUnk7F0C84BC>::PushBack(const TUnk7F0C84BC &a_rEntry)
{
    Grow(1, sizeof(TUnk7F0C84BC));
    TUnk7F0C84BC *pEntry = (TUnk7F0C84BC *)(m_iNumElements * sizeof(TUnk7F0C84BC) + (TUINT)m_poElements);
    if (pEntry != TNULL)
        new (pEntry) TUnk7F0C84BC(a_rEntry);
    m_iNumElements++;
}

AEnemyTrigger::AEnemyTrigger()
    : TUnk7F13ED24()
    , m_oWaves(&lbl_80197624, 0xA, 0xA)
    , m_bUnkF8(1)
    , m_strUnkFC()
    , m_iUnk100(0)
    , m_iUnk104(1)
    , m_iUnk108(0)
    , m_iUnk10C(0)
    , m_iUnk110(0)
    , m_fUnk114(0.01f)
    , m_iUnk118(1)
    , m_iUnk11C(0)
{
    TUnk7F0C7D64Pair *pPair = m_aPairs.GetArray();
    for (TINT i = 0; i < 20; i++) {
        pPair->m_pEnemy = TNULL;
        pPair->m_pWave = TNULL;
        pPair++;
    }
    m_szUnk1C0 = 0;
    m_ucUnkB8 |= 0x40;
}

AEnemyTrigger::~AEnemyTrigger()
{
    m_oWaves.Clear();
}

void AEnemyTrigger::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() != 0)
        return;

    TINT iState = m_iUnk100;
    if (iState == 1) {
        if (m_iUnk10C == 0)
            Unk7F0C7B2C(a_fDeltaTime);
    } else if (iState == 2) {
        TBOOL bAllDead = 1;
        for (TINT i = 0; i < 20; i++) {
            if (m_aPairs[i].m_pEnemy != TNULL) {
                if (m_aPairs[i].m_pEnemy->Unk7F0C0800() != 1) {
                    m_aPairs[i].m_pWave->m_iUnk3C = 2;
                    TUnk80195AE0::ms_pSingleton->Unk7F0C4630(m_aPairs[i].m_pEnemy);
                    m_aPairs[i].m_pEnemy->m_pUnk3F0 = TNULL;
                    m_aPairs[i].m_pEnemy = TNULL;
                } else {
                    bAllDead = 0;
                }
            } else if (m_aPairs[i].m_pWave != TNULL) {
                if (m_aPairs[i].m_pWave->m_iUnk3C == 3) {
                    bAllDead = 0;
                } else if (m_aPairs[i].m_pWave->m_iUnk3C == 4) {
                    Unk7F0C7D64(&m_aPairs[i], m_aPairs[i].m_pWave);
                    bAllDead = 0;
                }
            }
        }
        if (bAllDead == 1) {
            m_iUnk100 = 0;
            m_iUnk108++;
            if (m_iUnk108 < m_iUnk104) {
                m_iUnk100 = 1;
            } else if (m_bUnkF8 == 1) {
                m_iUnk100 = 3;
                TUnk7F13ED24::Unk7F13F230(this);
            }
        }
    }
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
}

void AEnemyTrigger::Unk7F0C7B2C(TFLOAT a_fDeltaTime)
{
    TFLOAT fTime = m_fUnk114 - a_fDeltaTime;
    m_fUnk114 = fTime;
    if (!(fTime > 0.0f)) {
        TINT iCount = m_iUnk118;
        TFLOAT fDenom = (TFLOAT)(double)iCount;
        m_fUnk114 = TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk04 / fDenom;
        m_iUnk118 = iCount + 1;
        TUnk7F0C84BC *pWave = &m_oWaves[m_iUnk11C];
        TINT iState = pWave->m_iUnk3C;
        if (iState == 0 || iState == 4 || iState == 3 ||
            (iState == 2 && (m_bUnkF8 == 0 || m_iUnk108 < m_iUnk104))) {
            Unk7F0C7D64(&m_aPairs[m_iUnk11C], pWave);
        }
        m_iUnk11C++;
        if (m_iUnk11C >= m_iUnk110) {
            m_iUnk100 = 2;
            m_fUnk114 = 0.01f;
            m_iUnk118 = 1;
            m_iUnk11C = 0;
        }
    }
}

void AEnemyTrigger::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (a_pUnk != TNULL) {
        const TString8 &strSelf = m_strUnkFC.GetString8();
        TINT iCompare;
        {
            TPString8 strOther(a_pUnk->m_strUnkB4);
            iCompare = strSelf.CompareNoCase(strOther.GetString8().m_pBuffer, -1);
        }
        if (iCompare == 0) {
            m_bUnkF8 = 1;
            m_iUnk10C = 1;
        }
    }
    // A switch over the four states: its decision tree (> 2, >= 1, == 0)
    // stays only with a third case node above 2 whose body differs from
    // the 1-2 range's when the switch is expanded (here the return), so the
    // jump optimiser can't fold it into one == 0 test.
    switch (m_iUnk100) {
    case 0:
        m_iUnk100 = 1;
        break;
    case 1:
    case 2:
        break;
    case 3:
        return;
    }
}

void AEnemyTrigger::Unk7F0C7D64(TUnk7F0C7D64Pair *a_pPair, TUnk7F0C84BC *a_pWave)
{
    AEnemy *pEnemy = (AEnemy *)TUnk80195AE0::ms_pSingleton->Unk7F0C4380(
        a_pWave->m_iUnk00, a_pWave->m_vUnk10, a_pWave->m_qUnk20,
        a_pWave->m_ucUnk30, a_pWave->m_ucUnk31, a_pWave->m_pUnk40,
        a_pWave->m_ucUnk32, a_pWave->m_pUnk38, 1);
    TUnk7F0C7D64Pair *pPair = a_pPair;
    pPair->m_pEnemy = pEnemy;
    if (pPair->m_pWave == TNULL)
        pPair->m_pWave = a_pWave;
    if (pPair->m_pEnemy != TNULL) {
        pPair->m_pWave->m_iUnk3C = 1;
        pPair->m_pEnemy->m_pUnk3F0 = this;
    } else {
        pPair->m_pWave->m_iUnk3C = 4;
    }
}

void AEnemyTrigger::Unk7F0C7E1C(AEnemy *a_pEnemy)
{
    for (TINT i = 0; i < 20; i++) {
        if (m_aPairs[i].m_pEnemy == a_pEnemy) {
            m_aPairs[i].m_pWave->m_iUnk3C = 3;
            TUnk80195AE0::ms_pSingleton->Unk7F0C4630(m_aPairs[i].m_pEnemy);
            m_aPairs[i].m_pEnemy->m_pUnk3F0 = TNULL;
            m_aPairs[i].m_pEnemy = TNULL;
            return;
        }
    }
}

void AEnemyTrigger::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    TUnk7F13ED24::Unk7F0828CC(a_pProperties);
    TUnk7F069A64List *pList = a_pProperties->Unk7F069A64();
    if (pList == TNULL)
        return;

    const char *szPickupType = 0;
    a_pProperties->Unk7F069ED8(szPickupType, "PickupType");

    TINT iIndex;
    for (iIndex = 0; iIndex < pList->m_iCount && iIndex <= 0x13; iIndex++) {
        TUnk7F069E78 *pDesc = &pList->m_pEntries[iIndex];
        TPString8 strUnused(TNULL);
        const TClass *pClass = TClass::Find(pDesc->m_szClassName, &ANTWorldEntity::ms_oClass);
        if (pClass == TNULL)
            continue;

        TUnk7F0C84BC oEntry;
        oEntry.m_iUnk00 = Unk7F0C877C(pClass);
        oEntry.m_qUnk20.Unk7F293890(*pDesc->m_pMatrix);
        oEntry.m_vUnk10 = *pDesc->m_pVector;
        oEntry.m_ucUnk30 = 1;
        oEntry.m_ucUnk31 = 1;

        pDesc->Unk7F069F8C(oEntry.m_strUnk34, "Target");
        pDesc->Unk7F069ED8((const char *&)oEntry.m_pUnk40, "NextWaypoint");

        if (szPickupType != TNULL) {
            oEntry.m_ucUnk32 = (TINT8)Unk7F16C240(Unk7F16C368(szPickupType));
        }
        m_iUnk110++;
        m_oWaves.PushBack(oEntry);
    }

    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    Unk7F0C8380();
    a_pProperties->Unk7F069CC4(m_bUnkF8, "TriggerOnce");
    a_pProperties->Unk7F069F8C(m_strUnkFC, "Stopper");
    a_pProperties->Unk7F069ED8(m_szUnk1C0, "NextWaypoint");
    a_pProperties->Unk7F069AA8(m_iUnk104, "EnemyWavesCount");
}

void AEnemyTrigger::Unk7F084654()
{
    for (TINT i = 0; i < m_oWaves.Size(); i++) {
        // The wave's name, then the entity it names.
        if (m_oWaves.Data()[i].m_pUnk40 != TNULL)
            m_oWaves.Data()[i].m_pUnk40 = ANTWorldEntity::Unk7F0835F0(
                TPString8::Create(TUnk80196050::GetTPString8Pool(), (const TCHAR *)m_oWaves.Data()[i].m_pUnk40, 0));
        void *pEntity = m_oWaves.Data()[i].m_pUnk40;
        if (pEntity == TNULL && m_szUnk1C0 != 0) {
            ANTWorldEntity *pFound =
                ANTWorldEntity::Unk7F0835F0(TPString8::Create(TUnk80196050::GetTPString8Pool(), m_szUnk1C0, 0));
            if (pFound != TNULL)
                m_oWaves.Data()[i].m_pUnk40 = pFound;
        }
        if (!((const TString8 *)m_oWaves.Data()[i].m_strUnk34)->IsEmpty())
            m_oWaves.Data()[i].m_pUnk38 = ANTWorldEntity::Unk7F0835F0(TPString8::Create(
                TUnk80196050::GetTPString8Pool(), ((const TString8 *)m_oWaves.Data()[i].m_strUnk34)->m_pBuffer, 0));
        else
            m_oWaves.Data()[i].m_pUnk38 = TNULL;
    }
    m_szUnk1C0 = 0;
}

// How many enemies of each type the waves hold: cleared when it is made (the
// original clears it through its own pointer). The name is a guess.
struct AEnemyTypeCounts {
    AEnemyTypeCounts() { TUtil::MemClear(m_aCounts, sizeof(m_aCounts)); }
    TINT &operator[](TINT a_iType) { return m_aCounts[a_iType]; }

    TINT m_aCounts[27];
};

void AEnemyTrigger::Unk7F0C8380()
{
    AEnemyTypeCounts oCounts;
    for (TINT i = 0; i < m_oWaves.Size(); i++)
        oCounts[m_oWaves.At(i).m_iUnk00]++;

    ANTEntityManager *pManager = ANTEntityManager::ms_pSingleton;
    for (TINT i = 0; i < 27; i++) {
        TINT iCount = oCounts[i];
        if (iCount > 0)
            pManager->Unk7F08186C(i, iCount + 4, 0);
    }
}

// Not linked: the original has this between the vector's Clear and PushBack,
// so it is the compiler's own copy constructor and PushBack the header's. That
// gives the original's code and order here only with the string copied through
// its TRef (`m_oRef(a_rOther.m_oRef)` in TPString8's copy constructor), which
// seven matched functions elsewhere don't have.
TUnk7F0C84BC::TUnk7F0C84BC(const TUnk7F0C84BC &a_rOther)
    : m_iUnk00(a_rOther.m_iUnk00)
    , m_vUnk10(a_rOther.m_vUnk10)
    , m_qUnk20(a_rOther.m_qUnk20)
    , m_ucUnk30(a_rOther.m_ucUnk30)
    , m_ucUnk31(a_rOther.m_ucUnk31)
    , m_ucUnk32(a_rOther.m_ucUnk32)
    , m_strUnk34(a_rOther.m_strUnk34)
    , m_pUnk38(a_rOther.m_pUnk38)
    , m_iUnk3C(a_rOther.m_iUnk3C)
    , m_pUnk40(a_rOther.m_pUnk40)
{
}
