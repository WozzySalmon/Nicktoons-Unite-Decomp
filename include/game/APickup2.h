#ifndef GAME_APICKUP2_H
#define GAME_APICKUP2_H

#include "game/AWorldPropStatic.h"

class TString8;

// The base of the pickups (0x180 bytes; APickupSolid and APickupSphere derive
// from it). Its unit, game/Unk7F142168.cpp, is not decompiled yet; its
// constructor is fn_7F14218C and its destructor fn_7F14233C. Its main vtable
// is lbl_8007C168: the slots below are the ones whose function differs from
// AWorldPropStatic's (tools/vtdecl.py wrote them), then its new slots, 72-79
// (73 is pure). lbl_8007C148 is its table for TUnk7F13ED24.
class APickup2 : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    // a_iUnk160 is stored at 0x160 and a_fUnk110 at 0x110; a_rName is passed
    // on, and a_iUnk is tested against 0 (APickupSolid passes 0). The default
    // constructor is inline: APickupSolid's create functions call only
    // fn_7F13E784 and then set the derived vtables.
    // TSTRIPPED: the stub unit that includes this header must not emit an
    // out-of-line copy of the inline default constructor.
    APickup2() TSTRIPPED;
    APickup2(TINT a_iUnk160, const TString8 &a_rName, TINT a_iUnk, TFLOAT a_fUnk110) __asm__("fn_7F14218C");
    virtual ~APickup2(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F1424C8"); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F14288C"); // slot 14
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3) __asm__("fn_7F142D38"); // slot 32
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F1423F0"); // slot 34
    virtual void Unk7F084654() __asm__("fn_7F142440"); // slot 35
    virtual void Unk7F082B04(const TVector4 &a_rcColour) __asm__("fn_7F142464"); // slot 66

    virtual void Unk7F1428AC() __asm__("fn_7F1428AC"); // slot 72
    virtual TINT Unk73() = 0; // slot 73: pure; APickupHealth returns 10
    virtual void Unk7F1429D8() __asm__("fn_7F1429D8"); // slot 74
    virtual void Unk7F142F50() __asm__("fn_7F142F50"); // slot 75
    virtual void Unk7F142F54() __asm__("fn_7F142F54"); // slot 76
    virtual void Unk7F142384() __asm__("fn_7F142384"); // slot 77
    virtual void Unk7F1423E4() __asm__("fn_7F1423E4"); // slot 78
    virtual void Unk7F142E48(TINT a_iUnk) __asm__("fn_7F142E48"); // slot 79: every override reads r4

    TFLOAT m_fUnk110;                // 0x110: read as a float by APickupSphere
    TUINT8 m_aUnk114[0xC];           // 0x114..0x11F
    TVector4 m_vUnk120;              // 0x120: its Magnitude is scaled by APickupSolid
    TINT m_iUnk130;                  // 0x130
    TINT m_iUnk134;                  // 0x134
    TUINT8 m_aUnk138[0x8];           // 0x138..0x13F
    TVector4 m_vUnk140;              // 0x140
    TFLOAT m_fUnk150;                // 0x150
    TFLOAT m_fUnk154;                // 0x154
    TINT m_iUnk158;                  // 0x158: checked by APickupSolid's slot-11 override
    TUINT32 m_uiUnk15C;              // 0x15C: set to 4 by APickupHealth
    TUINT8 m_aUnk160[0x180 - 0x160]; // 0x160..0x17F
};

inline APickup2::APickup2() {}

#endif
