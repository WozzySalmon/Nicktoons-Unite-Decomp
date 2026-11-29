#ifndef GAME_AVLADSCHEDULE_H
#define GAME_AVLADSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// Vlad's enemy schedule (0x58 bytes, no data of its own). InitialiseClass
// registers five schedules ("Vlad_Summon", "_Shield", "_Teleport", "_Cluster",
// "_Missile") in the table at 0x8012913C. The code is in
// src/game/AVladSchedule.cpp.
class AVladSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    virtual ~AVladSchedule() {} // slot 3, written out of line in this unit

    AVladSchedule();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    // Stand-ins for inline members removed by the linker (TSTRIPPED).
    static TSTRIPPED TFLOAT StrippedConstant();
    static TSTRIPPED void StrippedTasks();
};

// The schedule-definition table at lbl_8012913C (five records, ids 0x4F-0x53).
extern TUnk7F1C27E4Table<5> g_oUnk8012913C;
extern const TINT lbl_80197E40 __asm__("lbl_80197E40");

#endif
