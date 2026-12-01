#ifndef GAME_TUNK7F1B4744_H
#define GAME_TUNK7F1B4744_H

#include "toshi/TVector4.h"
#include "toshi/T2SList.h"

class TUnk7F1B4744;

// A link between two AI nodes (OpenToshi's AAILink), 0x14 bytes: an
// element of the network's link list (game/AAINetwork.cpp) and of each
// node's link vector.
class TUnk7F15A3D4 : public T2SList<TUnk7F15A3D4>::Node {
public:
    TUnk7F15A3D4(TUnk7F1B4744 *a_pNodeA, TUnk7F1B4744 *a_pNodeB)
    {
        m_pUnk4 = a_pNodeA;
        m_pUnk8 = a_pNodeB;
        m_uFlags0C = 0;
        m_uiMoveType = 0;
    }

    TBOOL IsFlagged(TUINT8 a_uiFlag) const { return (m_uFlags0C & a_uiFlag) != 0; }

    // The link's stale test (OpenToshi's IsStaleImp), in game/AAISteer.cpp.
    TBOOL IsStaleImp() __asm__("fn_7F1B4A70");

    TUnk7F1B4744 *m_pUnk4;     // 0x4: node A
    TUnk7F1B4744 *m_pUnk8;     // 0x8: node B
    TUINT8 m_uFlags0C;         // 0xC
    TUINT8 m_uiMoveType;       // 0xD: 1 = jump
    TUINT8 m_aUnk0E[2];        // 0xE..0xF
    TFLOAT m_fUnk10;           // 0x10
};

// The vector of pointers held by a steering node at +0x20.
class TUnk7F0B4748Vector {
public:
    TUINT8 m_aUnk00[0x8];        // 0x0..0x7
    TINT m_iNumElements;         // 0x8
    TUINT8 m_aUnk0C[0x4];        // 0xC..0xF
    TUnk7F15A3D4 **m_pElements;       // 0x10
};

// A node of the AI network (OpenToshi's AAINode), 0x40 bytes: an element
// of the network's node list (game/AAINetwork.cpp). Its own functions are
// in game/AAISteer.cpp and not decompiled yet.
class TUnk7F1B4744 : public T2SList<TUnk7F1B4744>::Node {
public:
    TUnk7F1B4744(TUINT16 a_uiID, TUINT8 a_uiNumLinks) __asm__("fn_7F1B4744");
    ~TUnk7F1B4744();

    void AddLink(TUnk7F15A3D4 *a_pLink) __asm__("fn_7F1B4860");
    void RemoveLink(TUnk7F15A3D4 *a_pLink) __asm__("fn_7F1B48EC");
    TUnk7F15A3D4 *GetLinkTo(TUnk7F1B4744 *a_pNode) __asm__("fn_7F1B498C");

    TUINT8 m_aUnk04[0xC];         // 0x04..0x0F
    TVector4 m_vUnk10;            // 0x10: the node's position/speed
    TUnk7F0B4748Vector m_oVector20; // 0x20..0x33
    TUINT8 m_aUnk34[0x4];         // 0x34..0x37
    TUINT16 m_uFlags38;           // 0x38
    TUINT8 m_uc3A;                // 0x3A
    TUINT8 m_aUnk3B;              // 0x3B
    TUINT16 m_uFlags3C;           // 0x3C
    TUINT8 m_aUnk3E[0x2];         // 0x3E..0x3F
};

#endif
