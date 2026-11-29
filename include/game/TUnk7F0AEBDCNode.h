#ifndef GAME_TUNK7F0AEBDCNODE_H
#define GAME_TUNK7F0AEBDCNODE_H

class ANTCharEntity;

// A node in the character list at 0x24 of an AI behaviour. The list template
// T2DList<TUnk7F0AEBDCNode> walks next/prev at 0/4; this node's entity pointer
// is at 0x8, which fn_7F0AEBDC reads.
class TUnk7F0AEBDCNode {
public:
    void *m_pNext; // 0x0
    void *m_pPrev; // 0x4
    ANTCharEntity *m_pUnk08; // 0x8
};

#endif
