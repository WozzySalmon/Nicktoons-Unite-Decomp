#ifndef GAME_APROGPLATFORM_H
#define GAME_APROGPLATFORM_H

#include "game/AWorldPropAnimated.h"
#include "game/TUnk7F0D5074.h"
#include "game/TUnk7F15000C.h"
#include "game/TUnk7F14FDE4.h"

// Placeholder for APropPlatform (its unit is still the original's code): a
// 0x260-byte world prop. Its main vtable is AWorldPropAnimated's
// lbl_8007A1A8, with no slot of its own changed, so it derives from that
// shared class; TUnk7F13ED24 supplies the list/vtable pointer at 0x150.
// The members are the ones APropPausedPlatform's code reads.
class APropPlatform : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropPlatform() __asm__("fn_7F14E730");
    APropPlatform(const class TPString8 &a_rName, TINT a_iUnk) __asm__("fn_7F14E910");
    virtual ~APropPlatform(); // slot 1: fn_7F14ECA8


    void Unk7F14FDE4(TUnk7F14E150 a_oEntry, TFLOAT a_fDeltaTime) __asm__("fn_7F14FDE4");
    void Unk7F14FC98(TUnk7F14E150 a_oEntry, TFLOAT a_fDeltaTime) __asm__("fn_7F14FC98");
    // Reverses the sign of the float at 0x30 of every entry.
    void Unk7F14FE8C() __asm__("fn_7F14FE8C");
    // APropPlatform's overrides of AWorldPropAnimated's slots (its unit is
    // still original code): they are needed here to write its vtable.
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F14F1E0"); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F13DAB8"); // slot 14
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
    // fn_7F15000C returns r3, which APropCurvePlatform's slot 90 tests.
    virtual TBOOL Unk7F15000C(TUnk7F15000C a_oPos1, TUnk7F15000C a_oPos2,
                              TVector4 *a_pVector, TFLOAT a_fUnk) __asm__("fn_7F15000C"); // slot 87
    // fn_7F14FEEC reads two vectors, an output vector and a step float.
    virtual void Unk7F14FEEC(const TVector4 &a_rVec1, const TVector4 &a_rVec2,
                             TVector4 *a_pOut, TFLOAT a_fStep) __asm__("fn_7F14FEEC"); // slot 88
    // fn_7F0D43AC reads the other entity in r4.
    virtual void Unk7F15092C(ANTWorldEntity *a_pEntity) __asm__("fn_7F15092C"); // slot 89

    void Unk7F150388() __asm__("fn_7F150388");


    TINT m_iUnk170;           // 0x170
    TINT m_iUnk174;           // 0x174
    TINT m_iUnk178;           // 0x178
    TUINT8 m_aUnk17C[0x4];    // 0x17C
    TVector4 m_vUnk180;       // 0x180
    TFLOAT m_fUnk190;         // 0x190
    TINT m_iUnk194;           // 0x194
    TINT m_iUnk198;           // 0x198
    TUINT8 m_aUnk19C[0x14];   // 0x19C
    TVector4 m_oUnk1B0;       // 0x1B0
    TVector4 m_oUnk1C0;       // 0x1C0
    TINT m_iUnk1D0;           // 0x1D0
    TINT m_iUnk1D4;           // 0x1D4
    TINT m_iUnk1D8;           // 0x1D8
    TINT m_iUnk1DC;           // 0x1DC
    TVector4 m_vUnk1E0;       // 0x1E0
    TINT m_iUnk1F0;           // 0x1F0
    TINT m_iUnk1F4;           // 0x1F4
    TINT m_iUnk1F8;           // 0x1F8
    TUINT8 m_aUnk1FC[0x28];   // 0x1FC..0x223
    TINT m_iUnk224;           // 0x224
    TUINT8 m_aUnk228[0x8];    // 0x228
    TUnk7F0D5074 m_oEntries;  // 0x230
};

#endif
