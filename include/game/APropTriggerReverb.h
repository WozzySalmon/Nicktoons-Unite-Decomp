#ifndef GAME_APROPTRIGGERREVERB_H
#define GAME_APROPTRIGGERREVERB_H

#include "game/APropTrigger.h"

// APropTrigger with four virtual overrides: the destructor, the function
// APropTrigger puts in two vtable slots, and two empty slots. The code is in
// src/game/APropTriggerReverb.cpp.
class APropTriggerReverb : public APropTrigger {
    TDECLARE_CLASS();

public:
    virtual ~APropTriggerReverb();

    APropTriggerReverb();

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34, second base slot 2
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
};

#endif
