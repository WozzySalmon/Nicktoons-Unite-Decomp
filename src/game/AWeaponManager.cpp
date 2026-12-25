// Unit 0x7F1948BC-0x7F196DB0: the weapon-state manager (the singleton at
// AWeaponManager::ms_pSingleton, include/game/AWeaponManager.h) and its helper classes.
#include <new>
#include "game/ADefaultCollisionFlags.h"
#include "toshi/TString8.h"
#include "toshi/T2RedBlackTree.h"
#include "game/AWeaponPhaseShift.h"
#include "game/AWeaponSlot.h"
#include "game/AWeaponManager.h"
#include "game/APlayerEntity.h"
#include "game/ASoundManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AGameplayData.h"
#include "game/AApplication.h"
#include "game/ADanny.h"
#include "game/APlayerCollisionMaskView.h"
#include "game/AWeaponWaterSpray.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AEntityParams.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"

// The table at lbl_8008DC58: three values for each of the sixteen weapons.
static const TINT s_aPhaseShiftValues[16][3] = {
    {0, 300, 600}, {0, 100, 150}, {0, 100, 150}, {0, 75, 150},
    {0, 100, 150}, {0, 75, 100}, {0, 100, 150}, {0, 300, 600},
    {0, 300, 600}, {0, 100, 150}, {0, 150, 250}, {0, 75, 100},
    {0, 300, 600}, {0, 75, 150}, {0, 100, 150}, {0, 100, 150},
};

// ---------------------------------------------------------------- slot descriptors

void AWeaponSlot::SetUp(TINT a_iUnk0, const TCHAR *a_szName, TINT a_iUnk10, TINT a_iUnk14, TINT a_iUnk20)
{
    m_iUnlocked = a_iUnk0;
    m_oName = a_szName;
    m_iWeapon = a_iUnk10;
    m_iSlot = a_iUnk14;
    m_iUses = 0;
    m_iLevel = 0;
    m_iSelectable = a_iUnk20;
}

AWeaponSet::AWeaponSet()
    : m_oGroups(0xA, 0)
    , m_oWeaponNames(&g_oGlobalAllocator)
{
    m_aGroup0[0].SetUp(1, "VortexBlower", 8, 0, 1);
    m_aGroup0[1].SetUp(0, "ShrinkAScope", 9, 1, 0);
    m_aGroup0[2].SetUp(0, "NeutronFlare", 10, 3, 1);
    m_aGroup0[3].SetUp(0, "QuarterBackGear", 11, 2, 1);
    m_apGroups[0] = m_aGroup0.GetArray();
    m_aGroup1[0].SetUp(1, "PocketPoofer", 12, 0, 1);
    m_aGroup1[1].SetUp(0, "ToyZapper", 13, 1, 0);
    m_aGroup1[2].SetUp(0, "SuperSizer", 14, 2, 1);
    m_aGroup1[3].SetUp(0, "SlowTime", 15, 3, 1);
    m_apGroups[1] = m_aGroup1.GetArray();
    m_aGroup2[0].SetUp(0, "BubbleBlower", 4, 1, 1);
    m_aGroup2[1].SetUp(0, "SoakSponge", 5, 2, 0);
    m_aGroup2[2].SetUp(0, "KrabbyPattyThrower", 6, 3, 1);
    m_aGroup2[3].SetUp(1, "FoamGlovesOfDoom", 7, 0, 1);
    m_apGroups[2] = m_aGroup2.GetArray();
    m_aGroup3[0].SetUp(1, "GhostPunch", 0, 0, 1);
    m_aGroup3[1].SetUp(0, "OverShadow", 1, 3, 0);
    m_aGroup3[2].SetUp(0, "PhaseShift", 2, 1, 1);
    m_aGroup3[3].SetUp(0, "SplitKick", 3, 2, 1);
    m_apGroups[3] = m_aGroup3.GetArray();
    m_aiCurrentWeapons[0] = 8;
    m_aiCurrentWeapons[1] = 0xC;
    m_aiCurrentWeapons[2] = 7;
    m_aiCurrentWeapons[3] = 0;
}

