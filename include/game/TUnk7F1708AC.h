#ifndef GAME_TUNK7F1708AC_H
#define GAME_TUNK7F1708AC_H

#include "toshi/Defines.h"

// The 0x14-byte entries of the 0x100-element local table the collision search
// in fn_7F170758 initialises. The table is unused afterwards, but the
// constructor's writes are all the original emits.
class TUnk7F1708AC {
public:
    TUnk7F1708AC()
        : m_i00(0)
        , m_i04(-1)
        , m_i08(-1)
        , m_f0C(-1.0f)
        , m_i10(0)
    {
    }

    TINT m_i00;  // 0x00
    TINT m_i04;  // 0x04
    TINT m_i08;  // 0x08
    TFLOAT m_f0C; // 0x0C
    TINT m_i10;  // 0x10
};

#endif
