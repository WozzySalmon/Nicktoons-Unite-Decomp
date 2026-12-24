#ifndef GAME_APROPSHRINKABLE_H
#define GAME_APROPSHRINKABLE_H

#include "game/AWorldPropStatic.h"
#include "game/TUnk7F059C10.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TVector4.h"

// 0x190 bytes. APropShrinkable's TClass parent is AWorldPropStatic, whose
// shared header already has the 0x110-byte base with ATriggerUtil at +0x100.
// The overrides are the slots tools/vtdecl.py prints for lbl_80089860 against
// lbl_8007A528, plus the new slot 72. The code is in
// src/game/APropShrinkable.cpp.
class APropShrinkable : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropShrinkable();
    virtual ~APropShrinkable();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F0828CC(class AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual TINT Unk7F084664() { return 1; } // slot 40
    virtual bool Unk7F08466C() { return m_iUnk160 == 1; } // slot 41
    virtual TINT Unk7F084674() { return m_iUnk160 == 3; } // slot 42
    virtual void Unk7F082B04(const TVector4 &a_rcColour); // slot 66
    virtual void Unk7F16BF0C(TINT a_iUnk) { m_iUnk180 = a_iUnk; } // slot 72: stores at +0x180

    // Called by slot 11 to test whether there is room to shrink.
    TBOOL Unk7F16BDA4();

    // The four words of the vector the shrinking scales towards, written by
    // this unit's static initialiser from lbl_80089AE8.
    static TVector4 ms_vUnk;

    // Stand-in for the stripped inline function whose empty string is in the
    // original's .rodata right after "bad_alloc".
    const TCHAR *UnkStripped() TSTRIPPED;

    TUnk7F059C10 m_oUnk110;      // 0x110
    ACollisionObject *m_pFilter;     // 0x140
    ACollisionObject *m_pUnk144;     // 0x144: the entity's original filter
    TUINT8 m_aUnk148[0x8];       // 0x148..0x14F
    TVector4 m_vUnk150;          // 0x150
    TINT m_iUnk160;              // 0x160: the state read by slot 11
    TFLOAT m_fUnk164;            // 0x164: time left before shrinking again
    TFLOAT m_fUnk168;            // 0x168: "ShrinkTime"
    TUINT8 m_aUnk16C[0x4];       // 0x16C..0x16F
    TVector4 m_vUnk170;          // 0x170: "ShrinkScale"
    TINT m_iUnk180;              // 0x180: set when ShrinkTime is 0
    TFLOAT m_fUnk184;            // 0x184: animation time
    TUINT8 m_aUnk188[0x8];       // 0x188..0x18F
};

// 0x1A0 bytes. It overrides three inherited vtables: the 73-slot one at
// +0x14 (slots 1 and 11), ATriggerUtil's at +0x104 (slot 2, the same function
// as slot 34) and TObject's at +0x18 (GetClass and the destructor).
class APropShrinkableWithTrigger : public APropShrinkable {
    TDECLARE_CLASS();

public:
    APropShrinkableWithTrigger();
    virtual ~APropShrinkableWithTrigger();
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0828CC(class AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2

    TINT m_iUnk190;        // 0x190: set the first time the slot is used
    TUINT8 m_aUnk194[0xC]; // 0x194
};

#endif
