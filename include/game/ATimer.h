#ifndef GAME_ATIMER_H
#define GAME_ATIMER_H

#include "game/ANTWorldEntity.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F13ED24.h"

// A world entity that counts down when another entity reaches its slot 43.
// vtdiff.py lbl_80079E78 lbl_80054DD8 gives four overrides (slots 1, 11, 34
// and 43), all with the names of the parent's slots. Its later base is the
// shared TUnk7F13ED24 at 0xD0 (vtable pointer at 0xD4, this-delta -0xD0):
// the constructor calls fn_7F13ED24, slot 34 calls its slot 2, and slot 43
// starts the countdown on the entity the caller passes.
class ATimer : public ANTWorldEntity, public TUnk7F13ED24 {
    TDECLARE_CLASS();

public:
    ATimer();
    virtual ~ATimer();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0828CC(TUnk7F069E78 *a_pProperties); // slot 34 and TUnk7F13ED24 slot 2
    // Slot 43 starts the countdown on the entity addressed by the caller.
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2);

    TUINT8 m_aUnkD8[8]; // 0xD8..0xDF
    TFLOAT m_fUnkE0; // 0xE0: initial delay
    TFLOAT m_fUnkE4; // 0xE4: remaining time
    TINT m_iUnkE8;   // 0xE8: 1 while counting down
    TUINT8 m_aUnkEC[4];
};

#endif
