#ifndef GAME_TUNK80195AE0_H
#define GAME_TUNK80195AE0_H

#include "toshi/Defines.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

class TUnk7F0C4380;
class AEnemy;
class TClass;

// Placeholder for the object whose pointer is at lbl_80195AE0; its own unit is
// still the original's code. AFlyThroughState sets it to 1 on insertion and 0 on removal.
class TUnk80195AE0 {
public:
    void Unk7F0C47C0(TINT a_iValue) __asm__("fn_7F0C47C0");
    // The per-frame update (Unk7F06ADE0 calls it).
    void Unk7F0C4028(TFLOAT a_fDeltaTime) __asm__("fn_7F0C4028");
    void Unk7F0C404C(TINT a_iKey, TINT a_iCount) __asm__("fn_7F0C404C");
    // Called once for each controller in OnUpdate.
    void Unk7F0C4894(TINT a_iIndex) __asm__("fn_7F0C4894");
    // fn_7F0C4380 reads r3-r10 and two stack arguments (10 total). APropShakable,
    // AProjectileCrockerSpawnGrunt, APhaseSoldier and AEnemyTrigger all call it.
    TUnk7F0C4380 *Unk7F0C4380(TINT a_iType, const TVector4 &a_rVec, const TQuaternion &a_rQuat,
                             TINT8 a_iUnk30, TINT8 a_iUnk31, void *a_pUnk40, TINT8 a_iUnk32,
                             void *a_pUnk38, TINT a_iUnk) __asm__("fn_7F0C4380");

    TINT Unk7F0C4794(TINT a_iId) __asm__("fn_7F0C4794");
    void Unk7F0C4630(AEnemy *a_pEnemy) __asm__("fn_7F0C4630");
    TINT Unk7F0C4768(TINT a_iId) __asm__("fn_7F0C4768");

    static TUnk80195AE0 *ms_pSingleton __asm__("lbl_80195AE0");
};

// The enemy type number of a class (defined in game/ASyndicateGrunt.cpp).
TINT Unk7F0C877C(const TClass *a_pClass);

#endif
