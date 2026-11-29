#ifndef GAME_AWORLDPROPSTATIC_H
#define GAME_AWORLDPROPSTATIC_H

#include "game/ANTWorldEntityStaticMesh.h"
#include "game/TUnk7F13ED24.h"

// A world prop with a static mesh (0x110 bytes), with TUnk7F13ED24 at 0x100.
// Its source is src/game/AWorldPropStatic.cpp; the default constructor is
// fn_7F13E784. Its main vtable is lbl_8007A528 (the slots below differ from
// ANTWorldEntityStaticMesh's; tools/vtdecl.py), and lbl_8007A508 is its
// table for TUnk7F13ED24, whose second slot is slot 34's function.
class AWorldPropStatic : public ANTWorldEntityStaticMesh, public TUnk7F13ED24 {
    TDECLARE_CLASS();

public:
    AWorldPropStatic();
    // Takes the entity's pooled name (fn_7F13E804 calls fn_7F086DD0).
    AWorldPropStatic(const TPString8 &a_rName);
    virtual ~AWorldPropStatic(); // slot 1

    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties); // slot 34

    // Shared by the slot-12 and slot-14 overrides: stores the vector from
    // slot 29 and checks the move threshold (the code starts at 0x7F13EAA4).
    inline void Unk7F13EAA4(const TVector4 &a_rOld, const TVector4 &a_rTrans) TSTRIPPED;

    TUINT8 m_aUnk108[0x110 - 0x108]; // 0x108..0x10F
};

#endif
