#ifndef GAME_TUNK7F2A7624_H
#define GAME_TUNK7F2A7624_H

#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "toshi/TTransformObject.h"

// The transform object at AModelInstance's 0x4, which a bone matrix is
// read from (its unit is not decompiled). Only what the ghost units use is
// declared.
class TUnk7F2A7624Base {
public:
    TUINT8 m_aUnk00[0x10]; // 0x0..0xF
};

class TUnk7F2A7624 : public TUnk7F2A7624Base, public TTransformObject {
};

#endif
