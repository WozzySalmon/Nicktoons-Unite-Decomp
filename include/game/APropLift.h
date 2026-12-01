#ifndef GAME_APROPLIFT_H
#define GAME_APROPLIFT_H

#include "game/APropPlatform.h"

// A 0x270-byte platform that runs along a path of entries, moving between
// them and turning around at the ends (the code is in
// src/game/APropLift.cpp). The overrides below are the ones in its main
// vtable that differ from APropPlatform's; slots 84-89 are new.
class APropLift : public APropPlatform {
    TDECLARE_CLASS();

public:
    APropLift();
    virtual ~APropLift(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11

    // The other virtual functions are APropPlatform's.

    TINT m_iUnk260;          // 0x260
    TUINT8 m_aUnk264[0xC];   // 0x264
};

#endif
