#ifndef GAME_AWALKERBOSSBAR_H
#define GAME_AWALKERBOSSBAR_H

#include "game/ABossBarHudElement.h"

// The 0xB8-byte walk-bar element AWalkerBossBar::AWalkerBossBar constructs in place at the
// end of a boss's constructor. Its vtable is _vt.14AWalkerBossBar. It derives
// from ABossBarHudElement (the same 17-slot base as ASandyHudBar); the code is
// in game/ACamera.cpp.
class AWalkerBossBar : public ABossBarHudElement {
public:
    AWalkerBossBar(void *a_pTrackedCharacter = TNULL);
    virtual ~AWalkerBossBar();
};

#endif
