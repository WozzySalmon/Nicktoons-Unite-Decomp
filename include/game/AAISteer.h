#ifndef GAME_AAISTEER_H
#define GAME_AAISTEER_H

#include "game/ANTEntityComponent.h"
#include "game/AIMoveGoal.h"
#include "game/AAIWaypoint.h"

// AAISteer (OpenToshi's class of the same name). Its unit (game/Unk7F1B4744.cpp)
// is still the original's code; fn_7F074AB4 reads its class object.
// ResetComponent is its slot-8 override, fn_7F1B6D94.
class AAISteer : public ANTEntityComponent {
    TDECLARE_CLASS();

public:
    AAIWaypoint *AttemptSteer(TFLOAT a_fDeltaTime, const AIMoveGoal_t &a_rcGoal)
        __asm__("fn_7F1B5E3C");
    virtual void Unk8() __asm__("fn_7F1B6D94");
};

#endif
