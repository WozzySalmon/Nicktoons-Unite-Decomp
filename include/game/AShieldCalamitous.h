#ifndef GAME_ASHIELDCALAMITOUS_H
#define GAME_ASHIELDCALAMITOUS_H

#include "game/AShieldJimmy.h"
#include "toshi/TObject.h"

// AShieldCalamitous (0x1C0 bytes): a shield for the Calamitous boss. It adds
// a fourth vector at 0x1B0 to AShieldJimmy and replaces six virtual
// functions. Its main vtable is _vt.17AShieldCalamitous, its TObject vtable
// _vt.17AShieldCalamitous.7TObject, and its TClass name is the string at lbl_8009F510.
class AShieldCalamitous : public AShieldJimmy {
    TDECLARE_CLASS();

public:
    AShieldCalamitous(void *a_pOwner, const TVector4 &a_rVec);

    virtual ~AShieldCalamitous(); // slot 1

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

    TVector4 m_vOffset; // 0x1B0
};

#endif
