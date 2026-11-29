#ifndef GAME_APRODOORTRIGGERONCE_H
#define GAME_APRODOORTRIGGERONCE_H

#include "game/APropDoor.h"

// A door trigger that adds no data of its own to APropDoor (0x1a0 bytes).
// It overrides the destructor, slot 32 (an empty function) and slot 43
// (which calls APropDoor's fn_7F13F9B4). The code is in
// src/game/APropDoorTriggerOnce.cpp.
class APropDoorTriggerOnce : public APropDoor {
    TDECLARE_CLASS();

public:
    APropDoorTriggerOnce();
    virtual ~APropDoorTriggerOnce();

    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3) __asm__("fn_7F1414D0"); // slot 32
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) __asm__("fn_7F141418"); // slot 43
};

// Inline: the original emits it after the static initialiser.
inline void APropDoorTriggerOnce::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3) {}

#endif
