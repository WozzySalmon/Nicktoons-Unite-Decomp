#ifndef GAME_TUNK7F2A7624_H
#define GAME_TUNK7F2A7624_H

#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "toshi/TTransformObject.h"

// The transform object at AModelInstance's 0x4, which a bone matrix is
// read from (its unit is not decompiled). Only what the ghost units use is
// declared.
// The static mesh's slot 20 follows two TUnk7F2A7624 pointers from the
// model instance's +0x4: the second one is another transform object. Its
// matrix row at +0x20 is the vector the slot tests.
class TUnk7F2A7624Base {
public:
    TUnk7F2A7624 *m_pUnk00; // 0x0
    TUnk7F2A7624 *m_pUnk04; // 0x4
    TUINT8 m_aUnk08[0x4];   // 0x8..0xB
    TFLOAT m_fUnk0C;        // 0xC: APropDoor's slot 34 doubles this float
};

class TUnk7F2A7624 : public TUnk7F2A7624Base, public TTransformObject {
public:
    // fn_7F053CF8 sets this on each model's transform object.
    TUINT8 m_aUnk70[0x1C]; // 0x70..0x8B
    TFLOAT m_fUnk8C;       // 0x8C
};

#endif
