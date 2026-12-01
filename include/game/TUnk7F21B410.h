#ifndef GAME_TUNK7F21B410_H
#define GAME_TUNK7F21B410_H

#include "toshi/Defines.h"

// The "LocationIcon" object created by fn_7F21B410 and stored in characters
// at +0x2F0 (its unit is still original code). GCC puts its vtable pointer
// after the 0x48 bytes of data; the word at 0x6C is the flag APatrick and
// ASandy clear. Only that word is named here.
class TUnk7F21B410Base {
public:
    TUINT8 m_aUnk00[0x48]; // 0x00..0x47
    virtual ~TUnk7F21B410Base();
    virtual void Unk7F21B884() __asm__("fn_7F21B884");
};

class TUnk7F21B410 : public TUnk7F21B410Base {
public:
    TUnk7F21B410(ANTWorldEntity *a_pOwner, const TCHAR *a_szName) __asm__("fn_7F21B410");
    virtual ~TUnk7F21B410();
    void Unk7F21BED8(TINT a_iUnk) __asm__("fn_7F21BED8");

    TUINT8 m_aUnk4C[0x20]; // 0x4C..0x6B
    TINT m_iUnk6C;         // 0x6C
};

#endif
