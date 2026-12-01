// Unit 0x7F0805A8-0x7F081F8C: ANTEntityManager. The class name comes from
// its TClass; method names keep their original addresses.

#include <new>
#include "game/ANTEntityManager.h"
#include "game/ANTWorldEntity.h"
#include "game/AWorldPropStatic.h"
#include "game/AWorldPropAnimated.h"
#include "game/APropTrigger.h"
#include "game/AEnemyTrigger.h"
#include "game/ATimer.h"
#include "game/ATriggerCounter.h"
#include "game/APickup2.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F13ED24.h"
#include "game/AEntityHash.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195C50.h"
#include "game/TUnk7F05EF50.h"
#include "game/AModelInstance.h"
#include "toshi/TModel.h"
#include "toshi/TTRB.h"
#include "toshi/TStringManager.h"

extern void *Unk7F0067F4(TTRB::AllocType, TUINT32, TINT16, TUINT32, void *) __asm__("fn_7F0067F4");
extern void Unk7F006820(TTRB::AllocType, void *, TINT16, TUINT32, void *) __asm__("fn_7F006820");
extern void Unk7F0538E4(void *a_pUnk, TBOOL a_bPoint, const TCHAR *a_szName, TUINT8 a_ucRed,
                        TUINT8 a_ucGreen, TUINT8 a_ucBlue, TFLOAT a_fRadius)
    __asm__("Unk7F0538E4__12TUnk7F053798ifRC8TVector4UcUcUc");
extern void Unk7F05392C(void *a_pUnk) __asm__("Unk7F05392C__12TUnk7F053798");
extern void *Unk7F059AFC(void *a_pThis, const TCHAR *a_szName, const TMatrix44 &a_rTransform) __asm__("fn_7F059AFC");
extern void Unk7F05D294(AModelInstance *a_pModel, TFLOAT a_fUnk) __asm__("fn_7F05D294");
extern void Unk7F0C8A98(TINT a_iKey);

extern void *lbl_80195844 __asm__("lbl_80195844");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern const TCHAR *lbl_801959D8[] __asm__("lbl_801959D8");
extern TINT lbl_801959E0 __asm__("lbl_801959E0");
extern TFLOAT lbl_80197CF0[] __asm__("lbl_80197CF0");

TDEFINE_CLASS(ANTEntityManager, TObject, 0x10000, 4);

ANTEntityManager *ANTEntityManager::ms_pSingleton;
TINT ANTEntityManager::ms_iUnk04;

ANTEntityManager::ANTEntityManager() : m_oTree(&lbl_80197624)
{
    ms_pSingleton = this;
    ms_iUnk04 = 1;
    AEntityHash::ms_pSingleton->Unk7F075F0C(this, 0xC, 0xC, -1000.0f, -1000.0f,
                                               1000.0f, 1000.0f);
}

ANTEntityManager::~ANTEntityManager()
{
    m_oTree.Unk7F081CE0();
    while (m_oEntities.Begin() != m_oEntities.End()) {
        ANTWorldEntity *pEntity = static_cast<ANTWorldEntity *>(m_oEntities.T2GenericSList::PopBack());
        pEntity->m_ucUnkB8 &= ~0x20;
        delete pEntity;
    }
    ms_iUnk04 = 0;
    m_oEntities.Clear();
    ms_pSingleton = TNULL;
}

ANTWorldEntity *ANTEntityManager::Unk7F080774(TClass *a_pClass)
{
    ANTWorldEntity *pEntity = EntityFromObject(*a_pClass->CreateObject());
    pEntity->GetEntityNode()->InsertAfter(&m_oEntities.m_oRoot);
    AEntityHash::ms_pSingleton->Unk7F075594(pEntity, 0);
    pEntity->m_ucUnkB8 |= 0x20;
    return pEntity;
}

void ANTEntityManager::Unk7F0807D8(ANTWorldEntity *a_pEntity)
{
    a_pEntity->Unk7F08461C(0);
    a_pEntity->Unk7F0823C4(TFALSE);
}

