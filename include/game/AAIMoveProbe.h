#ifndef GAME_AAIMOVEPROBE_H
#define GAME_AAIMOVEPROBE_H

#include "game/ANTEntityComponent.h"
#include "toshi/TClass.h"
#include "toshi/TVector4.h"

// AAIMoveProbe (OpenToshi's class of the same name). The unit's code only
// needs its CheckGroundMove; its layout is not needed here.
class AAIMoveProbe : public ANTEntityComponent {
public:
    static TClass ms_oClass;

    // OpenToshi's AAIMoveProbe::CheckGroundMove; the game's copy is in
    // game/Unk7F1B9EFC.cpp. 5 means a clear move.
    TINT CheckGroundMove(const TVector4 &a_rvStart, TVector4 &a_rvGoal, TUINT a_uiFlags) __asm__("fn_7F1BA540");
};

#endif
