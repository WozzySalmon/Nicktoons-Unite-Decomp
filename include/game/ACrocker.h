#ifndef GAME_ACROCKER_H
#define GAME_ACROCKER_H

#include "toshi/Defines.h"

// Placeholder for ACrocker (0x690 bytes), whose unit is still a stub. Only
// the non-virtual functions ACrockerSchedule calls are declared. The
// schedule holds a pointer to the behaviour at 0x20 and to the boss's world
// entity at 0x0C; the boss's TObject starts 0x10 bytes before the latter.
class ACrocker {
public:
    TBOOL Unk7F10EBA8() __asm__("fn_7F10EBA8");
    TBOOL Unk7F10EBC4() __asm__("fn_7F10EBC4");
    TBOOL Unk7F10F0B0() __asm__("fn_7F10F0B0");
    TBOOL Unk7F10F14C() __asm__("fn_7F10F14C");
};

#endif
