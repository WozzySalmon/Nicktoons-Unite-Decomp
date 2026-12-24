#ifndef GAME_APICKUPNICKTOKEN_H
#define GAME_APICKUPNICKTOKEN_H

#include "game/APickupSolid.h"

// A solid pickup worth one Nick Token. The token's bronze/gold/silver name is
// passed to the APickupSolid constructor; this class overrides slot 73 of the
// main vtable (the derived value is 1) and sets its own vtables. The code is
// in src/game/APickupNickToken.cpp.
class APickupNickToken : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupNickToken();

    virtual ~APickupNickToken() {}
    virtual TINT GetAmount();
};

// Inline: the original emits this after the static initialiser.
inline TINT APickupNickToken::GetAmount() { return 1; }

#endif
