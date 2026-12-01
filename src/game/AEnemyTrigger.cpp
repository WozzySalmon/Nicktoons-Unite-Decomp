// Unit 0x7F0C7748-0x7F0C877C (was game/Unk7F0C7748.cpp): AEnemyTrigger
// (include/game/AEnemyTrigger.h). A world entity that spawns enemy waves.

#include <new>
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
extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");

static TPString8Static s_strAEnemyTrigger = "AEnemyTrigger";

TClass *AEnemyTrigger::GetClass() const { return &ms_oClass; }
TObject *AEnemyTrigger::CreateTObject() { return new AEnemyTrigger(); }
TObject *AEnemyTrigger::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AEnemyTrigger(); }
void AEnemyTrigger::InitialiseClass() {}
void AEnemyTrigger::DeinitialiseClass() {}
TClass AEnemyTrigger::ms_oClass("AEnemyTrigger", &ANTWorldEntity::ms_oClass, AEnemyTrigger::CreateTObject,
                                AEnemyTrigger::CreateTObjectInPlace, AEnemyTrigger::InitialiseClass,
                                AEnemyTrigger::DeinitialiseClass, 0x10000, sizeof(AEnemyTrigger), 16);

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
    TUnk7F0C7D64Pair *pPair = m_aPairs;
    for (TINT i = 0; i < 20; i++) {
        pPair->m_pEnemy = TNULL;
        pPair->m_pWave = TNULL;
        pPair++;
    }
    m_szUnk1C0 = 0;
    m_ucUnkB8 |= 0x40;
}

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
        TUnk7F0C7D64Pair *pPair;
        for (TINT i = 0; i < 20; i++) {
            pPair = &m_aPairs[i];
            if (pPair->m_pEnemy != TNULL) {
                if (pPair->m_pEnemy->Unk7F0C0800() != 1) {
                    pPair->m_pWave->m_iUnk3C = 2;
                    TUnk80195AE0::ms_pSingleton->Unk7F0C4630(m_aPairs[i].m_pEnemy);
                    m_aPairs[i].m_pEnemy->m_pUnk3F0 = TNULL;
                    m_aPairs[i].m_pEnemy = TNULL;
                } else {
                    bAllDead = 0;
                }
            } else if (pPair->m_pWave != TNULL) {
                if (pPair->m_pWave->m_iUnk3C == 3) {
                    bAllDead = 0;
                } else if (pPair->m_pWave->m_iUnk3C == 4) {
                    Unk7F0C7D64(pPair, pPair->m_pWave);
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
        if (iState == 0 || iState == 4 || iState == 3 || iState == 2) {
            if (m_bUnkF8 == 0 || m_iUnk108 < m_iUnk104)
                Unk7F0C7D64((TUnk7F0C7D64Pair *)(&m_aPairs[m_iUnk11C]), pWave);
        }
        m_iUnk11C++;
        if (m_iUnk11C >= m_iUnk110) {
            m_iUnk100 = 2;
            m_iUnk11C = 0;
            m_fUnk114 = 0.01f;
            m_iUnk118 = 1;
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
            m_iUnk10C = 1;
            m_bUnkF8 = 1;
        }
    }
    if (m_iUnk100 <= 2) {
        if (m_iUnk100 < 1) {
            if (m_iUnk100 == 0)
                m_iUnk100 = 1;
        }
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
    TPString8 *pStrStopper = &m_strUnkFC;
    TBOOL *pBTriggerOnce = &m_bUnkF8;
    TINT *pIEnemyWaves = &m_iUnk104;
    const char **pszNextWaypoint = &m_szUnk1C0;
    for (iIndex = 0; iIndex < pList->m_iCount && iIndex <= 0x13; iIndex++) {
        TPString8 strUnused;
        TUnk7F069E78 *pDesc = &pList->m_pEntries[iIndex];
        const TClass *pClass = TClass::Find(pDesc->m_szClassName, &ANTWorldEntity::ms_oClass);
        if (pClass != TNULL) {
            TUnk7F0C84BC oEntry;
            oEntry.m_vUnk10 = TVector4::VEC_ZERO;
            oEntry.m_qUnk20 = lbl_8012EEC0;
            oEntry.m_ucUnk30 = 1;
            oEntry.m_ucUnk31 = 1;
            oEntry.m_ucUnk32 = 2;
            oEntry.m_iUnk00 = TUnk80195AE0::Unk7F0C877C(pClass);
            oEntry.m_qUnk20.Unk7F293890(*pDesc->m_pMatrix);
            oEntry.m_vUnk10 = *pDesc->m_pVector;

            pDesc->Unk7F069F8C(oEntry.m_strUnk34, "Target");
            pDesc->Unk7F069ED8((const char *&)oEntry.m_pUnk40, "NextWaypoint");

            if (szPickupType != TNULL) {
                Unk7F16C368(szPickupType);
                oEntry.m_ucUnk32 = (TINT8)Unk7F16C240();
            }
            m_iUnk110++;
            m_oWaves.PushBack(oEntry);
        }
    }

    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    Unk7F0C8380();
    a_pProperties->Unk7F069CC4(*pBTriggerOnce, "TriggerOnce");
    a_pProperties->Unk7F069F8C(*pStrStopper, "Stopper");
    a_pProperties->Unk7F069ED8(*pszNextWaypoint, "NextWaypoint");
    a_pProperties->Unk7F069AA8(*pIEnemyWaves, "EnemyWavesCount");
}

void AEnemyTrigger::Unk7F084654()
{
    AEnemyTriggerWaveVector *pWaves = &m_oWaves;
    for (TINT i = 0; i < pWaves->Size(); i++) {
        TUnk7F0C84BC *pWave = &(*pWaves)[i];
        if (pWave->m_pUnk40 != TNULL) {
            TPString8 str = TPString8::Create(TUnk80196050::GetTPString8Pool(), (const TCHAR *)pWave->m_pUnk40, 0);
            pWave->m_pUnk40 = ANTWorldEntity::Unk7F0835F0(str);
        }
        pWave = &(*pWaves)[i];
        void *pEntity = pWave->m_pUnk40;
        if (pEntity == TNULL && m_szUnk1C0 != 0) {
            TPString8 str = TPString8::Create(TUnk80196050::GetTPString8Pool(), m_szUnk1C0, 0);
            pEntity = ANTWorldEntity::Unk7F0835F0(str);
            if (pEntity != TNULL)
                pWave->m_pUnk40 = pEntity;
        }
        pWave = &(*pWaves)[i];
        TINT iStrLen = pWave->m_strUnk34.GetString8().m_iStrLen;
        if (iStrLen == 0) {
            pWave->m_pUnk38 = TNULL;
        } else {
            TPString8 str = TPString8::Create(TUnk80196050::GetTPString8Pool(),
                                              pWave->m_strUnk34.GetString8().m_pBuffer, 0);
            pWave->m_pUnk38 = ANTWorldEntity::Unk7F0835F0(str);
        }
    }
    m_szUnk1C0 = 0;
}

void AEnemyTrigger::Unk7F0C8380()
{
    TINT aCounts[27];
    TUtil::MemClear(aCounts, 0x6C);
    TINT *pCounts = aCounts;
    for (TINT i = 0; i < m_oWaves.Size(); i++) {
        TUnk7F0C84BC *pWave = &m_oWaves[i];
        pCounts[pWave->m_iUnk00]++;
    }
    ANTEntityManager *pManager = ANTEntityManager::ms_pSingleton;
    for (TINT i = 0; i < 27; i++) {
        if (*pCounts > 0)
            pManager->Unk7F08186C(i, *pCounts + 4, 0);
        pCounts++;
    }
}
