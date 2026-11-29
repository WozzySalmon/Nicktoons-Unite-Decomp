#ifndef GAME_APICKUP_SPHERE_H
#define GAME_APICKUP_SPHERE_H

#include "game/APickup2.h"

// The 0x240-byte parent of APickupSmall. Its unit, game/Unk7F1483B4.cpp, is
// not decompiled yet; its constructor is fn_7F1483D8 and its destructor
// fn_7F1486A8. Its main vtable is lbl_8007F3A0: the slots below are the ones
// that differ from APickup2's (tools/vtdecl.py), and the last three are new.
class APickupSphere : public APickup2 {
public:
    APickupSphere(TINT a_iUnk160, const TString8 &a_rName, TINT a_iUnk, TFLOAT a_fUnk110) __asm__("fn_7F1483D8");
    virtual ~APickupSphere(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F148A40"); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F148D08"); // slot 14
    virtual void Unk7F082814(TBOOL a_bOn) __asm__("fn_7F148E10"); // slot 19
    virtual void Unk7F083C50() __asm__("fn_7F149150"); // slot 22
    virtual void Unk7F084654() __asm__("fn_7F148DB4"); // slot 35
    virtual void Unk7F1428AC() __asm__("fn_7F148DF0"); // slot 72
    virtual void Unk7F142384() __asm__("fn_7F148828"); // slot 77
    virtual void Unk7F1423E4() __asm__("fn_7F14894C"); // slot 78
    virtual void Unk7F142E48() __asm__("fn_7F148F78"); // slot 79
    virtual void Unk7F1491B8() __asm__("fn_7F1491B8"); // slot 80
    virtual void Unk7F149230() __asm__("fn_7F149230"); // slot 81
    virtual void Unk7F149254() __asm__("fn_7F149254"); // slot 82

    TUINT8 m_aUnk180[0x240 - 0x180]; // 0x180..0x23F
};

#endif
