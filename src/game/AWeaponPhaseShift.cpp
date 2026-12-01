// Unit 0x7F1948BC-0x7F1974E8: the weapon-state manager (the singleton at
// lbl_80195C40) and AWeaponPhaseShift.
#include <new>
#include "toshi/TString8.h"
#include "toshi/T2RedBlackTree.h"
#include "game/AWeaponPhaseShift.h"
#include "game/TUnk7F194E2C.h"
#include "game/TUnk80195C40.h"
#include "game/APlayerEntity.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195958.h"
#include "game/TUnk8019599C.h"
#include "game/AApplication.h"
#include "game/ADanny.h"
#include "game/TUnk7F1972ACObject.h"
#include "game/AWeaponWaterSpray.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F069E78.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"

extern TINT lbl_80197CFC __asm__("lbl_80197CFC");

TDEFINE_CLASS(AWeaponPhaseShift, AWeapon, 0x10000, 4);

// The table at lbl_8008DC58: three values for each of the sixteen weapons.
static const TINT s_aPhaseShiftValues[16][3] = {
    {0, 300, 600}, {0, 100, 150}, {0, 100, 150}, {0, 75, 150},
    {0, 100, 150}, {0, 75, 100}, {0, 100, 150}, {0, 300, 600},
    {0, 300, 600}, {0, 100, 150}, {0, 150, 250}, {0, 75, 100},
    {0, 300, 600}, {0, 75, 150}, {0, 100, 150}, {0, 100, 150},
};

static const TCHAR *s_aPhaseShiftNames[16] = {
    "VortexBlower", "ShrinkAScope", "NeutronFlare", "QuarterBackGear",
    "PocketPoofer", "ToyZapper", "SuperSizer", "SlowTime",
    "BubbleBlower", "SoakSponge", "KrabbyPattyThrower", "FoamGlovesOfDoom",
    "GhostPunch", "OverShadow", "PhaseShift", "SplitKick",
};

// ---------------------------------------------------------------- AWeaponPhaseShift

AWeaponPhaseShift::AWeaponPhaseShift()
{
    m_iUnk1C = 0;
    m_fUnk28 = 0.0f;
    m_iUnk10 = 0;
    m_fUnk14 = 0.0f;
    m_fUnk18 = 0.0f;
    m_fUnk20 = 0.0f;
    m_fUnk24 = 0.0f;
}

AWeaponPhaseShift::~AWeaponPhaseShift()
{
}

void AWeaponPhaseShift::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    APlayerEntity *pEntity = (APlayerEntity *)m_pEntity;
    if (m_fUnk14 > 0.0f && (m_fUnk14 -= a_fDeltaTime) <= 0.0f)
        pEntity->Unk7F07F678(m_iUnk10);

    if (m_iUnk10 == 1 && pEntity->m_pUnk44C == TNULL) {
        TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
        if (m_fUnk28 > 0.0f) {
            m_fUnk28 -= a_fDeltaTime;
        } else {
            m_fUnk18 += a_fDeltaTime;
            TINT iValue = pManager->Unk7F1965B0(Unk7F18BA04(), 1);
            TFLOAT fLimit = (TFLOAT)iValue;
            if (m_fUnk18 * fLimit >= 1.0f) {
                pEntity->Unk7F0A0190(-(TINT)(m_fUnk18 * fLimit));
                m_fUnk18 = 0.0f;
            }
            if (pEntity->m_iUnk2E4 + pEntity->m_iUnk2F4 <= 0) {
                m_fUnk18 = 0.0f;
                pEntity->Unk7F0803D4(0);
                pManager->Unk7F19526C(pEntity->m_pUnk318, 0);
                pEntity->Unk7F0A55FC();
                TUnk80195958::ms_pSingleton->Unk7F06E690(5);
                TUnk80195958::ms_pSingleton->Unk7F06E780();
            }
        }
        if (m_iUnk1C == 1) {
            m_fUnk24 += a_fDeltaTime;
            if (m_fUnk24 > TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk04)
                Unk7F197320(0);
            TUnk8019599CEntry *pEntry = TUnk8019599C::ms_pSingleton->m_pUnk08;
            m_fUnk20 += a_fDeltaTime;
            TFLOAT fLimit = -(TFLOAT)pEntry->m_iUnk0C;
            if (m_fUnk20 * fLimit > -1.0f) {
                pEntity->Unk7F0A0190((TINT)(m_fUnk20 * fLimit));
                m_fUnk20 = 0.0f;
            }
        }
    }
}

