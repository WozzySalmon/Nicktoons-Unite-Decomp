#ifndef GAME_TUNK801959D0_H
#define GAME_TUNK801959D0_H

#include "toshi/Defines.h"

class ANTWorldEntity;
class AAvoidanceBarrier;
class TClass;
class TPString8;

// Placeholder for the object whose pointer is at lbl_801959D0; its own unit is
// still the original's code. AFlyThroughState::OnUpdate calls it with the frame time.
class TUnk801959D0 {
public:
    void Unk7F0809E4(TFLOAT a_fDeltaTime) __asm__("fn_7F0809E4");
    // Finds a world entity by its pooled name: fn_7F081A3C ignores this and
    // passes the name on to fn_7F0835F0. Callers still load the pointer at
    // lbl_801959D0 into r3, so it is a member function.
    ANTWorldEntity *Unk7F081A3C(const TPString8 &a_rName) __asm__("fn_7F081A3C");
    // Creates an object of a_pClass (TClass::CreateObject), adds it to this
    // manager's list and returns it (APropSeesaw's avoidance barrier,
    // APropCalamitousBarrier's parts).
    ANTWorldEntity *Unk7F080774(const TClass *a_pClass) __asm__("fn_7F080774");

    static TUnk801959D0 *ms_pSingleton __asm__("lbl_801959D0");
};

#endif
