#ifndef GAME_APROPTRIGGERTOGETHER_H
#define GAME_APROPTRIGGERTOGETHER_H

#include "game/APropTrigger.h"

// APropTrigger that remembers up to four players that have entered it (four
// pointers at 0x100). It overrides slot 11 (the frame update) and slot 32
// (a player-related callback). Its destructor is inline, so its vtable is
// written in this unit.
class TPString8;
class APropTriggerTogether : public APropTrigger {
    TDECLARE_CLASS();

public:
    virtual ~APropTriggerTogether() {}

    APropTriggerTogether();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32

    void ClearEntities();

    ANTWorldEntity *m_aEntities[4]; // 0x100..0x10F
};

#endif
