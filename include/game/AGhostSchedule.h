#ifndef GAME_AGHOSTSCHEDULE_H
#define GAME_AGHOSTSCHEDULE_H

#include "game/AEnemySchedule.h"

// Placeholder for the ghost schedules (0x80 bytes). Its unit,
// game/Unk7F0DADD4.cpp, is still original code. AEnemySchedule owns slot 12
// (Unk7F1C1548); the component list of an entity holds objects of this
// class, found with IsA and then told to run a schedule.
class AGhostSchedule : public AEnemySchedule {
public:
    static TClass ms_oClass;
};

#endif
