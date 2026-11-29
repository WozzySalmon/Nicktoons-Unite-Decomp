#ifndef GAME_AMINIFLEABOTSCHEDULE_H
#define GAME_AMINIFLEABOTSCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// A mini fleabot's enemy schedule (0x60 bytes). InitialiseClass registers
// the "MiniFleabot_Missile" and "MiniFleabot_Move" schedules in the table at
// 0x80129520. It keeps a random delay in m_fUnk58, stepped by m_iUnk5C.
// The code is in src/game/AMiniFleabotSchedule.cpp.
class AMiniFleabotSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    AMiniFleabotSchedule();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    TFLOAT m_fUnk58; // 0x58
    TINT m_iUnk5C;   // 0x5C

    // Stand-in for an inline member removed by the linker: its -1.0f is
    // in this unit's .rodata but no retained code uses it.
    static TSTRIPPED TFLOAT StrippedNegOne();
};

// The schedule definitions filled by InitialiseClass.
extern TUnk7F1C27E4Table<2> g_oUnk80129520;

#endif
