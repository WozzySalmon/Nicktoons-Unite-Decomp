#ifndef GAME_APROPSWITCHPRESSURE_H
#define GAME_APROPSWITCHPRESSURE_H

#include "toshi/TClass.h"

// A pressure switch (unit game/Unk7F157330.cpp, not decompiled yet). Only its
// TClass is needed to recognise it in APropDoorHold::Unk7F08467C.
class APropSwitchPressure {
public:
    static TClass ms_oClass;
};

#endif
