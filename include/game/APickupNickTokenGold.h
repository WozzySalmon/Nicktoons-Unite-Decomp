#ifndef GAME_APICKUPNICKTOKENGOLD_H
#define GAME_APICKUPNICKTOKENGOLD_H

#include "game/APickupSolid.h"

// A solid pickup worth 50 Nick Tokens. Like the bronze token it passes its
// model name, pickup type and a float to APickupSolid's constructor; it
// overrides slot 73 of the main vtable and sets its own vtables. The code is
// in src/game/APickupNickTokenGold.cpp.
class APickupNickTokenGold : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupNickTokenGold();

    virtual ~APickupNickTokenGold() {}
    virtual TINT GetAmount();
};

// Inline: the original emits this after the static initialiser.
inline TINT APickupNickTokenGold::GetAmount() { return 50; }

#endif
