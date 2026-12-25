#ifndef GAME_ATIMER_H
#define GAME_ATIMER_H

#include "game/ANTWorldEntity.h"
#include "game/AEntityParams.h"
#include "game/ATriggerUtil.h"

// A world entity that counts down when another entity reaches its slot 43.
// vtdiff.py _vt.6ATimer _vt.14ANTWorldEntity gives four overrides (slots 1, 11, 34
// and 43), all with the names of the parent's slots. Its later base is the
// shared ATriggerUtil at 0xD0 (vtable pointer at 0xD4, this-delta -0xD0):
// the constructor calls ATriggerUtil::ATriggerUtil, slot 34 calls its slot 2, and slot 43
// starts the countdown on the entity the caller passes.
class ATimer : public ANTWorldEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    ATimer();
    virtual ~ATimer();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    // Slot 43 starts the countdown on the entity addressed by the caller.
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData);

    TUINT8 m_aUnkD8[8]; // 0xD8..0xDF
    TFLOAT m_fDelay; // 0xE0: initial delay
    TFLOAT m_fTimeLeft; // 0xE4: remaining time
    TINT m_iCounting;   // 0xE8: 1 while counting down
    TUINT8 m_aUnkEC[4];
};

#endif
