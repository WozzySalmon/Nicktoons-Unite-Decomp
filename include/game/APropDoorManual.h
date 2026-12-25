#ifndef GAME_APROPDOORMANUAL_H
#define GAME_APROPDOORMANUAL_H

#include "game/APropDoorToggle.h"

// APropDoorToggle with the three inherited vtable pointers overwritten:
// its create functions call this constructor (APropDoorManual::APropDoorManual).
class APropDoorManual : public APropDoorToggle {
    TDECLARE_CLASS();

public:
    APropDoorManual();

    // Emitted after the static initialiser, with the class's vtables.
    virtual ~APropDoorManual() {}

    void CloseManually();
    void OpenManually();
    void CloseManuallyAtOnce();
};

#endif
