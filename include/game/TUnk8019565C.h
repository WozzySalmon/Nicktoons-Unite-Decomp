#ifndef GAME_TUNK8019565C_H
#define GAME_TUNK8019565C_H

#include "toshi/Defines.h"

// The object in lbl_8019565C (the "Main" symbol of huddata.trb, built in
// game/Unk7F015224.cpp). Only the members the decompiled units read.
class TUnk8019565C {
public:
    TUINT8 m_aUnk00[0x1C];
    void *m_pUnk1C; // 0x1C: read by fn_7F01C4FC

    static TUnk8019565C *ms_pSingleton __asm__("lbl_8019565C");
};

#endif
