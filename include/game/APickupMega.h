#ifndef GAME_APICKUPMEGA_H
#define GAME_APICKUPMEGA_H

#include "game/APickupSphere.h"
#include "game/AAnimatableObject.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class TPString8;

// The 0x2E0-byte parent of APickupMegaHealth. Its unit,
// game/Unk7F14562C.cpp, is not decompiled yet; its constructor is
// fn_7F145650 and its destructor fn_7F145BCC (renamed to
// _._11APickupMega). Its vtable is lbl_8007D3B0: the overrides below are the
// ones tools/vtdecl.py prints against APickupSphere's lbl_8007F3A0. Its
// TClass is configured with APickupSphere as the parent.
class APickupMega : public APickupSphere {
    TDECLARE_CLASS();

public:
    APickupMega(TINT a_iUnk04, const TString8 &a_rStr1, const TString8 &a_rStr2,
                const TVector4 &a_rVector, TPString8 *a_pStr, const TString8 &a_rStr3,
                TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3) __asm__("fn_7F145650");
    ~APickupMega();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F146078"); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F145EA8"); // slot 14
    virtual void Unk7F082814(TBOOL a_bOn) __asm__("fn_7F145B54"); // slot 19
    virtual void Unk7F083C50() __asm__("fn_7F1461D4"); // slot 22
    virtual void Unk7F1428AC() __asm__("fn_7F145F94"); // slot 72
    virtual void Unk7F142384() __asm__("fn_7F145FB4"); // slot 77
    virtual void Unk7F1423E4() __asm__("fn_7F146018"); // slot 78
    virtual void Unk7F142E48(TINT a_iUnk) __asm__("fn_7F1462AC"); // slot 79

    // The constructor stores fn_7F02149C's result here (stw r3, 0x240), and
    // APickupUnlimitedPower reads the counted model through it (lwz 0x240,
    // then lwz 0x3C): a pointer, not an embedded object.
    AAnimatableObject *m_pUnk240;    // 0x240
    TUINT8 m_aUnk244[0x2E0 - 0x244]; // 0x244..0x2DF
};

#endif
