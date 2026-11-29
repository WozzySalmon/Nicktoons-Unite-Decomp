#ifndef GAME_AGODDARDISDSCHEDULE_H
#define GAME_AGODDARDISDSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"
#include "game/AAIBehaviour.h"
#include "game/AGoddardISD.h"
#include "game/TUnk80195B4C.h"

// Goddard's enemy schedule (0x58 bytes, no data of its own). Its
// InitialiseClass registers four schedules in the table at 0x80128E84; the
// overrides handle the task ids 0x10, 0x71-0x75 and forward the rest to
// AEnemySchedule. The code is in src/game/AGoddardISDSchedule.cpp.
class AGoddardISDSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AGoddardISDSchedule();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
    virtual TFLOAT Unk7F0C7600(); // slot 19

    // fn_7F1C17FC adds the table of task ids to the schedule's 0x18 object.
    void Unk7F1C17FC(TINT a_iUnk, const TINT *a_pTasks, TINT a_iCount) __asm__("fn_7F1C17FC");

    // Stand-ins for inline member functions removed by the linker: their
    // float constants are in this unit's .rodata but no retained code uses
    // them.
    static TSTRIPPED TFLOAT StrippedNegOne();
    static TSTRIPPED TFLOAT StrippedZero();
};

// The schedule definitions filled by InitialiseClass.
extern TUnk7F1C27E4Table<4> g_oUnk80128E84;

#endif
