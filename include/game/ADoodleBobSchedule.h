#ifndef GAME_ADOODLEBOBSCHEDULE_H
#define GAME_ADOODLEBOBSCHEDULE_H

#include "game/AAIDefaultSchedules.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"

// The 0x18 bytes at 0x801278F0: a base id followed by one record of the
// default-schedule table (the class registers the schedule numbered 0x7d).
struct TUnk801278F0 {
    TUnk801278F0() { m_iUnk0 = -1; }

    TINT m_iUnk0;
    TUnk7F1C27E4Record m_oRecord;
};

// DoodleBob's AI schedule (0x40 bytes). tools/vtdecl.py against
// lbl_80098010 (AAISchedule) shows that only slots 11, 16 and 17 differ;
// the other slots and all the data come from AAISchedule. The code is in
// game/ADoodleBobSchedule.cpp.
class ADoodleBobSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    ADoodleBobSchedule();
    virtual ~ADoodleBobSchedule(); // slot 3

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    // An inline member the original linker removed: its "" is the four
    // zero bytes after "bad_alloc" in this unit's .rodata (as in AActorGary.h).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *ADoodleBobSchedule::UnkStripped() { return ""; }

extern TUnk801278F0 s_oDoodleBobSchedules;

#endif
