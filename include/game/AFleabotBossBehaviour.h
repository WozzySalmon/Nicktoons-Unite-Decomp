#ifndef GAME_AFLEABOTBOSSBEHAVIOUR_H
#define GAME_AFLEABOTBOSSBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/ABossData.h"

// Fleabot boss's AI behaviour (0x120 bytes, like its parent). It keeps the
// schedules informed of the boss's current action and counts the mini
// fleabots nearby when it decides to summon more. The code is in
// src/game/AFleabotBossBehaviour.cpp.
class AFleabotBossBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AFleabotBossBehaviour();
    virtual ~AFleabotBossBehaviour();

    virtual void SelectSchedule();               // slot 14
    virtual TFLOAT GetSightRange();             // slot 29, inline
    virtual TINT CountMiniFleabots();                     // slot 67

    // Stand-in for a function the original linker removed: its -1.0f is in
    // this unit's .rodata, before the class's vtable.
    TFLOAT UnkStripped() TSTRIPPED;
};

// Inline: emitted after this unit's static initialiser.
inline TFLOAT AFleabotBossBehaviour::GetSightRange()
{
    return ABossData::ms_pSingleton->m_pSightRanges->m_fFleabotBoss;
}

#endif
