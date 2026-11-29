#ifndef GAME_ACROCKERBEHAVIOUR_H
#define GAME_ACROCKERBEHAVIOUR_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// Placeholder for ACrockerBehaviour (0x140 bytes), whose unit is still a
// stub. Only the non-virtual functions ACrockerSchedule calls are declared.
class ACrockerBehaviour {
public:
    // Search for a target position; the three later registers and f1 that
    // the original passes are not read by the function.
    void Unk7F111BB4(TVector4 *a_pUnk) __asm__("fn_7F111BB4");
    void Unk7F111CBC(TVector4 *a_pUnk) __asm__("fn_7F111CBC");
    TBOOL Unk7F111EDC() __asm__("fn_7F111EDC");
};

#endif
