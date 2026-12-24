#ifndef GAME_TUNK7F01F154_H
#define GAME_TUNK7F01F154_H

#include "game/ABossBarHudElement.h"

// The 0xB8-byte walk-bar element fn_7F01F154 constructs in place at the
// end of a boss's constructor. Its vtable is lbl_80047540. It derives
// from ABossBarHudElement (the same 17-slot base as TUnk7F01D9B8); the code is
// in game/ACamera.cpp.
class TUnk7F01F154 : public ABossBarHudElement {
public:
    TUnk7F01F154(void *a_pUnk = TNULL);
    virtual ~TUnk7F01F154();
};

#endif
