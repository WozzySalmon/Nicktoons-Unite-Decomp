#ifndef GAME_AWALKERBOSSBAR_H
#define GAME_AWALKERBOSSBAR_H

#include "game/ABossBarHudElement.h"

// The 0xB8-byte walk-bar element fn_7F01F154 constructs in place at the
// end of a boss's constructor. Its vtable is lbl_80047540. It derives
// from ABossBarHudElement (the same 17-slot base as ASandyHudBar); the code is
// in game/ACamera.cpp.
class AWalkerBossBar : public ABossBarHudElement {
public:
    AWalkerBossBar(void *a_pUnk = TNULL);
    virtual ~AWalkerBossBar();
};

#endif
