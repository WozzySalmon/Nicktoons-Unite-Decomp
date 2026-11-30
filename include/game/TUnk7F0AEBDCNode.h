#ifndef GAME_TUNK7F0AEBDCNODE_H
#define GAME_TUNK7F0AEBDCNODE_H

#include "toshi/T2DList.h"

class ANTCharEntity;

// A node in the character list at 0x24 of an AI behaviour. The list template
// T2DList<TUnk7F0AEBDCNode> walks next/prev at 0/4; this node's entity pointer
// is at 0x8, which fn_7F0AEBDC reads.
class TUnk7F0AEBDCNode {
public:
    void *m_pNext; // 0x0
    void *m_pPrev; // 0x4
    ANTCharEntity *m_pUnk08; // 0x8
    TFLOAT m_fUnk0C;         // 0xC: ADoomsdayTrooperBehaviour's slot 14 reads this
};

// The doubly linked player list at 0x24 of an AI behaviour. Its IsEmpty
// copy is fn_7F00FC90, which tests the root node in place.
class TUnk7F0AEBDCNodeList : public T2DList<TUnk7F0AEBDCNode> {
public:
    TBOOL IsEmpty() const __asm__("fn_7F00FC90");
};

#endif