void ANTEntityManager::Unk7F080828(ANTWorldEntity *a_pEntity)
{
    m_oEntities.T2GenericSList::PushBack(a_pEntity->GetEntityNode());
    a_pEntity->m_ucUnkB8 |= 0x20;
    AEntityHash::ms_pSingleton->Unk7F075594(a_pEntity, 0);
}

void ANTEntityManager::Unk7F080878(ANTWorldEntity *a_pEntity)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it == a_pEntity) {
            a_pEntity->m_ucUnkB8 &= ~0x20;
            T2SList<ANTWorldEntity>::Iterator itNext(static_cast<T2SList<ANTWorldEntity>::Node *>(it.m_pNode->Next()));
            m_oEntities.T2GenericSList::Erase(it.m_pNode, ((ANTWorldEntity *)itNext)->GetEntityNode());
            return;
        }
    }
}

TBOOL ANTEntityManager::Unk7F080938(TClass *a_pClass)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (*it->GetClass() == *a_pClass)
            return TTRUE;
    }
    return TFALSE;
}

void ANTEntityManager::Unk7F0809E4(TFLOAT a_fDeltaTime)
{
    AEntityHash *pSearch = AEntityHash::ms_pSingleton;
    TFLOAT fZero = 0.0f;
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end;) {
        ANTWorldEntity *pEntity = it;
        it++;
        if ((pEntity->m_ucUnkB8 & 4) && ((pEntity->m_ucUnkB8 & 0x40) || pEntity->m_pUnkCC != (void *)2)) {
            TVector4 vOldPosition = pEntity->m_vTranslation;
            pEntity->Unk7F084620(a_fDeltaTime);
            TFLOAT fX = pEntity->m_vTranslation.x - vOldPosition.x;
            TFLOAT fZ = pEntity->m_vTranslation.z - vOldPosition.z;
            if ((pEntity->m_ucUnkB8 & 4) && !(fX * fX + fZ * fZ <= fZero))
                pSearch->Unk7F075594(pEntity, 0);
        }
    }
}

void ANTEntityManager::Unk7F080B2C(TUINT a_uiUnk)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++)
        it->m_uiUnk94 = a_uiUnk;
}

