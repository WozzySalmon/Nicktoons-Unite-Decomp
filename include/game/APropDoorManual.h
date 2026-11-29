#ifndef GAME_APROPDOORMANUAL_H
#define GAME_APROPDOORMANUAL_H

#include "game/APropDoorToggle.h"

// APropDoorToggle with the three inherited vtable pointers overwritten:
// its create functions call this constructor (fn_7F14099C).
class APropDoorManual : public APropDoorToggle {
    TDECLARE_CLASS();

public:
    APropDoorManual();

    // Emitted after the static initialiser, with the class's vtables.
    virtual ~APropDoorManual() {}

    void Unk7F1409F0() __asm__("fn_7F1409F0");
    void Unk7F140A10() __asm__("fn_7F140A10");
    void Unk7F140A30() __asm__("fn_7F140A30");
};

#endif
