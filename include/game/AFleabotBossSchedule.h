#ifndef GAME_AFLEABOTBOSSSCHEDULE_H
#define GAME_AFLEABOTBOSSSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// Fleabot boss's enemy schedule (0x5C bytes). It registers five schedules in
// the table at 0x801295F4 and overrides slots 11, 14-17 of AEnemySchedule.
// The code is in src/game/AFleabotBossSchedule.cpp.
class AFleabotBossSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AFleabotBossSchedule();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    // Stand-in for an inline member removed by the linker (TSTRIPPED).
    static TSTRIPPED TFLOAT StrippedNegOne();

    TINT m_iUnk58; // 0x58: set once the "L13_CS2" sequence has been pushed
};

// The schedule's own definition table.
extern TUnk7F1C27E4Table<5> g_oUnk801295F4;

#endif