void ANTEntityManager::Unk7F080B88(const TString8 &a_rName)
{
    m_oTree.Unk7F081CE0();
    TTRB trb;
    trb.SetMemoryFunctions(Unk7F0067F4, Unk7F006820, TNULL);
    trb.Load(a_rName, 0);
    Unk7F05392C(lbl_80195844);
    TUnk7F0805A8Table *pTable = (TUnk7F0805A8Table *)trb.GetSymbolAddress("Main");
    TPString8 strUnk;

    for (TINT i = 0; i < pTable->m_iNumEntries;) {
        TUnk7F0805A8Entry &rEntry = pTable->m_pEntries[i];
        const TCHAR *szModel;
        TMatrix44 transform;
        TVector4 vDimensions;
        TVector4 vPosition;
        if (TStringManager::String8CompareNoCase("ADetailInstanceMesh", rEntry.m_szName, -1) == 0) {
            i++;
            rEntry.m_pProperties->Unk7F06A0F4(szModel, "Model");
            vPosition = *rEntry.m_pPosition;
            transform = *(TMatrix44 *)rEntry.m_pTransform;
            void *pMesh = TMalloc(0x60, TNULL, TNULL, -1);
            Unk7F059AFC(pMesh, szModel, transform);
        } else if (TStringManager::String8CompareNoCase("AWorldSectionVolume", rEntry.m_szName, -1) == 0) {
            i++;
            vPosition = *rEntry.m_pPosition;
            rEntry.m_pProperties->Unk7F069EB8(vDimensions, "AABBDimensions");
            TUnk7F0699C0 *pSections = rEntry.m_pProperties->Unk7F0699C0("Sections");
            TINT iCount = pSections->m_iUnk08 == 7 ? pSections->m_iUnk0C : 1;
            TUnk80195C50::ms_pSingleton->Unk7F1ABD14(vPosition, vDimensions, pSections->m_pUnk10, iCount, 1);
        } else if (TStringManager::String8CompareNoCase("ALightAmbient", rEntry.m_szName, -1) == 0) {
            i++;
            TINT iBlue, iGreen, iRed;
            rEntry.m_pProperties->Unk7F069EB8(vDimensions, "Radius");
            rEntry.m_pProperties->Unk7F069E58(iRed, "Red");
            rEntry.m_pProperties->Unk7F069E58(iGreen, "Green");
            rEntry.m_pProperties->Unk7F069E58(iBlue, "Blue");
            vDimensions.Abs4();
            Unk7F0538E4(lbl_80195844, TFALSE, rEntry.m_szName, iRed, iGreen, iBlue, vDimensions.x);
        } else if (TStringManager::String8CompareNoCase("ALightPointSource", rEntry.m_szName, -1) == 0) {
            i++;
            TINT iBlue, iGreen, iRed;
            rEntry.m_pProperties->Unk7F069EB8(vDimensions, "Radius");
            rEntry.m_pProperties->Unk7F069E58(iRed, "Red");
            rEntry.m_pProperties->Unk7F069E58(iGreen, "Green");
            rEntry.m_pProperties->Unk7F069E58(iBlue, "Blue");
            vDimensions.Abs4();
            Unk7F0538E4(lbl_80195844, TTRUE, rEntry.m_szName, iRed, iGreen, iBlue, vDimensions.x);
        } else {
            i++;
            const TClass *pClass = TClass::Find(rEntry.m_szName, &ANTWorldEntity::ms_oClass);
            if (pClass) {
                ANTWorldEntity *pEntity = Unk7F080774((TClass *)pClass);
                if (rEntry.m_iNumProperties > 0)
                    pEntity->Unk7F0828CC(rEntry.m_pProperties);
                if (rEntry.m_pTransform) {
                    transform = *(TMatrix44 *)rEntry.m_pTransform;
                    Unk7F081A60();
                    pEntity->Unk7F083FF4(transform);
                }
                if (rEntry.m_pProperties)
                    pEntity->Unk7F084118(*rEntry.m_pPosition);
                AEntityHash::ms_pSingleton->Unk7F075594(pEntity, 0);
            }
        }
    }

    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++)
        it->Unk7F084654();

    Unk7F0811DC();
    trb.Close();
    Unk7F081990();

    for (TINT i = 0; i < lbl_801959E0; i++) {
        TString8 strName(lbl_801959D8[i]);
        AModelInstance *pModel = lbl_801958A0->Unk7F05F15C(strName);
        if (pModel) {
            TString8 strName2(lbl_801959D8[i]);
            AModelInstance *pInstance = lbl_801958A0->Unk7F05F25C(strName2);
            Unk7F05D294(pInstance, lbl_80197CF0[i]);
            lbl_801958A0->Unk7F05F410(pInstance);
        }
    }
}

void ANTEntityManager::Unk7F0811DC()
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        ANTWorldEntity *pEntity = it;
        if (!pEntity->GetClass()->IsA(&AWorldPropStatic::ms_oClass) &&
            !pEntity->GetClass()->IsA(&AWorldPropAnimated::ms_oClass) &&
            !pEntity->GetClass()->IsA(&APropTrigger::ms_oClass) &&
            !pEntity->GetClass()->IsA(&AEnemyTrigger::ms_oClass) &&
            !pEntity->GetClass()->IsA(&ATimer::ms_oClass) &&
            !pEntity->GetClass()->IsA(&ATriggerCounter::ms_oClass))
            continue;

        TUnk7F13ED24 *pList;
        if (pEntity->GetClass()->IsA(&AWorldPropStatic::ms_oClass))
            pList = (TUnk7F13ED24 *)(AWorldPropStatic *)pEntity;
        else if (pEntity->GetClass()->IsA(&AWorldPropAnimated::ms_oClass))
            pList = (TUnk7F13ED24 *)(AWorldPropAnimated *)pEntity;
        else
            pList = (TUnk7F13ED24 *)(APropTrigger *)pEntity;

        TString8 strName;
        for (TINT i = 0; i <= 0x20; i++) {
            TString8 strNode = pList->Unk7F13EF18(i);
            strName = strNode;
            if (strName.m_iExcessLen) {
                TPString8 strPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), strName, TNULL);
                ANTWorldEntity *pFound = Unk7F081A3C(strPooled);
                strPooled = TNULL;
                if (pFound)
                    pList->Unk7F13F020(pFound, i);
            } else if (i <= 0) {
                break;
            }
        }
    }
}

