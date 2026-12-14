#ifndef GAME_TUNK7F0A7C68_H
#define GAME_TUNK7F0A7C68_H

#pragma interface

#include "game/AEntityHash.h"

// The callback the props' search stack-allocates. Its only virtual function
// is fn_7F0A7C68 (game/APlayerEntity.cpp); the object's sole word is the
// vtable pointer. Several units write a global copy of its vtable
// (APlayerEntity's 0x80058A38, then game/Unk7F1617F0.cpp's 0x800883D0 via
// #pragma implementation); the linker sends every reference to the first,
// so symbols.txt names both _vt.12TUnk7F0A7C68.
class TUnk7F0A7C68 : public AEntityHashCallback {
public:
    // TSTRIPPED: the implementation units write every inline member; the
    // original has no copy of the constructor.
    TUnk7F0A7C68() TSTRIPPED;
    // The original table has only this one function slot; the rest of its
    // 0x18 bytes are zero (as in lbl_80053D10).
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity) __asm__("Unk1__12TUnk7F0A7C68P14ANTWorldEntity");
};

inline TUnk7F0A7C68::TUnk7F0A7C68()
{
}

#endif
