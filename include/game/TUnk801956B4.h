#ifndef GAME_TUNK801956B4_H
#define GAME_TUNK801956B4_H

#include "toshi/Defines.h"

// The manager at lbl_801956B4 (vtable at 0xF0). Only the function the main
// menu calls is declared.
class TUnk801956B4 {
public:
    void Unk7F02F098() __asm__("fn_7F02F098");

    static TUnk801956B4 *ms_pSingleton __asm__("lbl_801956B4");

    TUINT8 m_aUnk00[0xEC];
    TINT m_iUnkEC; // 0xEC
};

#endif