TINT AWeaponPhaseShift::Unk7F197134(TINT a_iMode)
{
    APlayerEntity *pEntity = (APlayerEntity *)m_pEntity;
    if (a_iMode == 0 && pEntity->Unk7F0A34A8() == 1)
        return 0;

    m_iUnk10 = a_iMode;
    m_fUnk14 = 0.25f;
    if (a_iMode == 1) {
        Unk7F19725C(1);
        Unk7F1972AC(1);
        Unk7F197320(1);
        m_fUnk18 = 0.0f;
        m_fUnk28 = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk08;
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x74, pEntity->m_vTranslation.AsVector3(), -1.0f);
    } else {
        Unk7F19725C(0);
        Unk7F1972AC(0);
        Unk7F197320(0);
        m_fUnk18 = 0.0f;
        if (Unk7F1973B8() == 1)
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x7B, pEntity->m_vTranslation.AsVector3(), -1.0f);
    }
    return 1;
}

void AWeaponPhaseShift::Unk7F19725C(TINT a_iMode)
{
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pEntity;
    if (a_iMode == 1) {
        pEntity->m_pUnk20->m_iUnk38 = 0x10;
        pEntity->m_iUnk24 = 0x50;
        return;
    }
    pEntity->m_pUnk20->m_iUnk38 = lbl_80197CF8 & ~0x10;
    pEntity->m_iUnk24 = lbl_80197CFC | 0x188;
}

void AWeaponPhaseShift::Unk7F1972AC(TINT a_iMode)
{
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pEntity;
    if (static_cast<TObject *>(pEntity)->GetClass()->IsA(&ADanny::ms_oClass) == 1)
        static_cast<ADanny *>(pEntity)->m_pUnk554->Unk7F193B7C(a_iMode);
}

void AWeaponPhaseShift::Unk7F197320(TINT a_iMode)
{
    m_iUnk1C = a_iMode;
    ANTWorldEntity *pEntity = (ANTWorldEntity *)m_pEntity;
    if (a_iMode == 1)
        pEntity->m_oComponents.m_pMotor->Unk7F0BAC00(TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk00);
    else {
        pEntity->m_oComponents.m_pMotor->Unk7F0BAC00(1.0f);
        m_fUnk20 = 0.0f;
    }
}

TBOOL AWeaponPhaseShift::Unk7F1973B8()
{
    return m_fUnk24 > TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk04;
}

void AWeaponPhaseShift::Unk7F1973D8()
{
    m_fUnk24 = 0.0f;
}

// ---------------------------------------------------------------- slot descriptors

TUnk7F1948BC::TUnk7F1948BC(TINT a_iUnk0, const TCHAR *a_szName, TINT a_iUnk10, TINT a_iUnk14, TINT a_iUnk20)
{
    m_iUnk0 = a_iUnk0;
    new (&m_oUnk4) TString8(a_szName, TNULL);
    m_iUnk20 = a_iUnk20;
    m_iUnk10 = a_iUnk10;
    m_iUnk14 = a_iUnk14;
    m_iUnk18 = 0;
    m_iUnk1C = 0;
}

// ---------------------------------------------------------------- helper classes

TUnk7F196928::TUnk7F196928(T2Allocator *a_pAllocator)
    : TUnk7F196928Base(a_pAllocator)
{
}

TUnk7F196928::~TUnk7F196928()
{
}

void TUnk7F196928::Unk7F1969A8(TINT a_iFlag)
{
    DestroyWithFlag(a_iFlag);
}

TUnk7F196928 *TUnk7F196928::Unk7F196978(TUnk7F196928 *a_pTree, T2Allocator *a_pAllocator)
{
    new (a_pTree) TUnk7F196928(a_pAllocator);
    return a_pTree;
}


