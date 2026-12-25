#ifndef GAME_ASHIELDCALAMITOUSPLANKTON_H
#define GAME_ASHIELDCALAMITOUSPLANKTON_H

#include "game/AShield.h"

// AShieldCalamitousPlankton (0x190 bytes): the shield with three small
// "fx_planktonshieldglow" effects. Its primary vtable is _vt.25AShieldCalamitousPlankton and
// its TObject vtable _vt.25AShieldCalamitousPlankton.7TObject. It replaces AShield's slots 1, 11,
// 14, 33, 81 and 82. The constructor's second argument is stored in AShield at
// 0x160; its third argument is copied to the vector at 0x180.
class AShieldCalamitousPlankton : public AShield {
    TDECLARE_CLASS();

public:
    AShieldCalamitousPlankton(void *a_pOwner, const TVector4 &a_rcOffset);
    ~AShieldCalamitousPlankton(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82

    // Stand-ins for removed inline functions: their -1.0f and 0.0f are in
    // this unit's .rodata, after the constructor's 1.0f (as in
    // AShieldCalamitousCrocker).
    TFLOAT UnkStrippedNegOne() TSTRIPPED;
    TFLOAT UnkStrippedZero() TSTRIPPED;

    TVector4 m_vOffset; // 0x180..0x18F
};

#endif
