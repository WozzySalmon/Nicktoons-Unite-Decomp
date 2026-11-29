#ifndef GAME_APROPPUSEDPLATFORM_H
#define GAME_APROPPUSEDPLATFORM_H

#include "game/APropLift.h"

// A platform that pauses at the ends of its path and swaps players while it
// is paused (0x270 bytes, no data of its own). The code is in
// src/game/APropPausedPlatform.cpp. Its main vtable differs from APropLift's
// in slots 1, 11 and 43 only.
class APropPausedPlatform : public APropLift {
    TDECLARE_CLASS();

public:
    APropPausedPlatform();
    virtual ~APropPausedPlatform(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
};

#endif
