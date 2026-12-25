#ifndef GAME_AINPUTMAP_H
#define GAME_AINPUTMAP_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"
#include "toshi/PPropertyName.h"
#include "toshi/T2RedBlackTree.h"
#include "toshi/TInputInterface.h"
#include "toshi/TModel.h"

class PProperties;

// AInputMap as in OpenBarnyard: a name and a red-black tree whose nodes hold
// an input doodad and the command bound to it. The tree is walked by the
// out-of-line Begin/End copies below.
class AInputMap : public TObject {
    TDECLARE_CLASS();

public:
    typedef TInputDevice::Doodad Doodad;

    struct Mapping {
        Mapping() {}
        Mapping(Doodad a_iDoodad, TINT a_iCommand) : m_iDoodad(a_iDoodad)
        {
            m_iCommand = a_iCommand;
        }
        Mapping(const Mapping &a_rOther) : m_iDoodad(a_rOther.m_iDoodad)
        {
            m_iCommand = a_rOther.m_iCommand;
        }

        Doodad m_iDoodad; // 0x0
        TINT m_iCommand;  // 0x4
    };

    AInputMap(const TPString8 &a_rName);
    virtual ~AInputMap();

    TBOOL LoadFromProperties(PProperties &a_rProperties);
    Doodad GetCommandDoodad(TINT a_iCommand);

    struct Comparator {
        static TINT Compare(const Mapping &a_rFirst, const Mapping &a_rSecond)
        {
            return a_rFirst.m_iDoodad - a_rSecond.m_iDoodad;
        }
    };

    class CommandMap : public T2RedBlackTree<Mapping, Comparator> {
    public:
        CommandMap(T2Allocator *a_pAllocator);
        ~CommandMap();

        Iterator Begin();
        Iterator End();
        Iterator Insert(const TINT &a_rDoodad, const TINT &a_rCommand);

        static TINT CompareDoodads(const Doodad &a_riFirst, const Doodad &a_riSecond) { return a_riFirst - a_riSecond; }
        // By value and with the key first: the key's copy is what makes the walk
        // below read the left child again (AInputMapManager::GetEventCommands).
        static TINT CompareToKey(Doodad a_iKey, Doodad a_iDoodad) { return CompareDoodads(a_iDoodad, a_iKey); }

        // The last binding of a doodad, and the next binding of the same
        // doodad after a_pNode (OpenBarnyard's T2Map::FindLast/FindNext;
        // AInputMapManager::GetEventCommands).
        Iterator FindLast(Doodad a_iDoodad) const
        {
            const Doodad &rDoodad = a_iDoodad;
            Node *pNode = static_cast<Node *>(m_oRoot.m_pLeft);
            while (pNode != &ms_oNil) {
                TINT iCmp = CompareDoodads(pNode->m_Value.m_iDoodad, rDoodad);
                if (iCmp == 0) {
                    // On to the leftmost node with the same doodad
                    while (pNode->m_pLeft != &ms_oNil &&
                           CompareToKey(rDoodad, static_cast<Node *>(pNode->m_pLeft)->m_Value.m_iDoodad) == 0)
                        pNode = static_cast<Node *>(pNode->m_pLeft);
                    Iterator it(pNode);
                    return it;
                }
                pNode = static_cast<Node *>(iCmp > 0 ? pNode->m_pLeft : pNode->m_pRight);
            }
            return static_cast<Node *>(&m_oRoot);
        }
        Iterator FindNext(Node *a_pNode, Doodad a_iDoodad) const
        {
            Node *pNext = static_cast<Node *>(GetSuccessorOf(a_pNode));
            if (pNext->m_Value.m_iDoodad == a_iDoodad) {
                Iterator it(pNext);
                return it;
            }
            return static_cast<Node *>(&m_oRoot);
        }
    };

    TPString8 m_Name; // 0x04
    CommandMap m_DoodadToCommandMap; // 0x08
};

// The copies of these template functions in this unit are explicit
// specialisations, so that they are emitted with the game's order and names.
template <>
T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::T2RedBlackTree(T2Allocator *);
template <>
T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::~T2RedBlackTree();
template <>
void T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::DeleteNodes(
    T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Iterator *,
    T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Iterator *);
template <>
void T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Clear();
template <>
T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Iterator
T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Insert(const AInputMap::Mapping &);

#endif
