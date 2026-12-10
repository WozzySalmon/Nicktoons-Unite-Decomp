#ifndef GAME_TUNK7F20B0CC_H
#define GAME_TUNK7F20B0CC_H

#include "game/TUnk7F203F38.h"

class ANTCharEntity;
class APlayerEntity;

// Another character's icon of TUnk7F203F38 (0xDC bytes, constructor
// fn_7F20B0CC, code in game/TUnk7F20B0CC.cpp; vtable lbl_800A3950).
class TUnk7F20B0CC : public TUnk7F203F38 {
public:
    TUnk7F20B0CC(ANTCharEntity *a_pOwner, const TCHAR *a_szName, TINT a_iIndex);
    virtual ~TUnk7F20B0CC();
    virtual void Tick(TFLOAT a_fDeltaTime);

    APlayerEntity *m_pOwner; // 0xCC
    TINT m_iIndex;           // 0xD0
    TINT m_iUnkD4;           // 0xD4: 1 until the energy falls below a quarter
    TINT m_iUnkD8;           // 0xD8: 1 until it falls below half
};

#endif
