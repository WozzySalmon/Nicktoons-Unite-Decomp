#ifndef GAME_ASHIELDCALAMITOUSCROCKER_H
#define GAME_ASHIELDCALAMITOUSCROCKER_H

#include "game/AShield.h"

class ACrockerShieldEffect;

// A shield (0x190 bytes) with three small effects at 0x150 and a vector at
// 0x180. Its primary vtable is _vt.24AShieldCalamitousCrocker and its TObject vtable
// _vt.24AShieldCalamitousCrocker.7TObject; it replaces AShield's slots 1, 11, 14, 33, 81 and 82.
class AShieldCalamitousCrocker : public AShield {
    TDECLARE_CLASS();

public:
    AShieldCalamitousCrocker(void *a_pOwner, const TVector4 &a_rOffset);
    virtual ~AShieldCalamitousCrocker();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82

    // Stand-ins for removed inline functions: their -1.0f and 0.0f are in
    // this unit's .rodata, after the constructor's 1.0f.
    TFLOAT UnkStrippedNegOne() TSTRIPPED;
    TFLOAT UnkStrippedZero() TSTRIPPED;

    TVector4 m_vOffset; // 0x180
};

#endif
