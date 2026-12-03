#ifndef GAME_TUNK7F0A8010_H
#define GAME_TUNK7F0A8010_H

#include "toshi/Defines.h"

class ANTCharEntity;
class ANTWorldEntity;
class APlayerEntity;

// The 0xA0-byte object a player allocates (APlayerEntity's 0x51C): a count at
// 0x0 and 0x20-byte entries from 0x10, one per character it has been asked
// to look at. Its constructor and functions are in game/Unk7F0A8010.cpp,
// which is still the original's code; only Unk7F0A7104 is in the player's
// unit (an inline function that GCC wrote there).
class TUnk7F0A8010 {
public:
    TUnk7F0A8010(APlayerEntity *a_pPlayer) __asm__("fn_7F0A8010");

    // fn_7F0A806C: the destructor with its in-charge flag (3 deletes the
    // object); the player calls it directly.
    void Unk7F0A806C(TINT a_iFlags) __asm__("fn_7F0A806C");
    // Adds a_pTarget (fn_7F0A8094).
    void Unk7F0A8094(ANTCharEntity *a_pTarget) __asm__("fn_7F0A8094");
    // Looks for a_pTarget (fn_7F0A80D0); returns its entry.
    void *Unk7F0A80D0(ANTCharEntity *a_pTarget) __asm__("fn_7F0A80D0");
    void Unk7F0A8144(ANTWorldEntity *a_pOwner) __asm__("fn_7F0A8144");
    // The number of entries.
    TINT Unk7F0A7104() __asm__("fn_7F0A7104");

    TINT m_iUnk00;          // 0x0
    TUINT8 m_aUnk04[0x9C];  // 0x04..0x9F
};

#endif