AWeaponSet &AWeaponSet::CopyFrom(const AWeaponSet &a_rOther)
{
    for (TINT i = 0; i < 4; i++) {
        m_aGroup0[i] = a_rOther.m_aGroup0[i];
        m_aGroup1[i] = a_rOther.m_aGroup1[i];
        m_aGroup2[i] = a_rOther.m_aGroup2[i];
        m_aGroup3[i] = a_rOther.m_aGroup3[i];
    }
    for (TINT i = 0; i < 4; i++)
        m_aiCurrentWeapons[i] = a_rOther.m_aiCurrentWeapons[i];
    m_apGroups[0] = &m_aGroup0[0];
    m_apGroups[1] = &m_aGroup1[0];
    m_apGroups[2] = &m_aGroup2[0];
    m_apGroups[3] = &m_aGroup3[0];
    return *this;
}

// ---------------------------------------------------------------- manager

AWeaponManager::AWeaponManager()
{
    m_iLoading = 0;
    m_iUnlockAllCheat = 0;
    InitWeapons();
    InitNames();
    SaveState();
    StoreToSave();
}

AWeaponManager::~AWeaponManager()
{
    m_oWeapons.m_oWeaponNames.Clear();
}

void AWeaponManager::SaveState()
{
    m_oSavedWeapons.CopyFrom(m_oWeapons);
}

void AWeaponManager::RestoreState()
{
    m_oWeapons.CopyFrom(m_oSavedWeapons);
    StoreToSave();
}

void AWeaponManager::SetUnlocked(TINT a_iWeapon, TINT a_iGroup, TINT a_iValue)
{
    AWeaponSlot *p = GetWeapons(a_iGroup);
    p[GetWeaponSlotOf(a_iWeapon)].m_iUnlocked = a_iValue;
    StoreToSave();
}

TINT AWeaponManager::GetCurrentSlot(TINT a_iPlayer)
{
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    TINT *pWeapons = m_oWeapons.m_aiCurrentWeapons;
    TINT *pWeapon = &pWeapons[a_iPlayer];
    return p[GetWeaponSlotOf(*pWeapon)].m_iSlot;
}

AWeaponSlot *AWeaponManager::GetWeapons(TINT a_iPlayer)
{
    if (a_iPlayer == 0)
        return &m_oWeapons.m_aGroup0[0];
    if (a_iPlayer == 1)
        return &m_oWeapons.m_aGroup1[0];
    if (a_iPlayer == 2)
        return &m_oWeapons.m_aGroup2[0];
    if (a_iPlayer == 3) {
        AWeaponSlot *p = &m_oWeapons.m_aGroup3[0];
        return p;
    }
    return TNULL;
}

TINT AWeaponManager::GetNextSlot(TINT a_iPlayer, TINT a_iGroup)
{
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    TINT i;
    for (i = a_iGroup + 1; i <= 3; i++) {
        if (p[i].m_iUnlocked == 1 && p[i].m_iSelectable == 1)
            break;
    }
    if (i > 3)
        i = 0;
    for (; i <= 3; i++) {
        if (p[i].m_iUnlocked == 1 && p[i].m_iSelectable == 1)
            break;
    }
    return i;
}

TINT AWeaponManager::GetPreviousSlot(TINT a_iPlayer, TINT a_iGroup)
{
    TINT i = a_iGroup - 1;
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    for (; i >= 0; i--) {
        if (p[i].m_iUnlocked == 1 && p[i].m_iSelectable == 1)
            break;
    }
    if (i < 0)
        i = 3;
    for (; i >= 0; i--) {
        if (p[i].m_iUnlocked == 1 && p[i].m_iSelectable == 1)
            break;
    }
    return i;
}

void AWeaponManager::SelectNext(TINT a_iPlayer)
{
    TINT *pWeapons = m_oWeapons.m_aiCurrentWeapons;
    TINT *p = &pWeapons[a_iPlayer];
    *p = GetWeaponAt(a_iPlayer, GetNextSlot(a_iPlayer, GetWeaponSlotOf(*p)));
    StoreToSave();
}

void AWeaponManager::SelectPrevious(TINT a_iPlayer)
{
    TINT *pWeapons = m_oWeapons.m_aiCurrentWeapons;
    TINT *p = &pWeapons[a_iPlayer];
    *p = GetWeaponAt(a_iPlayer, GetPreviousSlot(a_iPlayer, GetWeaponSlotOf(*p)));
    StoreToSave();
}