T2GenericRedBlackTreeNode **TUnk7F196928::Unk7F1969C8(T2GenericRedBlackTreeNode **a_ppOut, TUnk7F196928 *a_pTree)
{
    *a_ppOut = a_pTree->GetFirstNode();
    return a_ppOut;
}

T2GenericRedBlackTreeNode **TUnk7F196928::Unk7F196A00(T2GenericRedBlackTreeNode **a_ppOut, TUnk7F196928 *a_pTree)
{
    *a_ppOut = &a_pTree->m_oRoot;
    return a_ppOut;
}

T2GenericRedBlackTreeNode *TUnk7F196928::Unk7F196A0C(T2GenericRedBlackTreeNode **a_ppNode, T2GenericRedBlackTreeNode **a_ppEnd)
{
    T2GenericRedBlackTreeNode *pNode = *a_ppNode;
    while (pNode != *a_ppEnd) {
        pNode = GetSuccessorOf(pNode);
        T2GenericRedBlackTreeNode *pRemoved = DeleteNode(pNode);
        pNode = *a_ppNode;
        pNode->~T2GenericRedBlackTreeNode();
        pNode = pRemoved;
    }
    return pNode;
}

void TUnk7F196928::Unk7F196AA8()
{
    T2GenericRedBlackTreeNode *pFirst;
    T2GenericRedBlackTreeNode *pEnd;
    Unk7F1969C8(&pFirst, this);
    Unk7F196A00(&pEnd, this);
    Unk7F196A0C(&pFirst, &pEnd);
}

TUnk7F196928 **TUnk7F196928::Unk7F196AFC(TUnk7F196928 **a_ppOut, TUnk7F196928 *a_pTree, TUnk7F1948BC *a_pValue)
{
    const TCHAR *pzName = a_pValue->m_oUnk4.m_pBuffer;
    TUnk7F196AFCNode *pNode = (TUnk7F196AFCNode *)a_pTree->m_pAllocator->Malloc(0x18);
    if (pNode != TNULL) {
        new (&pNode->m_oBase) T2GenericRedBlackTreeNode();
        pNode->m_pzName = pzName;
        pNode->m_pUnk14 = (void *)a_pValue->m_iUnk0;
    }
    pNode->m_oBase.m_pLeft = &ms_oNil;
    pNode->m_oBase.m_pRight = &ms_oNil;
    TUnk7F196AFCNode *pInsertTo = (TUnk7F196AFCNode *)&a_pTree->m_oRoot;
    if (a_pTree->m_oRoot.m_pLeft != &ms_oNil) {
        TUnk7F196AFCNode *pCurrent = (TUnk7F196AFCNode *)a_pTree->m_oRoot.m_pLeft;
        while (&pCurrent->m_oBase != &ms_oNil) {
            pInsertTo = pCurrent;
            pCurrent = (TUnk7F196AFCNode *)(TStringManager::String8CompareNoCase(pzName, pCurrent->m_pzName, -1) > 0
                                                ? pCurrent->m_oBase.m_pLeft
                                                : pCurrent->m_oBase.m_pRight);
        }
    }
    pNode->m_oBase.m_pParent = &pInsertTo->m_oBase;
    if (pInsertTo == (TUnk7F196AFCNode *)&a_pTree->m_oRoot ||
        TStringManager::String8CompareNoCase(pzName, pInsertTo->m_pzName, -1) > 0)
        pInsertTo->m_oBase.m_pLeft = &pNode->m_oBase;
    else
        pInsertTo->m_oBase.m_pRight = &pNode->m_oBase;
    a_pTree->T2GenericRedBlackTree::Insert(&pNode->m_oBase);
    *a_ppOut = (TUnk7F196928 *)pNode;
    return a_ppOut;
}

TUnk7F196C18 *TUnk7F196C18::Unk7F196C18(TUnk7F196928 *a_pTree, TCHAR **a_ppName, TINT *a_pIndex)
{
    m_pzUnk0 = *a_ppName;
    m_iUnk4 = *a_pIndex;
    TUnk7F196928::Unk7F196AFC((TUnk7F196928 **)this, a_pTree, (TUnk7F1948BC *)this);
    return this;
}

