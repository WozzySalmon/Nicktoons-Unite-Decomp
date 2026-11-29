#ifndef GAME_ACALAMITOUS_SCHEDULE_H
#define GAME_ACALAMITOUS_SCHEDULE_H

#include "game/AEnemySchedule.h"

// Calamitous's enemy schedule. InitialiseClass registers the eight schedules
// (Calamitous_Stage1..Stage4B, _Cycle, _Stunned and _Summon) in the table at
// 0x80129E44; the three overrides handle the task ids 0xAB..0xB1.
// The code is in src/game/ACalamitousSchedule.cpp.
class ACalamitousSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    ACalamitousSchedule();
    virtual ~ACalamitousSchedule();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    // Stand-in for a function the original linker removed; only its
    // -1.0f stays in .rodata.
    static TSTRIPPED TFLOAT UnkStrippedConstant();
};

#endif
