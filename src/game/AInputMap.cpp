// Unit 0x7F0281A8-0x7F0289C8: AInputMap (include/game/AInputMap.h).
#include <new>
#pragma implementation "PPropertyNameDtor.h"
#include "game/AInputMap.h"
#include "toshi/PPropertyNameDtor.h"
#include "game/AGoddardSaveState.h"
#include "game/AApplication.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk7F028174.h"
#include "game/ACheatManager.h"
#include "game/AVibratorManager.h"
#include "game/AVibratorManager.h"
#include "game/AGUISystemView.h"
#include "game/AWeaponManager.h"
#include "game/ALivesManager.h"
#include "game/ATokenManager.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TUtil.h"

TDEFINE_CLASS_NORUNTIME(AInputMap, TObject, 0x10000, 1);

AInputMap::AInputMap(const TPString8 &a_rName)
    : m_Name(a_rName), m_DoodadToCommandMap(&g_oGlobalAllocator)
{
}

AInputMap::~AInputMap()
{
    m_DoodadToCommandMap.Clear();
}

TBOOL AInputMap::LoadFromProperties(PProperties &a_rProperties)
{
    m_DoodadToCommandMap.Clear();
    TQList<PProperty> &rProperties = a_rProperties.GetProperties();
    for (TQList<PProperty>::Iterator it = rProperties.Begin(); it != rProperties.End(); ++it) {
        PProperty &rProperty = *it;
        PPropertyValueArray *pArray = rProperty.GetValue().GetArray();
        TPString8 name = rProperty.GetName().GetName();
        TUINT uiCommand = AInputMapManagerView::ms_pSingleton->GetCommandCode(name);
        for (TINT i = 0; i < pArray->Size(); i++) {
            TPString8 key = pArray->GetValue(i)->GetTPString8();
            TINT iDoodad = AInputMapManagerView::ms_pSingleton->GetDoodadFromKey(key);
            m_DoodadToCommandMap.Insert(iDoodad, uiCommand);
        }
    }
    return TTRUE;
}

AInputMap::Doodad AInputMap::GetCommandDoodad(TINT a_iCommand)
{
    CommandMap::Iterator it;
    it = m_DoodadToCommandMap.Begin();
    while (it != m_DoodadToCommandMap.End()) {
        CommandMap::Node *pNode = it.GetNode();
        TINT iDoodad = pNode->m_Value.m_iDoodad;
        if (a_iCommand == pNode->m_Value.m_iCommand)
            return iDoodad;
        ++it;
    }
    return -1;
}

template <> T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::T2RedBlackTree(T2Allocator *a_pAllocator)
    : T2GenericRedBlackTree(a_pAllocator)
{
}

template <> T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::~T2RedBlackTree()
{
}

AInputMap::CommandMap::CommandMap(T2Allocator *a_pAllocator)
    : T2RedBlackTree<Mapping, Comparator>(a_pAllocator)
{
}

AInputMap::CommandMap::~CommandMap() {}

AInputMap::CommandMap::Iterator AInputMap::CommandMap::Begin()
{
    return Iterator(static_cast<Node *>(GetFirstNode()));
}

AInputMap::CommandMap::Iterator AInputMap::CommandMap::End()
{
    return Iterator(static_cast<Node *>(&m_oRoot));
}

template <> void T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.GetNode();
        ++it;
        Delete(pNode);
    }
}

template <> void T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Clear()
{
    AInputMap::CommandMap *pTree = static_cast<AInputMap::CommandMap *>(this);
    Iterator it = pTree->Begin();
    Iterator end = pTree->End();
    DeleteNodes(&it, &end);
}

template <> T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Iterator T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Insert(const AInputMap::Mapping &a_rValue)
{
    Node *pNode = m_pAllocator->template New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        pCurrent = static_cast<Node *>(
            AInputMap::Comparator::Compare(pCurrent->m_Value, a_rValue) > 0 ? pCurrent->m_pLeft
                                                                           : pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || AInputMap::Comparator::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

AInputMap::CommandMap::Iterator AInputMap::CommandMap::Insert(const TINT &a_rDoodad, const TINT &a_rCommand)
{
    return T2RedBlackTree<Mapping, Comparator>::Insert(Mapping(a_rDoodad, a_rCommand));
}
