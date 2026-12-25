#ifndef GAME_APLATFORMSTOP_H
#define GAME_APLATFORMSTOP_H

#include "game/APlatformStopData.h"
#include "toshi/Defines.h"

// A 0x40-byte entry in the array at APropPlatform's 0x230. Its header is the
// copy passed to APropPlatform::UpdateDelay/APropPlatform::UpdateRotation; the trailing 0xC bytes
// are unused by APropPausedPlatform::Tick.
struct APlatformStop : public APlatformStopData {
    TUINT8 m_aUnk34[0xC];  // 0x34

    APlatformStop() {}

    // Only the 0x34-byte header is copied into the by-value argument.
    APlatformStop(const APlatformStop &a_rOther) : APlatformStopData(a_rOther) {}
};

#endif
