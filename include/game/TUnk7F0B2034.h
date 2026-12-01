#ifndef GAME_TUNK7F0B2034_H
#define GAME_TUNK7F0B2034_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/T2DList.h"

class ANTWorldEntity;
class TUnk7F01FCE8;
class TUnk7F1B4744;

// The out-parameter of fn_7F0A720C: a list node followed by the position
// copied into the search object's +0xFC0 slot.
struct TUnk7F0A720CNode {
    T2GenericDList::Node m_oNode; // 0x0
    TVector4 m_vData; // 0x8
};

// An 8-byte element of the array at +0x4 of the search object: a word and a
// nearby-object pointer (fn_7F0B2668 clears both words).
struct TUnk7F0B2034Pair {
    TINT m_iFirst; // 0x0
    TUnk7F1B4744 *m_pNode; // 0x4
};

// The 0xFE0-byte object at APlayerBehaviour+0x130: the target search state.
// It has no vtable of its own. Its name comes from its compiler-written
// destructor, fn_7F0B2034; the functions are named after their addresses.
class TUnk7F0B2034 {
public:
    void Unk7F0B1FF8();
    ~TUnk7F0B2034();

    void Unk7F0B2070(TUnk7F01FCE8 *a_pUnk, TUnk7F1B4744 *a_pNode, ANTWorldEntity *a_pOwner, void *a_pBehaviour, TFLOAT a_fUnk);
    void Unk7F0B2194();
    void Unk7F0A720C(T2GenericDList::Node *a_pOut) __asm__("fn_7F0A720C");
    void Unk7F0A71D8(T2GenericDList::Node *a_pOut) __asm__("fn_7F0A71D8");
    TBOOL Unk7F0A71EC() __asm__("fn_7F0A71EC");
    TBOOL Unk7F0B21B0();
    void Unk7F0B2668();

    TINT m_iUnk00; // 0x0: number of pairs in the array at 0x4
    TUnk7F0B2034Pair m_aUnk04[0xFA0 / 8]; // 0x4
    TINT m_iUnkFA4; // 0xFA4: index into the node array
    TUnk7F1B4744 **m_papNodesFA8; // 0xFA8: the node array
    void *m_pUnkFAC;        // 0xFAC
    void *m_pUnkFB0;        // 0xFB0
    void *m_pUnkFB4;        // 0xFB4
    TBOOL m_bUnkFB8;        // 0xFB8: a search is active
    TBOOL m_bUnkFBC;        // 0xFBC
    TVector4 m_vUnkFC0;     // 0xFC0
    TUnk7F1B4744 *m_pUnkFD0; // 0xFD0
    TFLOAT m_fUnkFD4;       // 0xFD4
    TUINT8 m_aUnkFD8[0xFE0 - 0xFD8]; // 0xFD8..0xFDF
};

#endif