void ANTEntityManager::Unk7F081680(void *a_pUnk, TINT a_iUnk)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++)
        it->Unk7F083414(a_pUnk, a_iUnk);
}

ANTWorldEntity *ANTEntityManager::Unk7F081718(TINT a_iId)
{
    ANTWorldEntity *pResult = TNULL;
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it->m_iUnk04 == a_iId) {
            pResult = it;
            break;
        }
    }
    return pResult;
}

ANTWorldEntity *ANTEntityManager::Unk7F081798(const TString8 &a_rName)
{
    ANTWorldEntity *pResult = TNULL;
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it->Unk7F23A12C()->CompareNoCase(a_rName, -1) == 0) {
            pResult = it;
            break;
        }
    }
    return pResult;
}

void ANTEntityManager::Unk7F08186C(TINT a_iKey, TINT a_iCount, TBOOL a_bAdd)
{
    TINT iKey = a_iKey;
    TUnk7F0805A8Tree::Node *pFound = TNULL;
    TUnk7F0805A8Tree::Node *pNode = (TUnk7F0805A8Tree::Node *)m_oTree.m_oRoot.m_pLeft;
    while (pNode != &T2GenericRedBlackTree::ms_oNil) {
        TINT iCmp = pNode->m_Value.m_iKey - iKey;
        if (iCmp == 0) {
            pFound = pNode;
            break;
        }
        pNode = (TUnk7F0805A8Tree::Node *)(iCmp > 0 ? pNode->m_pLeft : pNode->m_pRight);
    }
    TUnk7F0805A8Tree::Node *pEnd;
    m_oTree.Unk7F081C38(&pEnd, &m_oTree);
    if (pFound != pEnd) {
        if (a_bAdd)
            pFound->m_Value.m_iCount += a_iCount;
        else if (pFound->m_Value.m_iCount < a_iCount)
            pFound->m_Value.m_iCount = a_iCount;
        pFound->m_Value.m_iTotal += a_iCount;
    } else {
        TUnk7F0805A8Tree::Node *pInsert;
        TUnk7F0805A8Value value;
        value.m_iKey = iKey;
        value.m_iCount = a_iCount;
        value.m_iTotal = a_iCount;
        TUnk7F0805A8Tree::Unk7F081E4C(&pInsert, &m_oTree, &iKey, value);
    }
}

void ANTEntityManager::Unk7F081990()
{
    TUnk7F0805A8Tree::Node *pNode;
    TUnk7F0805A8Tree::Node *pEnd;
    m_oTree.Unk7F081C38(&pEnd, &m_oTree);
    TUnk80195AE0 *pUnk = TUnk80195AE0::ms_pSingleton;
    TUnk7F0805A8Tree::Unk7F081C00(&pNode, &m_oTree);
    while (pNode != pEnd) {
        Unk7F0C8A98(pNode->m_Value.m_iKey);
        pUnk->Unk7F0C404C(pNode->m_Value.m_iKey, pNode->m_Value.m_iCount);
        pNode = (TUnk7F0805A8Tree::Node *)T2GenericRedBlackTree::GetSuccessorOf(pNode);
    }
    m_oTree.Unk7F081CE0();
}

ANTWorldEntity *ANTEntityManager::Unk7F081A3C(const TPString8 &a_rName)
{
    return ANTWorldEntity::Unk7F0835F0(a_rName);
}

void ANTEntityManager::Unk7F081A60() {}

const TCHAR *ANTEntityManager::UnkStripped02() { return "PowerupMega"; }
const TCHAR *ANTEntityManager::UnkStripped03() { return "healthmega"; }
TFLOAT ANTEntityManager::UnkStripped04() { return 6.0f; }
TFLOAT ANTEntityManager::UnkStripped05() { return 6.0f; }