TUnk7F194918::TUnk7F194918()
    : m_iUnk250(0xA)
    , m_iUnk254(0)
    , m_iUnk258(0)
    , m_pUnk25C(TNULL)
{
    m_aiUnk278[0] = 8;
    m_aiUnk278[1] = 0xC;
    m_aiUnk278[2] = 7;
    m_aiUnk278[3] = 0;
    TUnk7F1948BC *p = m_aUnk0;
    for (TINT i = 0; i < 4; i++) {
        new (&p[0].m_oUnk4) TString8((T2Allocator *)TNULL);
        new (&p[1].m_oUnk4) TString8((T2Allocator *)TNULL);
        new (&p[2].m_oUnk4) TString8((T2Allocator *)TNULL);
        new (&p[3].m_oUnk4) TString8((T2Allocator *)TNULL);
        p += 4;
    }
    new (&m_aUnk0[0]) TUnk7F1948BC(1, s_aPhaseShiftNames[0], 8, 0, 1);
    new (&m_aUnk0[1]) TUnk7F1948BC(0, s_aPhaseShiftNames[1], 9, 1, 0);
    new (&m_aUnk0[2]) TUnk7F1948BC(0, s_aPhaseShiftNames[2], 10, 3, 1);
    new (&m_aUnk0[3]) TUnk7F1948BC(0, s_aPhaseShiftNames[3], 11, 2, 1);
    new (&m_aUnk0[4]) TUnk7F1948BC(1, s_aPhaseShiftNames[4], 12, 0, 1);
    new (&m_aUnk0[5]) TUnk7F1948BC(0, s_aPhaseShiftNames[5], 13, 1, 0);
    new (&m_aUnk0[6]) TUnk7F1948BC(0, s_aPhaseShiftNames[6], 14, 2, 1);
    new (&m_aUnk0[7]) TUnk7F1948BC(0, s_aPhaseShiftNames[7], 15, 3, 1);
    new (&m_aUnk0[8]) TUnk7F1948BC(0, s_aPhaseShiftNames[8], 4, 1, 1);
    new (&m_aUnk0[9]) TUnk7F1948BC(0, s_aPhaseShiftNames[9], 5, 2, 0);
    new (&m_aUnk0[10]) TUnk7F1948BC(0, s_aPhaseShiftNames[10], 6, 3, 1);
    new (&m_aUnk0[11]) TUnk7F1948BC(1, s_aPhaseShiftNames[11], 7, 0, 1);
    new (&m_aUnk0[12]) TUnk7F1948BC(1, s_aPhaseShiftNames[12], 0, 0, 1);
    new (&m_aUnk0[13]) TUnk7F1948BC(0, s_aPhaseShiftNames[13], 1, 3, 0);
    new (&m_aUnk0[14]) TUnk7F1948BC(0, s_aPhaseShiftNames[14], 2, 1, 1);
    new (&m_aUnk0[15]) TUnk7F1948BC(0, s_aPhaseShiftNames[15], 3, 2, 1);
    m_apUnk240[0] = &m_aUnk0[0];
    m_apUnk240[1] = &m_aUnk0[4];
    m_apUnk240[2] = &m_aUnk0[8];
    m_apUnk240[3] = &m_aUnk0[12];
    TUnk7F196928::Unk7F196978(&m_oUnk260, &lbl_80197624);
}
TUnk7F194918 &TUnk7F194918::Unk7F194C70(const TUnk7F194918 &a_rOther)
{
    TUnk7F1948BC *p = m_aUnk0;
    const TUnk7F1948BC *q = a_rOther.m_aUnk0;
    for (TINT i = 0; i < 4; i++) {
        p[0].m_iUnk0 = q[0].m_iUnk0;
        p[0].m_oUnk4 = q[0].m_oUnk4;
        p[0].m_iUnk10 = q[0].m_iUnk10;
        p[0].m_iUnk14 = q[0].m_iUnk14;
        p[0].m_iUnk18 = q[0].m_iUnk18;
        p[0].m_iUnk1C = q[0].m_iUnk1C;
        p[0].m_iUnk20 = q[0].m_iUnk20;
        p[1].m_iUnk0 = q[1].m_iUnk0;
        p[1].m_oUnk4 = q[1].m_oUnk4;
        p[1].m_iUnk10 = q[1].m_iUnk10;
        p[1].m_iUnk14 = q[1].m_iUnk14;
        p[1].m_iUnk18 = q[1].m_iUnk18;
        p[1].m_iUnk1C = q[1].m_iUnk1C;
        p[1].m_iUnk20 = q[1].m_iUnk20;
        p[2].m_iUnk0 = q[2].m_iUnk0;
        p[2].m_oUnk4 = q[2].m_oUnk4;
        p[2].m_iUnk10 = q[2].m_iUnk10;
        p[2].m_iUnk14 = q[2].m_iUnk14;
        p[2].m_iUnk18 = q[2].m_iUnk18;
        p[2].m_iUnk1C = q[2].m_iUnk1C;
        p[2].m_iUnk20 = q[2].m_iUnk20;
        p[3].m_iUnk0 = q[3].m_iUnk0;
        p[3].m_oUnk4 = q[3].m_oUnk4;
        p[3].m_iUnk10 = q[3].m_iUnk10;
        p[3].m_iUnk14 = q[3].m_iUnk14;
        p[3].m_iUnk18 = q[3].m_iUnk18;
        p[3].m_iUnk1C = q[3].m_iUnk1C;
        p[3].m_iUnk20 = q[3].m_iUnk20;
        p += 4;
        q += 4;
    }
    for (TINT i = 0; i < 4; i++)
        ((TINT *)m_apUnk240)[i] = ((const TINT *)a_rOther.m_apUnk240)[i];
    m_apUnk240[0] = &m_aUnk0[0];
    m_apUnk240[1] = &m_aUnk0[4];
    m_apUnk240[2] = &m_aUnk0[8];
    m_apUnk240[3] = &m_aUnk0[12];
    return *this;
}

