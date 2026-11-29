#ifndef GAME_APROPSHRINKABLE_H
#define GAME_APROPSHRINKABLE_H

#include "game/AWorldPropStatic.h"

// 0x190 bytes. APropShrinkable's TClass parent is AWorldPropStatic, whose
// shared header already has the 0x110-byte base with TUnk7F13ED24 at +0x100.
// The overrides are the slots tools/vtdecl.py prints for lbl_80089860 against
// lbl_8007A528, plus the new slot 72.
class APropShrinkable : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropShrinkable() __asm__("fn_7F16B440");
    virtual ~APropShrinkable();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F16B86C"); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform) __asm__("fn_7F16BCF4"); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition) __asm__("fn_7F16BD4C"); // slot 14
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F16BC74"); // slot 33
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties) __asm__("fn_7F16B618"); // slot 34 and TUnk7F13ED24 slot 2
    virtual TINT Unk7F084664() __asm__("fn_7F16BEDC"); // slot 40
    virtual TINT Unk7F08466C() __asm__("fn_7F16BEE4"); // slot 41: the original returns an int
    virtual TINT Unk7F084674() __asm__("fn_7F16BEF8"); // slot 42
    virtual void Unk7F082B04(const TVector4 &a_rcColour) __asm__("fn_7F16B818"); // slot 66
    virtual void Unk7F16BF0C(TINT a_iUnk) __asm__("fn_7F16BF0C"); // slot 72: stores at +0x180

    TUINT8 m_aUnk110[0x50]; // 0x110
    TINT m_iUnk160;         // 0x160: the state read by Unk7F082B5C
    TUINT8 m_aUnk164[0x2C]; // 0x164
};

// 0x1A0 bytes. It overrides three inherited vtables: the 73-slot one at
// +0x14 (slots 1 and 11), TUnk7F13ED24's at +0x104 (slot 2, the same function
// as slot 34) and TObject's at +0x18 (GetClass and the destructor).
class APropShrinkableWithTrigger : public APropShrinkable {
    TDECLARE_CLASS();

public:
    APropShrinkableWithTrigger();
    virtual ~APropShrinkableWithTrigger();
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0828CC(class TUnk7F069E78 *a_pProperties); // slot 34 and TUnk7F13ED24 slot 2

    TINT m_iUnk190;        // 0x190: set the first time the slot is used
    TUINT8 m_aUnk194[0xC]; // 0x194
};

#endif
