// Unit 0x7F0805A8-0x7F081F8C: ANTEntityManager. The class name comes from
// its TClass; method names keep their original addresses.

#include <new>
#include "toshi/TRenderName.h"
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
#include "game/TUnk7F069A64.h"
#include "game/TUnk7F053798.h"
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
extern void *Unk7F059AFC(void *a_pThis, const TCHAR *a_szName, const TMatrix44 &a_rTransform) __asm__("fn_7F059AFC");
extern void Unk7F05D294(AModelInstance *a_pModel, TFLOAT a_fUnk) __asm__("fn_7F05D294");
extern void Unk7F0C8A98(TINT a_iKey);

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern const TCHAR *lbl_801959D8[2] __asm__("lbl_801959D8");
extern TINT lbl_801959E0 __asm__("lbl_801959E0");
extern const TFLOAT lbl_80197CF0[2] __asm__("lbl_80197CF0");

TDEFINE_CLASS(ANTEntityManager, TObject, 0x10000, 4);

template <> ANTEntityManager *TSingleton<ANTEntityManager>::ms_pSingleton = TNULL;
TINT ANTEntityManager::ms_iUnk04;

ANTEntityManager::ANTEntityManager() : m_oTree(&lbl_80197624)
{
    ms_iUnk04 = 1;
    AEntityHash::ms_pSingleton->Unk7F075F0C(this, -1000.0f, -1000.0f, 1000.0f, 1000.0f,
                                            0xC, 0xC);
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
            m_oEntities.Erase(it);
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
    while (it != T2SList<ANTWorldEntity>::Iterator(m_oEntities.End())) {
        ANTWorldEntity *pEntity = it;
        it++;
        if ((pEntity->m_ucUnkB8 & 4) && (pEntity->TestUnkB8(0x40) || pEntity->m_iUnkCC != 2)) {
            const TVector4 &rPosition = pEntity->m_vTranslation;
            TVector4 vOldPosition;
            vOldPosition = rPosition;
            pEntity->Unk7F082B5C(a_fDeltaTime);
            if (pEntity->m_ucUnkB8 & 4) {
                TFLOAT fX = rPosition.x - vOldPosition.x;
                TFLOAT fZ = rPosition.z - vOldPosition.z;
                if (!(fX * fX + fZ * fZ <= fZero))
                    pSearch->Unk7F075594(pEntity, 0);
            }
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

// Loads a level's entity file: the detail meshes, section volumes and lights
// are handled here, every other entry makes the entity of its class.
// NonMatching: only the stack offsets differ (see FRAMEGAP below).
void ANTEntityManager::Unk7F080B88(const TString8 &a_rName)
{
    m_oTree.Unk7F081CE0();
    TTRB trb;
    trb.SetMemoryFunctions(Unk7F0067F4, Unk7F006820, TNULL);
    trb.Load(a_rName, 0);
    TUnk7F053798::ms_pSingleton->Unk7F05392C();
    TUnk7F069A64List *pTable = (TUnk7F069A64List *)trb.GetSymbolAddress("Main");

    {
        TPString8 strUnk;
        for (TINT i = 0; i < pTable->m_iCount;) {
            TUnk7F069E78 &rEntry = pTable->m_pEntries[i];
            // FRAMEGAP: the original's frame has 32 more bytes here, after
            // strUnk and before the branches' locals (they start at 0x1F0,
            // not 0x1D0); an unused loop-level aggregate that size gives
            // every other instruction.
            if (TStringManager::String8CompareNoCase("ADetailInstanceMesh", rEntry.m_szClassName, -1) == 0) {
                const TCHAR *szModel;
                rEntry.Unk7F06A0F4(szModel, "Model");
                i++;
                TMatrix44 transform = *rEntry.m_pMatrix;
                transform.SetTranslation(*rEntry.m_pVector);
                void *pMesh = TMalloc(0x60, TNULL, TNULL, -1);
                Unk7F059AFC(pMesh, szModel, transform);
            } else if (TStringManager::String8CompareNoCase("AWorldSectionVolume", rEntry.m_szClassName, -1) == 0) {
                TVector4 vDimensions;
                TVector4 vPosition = *rEntry.m_pVector;
                rEntry.Unk7F069EB8(vDimensions, "AABBDimensions");
                TUnk7F0699C0 *pSections = rEntry.Unk7F0699C0("Sections");
                const char **ppNames;
                TINT iCount;
                if (pSections->m_iUnk08 == 7) {
                    ppNames = pSections->m_pUnk10;
                    iCount = pSections->m_iUnk0C;
                } else {
                    ppNames = pSections->m_pUnk10;
                    iCount = 1;
                }
                TUnk80195C50::ms_pSingleton->Unk7F1ABD14(vPosition, vDimensions, ppNames, iCount);
                i++;
            } else if (TStringManager::String8CompareNoCase("ALightAmbient", rEntry.m_szClassName, -1) == 0) {
                TVector4 vRadius;
                rEntry.Unk7F069EB8(vRadius, "Radius");
                i++;
                TINT iRed, iGreen, iBlue;
                rEntry.Unk7F069E58(iRed, "Red");
                rEntry.Unk7F069E58(iGreen, "Green");
                rEntry.Unk7F069E58(iBlue, "Blue");
                vRadius.Abs4();
                TUnk7F053798::ms_pSingleton->Unk7F0538E4(0, vRadius.x, *rEntry.m_pVector, iRed, iGreen, iBlue);
            } else if (TStringManager::String8CompareNoCase("ALightPointSource", rEntry.m_szClassName, -1) == 0) {
                TVector4 vRadius;
                rEntry.Unk7F069EB8(vRadius, "Radius");
                i++;
                TINT iRed, iGreen, iBlue;
                rEntry.Unk7F069E58(iRed, "Red");
                rEntry.Unk7F069E58(iGreen, "Green");
                rEntry.Unk7F069E58(iBlue, "Blue");
                vRadius.Abs4();
                TUnk7F053798::ms_pSingleton->Unk7F0538E4(1, vRadius.x, *rEntry.m_pVector, iRed, iGreen, iBlue);
            } else {
                i++;
                const TClass *pClass = TClass::Find(rEntry.m_szClassName, &ANTWorldEntity::ms_oClass);
                if (pClass) {
                    ANTWorldEntity *pEntity = Unk7F080774((TClass *)pClass);
                    if (rEntry.HasProperties())
                        pEntity->Unk7F0828CC(&rEntry);
                    if (rEntry.HasMatrix()) {
                        TMatrix44 transform = *rEntry.m_pMatrix;
                        Unk7F081A60(transform);
                        pEntity->Unk7F083FF4(transform);
                    }
                    if (rEntry.HasVector())
                        pEntity->Unk7F084118(*rEntry.m_pVector);
                    AEntityHash::ms_pSingleton->Unk7F075594(pEntity, 0);
                }
            }
        }
    }

    for (T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin(); it != m_oEntities.End(); it++)
        it->Unk7F084654();

    Unk7F0811DC();
    trb.Close();
    Unk7F081990();

    TUnk7F05EF50 *pModels = lbl_801958A0;
    for (TINT i = 0; i < lbl_801959E0; i++) {
        if (pModels->Unk7F05F15C(TString8(lbl_801959D8[i]))) {
            AModelInstance *pInstance = lbl_801958A0->Unk7F05F25C(TString8(lbl_801959D8[i]));
            Unk7F05D294(pInstance, lbl_80197CF0[i]);
            lbl_801958A0->Unk7F05F410(pInstance);
        }
    }
}

// Links each prop and trigger to the entities named in its target list
// (up to 33 names; an empty first name is skipped, a later one ends it).
// NonMatching: the inner loop is a 9-block, ~80-insn scheduling region here,
// so the TPString8's zero and the `i > 0` test move up a block; the
// original's loop was over 100 insns and notes at that point.
void ANTEntityManager::Unk7F0811DC()
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it->IsA(&AWorldPropStatic::ms_oClass) == TTRUE ||
            it->IsA(&AWorldPropAnimated::ms_oClass) == TTRUE ||
            it->IsA(&APropTrigger::ms_oClass) == TTRUE ||
            it->IsA(&AEnemyTrigger::ms_oClass) == TTRUE ||
            it->IsA(&ATimer::ms_oClass) == TTRUE ||
            it->IsA(&ATriggerCounter::ms_oClass) == TTRUE) {
            TUnk7F13ED24 *pList;
            if (it->IsA(&AWorldPropStatic::ms_oClass) == TTRUE)
                pList = static_cast<AWorldPropStatic *>((ANTWorldEntity *)it);
            else if (it->IsA(&AWorldPropAnimated::ms_oClass) == TTRUE)
                pList = static_cast<AWorldPropAnimated *>((ANTWorldEntity *)it);
            else if (it->IsA(&APropTrigger::ms_oClass) == TTRUE)
                pList = static_cast<APropTrigger *>((ANTWorldEntity *)it);
            else if (it->IsA(&AEnemyTrigger::ms_oClass) == TTRUE)
                pList = static_cast<AEnemyTrigger *>((ANTWorldEntity *)it);
            else if (it->IsA(&ATimer::ms_oClass) == TTRUE)
                pList = static_cast<ATimer *>((ANTWorldEntity *)it);
            else
                pList = static_cast<ATriggerCounter *>((ANTWorldEntity *)it);

            TString8 strName;
            for (TINT i = 0; i <= 0x20; i++) {
                strName = pList->Unk7F13EF18(i);
                if (strName.Length()) {
                    ANTWorldEntity *pFound = Unk7F081A3C(TPString8::Create(TUnk80196050::GetTPString8Pool(), strName, TNULL));
                    if (pFound)
                        pList->Unk7F13F020(pFound, i);
                } else if (i > 0) {
                    break;
                }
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
    TUnk7F0805A8Tree::Iterator it;
    it = m_oTree.Find(a_iKey);
    if (it != m_oTree.Unk7F081C38()) {
        if (a_bAdd)
            it->GetSecond().m_iCount += a_iCount;
        else if (it->GetSecond().m_iCount < a_iCount)
            it->GetSecond().m_iCount = a_iCount;
        it->GetSecond().m_iTotal += a_iCount;
    } else {
        TUnk7F0805A8Data data;
        data.m_iCount = a_iCount;
        data.m_iTotal = a_iCount;
        m_oTree.Unk7F081E4C(a_iKey, data);
    }
}

void ANTEntityManager::Unk7F081990()
{
    TUnk7F0805A8Tree::Iterator it;
    TUnk7F0805A8Tree::Iterator end = m_oTree.Unk7F081C38();
    TUnk80195AE0 *pUnk = TUnk80195AE0::ms_pSingleton;
    it = m_oTree.Unk7F081C00();
    while (it != end) {
        Unk7F0C8A98(it->m_iKey);
        pUnk->Unk7F0C404C(it->m_iKey, it->m_oData.m_iCount);
        ++it;
    }
    m_oTree.Unk7F081CE0();
}

ANTWorldEntity *ANTEntityManager::Unk7F081A3C(const TPString8 &a_rName)
{
    return ANTWorldEntity::Unk7F0835F0(a_rName);
}

void ANTEntityManager::Unk7F081A60(TMatrix44 &a_rMatrix) {}

const TCHAR *ANTEntityManager::UnkStripped02() { return "PowerupMega"; }
const TCHAR *ANTEntityManager::UnkStripped03() { return "healthmega"; }
TFLOAT ANTEntityManager::UnkStripped04() { return 6.0f; }
TFLOAT ANTEntityManager::UnkStripped05() { return 6.0f; }

void ANTEntityManager::Unk7F081A64(TINT a_iUnk)
{
    T2SList<ANTWorldEntity>::Iterator it = m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = m_oEntities.End();
    for (; it != end; it++) {
        if (it->GetClass()->IsA(&APickup2::ms_oClass) && it->TestUnkB8(4))
            ((APickup2 *)(ANTWorldEntity *)it)->Unk7F142E48(a_iUnk);
    }
}

TUnk7F0805A8Tree::TUnk7F0805A8Tree(T2Allocator *a_pAllocator)
    : T2RedBlackTree<TUnk7F0805A8Value, TUnk7F0805A8Comparator>(a_pAllocator) {}
TUnk7F0805A8Tree::~TUnk7F0805A8Tree() {}

TUnk7F0805A8Tree::Iterator TUnk7F0805A8Tree::Unk7F081C00()
{
    return Iterator(static_cast<Node *>(GetFirstNode()));
}

TUnk7F0805A8Tree::Iterator TUnk7F0805A8Tree::Unk7F081C38()
{
    return Iterator(static_cast<Node *>(&m_oRoot));
}

void TUnk7F0805A8Tree::Unk7F081C44(Iterator *a_pFrom, Iterator *a_pTo)
{
    Iterator it = *a_pFrom;
    while (it != *a_pTo) {
        Node *pNode = it.GetNode();
        ++it;
        Delete(pNode);
    }
}

void TUnk7F0805A8Tree::Unk7F081CE0()
{
    Iterator itBegin = Unk7F081C00();
    Iterator itEnd = Unk7F081C38();
    Unk7F081C44(&itBegin, &itEnd);
}

TUnk7F0805A8Tree::Iterator TUnk7F0805A8Tree::Unk7F081D34(const TUnk7F0805A8Value &a_rValue)
{
    Node *pNode = m_pAllocator->New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        if (TUnk7F0805A8Comparator::Compare(pCurrent->m_Value, a_rValue) > 0)
            pCurrent = static_cast<Node *>(pCurrent->m_pLeft);
        else
            pCurrent = static_cast<Node *>(pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || TUnk7F0805A8Comparator::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

TUnk7F0805A8Tree::Iterator TUnk7F0805A8Tree::Unk7F081E4C(const TINT &a_rKey, const TUnk7F0805A8Data &a_rData)
{
    TUnk7F0805A8Value value(a_rKey, a_rData);
    return Unk7F081D34(value);
}

// end of unit
