#ifndef GAME_TUNK7F0B4748_H
#define GAME_TUNK7F0B4748_H

#include "game/TUnk7F1B4744.h"

// The two-word iterator over a node's pointer vector: the element index and
// the vector. fn_7F0B4748 builds the beginning, fn_7F15A7E0 the end (both
// are constructors, written out of line in the original).
class TUnk7F0B4748 {
public:
    TUnk7F0B4748() {}
    TUnk7F0B4748(TUnk7F0B4748Vector *a_pVector) __asm__("fn_7F0B4748");
    TUnk7F0B4748(TUnk7F0B4748Vector *a_pVector, TINT a_iEnd);

    TBOOL operator!=(const TUnk7F0B4748 &a_rOther) const
    {
        return m_iIndex != a_rOther.m_iIndex || m_pVector != a_rOther.m_pVector;
    }

    TINT m_iIndex;                 // 0x0
    TUnk7F0B4748Vector *m_pVector; // 0x4
};

#endif