void AWeaponManager::SelectFirst(TINT a_iPlayer)
{
    TINT *pWeapons = m_oWeapons.m_aiCurrentWeapons;
    TINT *pWeapon = &pWeapons[a_iPlayer];
    *pWeapon = GetWeaponInSlot(a_iPlayer, 0);
    StoreToSave();
}

void AWeaponManager::InitWeapons()
{
    m_oWeapons.m_oGroups.Add(0, &m_oWeapons.m_aGroup0[0]);
    m_oWeapons.m_oGroups.Add(1, &m_oWeapons.m_aGroup1[0]);
    m_oWeapons.m_oGroups.Add(2, &m_oWeapons.m_aGroup2[0]);
    m_oWeapons.m_oGroups.Add(3, &m_oWeapons.m_aGroup3[0]);
    StoreToSave();
}

void AWeaponManager::InitNames()
{
    m_oWeapons.m_oWeaponNames.Insert("GhostPunch", 0);
    m_oWeapons.m_oWeaponNames.Insert("OverShadow", 1);
    m_oWeapons.m_oWeaponNames.Insert("PhaseShift", 2);
    m_oWeapons.m_oWeaponNames.Insert("SplitKick", 3);
    m_oWeapons.m_oWeaponNames.Insert("BubbleBlower", 4);
    m_oWeapons.m_oWeaponNames.Insert("SoakSponge", 5);
    m_oWeapons.m_oWeaponNames.Insert("KrabbyPattyThrower", 6);
    m_oWeapons.m_oWeaponNames.Insert("FoamGlovesOfDoom", 7);
    m_oWeapons.m_oWeaponNames.Insert("VortexBlower", 8);
    m_oWeapons.m_oWeaponNames.Insert("ShrinkAScope", 9);
    m_oWeapons.m_oWeaponNames.Insert("NeutronFlare", 10);
    m_oWeapons.m_oWeaponNames.Insert("QuarterBackGear", 11);
    m_oWeapons.m_oWeaponNames.Insert("PocketPoofer", 12);
    m_oWeapons.m_oWeaponNames.Insert("ToyZapper", 13);
    m_oWeapons.m_oWeaponNames.Insert("SuperSizer", 14);
    m_oWeapons.m_oWeaponNames.Insert("SlowTime", 15);
    StoreToSave();
}

void AWeaponManager::UnlockAll()
{
    for (TINT i = 0; i < 4; i++) {
        m_oWeapons.m_aGroup0[i].m_iUnlocked = 1;
        m_oWeapons.m_aGroup0[i + 4].m_iUnlocked = 1;
        m_oWeapons.m_aGroup0[i + 8].m_iUnlocked = 1;
        m_oWeapons.m_aGroup0[i + 12].m_iUnlocked = 1;
    }
    StoreToSave();
}

TINT AWeaponManager::SetAllLevels(TINT a_iValue)
{
    for (TINT i = 0; i < 4; i++) {
        m_oWeapons.m_aGroup0[i].m_iLevel = a_iValue;
        m_oWeapons.m_aGroup0[i + 4].m_iLevel = a_iValue;
        m_oWeapons.m_aGroup0[i + 8].m_iLevel = a_iValue;
        m_oWeapons.m_aGroup0[i + 12].m_iLevel = a_iValue;
    }
    StoreToSave();
    return 1;
}

TINT AWeaponManager::GetSlot(TINT a_iPlayer, TINT a_iWeapon)
{
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    return p[GetWeaponSlotOf(a_iWeapon)].m_iSlot;
}

TINT AWeaponManager::IsUnlocked(TINT a_iPlayer, TINT a_iWeapon)
{
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    return p[GetWeaponSlotOf(a_iWeapon)].m_iUnlocked;
}

TINT AWeaponManager::GetUses(TINT a_iPlayer, TINT a_iWeapon)
{
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    return p[GetWeaponSlotOf(a_iWeapon)].m_iUses;
}

TINT AWeaponManager::GetLevel(TINT a_iPlayer, TINT a_iWeapon)
{
    if (a_iPlayer == 5 || a_iWeapon == 0x11)
        return 0;
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    return p[GetWeaponSlotOf(a_iWeapon)].m_iLevel;
}

