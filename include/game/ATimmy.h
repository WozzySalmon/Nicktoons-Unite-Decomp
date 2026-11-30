#ifndef GAME_ATIMMY_H
#define GAME_ATIMMY_H

#include "game/APlayerEntity.h"

// Timmy's player entity (0x540 bytes). Its unit, game/Unk7F0A9A08.cpp, is
// still a stub; this declaration is only for its TClass, which the valve
// switch tests against the player that triggers it.
class ATimmy : public APlayerEntity {
public:
    ATimmy() __asm__("fn_7F0A9AA0");

    static TClass ms_oClass;
};

#endif
