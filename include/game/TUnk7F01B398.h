#ifndef GAME_TUNK7F01B398_H
#define GAME_TUNK7F01B398_H

#include "game/ABossBarHudElement.h"

class ANTWorldEntity;

// The 0xB8-byte boss bar fn_7F01B398 constructs in memory the caller
// allocated (it receives the boss as its argument and passes it on to
// ABossBarHudElement's constructor). Its code is in game/AFloatHudElement.cpp;
// the sibling bar is TUnk7F01B184 (AFloatHudElement.h).
class TUnk7F01B398 : public ABossBarHudElement {
public:
    TUnk7F01B398(ANTWorldEntity *a_pOwner);
    virtual ~TUnk7F01B398();
};

#endif
