#ifndef GAME_TUNK7F083F24_H
#define GAME_TUNK7F083F24_H

#include "toshi/Defines.h"

class ANTWorldEntity;

// The 0x30-byte object fn_7F083F24 fills from an AActor. Its name is the
// function's address: no matching Toshi type was found in the three
// decompilations. r3 is that function's this, so the call is a member call.
class TUnk7F083F24 {
public:
    void Unk7F083F24(ANTWorldEntity *a_pOwner) __asm__("fn_7F083F24");
    TUINT8 m_aUnk[0x30];
};

#endif
