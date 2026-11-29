#ifndef GAME_APLANKTONSCHEDULE_H
#define GAME_APLANKTONSCHEDULE_H

#include "game/AEnemySchedule.h"

// The plankton's enemy schedule (0x58 bytes). InitialiseClass registers five
// schedules in the table at 0x80129924, ids 0x8A..0x8E. The code is in
// src/game/APlanktonSchedule.cpp.
class APlanktonSchedule : public AEnemySchedule {
    TDECLARE_CLASS();

public:
    APlanktonSchedule();

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    // Slot 17: the original's function reads a float in f1, which the
    // shared AEnemySchedule.h declaration does not have; see notes.md.
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
    virtual TFLOAT Unk7F0C7600(); // slot 19

    // Stand-ins for inline members removed by the linker (TSTRIPPED): they
    // emit the -1.0f and the "centreway" string left in this unit's .rodata.
    static TSTRIPPED TFLOAT StrippedConstant();
    static TSTRIPPED void StrippedString();
};

inline void APlanktonSchedule::StrippedString()
{
    const TCHAR *szCentreway = "centreway";
    (void)szCentreway;
}

#endif
