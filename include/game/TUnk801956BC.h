#ifndef GAME_TUNK801956BC_H
#define GAME_TUNK801956BC_H

#include "toshi/Defines.h"

class TUnk801956BC {
public:
    void *Unk7F02FDA0() __asm__("fn_7F02FDA0");
    TBOOL Unk7F02FE44(TINT a_iUnk, void **a_pp0, void **a_pp1) __asm__("fn_7F02FE44");
    static TUnk801956BC *ms_pSingleton __asm__("lbl_801956BC");

    TINT m_iUnk00; // 0x0: the command's flags, read by AInputMap::Unk7F027F20
};

#endif
