#ifndef GAME_TUNK7F1EE95C_H
#define GAME_TUNK7F1EE95C_H

#include "game/TUnk7F1ED53C.h"

// One of the three glow effects made by AShieldTimmy's constructor (0x70
// bytes, vtable lbl_8009D600 at 0x34). Its constructor is in
// game/Unk7F1EE4F8.cpp; its first virtual slot is the destructor. Only the
// constructor and the destructor are visible from this unit.
class TUnk7F1EE95C : public TUnk7F1ED53C {
public:
    TUnk7F1EE95C() __asm__("fn_7F1EE95C");
    virtual ~TUnk7F1EE95C(); // slot 0: fn_7F1EE9F0

    TUINT8 m_aUnk38[0x38]; // 0x38..0x6F
};

#endif
