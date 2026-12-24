#ifndef GAME_TUNK7F168320_H
#define GAME_TUNK7F168320_H

// Global vtables and copies of the inline functions, in game/Unk7F1617F0.cpp
// and again in game/APropPickupable.cpp (#pragma implementation in both). The
// linker sent every reference to the first copy and left out the second
// destructor: game/APropPickupable.cpp defines TUNK7F168320_SECOND_COPY, so
// it compiles that one TSTRIPPED.
#pragma interface

#include "game/TUnk7F1808E0Base.h"

#ifdef TUNK7F168320_SECOND_COPY
#define TUNK7F168320_COPY TSTRIPPED
#else
#define TUNK7F168320_COPY
#endif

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
    virtual ~TUnk7F168320() TUNK7F168320_COPY;
    virtual TBOOL HitIgnorableObject(ANTWorldEntity *a_pEntity);
    virtual TBOOL HitNonSolidObject(ACollisionObject *a_pHit);

    TUnk7F168064 *m_pOwner; // 0x4: the prop (APropInteractable or APropPickupable)
    ANTWorldEntity *m_pUnk8;   // 0x8
    TINT m_iUnkC;              // 0xC
};

inline TUnk7F168320::~TUnk7F168320()
{
}

inline TUnk7F168320::TUnk7F168320(TUnk7F168064 *a_pOwner)
    : m_pOwner(a_pOwner), m_pUnk8(TNULL), m_iUnkC(0)
{
}

#endif
