#ifndef GAME_AWORLDPROPANIMATED_H
#define GAME_AWORLDPROPANIMATED_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/TUnk7F13ED24.h"

// An animated world prop (0x170 bytes), with TUnk7F13ED24 at 0x150: the doors
// derive from it. Its unit, game/Unk7F13CFA8.cpp, is not decompiled yet; its
// constructor is fn_7F13D040. Its main vtable is lbl_8007A1A8: the slots below
// are the ones whose function differs from ANTWorldEntityAnimated's
// (tools/vtdecl.py wrote them), then its new slots, 81-83. lbl_8007A188 is
// its table for TUnk7F13ED24, whose second slot is slot 34's function.
class AWorldPropAnimated : public ANTWorldEntityAnimated, public TUnk7F13ED24 {
    TDECLARE_CLASS();

public:
    AWorldPropAnimated() __asm__("fn_7F13D040");
    virtual ~AWorldPropAnimated(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F13DE64"); // slot 11
    virtual TFLOAT Unk7F083FF4(class TUnk7F083F24 *a_pTransform) __asm__("fn_7F13D90C"); // slot 12
    virtual void Unk7F084118() __asm__("fn_7F13DAB8"); // slot 14
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F13D1D0"); // slot 34

    virtual void Unk7F13D4A4() __asm__("fn_7F13D4A4"); // slot 81
    virtual void Unk7F13E2B8() __asm__("fn_7F13E2B8"); // slot 82
    virtual void Unk7F13DC64() __asm__("fn_7F13DC64"); // slot 83

    TUINT8 m_aUnk158[0x170 - 0x158]; // 0x158..0x16F
};

#endif
