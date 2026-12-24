#ifndef GAME_AAIDEFULTSCHEDULES_H
#define GAME_AAIDEFULTSCHEDULES_H

#include "toshi/TObject.h"
#include "game/AAIScheduleManager.h"

extern AAIScheduleTable<12> g_oDefaultSchedules __asm__("g_oDefaultSchedules");

class AAIDefaultSchedules : public TObject {
    TDECLARE_CLASS();
};

#endif
