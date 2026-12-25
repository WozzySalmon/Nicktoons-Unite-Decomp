#ifndef GAME_APROPTRIGGERREVERB_H
#define GAME_APROPTRIGGERREVERB_H

#include "game/APropTrigger.h"

// APropTrigger with four virtual overrides: the destructor, the function
// APropTrigger puts in two vtable slots, and two empty slots. The code is in
// src/game/APropTriggerReverb.cpp.
class TPString8;
class APropTriggerReverb : public APropTrigger {
    TDECLARE_CLASS();

public:
    virtual ~APropTriggerReverb();

    APropTriggerReverb();

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34, second base slot 2
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
};

#endif
