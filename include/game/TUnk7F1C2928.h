#ifndef GAME_TUNK7F1C2928_H
#define GAME_TUNK7F1C2928_H

#include "toshi/Defines.h"
#include "toshi/T2DList.h"

class TUnk7F0AEBDCNode;
class ANTCharEntity;

// A node of TUnk7F1C2928's lists (0x14 bytes, TMalloc'd by Unk7F1C296C).
class TUnk7F1C2928Node : public T2DList<TUnk7F1C2928Node>::Node {
public:
    ~TUnk7F1C2928Node() {}

    ANTCharEntity *m_pUnk8; // 0x8: the key
    TINT m_iUnkC;           // 0xC: how many times it was added
    TINT m_iUnk10;          // 0x10: the state set by Unk7F1C2BC4
};

// The 0x10-byte target registry built by fn_7F1C2928 and used by the
// behaviours' slot 40: the entities in use, counted, are in the first list,
// and a pool of eight spare nodes (made by Unk7F1C296C) is in the second.
class TUnk7F1C2928 {
public:
    TUnk7F1C2928() __asm__("fn_7F1C2928");
    ~TUnk7F1C2928();

    void Unk7F1C296C() __asm__("fn_7F1C296C");
    void Unk7F1C29DC() __asm__("fn_7F1C29DC");
    void Unk7F1C2C54(ANTCharEntity *a_pEntity) __asm__("fn_7F1C2C54");
    void Unk7F1C2D34(ANTCharEntity *a_pEntity) __asm__("fn_7F1C2D34");
    TBOOL Unk7F1C2A14(ANTCharEntity *a_pEntity) __asm__("fn_7F1C2A14");
    TINT Unk7F1C2AA4(ANTCharEntity *a_pEntity) __asm__("fn_7F1C2AA4");
    TINT Unk7F1C2B34(ANTCharEntity *a_pEntity) __asm__("fn_7F1C2B34");
    void Unk7F1C2BC4(ANTCharEntity *a_pEntity, TINT a_iState) __asm__("fn_7F1C2BC4");

    T2DList<TUnk7F1C2928Node> m_oUsed;  // 0x0
    T2DList<TUnk7F1C2928Node> m_oSpare; // 0x8
};

extern TUnk7F1C2928 g_oUnk801294E0;
extern TUnk7F1C2928 g_oUnk80128060;

#endif
