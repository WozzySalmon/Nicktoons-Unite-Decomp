#ifndef GAME_AWORLDPROPSTATIC_H
#define GAME_AWORLDPROPSTATIC_H

#include "game/ANTWorldEntityStaticMesh.h"
#include "game/TUnk7F13ED24.h"

// A world prop with a static mesh (0x110 bytes), with TUnk7F13ED24 at 0x100.
// Its unit, game/Unk7F13E6EC.cpp, is not decompiled yet; its constructor is
// fn_7F13E784. Its main vtable is lbl_8007A528 (the slots below differ from
// ANTWorldEntityStaticMesh's; tools/vtdecl.py), and lbl_8007A508 is its
// table for TUnk7F13ED24, whose second slot is slot 34's function.
class AWorldPropStatic : public ANTWorldEntityStaticMesh, public TUnk7F13ED24 {
    TDECLARE_CLASS();

public:
    AWorldPropStatic() __asm__("fn_7F13E784");
    // Takes the entity's pooled name (fn_7F13E804 calls fn_7F086DD0).
    AWorldPropStatic(const TPString8 &a_rName) __asm__("fn_7F13E804");
    virtual ~AWorldPropStatic(); // slot 1

    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform) __asm__("fn_7F13EA64"); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F13EB4C"); // slot 14
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F13E934"); // slot 34

    TUINT8 m_aUnk108[0x110 - 0x108]; // 0x108..0x10F
};

#endif
