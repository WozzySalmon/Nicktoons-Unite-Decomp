#ifndef GAME_AFLEABOTBOSSBAR_H
#define GAME_AFLEABOTBOSSBAR_H

#include "game/ABossBarHudElement.h"

class ANTWorldEntity;

// The 0xB8-byte boss bar AFleabotBossBar::AFleabotBossBar constructs in memory the caller
// allocated (it receives the boss as its argument and passes it on to
// ABossBarHudElement's constructor). Its code is in game/AFloatHudElement.cpp;
// the sibling bar is ACrockerBossBar (AFloatHudElement.h).
class AFleabotBossBar : public ABossBarHudElement {
public:
    AFleabotBossBar(ANTWorldEntity *a_pOwner);
    virtual ~AFleabotBossBar();
};

#endif