TINT AWeaponManager::GetWeaponAt(TINT a_iPlayer, TINT a_iGroup)
{
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    return p[a_iGroup].m_iWeapon;
}

TINT AWeaponManager::GetWeaponBySlot(TINT a_iWeapon)
{
    for (TINT i = 0; i < 4; i++) {
        AWeaponSlot *p = GetWeapons(i);
        for (TINT j = 0; j < 4; j++) {
            if (a_iWeapon == p[j].m_iSlot)
                return p[j].m_iWeapon;
        }
    }
    return 0x11;
}

TINT AWeaponManager::GetWeaponInSlot(TINT a_iPlayer, TINT a_iWeapon)
{
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    for (TINT i = 0; i < 4; i++) {
        if (a_iWeapon == p[i].m_iSlot)
            return p[i].m_iWeapon;
    }
    return 0x11;
}

void AWeaponManager::SetUses(TINT a_iPlayer, TINT a_iWeapon, TINT a_iValue)
{
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    p[GetWeaponSlotOf(a_iWeapon)].m_iUses = a_iValue;
    StoreToSave();
}

TINT AWeaponManager::AddUses(TINT a_iPlayer, TINT a_iWeapon, TINT a_iValue)
{
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    p[GetWeaponSlotOf(a_iWeapon)].m_iUses += a_iValue;
    StoreToSave();
    return p[GetWeaponSlotOf(a_iWeapon)].m_iUses;
}

void AWeaponManager::SetLevel(TINT a_iPlayer, TINT a_iWeapon, TINT a_iValue)
{
    AWeaponSlot *p = GetWeapons(a_iPlayer);
    p[GetWeaponSlotOf(a_iWeapon)].m_iLevel = a_iValue;
    StoreToSave();
}

TINT AWeaponManager::GetWeaponOwner(TINT a_iWeapon)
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

TINT AWeaponManager::GetPhaseShiftValue(TINT a_iGroup, TINT a_iIndex)
{
    return s_aPhaseShiftValues[a_iGroup][a_iIndex];
}

TINT AWeaponManager::GetEnergyCost(TINT a_iWeapon, TINT a_iFlag)
{
    if (a_iWeapon == 0x11)
        return 0;
    TINT iValue = GetLevel(GetWeaponOwner(a_iWeapon), a_iWeapon);
    TINT iResult = GetSlot(GetWeaponOwner(a_iWeapon), a_iWeapon);
    TINT iGroup = GetWeaponOwner(a_iWeapon);
    TINT *pTable = AGameplayData::ms_pSingleton->m_piEnergyCosts;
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
    TINT iTableIndex = iGroup * 32 + iResult * 8 + iIndex;
    return pTable[iTableIndex];
}

void AWeaponManager::StoreToSave()
{
    if (m_iLoading != 0 || g_oTheApp.m_pProgress == TNULL)
        return;
    TINT i = 0;
    TUINT8 *pState = g_oTheApp.m_pProgress->m_auiWeapons;
    TUINT16 *pTimes = g_oTheApp.m_pProgress->m_auiWeaponTimers;
    while (i <= 0xF) {
        if (IsUnlocked(GetWeaponOwner(i), i) != 0)
            pState[i] = GetLevel(GetWeaponOwner(i), i);
        else
            pState[i] = 3;
        *pTimes++ = GetUses(GetWeaponOwner(i), i);
        i++;
    }
}

void AWeaponManager::LoadFromSave(const AGameProgress *a_pSave)
{
    m_iLoading = 1;
    for (TINT i = 0; i <= 0xF; i++) {
        AWeaponSlot *p = GetWeapons(GetWeaponOwner(i));
        TUINT8 value;
        if (a_pSave->m_auiWeapons[i] == 3) {
            p[GetWeaponSlotOf(i)].m_iUnlocked = 0;
            value = 0;
        } else {
            p[GetWeaponSlotOf(i)].m_iUnlocked = 1;
            value = a_pSave->m_auiWeapons[i];
        }
        UpgradeWeapon(i, value);
        SetUses(GetWeaponOwner(i), i, a_pSave->m_auiWeaponTimers[i]);
    }
    m_iLoading = 0;
}

