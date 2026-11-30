#ifndef GAME_AJELLYFISHSCHEDULE_H
#define GAME_AJELLYFISHSCHEDULE_H

#include "game/AAISchedule.h"
#include "game/TUnk7F1C27E4.h"
#include "toshi/TVector4.h"

// A jellyfish's schedule (0x40 bytes), an AAISchedule rather than an enemy
// schedule. InitialiseClass registers six schedules in the table at
// 0x801286BC. The code is in src/game/AJellyFishSchedule.cpp.
class AJellyFishSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    AJellyFishSchedule();

    // Returns the entity that owns this schedule (m_pUnk0C).
    class AJellyFish *Unk7F0D5D20() const;

    // Stand-in for an empty string the original's .rodata keeps after
    // "bad_alloc"; the function that used it was stripped by the linker.
    const TCHAR *UnkStripped() TSTRIPPED;

    virtual void Unk8(); // slot 8
    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual void Unk7F1C0C58(TINT a_iUnk, TBOOL a_bUnk); // slot 15
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
};

// The schedule definitions filled by InitialiseClass (six records).
extern TUnk7F1C27E4Table<6> g_oUnk801286BC;

// The goal position attached to a schedule id; AJellyFish reads it in its
// slot 11 and its movement helper (fn_7F12A1E4).
TVector4 Unk7F12A1E4(TINT a_iUnk) __asm__("fn_7F12A1E4");

inline const TCHAR *AJellyFishSchedule::UnkStripped() { return ""; }

#endif