// ---------------------------------------------------------------- manager

TUnk80195C40::TUnk80195C40()
{
    ms_pSingleton = this;
    m_iUnk514 = 0;
    m_iUnk518 = 0;
    Unk7F1952B4();
    Unk7F195E80();
    Unk7F194F14();
    Unk7F1966F4();
}

TUnk80195C40::~TUnk80195C40()
{
    m_oUnk4.m_oUnk260.Unk7F196AA8();
    m_oUnk4.Unk7F196C60(2);
    ms_pSingleton = TNULL;
}

void TUnk80195C40::Unk7F1952B4()
{
    m_oUnk4.Unk7F1952B4Insert(0, (void *)&m_oUnk4.m_aUnk0[0]);
    m_oUnk4.Unk7F1952B4Insert(1, (void *)&m_oUnk4.m_aUnk0[4]);
    m_oUnk4.Unk7F1952B4Insert(2, (void *)&m_oUnk4.m_aUnk0[8]);
    m_oUnk4.Unk7F1952B4Insert(3, (void *)&m_oUnk4.m_aUnk0[12]);
}

void TUnk80195C40::Unk7F195E80()
{
    TUnk7F196C18 oOut;
    {
        const TCHAR *pz = "GhostPunch";
        TINT iValue = 0;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "OverShadow";
        TINT iValue = 1;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "PhaseShift";
        TINT iValue = 2;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "SplitKick";
        TINT iValue = 3;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "BubbleBlower";
        TINT iValue = 4;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "SoakSponge";
        TINT iValue = 5;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "KrabbyPattyThrower";
        TINT iValue = 6;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "FoamGlovesOfDoom";
        TINT iValue = 7;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "VortexBlower";
        TINT iValue = 8;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "ShrinkAScope";
        TINT iValue = 9;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "NeutronFlare";
        TINT iValue = 10;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "QuarterBackGear";
        TINT iValue = 11;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "PocketPoofer";
        TINT iValue = 12;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "ToyZapper";
        TINT iValue = 13;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "SuperSizer";
        TINT iValue = 14;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    {
        const TCHAR *pz = "SlowTime";
        TINT iValue = 15;
        oOut.Unk7F196C18(&m_oUnk4.m_oUnk260, (TCHAR **)&pz, &iValue);
    }
    Unk7F1966F4();
}
void TUnk7F194918::Unk7F196C60(TINT a_iFlag)
{
    m_oUnk260.Unk7F1969A8(2);
    if (m_pUnk25C != TNULL)
        TFree(m_pUnk25C);
    TUnk7F1948BC *pEnd = &m_aUnk0[16];
    TUnk7F1948BC *p = &m_aUnk0[12];
    while (p != pEnd) {
        p--;
        p->m_oUnk4.~TString8();
    }
    pEnd = &m_aUnk0[12];
    p = &m_aUnk0[8];
    while (p != pEnd) {
        p--;
        p->m_oUnk4.~TString8();
    }
    pEnd = &m_aUnk0[8];
    p = &m_aUnk0[4];
    while (p != pEnd) {
        p--;
        p->m_oUnk4.~TString8();
    }
    pEnd = &m_aUnk0[4];
    p = m_aUnk0;
    while (p != pEnd) {
        p--;
        p->m_oUnk4.~TString8();
    }
    if (a_iFlag & 1)
        TFree(this);
}

void TUnk80195C40::Unk7F194F14()
{
    m_oUnk28C.Unk7F194C70(m_oUnk4);
}

void TUnk80195C40::Unk7F194F3C()
{
    m_oUnk4.Unk7F194C70(m_oUnk28C);
    Unk7F1966F4();
}

void TUnk80195C40::Unk7F194F78(TINT a_iWeapon, TINT a_iGroup, TINT a_iValue)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iGroup);
    p[Unk7F19C7C0(a_iWeapon)].m_iUnk0 = a_iValue;
    Unk7F1966F4();
}

