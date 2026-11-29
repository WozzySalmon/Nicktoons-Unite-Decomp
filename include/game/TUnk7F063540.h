#ifndef GAME_TUNK7F063540_H
#define GAME_TUNK7F063540_H

#include "toshi/TObject.h"

// The object returned by the collision search fn_7F063540: its TObject is at
// +0x34, which is the only part the crocker projectile uses. Its own unit is
// still the original's code.
class TUnk7F063540Base {
    TUINT8 m_aUnk00[0x34];
};

class TUnk7F063540Result : public TUnk7F063540Base, public TObject {
};

#endif
