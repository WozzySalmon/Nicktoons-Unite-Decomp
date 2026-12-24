#ifndef GAME_ASANDYHUDBAR_H
#define GAME_ASANDYHUDBAR_H

#include "game/ABossBarHudElement.h"

// The message box AFriendEntity attaches to AHudElementManager's HUD manager, and
// the boss walk-bar whose constructor is fn_7F01D9B8. The constructor calls
// fn_7F016E88, so the real parent is the 17-slot class built there, not
// AHudElement; its vtable is lbl_800471D8 and only the destructor changes.
// The code is in game/ACamera.cpp.
class ASandyHudBar : public ABossBarHudElement {
public:
    ASandyHudBar(void *a_pUnk = TNULL);
    virtual ~ASandyHudBar();

    // Slots 10 and 12, which AFriendEntity calls, are inherited from
    // ABossBarHudElement under these names.
};

#endif
