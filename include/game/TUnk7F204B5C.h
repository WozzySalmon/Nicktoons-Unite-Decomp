#ifndef GAME_TUNK7F204B5C_H
#define GAME_TUNK7F204B5C_H

#include "game/TUnk7F20E260.h"

// An animated picture made from a material of the string table (0x124 bytes,
// constructor fn_7F204B5C, code in game/Unk7F202744.cpp; vtable
// lbl_800A3400). It is hidden, attached by its top and left, until shown.
// ACamera.h has an older partial declaration of this class.
class TUnk7F204B5C : public TUnk7F20E260 {
public:
    TUnk7F204B5C(const TCHAR *a_szName) __asm__("fn_7F204B5C");
    virtual ~TUnk7F204B5C();
};

#endif
