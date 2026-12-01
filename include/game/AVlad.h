#ifndef GAME_AVLAD_H
#define GAME_AVLAD_H

#include "toshi/Defines.h"

class TClass;

// Placeholder for Vlad's boss entity (0x510 bytes, parent AEnemyBoss). His
// unit is still a stub; only the two members schedules call are declared.
class AVlad {
public:
    static TClass ms_oClass; // registered in the stub for Vlad
    void Unk7F0F12C0() __asm__("fn_7F0F12C0");
    TFLOAT Unk7F0F12F0() __asm__("fn_7F0F12F0");

    // AVladBehaviour's slots 14 and 35 read these through the owner pointer
    // at the behaviour's +0xC (the ANTCharEntity part of the boss at +0x10).
    TUINT8 m_aUnk00[0x190];
    TINT m_iUnk190; // 0x190 (+0x180 from the owner pointer)
    TUINT8 m_aUnk194[0x414 - 0x194];
    TINT m_iUnk414; // 0x414 (+0x404 from the owner pointer)
    TUINT8 m_aUnk418[0x498 - 0x418];
    TINT m_iUnk498; // 0x498 (+0x488 from the owner pointer; also read as +0x498 through it)
    TUINT8 m_aUnk49C[0x510 - 0x49C];
};

#endif
