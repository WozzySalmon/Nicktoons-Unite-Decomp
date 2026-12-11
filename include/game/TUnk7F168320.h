#ifndef GAME_TUNK7F168320_H
#define GAME_TUNK7F168320_H

// One global vtable and copy of the inline functions, in
// game/Unk7F1617F0.cpp (#pragma implementation).
#pragma interface

#include "game/TUnk7F1808E0Base.h"

// The small search callback the interactable props stack-allocate. Its vtable
// is lbl_800883E8, written by game/Unk7F1617F0.cpp, which also owns the
// functions in its slots; this class only replaces slots 5 and 7. The
// object keeps the searching prop at +4.
class TUnk7F168064;

class TUnk7F168320 : public TUnk7F1808E0Base {
public:
    // TSTRIPPED: the implementation unit writes every inline member; the
    // original has no copy of the constructor.
    TUnk7F168320(TUnk7F168064 *a_pOwner) TSTRIPPED;

    // Inline (the stack copies end with only the vtable store).
    virtual ~TUnk7F168320() {}
    virtual TBOOL Unk7(ANTWorldEntity *a_pEntity);
    virtual TBOOL Unk5(TUnk7F068444 *a_pHit);

    TUnk7F168064 *m_pOwner; // 0x4: the prop (APropInteractable or APropPickupable)
    ANTWorldEntity *m_pUnk8;   // 0x8
    TINT m_iUnkC;              // 0xC
};

inline TUnk7F168320::TUnk7F168320(TUnk7F168064 *a_pOwner)
    : m_pOwner(a_pOwner), m_pUnk8(TNULL), m_iUnkC(0)
{
}

#endif
