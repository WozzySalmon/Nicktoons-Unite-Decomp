#ifndef GAME_APRODOORTRIGGERONCE_H
#define GAME_APRODOORTRIGGERONCE_H

#include "game/APropDoor.h"

// A door trigger that adds no data of its own to APropDoor (0x1a0 bytes).
// It overrides the destructor, slot 32 (an empty function) and slot 43
// (which calls APropDoor's Close). The code is in
// src/game/APropDoorTriggerOnce.cpp.
class TPString8;
class APropDoorTriggerOnce : public APropDoor {
    TDECLARE_CLASS();

public:
    APropDoorTriggerOnce();
    virtual ~APropDoorTriggerOnce();

    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
};

// Inline: the original emits it after the static initialiser.
inline void APropDoorTriggerOnce::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup) {}

#endif
