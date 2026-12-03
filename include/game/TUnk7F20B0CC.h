#ifndef GAME_TUNK7F20B0CC_H
#define GAME_TUNK7F20B0CC_H

#include "game/TUnk7F203F38.h"

class ANTCharEntity;

// Another character's icon of TUnk7F203F38 (0xD0 bytes, constructor
// fn_7F20B0CC, code in game/Unk7F202744.cpp; vtable lbl_800A3950).
class TUnk7F20B0CC : public TUnk7F203F38 {
public:
    TUnk7F20B0CC(ANTCharEntity *a_pOwner, const TCHAR *a_szName, TINT a_iIndex) __asm__("fn_7F20B0CC");
    virtual ~TUnk7F20B0CC();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F20B148");

    ANTCharEntity *m_pOwner; // 0xCC
    TINT m_iIndex;           // 0xD0
};

#endif
