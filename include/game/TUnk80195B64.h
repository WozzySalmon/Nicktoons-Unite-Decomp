#ifndef GAME_TUNK80195B64_H
#define GAME_TUNK80195B64_H

#include "toshi/Defines.h"

// The object behind the pointer at lbl_80195B64, as far as the phase-soldier
// behaviour reads it: the three objects at 0, 4 and 8. The first holds an
// int and two floats, the third two floats at 0 and 0x10 and two ints at
// 0x8 and 0xC.
struct TUnk80195B64A {
    TINT m_iUnk0;    // 0x0
    TFLOAT m_fUnk4;  // 0x4
    TFLOAT m_fUnk8;  // 0x8
    TFLOAT m_fUnkC;  // 0xC: APhaseSoldier
    TFLOAT m_fUnk10; // 0x10: APhaseSoldier's slot 121 stores it
};

struct TUnk80195B64B {
    TFLOAT m_fUnk0;  // 0x0: APhaseSoldier's slot 11 passes it to AEnemy's slot 173
    TFLOAT m_fUnk4;  // 0x4: an angle (APhaseSoldier's slot 11)
    TINT m_iUnk8;    // 0x8
    TINT m_iUnkC;    // 0xC
    TFLOAT m_fUnk10; // 0x10
};

struct TUnk80195B64 {
    TUnk80195B64A *m_pUnk0; // 0x0
    TUnk80195B64A *m_pUnk4; // 0x4
    TUnk80195B64B *m_pUnk8; // 0x8
};

extern TUnk80195B64 *g_pUnk80195B64 __asm__("lbl_80195B64");

#endif
