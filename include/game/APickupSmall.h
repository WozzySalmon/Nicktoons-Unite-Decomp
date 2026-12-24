#ifndef GAME_APICKUPSMALL_H
#define GAME_APICKUPSMALL_H

#include "game/APickupSphere.h"
#include "game/AModelInstance.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

// The 0x250-byte parent of APickupHealth. Its unit, game/ABoneGlow.cpp, is
// not decompiled yet; its constructor is fn_7F1477A0 and its destructor
// fn_7F147A4C. Its main vtable is lbl_8007EC38: only slot 11 differs from
// APickupSphere's (tools/vtdecl.py). The inline destructor is emitted in
// APickupHealth's unit, as in the original.
class APickupSmall : public APickupSphere {
public:
    TDECLARE_CLASS();

    APickupSmall(TINT a_iUnk, const TString8 &a_rName, const TString8 &a_rName2,
                 const TString8 &a_rName3, const TVector4 &a_rVector,
                 TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3);
    virtual ~APickupSmall() {}

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11

    TFLOAT GetPulseScale(TINT a_iIndex, TFLOAT a_fValue);

    TFLOAT m_fPulseTime;            // 0x240
    TUINT8 m_aUnk244[0x250 - 0x244]; // 0x244..0x24F
};

#endif
