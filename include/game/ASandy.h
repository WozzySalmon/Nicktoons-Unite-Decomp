#ifndef GAME_ASANDY_H
#define GAME_ASANDY_H

#include "game/AFriendEntity.h"

// Placeholder for ASandy (0x310 bytes), whose unit is still the original's
// code. The TClass identifies the escort's owner; the function below is
// the owner's check for whether it is available for the escort.
class ASandy : public AFriendEntity {
public:
    static TClass ms_oClass;

    // Reads the character at +0xD0.
    TBOOL Unk7F0A95A0() __asm__("fn_7F0A95A0");
};

#endif