TINT TUnk80195C40::Unk7F194FCC(TINT a_iPlayer)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    TINT *pWeapon = &m_oUnk4.m_aiUnk278[1];
    TINT iWeapon = pWeapon[a_iPlayer];
    return p[Unk7F19C7C0(iWeapon)].m_iUnk14;
}

TUnk7F1948BC *TUnk80195C40::Unk7F19501C(TINT a_iPlayer)
{
    if (a_iPlayer == 0)
        return &m_oUnk4.m_aUnk0[0];
    if (a_iPlayer == 1)
        return &m_oUnk4.m_aUnk0[4];
    if (a_iPlayer == 2)
        return &m_oUnk4.m_aUnk0[8];
    if (a_iPlayer == 3) {
        TUnk7F1948BC *p = &m_oUnk4.m_aUnk0[12];
        return p;
    }
    return TNULL;
}

TINT TUnk80195C40::Unk7F195064(TINT a_iPlayer, TINT a_iGroup)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    TINT i = a_iGroup + 1;
    if (i <= 3) {
        while (i <= 3) {
            if (p[i].m_iUnk0 == 1 && p[i].m_iUnk20 == 1)
                break;
            i++;
        }
        if (i > 3)
            i = 0;
    } else
        i = 0;
    while (i <= 3) {
        if (p[i].m_iUnk0 == 1 && p[i].m_iUnk20 == 1)
            break;
        i++;
    }
    return i;
}

TINT TUnk80195C40::Unk7F195104(TINT a_iPlayer, TINT a_iGroup)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    TINT i = a_iGroup - 1;
    while (i >= 0) {
        if (p[i].m_iUnk0 == 1 && p[i].m_iUnk20 == 1)
            break;
        i--;
    }
    if (i < 0)
        i = 3;
    while (i >= 0) {
        if (p[i].m_iUnk0 == 1 && p[i].m_iUnk20 == 1)
            break;
        i--;
    }
    return i;
}

void TUnk80195C40::Unk7F19519C(TINT a_iPlayer)
{
    TINT *p = &((TINT *)m_oUnk4.m_aiUnk278)[a_iPlayer];
    TINT iGroup = Unk7F19C7C0(*p);
    TINT iFound = Unk7F195064(a_iPlayer, iGroup);
    TINT iResult = Unk7F1962EC(a_iPlayer, iFound);
    *p = iResult;
    Unk7F1966F4();
}

