#ifndef GAME_APRODOORTRIGGER_H
#define GAME_APRODOORTRIGGER_H

#include "game/APropDoor.h"
#include "toshi/TPString8.h"

// A door trigger (0x1b0 bytes, alignment 16). It adds a delay, a countdown,
// a flag and the name of the entity that may open the door to APropDoor
// (0x1a0 bytes). It overrides the destructor, slot 11, slot 34 and slot 43;
// slot 32 stays APropDoor's fn_7F0836B8. The code is in
// src/game/APropDoorTrigger.cpp.
class APropDoorTrigger : public APropDoor {
    TDECLARE_CLASS();

public:
    APropDoorTrigger();
    virtual ~APropDoorTrigger();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0828CC(class AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    TFLOAT m_fUnk1A0;     // 0x1A0, the property "Delay"
    TFLOAT m_fUnk1A4;     // 0x1A4, the remaining delay
    TINT m_iUnk1A8;       // 0x1A8, set when "PermanentTrigger" matches
    TPString8 m_strUnk1AC; // 0x1AC
};

#endif
