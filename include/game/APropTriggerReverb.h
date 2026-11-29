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

    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3) __asm__("fn_7F154AB8"); // slot 32
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F154A98"); // slot 34, second base slot 2
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) __asm__("fn_7F154ABC"); // slot 43
};

#endif