void AWeaponManager::UpgradeWeapon(TINT a_iWeapon, TINT a_iValue)
{
    AWeaponSlot *p = GetWeapons(GetWeaponOwner(a_iWeapon));
    p[GetWeaponSlotOf(a_iWeapon)].m_iLevel = a_iValue;
    StoreToSave();
}

void AWeaponManager::SetUnlockAllCheat(TINT a_iValue)
{
    if (a_iValue != 0)
        UnlockAll();
    m_iUnlockAllCheat = a_iValue;
}

// ---------------------------------------------------------------- helper classes

AWeaponNameMap::AWeaponNameMap(T2Allocator *a_pAllocator)
    : TUnk7F196928Base(a_pAllocator)
{
}

AWeaponNameMap::~AWeaponNameMap()
{
}

AWeaponSlotMap::AWeaponSlotMap(T2Allocator *a_pAllocator)
    : AWeaponNameMap(a_pAllocator)
{
}

AWeaponSlotMap::~AWeaponSlotMap()
{
}

AWeaponNameMap::Iterator AWeaponNameMap::Begin()
{
    return Iterator((T2GenericRedBlackTreeNode *)GetFirstNode());
}

AWeaponNameMap::Iterator AWeaponNameMap::End()
{
    return Iterator(&m_oRoot);
}

void AWeaponNameMap::Erase(Iterator a_oIt, Iterator a_oEnd)
{
    Iterator oIt = a_oIt;
    while (oIt != a_oEnd) {
        T2GenericRedBlackTreeNode *pNode = oIt.GetNode();
        ++oIt;
        m_pAllocator->Delete(DeleteNode(pNode));
    }
}

void AWeaponNameMap::Clear()
{
    Erase(Begin(), End());
}

AWeaponNameMap::Iterator AWeaponNameMap::InsertValue(const AWeaponNameKey &a_rValue)
{
    AWeaponNameMap *a_pTree = this;
    const AWeaponNameKey *pValue = &a_rValue;
    T2RedBlackTreeNode<AWeaponNameKey> *pNode =
        a_pTree->m_pAllocator->New<T2RedBlackTreeNode<AWeaponNameKey> >(*pValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;
    T2RedBlackTreeNode<AWeaponNameKey> *pInsertTo = (T2RedBlackTreeNode<AWeaponNameKey> *)&a_pTree->m_oRoot;
    if (a_pTree->m_oRoot.m_pLeft != &ms_oNil) {
        T2RedBlackTreeNode<AWeaponNameKey> *pCurrent = (T2RedBlackTreeNode<AWeaponNameKey> *)a_pTree->m_oRoot.m_pLeft;
        while (pCurrent != (T2RedBlackTreeNode<AWeaponNameKey> *)&ms_oNil) {
            pInsertTo = pCurrent;
            pCurrent = (T2RedBlackTreeNode<AWeaponNameKey> *)(TStringManager::String8CompareNoCase(pCurrent->m_Value.m_pzName, pValue->m_pzName, -1) > 0
                                                ? pCurrent->m_pLeft
                                                : pCurrent->m_pRight);
        }
    }
    pNode->m_pParent = (T2GenericRedBlackTreeNode *)pInsertTo;
    if (pInsertTo == (T2RedBlackTreeNode<AWeaponNameKey> *)&a_pTree->m_oRoot ||
        TStringManager::String8CompareNoCase(pInsertTo->m_Value.m_pzName, pValue->m_pzName, -1) > 0)
        pInsertTo->m_pLeft = (T2GenericRedBlackTreeNode *)pNode;
    else
        pInsertTo->m_pRight = (T2GenericRedBlackTreeNode *)pNode;
    a_pTree->T2GenericRedBlackTree::Insert((T2GenericRedBlackTreeNode *)pNode);
    return Iterator((T2GenericRedBlackTreeNode *)pNode);
}

AWeaponNameMap::Iterator AWeaponNameMap::Insert(TCHAR *const &a_rpzName, const TINT &a_riIndex)
{
    return InsertValue(AWeaponNameKey(a_rpzName, a_riIndex));
}

AWeaponSet::~AWeaponSet()
{
}
