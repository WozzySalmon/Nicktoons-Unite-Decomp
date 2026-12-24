#ifndef GAME_APICKUPSUBQUESTTOKEN_H
#define GAME_APICKUPSUBQUESTTOKEN_H

#include "game/APickupSolid.h"

// A solid pickup with the "jw_spanna" model, pickup type 0x7B and slot 73
// returning 0. The code is in src/game/APickupSubquestToken.cpp.
class APickupSubquestToken : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupSubquestToken();

    virtual ~APickupSubquestToken() {}
    virtual TINT GetAmount();
};

// Inline: the original emits these after the static initialiser.
inline TINT APickupSubquestToken::GetAmount() { return 0; }

#endif
