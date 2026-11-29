#ifndef GAME_APROPTRIGGERTOGETHER_H
#define GAME_APROPTRIGGERTOGETHER_H

#include "game/APropTrigger.h"

// APropTrigger that remembers up to four players that have entered it (four
// pointers at 0x100). It overrides slot 11 (the frame update) and slot 32
// (a player-related callback). Its destructor is inline, so its vtable is
// written in this unit.
class APropTriggerTogether : public APropTrigger {
    TDECLARE_CLASS();

public:
    virtual ~APropTriggerTogether() {}

    APropTriggerTogether();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32: fn_7F155588

    void Unk7F15573C();

    ANTWorldEntity *m_aEntities[4]; // 0x100..0x10F
};

#endif