void TUnk80195C40::Unk7F195204(TINT a_iPlayer)
{
    TINT *p = &((TINT *)m_oUnk4.m_aiUnk278)[a_iPlayer];
    TINT iWeapon = *p;
    *p = Unk7F1962EC(a_iPlayer, Unk7F195104(a_iPlayer, Unk7F19C7C0(iWeapon)));
    Unk7F1966F4();
}

void TUnk80195C40::Unk7F19526C(TINT a_iPlayer, TINT a_iValue)
{
    TINT iValue = Unk7F196394(a_iPlayer, 0);
    TINT *pWeapon = &m_oUnk4.m_aiUnk278[1];
    pWeapon[a_iPlayer] = iValue;
    Unk7F1966F4();
}

TINT TUnk80195C40::Unk7F1961C8(TINT a_iPlayer, TINT a_iWeapon)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    return p[Unk7F19C7C0(a_iWeapon)].m_iUnk14;
}

TINT TUnk80195C40::Unk7F19620C(TINT a_iPlayer, TINT a_iWeapon)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    return p[Unk7F19C7C0(a_iWeapon)].m_iUnk0;
}

TINT TUnk80195C40::Unk7F19624C(TINT a_iPlayer, TINT a_iWeapon)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    return p[Unk7F19C7C0(a_iWeapon)].m_iUnk18;
}

TINT TUnk80195C40::Unk7F196290(TINT a_iPlayer, TINT a_iWeapon)
{
    if (a_iPlayer == 5 || a_iWeapon == 0x11)
        return 0;
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    return p[Unk7F19C7C0(a_iWeapon)].m_iUnk1C;
}

TINT TUnk80195C40::Unk7F1962EC(TINT a_iPlayer, TINT a_iGroup)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    return p[a_iGroup].m_iUnk10;
}

TINT TUnk80195C40::Unk7F196324(TINT a_iWeapon, TINT a_iUnused)
{
    for (TINT i = 0; i < 4; i++) {
        TUnk7F1948BC *p = Unk7F19501C(i);
        for (TINT j = 0; j < 4; j++) {
            if (a_iWeapon == p[j].m_iUnk14)
                return p[j].m_iUnk10;
        }
    }
    return 0x11;
}

TINT TUnk80195C40::Unk7F196394(TINT a_iPlayer, TINT a_iWeapon)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    for (TINT i = 0; i < 4; i++) {
        if (a_iWeapon == p[i].m_iUnk14)
            return p[i].m_iUnk10;
    }
    return 0x11;
}

void TUnk80195C40::Unk7F1963E8(TINT a_iPlayer, TINT a_iWeapon, TINT16 a_iValue)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    p[Unk7F19C7C0(a_iWeapon)].m_iUnk18 = a_iValue;
    Unk7F1966F4();
}

TINT TUnk80195C40::Unk7F19643C(TINT a_iPlayer, TINT a_iWeapon, TINT a_iValue)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    p[Unk7F19C7C0(a_iWeapon)].m_iUnk18 += a_iValue;
    Unk7F1966F4();
    return p[Unk7F19C7C0(a_iWeapon)].m_iUnk18;
}

void TUnk80195C40::Unk7F1964AC(TINT a_iPlayer, TINT a_iWeapon, TINT a_iValue)
{
    TUnk7F1948BC *p = Unk7F19501C(a_iPlayer);
    p[Unk7F19C7C0(a_iWeapon)].m_iUnk1C = a_iValue;
    Unk7F1966F4();
}

TINT TUnk80195C40::Unk7F196500(TINT a_iWeapon)
{
    switch (a_iWeapon) {
    case 0: return 3;
    case 1: return 3;
    case 2: return 3;
    case 3: return 3;
    case 4: return 2;
    case 5: return 2;
    case 6: return 2;
    case 7: return 2;
    case 8: return 0;
    case 9: return 0;
    case 10: return 0;
    case 11: return 0;
    case 12: return 1;
    case 13: return 1;
    case 14: return 1;
    case 15: return 1;
    default: return 5;
    }
}

TINT TUnk80195C40::Unk7F196594(TINT a_iGroup, TINT a_iIndex)
{
    return s_aPhaseShiftValues[a_iGroup][a_iIndex];
}

