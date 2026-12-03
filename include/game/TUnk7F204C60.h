#ifndef GAME_TUNK7F204C60_H
#define GAME_TUNK7F204C60_H

#include "game/TUnk7F203F38.h"

class ANTCharEntity;

// The health icon of a character (0xD8 bytes, constructor fn_7F204C60,
// code in game/Unk7F202744.cpp; vtable lbl_800A34C0): the two-picture icon
// of TUnk7F203F38 that follows the character's health.
class TUnk7F204C60 : public TUnk7F203F38 {
public:
    TUnk7F204C60(ANTCharEntity *a_pOwner, const TCHAR *a_szName, TINT a_iIndex) __asm__("fn_7F204C60");
    virtual ~TUnk7F204C60();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F204CDC");

    ANTCharEntity *m_pOwner; // 0xCC
    TINT m_iIndex;           // 0xD0
    TINT m_iUnkD4;           // 0xD4
};

#endif
