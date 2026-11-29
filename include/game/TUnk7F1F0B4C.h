#ifndef GAME_TUNK7F1F0B4C_H
#define GAME_TUNK7F1F0B4C_H

#include "toshi/TVector4.h"

// The 8-byte objects in AShieldVlad's array at 0x180, named after
// fn_7F1F0B4C, which is not a constructor (it reads the model at 0x0 before
// writing anything). Both functions ignore the vector their caller passes,
// but the original calls set r4.
class TUnk7F1F0B4C {
public:
    void Unk7F1F0B4C(const TVector4 &a_rcVec) __asm__("fn_7F1F0B4C");
    void Unk7F1F0C98(const TVector4 &a_rcVec) __asm__("fn_7F1F0C98");

    void *m_pUnk0; // 0x00
    TFLOAT m_fUnk4; // 0x04
};

#endif