void ANTEntityManager::Unk7F081A64(TINT a_iUnk)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it->GetClass()->IsA(&APickup2::ms_oClass) && (it->m_ucUnkB8 & 4))
            ((APickup2 *)(ANTWorldEntity *)it)->Unk7F142E48(a_iUnk);
    }
}

TUnk7F0805A8Tree::TUnk7F0805A8Tree(T2Allocator *a_pAllocator)
    : T2RedBlackTree<TUnk7F0805A8Value, TUnk7F0805A8Comparator>(a_pAllocator) {}
TUnk7F0805A8Tree::~TUnk7F0805A8Tree() {}

TUnk7F0805A8Tree::Node **TUnk7F0805A8Tree::Unk7F081C00(Node **a_pOut, T2GenericRedBlackTree *a_pTree)
{
    *a_pOut = (Node *)a_pTree->GetFirstNode();
    return a_pOut;
}

TUnk7F0805A8Tree::Node **TUnk7F0805A8Tree::Unk7F081C38(Node **a_pOut, T2GenericRedBlackTree *a_pTree)
{
    *a_pOut = (Node *)&a_pTree->m_oRoot;
    return a_pOut;
}

TUnk7F0805A8Tree::Node *TUnk7F0805A8Tree::Unk7F081C44(Node **a_pFrom, Node **a_pTo)
{
    Node *pNode = *a_pFrom;
    TBOOL bContinue = (pNode != *a_pTo) ? TTRUE : TFALSE;
    while (bContinue) {
        Node *pNext = (Node *)T2GenericRedBlackTree::GetSuccessorOf(pNode);
        Node *pRemoved = (Node *)DeleteNode(pNode);
        pRemoved->T2GenericRedBlackTreeNode::~T2GenericRedBlackTreeNode();
        m_pAllocator->Free(pRemoved);
        pNode = pNext;
        bContinue = (pNode != *a_pTo) ? TTRUE : TFALSE;
    }
    return pNode;
}

void TUnk7F0805A8Tree::Unk7F081CE0()
{
    Node *pBegin;
    Node *pEnd;
    Unk7F081C00(&pBegin, this);
    Unk7F081C38(&pEnd, this);
    Unk7F081C44(&pBegin, &pEnd);
}

TUnk7F0805A8Tree::Node **TUnk7F0805A8Tree::Unk7F081D34(Node **a_pOut, T2GenericRedBlackTree *a_pTree,
                                                           const TUnk7F0805A8Value &a_rValue)
{
    TUnk7F0805A8Value value = a_rValue;
    TUnk7F0805A8Tree *pTree = (TUnk7F0805A8Tree *)a_pTree;
    Node *pNode = (Node *)pTree->m_pAllocator->Malloc(sizeof(Node));
    if (pNode) {
        new (pNode) T2GenericRedBlackTreeNode();
        pNode->m_Value.m_iKey = value.m_iKey;
        pNode->m_Value.m_iCount = value.m_iCount;
        pNode->m_Value.m_iTotal = value.m_iTotal;
    }
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;
    Node *pInsertTo = (Node *)&pTree->m_oRoot;
    Node *pCurrent = (Node *)pTree->m_oRoot.m_pLeft;
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        pCurrent = (Node *)(pCurrent->m_Value.m_iKey - a_rValue.m_iKey > 0 ? pCurrent->m_pLeft : pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == (Node *)&pTree->m_oRoot || pInsertTo->m_Value.m_iKey - a_rValue.m_iKey > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    a_pTree->Insert(pNode);
    *a_pOut = pNode;
    return a_pOut;
}

TUnk7F0805A8Tree::Node **TUnk7F0805A8Tree::Unk7F081E4C(Node **a_pOut, T2GenericRedBlackTree *a_pTree,
                                                           TINT *a_pKey, const TUnk7F0805A8Value &a_rValue)
{
    TUnk7F0805A8Value value;
    value.m_iKey = *a_pKey;
    value.m_iCount = a_rValue.m_iCount;
    value.m_iTotal = a_rValue.m_iTotal;
    Unk7F081D34(a_pOut, a_pTree, value);
    return a_pOut;
}

// end of unit
