#ifndef GAME_AVLAD_H
#define GAME_AVLAD_H

#include "toshi/Defines.h"

// Placeholder for Vlad's boss entity (0x510 bytes, parent AEnemyBoss). His
// unit is still a stub; only the two members schedules call are declared.
class AVlad {
public:
    void Unk7F0F12C0() __asm__("fn_7F0F12C0");
    TFLOAT Unk7F0F12F0() __asm__("fn_7F0F12F0");
};

#endif
