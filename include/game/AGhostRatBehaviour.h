#ifndef GAME_AGHOSTRATBEHAVIOUR_H
#define GAME_AGHOSTRATBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"

// The ghost rat's enemy behaviour (0x120 bytes, like its parent). Slot 14
// picks a schedule from the owner's component list: 0x5D if the motor is
// not moving, 0x5C while the rat is out of range, and 0x5F when it has
// reached the character it chases (with the chase flag set at 0x164). Slot
// 12 reacts to the id 0x5F. The code is in game/AGhostRatBehaviour.cpp.
class AGhostRatBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    AGhostRatBehaviour();
    virtual ~AGhostRatBehaviour();

    virtual void OnScheduleFinished(TINT a_iSchedule, void *a_pFailed); // slot 12
    virtual void SelectSchedule(); // slot 14

    // Stand-in for a function the original linker removed: its -1.0f is
    // in this unit's .rodata, after slot 14's constant.
    TFLOAT UnkStripped() TSTRIPPED;
};

#endif
