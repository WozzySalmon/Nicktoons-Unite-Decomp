#ifndef GAME_AGODDARDISD_H
#define GAME_AGODDARDISD_H

#include "game/AEnemy.h"

// Placeholder for Goddard's enemy (0x500 bytes, TClass registered in
// game/Unk7F0E86AC.cpp). The schedule reaches its ANTCharEntity part and
// calls Unk7F0E9BCC on it; only that member and the word at 0x400 are
// declared here. The class is not constructed in this unit.
class AGoddardISD : public AEnemy {
public:
    AGoddardISD();

    void Unk7F0E9BCC() __asm__("fn_7F0E9BCC");

    TINT m_iUnk400;           // 0x400: cleared by the schedule
    TUINT8 m_aUnk404[0xFC];   // 0x404..0x4FF
};

#endif
