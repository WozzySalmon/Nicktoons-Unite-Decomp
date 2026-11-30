#ifndef GAME_TUNK80195AE0_H
#define GAME_TUNK80195AE0_H

#include "toshi/Defines.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

class TUnk7F0C4380;

// Placeholder for the object whose pointer is at lbl_80195AE0; its own unit is
// still the original's code. AFlyThroughState sets it to 1 on insertion and 0 on removal.
class TUnk80195AE0 {
public:
    void Unk7F0C47C0(TINT a_iValue) __asm__("fn_7F0C47C0");
    void Unk7F0C404C(TINT a_iKey, TINT a_iCount) __asm__("fn_7F0C404C");
    // Called once for each controller in OnUpdate.
    void Unk7F0C4894(TINT a_iIndex) __asm__("fn_7F0C4894");
    // fn_7F0C4380 returns the spawned entity in r3 (APropShakable stores it).
    TUnk7F0C4380 *Unk7F0C4380(TINT a_iUnk1, const TVector4 &a_rVec, const TQuaternion &a_rQuat, TINT a_iUnk2, TINT a_iUnk3, void *a_pUnk4, TINT a_iUnk5) __asm__("fn_7F0C4380");

    TINT Unk7F0C4794(TINT a_iId) __asm__("fn_7F0C4794");

    static TUnk80195AE0 *ms_pSingleton __asm__("lbl_80195AE0");
};

#endif
