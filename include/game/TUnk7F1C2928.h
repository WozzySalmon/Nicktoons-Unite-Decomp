#ifndef GAME_TUNK7F1C2928_H
#define GAME_TUNK7F1C2928_H

#include "toshi/Defines.h"
#include "toshi/T2DList.h"

class TUnk7F0AEBDCNode;
class ANTCharEntity;

// A node of TUnk7F1C2928's lists (0x14 bytes, TMalloc'd by CreatePool).
class TUnk7F1C2928Node : public T2DList<TUnk7F1C2928Node>::Node {
public:
    ~TUnk7F1C2928Node() {}

    ANTCharEntity *m_pUnk8; // 0x8: the key
    TINT m_iUnkC;           // 0xC: how many times it was added
    TINT m_iUnk10;          // 0x10: the state set by SetAttackState
};

// The 0x10-byte target registry built by fn_7F1C2928 and used by the
// behaviours' slot 40: the entities in use, counted, are in the first list,
// and a pool of eight spare nodes (made by CreatePool) is in the second.
class TUnk7F1C2928 {
public:
    TUnk7F1C2928();
    ~TUnk7F1C2928();

    void CreatePool();
    void DestroyPool();
    void AddRef(ANTCharEntity *a_pEntity);
    void RemoveRef(ANTCharEntity *a_pEntity);
    TBOOL IsTaken(ANTCharEntity *a_pEntity);
    TINT GetCount(ANTCharEntity *a_pEntity);
    TINT GetAttackState(ANTCharEntity *a_pEntity);
    void SetAttackState(ANTCharEntity *a_pEntity, TINT a_iState);

    T2DList<TUnk7F1C2928Node> m_oUsed;  // 0x0
    T2DList<TUnk7F1C2928Node> m_oSpare; // 0x8
};

extern TUnk7F1C2928 g_oUnk801294E0;
extern TUnk7F1C2928 g_oUnk80128060;

#endif
