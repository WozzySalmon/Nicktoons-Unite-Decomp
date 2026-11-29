#ifndef GAME_ASYNDICATEGRUNT_SCHEDULE_H
#define GAME_ASYNDICATEGRUNT_SCHEDULE_H

#include "toshi/Defines.h"
#include "game/AEnemySchedule.h"

// The syndicate grunt's enemy schedule (0x58 bytes, no data of its own).
// Its InitialiseClass registers six schedules in the table at 0x80128100;
// the code is in src/game/ASyndicateGruntSchedule.cpp.
class ASyndicateGruntSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    ASyndicateGruntSchedule();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
    // The original's slot-17 code also reads a delta time in f1, which the
    // shared declaration does not have; its body is kept under its address.
    void Unk7F0CCB68(TINT a_iUnk, TFLOAT a_fUnk);
    virtual TFLOAT Unk7F0C7600(); // slot 19
    virtual TBOOL Unk7F0CCEA0(); // slot 27

    // The unused 0.5f between the slot-19 constant and the vtable.
    static TSTRIPPED TFLOAT StrippedHalf();
};

extern TUnk7F1C27E4Table<6> g_oUnk80128100;

#endif
