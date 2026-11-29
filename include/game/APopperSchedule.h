#ifndef GAME_APOPPERSCHEDULE_H
#define GAME_APOPPERSCHEDULE_H

#include "game/AEnemySchedule.h"

// A popper's enemy schedule (0x58 bytes). InitialiseClass registers the
// schedules 0x6C-0x6E ("Popper_Turn", "Popper_FastMissile",
// "Popper_SlowMissile") in the table at 0x801296F8. The code is in
// src/game/APopperSchedule.cpp.
class APopperSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    APopperSchedule();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    // The slot-17 body reads the delta time in f1; main's shared slot keeps
    // its one-argument declaration, so this member is not an override.
    void Unk7F105E08(TINT a_iUnk, TFLOAT a_fDeltaTime);

    // Stand-in for an inline member removed by the original linker; it emits
    // the -1.0f that follows the two constants used by the overrides.
    static TSTRIPPED TFLOAT StrippedConstant();
};

#endif
