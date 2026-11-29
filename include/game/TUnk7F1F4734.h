#ifndef GAME_TUNK7F1F4734_H
#define GAME_TUNK7F1F4734_H

#include "game/TUnk7F1ED53C.h"

// One of the three small shield effects allocated by
// AShieldCalamitousCrocker's constructor: 0x40 bytes from TMalloc, vtable
// lbl_8009FF98 at 0x34. Its constructor is in game/Unk7F1F4734.cpp.
// The eight bytes after the 0x38-byte base make sizeof(this) the size the
// original allocates, so the ordinary operator new emits TMalloc(0x40,...).
class TUnk7F1F4734 : public TUnk7F1ED53C {
public:
    TUnk7F1F4734() __asm__("fn_7F1F4734");

    TUINT8 m_aUnk38[0x8]; // 0x38..0x3F
};

#endif
