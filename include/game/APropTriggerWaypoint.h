#ifndef GAME_APROPTRIGGERWAYPOINT_H
#define GAME_APROPTRIGGERWAYPOINT_H

#include "game/APropTrigger.h"

// APropTrigger that gives the AI behaviour of the entity that touches it a
// new waypoint: the entity named by its "Waypoint" property. The code is in
// src/game/APropTriggerWaypoint.cpp.
class TPString8;
class APropTriggerWaypoint : public APropTrigger {
    TDECLARE_CLASS();

public:
    virtual ~APropTriggerWaypoint() {}

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2

    const TCHAR *m_szWaypoint; // 0x100, "Waypoint"
    TUINT8 m_aUnk104[0xC];     // 0x104..0x10F
};

#endif
