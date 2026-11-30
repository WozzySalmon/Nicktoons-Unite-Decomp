#ifndef GAME_APROPLIFT_H
#define GAME_APROPLIFT_H

#include "game/APropPlatform.h"

// A 0x270-byte platform that runs along a path of entries, moving between
// them and turning around at the ends (the code is in
// src/game/APropLift.cpp). The overrides below are the ones in its main
// vtable that differ from APropPlatform's; slots 84-89 are new.
class APropLift : public APropPlatform {
    TDECLARE_CLASS();

public:
    APropLift();
    virtual ~APropLift(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual TVector4 Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor) __asm__("fn_7F1504D4"); // slot 31
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3) __asm__("fn_7F150428"); // slot 32
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F14ED44"); // slot 34
    virtual void Unk7F084654() __asm__("fn_7F150574"); // slot 35
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) __asm__("fn_7F1504C0"); // slot 43
    virtual void Unk7F0846CC() __asm__("fn_7F150914"); // slot 54
    virtual void Unk7F082B04(const TVector4 &a_rcColour) __asm__("fn_7F1503B4"); // slot 66

    virtual void Unk7F1505B0() __asm__("fn_7F1505B0"); // slot 84
    // Slot 85 is an empty function; the platforms' slot-32 overrides call it
    // with no arguments set. Slot 86 compares r4 and r5 as vectors and keeps
    // f1 (fn_7F14F90C); APropPausedPlatform's update calls it.
    virtual void Unk7F150928() __asm__("fn_7F150928"); // slot 85
    virtual void Unk7F14F90C(TUnk7F15000C a_oPos1, TUnk7F15000C a_oPos2,
                             TFLOAT a_fDeltaTime) __asm__("fn_7F14F90C"); // slot 86
    virtual TBOOL Unk7F15000C(TUnk7F15000C a_oPos1, TUnk7F15000C a_oPos2,
                              TVector4 *a_pVector, TFLOAT a_fUnk) __asm__("fn_7F15000C"); // slot 87
    virtual void Unk7F14FEEC(const TVector4 &a_rVec1, const TVector4 &a_rVec2,
                             TVector4 *a_pOut, TFLOAT a_fStep) __asm__("fn_7F14FEEC"); // slot 88
    virtual void Unk7F15092C(ANTWorldEntity *a_pEntity) __asm__("fn_7F15092C"); // slot 89

    TINT m_iUnk260;          // 0x260
    TUINT8 m_aUnk264[0xC];   // 0x264
};

#endif
