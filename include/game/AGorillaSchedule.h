#ifndef GAME_AGORILLASCHEDULE_H
#define GAME_AGORILLASCHEDULE_H

#include "game/AAISchedule.h"
#include "game/TUnk7F1C27E4.h"

// A gorilla's enemy-independent schedule (0x40 bytes, no data of its own).
// InitialiseClass registers one schedule "GorillaSchedule_Recoil" (id 0x88)
// in the table at 0x8012C884. The code is in src/game/AGorillaSchedule.cpp.
class AGorillaSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    AGorillaSchedule();
    virtual ~AGorillaSchedule() {}

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17

    TBOOL Unk7F1A9AEC();

    // An inline member the original linker removed: its "" is the four
    // zero bytes after "bad_alloc" in this unit's .rodata (as in AActorGary.h).
    const TCHAR *UnkStripped() TSTRIPPED;
};

inline const TCHAR *AGorillaSchedule::UnkStripped() { return ""; }

// The single schedule definition built by InitialiseClass.
extern TUnk7F1C27E4Table<1> g_oUnk8012C884;

#endif
