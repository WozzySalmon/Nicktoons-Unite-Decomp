#ifndef GAME_TUNK7F168320_H
#define GAME_TUNK7F168320_H

#include "game/TUnk7F1808E0Base.h"

// The small search callback the pickupable props stack-allocate. Its vtable
// is lbl_800883E8, written by game/Unk7F1617F0.cpp, which also owns the
// functions in its slots; this class only replaces slots 5 and 7. The
// object keeps the searching prop at +4.
class APropPickupable;

class TUnk7F168320 : public TUnk7F1808E0Base {
public:
    TUnk7F168320(APropPickupable *a_pOwner)
        : m_pOwner(a_pOwner), m_pUnk8(TNULL), m_iUnkC(0)
    {
    }

    virtual TBOOL Unk5(TUnk7F068444 *a_pHit) __asm__("fn_7F168398");
    virtual TBOOL Unk7(ANTWorldEntity *a_pEntity) __asm__("fn_7F168354");
    virtual ~TUnk7F168320(); // in game/Unk7F1617F0.cpp

    APropPickupable *m_pOwner; // 0x4
    ANTWorldEntity *m_pUnk8;   // 0x8
    TINT m_iUnkC;              // 0xC
};

#endif
