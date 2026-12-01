#ifndef GAME_TUNK8019565C_H
#define GAME_TUNK8019565C_H

#include "toshi/Defines.h"

class TUnk8019565C20;

// The object in lbl_8019565C (the "Main" symbol of huddata.trb, built in
// game/Unk7F015224.cpp). Only the members the decompiled units read.
class TUnk8019565C {
public:
    TUINT8 m_aUnk00[0x1C];
    void *m_pUnk1C; // 0x1C: read by fn_7F01C4FC
    TUnk8019565C20 *m_pUnk20; // 0x20: the player colour/position data
    TUINT8 m_aUnk24[0x8];    // 0x24..0x2B
    void *m_pUnk2C; // 0x2C
    class TUnk8019565C30 *m_pUnk30; // 0x30: another block of huddata data
    TUINT8 m_aUnk34[0x8];
    class TUnk8019565C3C *m_pUnk3C; // 0x3C: colour arrays read by the save-slot state

    TUINT8 m_aUnk40[0x9C]; // 0x40..0xDB
    TFLOAT m_fUnkDC;   // 0xDC
    TUINT8 m_aUnkE0[0x90]; // 0xE0..0x16F
    TFLOAT m_fUnk170;  // 0x170
    TUINT8 m_aUnk174[4]; // 0x174

    TFLOAT m_fUnk178;  // 0x178
    TFLOAT m_fUnk17C;  // 0x17C
    TFLOAT m_fUnk180;  // 0x180
    TFLOAT m_fUnk184;  // 0x184
    TUINT8 m_aUnk188[0x4C]; // 0x188..0x1D3
    TFLOAT m_fUnk1D4;  // 0x1D4
    TFLOAT m_fUnk1D8;  // 0x1D8
    TFLOAT m_fUnk1DC;  // 0x1DC

    static TUnk8019565C *ms_pSingleton __asm__("lbl_8019565C");
};

// The huddata block at TUnk8019565C's 0x20. Only the fields ASandy's
// constructor reads.
class TUnk8019565C20 {
public:
    TUINT8 m_aUnk00[0x28]; // 0x00..0x27
    TFLOAT m_fUnk28;       // 0x28: the icon's y offset
    TFLOAT m_fUnk2C;       // 0x2C: the icon's red component
    TFLOAT m_fUnk30;       // 0x30: green
    TFLOAT m_fUnk34;       // 0x34: blue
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
