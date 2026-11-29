#ifndef GAME_AJIMMYSCHEDULE_H
#define GAME_AJIMMYSCHEDULE_H

#include "game/APlayerSchedule.h"

// A player schedule for Jimmy (0x60 bytes). The constructor calls the
// APlayerSchedule constructor and sets its vtable; Unk16 overrides the
// parent's slot 15 for the schedule numbered 0x12. The code is in
// src/game/AJimmySchedule.cpp.
class AJimmySchedule : public APlayerSchedule {
    TDECLARE_CLASS();

public:
    AJimmySchedule();

    virtual TBOOL Unk16(TINT a_iUnk) __asm__("fn_7F0AF9AC");

    TUINT8 m_aUnk[0x5c]; // 0x4
};

#endif
