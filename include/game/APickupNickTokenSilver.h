#ifndef GAME_APICKUPNICKTOKENSILVER_H
#define GAME_APICKUPNICKTOKENSILVER_H

#include "game/APickupSolid.h"

// A solid pickup whose constructor passes "nicktokensilver", pickup type
// 0x7D and a float of 0.0 to APickupSolid's constructor and writes 2 at
// 0x15C; slot 73 returns 10. The code is in
// src/game/APickupNickTokenSilver.cpp.
class APickupNickTokenSilver : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupNickTokenSilver();

    virtual ~APickupNickTokenSilver() {}
    virtual TINT GetAmount();
};

// Inline: the original emits this after the static initialiser.
inline TINT APickupNickTokenSilver::GetAmount() { return 10; }

#endif
