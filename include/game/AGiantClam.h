#ifndef GAME_AGIANTCLAM_H
#define GAME_AGIANTCLAM_H

#include "game/AEnemy.h"

class TPString8;

// Placeholder for the giant clam enemy (0x440 bytes), whose own unit is
// game/Unk7F0DFAB0.cpp. Its behaviour's owner pointer is the ANTCharEntity
// part at 0x10, so the word the behaviour reads at +0x420 is m_pUnk430 here.
// The flag at +0x3C4 is AEnemy::m_uiUnk3D4 (bit 3).
class AGiantClam : public AEnemy {
public:
    AGiantClam(const TPString8 &a_rName) __asm__("fn_7F0DFB48");

    TUINT8 m_aUnk400[0x430 - 0x400]; // 0x400..0x42F
    void *m_pUnk430;                 // 0x430: the enemy being handled
};

#endif
