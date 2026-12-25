#ifndef GAME_AAIENEMYNODE_H
#define GAME_AAIENEMYNODE_H

#include "toshi/T2DList.h"

class ANTCharEntity;

// A node in the character list at 0x24 of an AI behaviour. The list template
// T2DList<AAIEnemyNode> walks next/prev at 0/4; this node's entity pointer
// is at 0x8, which ADannyBehaviour::FindBestEnemy reads.
class AAIEnemyNode : public T2DList<AAIEnemyNode>::Node {
public:
    ANTCharEntity *m_pEnemy; // 0x8
    TFLOAT m_fTimeSinceSeen;         // 0xC: ADoomsdayTrooperBehaviour's slot 14 reads this
};

// The doubly linked player list at 0x24 of an AI behaviour. Its IsEmpty
// copy is AAIEnemyList::IsEmpty, which tests the root node in place.
class AAIEnemyList : public T2DList<AAIEnemyNode> {
public:
    bool IsEmpty() const;
};

#endif
