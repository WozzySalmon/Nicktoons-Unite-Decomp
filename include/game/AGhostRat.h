#ifndef GAME_AGHOSTRAT_H
#define GAME_AGHOSTRAT_H

#include "game/AEnemy.h"

// Placeholder for AGhostRat (0x430 bytes, align 16; its constructor is
// fn_7F0F7448). This schedule's ANTEntityComponent owner pointer points at
// this object's AEnemy part (+0x10), and AGhostRat keeps the ghost it is
// paired with at +0x400 (fn_7F0F7E94 reads that object's translation).
class AGhostRat : public AEnemy {
public:
    AGhostRat() __asm__("fn_7F0F7448");

    void Unk7F0F7F00() __asm__("fn_7F0F7F00");

    ANTWorldEntity *m_pUnk400; // 0x400
    TUINT8 m_aUnk404[0x2C];    // 0x404..0x42F
};

#endif
