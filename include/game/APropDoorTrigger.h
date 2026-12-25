#ifndef GAME_APRODOORTRIGGER_H
#define GAME_APRODOORTRIGGER_H

#include "game/APropDoor.h"
#include "toshi/TPString8.h"

// A door trigger (0x1b0 bytes, alignment 16). It adds a delay, a countdown,
// a flag and the name of the entity that may open the door to APropDoor
// (0x1a0 bytes). It overrides the destructor, slot 11, slot 34 and slot 43;
// slot 32 stays APropDoor's ANTWorldEntity::OnTouched. The code is in
// src/game/APropDoorTrigger.cpp.
class APropDoorTrigger : public APropDoor {
    TDECLARE_CLASS();

public:
    APropDoorTrigger();
    virtual ~APropDoorTrigger();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43

    TFLOAT m_fDelay;     // 0x1A0, the property "Delay"
    TFLOAT m_fTriggerDelayLeft;     // 0x1A4, the remaining delay
    TINT m_iPermanentTrigger;       // 0x1A8, set when "PermanentTrigger" matches
    TPString8 m_strPermanentTrigger; // 0x1AC
};

#endif
