#ifndef GAME_TUNK8019565C_H
#define GAME_TUNK8019565C_H

#include "toshi/Defines.h"

// The object in lbl_8019565C (the "Main" symbol of huddata.trb, built in
// game/Unk7F015224.cpp). Only the members the decompiled units read.
class TUnk8019565C {
public:
    TUINT8 m_aUnk00[0x1C];
    void *m_pUnk1C; // 0x1C: read by fn_7F01C4FC
    TUINT8 m_aUnk20[0xC];
    void *m_pUnk2C; // 0x2C
    class TUnk8019565C30 *m_pUnk30; // 0x30: another block of huddata data
    TUINT8 m_aUnk34[0x8];
    class TUnk8019565C3C *m_pUnk3C; // 0x3C: colour arrays read by the save-slot state

    static TUnk8019565C *ms_pSingleton __asm__("lbl_8019565C");
};

// The huddata block at TUnk8019565C's 0x30. Only the members the decompiled
// units read.
class TUnk8019565C30 {
public:
    TUINT8 m_aUnk00[0x20];
    TFLOAT m_fUnk20, m_fUnk24, m_fUnk28; // the save-slot title colour
    TUINT8 m_aUnk2C[0x2C];
    TFLOAT m_fUnk58; // 0x58: the message time AActorBoxGhost uses
    TFLOAT m_fUnk5C; // 0x5C: how long APropTriggerText shows its message
    TUINT8 m_aUnk60[4]; // 0x60
    TFLOAT m_fUnk64;    // 0x64: the question-mark message's time
};

#endif
