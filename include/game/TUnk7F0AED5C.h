#ifndef GAME_TUNK7F0AED5C_H
#define GAME_TUNK7F0AED5C_H

#include "toshi/Defines.h"

class APlayerEntity;

// Iterator helpers from game/Unk7F0AE928.cpp: they return an eight-byte
// struct by value (the crclr before each call), holding one pointer. Their
// r3 is the hidden return slot, not an object, so they are free functions.
struct TUnk7F0AED5CIterator {
    void *m_pPtr;
};

// A node in the player list at a behaviour's 0x24: its next pointer is at
// 0 and the player it refers to at 8.
struct TUnk7F0AED5CNode {
    TUnk7F0AED5CNode *m_pNext; // 0x0
    TUINT8 m_aUnk4[4];         // 0x4
    APlayerEntity *m_pPlayer;  // 0x8
};

TUnk7F0AED5CIterator Unk7F0AED5C(void *a_pPtr) __asm__("fn_7F0AED5C");
TUnk7F0AED5CIterator Unk7F0AED6C(void *a_pPtr) __asm__("fn_7F0AED6C");

#endif
