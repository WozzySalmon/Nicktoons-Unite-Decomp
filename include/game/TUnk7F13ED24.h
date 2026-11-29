#ifndef GAME_TUNK7F13ED24_H
#define GAME_TUNK7F13ED24_H

#include "toshi/T2SList.h"

// A base class with a list at 0 and its vtable pointer at 4 (8 bytes); its
// unit, game/Unk7F13ED24.cpp, is not decompiled yet. AEnemy and the
// shrinkable props have it as a later base. Its destructor (fn_7F13ED3C)
// moves the list's nodes onto the free list in lbl_80197400. Its vtable is
// lbl_8007A828 (two slots).
class TUnk7F13ED24 {
public:
    TUnk7F13ED24() __asm__("fn_7F13ED24");
    virtual ~TUnk7F13ED24();                           // slot 1
    virtual void Unk7F13EDB8() __asm__("fn_7F13EDB8"); // slot 2

    T2GenericSList m_oList; // 0x0
};

#endif