TINT TUnk80195C40::Unk7F1965B0(TINT a_iWeapon, TINT a_iFlag)
{
    TINT iGroup = Unk7F196500(a_iWeapon);
    TINT iValue = Unk7F196290(iGroup, a_iWeapon);
    TINT iResult = Unk7F1961C8(iGroup, a_iWeapon);
    TINT iIndex = 8;
    switch (iValue) {
    case 0:
        if (a_iFlag == 0) iIndex = 0;
        else if (a_iFlag == 1) iIndex = 1;
        break;
    case 1:
        if (a_iFlag == 0) iIndex = 2;
        else if (a_iFlag == 1) iIndex = 3;
        else if (a_iFlag == 2) iIndex = 4;
        break;
    case 2:
        if (a_iFlag == 0) iIndex = 5;
        else if (a_iFlag == 1) iIndex = 6;
        else if (a_iFlag == 2) iIndex = 7;
        break;
    }
    return Unk7F196594(iGroup, iResult * 8 + iIndex);
}

void TUnk80195C40::Unk7F1966F4()
{
    if (m_iUnk514 != 0 || g_oTheApp.m_pUnk6C == TNULL)
        return;
    TUINT8 *pState = g_oTheApp.m_pUnk6C->m_aUnk8;
    TUINT16 *pTimes = g_oTheApp.m_pUnk6C->m_aiUnk18;
    for (TINT i = 0; i <= 0xF; i++) {
        TINT iGroup = Unk7F196500(i);
        if (Unk7F19620C(iGroup, i) != 0)
            pState[i] = Unk7F196290(iGroup, i);
        else
            pState[i] = 3;
        pTimes[i] = Unk7F19624C(iGroup, i);
    }
}

void TUnk80195C40::Unk7F1967B8(const TUINT8 *a_pValues, const TUINT16 *a_pTimes)
{
    m_iUnk514 = 1;
    for (TINT i = 0; i <= 0xF; i++) {
        TUnk7F1948BC *p = Unk7F19501C(Unk7F196500(i));
        TINT iSlot = Unk7F19C7C0(i);
        TUINT8 value;
        if (a_pValues[i] == 3) {
            p[iSlot].m_iUnk0 = 0;
            value = 0;
        } else {
            p[iSlot].m_iUnk0 = 1;
            value = a_pValues[i];
        }
        Unk7F19688C(i, value);
        Unk7F1963E8(Unk7F196500(i), i, a_pTimes[i]);
    }
    m_iUnk514 = 0;
}

void TUnk80195C40::Unk7F19688C(TINT a_iWeapon, TINT a_iValue)
{
    TUnk7F1948BC *p = Unk7F19501C(Unk7F196500(a_iWeapon));
    p[Unk7F19C7C0(a_iWeapon)].m_iUnk1C = a_iValue;
    Unk7F1966F4();
}

void TUnk80195C40::Unk7F196138()
{
    for (TINT i = 0; i < 4; i++) {
        m_oUnk4.m_aUnk0[i].m_iUnk0 = 1;
        m_oUnk4.m_aUnk0[i + 4].m_iUnk0 = 1;
        m_oUnk4.m_aUnk0[i + 8].m_iUnk0 = 1;
        m_oUnk4.m_aUnk0[i + 12].m_iUnk0 = 1;
    }
    Unk7F1966F4();
}

TINT TUnk80195C40::Unk7F196180(TINT a_iValue)
{
    for (TINT i = 0; i < 4; i++) {
        m_oUnk4.m_aUnk0[i].m_iUnk1C = a_iValue;
        m_oUnk4.m_aUnk0[i + 4].m_iUnk1C = a_iValue;
        m_oUnk4.m_aUnk0[i + 8].m_iUnk1C = a_iValue;
        m_oUnk4.m_aUnk0[i + 12].m_iUnk1C = a_iValue;
    }
    Unk7F1966F4();
    return 1;
}

void TUnk80195C40::Unk7F1968F0(TINT a_iValue)
{
    if (a_iValue != 0)
        Unk7F196138();
    m_iUnk518 = a_iValue;
}
