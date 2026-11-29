#ifndef GAME_AZOMBIESCHEDULE_H
#define GAME_AZOMBIESCHEDULE_H

#include "game/AAISchedule.h"
#include "game/TUnk7F1C27E4.h"

class AAIBehaviour;

// A zombie's AI schedule (0x44 bytes): AAISchedule plus the random delay in
// m_fUnk40. InitialiseClass registers the eight "ZombieSchedule_*" schedules
// (0x7F..0x86) in the table at 0x8012C6D8. The code is in
// src/game/AZombieSchedule.cpp.
class AZombieSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    AZombieSchedule();
    virtual ~AZombieSchedule(); // slot 7: inline, its code is in this unit

    virtual void *Unk7F1C1D6C(TINT a_iUnk); // slot 11
    virtual void Unk7F1C0B78(TINT a_iUnk, TBOOL a_bUnk); // slot 14
    virtual TBOOL Unk7F1C0EC0(TINT a_iUnk); // slot 16
    virtual void Unk7F1C0358(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
    virtual void Unk7F1A7EB0(TINT a_iUnk); // slot 18

    // The two one-instruction helpers in this unit.
    void *Unk7F1A76E4();
    AAIBehaviour *Unk7F1A76EC();

    TFLOAT m_fUnk40; // 0x40: delay set by slot 16, tested by slot 17

    // Stand-in for an inline member removed by the linker: its -1.0f is in
    // this unit's .rodata but no retained code uses it.
    static TSTRIPPED TFLOAT StrippedNegOne();
};

inline AZombieSchedule::~AZombieSchedule() {}

extern TUnk7F1C27E4Table<8> g_oUnk8012C6D8;

#endif
