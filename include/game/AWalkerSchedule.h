#ifndef GAME_AWALKERSCHEDULE_H
#define GAME_AWALKERSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// The walking enemy's schedule (0x5C bytes, parent AEnemySchedule). It
// registers five schedules (ids 0x55-0x59: Summon, JumpSlam, Charge,
// GhostBlast, Teleport) in the table at 0x80129240. The code is in
// src/game/AWalkerSchedule.cpp.
class AWalkerSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AWalkerSchedule();

    void Unk7F0F71C4();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    // Stand-in for an inline member removed by the linker (TSTRIPPED).
    static TSTRIPPED TFLOAT StrippedNegOne();

    // The four zero bytes after "bad_alloc" are this inline member's empty
    // string; the function itself was removed by the original's linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    TFLOAT m_fUnk58; // 0x58
};

// The schedule's own definition table.
extern TUnk7F1C27E4Table<5> g_oUnk80129240;

inline const TCHAR *AWalkerSchedule::UnkStripped() { return ""; }

#endif
