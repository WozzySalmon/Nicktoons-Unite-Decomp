#ifndef GAME_ASHIELDCALAMITOUS_H
#define GAME_ASHIELDCALAMITOUS_H

#include "game/AShieldJimmy.h"
#include "toshi/TObject.h"

// AShieldCalamitous (0x1C0 bytes): a shield for the Calamitous boss. It adds
// a fourth vector at 0x1B0 to AShieldJimmy and replaces six virtual
// functions. Its main vtable is lbl_8009F228, its TObject vtable
// lbl_8009F4E8, and its TClass name is the string at lbl_8009F510.
class AShieldCalamitous : public AShieldJimmy {
    TDECLARE_CLASS();

public:
    AShieldCalamitous(void *a_pUnk, const TVector4 &a_rVec);

    virtual ~AShieldCalamitous(); // slot 1: fn_7F1F35D0

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11: fn_7F1F36DC
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14: fn_7F1F36FC
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33: fn_7F1F37BC
    virtual void Unk7F1ECAC4(); // slot 81: fn_7F1F3608
    virtual void Unk7F1ECBF8(); // slot 82: fn_7F1F36BC

    // Stand-ins for removed inline functions: their -1.0f and 0.0f are in
    // this unit's .rodata, after the constructor's 1.0f (as in
    // AShieldCalamitousCrocker).
    TFLOAT UnkStrippedNegOne() TSTRIPPED;
    TFLOAT UnkStrippedZero() TSTRIPPED;

    TVector4 m_vUnk1B0; // 0x1B0
};

#endif
