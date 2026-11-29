#ifndef GAME_ASANYESCORTSCHEDULE_H
#define GAME_ASANYESCORTSCHEDULE_H

#include "game/AAISchedule.h"

// A schedule for Sandy's escort section (0x40 bytes, no data of its own).
// Slot 11 returns the default-table record for 0x77/0x78 and this class's
// record for 0x79; slots 14, 16 and 17 change the escort's movement and
// reaction to those schedules. The code is in
// src/game/ASanyEscortSchedule.cpp.
class ASanyEscortSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    ASanyEscortSchedule();
    virtual ~ASanyEscortSchedule() {} // slot 3, emitted after the static initialiser

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
};

#endif
