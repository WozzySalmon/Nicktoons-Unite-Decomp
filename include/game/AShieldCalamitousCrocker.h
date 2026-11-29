#ifndef GAME_ASHIELDCALAMITOUSCROCKER_H
#define GAME_ASHIELDCALAMITOUSCROCKER_H

#include "game/AShield.h"

class TUnk7F1F4734;

// A shield (0x190 bytes) with three small effects at 0x150 and a vector at
// 0x180. Its primary vtable is lbl_8009F598 and its TObject vtable
// lbl_8009F858; it replaces AShield's slots 1, 11, 14, 33, 81 and 82.
class AShieldCalamitousCrocker : public AShield {
    TDECLARE_CLASS();

public:
    AShieldCalamitousCrocker(void *a_pUnk, const TVector4 &a_rUnk);
    virtual ~AShieldCalamitousCrocker();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F1ECAC4(); // slot 81
    virtual void Unk7F1ECBF8(); // slot 82

    // Stand-ins for removed inline functions: their -1.0f and 0.0f are in
    // this unit's .rodata, after the constructor's 1.0f.
    TFLOAT UnkStrippedNegOne() TSTRIPPED;
    TFLOAT UnkStrippedZero() TSTRIPPED;

    TVector4 m_vUnk180; // 0x180
};

#endif
