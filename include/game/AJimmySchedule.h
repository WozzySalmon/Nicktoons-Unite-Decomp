#ifndef GAME_AJIMMYSCHEDULE_H
#define GAME_AJIMMYSCHEDULE_H

#include "game/APlayerSchedule.h"

// A player schedule for Jimmy (0x60 bytes, no data of its own). The
// constructor calls the APlayerSchedule constructor and sets its vtable;
// slot 16 (Unk7F1C0EC0) changes the parent's for the schedule numbered 0x12.
// The code is in src/game/AJimmySchedule.cpp.
class AJimmySchedule : public APlayerSchedule {
    TDECLARE_CLASS();

public:
    AJimmySchedule();

    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk) __asm__("fn_7F0AF9AC"); // slot 16
};

#endif
