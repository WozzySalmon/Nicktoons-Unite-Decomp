#ifndef GAME_TUNK7F0A7C68_H
#define GAME_TUNK7F0A7C68_H

#include "game/AEntityHash.h"

// The callback the props' search stack-allocates. Its vtable is
// lbl_80058A38 and its only virtual function is fn_7F0A7C68; the object's
// sole word is the vtable pointer. Owned by the earlier source file of this
// unit (game/Unk7F1617F0.cpp).
class TUnk7F0A7C68 : public AEntityHashCallback {
public:
    TUnk7F0A7C68() {}
    // The original table has only this one function slot; the rest of its
    // 0x18 bytes are zero (as in lbl_80053D10).
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity) __asm__("Unk1__12TUnk7F0A7C68P14ANTWorldEntity");
};

#endif
